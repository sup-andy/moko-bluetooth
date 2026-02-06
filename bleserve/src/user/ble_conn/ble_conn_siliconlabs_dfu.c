#include "siliconlabs_conn_dfu.h"
#include "ble_conn_siliconlabs_dfu.h"
#include "system_port.h"


typedef enum {
	OTA_JUDGE_DFU_MODE,
	OTA_APPLOADER_CTRL_CHAR_OK,
	OTA_SEND_FIREWARE_TO_BEACON,

	OTA_SCAN,
	OTA_CONNECT_APPLOADER,
	OTA_SILICON_BEGIN,

	OTA_SILICON_END,
	OTA_SILICON_SUCCESS,
}silicon_ota_states_t;
static silicon_ota_states_t silicon_ota_state;

typedef enum {
	APPLICATION_STAGE,
    APPLOADER_STAGE,

	OTA_DFU_FAIL,
}silicon_ota_stages_t;
static silicon_ota_stages_t silicon_ota_stage = APPLICATION_STAGE;

static uint16_t real_mtu = 247;
void update_siliconlabs_dfu_mtu(uint16_t mtu)
{
	real_mtu = mtu;
}
void meet_mtu_demand(void)
{
	uint8_t minus = 0;
        do {
            real_mtu = real_mtu - 3 - minus;
            minus++;
        } while (real_mtu % 4 != 0);
}
static uint8_t silicon_cmd_send_flag = 0;
void clear_silicon_cmd_send_flag(void)
{
	silicon_cmd_send_flag = 0;
}
static uint8_t active_disconnect_to_apploader = 0;
void clear_active_disconnect_flag(void)
{
	active_disconnect_to_apploader = 0;
}
uint8_t get_active_disconnect_flag(void)
{
	return active_disconnect_to_apploader;
}
static uint8_t  silicon_dfu_write_ctrl(esp_bd_addr_t mac,uint8_t *buf,uint8_t len)
{
	if(buf==NULL || len==0)
		return 0;
	ble_dev_uuid_t ctrl_uuid;
	ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.service_uuid.uuid.uuid128,uuid_siliconlabs_ota_service,ESP_UUID_LEN_128);
	ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.char_uuid.uuid.uuid128,uuid_siliconlabs_ota_control,ESP_UUID_LEN_128);
	return ble_central_write_char(mac,ctrl_uuid,buf,len);
}

static uint8_t silicon_dfu_write_data(esp_bd_addr_t mac,uint8_t *buf,uint8_t len)
{
	if(buf==NULL || len==0)
		return 0;
	ble_dev_uuid_t ctrl_uuid;
	ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.service_uuid.uuid.uuid128,uuid_siliconlabs_ota_service,ESP_UUID_LEN_128);
	ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.char_uuid.uuid.uuid128,uuid_siliconlabs_ota_data,ESP_UUID_LEN_128);
	return ble_central_write_char(mac,ctrl_uuid,buf,len);
}
ble_dfu_result_t ble_silicon_labs_SDKV3_beacon_dfu_process(ble_dfu_param_t *param)
{
	static uint32_t timer;
	uint32_t dfu_file_size = param->firmware_size;
	static uint32_t dfu_send_size = 0;
	static uint32_t dfu_precent_timer;
	ble_dfu_result_t dfu_result = BLE_DFU_IN_PROCESSING;
	static ble_dev_info_t *ble_dev=NULL;
	ble_dev = ble_central_get_dev_info(param->mac);
	

	if(ble_dev == NULL)
	{
		// enter dfu deal but dev disconnect
		if(silicon_ota_stage)
		{
			json_report_ble_dfu_status(param->mac,BLE_DFU_STATUS_FAIL);
		}
		silicon_ota_stage = APPLICATION_STAGE;
		return BLE_DFU_FAIL;
	}
	switch(silicon_ota_stage)
	{
		case APPLICATION_STAGE:
			ble_scan_stop();
			dfu_send_size = 0;
			json_report_ble_dfu_status(param->mac,BLE_DFU_STATUS_START);
			timer = get_sys_time_ms();
			while(silicon_dfu_write_ctrl(param->mac, (uint8_t*)"\0", 1)==0 && timepassed_ms(timer,2000)==0);
			if(timepassed_ms(timer,2000)){
				silicon_ota_stage = OTA_DFU_FAIL;
				LOG(DLOG_ERR,"silicon_dfu_write_ctrl ERROR");
				break;
			}
			LOG(DLOG_INFO,"TO BE INTO APPLOADER_STAGE");
			silicon_cmd_send_flag = 1;
			timer = get_sys_time_ms();
			silicon_ota_state = OTA_JUDGE_DFU_MODE;
			silicon_ota_stage = APPLOADER_STAGE;
			break;
		case APPLOADER_STAGE:
			switch(silicon_ota_state)
			{
				case OTA_JUDGE_DFU_MODE:
					if(silicon_cmd_send_flag == 0){
						silicon_ota_state = OTA_APPLOADER_CTRL_CHAR_OK;
						timer = get_sys_time_ms();
						LOG(DLOG_INFO,"TO BE INTO OTA_APPLOADER_CTRL_CHAR_OK\r\n");
						break;
					}
					if(timepassed_ms(timer,2000)){
						silicon_ota_stage = OTA_DFU_FAIL;
						LOG(DLOG_ERR,"STATE: OTA_JUDGE_DFU_MODE, TIMEOUT\r\n");
						break;
					}
					break;
	
				case OTA_APPLOADER_CTRL_CHAR_OK:
					if(silicon_cmd_send_flag == 0){
						LOG(DLOG_INFO,"into OTA_SEND_FIREWARE_TO_BEACON....\r\n");
						silicon_ota_state = OTA_SEND_FIREWARE_TO_BEACON;
						meet_mtu_demand();//给beacon发送的升级包要为4的倍数
						break;
					}
					if(timepassed_ms(timer,10000)){
						silicon_ota_stage = OTA_DFU_FAIL;
						LOG(DLOG_ERR,"STATE: OTA_APPLOADER_CTRL_CHAR_OK, TIMEOUT\r\n");
						break;
					}
					break;
				case OTA_SEND_FIREWARE_TO_BEACON:
					if(dfu_send_size<dfu_file_size && timepassed_ms(timer,100))
					{
						static uint32_t dfu_send_timer;
						dfu_send_timer = get_sys_time_ms();
						while(dfu_send_size<dfu_file_size )
						{
							//需要间隔一定时间传输，否则可能出现传输不了的问题
							if(timepassed_ms(dfu_send_timer,10))
							{
								dfu_send_timer = get_sys_time_ms();
								uint8_t send_len=0;
								if((dfu_file_size-dfu_send_size)> real_mtu){ //此处使用最大mtu，优点：升级速度快，缺点：beacon不能远离网关
									send_len = real_mtu;
								}else{
									send_len = dfu_file_size-dfu_send_size;
								}
								uint8_t temp_buf[256];
								param->file_get(dfu_send_size,temp_buf,send_len);
								if(silicon_dfu_write_data(param->mac,temp_buf,send_len)==0)
								{
									// 在发送失败时刷新定时器，给一定的缓冲时间
									timer = get_sys_time_ms();
									LOG(DLOG_INFO,"dfu send size=%d",dfu_send_size);
									break;
								}
								dfu_send_size += send_len;
							}
							//每隔1S长传一次当前DFU的进度，重置timer定时器，给一定的时间处理别的事情
							if(timepassed_ms(dfu_precent_timer,1000))
							{
								LOG(DLOG_INFO,"mqtt_report_silicon_dfu_percent precent=%d",dfu_send_size*100/dfu_file_size);
								json_report_ble_dfu_percent(param->mac,dfu_send_size*100/dfu_file_size);
								dfu_precent_timer = get_sys_time_ms();
								timer = get_sys_time_ms();
								break;
							}
						}
					}
					
					if(dfu_send_size == dfu_file_size)
					{
						silicon_ota_state = OTA_SILICON_END;
						break;
					}
					break;
				case OTA_SILICON_END:
					LOG(DLOG_INFO,"Finishing DFU...");
					timer = get_sys_time_ms();
					while(silicon_dfu_write_ctrl(param->mac, (uint8_t*)"\x03", 1)==0 && timepassed_ms(timer,2000)==0);
					if(timepassed_ms(timer,2000)){
						silicon_ota_stage = OTA_DFU_FAIL;
						LOG(DLOG_ERR,"STATE: OTA_SILICON_END, TIMEOUT\r\n");
						break;
					}
					silicon_ota_state = OTA_SILICON_SUCCESS;
					silicon_cmd_send_flag = 1;
					timer = get_sys_time_ms();
					break;
				case OTA_SILICON_SUCCESS:
					if(silicon_cmd_send_flag == 0){
						LOG(DLOG_INFO,"silicon ble_dfu_success");
						json_report_ble_dfu_status(param->mac,BLE_DFU_STATUS_SUCCESS);
						dfu_result = BLE_DFU_SUCCESS;
						silicon_ota_stage = APPLICATION_STAGE;
					}
					if(timepassed_ms(timer,2000)){
						silicon_ota_stage = OTA_DFU_FAIL;
						LOG(DLOG_ERR,"STATE: OTA_SILICON_SUCCESS, TIMEOUT\r\n");
						break;
					}
					break;
				default: 
					break;
			}
			break;


		case OTA_DFU_FAIL:
			json_report_ble_dfu_status(param->mac,BLE_DFU_STATUS_FAIL);
			dfu_result = BLE_DFU_FAIL;
			silicon_ota_stage = APPLICATION_STAGE;
			break;;
		default: 
			break;
	}
	return dfu_result;
}

static uint8_t ble_compare_uuid(esp_bt_uuid_t uuid1,const uint8_t* uuid2)
{
	if(uuid1.len == ESP_UUID_LEN_128)
	{
		if(memcmp(uuid1.uuid.uuid128,uuid2,ESP_UUID_LEN_128)==0)
			return 1;
	}
	return 0;
}
uint8_t silicon_in_apploader_mode(esp_bd_addr_t mac)
{
	ble_dev_info_t *ble_info = ble_central_get_dev_info(mac);
	if(ble_info == NULL)
		return 0;

	for(uint8_t service_seq=0 ; service_seq<ble_info->service_num ; service_seq++)
	{
		if(ble_compare_uuid(ble_info->service_p[service_seq].service_info.uuid,uuid_siliconlabs_ota_service))
		{
			for(uint8_t char_seq=0 ; char_seq<ble_info->service_p[service_seq].char_num ; char_seq++){
				if(ble_compare_uuid(ble_info->service_p[service_seq].char_p[char_seq].char_info.uuid,uuid_siliconlabs_ota_data)){
					return 1;
				}
			}
		}
	}
	return 0;
}
ble_dfu_result_t ble_silicon_labs_SDKV4_beacon_dfu_process(ble_dfu_param_t *param)
{
	static uint32_t timer;
	uint32_t dfu_file_size = param->firmware_size;
	static uint32_t dfu_send_size = 0;
	static uint32_t dfu_precent_timer;
	ble_dfu_result_t dfu_result = BLE_DFU_IN_PROCESSING;
	static ble_dev_info_t *ble_dev=NULL;
	ble_dev = ble_central_get_dev_info(param->mac);
	
	if(ble_dev == NULL && active_disconnect_to_apploader == 0)
	{
		// enter dfu deal but dev disconnect
		if(silicon_ota_stage)
		{
			json_report_ble_dfu_status(param->mac,BLE_DFU_STATUS_FAIL);
		}
		silicon_ota_stage = APPLICATION_STAGE;
		return BLE_DFU_FAIL;
	}
	switch(silicon_ota_stage)
	{
		case APPLICATION_STAGE:
			dfu_send_size = 0;
			if(silicon_in_apploader_mode(param->mac)){//如果升级过程中断开则beacon重启后仍然处在apploader模式
				silicon_ota_state = OTA_SILICON_BEGIN;
				silicon_ota_stage = APPLOADER_STAGE;
				LOG(DLOG_INFO,"GO TO APPLOADER_STAGE -> OTA_SILICON_BEGIN");
				break;
			}
			active_disconnect_to_apploader = 1; //避免断开 USER APP去连接apploader时认为是异常断开而删除指令及连接设备
			timer = get_sys_time_ms();
			//发送该指令后连接会断开，beacon重启会进入apploader中
			while(silicon_dfu_write_ctrl(param->mac, (uint8_t*)"\0", 1)==0 && timepassed_ms(timer,1000)==0);
			if(timepassed_ms(timer,1000)){
				silicon_ota_stage = OTA_DFU_FAIL;
				LOG(DLOG_ERR,"silicon_dfu_write_ctrl ERROR");
				break;
			}
			LOG(DLOG_INFO,"TO BE INTO APPLOADER_STAGE");
			silicon_cmd_send_flag = 1;
			timer = get_sys_time_ms();
			silicon_ota_state = OTA_SCAN;
			silicon_ota_stage = APPLOADER_STAGE;
			break;
		case APPLOADER_STAGE:
			switch(silicon_ota_state)
			{
				case OTA_SCAN:
					if(silicon_cmd_send_flag == 0){
						if(get_ble_scan_state()==0)
							ble_scan_set_start();
						silicon_ota_state = OTA_CONNECT_APPLOADER;
						timer = get_sys_time_ms();
						LOG(DLOG_INFO,"TO BE INTO OTA_CONNECT_APPLOADER\r\n");
						break;
					}
					if(timepassed_ms(timer,2000)){
						silicon_ota_stage = OTA_DFU_FAIL;
						break;
					}
					break;
				case OTA_CONNECT_APPLOADER:
				{	
					ble_conn_data_t conn_data;
					memset(&conn_data, 0, sizeof(conn_data));
					memcpy(conn_data.mac, param->mac, 6);
					if(ble_central_connect(conn_data))
					{
						LOG(DLOG_INFO,"conneting APPLOADER....\r\n");
						silicon_ota_state = OTA_SILICON_BEGIN;
						silicon_cmd_send_flag = 1;
						timer = get_sys_time_ms();
						break;
					}

					if(timepassed_ms(timer,20000)){
						silicon_ota_stage = OTA_DFU_FAIL;
					}
					break;
				}
				case OTA_SILICON_BEGIN:
					if(silicon_cmd_send_flag == 0){
						active_disconnect_to_apploader = 0;
						LOG(DLOG_INFO,"into OTA BEGIN....\r\n");
						timer = get_sys_time_ms();
						while(silicon_dfu_write_ctrl(param->mac, (uint8_t*)"\0", 1)==0 && timepassed_ms(timer,1000)==0);
						if(timepassed_ms(timer,1000)){
							LOG(DLOG_ERR,"silicon_dfu_write_ctrl TO APPLOADER\r\n");
							silicon_ota_stage = OTA_DFU_FAIL;
							break;
						}
						silicon_ota_state = OTA_APPLOADER_CTRL_CHAR_OK;
						silicon_cmd_send_flag = 1;
						timer = get_sys_time_ms();
					}
					if(timepassed_ms(timer,10000)){
						silicon_ota_stage = OTA_DFU_FAIL;
						break;
					}
					break;
				case OTA_APPLOADER_CTRL_CHAR_OK:
					if(silicon_cmd_send_flag == 0){
						LOG(DLOG_INFO,"into OTA_SEND_FIREWARE_TO_BEACON....\r\n");
						silicon_ota_state = OTA_SEND_FIREWARE_TO_BEACON;
						meet_mtu_demand();//给beacon发送的升级包要为4的倍数
						break;
					}
					if(timepassed_ms(timer,10000)){
						silicon_ota_stage = OTA_DFU_FAIL;
						LOG(DLOG_ERR,"STATE: OTA_APPLOADER_CTRL_CHAR_OK, TIMEOUT\r\n");
						break;
					}
					break;
				case OTA_SEND_FIREWARE_TO_BEACON:
					if(dfu_send_size<dfu_file_size && timepassed_ms(timer,100))
					{
						static uint32_t dfu_send_timer;
						dfu_send_timer = get_sys_time_ms();
						while(dfu_send_size<dfu_file_size )
						{
							//需要间隔一定时间传输，否则可能出现传输不了的问题
							if(timepassed_ms(dfu_send_timer,10))
							{
								dfu_send_timer = get_sys_time_ms();
								uint8_t send_len=0;
								if((dfu_file_size-dfu_send_size)> real_mtu){ //此处使用最大mtu，优点：升级速度快，缺点：beacon不能远离网关
									send_len = real_mtu;
								}else{
									send_len = dfu_file_size-dfu_send_size;
								}
								uint8_t temp_buf[256];
								param->file_get(dfu_send_size,temp_buf,send_len);
								if(silicon_dfu_write_data(param->mac,temp_buf,send_len)==0)
								{
									// 在发送失败时刷新定时器，给一定的缓冲时间
									timer = get_sys_time_ms();
									LOG(DLOG_INFO,"dfu send size=%d",dfu_send_size);
									break;
								}
								dfu_send_size += send_len;
							}
							//每隔1S长传一次当前DFU的进度，重置timer定时器，给一定的时间处理别的事情
							if(timepassed_ms(dfu_precent_timer,1000))
							{
								LOG(DLOG_INFO,"mqtt_report_silicon_dfu_percent precent=%d",dfu_send_size*100/dfu_file_size);
								json_report_ble_dfu_percent(param->mac,dfu_send_size*100/dfu_file_size);
								dfu_precent_timer = get_sys_time_ms();
								timer = get_sys_time_ms();
								break;
							}
						}
					}
					
					if(dfu_send_size == dfu_file_size)
					{
						silicon_ota_state = OTA_SILICON_END;
						break;
					}
					break;
				case OTA_SILICON_END:
					LOG(DLOG_INFO,"Finishing DFU...");
					timer = get_sys_time_ms();
					while(silicon_dfu_write_ctrl(param->mac, (uint8_t*)"\x03", 1)==0 && timepassed_ms(timer,2000)==0);
					if(timepassed_ms(timer,2000)){
						silicon_ota_stage = OTA_DFU_FAIL;
						LOG(DLOG_ERR,"STATE: OTA_SILICON_END, TIMEOUT\r\n");
						break;
					}
					silicon_ota_state = OTA_SILICON_SUCCESS;
					silicon_cmd_send_flag = 1;
					timer = get_sys_time_ms();
					break;
				case OTA_SILICON_SUCCESS:
					if(silicon_cmd_send_flag == 0){
						LOG(DLOG_INFO,"silicon ble_dfu_success");
						json_report_ble_dfu_status(param->mac,BLE_DFU_STATUS_SUCCESS);
						dfu_result = BLE_DFU_SUCCESS;
						silicon_ota_stage = APPLICATION_STAGE;
					}
					if(timepassed_ms(timer,2000)){
						silicon_ota_stage = OTA_DFU_FAIL;
						LOG(DLOG_ERR,"STATE: OTA_SILICON_SUCCESS, TIMEOUT\r\n");
						break;
					}
					break;
				default: 
					break;
			}
			break;

		case OTA_DFU_FAIL:
			json_report_ble_dfu_status(param->mac,BLE_DFU_STATUS_FAIL);
			dfu_result = BLE_DFU_FAIL;
			silicon_ota_stage = APPLICATION_STAGE;
			break;;
		default: 
			break;
	}
	return dfu_result;
}
