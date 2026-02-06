#include "ble_conn_mk_tof.h"
#include "json_msg_deal.h"
#include "ble_conn_common.h"
#include "ble_conn_dfu_common.h"
#include "ble_conn_nordic_dfu.h"
#include "ble_init.h"

static const char *TAG = "mk_tof";
typedef struct 
{
	uint8_t state;
	uint32_t comm_timer;
	ble_conn_dfu_ctrl_t ctrl;
	uint8_t cmd_send_flag;
	ble_dev_passwd_vertify_t passwd_vertify_flag;
	uint8_t is_mk_tof; 
	ble_multi_dfu_status_t error_status;
}mk_tof_dfu_dev_t;

static mk_tof_dfu_dev_t mk_tof_dfu_dev;


static json_msg_result_t json_write_ble_mk_tof_conn(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	char passwd[16+1] = {0};
	result = cjson_string_legal_judgment(object,"passwd",passwd,MK_TOF_PASSWD_LEN,MK_TOF_PASSWD_LEN);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_CONN;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)passwd;
	ble_ctrl.len = strlen(passwd);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


static json_msg_result_t json_write_ble_mk_tof_get_info(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_GET_INFO;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_mk_tof_get_status(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_GET_STATUS;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}



static json_msg_result_t json_write_ble_mk_tof_3axis_notify_switch(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	int switch_value;
	result = cjson_number_legal_judgment(object,"switch_value",&switch_value,0,1);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_3AXIS_NOTIFY_SWITCH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&switch_value;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}



static json_msg_result_t json_write_ble_mk_tof_dev_close(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_DEV_CLOSE;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


static json_msg_result_t json_write_ble_mk_tof_get_adv(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_GET_ADV_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_mk_tof_set_adv(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	mk_tof_adv_param_t param;
	int adv_interval;
	int tx_power;

	result = cjson_number_legal_judgment(object,"adv_interval",&adv_interval,MIN_MK_TOF_ADV_INTERVAL,MAX_MK_TOF_ADV_INTERVAL);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	result = cjson_number_legal_judgment(object,"tx_power",&tx_power,MIN_MK_TOF_TX_POWER_IDX,MAX_MK_TOF_TX_POWER_IDX);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
/*	if(mk_tof_tx_power_is_ok((int8_t)tx_power)==0)
		return JSON_MSG_VALUE_RANGE_ERROR;*/

	adv_interval = mk_htonl(adv_interval);
	uint8_t *interval = (uint8_t*)&adv_interval;
	memcpy(param.adv_interval,interval+1,3);
	param.tx_power = tx_power;

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_SET_ADV_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_mk_tof_get_sampling_param(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_GET_SAMPLING_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_mk_tof_set_sampling_param(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	mk_tof_sampling_param_t param;
	int interval;
	result = cjson_number_legal_judgment(object,"interval",&interval,MIN_MK_TOF_SAMPLING_INTERVAL,MAX_MK_TOF_SAMPLING_INTERVAL);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	int count;
	result = cjson_number_legal_judgment(object,"count",&count,MIN_MK_TOF_PERIOD_SAMPLING_COUNT,MAX_MK_TOF_PERIOD_SAMPLING_COUNT);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	int time;
	result = cjson_number_legal_judgment(object,"time",&time,MIN_MK_TOF_SAMPLING_TIME,MAX_MK_TOF_SAMPLING_TIME);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	interval = mk_htonl(interval);
	uint8_t *p = (uint8_t*)&interval;
	memcpy(param.interval,p+1,3);
	param.count = count;
	param.time = time;
	if(mk_tof_sampling_param_is_ok(param)==0)
		return JSON_MSG_VALUE_RANGE_ERROR;

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_SET_SAMPLING_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_mk_tof_get_distance_mode(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_GET_DISTANCE_MODE;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_mk_tof_set_distance_mode(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	int mode;
	result = cjson_number_legal_judgment(object,"mode",&mode,MK_TOF_DISTANCE_MODE_SHORT,MK_TOF_DISTANCE_MODE_LONG);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}


	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_SET_DISTANCE_MODE;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&mode;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_mk_tof_distance_notify_switch(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	int switch_value;
	result = cjson_number_legal_judgment(object,"switch_value",&switch_value,0,1);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_MK_TOF;
	ble_ctrl.ctrl_type.mk_tof = BLE_MK_TOF_CONN_CTRL_DISTANCE_NOTIFY_SWITCH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&switch_value;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

void ble_conn_mk_tof_json_msg_deal(uint16_t msg_id,cJSON *object)
{
	json_msg_result_t error_code;
	if(JSON_MSG_CMD_WRITE(msg_id)==0)
		return;
	uint16_t cmd = msg_id - JSON_WRITE_CMD;
	switch(cmd)
	{
			case JSON_CMD_MK_TOF_CONN:
				error_code = json_write_ble_mk_tof_conn(object);
				break;
			case JSON_CMD_MK_TOF_GET_DEVINFO:
				error_code = json_write_ble_mk_tof_get_info(object);
				break;
			case JSON_CMD_MK_TOF_GET_STATUS:
				error_code = json_write_ble_mk_tof_get_status(object);
				break;
			case JSON_CMD_MK_TOF_3AXIS_NOTIFY_SWITCH:
				error_code = json_write_ble_mk_tof_3axis_notify_switch(object);
				break;
			case JSON_CMD_MK_TOF_DEV_CLOSE:
				error_code = json_write_ble_mk_tof_dev_close(object);
				break;
			case JSON_CMD_MK_TOF_GET_ADV_PARAM:
				error_code = json_write_ble_mk_tof_get_adv(object);
				break;
			case JSON_CMD_MK_TOF_SET_ADV_PARAM:
				error_code = json_write_ble_mk_tof_set_adv(object);
				break;
			case JSON_CMD_MK_TOF_GET_SAMPLING_PARAM:
				error_code = json_write_ble_mk_tof_get_sampling_param(object);
				break;
			case JSON_CMD_MK_TOF_SET_SAMPLING_PARAM:
				error_code = json_write_ble_mk_tof_set_sampling_param(object);
				break;
			case JSON_CMD_MK_TOF_GET_DISTANCE_MODE:
				error_code = json_write_ble_mk_tof_get_distance_mode(object);
				break;
			case JSON_CMD_MK_TOF_SET_DISTANCE_MODE:
				error_code = json_write_ble_mk_tof_set_distance_mode(object);
				break;
			case JSON_CMD_MK_TOF_DISTANCE_NOTIFY_SWITCH:
				error_code = json_write_ble_mk_tof_distance_notify_switch(object);
				break;
			default:
				return;
	}
	json_msg_write_resp(msg_id,error_code);
}



static void json_report_mk_tof_conn_result(ble_dev_conn_result_t result,esp_bd_addr_t mac,mk_tof_dev_info_t *ble_info,mk_tof_dev_status_t *ble_status)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_MK_TOF_CONN_RESULT))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);
		cJSON_AddStringToObject(data,"result_msg",ble_conn_result_msg[result]);

		if(result==BLE_CONN_SUCCESS && ble_info!=NULL && ble_status!=NULL)
		{
			cJSON_AddStringToObject(data,"product_model",ble_info->product_model);
			cJSON_AddStringToObject(data,"company_name",ble_info->company_name);
			cJSON_AddStringToObject(data,"hardware_version",ble_info->hardware_ver);
			cJSON_AddStringToObject(data,"software_version",ble_info->software_ver);
			cJSON_AddStringToObject(data,"firmware_version",ble_info->firmware_ver);

			cJSON_AddNumberToObject(data,"battery_v",ble_status->batt_v);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_mk_tof_dev_info(ble_dev_cmd_result_t result,esp_bd_addr_t mac,mk_tof_dev_info_t *ble_info)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_MK_TOF_DEVINFO))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);

		if(result==BLE_DEV_CMD_SUCCESS && ble_info!=NULL)
		{
			cJSON_AddStringToObject(data,"product_model",ble_info->product_model);
			cJSON_AddStringToObject(data,"company_name",ble_info->company_name);
			cJSON_AddStringToObject(data,"hardware_version",ble_info->hardware_ver);
			cJSON_AddStringToObject(data,"software_version",ble_info->software_ver);
			cJSON_AddStringToObject(data,"firmware_version",ble_info->firmware_ver);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_mk_tof_dev_status(ble_dev_cmd_result_t result,esp_bd_addr_t mac,mk_tof_dev_status_t *ble_status)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_MK_TOF_STATUS))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);

		if(result==BLE_DEV_CMD_SUCCESS )
		{
			cJSON_AddNumberToObject(data,"battery_v",ble_status->batt_v);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_mk_tof_cmd_result(ble_dev_cmd_result_t result,esp_bd_addr_t mac,uint16_t json_cmd,uint8_t *buf,uint8_t len)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+json_cmd))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);

		if(result==BLE_DEV_CMD_SUCCESS)
		{
			switch(json_cmd)
			{
				case JSON_CMD_MK_TOF_GET_SAMPLING_PARAM_RESULT:
					if(buf)
					{
						mk_tof_sampling_param_t *param = (mk_tof_sampling_param_t*)buf;
						uint32_t interval = param->interval[0]*0x10000+ param->interval[1]*0x100+param->interval[2];
						
						cJSON_AddNumberToObject(data,"interval",interval);
						cJSON_AddNumberToObject(data,"count",param->count);
						cJSON_AddNumberToObject(data,"time",param->time);
					}
					break;
				case JSON_CMD_MK_TOF_GET_DISTANCE_MODE_RESULT:
					if(buf)
					{
						cJSON_AddNumberToObject(data,"mode",buf[0]);
					}
					break;
				case JSON_CMD_MK_TOF_GET_ADV_PARAM_RESULT:
					if(buf)
					{
						mk_tof_adv_param_t *param = (mk_tof_adv_param_t*)buf;
						uint32_t interval = param->adv_interval[0]*0x10000+ param->adv_interval[1]*0x100+param->adv_interval[2];
						cJSON_AddNumberToObject(data,"adv_interval",interval);
						cJSON_AddNumberToObject(data,"tx_power",param->tx_power);
					}
					break;
			}
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}


static void json_report_mk_tof_3axis_data(esp_bd_addr_t mac,mk_tof_3axis_data_t *axis_data)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_MK_TOF_3AXIS_NOTIFY))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);

		cJSON_AddNumberToObject(data,"x_axis_data",axis_data->x_axis_data);
		cJSON_AddNumberToObject(data,"y_axis_data",axis_data->y_axis_data);
		cJSON_AddNumberToObject(data,"z_axis_data",axis_data->z_axis_data);
	}
	else
		return;
	json_print_send_send_cmn(&root);
}
static void json_report_mk_tof_distance(esp_bd_addr_t mac,mk_tof_distance_t distance)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_MK_TOF_DISTANCE_NOTIFY))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);

		cJSON_AddNumberToObject(data,"distance",distance);
	}
	else
		return;
	json_print_send_send_cmn(&root);
}



static void mk_tof_dfu_cmd_rsp_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	if(memcmp(mk_tof_dfu_dev.ctrl.mac,mac,6)!=0)
		return ;

	if(uuid.char_uuid.uuid.uuid16!=MK_TOF_PASSWD_VERTIFY_UUID)
		return ;
	
	if(buf[0]==MK_TOF_PASSWD_VERTIFY_SUCCESS)
	{
		mk_tof_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY;
	}
	else
	{
		mk_tof_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
	}
	mk_tof_dfu_dev.cmd_send_flag = 0;
}




static void mk_tof_conn_cmd_rsp_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	struct ble_conn_dev_list_t * dev =  ble_conn_dev_list_find_mac_and_type(mac,BLE_CONN_MK_TOF);
	if(dev==NULL)
		return;
	
	dev->conn_timeout_timer = get_sys_time_ms();
	

	switch(uuid.char_uuid.uuid.uuid16)
	{
		case MK_TOF_CMD_UUID:
			if(len<MIN_MK_TOF_COMM_CMD_LEN)
				return;
			mk_tof_cmd_format_t *rsp=NULL;
			rsp = (mk_tof_cmd_format_t*)buf;
			if(len != (rsp->len+MIN_MK_TOF_COMM_CMD_LEN))
				return;
			switch(rsp->cmd)
			{
				case MK_TOF_CMD_BATT_V:
					{
						uint16_t batt_v = *((uint16_t*)rsp->data);
						dev->info.mk_tof.status.batt_v = mk_htons(batt_v);
					}
					break;
				case MK_TOF_CMD_GET_SAMPLING_INTERVAL:
					memcpy(dev->info.mk_tof.sampling.interval,rsp->data,rsp->len);
					break;
				case MK_TOF_CMD_SET_SAMPLING_INTERVAL:
					break;
				case MK_TOF_CMD_GET_PERIOD_SAMPLING_COUNT:
					dev->info.mk_tof.sampling.count = rsp->data[0];
					break;
				case MK_TOF_CMD_SET_PERIOD_SAMPLING_COUNT:
					break;
				case MK_TOF_CMD_GET_SAMPLING_TIME:
					dev->info.mk_tof.sampling.time = rsp->data[0];
					break;
				case MK_TOF_CMD_SET_SAMPLING_TIME:
					break;
				case MK_TOF_CMD_GET_DISTANCE_MODE:
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_MK_TOF_GET_DISTANCE_MODE_RESULT,rsp->data,rsp->len);
					ble_conn_ctrl_list_del_head();
					break;
				case MK_TOF_CMD_SET_DISTANCE_MODE:
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_MK_TOF_SET_DISTANCE_MODE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
					break;
				case MK_TOF_CMD_DEV_CLOSE:
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_MK_TOF_DEV_CLOSE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
					break;
				case MK_TOF_CMD_3AXIS_NOTIFY:
					//设置三轴通知的回复
					if(rsp->len==1)
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_MK_TOF_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
					else if(rsp->len==6)
					{
						mk_tof_3axis_data_t *data = (mk_tof_3axis_data_t*)rsp->data;
						json_report_mk_tof_3axis_data(mac,data);
					}
					break;
			}
			//三轴通知数据不将cmd_send_flag置为0
			if(rsp->cmd==MK_TOF_CMD_3AXIS_NOTIFY && rsp->len==6)
				break;
			//收到应答，命令发送完成
			dev->cmd_send_flag = 0;
			break;
		case MK_TOF_PASSWD_VERTIFY_UUID:
			if(buf[0]==MK_TOF_PASSWD_VERTIFY_SUCCESS)
			{
				dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY;
			}
			else
			{
				dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
			}
			break;
		case MK_TOF_DISTANCE_NOTIFY_UUID:
			{
				mk_tof_distance_t distance = *((mk_tof_distance_t*)buf);
				distance = mk_htons(distance);
				json_report_mk_tof_distance(mac,distance);
			}
			break;
	}
}
					

static uint8_t mk_tof_cmd_send(esp_bd_addr_t mac,uint8_t cmd_flag,uint8_t *buf,uint8_t len)
{
	ble_dev_uuid_t ctrl_uuid;
	uint8_t cmd_buf[MAX_BLE_WRITE_DATA_LEN];
	ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
	ctrl_uuid.service_uuid.uuid.uuid16 = MK_TOF_USER_SERVICE_UUID;
	ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
	ctrl_uuid.char_uuid.uuid.uuid16 = MK_TOF_CMD_UUID;
	cmd_buf[0] = MK_TOF_COMM_CMD_MASTER_HEAD;
	cmd_buf[1] = cmd_flag;
	cmd_buf[2] = 0x00;//rfu
	cmd_buf[3] = len;
	if(len && buf)
	{
		memcpy(cmd_buf+4,buf,len);
	}
	uint8_t result = ble_central_write_char(mac,ctrl_uuid,cmd_buf,len+4);
	if(result)
	{
		struct ble_conn_dev_list_t *dev = ble_conn_dev_list_find_mac(mac);
		if(dev)
		{
			dev->cmd_send_flag = 1;
			dev->comm_timer = get_sys_time_ms();
			dev->conn_timeout_timer = get_sys_time_ms();
		}
		if(memcmp(mk_tof_dfu_dev.ctrl.mac,mac,6)==0)
		{
			mk_tof_dfu_dev.cmd_send_flag = 1;
			mk_tof_dfu_dev.comm_timer = get_sys_time_ms();
		}
		
		LOG(DLOG_INFO,"cmd send success");
	}
	return result;
	
}
static uint8_t mk_tof_read_char(esp_bd_addr_t mac,ble_dev_uuid_t uuid)
{
	if(ble_central_read_char(mac,uuid))
	{
		struct ble_conn_dev_list_t *dev = ble_conn_dev_list_find_mac(mac);
		if(dev)
		{
			dev->cmd_send_flag = 1;
			dev->comm_timer = get_sys_time_ms();
			dev->conn_timeout_timer = get_sys_time_ms();
		}
		if(memcmp(mk_tof_dfu_dev.ctrl.mac,mac,6)==0)
		{
			mk_tof_dfu_dev.cmd_send_flag = 1;
			mk_tof_dfu_dev.comm_timer = get_sys_time_ms();
		}
		return 1;
	}
	else
		return 0;
	
}

static void mk_tof_conn_read_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	struct ble_conn_dev_list_t * dev =	ble_conn_dev_list_find_mac_and_type(mac,BLE_CONN_MK_TOF);
	if(dev==NULL)
		return;
	
	if(!(uuid.service_uuid.len ==ESP_UUID_LEN_16))
		return;

	switch(uuid.char_uuid.uuid.uuid16)
	{
		case BLE_DEV_INFO_PRODUCT_MODEL_UUID:
			memset(dev->info.mk_tof.info.product_model,0,sizeof(dev->info.mk_tof.info.product_model));
			memcpy(dev->info.mk_tof.info.product_model,buf,len);
			break;
		case BLE_DEV_INFO_FIRMWARE_UUID:
			memset(dev->info.mk_tof.info.firmware_ver,0,sizeof(dev->info.mk_tof.info.firmware_ver));
			memcpy(dev->info.mk_tof.info.firmware_ver,buf,len);
			if(strstr(dev->info.mk_tof.info.firmware_ver,MK_TOF_IDENTIFY))
			{
				dev->info.mk_tof.is_mk_tof = 1;
			}
			break;
		case BLE_DEV_INFO_HARDWARE_UUID:
			memset(dev->info.mk_tof.info.hardware_ver,0,sizeof(dev->info.mk_tof.info.hardware_ver));
			memcpy(dev->info.mk_tof.info.hardware_ver,buf,len);
			break;
		case BLE_DEV_INFO_SOFTWARE_UUID:
			memset(dev->info.mk_tof.info.software_ver,0,sizeof(dev->info.mk_tof.info.software_ver));
			memcpy(dev->info.mk_tof.info.software_ver,buf,len);
			break;
		case BLE_DEV_INFO_COMPANY_NAME_UUID:
			memset(dev->info.mk_tof.info.company_name,0,sizeof(dev->info.mk_tof.info.company_name));
			memcpy(dev->info.mk_tof.info.company_name,buf,len);
			break;

		case MK_TOF_TX_POWER_UUID:
			dev->info.mk_tof.adv.tx_power = buf[0];
			break;
		case MK_TOF_ADV_INTERVAL_UUID:
			if(len==sizeof(dev->info.mk_tof.adv.adv_interval))
				memcpy(dev->info.mk_tof.adv.adv_interval,buf,len);
			break;
	}
	dev->cmd_send_flag = 0;
	dev->conn_timeout_timer = get_sys_time_ms();
}
static void mk_tof_dfu_read_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	if(memcmp(mk_tof_dfu_dev.ctrl.mac,mac,6)!=0)
		return;
	if(uuid.char_uuid.len == ESP_UUID_LEN_16)
	{
		switch(uuid.char_uuid.uuid.uuid16)
		{
			case BLE_DEV_INFO_FIRMWARE_UUID:
				{
					char firmware[20+1]={0};
					memcpy(firmware,buf,len);
					if(strstr(firmware,MK_TOF_IDENTIFY))
					{
						mk_tof_dfu_dev.is_mk_tof = 1;
					}
				}
				break;
			default:
				break;
		}
	}
	mk_tof_dfu_dev.cmd_send_flag = 0;
}


void ble_conn_mk_tof_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param)
{

	switch(event)
	{
		case BLE_CENTRAL_EVENT_CONN:
			break;
		case BLE_CENTRAL_EVENT_DISCON:
			{
				struct ble_conn_dev_list_t * dev =  ble_conn_dev_list_find_mac(param->discon.mac);
				//已有连接断开处理，这里均是异常断开连接，因为主动断开连接时，设备均已被删除
				if(dev)
				{
					if(dev->type == BLE_CONN_MK_TOF)
					{
						LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON err disc");
						json_report_ble_conn_discon(dev->mac,BLE_DISC_REASON_UNKNOW);

						//删除蓝牙连接设备列表中的设备
						ble_conn_dev_list_del_mac(dev->mac);

						//if ctrl no complete but discon, conn ctrl not del,so need del
						struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run(param->discon.mac,BLE_CONN_MK_TOF);
						if(ctrl)
						{
							ble_conn_ctrl_list_del_head();
						}
					}
					else
						return;
				}
				else
				{
					struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->discon.mac,BLE_CONN_MK_TOF);
					if(ctrl==NULL || (ctrl && ctrl->ctrl_type.mk_tof!=BLE_MK_TOF_CONN_CTRL_CONN))
						return;
					LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON deal ctrl");
					//连接失败处理,主动断开连接不会进入这里

					json_report_mk_tof_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
				}
			}
			break;
		case BLE_CENTRAL_EVENT_SRVC_DIS_CMPL:

			break;
		case BLE_CENTRAL_EVENT_MTU_UPDATE:
			{	//以MTU配置完成认为链接成功
				struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->mtu.mac,BLE_CONN_MK_TOF);
				if(ctrl==NULL || (ctrl  &&  ctrl->ctrl_type.mk_tof!=BLE_MK_TOF_CONN_CTRL_CONN))
					return;
				LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_MTU_UPDATE");
				ble_conn_dev_list_add(ctrl->type,ctrl->mac);
			}
			break;
		case BLE_CENTRAL_EVENT_READ:
			mk_tof_conn_read_deal(param->read.mac,param->read.uuid,param->read.data,param->read.len);
			mk_tof_dfu_read_deal(param->read.mac,param->read.uuid,param->read.data,param->read.len);
			break;
		case BLE_CENTRAL_EVENT_WRITE:
			break;
		case BLE_CENTRAL_EVENT_NOTIFY:
			if(memcmp(param->notify.uuid.service_uuid.uuid.uuid128,ble_dfu_service_uuid,ESP_UUID_LEN_128)==0)
			{
				if(memcmp(mk_tof_dfu_dev.ctrl.mac,param->notify.mac,6)!=0)
					return ;
				nordic_dfu_resp_deal(param->notify.data,param->notify.len);
				//后续不用处理了
				return;
			}
			mk_tof_dfu_cmd_rsp_deal(param->notify.mac,param->notify.uuid,param->notify.data,param->notify.len);
			mk_tof_conn_cmd_rsp_deal(param->notify.mac,param->notify.uuid,param->notify.data,param->notify.len);		
			break;
	}
}




void ble_conn_mk_tof_ctrl_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl!=NULL  && ctrl->type==BLE_CONN_MK_TOF)
	{
	}
	else
		return;
		
	switch(ctrl->ctrl_type.mk_tof)
	{
		case BLE_MK_TOF_CONN_CTRL_CONN:
		/*	if(get_ble_scan_state()==0)
			{
				json_report_mk_tof_conn_result(BLE_CONN_FALSE_BLE_CLOSE,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}*/
			if(ble_conn_dev_list_find_mac(ctrl->mac))
			{
				json_report_mk_tof_conn_result(BLE_CONN_FALSE_DEV_CONNECTED,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}
			if(ble_conn_dev_list_num()>=MAX_BLE_CENTRAL_CONN_NUM)
			{
				json_report_mk_tof_conn_result(BLE_CONN_FALSE_GW_MAX_CONN,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_GW_MAX_CONN);
				break;
			}
			struct gw_around_ble_list_t ble_dev;
			if(gw_around_ble_list_find_mac(ctrl->mac,&ble_dev))
			{
				//设备不可连接
				if(ble_dev.connectable==0)
				{
					json_report_mk_tof_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CANNOT_CONN);	
				}
				else 
				{
					//防止上一次连接还没有断开完成，出现应用端认为无连接，但是驱动层认为还是有连接的情况
					if(ble_central_connect(ble_dev.conn_data))
					{
						LOG(DLOG_INFO,"ble connecting");
						ctrl->is_connecting = 1;
					}
					else
					{
						json_report_mk_tof_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_ERR,"ble_central_connect ret=0");
					}
				}
				break;
			}
			break;
		case BLE_MK_TOF_CONN_CTRL_GET_INFO:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_MK_TOF)
					{
						json_report_mk_tof_dev_info(BLE_DEV_CMD_SUCCESS,ctrl->mac,&ble_dev->info.mk_tof.info);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_mk_tof_dev_info(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_INFO,"ble not support");
					}
				}
				else
				{
					json_report_mk_tof_dev_info(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble not connect");
				}	
			}
			break;
		case BLE_MK_TOF_CONN_CTRL_GET_STATUS:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_MK_TOF)
					{
						//等待处理
					}
					else
					{
						json_report_mk_tof_dev_status(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_INFO,"ble not support");
					}
				}
				else
				{
					json_report_mk_tof_dev_status(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble not connect");
				}	
			}
			break;

		case BLE_MK_TOF_CONN_CTRL_3AXIS_NOTIFY_SWITCH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_MK_TOF)
					{
						mk_tof_cmd_send(ble_dev->mac,MK_TOF_CMD_3AXIS_NOTIFY,ctrl->buf,ctrl->len);
					}
					else
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_MK_TOF_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_MK_TOF_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_MK_TOF_CONN_CTRL_DEV_CLOSE:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_MK_TOF)
					{
						uint8_t value = 0;
						mk_tof_cmd_send(ble_dev->mac,MK_TOF_CMD_DEV_CLOSE,&value,1);
					}
					else
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_MK_TOF_DEV_CLOSE_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_MK_TOF_DEV_CLOSE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_MK_TOF_CONN_CTRL_GET_ADV_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_MK_TOF)
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_MK_TOF_GET_ADV_PARAM_RESULT,(uint8_t*)&ble_dev->info.mk_tof.adv,sizeof(mk_tof_adv_param_t));
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_MK_TOF_GET_ADV_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_MK_TOF_GET_ADV_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_MK_TOF_CONN_CTRL_SET_ADV_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_MK_TOF)
					{
						 //由 comm_deal处理
					}
					else
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_MK_TOF_SET_ADV_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{

					json_report_mk_tof_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_MK_TOF_SET_ADV_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		
		case BLE_MK_TOF_CONN_CTRL_GET_SAMPLING_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_MK_TOF)
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_MK_TOF_GET_SAMPLING_PARAM_RESULT,(uint8_t*)&ble_dev->info.mk_tof.sampling,sizeof(mk_tof_sampling_param_t));
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_MK_TOF_GET_SAMPLING_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_MK_TOF_GET_SAMPLING_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_MK_TOF_CONN_CTRL_SET_SAMPLING_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_MK_TOF)
					{
					}
					else
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_MK_TOF_SET_SAMPLING_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_MK_TOF_SET_SAMPLING_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_MK_TOF_CONN_CTRL_GET_DISTANCE_MODE:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_MK_TOF)
					{
						mk_tof_cmd_send(ble_dev->mac, MK_TOF_CMD_GET_DISTANCE_MODE, NULL, 0);
					}
					else
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_MK_TOF_GET_DISTANCE_MODE_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_MK_TOF_GET_DISTANCE_MODE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_MK_TOF_CONN_CTRL_SET_DISTANCE_MODE:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_MK_TOF)
					{
						mk_tof_cmd_send(ble_dev->mac, MK_TOF_CMD_SET_DISTANCE_MODE, ctrl->buf, ctrl->len);
					}
					else
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_MK_TOF_SET_DISTANCE_MODE_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_MK_TOF_SET_DISTANCE_MODE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
			
		case BLE_MK_TOF_CONN_CTRL_DISTANCE_NOTIFY_SWITCH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_MK_TOF)
					{
						ble_dev_uuid_t ctrl_uuid;
						ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
						ctrl_uuid.service_uuid.uuid.uuid16 = MK_TOF_USER_SERVICE_UUID;
						ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
						ctrl_uuid.char_uuid.uuid.uuid16 = MK_TOF_DISTANCE_NOTIFY_UUID;
						ble_central_set_notify_state(ctrl->mac, ctrl_uuid, ctrl->buf[0]);
						
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_MK_TOF_DISTANCE_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_mk_tof_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_MK_TOF_DISTANCE_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_MK_TOF_DISTANCE_NOTIFY_SWITCH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		default:
			break;
	}
}
void ble_conn_mk_tof_wait_scan_conn_deal(void)
{
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
	if(current==NULL)
		return;
	//设备类型不对，命令类型不对，设备正在连接都直接退出
	if(current->type!=BLE_CONN_MK_TOF || current->ctrl_type.mk_tof!= BLE_MK_TOF_CONN_CTRL_CONN || current->ctrl_is_run==0 || current->is_connecting)
		return ;


	//未连接，且等待扫描超时
	if(timepassed_ms(current->timer,BLE_CONN_WAIT_SCAN_TIMEOUT))
	{
		json_report_mk_tof_conn_result(BLE_CONN_FALSE_DEV_NOT_FOUND,current->mac,NULL,NULL);
		ble_conn_ctrl_list_del_head();
		return;
	}
			//设备被扫描到，发起连接
	struct gw_around_ble_list_t ble_dev;
	if(gw_around_ble_list_find_mac(current->mac,&ble_dev) )
	{
		if(ble_dev.connectable==0)
		{
			json_report_mk_tof_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,current->mac,NULL,NULL);
			ble_conn_ctrl_list_del_head();
			return;
		}
		else
		{
			//防止上一次连接还没有断开完成，出现应用端认为无连接，但是驱动层认为还是有连接的情况
			if(ble_central_connect(ble_dev.conn_data))
			{
				LOG(DLOG_INFO,"ble connecting");
				current->is_connecting = 1;
			}
			else
			{
				json_report_mk_tof_conn_result(BLE_CONN_FALSE_CONN_FAIL,current->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_ERR,"ble_central_connect ret=0");
			}
			
		}
	}
}

void ble_conn_mk_tof_cmd_timeout_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl==NULL)
		return ;
	if(ctrl->type==BLE_CONN_MK_TOF && ctrl->ctrl_is_run && timepassed_ms(ctrl->timer,MK_TOF_COMM_ERROR_TIMEOUT))
	{
		uint16_t  mqtt_cmd=0;
		switch(ctrl->ctrl_type.mk_tof)
		{
			case BLE_MK_TOF_CONN_CTRL_GET_DISTANCE_MODE:
				mqtt_cmd = JSON_CMD_MK_TOF_GET_DISTANCE_MODE_RESULT;
				break;
			case BLE_MK_TOF_CONN_CTRL_SET_DISTANCE_MODE:
				mqtt_cmd = JSON_CMD_MK_TOF_SET_DISTANCE_MODE_RESULT;
				break;
			case BLE_MK_TOF_CONN_CTRL_3AXIS_NOTIFY_SWITCH:
				mqtt_cmd = JSON_CMD_MK_TOF_3AXIS_NOTIFY_SWITCH_RESULT;
				break;
			case BLE_MK_TOF_CONN_CTRL_DEV_CLOSE:
				mqtt_cmd = JSON_CMD_MK_TOF_DEV_CLOSE_RESULT;
				break;
			default:
				return ;
				break;
		}
		json_report_mk_tof_cmd_result(BLE_DEV_CMD_NOT_RESP,ctrl->mac,mqtt_cmd,ctrl->buf,ctrl->len);
		ble_conn_ctrl_list_del_head();
	}
}

void ble_conn_mk_tof_comm_deal(void)
{
	//看命令列表头是否是mk_tof的命令
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl && ctrl->type==BLE_CONN_MK_TOF && ctrl->ctrl_is_run)
	{
		
	}
	else
	{
		return ;
	}

	//查看设备是否已连接，process只处理已连接的设备
	struct ble_conn_dev_list_t *dev = ble_conn_dev_list_find_mac(ctrl->mac);
	if(dev == NULL)
	{
		return;
	}

	ble_dev_uuid_t ctrl_uuid;
	switch(dev->comm_state)
	{
		case 0:
			LOG(DLOG_INFO,"ble_mk_tof_comm_process start deal");
			dev->comm_state = 1;
			break;
		case 1:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
			if(ble_central_check_uuid(dev->mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_READ)==0)
			{
				json_report_mk_tof_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return;
			}
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = MK_TOF_USER_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = MK_TOF_PASSWD_VERTIFY_UUID;
			if(ble_central_check_uuid(dev->mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_WRITE|ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0)
			{
				json_report_mk_tof_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return;
			}
			else
			{
				if(ble_central_set_notify_state(dev->mac,ctrl_uuid,1))
				{
					dev->comm_state = 2;
				}
			}
			break;
		case 2:
			dev->passwd_vertify_flag = BLE_PASSWD_NO_VERTIFY;
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = MK_TOF_USER_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = MK_TOF_PASSWD_VERTIFY_UUID;
			if(ble_central_write_char(dev->mac,ctrl_uuid,ctrl->buf,ctrl->len))
				dev->comm_state = 3;
			dev->comm_timer = get_sys_time_ms();
			break;
		case 3:
			if(dev->passwd_vertify_flag==BLE_PASSWD_VERTIFY)
			{
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_FIRMWARE_UUID;
				if(mk_tof_read_char(dev->mac,ctrl_uuid))
				{
					dev->comm_state = 4;
				}
			}
			else if(dev->passwd_vertify_flag==BLE_PASSWD_VERTIFY_FAIL)
			{
				json_report_mk_tof_conn_result(BLE_CONN_FALSE_PASSWD_VERIFY_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return ;
			}
			//命令没有回复则可能是设备类型错误导致无回复
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				json_report_mk_tof_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return ;
			}
			break;
		
		case 4:
			//等待命令回复
			if(dev->cmd_send_flag==0)
			{
				if(dev->info.mk_tof.is_mk_tof==0)
				{
					json_report_mk_tof_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
					ble_conn_dev_list_del_mac(dev->mac);
					return ;
				}

				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_PRODUCT_MODEL_UUID;
				mk_tof_read_char(dev->mac,ctrl_uuid);

				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_HARDWARE_UUID;
				mk_tof_read_char(dev->mac,ctrl_uuid);

				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
				mk_tof_read_char(dev->mac,ctrl_uuid);

				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_COMPANY_NAME_UUID;
				mk_tof_read_char(dev->mac,ctrl_uuid);
				
				dev->comm_state = 5;
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 3;
				dev->cmd_send_flag = 0;
			}
			break;
		case 5:
			//等待读取的数据全部回复
			if(strlen(dev->info.mk_tof.info.company_name))
			{
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.service_uuid.uuid.uuid16 = MK_TOF_USER_SERVICE_UUID;
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = MK_TOF_CMD_UUID;
				if(ble_central_set_notify_state(dev->mac,ctrl_uuid,1)==0)
				{
					break;
				}
				mk_tof_timestamp_t time = get_timestamp_to_ms();
				time = mk_htond(time);
				if(mk_tof_cmd_send(dev->mac,MK_TOF_CMD_SYN_TIME,(uint8_t*)&time,sizeof(mk_tof_timestamp_t)))
				{
					dev->comm_state = 6;
				}
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 4;
				dev->cmd_send_flag = 0;
			}
			break;
		case 6:
			if(dev->cmd_send_flag==0)
			{
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.service_uuid.uuid.uuid16 = MK_TOF_USER_SERVICE_UUID;
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = MK_TOF_TX_POWER_UUID;
				if(mk_tof_read_char(dev->mac,ctrl_uuid))
				{
					dev->comm_state = 7;
				}
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 5;
				dev->cmd_send_flag = 0;
			}
			break;
		case 7:
			//这里测试需要给一定的间隔才能进下一个状态，否则读取很慢
			if(dev->cmd_send_flag==0 && timepassed_ms(dev->comm_timer,500))
			{
				dev->comm_state = 8;
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 6;
				dev->cmd_send_flag = 0;
			}
			break;
		case 8:
			if(dev->cmd_send_flag==0)
			{
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.service_uuid.uuid.uuid16 = MK_TOF_USER_SERVICE_UUID;
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = MK_TOF_ADV_INTERVAL_UUID;
				if(mk_tof_read_char(dev->mac,ctrl_uuid))
				{
					dev->comm_state = 9;
				}
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 6;
				dev->cmd_send_flag = 0;
			}
			break;
		case 9:
			if(dev->cmd_send_flag==0 && mk_tof_cmd_send(dev->mac,MK_TOF_CMD_GET_SAMPLING_INTERVAL,NULL,0))
			{
				dev->comm_state = 10;
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 8;
				dev->cmd_send_flag = 0;
			}
			break;
		case 10:
			if(dev->cmd_send_flag==0 && mk_tof_cmd_send(dev->mac,MK_TOF_CMD_GET_PERIOD_SAMPLING_COUNT,NULL,0))
			{
				dev->comm_state = 11;
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 9;
				dev->cmd_send_flag = 0;
			}
			break;
		case 11:
			if(dev->cmd_send_flag==0 && mk_tof_cmd_send(dev->mac,MK_TOF_CMD_GET_SAMPLING_TIME,NULL,0))
			{
				dev->comm_state = 12;
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 10;
				dev->cmd_send_flag = 0;
			}
			break;
		case 12:
			if(dev->cmd_send_flag==0)
			{
				dev->comm_state = 15;
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 11;
				dev->cmd_send_flag = 0;
			}
			break;
		


		//获取状态数据
		case 15:
			if(mk_tof_cmd_send(dev->mac,MK_TOF_CMD_BATT_V,NULL,0))
			{
				dev->comm_state = 16;
			}
			break;
		case 16:
			if(dev->cmd_send_flag==0)
			{
				//这里同时处理连接与获取设备状态，减少获取状态代码
				if(ctrl->ctrl_type.mk_tof == BLE_MK_TOF_CONN_CTRL_CONN)
				{
					json_report_mk_tof_conn_result(BLE_CONN_SUCCESS,dev->mac,&dev->info.mk_tof.info,&dev->info.mk_tof.status);
				}
				else
				{
					json_report_mk_tof_dev_status(BLE_DEV_CMD_SUCCESS,dev->mac,&dev->info.mk_tof.status);
				}
				ble_conn_ctrl_list_del_head();
				dev->comm_state = 20;
				break;
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 15;
				dev->cmd_send_flag = 0;
			}
			break;

			
			
		case 20:
			switch(ctrl->ctrl_type.mk_tof)
			{
				case BLE_MK_TOF_CONN_CTRL_GET_STATUS:
					dev->comm_state = 15;
					break;
				case BLE_MK_TOF_CONN_CTRL_SET_ADV_PARAM:
					dev->comm_state = 30;
					break;
				case BLE_MK_TOF_CONN_CTRL_SET_SAMPLING_PARAM:
					dev->comm_state = 40;
					break;
				default:
					break;
			}
			break;


		case 30:
			{
				mk_tof_adv_param_t *adv = (mk_tof_adv_param_t*)ctrl->buf;
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.service_uuid.uuid.uuid16 = MK_TOF_USER_SERVICE_UUID;
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = MK_TOF_ADV_INTERVAL_UUID;
				if(ble_central_write_char(dev->mac,ctrl_uuid,adv->adv_interval,3))
				{
					dev->comm_state = 31;
					memcpy(dev->info.mk_tof.adv.adv_interval,adv->adv_interval,3);
				}	
			}
			break;
		case 31:
			{
				mk_tof_adv_param_t *adv = (mk_tof_adv_param_t*)ctrl->buf;
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.service_uuid.uuid.uuid16 = MK_TOF_USER_SERVICE_UUID;
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = MK_TOF_TX_POWER_UUID;
				if(ble_central_write_char(dev->mac,ctrl_uuid,(uint8_t*)&adv->tx_power,1))
				{
					dev->comm_state = 20;
					dev->info.mk_tof.adv.tx_power = adv->tx_power;
					json_report_mk_tof_cmd_result(BLE_DEV_CMD_SUCCESS,dev->mac,JSON_CMD_MK_TOF_SET_ADV_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;


		case 40:
			{
				mk_tof_sampling_param_t *param = (mk_tof_sampling_param_t*)ctrl->buf;
				if(mk_tof_cmd_send(dev->mac,MK_TOF_CMD_SET_SAMPLING_INTERVAL,param->interval,3))
				{
					dev->comm_state = 41;
				}
			}
			break;
		case 41:
			if(dev->cmd_send_flag==0)
			{
				
				mk_tof_sampling_param_t *param = (mk_tof_sampling_param_t*)ctrl->buf;
				memcpy(dev->info.mk_tof.sampling.interval,param->interval,3);
				if(mk_tof_cmd_send(dev->mac,MK_TOF_CMD_SET_PERIOD_SAMPLING_COUNT,&param->count,1))
				{
					dev->comm_state = 42;
				}
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 40;
				dev->cmd_send_flag = 0;
			}
			break;
		case 42:
			if(dev->cmd_send_flag==0)
			{
				
				mk_tof_sampling_param_t *param = (mk_tof_sampling_param_t*)ctrl->buf;
				dev->info.mk_tof.sampling.count = param->count;
				if(mk_tof_cmd_send(dev->mac,MK_TOF_CMD_SET_SAMPLING_TIME,&param->time,1))
				{
					dev->comm_state = 43;
				}
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 41;
				dev->cmd_send_flag = 0;
			}
			break;
		case 43:
			if(dev->cmd_send_flag==0)
			{
				mk_tof_sampling_param_t *param = (mk_tof_sampling_param_t*)ctrl->buf;
				dev->info.mk_tof.sampling.time = param->time;
				json_report_mk_tof_cmd_result(BLE_DEV_CMD_SUCCESS, dev->mac,JSON_CMD_MK_TOF_SET_SAMPLING_PARAM_RESULT, NULL, 0);
				ble_conn_ctrl_list_del_head();
				dev->comm_state = 20;
			}
			else if(timepassed_ms(dev->comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 42;
				dev->cmd_send_flag = 0;
			}
			break;
	}
}


static void ble_conn_mk_tof_dfu_dev_init(ble_conn_dfu_ctrl_t ctrl)
{
	memset((uint8_t*)&mk_tof_dfu_dev,0,sizeof(mk_tof_dfu_dev));
	mk_tof_dfu_dev.ctrl = ctrl;
	mk_tof_dfu_dev.passwd_vertify_flag = BLE_PASSWD_NO_VERTIFY;
}
static ble_dev_vertify_result_t ble_conn_mk_tof_vertify(void)
{
	ble_dev_vertify_result_t ret = BLE_DEV_VERTIFY_PROCESS;
	ble_dev_uuid_t ctrl_uuid;
	//刚连接上就断开
	if(ble_central_get_dev_info(mk_tof_dfu_dev.ctrl.mac)==NULL)
	{
		mk_tof_dfu_dev.error_status = BLE_MULTI_DFU_CONN_FAIL;
		return BLE_DEV_VERTIFY_FAIL;
	}
	switch(mk_tof_dfu_dev.state)
	{
		case 0:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
			if(ble_central_check_uuid(mk_tof_dfu_dev.ctrl.mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_READ)==0)
			{
				mk_tof_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;

			}
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = MK_TOF_USER_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = MK_TOF_PASSWD_VERTIFY_UUID;
			if(ble_central_check_uuid(mk_tof_dfu_dev.ctrl.mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_WRITE|ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0)
			{
				mk_tof_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;

			}
			else
			{
				if(ble_central_set_notify_state(mk_tof_dfu_dev.ctrl.mac,ctrl_uuid,1))
				{
					mk_tof_dfu_dev.state = 1;
				}
			}
			break;
		case 1:
			mk_tof_dfu_dev.passwd_vertify_flag = BLE_PASSWD_NO_VERTIFY;
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = MK_TOF_USER_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = MK_TOF_PASSWD_VERTIFY_UUID;
			if(ble_central_write_char(mk_tof_dfu_dev.ctrl.mac,ctrl_uuid,(uint8_t*)mk_tof_dfu_dev.ctrl.passwd,strlen(mk_tof_dfu_dev.ctrl.passwd)))
				mk_tof_dfu_dev.state = 2;
			mk_tof_dfu_dev.comm_timer = get_sys_time_ms();
			break;
		case 2:
			if(mk_tof_dfu_dev.passwd_vertify_flag==BLE_PASSWD_VERTIFY)
			{
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_FIRMWARE_UUID;
				if(mk_tof_read_char(mk_tof_dfu_dev.ctrl.mac,ctrl_uuid))
				{
					mk_tof_dfu_dev.state = 3;
				}
			}
			else if(mk_tof_dfu_dev.passwd_vertify_flag==BLE_PASSWD_VERTIFY_FAIL)
			{
				mk_tof_dfu_dev.error_status = BLE_MULTI_DFU_PASSWD_VERTIFY_FAIL;
				return BLE_DEV_VERTIFY_FAIL;
			}
			//命令没有回复则可能是设备类型错误导致无回复
			else if(timepassed_ms(mk_tof_dfu_dev.comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				mk_tof_dfu_dev.error_status = BLE_MULTI_DFU_PASSWD_VERTIFY_FAIL;
				return BLE_DEV_VERTIFY_FAIL;
			}
			break;
		case 3:
			if(mk_tof_dfu_dev.cmd_send_flag==0)
			{
				if(mk_tof_dfu_dev.is_mk_tof==0)
				{
					mk_tof_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
					return BLE_DEV_VERTIFY_FAIL;
				}
				return BLE_DEV_VERTIFY_SUCCESS;
			}
			else if(timepassed_ms(mk_tof_dfu_dev.comm_timer,MK_TOF_COMM_ERROR_TIMEOUT))
			{
				mk_tof_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}
			break;
	}
	return ret;
}
void ble_conn_mk_tof_dfu(void)
{
	static uint8_t state = 0;
	static uint32_t firmware_size=0;
	static uint32_t timer;
	static uint8_t init_data[NORDIC_DFU_INIT_DATA_SIZE];
	static uint8_t run_flag = 0;
	
	static struct gw_around_ble_list_t gw_ble_dev;
	static struct ble_multi_dfu_ctrl_list_t *current_multi_ctrl_dev = NULL;
	
	uint32_t init_data_size = 0;
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();

	if(ctrl  && ctrl->multi_type==BLE_CONN_MK_TOF && ctrl->ctrl_is_run )
	{
		
	}
	else
	{
		if(run_flag)
		{
			run_flag = 0;
			set_ble_dfu_flag(0);
			memset((uint8_t*)&mk_tof_dfu_dev,0,sizeof(mk_tof_dfu_dev));
		}
		state = 0;
		return ;
	}
	struct ble_conn_dev_list_t *current_ble_dev = ble_conn_dev_list_get_root();
	switch(state)
	{
		case 0:
			LOG(DLOG_INFO,"multi dfu start");
			run_flag = 1;
			
			init_data_size = ble_dfu_http_download_task(ctrl->dfu_init_data_url, DFU_BEACON_FW_PATH, DFU_DOWNLOAD_TIMEOUT);
			if(init_data_size)
			{
				LOG(DLOG_INFO,"dfu download dfu_init_data file size=%d",init_data_size);
				if(init_data_size==NORDIC_DFU_INIT_DATA_SIZE)
				{
					ble_dfu_file_read(0,init_data,NORDIC_DFU_INIT_DATA_SIZE);
				}
				else
				{
					state = 20;
					break;
				}
			}
			else
			{
				LOG(DLOG_ERR,"dfu download dfu_init_data error");
				state = 20;
				break;
			}
			
			firmware_size = ble_dfu_http_download_task(ctrl->dfu_firmware_url, DFU_BEACON_FW_PATH, DFU_DOWNLOAD_TIMEOUT);
			if(firmware_size)
			{
				LOG(DLOG_INFO,"dfu download firmware file size=%d",firmware_size);
			}
			else
			{
				state = 20;
				break;
			}
			state = 1;
			timer = get_sys_time_ms();
			break;
		case 1:
			ble_conn_multi_dfu_ctrl_list_free();
			//序列化
			for(uint8_t i=0 ; i<(ctrl->len/sizeof(ble_conn_dfu_ctrl_t)) ; i++)
			{
				ble_conn_multi_dfu_ctrl_list_add((ble_conn_dfu_ctrl_t*)(ctrl->buf+i*sizeof(ble_conn_dfu_ctrl_t)));	
			}
			timer = get_sys_time_ms();
			state = 2;
			break;
		case 2:
			if(current_ble_dev)
			{
				current_multi_ctrl_dev = ble_conn_multi_dfu_ctrl_list_find(current_ble_dev->mac);
				if(current_multi_ctrl_dev==NULL )
				{
					//当前已连接设备不在升级列表中，断连设备
					ble_conn_dev_list_del_mac(current_ble_dev->mac);
					break;
				}
				else
				{
					//设备在升级列表中，但是类型不匹配
					if(current_ble_dev->type !=BLE_CONN_MK_TOF)
					{
						ble_conn_multi_dfu_ctrl_list_set_status(current_ble_dev->mac,BLE_MULTI_DFU_TYPE_ERROR);
						ble_conn_dev_list_del_mac(current_ble_dev->mac);
					}
					else
					{
						//已有连接不需要校验设备了
						state = 8;
						set_ble_dfu_flag(1);
						ble_conn_mk_tof_dfu_dev_init(current_multi_ctrl_dev->dev);
					}
				}
			}
			else
			{
				state = 3;
				
			}
			break;
		case 3:
			timer = get_sys_time_ms();
			state = 4;
			break;
		case 4:
			//multi ctrl complete
			if(ble_conn_multi_dfu_find_need_ctrl_num()==0 || timepassed_ms(timer,BLE_CONN_WAIT_SCAN_TIMEOUT))
			{
				LOG(DLOG_INFO,"multi dfu complete");
				json_report_ble_multi_dfu_result(MULIT_DFU_COMPLETE,ble_conn_multi_dfu_ctrl_list_get_root());
				ble_conn_multi_dfu_ctrl_list_free();
				state = 0;
				ble_conn_ctrl_list_del_head();
				set_ble_dfu_flag(0);
				memset((uint8_t*)&mk_tof_dfu_dev,0,sizeof(mk_tof_dfu_dev));
				break;
			}
			//扫描到待连接的设备
			current_multi_ctrl_dev = ble_conn_multi_dfu_find_conn_dev(&gw_ble_dev);
			if(current_multi_ctrl_dev)
			{
				state = 5;
				break;
			}
			break;
		case 5:
			//发起连接
			if(get_ble_central_conn_state()==BLE_CENTRAL_DISCONNECT)
			{
				if(ble_central_connect(gw_ble_dev.conn_data))
				{
					state = 6;
					set_ble_dfu_flag(1);
				}
			}
			break;
		case 6:
			{
				ble_conn_status_t conn_status = get_ble_central_conn_state();
				if(conn_status==BLE_CENTRAL_CONNECTED)
				{
					state = 7;
					ble_conn_mk_tof_dfu_dev_init(current_multi_ctrl_dev->dev);
				}
				else if(conn_status==BLE_CENTRAL_DISCONNECT)
				{
					current_multi_ctrl_dev->status = BLE_MULTI_DFU_CONN_FAIL;
					state = 3;
					set_ble_dfu_flag(0);
					timer = get_sys_time_ms();
				}
			}
			break;
		case 7:
			{
				ble_dev_vertify_result_t ret = ble_conn_mk_tof_vertify();
				if(ret==BLE_DEV_VERTIFY_FAIL)
				{
					current_multi_ctrl_dev->status = mk_tof_dfu_dev.error_status;
					ble_central_discon_mac(current_multi_ctrl_dev->dev.mac);
					state = 9;
					timer = get_sys_time_ms();
				}
				else if(ret==BLE_DEV_VERTIFY_SUCCESS)
				{
					state = 8;
				}
			}
			break;
		case 8:
			{
				ble_dfu_param_t dfu_param;
				memcpy(dfu_param.mac,current_multi_ctrl_dev->dev.mac,6);
				memcpy(dfu_param.init_data,init_data,NORDIC_DFU_INIT_DATA_SIZE);
				dfu_param.firmware_size = firmware_size;

				dfu_param.dfu_mtu = MK_TOF_DFU_PACKET_DATA_SIZE;
				dfu_param.file_get = ble_dfu_file_read;
				set_ble_dfu_flag(1);
				ble_dfu_result_t dfu_result = ble_nordic_beacon_dfu_process(&dfu_param);
				
				if(dfu_result == BLE_DFU_SUCCESS)
				{
					if(current_ble_dev)
					{
						ble_conn_dev_list_del_mac(current_multi_ctrl_dev->dev.mac);
					}
					else
					{
						ble_central_discon_mac(current_multi_ctrl_dev->dev.mac);
					}
					ble_conn_multi_dfu_ctrl_list_del(current_multi_ctrl_dev->dev.mac);
					state = 9;
					timer = get_sys_time_ms();
				//	set_ble_dfu_flag(0);
				}
				else if(dfu_result == BLE_DFU_FAIL)
				{
					if(current_ble_dev)
					{
						ble_conn_dev_list_del_mac(current_multi_ctrl_dev->dev.mac);
					}
					else
					{
						ble_central_discon_mac(current_multi_ctrl_dev->dev.mac);
					}
					current_multi_ctrl_dev->status = BLE_MULTI_DFU_CTRL_FAIL;
					state = 9;
					timer = get_sys_time_ms();
				//	set_ble_dfu_flag(0);
				}
			}
			break;
		case 9:
			//等待连接释放完成在将dfuflag设置为0
			if(ble_central_get_dev_info(current_multi_ctrl_dev->dev.mac)==NULL)
			{
				state = 2;
				set_ble_dfu_flag(0);
				break;
			}
			if(timepassed_ms(timer,3000))
			{
				timer = get_sys_time_ms();
				ble_central_discon_mac(current_multi_ctrl_dev->dev.mac);
			}
			break;
		case 20:
			LOG(DLOG_INFO,"dfu get file fail");
			json_report_ble_multi_dfu_result(MULIT_DFU_GET_FILE_ERROR,NULL);
			ble_conn_multi_dfu_ctrl_list_free();
			state = 0;
			ble_conn_ctrl_list_del_head();
			set_ble_dfu_flag(0);
			memset((uint8_t*)&mk_tof_dfu_dev,0,sizeof(mk_tof_dfu_dev));
			break;
	}
}



