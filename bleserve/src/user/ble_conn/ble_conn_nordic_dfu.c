#include "nordic_conn_dfu.h"
#include "ble_init.h"
#include "ble_conn_nordic_dfu.h"
#include "system_port.h"



static const char *TAG = "BLE_CONN_NORDIC_DFU";

static uint8_t nordic_dfu_state = 0;






uint8_t nordic_dfu_service_find(esp_bd_addr_t mac)
{
	ble_dev_info_t *ble_info = ble_central_get_dev_info(mac);
	if(ble_info == NULL)
		return 0;

	for(uint8_t service_seq=0 ; service_seq<ble_info->service_num ; service_seq++)
	{
		if(memcmp(ble_info->service_p[service_seq].service_info.uuid.uuid.uuid128,ble_dfu_service_uuid,ESP_UUID_LEN_128)==0)
		{
			return 1;
		}
	}
	return 0;
}
static uint8_t nordic_dfu_read_ver(esp_bd_addr_t mac)
{
	ble_dev_uuid_t ctrl_uuid;
	ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.service_uuid.uuid.uuid128,ble_dfu_service_uuid,ESP_UUID_LEN_128);
	ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.char_uuid.uuid.uuid128,ble_dfu_ver_uuid,ESP_UUID_LEN_128);
	return ble_central_read_char(mac,ctrl_uuid);
}

static uint8_t nordic_dfu_set_notify(esp_bd_addr_t mac)
{
	ble_dev_uuid_t ctrl_uuid;
	ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.service_uuid.uuid.uuid128,ble_dfu_service_uuid,ESP_UUID_LEN_128);
	ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.char_uuid.uuid.uuid128,ble_dfu_ctrl_uuid,ESP_UUID_LEN_128);
	return ble_central_set_notify_state(mac,ctrl_uuid,1);
}
static uint8_t  nordic_dfu_write_ctrl(esp_bd_addr_t mac,uint8_t *buf,uint8_t len)
{
	if(buf==NULL || len==0)
		return 0;
	ble_dev_uuid_t ctrl_uuid;
	ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.service_uuid.uuid.uuid128,ble_dfu_service_uuid,ESP_UUID_LEN_128);
	ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.char_uuid.uuid.uuid128,ble_dfu_ctrl_uuid,ESP_UUID_LEN_128);
	return ble_central_write_char(mac,ctrl_uuid,buf,len);
}
static uint8_t nordic_dfu_write_packet(esp_bd_addr_t mac,uint8_t *buf,uint8_t len)
{
	if(buf==NULL || len==0)
		return 0;
	ble_dev_uuid_t ctrl_uuid;
	ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.service_uuid.uuid.uuid128,ble_dfu_service_uuid,ESP_UUID_LEN_128);
	ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.char_uuid.uuid.uuid128,ble_dfu_packet_uuid,ESP_UUID_LEN_128);
	return ble_central_write_char(mac,ctrl_uuid,buf,len);
}
static uint8_t nordic_dfu_resp_buf[20];
static uint8_t nordic_dfu_resp_len;

void nordic_dfu_resp_deal(uint8_t *buf,uint8_t len)
{
	memcpy(nordic_dfu_resp_buf,buf,len);
	nordic_dfu_resp_len = len;
}

void nordic_dfu_init(void)
{
	nordic_dfu_state = 0;
}


ble_dfu_result_t ble_nordic_beacon_dfu_process(ble_dfu_param_t *param )
{
	static uint32_t timer;
	static uint32_t dfu_send_size = 0;
	uint8_t cmd_buf[MAX_NORDIC_DFU_MTU];
	static uint32_t dfu_precent_timer;
	static ble_dev_info_t *ble_dev=NULL;
	
	ble_dev = ble_central_get_dev_info(param->mac);
	ble_dfu_result_t dfu_result = BLE_DFU_IN_PROCESSING;

	if(ble_dev == NULL)
	{
		// enter dfu deal but dev disconnect
		if(nordic_dfu_state)
		{
			json_report_ble_dfu_status(param->mac,BLE_DFU_STATUS_FAIL);
		}
		nordic_dfu_state = 0;
		return BLE_DFU_FAIL;
	}
	switch(nordic_dfu_state)
	{
		case 0:
			nordic_dfu_state = 1;
			//为了稳定的升级，这里把扫描关掉
			ble_scan_stop();	
			dfu_send_size = 0;
			json_report_ble_dfu_status(param->mac,BLE_DFU_STATUS_START);
			break;
		case 1:
			nordic_dfu_read_ver(param->mac);
			LOG(DLOG_INFO,"nordic dfu notify ret=%d",nordic_dfu_set_notify(param->mac));
			timer = get_sys_time_ms();
			nordic_dfu_state = 2;
			break;
		case 2:
			LOG(DLOG_INFO,"nordic dfu start firmware_size=%d",param->firmware_size);
			cmd_buf[0] = OP_CODE_START_DFU;
			cmd_buf[1] = DFU_IMAGE_APP;
			timer = get_sys_time_ms();
			while(nordic_dfu_write_ctrl(param->mac,cmd_buf,2)==0 && timepassed_ms(timer,1000)==0);
			*((uint32_t *)(cmd_buf)) = 0; //softdevice len
			*((uint32_t *)(cmd_buf+4)) = 0;  //boot len
			*((uint32_t *)(cmd_buf+8)) = param->firmware_size;	//app len
			timer = get_sys_time_ms();
			while(nordic_dfu_write_packet(param->mac,cmd_buf,12)==0&& timepassed_ms(timer,1000)==0);	
			nordic_dfu_state = 3;
			break;
		case 3:
			if(nordic_dfu_resp_len==3 && nordic_dfu_resp_buf[0]==OP_CODE_RESPONSE && nordic_dfu_resp_buf[1]==OP_CODE_START_DFU)
			{
				if(nordic_dfu_resp_buf[2]==DFU_RESPOND_SUCCESS)
				{
					LOG(DLOG_INFO,"dfu init param");
					cmd_buf[0] = OP_CODE_RECEIVE_INIT;
					cmd_buf[1] = DFU_INIT_PARAM_RECEIVE;
					timer = get_sys_time_ms();
					while(nordic_dfu_write_ctrl(param->mac,cmd_buf,2)==0&& timepassed_ms(timer,1000)==0);
					memcpy(cmd_buf,param->init_data,NORDIC_DFU_INIT_DATA_SIZE);
					timer = get_sys_time_ms();
					while(nordic_dfu_write_packet(param->mac,cmd_buf,14)==0&& timepassed_ms(timer,1000)==0);
					cmd_buf[0] = OP_CODE_RECEIVE_INIT;
					cmd_buf[1] = DFU_INIT_PARAM_COMPLETE;
					timer = get_sys_time_ms();
					while(nordic_dfu_write_ctrl(param->mac,cmd_buf,2)==0&& timepassed_ms(timer,1000)==0);
					nordic_dfu_state = 4;	
				}
				else
				{
					nordic_dfu_state = 8;
				}
				break;
			}
			if(timepassed_ms(timer,NORDIC_DFU_CMD_TIMEOUT))
			{
				nordic_dfu_state = 8;
			}
			break;
		case 4:
			if(nordic_dfu_resp_len==3 && nordic_dfu_resp_buf[0]==OP_CODE_RESPONSE && nordic_dfu_resp_buf[1]==OP_CODE_RECEIVE_INIT)
			{
				if(nordic_dfu_resp_buf[2]==DFU_RESPOND_SUCCESS)
				{
					cmd_buf[0] = OP_CODE_RECEIVE_FW;
					timer = get_sys_time_ms();
					while(nordic_dfu_write_ctrl(param->mac,cmd_buf,1)==0&& timepassed_ms(timer,1000)==0);
					nordic_dfu_state = 5;
					timer = get_sys_time_ms();
					dfu_precent_timer = get_sys_time_ms();
					LOG(DLOG_INFO,"dfu start send firmware");	
				}
				else
				{
					nordic_dfu_state = 8;
				}
				break;
			}
			if(timepassed_ms(timer,NORDIC_DFU_CMD_TIMEOUT))
			{
				nordic_dfu_state = 8;
			}
			break;
		case 5: 
			if(dfu_send_size<param->firmware_size && timepassed_ms(timer,100))
			{
				static uint32_t dfu_send_timer;
				dfu_send_timer = get_sys_time_ms();
				while(dfu_send_size<param->firmware_size )
				{
					//need interval to transport
					if(timepassed_ms(dfu_send_timer,10))
					{
						dfu_send_timer = get_sys_time_ms();
						uint8_t send_len=0;
						if((param->firmware_size-dfu_send_size)>param->dfu_mtu)
						{
							send_len = param->dfu_mtu;
						}
						else
						{
							send_len = param->firmware_size-dfu_send_size;
						}
						param->file_get(dfu_send_size,cmd_buf,send_len);
						if(nordic_dfu_write_packet(param->mac,cmd_buf,send_len)==0)
						{
							timer = get_sys_time_ms();
							dfu_send_timer = get_sys_time_ms();
							LOG(DLOG_INFO,"dfu send size=%d",dfu_send_size);
							break;
						}
						dfu_send_size += send_len;
					}
					//report dfu process percent and exit while to deal other task and watch dog
					if(timepassed_ms(dfu_precent_timer,1000))
					{
						LOG(DLOG_INFO,"mqtt_report_nordic_dfu_percent precent=%d",dfu_send_size*100/param->firmware_size);
						json_report_ble_dfu_percent(param->mac,dfu_send_size*100/param->firmware_size);
						dfu_precent_timer = get_sys_time_ms();
						timer = get_sys_time_ms();
						break;
					}
				}
			}
				
			if(dfu_send_size == param->firmware_size)
			{
				LOG(DLOG_INFO,"nordic dfu firmware send cmpl");
				timer = get_sys_time_ms();
				nordic_dfu_state = 6;
			}
			break;
		case 6:
			if(nordic_dfu_resp_len==3 && nordic_dfu_resp_buf[0]==OP_CODE_RESPONSE && nordic_dfu_resp_buf[1]==OP_CODE_RECEIVE_FW)
			{
				if(nordic_dfu_resp_buf[2]==DFU_RESPOND_SUCCESS)
				{
					cmd_buf[0] = OP_CODE_VALIDATE;
					while(nordic_dfu_write_ctrl(param->mac,cmd_buf,1)==0&& timepassed_ms(timer,1000)==0);
					nordic_dfu_state = 7;
					timer = get_sys_time_ms();
					LOG(DLOG_INFO,"dfu validate");
				}
				else
				{
					nordic_dfu_state = 8;
				}
				break;
			}
			if(timepassed_ms(timer,NORDIC_DFU_CMD_TIMEOUT))
			{
				nordic_dfu_state = 8;
			}
			break;
		case 7:
			if(nordic_dfu_resp_len==3 && nordic_dfu_resp_buf[0]==OP_CODE_RESPONSE && nordic_dfu_resp_buf[1]==OP_CODE_VALIDATE)
			{
				if(nordic_dfu_resp_buf[2]==DFU_RESPOND_SUCCESS)
				{
					LOG(DLOG_INFO,"ble_dfu_success");
					json_report_ble_dfu_status(param->mac,BLE_DFU_STATUS_SUCCESS);
					nordic_dfu_state = 0;
					dfu_result = BLE_DFU_SUCCESS;
				}
				else
				{
					nordic_dfu_state = 8;
				}
				break;
			}
			if(timepassed_ms(timer,NORDIC_DFU_CMD_TIMEOUT))
			{
				nordic_dfu_state = 8;
			}
			break;
		case 8:
			json_report_ble_dfu_status(param->mac,BLE_DFU_STATUS_FAIL);
			dfu_result = BLE_DFU_FAIL;
			nordic_dfu_state = 0;
			break;
	}
	return dfu_result;
}


