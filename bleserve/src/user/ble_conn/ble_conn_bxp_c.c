#include "ble_conn_bxp_c.h"
#include "json_msg_deal.h"
#include "ble_conn_common.h"
#include "ble_conn_dfu_common.h"
#include "ble_conn_nordic_dfu.h"
#include "ble_init.h"
#include "mbedtls/aes.h"
#include <time.h>




static const char *TAG = "bxp_c";

static mbedtls_aes_context aes_ctx;

typedef struct 
{
	uint8_t state;
	uint32_t comm_timer;
	ble_conn_dfu_ctrl_t ctrl;
	uint8_t cmd_send_flag;
	ble_dev_passwd_vertify_t passwd_vertify_flag;
	uint8_t unlock_value[16];
	char firmware_ver[20+1];
	ble_multi_dfu_status_t error_status;
}bxp_c_dfu_dev_t;

static bxp_c_dfu_dev_t bxp_c_dfu_dev;


static json_msg_result_t json_write_ble_bxp_c_conn(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	char passwd[MAX_BXP_C_PASSWD_LEN+1] = {0};
	result = cjson_string_legal_judgment(object,"passwd",passwd,0,MAX_BXP_C_PASSWD_LEN);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_CONN;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)passwd;
	ble_ctrl.len = strlen(passwd);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


static json_msg_result_t json_write_ble_bxp_c_get_info(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_GET_INFO;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_c_get_status(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_GET_STATUS;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_c_th_notify(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_TH_NOTIFY_SWITCH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&switch_value;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}



static json_msg_result_t json_write_ble_bxp_c_3axis_notify(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_3AXIS_NOTIFY_SWITCH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&switch_value;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_c_history_th_notify(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_HISTORY_TH_NOTIFY_SWITCH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&switch_value;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_c_clear_history_th(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_CLEAR_HISTORY_TH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_c_dev_close(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_DEV_CLOSE;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_c_get_sampling_rate(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_GET_TH_SAMPLING_RATE;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_c_set_sampling_rate(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	int sampling_rate;
	result = cjson_number_legal_judgment(object,"sampling_rate",&sampling_rate,MIN_BXP_C_TH_SAMPLING_RATE,MAX_BXP_C_TH_SAMPLING_RATE);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_SET_TH_SAMPLING_RATE;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&sampling_rate;
	ble_ctrl.len = 2;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_c_get_adv(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_GET_ADV_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_c_set_adv(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	bxp_c_set_adv_t param;
	int adv_interval;
	int tx_power;
	int channel;
	result = cjson_number_legal_judgment(object,"channel",&channel,0,MAX_BXP_C_ADV_CHANNEL_NUM-1);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	result = cjson_number_legal_judgment(object,"adv_interval",&adv_interval,MIN_BXP_C_ADV_INTERVAL,MAX_BXP_C_ADV_INTERVAL);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	result = cjson_number_legal_judgment(object,"tx_power",&tx_power,-128,127);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	if(bxp_c_tx_power_is_ok((int8_t)tx_power)==0)
		return JSON_MSG_VALUE_RANGE_ERROR;

	param.channel = channel;
	param.adv_interval = adv_interval;
	param.tx_power = tx_power;


	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_C;
	ble_ctrl.ctrl_type.bxp_c = BLE_BXP_C_CONN_CTRL_SET_ADV_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
void ble_conn_bxp_c_json_msg_deal(uint16_t msg_id,cJSON *object)
{
	json_msg_result_t error_code;
	if(JSON_MSG_CMD_WRITE(msg_id)==0)
		return;
	uint16_t cmd = msg_id - JSON_WRITE_CMD;
	switch(cmd)
	{
		case JSON_CMD_BXP_C_CONN:
			error_code = json_write_ble_bxp_c_conn(object);
			break;
		case JSON_CMD_BXP_C_GET_DEVINFO:
			error_code = json_write_ble_bxp_c_get_info(object);
			break;
		case JSON_CMD_BXP_C_GET_STATUS:
			error_code = json_write_ble_bxp_c_get_status(object);
			break;
		case JSON_CMD_BXP_C_TH_NOTIFY_SWITCH:
			error_code = json_write_ble_bxp_c_th_notify(object);
			break;
		case JSON_CMD_BXP_C_3AXIS_NOTIFY_SWITCH:
			error_code = json_write_ble_bxp_c_3axis_notify(object);
			break;
		case JSON_CMD_BXP_C_HISTORY_TH_NOTIFY_SWITCH:
			error_code = json_write_ble_bxp_c_history_th_notify(object);
			break;
		case JSON_CMD_BXP_C_CLEAR_HISTORY_TH:
			error_code = json_write_ble_bxp_c_clear_history_th(object);
			break;
		case JSON_CMD_BXP_C_DEV_CLOSE:
			error_code = json_write_ble_bxp_c_dev_close(object);
			break;
		case JSON_CMD_BXP_C_GET_TH_SAMPLING_RATE:
			error_code = json_write_ble_bxp_c_get_sampling_rate(object);
			break;
		case JSON_CMD_BXP_C_SET_TH_SAMPLING_RATE:
			error_code = json_write_ble_bxp_c_set_sampling_rate(object);
			break;
		case JSON_CMD_BXP_C_GET_ADV_PARAM:
			error_code = json_write_ble_bxp_c_get_adv(object);
			break;
		case JSON_CMD_BXP_C_SET_ADV_PARAM:
			error_code = json_write_ble_bxp_c_set_adv(object);
			break;
		default:
			return;
	}
	json_msg_write_resp(msg_id,error_code);
}


static void json_report_bxp_c_conn_result(ble_dev_conn_result_t result,esp_bd_addr_t mac,bxp_c_dev_info_t *ble_info,bxp_c_dev_status_t *ble_status)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_C_CONN_RESULT))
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
			cJSON_AddNumberToObject(data,"sensor_status",ble_info->sensor_status);

			cJSON_AddNumberToObject(data,"battery_level",ble_status->batt_level);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_bxp_c_dev_info(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_c_dev_info_t *ble_info)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_C_DEVINFO))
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
			cJSON_AddNumberToObject(data,"sensor_status",ble_info->sensor_status);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_bxp_c_dev_status(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_c_dev_status_t *ble_status)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_C_STATUS))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);

		if(result==BLE_DEV_CMD_SUCCESS )
		{
			cJSON_AddNumberToObject(data,"battery_level",ble_status->batt_level);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_bxp_c_cmd_result(ble_dev_cmd_result_t result,esp_bd_addr_t mac,uint16_t json_cmd,uint8_t *buf,uint8_t len)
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
				case JSON_CMD_BXP_C_GET_TH_SAMPLING_RATE_RESULT:
					cJSON_AddNumberToObject(data,"sampling_rate",*((uint16_t*)buf));
					break;
			}
		}

	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_bxp_c_get_adv_result(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_c_adv_channel_param_t *param)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_C_GET_ADV_PARAM_RESULT))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);
		
		if(result==BLE_DEV_CMD_SUCCESS && param)
		{
			cJSON *adv_array = cJSON_CreateArray();
			cJSON_AddItemToObject(data,"adv_param",adv_array);
			for(uint8_t i=0 ; i<MAX_BXP_C_ADV_CHANNEL_NUM ; i++)
			{
				cJSON *adv_object = cJSON_CreateObject();
				cJSON_AddNumberToObject(adv_object,"channel",i);
				cJSON_AddNumberToObject(adv_object,"channel_type",param[i].adv_type);
				if(param[i].adv_type!=BXP_C_ADV_DISABLE)
				{
					cJSON_AddNumberToObject(adv_object,"trigger_type",param[i].trigger_type);
					cJSON_AddNumberToObject(adv_object,"adv_interval",param[i].adv_interval);
					cJSON_AddNumberToObject(adv_object,"tx_power",param[i].tx_power);
				}
				cJSON_AddItemToArray(adv_array,adv_object);
			}
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}


static void json_report_bxp_c_3axis_data(esp_bd_addr_t mac,bxp_c_3axis_data_t *axis_data)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_C_3AXIS_NOTIFY))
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

static void json_report_bxp_c_th_data(esp_bd_addr_t mac,bxp_c_th_t *th)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_C_TH_NOTIFY))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);

		sprintf(tempstr,"%1.1f",(float)th->temperature/10);
		cJSON_AddRawToObject(data,"temperature",tempstr);
		sprintf(tempstr,"%1.1f",(float)th->humidity/10);
		cJSON_AddRawToObject(data,"humidity",tempstr);
	}
	else
		return;
	json_print_send_send_cmn(&root);
}
static void json_report_bxp_c_history_th_data(esp_bd_addr_t mac,bxp_c_history_th_t *history)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_C_HISTORY_TH_NOTIFY))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);

		struct tm dev_time;
		dev_time.tm_year = BXP_C_TIME_YEAR_OFFSET+history->year-1900;
		dev_time.tm_mon = history->mon-1;
		dev_time.tm_mday = history->day;
		dev_time.tm_hour = history->hour;
		dev_time.tm_min = history->min;
		dev_time.tm_sec = history->sec;
		uint32_t timestamp = mktime(&dev_time);
		cJSON_AddNumberToObject(data,"timestamp",timestamp);

		sprintf(tempstr,"%1.1f",(float)history->temperature/10);
		cJSON_AddRawToObject(data,"temperature",tempstr);
		sprintf(tempstr,"%1.1f",(float)history->humidity/10);
		cJSON_AddRawToObject(data,"humidity",tempstr);
	}
	else
		return;
	json_print_send_send_cmn(&root);
}




static void bxp_c_conn_cmd_rsp_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	struct ble_conn_dev_list_t * dev =  ble_conn_dev_list_find_mac_and_type(mac,BLE_CONN_BXP_C);
	if(dev==NULL)
		return;

	dev->conn_timeout_timer = get_sys_time_ms();


	uint16_t uuid16 = get_ble_uuid128_uuid16_offset(uuid.char_uuid.uuid.uuid128);
	switch(uuid16)
	{
		case BXP_C_COMM_CMD_NOTIFY_UUID:
			if(len<MIN_BXP_C_COMM_CMD_LEN)
				return;
			bxp_c_cmd_format_t *rsp = (bxp_c_cmd_format_t*)buf;
			if(len != (rsp->len+MIN_BXP_C_COMM_CMD_LEN))
				return;
			switch(rsp->cmd)
			{
				case BXP_C_CMD_DEV_CLOSE:
					json_report_bxp_c_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_C_DEV_CLOSE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
					break;
				case BXP_C_CMD_CLEAR_HISTORY_TH:
					json_report_bxp_c_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_C_CLEAR_HISTORY_TH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
					break;
				case BXP_C_CMD_READ_SENSOR_STATE:
					{
						bxp_c_sensor_status_t *status = (bxp_c_sensor_status_t*)rsp->data;
						dev->info.bxp_c.info.sensor_status = status->sensor_status;
						LOG(DLOG_INFO,"sensor status=%d",dev->info.bxp_c.info.sensor_status);
					}
					break;
				case BXP_C_CMD_READ_TH_SAMPLING_RATE:
					{
						uint16_t sampling_rate = *((uint16_t *)rsp->data);
						sampling_rate = mk_htons(sampling_rate);
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_C_GET_TH_SAMPLING_RATE_RESULT,(uint8_t*)&sampling_rate,2);
						ble_conn_ctrl_list_del_head();
					}
					break;
				case BXP_C_CMD_WRITE_TH_SAMPLING_RATE:
					json_report_bxp_c_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_C_SET_TH_SAMPLING_RATE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
					break;
				case BXP_C_CMD_READ_TRIGGER_TYPE:
					dev->info.bxp_c.adv[dev->info.bxp_c.adv_channel].trigger_type = rsp->data[0];
					break;	
				case BXP_C_CMD_READ_3AXIS_PARAM:
					dev->info.bxp_c.axis_param = *((bxp_c_3axis_param_t*)rsp->data);
					break;
			}
			//收到应答，命令发送完成
			dev->cmd_send_flag = 0;
			break;
		case BXP_C_TH_NOTIFY_UUID:
			{
				bxp_c_th_t *data = (bxp_c_th_t*)buf;
				data->temperature = mk_htons(data->temperature);
				data->humidity = mk_htons(data->humidity);
				json_report_bxp_c_th_data(mac,data);
			}
			break;
		case BXP_C_HISTORY_TH_NOTIFY_UUID:
			{
				bxp_c_history_th_t *data = (bxp_c_history_th_t*)buf;
				data->temperature = mk_htons(data->temperature);
				data->humidity = mk_htons(data->humidity);
				json_report_bxp_c_history_th_data(mac,data);
			}
			break;
		case BXP_C_3AXIS_NOTIFY_UUID:
			{
				bxp_c_3axis_data_t *data = (bxp_c_3axis_data_t*)buf;
				data->x_axis_data = mk_htons(data->x_axis_data);
				data->y_axis_data = mk_htons(data->y_axis_data);
				data->z_axis_data = mk_htons(data->z_axis_data);
				if(dev->info.bxp_c.axis_param.full_scale>BXP_C_3AXIS_16G)
				{
					dev->info.bxp_c.axis_param.full_scale = 0;
				}
				data->x_axis_data = data->x_axis_data/BXP_C_3AXIS_DATA_OFFSET*bxp_c_3axis_unit[dev->info.bxp_c.axis_param.full_scale];
				data->y_axis_data = data->y_axis_data/BXP_C_3AXIS_DATA_OFFSET*bxp_c_3axis_unit[dev->info.bxp_c.axis_param.full_scale];
				data->z_axis_data = data->z_axis_data/BXP_C_3AXIS_DATA_OFFSET*bxp_c_3axis_unit[dev->info.bxp_c.axis_param.full_scale];
				json_report_bxp_c_3axis_data(mac,data);
			}
			break;
	}
}
					

static uint8_t bxp_c_cmd_send(esp_bd_addr_t mac,uint8_t cmd_flag,uint8_t *buf,uint8_t len)
{
	ble_dev_uuid_t ctrl_uuid;
	uint8_t cmd_buf[MAX_BLE_WRITE_DATA_LEN];
	
	ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
	memcpy(ctrl_uuid.service_uuid.uuid.uuid128,bxp_c_user_service_uuid,ESP_UUID_LEN_128);
	ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
	ble_uuid128_change_uuid16_offset(bxp_c_user_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,BXP_C_COMM_CMD_WRITE_UUID);
			
	cmd_buf[0] = BXP_C_COMM_CMD_MASTER_HEAD;
	cmd_buf[1] = cmd_flag;
	cmd_buf[2] = 0x00; //固定为0X00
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
		if(memcmp(bxp_c_dfu_dev.ctrl.mac,mac,6)==0)
		{
			bxp_c_dfu_dev.cmd_send_flag = 1;
			bxp_c_dfu_dev.comm_timer = get_sys_time_ms();
		}
		
		LOG(DLOG_INFO,"cmd send success");
	}
	return result;
	
}
static void bxp_c_dfu_read_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	if(memcmp(bxp_c_dfu_dev.ctrl.mac,mac,6)!=0)
		return ;

	

	if(uuid.char_uuid.len == ESP_UUID_LEN_16)
	{
		switch(uuid.char_uuid.uuid.uuid16)
		{
			case BLE_DEV_INFO_FIRMWARE_UUID:
				{
					memset(bxp_c_dfu_dev.firmware_ver,0,sizeof(bxp_c_dfu_dev.firmware_ver));
					memcpy(bxp_c_dfu_dev.firmware_ver,buf,len);
				}
				break;
			default:
				break;
		}
	}
	else if(uuid.char_uuid.len == ESP_UUID_LEN_128)
	{
		uint16_t uuid16 = get_ble_uuid128_uuid16_offset(uuid.char_uuid.uuid.uuid128);
		switch(uuid16)
		{
			case EDDYSTONE_LOCK_READ_UUID16:
				if(buf[0])
				{
					bxp_c_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY;
				}
				else
				{
					bxp_c_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
				}
				break;
			case EDDYSTONE_LOCK_VALUE_UUID16:
				memcpy(bxp_c_dfu_dev.unlock_value,buf,16);
				break;
		}
	}
	bxp_c_dfu_dev.cmd_send_flag = 0;	
}

static void bxp_c_conn_read_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	struct ble_conn_dev_list_t * dev =	ble_conn_dev_list_find_mac_and_type(mac,BLE_CONN_BXP_C);
	if(dev==NULL)
		return;
	
	if(uuid.char_uuid.len == ESP_UUID_LEN_16)
	{
		switch(uuid.char_uuid.uuid.uuid16)
		{
			case BLE_DEV_INFO_PRODUCT_MODEL_UUID:
				memset(dev->info.bxp_c.info.product_model,0,sizeof(dev->info.bxp_c.info.product_model));
				memcpy(dev->info.bxp_c.info.product_model,buf,len);
				break;
			case BLE_DEV_INFO_FIRMWARE_UUID:
				memset(dev->info.bxp_c.info.firmware_ver,0,sizeof(dev->info.bxp_c.info.firmware_ver));
				memcpy(dev->info.bxp_c.info.firmware_ver,buf,len);
				break;
			case BLE_DEV_INFO_HARDWARE_UUID:
				memset(dev->info.bxp_c.info.hardware_ver,0,sizeof(dev->info.bxp_c.info.hardware_ver));
				memcpy(dev->info.bxp_c.info.hardware_ver,buf,len);
				break;
			case BLE_DEV_INFO_SOFTWARE_UUID:
				memset(dev->info.bxp_c.info.software_ver,0,sizeof(dev->info.bxp_c.info.software_ver));
				memcpy(dev->info.bxp_c.info.software_ver,buf,len);
				break;
			case BLE_DEV_INFO_COMPANY_NAME_UUID:
				memset(dev->info.bxp_c.info.company_name,0,sizeof(dev->info.bxp_c.info.company_name));
				memcpy(dev->info.bxp_c.info.company_name,buf,len);
				break;
			case BLE_DEV_BATT_LEVEL_UUID:
				dev->info.bxp_c.status.batt_level = buf[0];
				break;
		}
	}
	else if(uuid.char_uuid.len == ESP_UUID_LEN_128)
	{
		uint16_t uuid16 = get_ble_uuid128_uuid16_offset(uuid.char_uuid.uuid.uuid128);
		switch(uuid16)
		{
			case BXP_C_ADV_CHANNEL_STATUS_UUID:
				for(uint8_t i=0 ; i<MAX_BXP_C_ADV_CHANNEL_NUM ; i++)
				{
					dev->info.bxp_c.adv[i].adv_type = buf[i];
				}
				break;
			case EDDYSTONE_ADV_INTERVAL_UUID16:
				{
					uint16_t interval = *((uint16_t*)buf);
					dev->info.bxp_c.adv[dev->info.bxp_c.adv_channel].adv_interval = mk_htons(interval);
				}
				break;
			case EDDYSTONE_TX_POWER_UUID16:
				dev->info.bxp_c.adv[dev->info.bxp_c.adv_channel].tx_power = buf[0];
				break;
			case EDDYSTONE_LOCK_READ_UUID16:
				LOG(DLOG_INFO,"BXP-C lock state=%d",buf[0]);
				if(buf[0])
				{
					dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY;
				}
				else
				{
					dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
				}
				break;
			case EDDYSTONE_LOCK_VALUE_UUID16:
				memcpy(dev->info.bxp_c.unlock_value,buf,16);
				break;
		}
	}
	dev->cmd_send_flag = 0;
	dev->conn_timeout_timer = get_sys_time_ms();
}
static uint8_t bxp_c_read_char(esp_bd_addr_t mac,ble_dev_uuid_t uuid)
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
		if(memcmp(bxp_c_dfu_dev.ctrl.mac,mac,6)==0)
		{
			bxp_c_dfu_dev.cmd_send_flag = 1;
			bxp_c_dfu_dev.comm_timer = get_sys_time_ms();
		}
		return 1;
	}
	else
		return 0;
	
}

void ble_conn_bxp_c_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param)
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
					if(dev->type == BLE_CONN_BXP_C)
					{
						LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON err disc");
						json_report_ble_conn_discon(dev->mac,BLE_DISC_REASON_UNKNOW);

						//删除蓝牙连接设备列表中的设备
						ble_conn_dev_list_del_mac(dev->mac);

						//if ctrl no complete but discon, conn ctrl not del,so need del
						struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run(param->discon.mac,BLE_CONN_BXP_C);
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
					struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->discon.mac,BLE_CONN_BXP_C);
					if(ctrl==NULL || (ctrl && ctrl->ctrl_type.bxp_c!=BLE_BXP_C_CONN_CTRL_CONN))
						return;
					LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON deal ctrl");
					//连接失败处理,主动断开连接不会进入这里

					json_report_bxp_c_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
				}
			}
			break;
		case BLE_CENTRAL_EVENT_SRVC_DIS_CMPL:

			break;
		case BLE_CENTRAL_EVENT_MTU_UPDATE:
			{	//以MTU配置完成认为链接成功
				struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->mtu.mac,BLE_CONN_BXP_C);
				if(ctrl==NULL || (ctrl  &&  ctrl->ctrl_type.bxp_c!=BLE_BXP_C_CONN_CTRL_CONN))
					return;
				LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_MTU_UPDATE");
				ble_conn_dev_list_add(ctrl->type,ctrl->mac);
			}
			break;
		case BLE_CENTRAL_EVENT_READ:
			bxp_c_conn_read_deal(param->read.mac,param->read.uuid,param->read.data,param->read.len);
			bxp_c_dfu_read_deal(param->read.mac,param->read.uuid,param->read.data,param->read.len);
			break;
		case BLE_CENTRAL_EVENT_WRITE:
			break;
		case BLE_CENTRAL_EVENT_NOTIFY:
			if(memcmp(param->notify.uuid.service_uuid.uuid.uuid128,ble_dfu_service_uuid,ESP_UUID_LEN_128)==0)
			{
				if(memcmp(bxp_c_dfu_dev.ctrl.mac,param->notify.mac,6)!=0)
					return;
				nordic_dfu_resp_deal(param->notify.data,param->notify.len);
				//后续不用处理了
				return;
			}
			bxp_c_conn_cmd_rsp_deal(param->notify.mac,param->notify.uuid,param->notify.data,param->notify.len);		
			break;
	}
}




void ble_conn_bxp_c_ctrl_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl!=NULL && ctrl->type==BLE_CONN_BXP_C)
	{
	}
	else
		return;
		
	switch(ctrl->ctrl_type.bxp_c)
	{
		case BLE_BXP_C_CONN_CTRL_CONN:
		/*	if(get_ble_scan_state()==0)
			{
				json_report_bxp_c_conn_result(BLE_CONN_FALSE_BLE_CLOSE,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}*/
			if(ble_conn_dev_list_find_mac(ctrl->mac))
			{
				json_report_bxp_c_conn_result(BLE_CONN_FALSE_DEV_CONNECTED,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}
			if(ble_conn_dev_list_num()>=MAX_BLE_CENTRAL_CONN_NUM)
			{
				json_report_bxp_c_conn_result(BLE_CONN_FALSE_GW_MAX_CONN,ctrl->mac,NULL,NULL);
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
					json_report_bxp_c_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,ctrl->mac,NULL,NULL);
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
						json_report_bxp_c_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_ERR,"ble_central_connect ret=0");
					}
				}
				break;
			}
			break;
		case BLE_BXP_C_CONN_CTRL_GET_INFO:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_C)
					{
						json_report_bxp_c_dev_info(BLE_DEV_CMD_SUCCESS,ctrl->mac,&ble_dev->info.bxp_c.info);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_c_dev_info(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_INFO,"ble not support");
					}
				}
				else
				{
					json_report_bxp_c_dev_info(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble not connect");
				}	
			}
			break;
		case BLE_BXP_C_CONN_CTRL_GET_STATUS:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_C)
					{
						//等待处理
					}
					else
					{
						json_report_bxp_c_dev_status(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_INFO,"ble not support");
					}
				}
				else
				{
					json_report_bxp_c_dev_status(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble not connect");
				}	
			}
			break;
		case BLE_BXP_C_CONN_CTRL_TH_NOTIFY_SWITCH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_C)
					{
						ble_dev_uuid_t ctrl_uuid;
						ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
						memcpy(ctrl_uuid.service_uuid.uuid.uuid128,bxp_c_user_service_uuid,ESP_UUID_LEN_128);
						ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
						ble_uuid128_change_uuid16_offset(bxp_c_user_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,BXP_C_TH_NOTIFY_UUID);
						
						ble_central_set_notify_state(ctrl->mac, ctrl_uuid, ctrl->buf[0]);
						
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_BXP_C_TH_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_C_TH_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_c_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_C_TH_NOTIFY_SWITCH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;

		case BLE_BXP_C_CONN_CTRL_3AXIS_NOTIFY_SWITCH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_C)
					{
						ble_dev_uuid_t ctrl_uuid;
						ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
						memcpy(ctrl_uuid.service_uuid.uuid.uuid128,bxp_c_user_service_uuid,ESP_UUID_LEN_128);
						ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
						ble_uuid128_change_uuid16_offset(bxp_c_user_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,BXP_C_3AXIS_NOTIFY_UUID);
						
						ble_central_set_notify_state(ctrl->mac, ctrl_uuid, ctrl->buf[0]);
						
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_BXP_C_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_C_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_c_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_C_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_C_CONN_CTRL_HISTORY_TH_NOTIFY_SWITCH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_C)
					{
						ble_dev_uuid_t ctrl_uuid;
						ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
						memcpy(ctrl_uuid.service_uuid.uuid.uuid128,bxp_c_user_service_uuid,ESP_UUID_LEN_128);
						ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
						ble_uuid128_change_uuid16_offset(bxp_c_user_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,BXP_C_HISTORY_TH_NOTIFY_UUID);
						
						ble_central_set_notify_state(ctrl->mac, ctrl_uuid, ctrl->buf[0]);
						
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_BXP_C_HISTORY_TH_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_C_HISTORY_TH_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_c_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_C_HISTORY_TH_NOTIFY_SWITCH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_C_CONN_CTRL_CLEAR_HISTORY_TH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_C)
					{
						bxp_c_cmd_send(ble_dev->mac,BXP_C_CMD_CLEAR_HISTORY_TH,NULL,0);
					}
					else
					{
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_C_CLEAR_HISTORY_TH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_c_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_C_CLEAR_HISTORY_TH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_C_CONN_CTRL_DEV_CLOSE:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_C)
					{
						bxp_c_cmd_send(ble_dev->mac,BXP_C_CMD_DEV_CLOSE,NULL,0);
					}
					else
					{
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_C_DEV_CLOSE_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_c_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_C_DEV_CLOSE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_C_CONN_CTRL_GET_TH_SAMPLING_RATE:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_C)
					{
						bxp_c_cmd_send(ble_dev->mac,BXP_C_CMD_READ_TH_SAMPLING_RATE,NULL,0);
					}
					else
					{
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_C_GET_TH_SAMPLING_RATE_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_c_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_C_GET_TH_SAMPLING_RATE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_C_CONN_CTRL_SET_TH_SAMPLING_RATE:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_C)
					{
						uint16_t sampling_rate = *((uint16_t*)ctrl->buf);
						sampling_rate = mk_htons(sampling_rate);
						bxp_c_cmd_send(ble_dev->mac,BXP_C_CMD_WRITE_TH_SAMPLING_RATE,(uint8_t*)&sampling_rate,2);
					}
					else
					{
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_C_SET_TH_SAMPLING_RATE_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_c_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_C_SET_TH_SAMPLING_RATE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_C_CONN_CTRL_GET_ADV_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_C)
					{
						json_report_bxp_c_get_adv_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,ble_dev->info.bxp_c.adv);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_c_get_adv_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_c_get_adv_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_C_CONN_CTRL_SET_ADV_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				bxp_c_set_adv_t *set_adv = (bxp_c_set_adv_t*)ctrl->buf;
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_C)
					{
						//通道未使能
						if(ble_dev->info.bxp_c.adv[set_adv->channel].adv_type==BXP_C_ADV_DISABLE)
						{
							json_report_bxp_c_cmd_result(BLE_DEV_CMD_CHANNEL_NO_SUPPORT,ctrl->mac,JSON_CMD_BXP_C_SET_ADV_PARAM_RESULT,NULL,0);
							ble_conn_ctrl_list_del_head();
						}
					}
					else
					{
						json_report_bxp_c_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_C_SET_ADV_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{

					json_report_bxp_c_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_C_SET_ADV_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		default:
			break;
	}
}
void ble_conn_bxp_c_wait_scan_conn_deal(void)
{
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
	if(current==NULL)
		return;
	//设备类型不对，命令类型不对，设备正在连接都直接退出
	if(current->type!=BLE_CONN_BXP_C || current->ctrl_type.bxp_c!= BLE_BXP_C_CONN_CTRL_CONN || current->ctrl_is_run==0 || current->is_connecting)
		return ;


	//未连接，且等待扫描超时
	if(timepassed_ms(current->timer,BLE_CONN_WAIT_SCAN_TIMEOUT))
	{
		json_report_bxp_c_conn_result(BLE_CONN_FALSE_DEV_NOT_FOUND,current->mac,NULL,NULL);
		ble_conn_ctrl_list_del_head();
		return;
	}
			//设备被扫描到，发起连接
	struct gw_around_ble_list_t ble_dev;
	if(gw_around_ble_list_find_mac(current->mac,&ble_dev) )
	{
		if(ble_dev.connectable==0)
		{
			json_report_bxp_c_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,current->mac,NULL,NULL);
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
				json_report_bxp_c_conn_result(BLE_CONN_FALSE_CONN_FAIL,current->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_ERR,"ble_central_connect ret=0");
			}
			
		}
	}
}

void ble_conn_bxp_c_cmd_timeout_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl==NULL)
		return ;
	if(ctrl->type==BLE_CONN_BXP_C && ctrl->ctrl_is_run && timepassed_ms(ctrl->timer,BXP_C_COMM_ERROR_TIMEOUT))
	{
		uint16_t  mqtt_cmd=0;
		switch(ctrl->ctrl_type.bxp_c)
		{
			case BLE_BXP_C_CONN_CTRL_GET_TH_SAMPLING_RATE:
				mqtt_cmd = JSON_CMD_BXP_C_GET_TH_SAMPLING_RATE_RESULT;
				break;
			case BLE_BXP_C_CONN_CTRL_SET_TH_SAMPLING_RATE:
				mqtt_cmd = JSON_CMD_BXP_C_SET_TH_SAMPLING_RATE_RESULT;
				break;
			case BLE_BXP_C_CONN_CTRL_DEV_CLOSE:
				mqtt_cmd = JSON_CMD_BXP_C_DEV_CLOSE_RESULT;
				break;
			default:
				return ;
				break;
		}
		json_report_bxp_c_cmd_result(BLE_DEV_CMD_NOT_RESP,ctrl->mac,mqtt_cmd,ctrl->buf,ctrl->len);
		ble_conn_ctrl_list_del_head();
	}
}

void ble_conn_bxp_c_comm_deal(void)
{
	//看命令列表头是否是bxp-c的命令
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl && ctrl->type==BLE_CONN_BXP_C && ctrl->ctrl_is_run)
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
			LOG(DLOG_INFO,"ble_bxp_c_comm_process start deal");
			dev->comm_state = 1;
			break;
		case 1:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
			if(ble_central_check_uuid(dev->mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_READ)==0)
			{
				json_report_bxp_c_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return;
			}
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_PRODUCT_MODEL_UUID;
			bxp_c_read_char(dev->mac,ctrl_uuid);

			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_FIRMWARE_UUID;
			bxp_c_read_char(dev->mac,ctrl_uuid);

			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_HARDWARE_UUID;
			bxp_c_read_char(dev->mac,ctrl_uuid);

			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
			bxp_c_read_char(dev->mac,ctrl_uuid);

			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_COMPANY_NAME_UUID;
			bxp_c_read_char(dev->mac,ctrl_uuid);
			dev->comm_state = 2;
			dev->comm_timer = get_sys_time_ms();
			break;
		case 2:
			if(strlen(dev->info.bxp_c.info.firmware_ver))
			{
				if(strstr(dev->info.bxp_c.info.firmware_ver,BXP_C_IDENTIFY))
				{
					ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
					memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
					ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
					ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_LOCK_READ_UUID16);
					if(bxp_c_read_char(dev->mac,ctrl_uuid))
					{
						dev->comm_state = 3;
						break;
					}
				}
				else
				{
					json_report_bxp_c_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
					ble_conn_dev_list_del_mac(dev->mac);
					return;
				}
			}
			else if(timepassed_ms(dev->comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 1;
				dev->cmd_send_flag = 0;
			}
			break;
		case 3:
			if(dev->cmd_send_flag==0)
			{
				if(dev->passwd_vertify_flag==BLE_PASSWD_VERTIFY_FAIL)
				{
					//需要验证密码但是无密码
					if(ctrl->len==0)
					{
						json_report_bxp_c_conn_result(BLE_CONN_FALSE_PASSWD_VERIFY_ERROR,ctrl->mac,NULL,NULL);
						ble_conn_ctrl_list_del_head();
						ble_conn_dev_list_del_mac(dev->mac);
						return;
					}
					ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
					memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
					ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
					ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_LOCK_VALUE_UUID16);
					if(bxp_c_read_char(dev->mac,ctrl_uuid))
					{
						dev->comm_state = 4;
					}
				}
				else if(dev->passwd_vertify_flag==BLE_PASSWD_VERTIFY)
				{
					dev->comm_state = 6;
				}
			}
			else if(timepassed_ms(dev->comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 2;
				dev->cmd_send_flag = 0;
			}
			break;
		case 4:
			if(dev->cmd_send_flag==0)
			{
				uint8_t bxp_c_key[16];
				memset(bxp_c_key,0xff,16);
				memcpy(bxp_c_key,ctrl->buf,ctrl->len);
				mbedtls_aes_setkey_enc(&aes_ctx,bxp_c_key,128);
				uint8_t encrypt_data[16];
				mbedtls_aes_crypt_ecb(&aes_ctx,MBEDTLS_AES_ENCRYPT,dev->info.bxp_c.unlock_value,encrypt_data);
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
				memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
				ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_LOCK_VALUE_UUID16);
					
				if(ble_central_write_char(dev->mac,ctrl_uuid,encrypt_data,16))
				{
					dev->comm_state = 5;
				}
			}
			else if(timepassed_ms(dev->comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 3;
				dev->cmd_send_flag = 0;
			}
			break;
		case 5:
			{
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
				memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
				ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_LOCK_READ_UUID16);
				if(bxp_c_read_char(dev->mac,ctrl_uuid))
				{
					dev->comm_state = 6;
				}
			}
			break;
		case 6:
			if(dev->cmd_send_flag==0)
			{
				if(dev->passwd_vertify_flag==BLE_PASSWD_VERTIFY_FAIL)
				{
					json_report_bxp_c_conn_result(BLE_CONN_FALSE_PASSWD_VERIFY_ERROR,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
					ble_conn_dev_list_del_mac(dev->mac);
					return;
				}
				dev->comm_state = 7;
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
				memcpy(ctrl_uuid.service_uuid.uuid.uuid128,bxp_c_user_service_uuid,ESP_UUID_LEN_128);
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
				ble_uuid128_change_uuid16_offset(bxp_c_user_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,BXP_C_COMM_CMD_NOTIFY_UUID);
				int ret = ble_central_set_notify_state(dev->mac,ctrl_uuid,1);
				LOG(DLOG_INFO,"set notify ret=%d",ret);
			}
			break;
		case 7:
			if(bxp_c_cmd_send(dev->mac,BXP_C_CMD_READ_SENSOR_STATE,NULL,0))
			{
				dev->comm_state = 8;
			}
			break;
		case 8:
			if(dev->cmd_send_flag==0)
			{
				struct tm current_time;
				get_utc_time(&current_time);
				if(current_time.tm_year<BXP_C_TIME_YEAR_OFFSET)
				{
					dev->comm_state = 9;
					break;
				}
				bxp_c_syn_time_t syn_time;
				syn_time.year = current_time.tm_year-BXP_C_TIME_YEAR_OFFSET;
				syn_time.mon = current_time.tm_mon;
				syn_time.day = current_time.tm_mday;
				syn_time.hour = current_time.tm_hour;
				syn_time.min = current_time.tm_min;
				syn_time.sec = current_time.tm_sec;
				if(bxp_c_cmd_send(dev->mac,BXP_C_CMD_SYN_TIME,(uint8_t*)&syn_time,sizeof(syn_time)))
				{
					dev->comm_state = 9;
				}
			}
			else if(timepassed_ms(dev->comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 7;
				dev->cmd_send_flag = 0;
			}
			break;
		case 9:
			if(dev->cmd_send_flag==0 && bxp_c_cmd_send(dev->mac,BXP_C_CMD_READ_3AXIS_PARAM,NULL,0))
			{
				dev->comm_state = 10;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 8;
				dev->cmd_send_flag = 0;
			}
			break;



		//获取广播数据
		case 10:
			if(dev->cmd_send_flag==0)
			{
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
				memcpy(ctrl_uuid.service_uuid.uuid.uuid128,bxp_c_user_service_uuid,ESP_UUID_LEN_128);
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
				ble_uuid128_change_uuid16_offset(bxp_c_user_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,BXP_C_ADV_CHANNEL_STATUS_UUID);
				if(bxp_c_read_char(dev->mac,ctrl_uuid))
				{
					dev->comm_state = 11;
				}
			}
			else if(timepassed_ms(dev->comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 9;
				dev->cmd_send_flag = 0;
			}
			break;
		
		case 11:
			if(dev->cmd_send_flag==0)
			{
				for(; dev->info.bxp_c.adv_channel<MAX_BXP_C_ADV_CHANNEL_NUM ;dev->info.bxp_c.adv_channel++)
				{
					LOG(DLOG_INFO,"dev->info.bxp_c.adv_channel=%d,en=%d",dev->info.bxp_c.adv_channel,dev->info.bxp_c.adv[dev->info.bxp_c.adv_channel].adv_type);
					if(dev->info.bxp_c.adv[dev->info.bxp_c.adv_channel].adv_type!=BXP_C_ADV_DISABLE)
					{
						dev->comm_state = 12;
						break;
					}
				}
				if(dev->info.bxp_c.adv_channel==MAX_BXP_C_ADV_CHANNEL_NUM)
					dev->comm_state = 16;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 10;
				dev->cmd_send_flag = 0;
			}
			break;
		case 12:
			//选择SLOT
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
			memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
			ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_ADV_ACTIVE_SLOT);
			if(ble_central_write_char(dev->mac,ctrl_uuid,&dev->info.bxp_c.adv_channel,1))
			{
				dev->comm_state = 13;
			}
			break;

		case 13:
			{
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
				memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
				ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_ADV_INTERVAL_UUID16);
				if(bxp_c_read_char(dev->mac,ctrl_uuid))
				{
					dev->comm_state = 14;
				}
			}
			break;
		case 14:
			if(dev->cmd_send_flag==0)
			{
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
				memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
				ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_TX_POWER_UUID16);
				if(bxp_c_read_char(dev->mac,ctrl_uuid))
				{
					dev->comm_state = 15;
				}
			}
			else if(timepassed_ms(dev->comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 13;
				dev->cmd_send_flag = 0;
			}
			break;
		case 15:
			if(dev->cmd_send_flag==0 && bxp_c_cmd_send(dev->mac,BXP_C_CMD_READ_TRIGGER_TYPE,NULL,0))
			{
				dev->comm_state = 16;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 14;
				dev->cmd_send_flag = 0;
			}
			break;
		case 16:
			if(dev->cmd_send_flag==0)
			{
				dev->info.bxp_c.adv_channel++;
				if(dev->info.bxp_c.adv_channel<MAX_BXP_C_ADV_CHANNEL_NUM)
				{
					dev->comm_state = 11;
				}
				else
					dev->comm_state = 17;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 15;
				dev->cmd_send_flag = 0;
			}
			break;
		case 17:
			dev->comm_state = 20;
			break;


		//获取设备状态数据	
		case 20:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_BATT_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_BATT_LEVEL_UUID;
			if(bxp_c_read_char(dev->mac,ctrl_uuid))
			{
				dev->comm_state = 21;
			}
			break;
		case 21:
			if(dev->cmd_send_flag==0)
			{
				//这里同时处理连接与获取设备状态，减少获取状态代码
				if(ctrl->ctrl_type.bxp_c == BLE_BXP_C_CONN_CTRL_CONN)
				{
					json_report_bxp_c_conn_result(BLE_CONN_SUCCESS,dev->mac,&dev->info.bxp_c.info,&dev->info.bxp_c.status);
				}
				else
				{
					json_report_bxp_c_dev_status(BLE_DEV_CMD_SUCCESS,dev->mac,&dev->info.bxp_c.status);
				}
				ble_conn_ctrl_list_del_head();
				dev->comm_state = 30;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 21;
				dev->cmd_send_flag = 0;
			}
			break;

			

			
		case 30:
			switch(ctrl->ctrl_type.bxp_c)
			{
				case BLE_BXP_C_CONN_CTRL_GET_STATUS:
					dev->comm_state = 20;
					break;
				case BLE_BXP_C_CONN_CTRL_SET_ADV_PARAM:
					dev->comm_state = 40;
					break;
				default:
					break;
			}
			break;
			

		case 40:
			{
				bxp_c_set_adv_t *set_adv = (bxp_c_set_adv_t*)ctrl->buf;
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
				memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
				ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_ADV_ACTIVE_SLOT);
				if(ble_central_write_char(dev->mac,ctrl_uuid,&set_adv->channel,1))
				{
					dev->comm_state = 41;
				}	
			}
			break;
		case 41:
			{
				bxp_c_set_adv_t *set_adv = (bxp_c_set_adv_t*)ctrl->buf;
				uint16_t interval = mk_htons(set_adv->adv_interval);
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
				memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
				ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_ADV_INTERVAL_UUID16);
				if(ble_central_write_char(dev->mac,ctrl_uuid,(uint8_t*)&interval,2))
				{
					dev->comm_state = 42;
					dev->info.bxp_c.adv[set_adv->channel].adv_interval = set_adv->adv_interval;
				}
			}
			break;
		case 42:
			{
				bxp_c_set_adv_t *set_adv = (bxp_c_set_adv_t*)ctrl->buf;
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
				memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
				ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_TX_POWER_UUID16);
				if(ble_central_write_char(dev->mac,ctrl_uuid,(uint8_t*)&set_adv->tx_power,1))
				{
					dev->comm_state = 30;
					dev->info.bxp_c.adv[set_adv->channel].tx_power = set_adv->tx_power;
					json_report_bxp_c_cmd_result(BLE_DEV_CMD_SUCCESS,dev->mac,JSON_CMD_BXP_C_SET_ADV_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}
			}
			break;
	}
}


static void ble_conn_bxp_c_dfu_dev_init(ble_conn_dfu_ctrl_t ctrl)
{
	memset((uint8_t*)&bxp_c_dfu_dev,0,sizeof(bxp_c_dfu_dev));
	bxp_c_dfu_dev.ctrl = ctrl;
	bxp_c_dfu_dev.passwd_vertify_flag = BLE_PASSWD_NO_VERTIFY;
}
static ble_dev_vertify_result_t ble_conn_bxp_c_vertify(void)
{
	ble_dev_vertify_result_t ret = BLE_DEV_VERTIFY_PROCESS;
	ble_dev_uuid_t ctrl_uuid;
	//刚连接上就断开
	if(ble_central_get_dev_info(bxp_c_dfu_dev.ctrl.mac)==NULL)
	{
		bxp_c_dfu_dev.error_status = BLE_MULTI_DFU_CONN_FAIL;
		return BLE_DEV_VERTIFY_FAIL;
	}
	switch(bxp_c_dfu_dev.state)
	{
		case 0:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_FIRMWARE_UUID;
			if(ble_central_check_uuid(bxp_c_dfu_dev.ctrl.mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_READ)==0)
			{
				bxp_c_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}
			else
			{
				if(bxp_c_read_char(bxp_c_dfu_dev.ctrl.mac,ctrl_uuid))
				{
					bxp_c_dfu_dev.state = 1;
				}	
			}
			break;
		case 1:
			if(bxp_c_dfu_dev.cmd_send_flag==0)
			{
				if(strstr(bxp_c_dfu_dev.firmware_ver,BXP_C_IDENTIFY))
				{
					ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
					memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
					ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
					ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_LOCK_READ_UUID16);
					if(bxp_c_read_char(bxp_c_dfu_dev.ctrl.mac,ctrl_uuid))
					{
						bxp_c_dfu_dev.state = 2;
					}
				}
				else
				{
					bxp_c_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
					return BLE_DEV_VERTIFY_FAIL;
				}
			}
			else if(timepassed_ms(bxp_c_dfu_dev.comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				bxp_c_dfu_dev.state = 0;
				bxp_c_dfu_dev.cmd_send_flag = 0;
			}
			break;
		case 2:
			if(bxp_c_dfu_dev.cmd_send_flag==0)
			{
				if(bxp_c_dfu_dev.passwd_vertify_flag==BLE_PASSWD_VERTIFY_FAIL)
				{
					//需要验证密码但是无密码
					if(strlen(bxp_c_dfu_dev.ctrl.passwd)==0)
					{
						bxp_c_dfu_dev.error_status = BLE_MULTI_DFU_PASSWD_VERTIFY_FAIL;
						return BLE_DEV_VERTIFY_FAIL;
					}
					ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
					memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
					ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
					ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_LOCK_VALUE_UUID16);
					if(bxp_c_read_char(bxp_c_dfu_dev.ctrl.mac,ctrl_uuid))
					{
						bxp_c_dfu_dev.state = 3;
					}
				}
				else if(bxp_c_dfu_dev.passwd_vertify_flag==BLE_PASSWD_VERTIFY)
				{
					return BLE_DEV_VERTIFY_SUCCESS;
				}
			}
			else if(timepassed_ms(bxp_c_dfu_dev.comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				bxp_c_dfu_dev.state = 1;
				bxp_c_dfu_dev.cmd_send_flag = 0;
			}
			break;
		case 3:
			if(bxp_c_dfu_dev.cmd_send_flag==0)
			{
				uint8_t bxp_c_key[16];
				memset(bxp_c_key,0xff,16);
				memcpy(bxp_c_key,bxp_c_dfu_dev.ctrl.passwd,strlen(bxp_c_dfu_dev.ctrl.passwd));
				mbedtls_aes_setkey_enc(&aes_ctx,bxp_c_key,128);
			
				uint8_t encrypt_data[16];
				mbedtls_aes_crypt_ecb(&aes_ctx,MBEDTLS_AES_ENCRYPT,bxp_c_dfu_dev.unlock_value,encrypt_data);
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
				memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
				ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_LOCK_VALUE_UUID16);
				
				if(ble_central_write_char(bxp_c_dfu_dev.ctrl.mac,ctrl_uuid,encrypt_data,16))
				{
					bxp_c_dfu_dev.state = 4;
				}
			}
			else if(timepassed_ms(bxp_c_dfu_dev.comm_timer,BXP_C_COMM_ERROR_TIMEOUT))
			{
				bxp_c_dfu_dev.state = 2;
				bxp_c_dfu_dev.cmd_send_flag = 0;
			}
			break;
		case 4:
	
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_128;
			memcpy(ctrl_uuid.service_uuid.uuid.uuid128,eddystone_service_uuid,ESP_UUID_LEN_128);
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_128;
			ble_uuid128_change_uuid16_offset(eddystone_service_uuid,ctrl_uuid.char_uuid.uuid.uuid128,EDDYSTONE_LOCK_READ_UUID16);
			if(bxp_c_read_char(bxp_c_dfu_dev.ctrl.mac,ctrl_uuid))
			{
				bxp_c_dfu_dev.state = 5;
			}
			break;
		case 5:
			if(bxp_c_dfu_dev.cmd_send_flag==0)
			{
				if(bxp_c_dfu_dev.passwd_vertify_flag==BLE_PASSWD_VERTIFY_FAIL)
				{
					bxp_c_dfu_dev.error_status = BLE_MULTI_DFU_PASSWD_VERTIFY_FAIL;
					return BLE_DEV_VERTIFY_FAIL;
				}
				else
				{
					return BLE_DEV_VERTIFY_SUCCESS;
				}
			}
			break;
	}
	return ret;
}
void ble_conn_bxp_c_dfu(void)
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

	if(ctrl  && ctrl->multi_type==BLE_CONN_BXP_C && ctrl->ctrl_is_run )
	{
		
	}
	else
	{
		if(run_flag)
		{
			run_flag = 0;
			set_ble_dfu_flag(0);
			memset((uint8_t*)&bxp_c_dfu_dev,0,sizeof(bxp_c_dfu_dev));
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
					if(current_ble_dev->type !=BLE_CONN_BXP_C)
					{
						ble_conn_multi_dfu_ctrl_list_set_status(current_ble_dev->mac,BLE_MULTI_DFU_TYPE_ERROR);
						ble_conn_dev_list_del_mac(current_ble_dev->mac);
					}
					else
					{
						//已有连接不需要校验设备了
						state = 8;
						set_ble_dfu_flag(1);
						ble_conn_bxp_c_dfu_dev_init(current_multi_ctrl_dev->dev);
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
				memset((uint8_t*)&bxp_c_dfu_dev,0,sizeof(bxp_c_dfu_dev));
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
					ble_conn_bxp_c_dfu_dev_init(current_multi_ctrl_dev->dev);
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
				ble_dev_vertify_result_t ret = ble_conn_bxp_c_vertify();
				if(ret==BLE_DEV_VERTIFY_FAIL)
				{
					current_multi_ctrl_dev->status = bxp_c_dfu_dev.error_status;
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

				dfu_param.dfu_mtu = BXP_C_DFU_PACKET_DATA_SIZE;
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
			memset((uint8_t*)&bxp_c_dfu_dev,0,sizeof(bxp_c_dfu_dev));
			break;
	}
}

