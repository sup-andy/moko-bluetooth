#include "ble_conn_bxp_tag.h"
#include "json_msg_deal.h"
#include "ble_conn_common.h"
#include "ble_conn_dfu_common.h"
#include "ble_conn_siliconlabs_dfu.h"
#include "ble_init.h"
#include <time.h>

static const char *TAG = "bxp_tag";
typedef struct 
{
	uint8_t state;
	uint32_t comm_timer;
	ble_conn_dfu_ctrl_t ctrl;
	uint8_t cmd_send_flag;
	ble_dev_passwd_vertify_t passwd_vertify_flag;
	uint8_t is_bxp_tag; 
	char software_ver[20+1];
	ble_multi_dfu_status_t error_status;
}bxp_tag_dfu_dev_t;
static bxp_tag_dfu_dev_t bxp_tag_dfu_dev;

static json_msg_result_t json_write_ble_bxp_tag_conn(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	char passwd[MAX_BXP_T_PASSWD_LEN+1] = {0};
	result = cjson_string_legal_judgment(object,"passwd",passwd,0,MAX_BXP_T_PASSWD_LEN);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_CONN;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)passwd;
	ble_ctrl.len = strlen(passwd);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


static json_msg_result_t json_write_ble_bxp_tag_set_led_flash(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	bxp_tag_ctrl_led_t param;
    char color[6] = {0};
	int flash_interval;
	int flash_time;

	result = cjson_string_legal_judgment(object,"color",color,0,5);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

    result = cjson_number_legal_judgment(object,"flash_interval",&flash_interval,MIN_BXP_T_LED_FLASH_INTERVAL,MAX_BXP_T_LED_FLASH_INTERVAL);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

    result = cjson_number_legal_judgment(object,"flash_time",&flash_time,MIN_BXP_T_LED_FLASH_TIME,MAX_BXP_T_LED_FLASH_TIME);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	
    param.flash_interval = mk_htons(flash_interval);
    param.flash_time = mk_htons(flash_time);

	//20250307 byysh,实际无blue与green，先预留吧
    if(strlen("red") == strlen(color) && memcmp(color,"red",strlen("red")) == 0)
        param.led_io = BXP_T_RED_IO; 
    else if(strlen("blue") == strlen(color) && memcmp(color,"blue",strlen("blue")) == 0)
         param.led_io = BXP_T_RED_IO;//BXP_T_BLUE_IO;
    else if(strlen("green") == strlen(color) && memcmp(color,"green",strlen("green")) == 0)
         param.led_io = BXP_T_RED_IO;//BXP_T_GREEN_IO;
    else 
    {
        return JSON_MSG_DATA_TYPE_ERROR;
    }

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_SET_LED_FLASH_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_tag_get_info(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_GET_DEVINFO;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_tag_get_status(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_GET_STATUS;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_tag_get_3axis_param(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_GET_3AXIS_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_tag_set_3axis_param(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	bxp_tag_3axis_param_t param;
	int sampling_rate;
	result = cjson_number_legal_judgment(object,"sampling_rate",&sampling_rate,MIN_BXP_T_3AXIS_SAMPLING_RATE,MAX_BXP_T_3AXIS_SAMPLING_RATE);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	int full_scale;
	result = cjson_number_legal_judgment(object,"full_scale",&full_scale,BXP_T_3AXIS_2G,BXP_T_3AXIS_16G);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	int sensitivity;;
	result = cjson_number_legal_judgment(object,"sensitivity",&sensitivity,MIN_BXP_T_3AXIS_SENSITIVITY,MAX_BXP_T_3AXIS_SENSITIVITY);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	param.sampling_rate = sampling_rate;
	param.full_scale = full_scale;
	param.sensitivity = sensitivity;

	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_SET_3AXIS_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


static json_msg_result_t json_write_ble_bxp_tag_get_motion_trigger_record(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_GET_MOTION_TRIGGER_RECORD;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_tag_delete_motion_trigger_record(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_DELETE_MOTION_TRIGGER_RECORD;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_tag_3axis_notify(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_3AXIS_NOTIFY_SWITCH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&switch_value;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


static json_msg_result_t json_write_ble_bxp_tag_dev_close(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_DEV_CLOSE;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_tag_get_adv_param(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_GET_ADV_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_tag_set_adv_param(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	bxp_tag_set_adv_t param;
	int adv_interval;
	int tx_power;
	int channel;
	result = cjson_number_legal_judgment(object,"channel",&channel,0,MAX_BXP_T_ADV_CHANNEL_NUM-1);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	result = cjson_number_legal_judgment(object,"adv_interval",&adv_interval,MIN_BXP_T_ADV_INTERVAL,MAX_BXP_T_ADV_INTERVAL);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	result = cjson_number_legal_judgment(object,"tx_power",&tx_power,-128,127);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	if(bxp_tag_tx_power_is_ok((int8_t)tx_power)==0)
		return JSON_MSG_VALUE_RANGE_ERROR;

	param.channel = channel;
	param.adv_interval = adv_interval;
	param.tx_power = tx_power;


	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_T;
	ble_ctrl.ctrl_type.bxp_tag = BLE_BXP_T_CONN_CTRL_SET_ADV_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
void ble_conn_bxp_tag_json_msg_deal(uint16_t msg_id,cJSON *object)
{
	json_msg_result_t error_code;
	if(JSON_MSG_CMD_WRITE(msg_id)==0)
		return;
	uint16_t cmd = msg_id - JSON_WRITE_CMD;
	switch(cmd)
	{
        case JSON_CMD_BXP_T_CONN:
            error_code = json_write_ble_bxp_tag_conn(object);
            break;
        case JSON_CMD_BXP_T_GET_DEVINFO:
            error_code = json_write_ble_bxp_tag_get_info(object);
            break;
        case JSON_CMD_BXP_T_GET_STATUS:
            error_code = json_write_ble_bxp_tag_get_status(object);
            break;
        case JSON_CMD_BXP_T_GET_3AXIS_PARAM:
            error_code = json_write_ble_bxp_tag_get_3axis_param(object);
            break;
        case JSON_CMD_BXP_T_SET_3AXIS_PARAM:
            error_code = json_write_ble_bxp_tag_set_3axis_param(object);
            break;
        case JSON_CMD_BXP_T_GET_MOTION_TRIGGER_RECORD:
            error_code = json_write_ble_bxp_tag_get_motion_trigger_record(object);
            break;
        case JSON_CMD_BXP_T_DELETE_MOTION_TRIGGER_RECORD:
            error_code = json_write_ble_bxp_tag_delete_motion_trigger_record(object);
            break;
        case JSON_CMD_BXP_T_SET_LED_FLASH_PARAM:
            error_code = json_write_ble_bxp_tag_set_led_flash(object);
            break;
        case JSON_CMD_BXP_T_3AXIS_NOTIFY_SWITCH:
            error_code = json_write_ble_bxp_tag_3axis_notify(object);
            break;
        case JSON_CMD_BXP_T_DEV_CLOSE:
            error_code = json_write_ble_bxp_tag_dev_close(object);
            break;
        case JSON_CMD_BXP_T_GET_ADV_PARAM:
            error_code = json_write_ble_bxp_tag_get_adv_param(object);
            break;
        case JSON_CMD_BXP_T_SET_ADV_PARAM:
            error_code = json_write_ble_bxp_tag_set_adv_param(object);
            break;

		default:
			return;
	}
	json_msg_write_resp(msg_id,error_code);
}

static void json_report_bxp_tag_conn_result(ble_dev_conn_result_t result,esp_bd_addr_t mac,bxp_tag_dev_info_t *ble_info,bxp_tag_dev_status_t *ble_status)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_T_CONN_RESULT))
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

			cJSON_AddNumberToObject(data,"battery_v",ble_status->batt_v);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}
static void json_report_bxp_tag_dev_info(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_tag_dev_info_t *ble_info)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_T_DEVINFO))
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


static void json_report_bxp_tag_get_adv_result(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_tag_adv_channel_param_t *param)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_T_GET_ADV_PARAM_RESULT))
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
			for(uint8_t i=0 ; i<MAX_BXP_T_ADV_CHANNEL_NUM ; i++)
			{
				cJSON *adv_object = cJSON_CreateObject();
				cJSON_AddNumberToObject(adv_object,"channel",i);
				cJSON_AddNumberToObject(adv_object,"channel_type",param[i].adv_type);
				if(param[i].adv_type!=BXP_T_ADV_DISABLE)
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

static void json_report_bxp_tag_dev_status(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_tag_dev_status_t *ble_status)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_T_STATUS))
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
static void json_report_bxp_tag_cmd_result(ble_dev_cmd_result_t result,esp_bd_addr_t mac,uint16_t json_cmd,uint8_t *buf,uint8_t len)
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
			{//只处理read，依照协议write只用返回result_code
				case JSON_CMD_BXP_T_GET_3AXIS_PARAM_RESULT:
					if(buf)
					{
						bxp_tag_3axis_param_t *param = (bxp_tag_3axis_param_t*)buf;
						cJSON_AddNumberToObject(data,"full_scale",param->full_scale);
						cJSON_AddNumberToObject(data,"sensitivity",param->sensitivity);
						cJSON_AddNumberToObject(data,"sampling_rate",param->sampling_rate);
					}
					break;
				case JSON_CMD_BXP_T_GET_MOTION_TRIGGER_RECORD_RESULT:
					if(buf)
					{
						uint16_t trigger_count = mk_htons(*((uint16_t*)buf));
						cJSON_AddNumberToObject(data,"count",trigger_count);
					}
					break;
				default:
					break;
			}
		}

	}
	else
		return;
	json_print_send_send_cmn(&root);
}
static void json_report_bxp_tag_3axis_data(esp_bd_addr_t mac,bxp_tag_3axis_data_t *axis_data)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_T_3AXIS_NOTIFY))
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


static void bxp_tag_conn_read_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	struct ble_conn_dev_list_t * dev =	ble_conn_dev_list_find_mac_and_type(mac,BLE_CONN_BXP_T);
	if(dev==NULL)
		return;
	
	if(!(uuid.service_uuid.len ==ESP_UUID_LEN_16 && uuid.service_uuid.uuid.uuid16 == BLE_DEV_INFO_SERVICE_UUID))
		return;

	switch(uuid.char_uuid.uuid.uuid16)
	{
		case BLE_DEV_INFO_PRODUCT_MODEL_UUID:
			memset(dev->info.bxp_tag.info.product_model,0,sizeof(dev->info.bxp_tag.info.product_model));
			memcpy(dev->info.bxp_tag.info.product_model,buf,len);
			break;
		case BLE_DEV_INFO_FIRMWARE_UUID:
			memset(dev->info.bxp_tag.info.firmware_ver,0,sizeof(dev->info.bxp_tag.info.firmware_ver));
			memcpy(dev->info.bxp_tag.info.firmware_ver,buf,len);
			break;
		case BLE_DEV_INFO_HARDWARE_UUID:
			memset(dev->info.bxp_tag.info.hardware_ver,0,sizeof(dev->info.bxp_tag.info.hardware_ver));
			memcpy(dev->info.bxp_tag.info.hardware_ver,buf,len);
			break;
		case BLE_DEV_INFO_SOFTWARE_UUID:
			memset(dev->info.bxp_tag.info.software_ver,0,sizeof(dev->info.bxp_tag.info.software_ver));
			memcpy(dev->info.bxp_tag.info.software_ver,buf,len);
			break;
		case BLE_DEV_INFO_COMPANY_NAME_UUID:
			memset(dev->info.bxp_tag.info.company_name,0,sizeof(dev->info.bxp_tag.info.company_name));
			memcpy(dev->info.bxp_tag.info.company_name,buf,len);
			break;
	}

}

static void bxp_tag_dfu_read_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
    if(memcmp(bxp_tag_dfu_dev.ctrl.mac,mac,6)!=0)
		return ;

	if(uuid.char_uuid.len == ESP_UUID_LEN_16)
	{
		switch(uuid.char_uuid.uuid.uuid16)
		{
			case BLE_DEV_INFO_SOFTWARE_UUID:
				{
					memset(bxp_tag_dfu_dev.software_ver,0,sizeof(bxp_tag_dfu_dev.software_ver));
					memcpy(bxp_tag_dfu_dev.software_ver,buf,len);
                    LOG(DLOG_INFO,"bxp_tag_dfu_dev.software_ver:%s \r\n",bxp_tag_dfu_dev.software_ver);
				}
				break;
			default:
				break;
		}
	}
	bxp_tag_dfu_dev.cmd_send_flag = 0;
}


static void bxp_tag_passwd_cmd_rsp_deal(struct ble_conn_dev_list_t * dev, esp_bd_addr_t mac ,uint8_t *buf,uint8_t len)
{
	bxp_tag_cmd_format_t *rsp = (bxp_tag_cmd_format_t*)buf;
    
    switch(rsp->cmd)
    {
        case BXP_T_CMD_PASSWD_VERIFY_EN:
            //不需要验证密码则认为密码验证通过
            if(rsp->data[0]==0)
            {
                dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY;
            }
			else
			{
				dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
			}
            break;
        case BXP_T_CMD_PASSWD_VERIFY:
            if(rsp->data[0] == BXP_T_WRITE_SUCCESS_FLAG)
            {
                dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY;
            }
			else
			{
				dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
			}
            break;
    }
	//收到应答，命令发送完成
    dev->cmd_send_flag = 0;
}


static void bxp_tag_cmd_rsp_deal(struct ble_conn_dev_list_t * dev, esp_bd_addr_t mac ,uint8_t *buf,uint8_t len)
{
	bxp_tag_cmd_format_t *rsp = (bxp_tag_cmd_format_t*)buf;
    switch(rsp->cmd)
    {
        case BXP_T_CMD_3AXIS_PARAM:
            if(rsp->flag == BXP_T_COMM_CMD_READ){
                json_report_bxp_tag_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_T_GET_3AXIS_PARAM_RESULT,rsp->data,rsp->len);
                ble_conn_ctrl_list_del_head();
            }
            else{
                json_report_bxp_tag_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_T_SET_3AXIS_PARAM_RESULT,NULL,0);
                {
                    struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
                    if(ctrl && memcmp(ctrl->mac,mac,6)==0)
                    {
                        //重新配置成功，则更新三轴参数，用于三轴数据通知解析
                        dev->info.bxp_tag.axis_param = *((bxp_tag_3axis_param_t*)ctrl->buf);
                    }
                }
                ble_conn_ctrl_list_del_head();
            }
            break;
        case BXP_T_CMD_CLOSE_DEV:
            json_report_bxp_tag_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_T_DEV_CLOSE_RESULT,NULL,0);
            ble_conn_ctrl_list_del_head();
            break;
        case BXP_T_CMD_GET_CHANNEL_TYPE:
        //读取全部通道状态指令，在ctrl_deal中用于处理读取全通状态指令
            for(uint8_t i=0 ; i<MAX_BXP_T_ADV_CHANNEL_NUM ; i++)
            {
                dev->info.bxp_tag.adv[i].adv_type = rsp->data[i];
            }
            break;
        case BXP_T_CMD_BATT_V:
            dev->info.bxp_tag.status.batt_v = mk_htons(*((uint16_t*)rsp->data));
            break;
        case BXP_T_CMD_SENSOR_STATUS:
            dev->info.bxp_tag.info.sensor_status = rsp->data[1];
            break;
        case BXP_T_CMD_GET_CHANNEL_TRIGGER_PARAM:
        //读取全部通道状态指令，在ctrl_deal中用于处理读取全通状态指令
            dev->info.bxp_tag.adv[dev->info.bxp_tag.adv_channel].trigger_type = rsp->data[1];//触发类型
            break;
        case BXP_T_CMD_MOTION_TRIGGER_NUM:
            if(rsp->flag == BXP_T_COMM_CMD_READ){
                json_report_bxp_tag_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_T_GET_MOTION_TRIGGER_RECORD_RESULT,rsp->data,rsp->len);
                ble_conn_ctrl_list_del_head();
            }else{
                json_report_bxp_tag_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_T_DELETE_MOTION_TRIGGER_RECORD_RESULT,NULL,0);
                ble_conn_ctrl_list_del_head();
            }
            break;
        case BXP_T_CMD_CTRL_LED:
            json_report_bxp_tag_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_T_SET_LED_FLASH_PARAM_RESULT,NULL,0);
            ble_conn_ctrl_list_del_head();
            break;

        case BXP_T_CMD_CHANNEL_ADV_PARAM:
        {// 不需要上报的adv_stop_time，adv_time等参数保存下来是为了后续配置广播参数时组装指令使用
            if(rsp->flag == BXP_T_COMM_CMD_READ){
                bxp_tag_adv_param_t *data = (bxp_tag_adv_param_t *)rsp->data;
                dev->info.bxp_tag.adv[dev->info.bxp_tag.adv_channel].adv_interval = data->adv_interval;
                dev->info.bxp_tag.adv[dev->info.bxp_tag.adv_channel].adv_time = mk_htons(data->adv_time);
                dev->info.bxp_tag.adv[dev->info.bxp_tag.adv_channel].adv_stop_time = mk_htons(data->adv_stop_time);
                dev->info.bxp_tag.adv[dev->info.bxp_tag.adv_channel].rssi = data->rssi;
                dev->info.bxp_tag.adv[dev->info.bxp_tag.adv_channel].tx_power = data->tx_power;
            }else{
                json_report_bxp_tag_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_T_SET_ADV_PARAM_RESULT,NULL,0);
                {
                    struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
                    if(ctrl && memcmp(ctrl->mac,mac,6)==0)
                    {
                        //重新配置成功，则更新通道广播参数，用于该连接下再次读取通道广播参数
                        bxp_tag_set_adv_t* data = (bxp_tag_set_adv_t*)ctrl->buf;
                        dev->info.bxp_tag.adv[data->channel].adv_interval = data->adv_interval;
                        dev->info.bxp_tag.adv[data->channel].tx_power = data->tx_power;
                    }
                }
                ble_conn_ctrl_list_del_head();
            }
        }
        break;
    }
	//收到应答，命令发送完成
    dev->cmd_send_flag = 0;
}




static void bxp_tag_conn_cmd_rsp_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	struct ble_conn_dev_list_t * dev =  ble_conn_dev_list_find_mac_and_type(mac,BLE_CONN_BXP_T);
	if(dev==NULL)
		return;
	if(len<MIN_BXP_T_COMM_CMD_LEN)
		return;
	if(!(uuid.service_uuid.len ==ESP_UUID_LEN_16 && uuid.service_uuid.uuid.uuid16 == BXP_T_COMM_SERVICE_UUID))
		return;
	dev->conn_timeout_timer = get_sys_time_ms();
	
	bxp_tag_cmd_format_t *rsp = (bxp_tag_cmd_format_t*)buf;
	if(len != (rsp->len+MIN_BXP_T_COMM_CMD_LEN))
		return;

	switch(uuid.char_uuid.uuid.uuid16)
	{
		case BXP_T_COMM_NOTIFY_UUID:
            bxp_tag_cmd_rsp_deal(dev,mac,buf,len);
            break;

		case BXP_T_COMM_PASSWD_VERTIFY_UUID:
            bxp_tag_passwd_cmd_rsp_deal(dev,mac,buf,len);
            break;

		case BXP_T_COMM_3AXIS_NOTIFY_UUID:
            {
				bxp_tag_3axis_data_t *data = (bxp_tag_3axis_data_t*)rsp->data;
				data->x_axis_data = mk_htons(data->x_axis_data);
				data->y_axis_data = mk_htons(data->y_axis_data);
				data->z_axis_data = mk_htons(data->z_axis_data);
				json_report_bxp_tag_3axis_data(mac,data);
			}
			break;
    }
	//收到应答，命令发送完成
}

	
static void bxp_tag_dfu_cmd_rsp_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	if(memcmp(bxp_tag_dfu_dev.ctrl.mac,mac,6)!=0)
		return ;
	bxp_tag_cmd_format_t *rsp = (bxp_tag_cmd_format_t*)buf;
	if(len != (rsp->len+MIN_BXP_T_COMM_CMD_LEN))
		return;
	if(uuid.char_uuid.uuid.uuid16!=BXP_T_COMM_PASSWD_VERTIFY_UUID)
		return ;
	
	switch(rsp->cmd)
	{
		case BXP_T_CMD_PASSWD_VERIFY_EN:
			//不需要验证密码则认为密码验证通过
			if(rsp->data[0]==0)
			{
				bxp_tag_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY;
			}
			else
			{
				bxp_tag_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
			}
			break;
		case BXP_T_CMD_PASSWD_VERIFY:
			if(rsp->data[0] == BXP_T_WRITE_SUCCESS_FLAG)
			{
				bxp_tag_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY;
			}
			else
			{
				bxp_tag_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
			}
			break;

	}
	bxp_tag_dfu_dev.cmd_send_flag = 0;
}



static void bxp_tag_dfu_write_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t write_result)
{
	//已有连接设备的升级时bxp_s_dfu_dev未被赋值
//	if(memcmp(bxp_tag_dfu_dev.ctrl.mac,mac,6)!=0)
//	 	return ;
	if(write_result!=ESP_GATT_OK)
		return;
    if(uuid.service_uuid.len == ESP_UUID_LEN_128 &&
        memcmp(uuid.service_uuid.uuid.uuid128,uuid_siliconlabs_ota_service,ESP_UUID_LEN_128)==0)
    {
        if(uuid.char_uuid.len == ESP_UUID_LEN_128 &&
            memcmp(uuid.char_uuid.uuid.uuid128,uuid_siliconlabs_ota_control,ESP_UUID_LEN_128)==0)
        {
            LOG(DLOG_INFO,"case BLE_CENTRAL_EVENT_WRITE: silicon_cmd_send_flag = 0 \r\n");
            clear_silicon_cmd_send_flag();
        }	
        return;
    }

}

static bool bxp_tag_dfu_connect_apploader_judge(esp_bd_addr_t mac,ble_conn_type_t type,uint16_t mtu)
{

	 struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	   //非升级情况不进入
	   if(ctrl==NULL || ctrl->type!=BLE_CONN_ALL || ctrl->ctrl_type.all !=BLE_ALL_DEV_DFU)
	   {
		   return false;
	   }
	   //只有BXP-TAG设备升级才进入
	   if(ctrl->multi_type==BLE_CONN_BXP_T && ctrl->ctrl_is_run)
	   {
		   update_siliconlabs_dfu_mtu(mtu);
		   clear_silicon_cmd_send_flag(); //执行silicon DFU命令时将该标志置1，会断开silicon beacon再重连silicon beacon，此处置0表示命令执行完
		   LOG(DLOG_INFO,"apploader connect success\r\n");
		   return true;
	   }

	   return false;
}
static bool bxp_tag_dfu_active_disconnect_judge_deal(esp_bd_addr_t mac)
{
    if(get_active_disconnect_flag()){
        clear_silicon_cmd_send_flag();
        struct ble_conn_dev_list_t * dev = NULL;
        dev = ble_conn_dev_list_find_mac(mac);
        if(dev){
            LOG(DLOG_INFO,"Connection closed to apploader: ble_conn_dev_list_del_mac\r\n");
            ble_conn_dev_list_del_mac(dev->mac); //连接设备链表中删除该设备，beacon重启进入apploader后才能再次连接上
        }
        LOG(DLOG_INFO,"Connection closed, retrying. (Remote device booting in DFU mode)\r\n");
        return true;
    }
    return false;
}
static uint8_t bxp_tag_cmd_send(esp_bd_addr_t mac,uint8_t rw,uint8_t cmd_flag,uint8_t *buf,uint8_t len)
{
	ble_dev_uuid_t ctrl_uuid;
	uint8_t cmd_buf[MAX_BLE_WRITE_DATA_LEN];
	ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
	ctrl_uuid.service_uuid.uuid.uuid16 = BXP_T_COMM_SERVICE_UUID;
	ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
	ctrl_uuid.char_uuid.uuid.uuid16 = BXP_T_COMM_CMD_UUID;

	if(cmd_flag == BXP_T_CMD_PASSWD_VERIFY_EN || cmd_flag == BXP_T_CMD_PASSWD_VERIFY)
	{
		ctrl_uuid.char_uuid.uuid.uuid16 = BXP_T_COMM_PASSWD_VERTIFY_UUID;
	}

	cmd_buf[0] = BXP_T_COMM_CMD_MASTER_HEAD;
	cmd_buf[1] = rw;
	cmd_buf[2] = cmd_flag;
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
		if(memcmp(bxp_tag_dfu_dev.ctrl.mac,mac,6)==0)
		{
			bxp_tag_dfu_dev.cmd_send_flag = 1;
			bxp_tag_dfu_dev.comm_timer = get_sys_time_ms();
		}	
		LOG(DLOG_INFO,"cmd send success");
	}
	return result;
	
}
static uint8_t bxp_tag_read_char(esp_bd_addr_t mac,ble_dev_uuid_t uuid)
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
		// if(memcmp(bxp_tag_dfu_dev.ctrl.mac,mac,6)==0)
		// {
		// 	bxp_tag_dfu_dev.cmd_send_flag = 1;
		// 	bxp_tag_dfu_dev.comm_timer = get_sys_time_ms();
		// }
		return 1;
	}
	else
		return 0;
	
}

void ble_conn_bxp_tag_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param)
{

	switch(event)
	{
		case BLE_CENTRAL_EVENT_CONN:
			break;
		case BLE_CENTRAL_EVENT_DISCON:
			{
                if(bxp_tag_dfu_active_disconnect_judge_deal(param->discon.mac))
                    return;

				struct ble_conn_dev_list_t * dev =  ble_conn_dev_list_find_mac(param->discon.mac);
				//已有连接断开处理，这里均是异常断开连接，因为主动断开连接时，设备均已被删除
				if(dev)
				{
					if(dev->type == BLE_CONN_BXP_T)
					{
						LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON bxp-tag err disc");
						json_report_ble_conn_discon(dev->mac,BLE_DISC_REASON_UNKNOW);

						//删除蓝牙连接设备列表中的设备
						ble_conn_dev_list_del_mac(dev->mac);

						//if ctrl no complete but discon, conn ctrl not del,so need del
						struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run(param->discon.mac,BLE_CONN_BXP_T);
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
					struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->discon.mac,BLE_CONN_BXP_T);
					if(ctrl==NULL || (ctrl && ctrl->ctrl_type.bxp_tag!=BLE_BXP_T_CONN_CTRL_CONN))
						return;
					LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON deal ctrl");
					//连接失败处理,主动断开连接不会进入这里

					json_report_bxp_tag_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
				}
			}
			break;
		case BLE_CENTRAL_EVENT_SRVC_DIS_CMPL:

			break;
		case BLE_CENTRAL_EVENT_MTU_UPDATE:
			{
                if(bxp_tag_dfu_connect_apploader_judge(param->mtu.mac,BLE_CONN_BXP_T,param->mtu.mtu))
                    return;
				struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->mtu.mac,BLE_CONN_BXP_T);
				
				if(ctrl==NULL || (ctrl  &&  ctrl->ctrl_type.bxp_tag!=BLE_BXP_T_CONN_CTRL_CONN))
					return;
				LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_MTU_UPDATE");
				ble_conn_dev_list_add(ctrl->type,ctrl->mac);
			}
			break;
		case BLE_CENTRAL_EVENT_READ:
            bxp_tag_conn_read_deal(param->read.mac,param->read.uuid,param->read.data,param->read.len);
            bxp_tag_dfu_read_deal(param->read.mac,param->read.uuid,param->read.data,param->read.len);
			break;
		case BLE_CENTRAL_EVENT_WRITE:
            bxp_tag_dfu_write_deal(param->write.mac,param->write.uuid,param->write.write_result);
			break;
		case BLE_CENTRAL_EVENT_NOTIFY:
            bxp_tag_dfu_cmd_rsp_deal(param->notify.mac,param->notify.uuid,param->notify.data,param->notify.len);
			bxp_tag_conn_cmd_rsp_deal(param->notify.mac,param->notify.uuid,param->notify.data,param->notify.len);
			break; 
	}
}




void ble_conn_bxp_tag_ctrl_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl!=NULL && ctrl->type==BLE_CONN_BXP_T)
	{
	}
	else
		return;
		
	switch(ctrl->ctrl_type.bxp_tag)
	{
		case BLE_BXP_T_CONN_CTRL_CONN:
		/*	if(get_ble_scan_state()==0)
			{
				json_report_bxp_tag_conn_result(BLE_CONN_FALSE_BLE_CLOSE,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}*/
			if(ble_conn_dev_list_find_mac(ctrl->mac))
			{
				json_report_bxp_tag_conn_result(BLE_CONN_FALSE_DEV_CONNECTED,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}
			if(ble_conn_dev_list_num()>=MAX_BLE_CENTRAL_CONN_NUM)
			{
				json_report_bxp_tag_conn_result(BLE_CONN_FALSE_GW_MAX_CONN,ctrl->mac,NULL,NULL);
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
					json_report_bxp_tag_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CANNOT_CONN);
					break;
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
						json_report_bxp_tag_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_ERR,"ble_central_connect ret=0");
					}
				}
				break;
			}
			break;
		case BLE_BXP_T_CONN_CTRL_GET_DEVINFO:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_T)
					{
						json_report_bxp_tag_dev_info(BLE_DEV_CMD_SUCCESS,ctrl->mac,&ble_dev->info.bxp_tag.info);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_tag_dev_info(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_INFO,"ble not support");
					}
				}
				else
				{
					json_report_bxp_tag_dev_info(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble not connect");
				}	
			}
			break;
		case BLE_BXP_T_CONN_CTRL_GET_STATUS:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_T)
					{
						//在ble_conn_bxp_tag_comm_deal函数中进行处理
					}
					else
					{
						json_report_bxp_tag_dev_status(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_INFO,"ble bxp_tag not support");
					}
				}
				else
				{
					json_report_bxp_tag_dev_status(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble bxp_tag not connect");
				}	
			}
			break;

		case BLE_BXP_T_CONN_CTRL_GET_3AXIS_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_T)
					{
						bxp_tag_cmd_send(ble_dev->mac,BXP_T_COMM_CMD_READ, BXP_T_CMD_3AXIS_PARAM,NULL,0);
					}
					else
					{
						json_report_bxp_tag_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_T_GET_3AXIS_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_tag_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_T_GET_3AXIS_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_T_CONN_CTRL_SET_3AXIS_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_T)
					{
						bxp_tag_3axis_param_t *param = (bxp_tag_3axis_param_t*)ctrl->buf;
						bxp_tag_cmd_send(ble_dev->mac,BXP_T_COMM_CMD_WRITE,BXP_T_CMD_3AXIS_PARAM,(uint8_t*)param,sizeof(bxp_tag_3axis_param_t));
					}
					else
					{
						json_report_bxp_tag_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_T_SET_3AXIS_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{

					json_report_bxp_tag_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_T_SET_3AXIS_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_T_CONN_CTRL_GET_MOTION_TRIGGER_RECORD:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_T)
					{
						bxp_tag_cmd_send(ble_dev->mac,BXP_T_COMM_CMD_READ,BXP_T_CMD_MOTION_TRIGGER_NUM,NULL,0);
					}
					else
					{
						json_report_bxp_tag_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_T_GET_MOTION_TRIGGER_RECORD_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_tag_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_T_GET_MOTION_TRIGGER_RECORD_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_T_CONN_CTRL_DELETE_MOTION_TRIGGER_RECORD:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_T)
					{
						bxp_tag_cmd_send(ble_dev->mac,BXP_T_COMM_CMD_WRITE,BXP_T_CMD_MOTION_TRIGGER_NUM,NULL,0);
					}
					else
					{
						json_report_bxp_tag_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_T_DELETE_MOTION_TRIGGER_RECORD_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_tag_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_T_DELETE_MOTION_TRIGGER_RECORD_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
        case BLE_BXP_T_CONN_CTRL_SET_LED_FLASH_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_T)
					{
                        bxp_tag_cmd_send(ble_dev->mac,BXP_T_COMM_CMD_WRITE,BXP_T_CMD_CTRL_LED,ctrl->buf,sizeof(bxp_tag_ctrl_led_t));
					}
					else
					{
						json_report_bxp_tag_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_T_SET_LED_FLASH_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_tag_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_T_SET_LED_FLASH_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_T_CONN_CTRL_3AXIS_NOTIFY_SWITCH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_T)
					{
                        ble_dev_uuid_t ctrl_uuid;
                        ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
                        ctrl_uuid.service_uuid.uuid.uuid16 = BXP_T_COMM_SERVICE_UUID;
                        ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
                        ctrl_uuid.char_uuid.uuid.uuid16 = BXP_T_COMM_3AXIS_NOTIFY_UUID;
						
						ble_central_set_notify_state(ctrl->mac, ctrl_uuid, ctrl->buf[0]);
						
						json_report_bxp_tag_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_BXP_T_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_tag_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_T_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_tag_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_T_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_T_CONN_CTRL_DEV_CLOSE:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_T)
					{
						bxp_tag_cmd_send(ble_dev->mac,BXP_T_COMM_CMD_WRITE,BXP_T_CMD_CLOSE_DEV,NULL,0);
					}
					else
					{
						json_report_bxp_tag_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_T_DEV_CLOSE_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_tag_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_T_DEV_CLOSE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_T_CONN_CTRL_GET_ADV_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_T)
					{
						json_report_bxp_tag_get_adv_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,ble_dev->info.bxp_tag.adv);

						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_tag_get_adv_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_tag_get_adv_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_T_CONN_CTRL_SET_ADV_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				bxp_tag_set_adv_t *set_adv = (bxp_tag_set_adv_t*)ctrl->buf;
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_T)
					{
						//通道未使能
						if(ble_dev->info.bxp_tag.adv[set_adv->channel].adv_type==BXP_T_ADV_DISABLE)
						{
							json_report_bxp_tag_cmd_result(BLE_DEV_CMD_CHANNEL_NO_SUPPORT,ctrl->mac,JSON_CMD_BXP_T_SET_ADV_PARAM_RESULT,NULL,0);
							ble_conn_ctrl_list_del_head();
						}
                        else
                        {
                            bxp_tag_adv_param_t adv_param = {0};
                            adv_param.adv_interval = set_adv->adv_interval;
                            adv_param.adv_stop_time = mk_htons(ble_dev->info.bxp_tag.adv[set_adv->channel].adv_stop_time);
                            adv_param.adv_time = mk_htons(ble_dev->info.bxp_tag.adv[set_adv->channel].adv_time);
                            adv_param.channel = set_adv->channel;
                            adv_param.rssi = ble_dev->info.bxp_tag.adv[set_adv->channel].rssi;
                            adv_param.tx_power = set_adv->tx_power;
                            bxp_tag_cmd_send(ble_dev->mac,BXP_T_COMM_CMD_WRITE,BXP_T_CMD_CHANNEL_ADV_PARAM,(uint8_t*)&adv_param,sizeof(bxp_tag_adv_param_t));
                        }
					}
					else
					{
						json_report_bxp_tag_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_T_SET_ADV_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{

					json_report_bxp_tag_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_T_SET_ADV_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		default:
			break;
	}
}

void ble_conn_bxp_tag_wait_scan_conn_deal(void)
{
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
	if(current==NULL)
		return;
	//设备类型不对，命令类型不对，设备正在连接都直接退出
	if(current->type!=BLE_CONN_BXP_T || current->ctrl_type.bxp_tag!= BLE_BXP_T_CONN_CTRL_CONN || current->ctrl_is_run==0 || current->is_connecting)
		return ;


	//未连接，且等待扫描超时
	if(timepassed_ms(current->timer,BLE_CONN_WAIT_SCAN_TIMEOUT))
	{
		json_report_bxp_tag_conn_result(BLE_CONN_FALSE_DEV_NOT_FOUND,current->mac,NULL,NULL);
		ble_conn_ctrl_list_del_head();
		return;
	}
			//设备被扫描到，发起连接
	struct gw_around_ble_list_t ble_dev;
	if(gw_around_ble_list_find_mac(current->mac,&ble_dev) )
	{
		if(ble_dev.connectable==0)
		{
			json_report_bxp_tag_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,current->mac,NULL,NULL);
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
				json_report_bxp_tag_conn_result(BLE_CONN_FALSE_CONN_FAIL,current->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_ERR,"ble_central_connect ret=0");
			}
			
		}
	}
}

void ble_conn_bxp_tag_cmd_timeout_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl==NULL)
		return ;
	if(ctrl->type==BLE_CONN_BXP_T && ctrl->ctrl_is_run && timepassed_ms(ctrl->timer,BXP_T_COMM_ERROR_TIMEOUT))
	{
		uint16_t  mqtt_cmd=0;
		switch(ctrl->ctrl_type.bxp_tag)
		{
            case BLE_BXP_T_CONN_CTRL_GET_STATUS:
            	mqtt_cmd = JSON_CMD_BXP_T_STATUS;
				break;
			case BLE_BXP_T_CONN_CTRL_GET_3AXIS_PARAM:
				mqtt_cmd = JSON_CMD_BXP_T_GET_3AXIS_PARAM_RESULT;
				break;
			case BLE_BXP_T_CONN_CTRL_SET_3AXIS_PARAM:
				mqtt_cmd = JSON_CMD_BXP_T_SET_3AXIS_PARAM_RESULT;
				break;
			case BLE_BXP_T_CONN_CTRL_GET_MOTION_TRIGGER_RECORD:
				mqtt_cmd = JSON_CMD_BXP_T_GET_MOTION_TRIGGER_RECORD_RESULT;
				break;
			case BLE_BXP_T_CONN_CTRL_DELETE_MOTION_TRIGGER_RECORD:
				mqtt_cmd = JSON_CMD_BXP_T_DELETE_MOTION_TRIGGER_RECORD_RESULT;
				break;
			case BLE_BXP_T_CONN_CTRL_SET_LED_FLASH_PARAM:
				mqtt_cmd = JSON_CMD_BXP_T_SET_LED_FLASH_PARAM_RESULT;
				break;
			case BLE_BXP_T_CONN_CTRL_DEV_CLOSE:
				mqtt_cmd = JSON_CMD_BXP_T_DEV_CLOSE_RESULT;
				break;
			case BLE_BXP_T_CONN_CTRL_SET_ADV_PARAM:
				mqtt_cmd = JSON_CMD_BXP_T_SET_ADV_PARAM_RESULT;
				break;

			default:
				return;
				break;
		}
		json_report_bxp_tag_cmd_result(BLE_DEV_CMD_NOT_RESP,ctrl->mac,mqtt_cmd,ctrl->buf,ctrl->len);
		ble_conn_ctrl_list_del_head();
	}
}




void ble_conn_bxp_tag_comm_deal(void)
{
	//看命令列表头是否是bxp-tag的命令
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl && ctrl->type==BLE_CONN_BXP_T && ctrl->ctrl_is_run)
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
			LOG(DLOG_INFO,"ble_bxp_tag_comm_process start deal");
			dev->comm_state = 1;
			break;
		case 1:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
			if(ble_central_check_uuid(dev->mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_READ)==0)
			{
				json_report_bxp_tag_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return;
			}
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_PRODUCT_MODEL_UUID;
			bxp_tag_read_char(dev->mac,ctrl_uuid);

			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_FIRMWARE_UUID;
			bxp_tag_read_char(dev->mac,ctrl_uuid);

			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_HARDWARE_UUID;
			bxp_tag_read_char(dev->mac,ctrl_uuid);

			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
			bxp_tag_read_char(dev->mac,ctrl_uuid);

			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_COMPANY_NAME_UUID;
			bxp_tag_read_char(dev->mac,ctrl_uuid);
			dev->comm_state = 2;
			dev->comm_timer = get_sys_time_ms();
			break;

		case 2:
        	if(strlen(dev->info.bxp_tag.info.software_ver))
			{
				if(strstr(dev->info.bxp_tag.info.software_ver,BXP_T_IDENTIFY))
				{
                    ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
                    ctrl_uuid.service_uuid.uuid.uuid16 = BXP_T_COMM_SERVICE_UUID;
                    ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
                    ctrl_uuid.char_uuid.uuid.uuid16 = BXP_T_COMM_PASSWD_VERTIFY_UUID;
                    if(ble_central_check_uuid(dev->mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_WRITE|ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0)
                    {
                        json_report_bxp_tag_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
                        ble_conn_ctrl_list_del_head();
                        ble_conn_dev_list_del_mac(dev->mac);
                        return;
                    }
                    else
                    {
                        ble_central_set_notify_state(dev->mac,ctrl_uuid,1);
                        if(ctrl->len)
                        {
                            if(bxp_tag_cmd_send(dev->mac,BXP_T_COMM_CMD_WRITE,BXP_T_CMD_PASSWD_VERIFY,ctrl->buf,ctrl->len))
                                dev->comm_state = 3;
                        }
                        else
                        {
                            if(bxp_tag_cmd_send(dev->mac,BXP_T_COMM_CMD_READ,BXP_T_CMD_PASSWD_VERIFY_EN,NULL,0))
                                dev->comm_state = 3;
                        }	
                    }
				}
				else
				{
					json_report_bxp_tag_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
					ble_conn_dev_list_del_mac(dev->mac);
					return;
				}
			}
			else if(timepassed_ms(dev->comm_timer,BXP_T_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 1;
				dev->cmd_send_flag = 0;
			}
			break;
		case 3:
			//等待命令回复
			if(dev->cmd_send_flag==0)
			{
				if(dev->passwd_vertify_flag==BLE_PASSWD_VERTIFY_FAIL)
				{
					json_report_bxp_tag_conn_result(BLE_CONN_FALSE_PASSWD_VERIFY_ERROR,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
					ble_conn_dev_list_del_mac(dev->mac);
					return ;
				}
				else if(dev->passwd_vertify_flag==BLE_PASSWD_VERTIFY)
				{   //开启自定义命令通知
					ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.service_uuid.uuid.uuid16 = BXP_T_COMM_SERVICE_UUID;
					ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.char_uuid.uuid.uuid16 = BXP_T_COMM_CMD_UUID;
                   	ble_central_set_notify_state(dev->mac,ctrl_uuid,1);
                    dev->info.bxp_tag.adv_channel = 0;
                    //获取各通道数据类型
					if(bxp_tag_cmd_send(dev->mac,BXP_T_COMM_CMD_READ,BXP_T_CMD_GET_CHANNEL_TYPE,NULL,0))	
						dev->comm_state = 4;
				}
				break;
			}
			//命令没有回复则可能是设备类型错误导致无回复
			if(timepassed_ms(dev->comm_timer,BXP_T_COMM_ERROR_TIMEOUT))
			{
				LOG(DLOG_ERR,"passwd vertify timeout fail");
				json_report_bxp_tag_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return ;
			}
			break;

        //获取6个通道的触发类型
        case 4:
			if(dev->cmd_send_flag==0)
			{
				if(bxp_tag_cmd_send(dev->mac,BXP_T_COMM_CMD_READ,BXP_T_CMD_GET_CHANNEL_TRIGGER_PARAM,&dev->info.bxp_tag.adv_channel,1))
					dev->comm_state = 5;
				break;
			}
			if(timepassed_ms(dev->comm_timer,BXP_T_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 3;
				dev->cmd_send_flag = 0;
			}
			break;
        case 5:
			if(dev->cmd_send_flag==0)
			{
                dev->info.bxp_tag.adv_channel += 1;
				if(dev->info.bxp_tag.adv_channel < MAX_BXP_T_ADV_CHANNEL_NUM){
					dev->comm_state = 4;
                }
                else{
                    dev->comm_state = 6;
                    dev->info.bxp_tag.adv_channel = 0;
                }
				break;
			}
			if(timepassed_ms(dev->comm_timer,BXP_T_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 4;
				dev->cmd_send_flag = 0;
			}
			break;

//获取6个通道广播参数，以便进行设置广播通道时获取其它不上报的属性值，eg：RSSI，广播时长
        case 6:
			if(dev->cmd_send_flag==0)
			{
				if(bxp_tag_cmd_send(dev->mac,BXP_T_COMM_CMD_READ,BXP_T_CMD_CHANNEL_ADV_PARAM,&dev->info.bxp_tag.adv_channel,1))
					dev->comm_state = 7;
				break;
			}
			break;
        case 7:
			if(dev->cmd_send_flag==0)
			{
                dev->info.bxp_tag.adv_channel += 1;
				if(dev->info.bxp_tag.adv_channel < MAX_BXP_T_ADV_CHANNEL_NUM){
					dev->comm_state = 6;
                }
                else{
                    dev->comm_state = 8;
                }
				break;
			}
			if(timepassed_ms(dev->comm_timer,BXP_T_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 6;
				dev->cmd_send_flag = 0;
			}
			break;

		case 8:
            if(bxp_tag_cmd_send(dev->mac,BXP_T_COMM_CMD_READ,BXP_T_CMD_SENSOR_STATUS,NULL,0))
                dev->comm_state = 9;
            break;
		case 9:
			if(dev->cmd_send_flag==0)
			{
				if(bxp_tag_cmd_send(dev->mac,BXP_T_COMM_CMD_READ,BXP_T_CMD_BATT_V,NULL,0))
					dev->comm_state = 10;
				break;
			}
			if(timepassed_ms(dev->comm_timer,BXP_T_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 8;
				dev->cmd_send_flag = 0;
			}
			break;


		case 10:
			if(dev->cmd_send_flag==0)
			{
				//这里同时处理连接与获取设备状态，减少获取状态代码
				if(ctrl->ctrl_type.bxp_tag == BLE_BXP_T_CONN_CTRL_CONN)
				{
					json_report_bxp_tag_conn_result(BLE_CONN_SUCCESS,dev->mac,&dev->info.bxp_tag.info,&dev->info.bxp_tag.status);
				}
				else
				{
					json_report_bxp_tag_dev_status(BLE_DEV_CMD_SUCCESS,dev->mac,&dev->info.bxp_tag.status);
				}
				ble_conn_ctrl_list_del_head();
				dev->comm_state = 30;
				break;
			}
			if(timepassed_ms(dev->comm_timer,BXP_T_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 9;
				dev->cmd_send_flag = 0;
			}
			break;

			
		case 30:
			switch(ctrl->ctrl_type.bxp_tag)
			{
				case BLE_BXP_T_CONN_CTRL_GET_STATUS:
					dev->comm_state = 9;
					break;
				default:
					break;
			}
			break;
	}
}
static void ble_conn_bxp_tag_dfu_dev_init(ble_conn_dfu_ctrl_t ctrl)
{
	memset((uint8_t*)&bxp_tag_dfu_dev,0,sizeof(bxp_tag_dfu_dev));
	bxp_tag_dfu_dev.ctrl = ctrl;
	bxp_tag_dfu_dev.passwd_vertify_flag = BLE_PASSWD_NO_VERTIFY;
}

static ble_dev_vertify_result_t ble_conn_bxp_tag_vertify(void)
{
	ble_dev_vertify_result_t ret = BLE_DEV_VERTIFY_PROCESS;
	ble_dev_uuid_t ctrl_uuid;
	//刚连接上就断开
	if(ble_central_get_dev_info(bxp_tag_dfu_dev.ctrl.mac)==NULL)
	{
		bxp_tag_dfu_dev.error_status = BLE_MULTI_DFU_CONN_FAIL;
		return BLE_DEV_VERTIFY_FAIL;
	}
	switch(bxp_tag_dfu_dev.state)
	{
		case 0:
			//20250801 by ysh,能判断类型优先判断类型然后再校验密码
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
			if(ble_central_check_uuid(bxp_tag_dfu_dev.ctrl.mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_READ)==0)
			{
                LOG(DLOG_ERR,"BLE_DEV_INFO_SOFTWARE_UUID, check fail");
				bxp_tag_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}

			if(ble_central_read_char(bxp_tag_dfu_dev.ctrl.mac,ctrl_uuid))
			{
				bxp_tag_dfu_dev.state = 1;
				bxp_tag_dfu_dev.comm_timer = get_sys_time_ms();
			}
			break;
		case 1:
			if(strlen(bxp_tag_dfu_dev.software_ver))
			{
                if(strlen(bxp_tag_dfu_dev.software_ver) >= strlen(BXP_T_IDENTIFY) &&
                    memcmp(bxp_tag_dfu_dev.software_ver,BXP_T_IDENTIFY,strlen(BXP_T_IDENTIFY))!=0)
				{
					bxp_tag_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
					return BLE_DEV_VERTIFY_FAIL;
				}
				else
				{
					ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.service_uuid.uuid.uuid16 = BXP_T_COMM_SERVICE_UUID;
					ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.char_uuid.uuid.uuid16 = BXP_T_COMM_PASSWD_VERTIFY_UUID;
					if(ble_central_check_uuid(bxp_tag_dfu_dev.ctrl.mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_WRITE|ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0)
					{
						bxp_tag_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
						return BLE_DEV_VERTIFY_FAIL;
					}
					else
					{
						ble_central_set_notify_state(bxp_tag_dfu_dev.ctrl.mac,ctrl_uuid,1);
						if(strlen(bxp_tag_dfu_dev.ctrl.passwd))
						{
							if(bxp_tag_cmd_send(bxp_tag_dfu_dev.ctrl.mac,BXP_T_COMM_CMD_WRITE,BXP_T_CMD_PASSWD_VERIFY,(uint8_t*)bxp_tag_dfu_dev.ctrl.passwd,strlen(bxp_tag_dfu_dev.ctrl.passwd)))
								bxp_tag_dfu_dev.state = 2;
						}
						else
						{
							if(bxp_tag_cmd_send(bxp_tag_dfu_dev.ctrl.mac,BXP_T_COMM_CMD_READ,BXP_T_CMD_PASSWD_VERIFY_EN,NULL,0))
								bxp_tag_dfu_dev.state = 2;
						}	
					}
				}
			}
			//命令没有回复则可能是设备类型错误导致无回复
			if(timepassed_ms(bxp_tag_dfu_dev.comm_timer,BXP_T_COMM_ERROR_TIMEOUT))
			{
				bxp_tag_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}
			break;
		case 2:
			if(bxp_tag_dfu_dev.cmd_send_flag==0)
			{
				if(bxp_tag_dfu_dev.passwd_vertify_flag==BLE_PASSWD_VERTIFY_FAIL)
				{
					bxp_tag_dfu_dev.error_status = BLE_MULTI_DFU_PASSWD_VERTIFY_FAIL;
					return BLE_DEV_VERTIFY_FAIL;
				}
				else if(bxp_tag_dfu_dev.passwd_vertify_flag==BLE_PASSWD_VERTIFY)
				{
					return BLE_DEV_VERTIFY_SUCCESS;
				}
				break;
			}
			//命令没有回复则可能是设备类型错误导致无回复
			if(timepassed_ms(bxp_tag_dfu_dev.comm_timer,BXP_T_COMM_ERROR_TIMEOUT))
			{
                LOG(DLOG_ERR,"PASSWD_VERIFY, TIMEOUT");
				bxp_tag_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}
			break;
	}
	return ret;
}

void ble_conn_bxp_tag_dfu(void)
{
	static uint8_t state = 0;
	static uint32_t timer;
	static uint8_t run_flag = 0;
    static uint32_t firmware_size=0;
	
	static struct gw_around_ble_list_t gw_ble_dev;
	static struct ble_multi_dfu_ctrl_list_t *current_multi_ctrl_dev = NULL;
	
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();

	if(ctrl  && ctrl->multi_type==BLE_CONN_BXP_T && ctrl->ctrl_is_run )
	{
		
	}
	else
	{
		if(run_flag)
		{
			run_flag = 0;
			set_ble_dfu_flag(0);
			memset((uint8_t*)&bxp_tag_dfu_dev,0,sizeof(bxp_tag_dfu_dev));
			clear_active_disconnect_flag();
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
			state = 2;
            timer = get_sys_time_ms();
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
					if(current_ble_dev->type !=BLE_CONN_BXP_T)
					{
						ble_conn_multi_dfu_ctrl_list_set_status(current_ble_dev->mac,BLE_MULTI_DFU_TYPE_ERROR);
						ble_conn_dev_list_del_mac(current_ble_dev->mac);
					}
					else
					{
						//已有连接不需要校验设备了
						state = 8;
						set_ble_dfu_flag(1);
						ble_conn_bxp_tag_dfu_dev_init(current_multi_ctrl_dev->dev);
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
				memset((uint8_t*)&bxp_tag_dfu_dev,0,sizeof(bxp_tag_dfu_dev));
				clear_active_disconnect_flag();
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
					ble_conn_bxp_tag_dfu_dev_init(current_multi_ctrl_dev->dev);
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
				ble_dev_vertify_result_t ret = ble_conn_bxp_tag_vertify();
				if(ret==BLE_DEV_VERTIFY_FAIL)
				{
					current_multi_ctrl_dev->status = bxp_tag_dfu_dev.error_status;
                    LOG(DLOG_INFO,"BLE_DEV_VERTIFY_FAIL fail, discon_mac");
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
                dfu_param.firmware_size = firmware_size;
				memcpy(dfu_param.mac,current_multi_ctrl_dev->dev.mac,6);
                dfu_param.file_get = ble_dfu_file_read;
				set_ble_dfu_flag(1);
				ble_dfu_result_t dfu_result = ble_silicon_labs_SDKV3_beacon_dfu_process(&dfu_param);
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
                 //   set_ble_dfu_flag(0);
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
                //    set_ble_dfu_flag(0);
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
			memset((uint8_t*)&bxp_tag_dfu_dev,0,sizeof(bxp_tag_dfu_dev));
			//20251020 by ysh,dfu结束时清除标志位，避免后续bxp-S/T异常连接时无法正常进入disconnect导致ctrl未删除
			clear_active_disconnect_flag();
			break;
	}
}

