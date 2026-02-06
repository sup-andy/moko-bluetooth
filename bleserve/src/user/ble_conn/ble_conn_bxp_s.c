#include "ble_conn_bxp_s.h"
#include "json_msg_deal.h"
#include "ble_conn_common.h"
#include "ble_conn_dfu_common.h"
#include "ble_conn_siliconlabs_dfu.h"
#include "ble_init.h"

static const char *TAG = "bxp_s";
typedef struct 
{
	uint8_t state;
	uint32_t comm_timer;
	ble_conn_dfu_ctrl_t ctrl;
	uint8_t cmd_send_flag;
	ble_dev_passwd_vertify_t passwd_vertify_flag;
	uint8_t is_bxp_s; 
	ble_multi_dfu_status_t error_status;
}bxp_s_dfu_dev_t;

static bxp_s_dfu_dev_t bxp_s_dfu_dev;


static json_msg_result_t json_write_ble_bxp_s_conn(cJSON *object)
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
	result = cjson_string_legal_judgment(object,"passwd",passwd,0,16);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_CONN;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)passwd;
	ble_ctrl.len = strlen(passwd);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


static json_msg_result_t json_write_ble_bxp_s_get_info(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_GET_INFO;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_s_get_status(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_GET_STATUS;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_s_th_notify_switch(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_TH_NOTIFY_SWITCH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&switch_value;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_s_3axis_notify(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_3AXIS_NOTIFY_SWITCH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&switch_value;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_s_get_history_th(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_GET_HISTORY_TH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_s_clear_history_th(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_CLEAR_HISTORY_TH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_s_get_th_sensor_param(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_GET_TH_SENSOR_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_s_set_th_sensor_param(cJSON *object)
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
	result = cjson_number_legal_judgment(object,"sampling_rate",&sampling_rate,MIN_BXP_S_TH_SAMPLING_RATE,MAX_BXP_S_TH_SAMPLING_RATE);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_SET_TH_SENSOR_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&sampling_rate;
	ble_ctrl.len = sizeof(bxp_s_th_sampling_rate_t);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_s_get_hall_count(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_GET_HALL_COUNT;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_s_clear_hall_count(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_CLEAR_HALL_COUNT;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


static json_msg_result_t json_write_ble_bxp_s_ctrl_led(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	bxp_s_ctrl_led_t param;
	memset((uint8_t*)&param,0,sizeof(param));
	int flash_interval,flash_time;
	result = cjson_number_legal_judgment(object,"flash_time",&flash_time,MIN_BXP_S_LED_FLASH_TIME,MAX_BXP_S_LED_FLASH_TIME);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	result = cjson_number_legal_judgment(object,"flash_interval",&flash_interval,MIN_BXP_S_LED_FLASH_INTERVAL,MAX_BXP_S_LED_FLASH_INTERVAL);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	char color[6] = {0};
	result = cjson_string_legal_judgment(object,"color",color,strlen("red"),strlen("green"));
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	if(bxp_s_color_to_io(color,&param.color_io)==0)
	{
		return JSON_MSG_VALUE_RANGE_ERROR;
	}
	param.flash_interval = flash_interval;
	param.flash_time = flash_time;
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_LED;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


static json_msg_result_t json_write_ble_bxp_s_dev_close(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_DEV_CLOSE;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_s_get_adv(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_GET_ADV_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_s_set_adv(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	bxp_s_set_adv_t param;
	memset((uint8_t*)&param,0,sizeof(param));
	int adv_interval;
	int tx_power;
	int channel;
	result = cjson_number_legal_judgment(object,"channel",&channel,0,MAX_BXP_S_ADV_CHANNEL_NUM-1);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	param.channel = channel;


	cJSON *normal_adv = cJSON_GetObjectItem(object, "normal_adv");
	if(normal_adv)
	{
		result = cjson_number_legal_judgment(normal_adv,"adv_interval",&adv_interval,MIN_BXP_S_ADV_INTERVAL,MAX_BXP_S_ADV_INTERVAL);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		result = cjson_number_legal_judgment(normal_adv,"tx_power",&tx_power,-128,127);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		if(bxp_s_tx_power_is_ok((int8_t)tx_power)==0)
			return JSON_MSG_VALUE_RANGE_ERROR;
		param.normal.config_flag = 1;
		param.normal.adv_interval = adv_interval;
		param.normal.tx_power = tx_power;
	}
	cJSON *trigger_before_adv = cJSON_GetObjectItem(object, "trigger_before_adv");
	if(trigger_before_adv)
	{
		result = cjson_number_legal_judgment(trigger_before_adv,"adv_interval",&adv_interval,MIN_BXP_S_ADV_INTERVAL,MAX_BXP_S_ADV_INTERVAL);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		result = cjson_number_legal_judgment(trigger_before_adv,"tx_power",&tx_power,-128,127);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		if(bxp_s_tx_power_is_ok((int8_t)tx_power)==0)
			return JSON_MSG_VALUE_RANGE_ERROR;
		param.trigger_before.config_flag = 1;
		param.trigger_before.adv_interval = adv_interval;
		param.trigger_before.tx_power = tx_power;
	}
	cJSON *trigger_after_adv = cJSON_GetObjectItem(object, "trigger_after_adv");

	if(trigger_after_adv)
	{
		result = cjson_number_legal_judgment(trigger_after_adv,"adv_interval",&adv_interval,MIN_BXP_S_ADV_INTERVAL,MAX_BXP_S_ADV_INTERVAL);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		result = cjson_number_legal_judgment(trigger_after_adv,"tx_power",&tx_power,-128,127);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		if(bxp_s_tx_power_is_ok(tx_power)==0)
			return JSON_MSG_VALUE_RANGE_ERROR;
		param.trigger_after.config_flag = 1;
		param.trigger_after.adv_interval = adv_interval;
		param.trigger_after.tx_power = tx_power;
	}

	if(normal_adv)
	{
		if(trigger_before_adv || trigger_after_adv)
			return JSON_MSG_VALUE_RANGE_ERROR;
		param.type = BXP_S_ADV_NORMAL;
	}
	if(normal_adv==NULL && trigger_before_adv==NULL && trigger_after_adv==NULL)
		return JSON_MSG_LACK_OBJECT_ERROR;
	if(trigger_after_adv)
	{
		param.type = BXP_S_ADV_TRIGGER_AFTER;
	}
	if(trigger_before_adv)
	{
		param.type = BXP_S_ADV_TRIGGER_BEFORE_AND_AFTER;
	}

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_S;
	ble_ctrl.ctrl_type.bxp_s = BLE_BXP_S_CONN_CTRL_SET_ADV_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

void ble_conn_bxp_s_json_msg_deal(uint16_t msg_id,cJSON *object)
{
	json_msg_result_t error_code;
	if(JSON_MSG_CMD_WRITE(msg_id)==0)
		return;
	uint16_t cmd = msg_id - JSON_WRITE_CMD;
	switch(cmd)
	{
			case JSON_CMD_BXP_S_CONN:
				error_code = json_write_ble_bxp_s_conn(object);
				break;
			case JSON_CMD_BXP_S_GET_DEVINFO:
				error_code = json_write_ble_bxp_s_get_info(object);
				break;
			case JSON_CMD_BXP_S_GET_STATUS:
				error_code = json_write_ble_bxp_s_get_status(object);
				break;
			case JSON_CMD_BXP_S_TH_NOTIFY_SWITCH:
				error_code = json_write_ble_bxp_s_th_notify_switch(object);
				break;
			case JSON_CMD_BXP_S_3AXIS_NOTIFY_SWITCH:
				error_code = json_write_ble_bxp_s_3axis_notify(object);
				break;
			case JSON_CMD_BXP_S_GET_HISTORY_TH:
				error_code = json_write_ble_bxp_s_get_history_th(object);;
				break;
			case JSON_CMD_BXP_S_CLEAR_HISTORY_TH:
				error_code = json_write_ble_bxp_s_clear_history_th(object);
				break;
			case JSON_CMD_BXP_S_GET_TH_SENSOR_PARAM:
				error_code = json_write_ble_bxp_s_get_th_sensor_param(object);;
				break;
			case JSON_CMD_BXP_S_SET_TH_SENSOR_PARAM:
				error_code = json_write_ble_bxp_s_set_th_sensor_param(object);
				break;
			case JSON_CMD_BXP_S_GET_HALL_COUNT:
				error_code = json_write_ble_bxp_s_get_hall_count(object);;
				break;
			case JSON_CMD_BXP_S_CLEAR_HALL_COUNT:
				error_code = json_write_ble_bxp_s_clear_hall_count(object);
				break;
			case JSON_CMD_BXP_S_CTRL_LED:
				error_code = json_write_ble_bxp_s_ctrl_led(object);
				break;
			case JSON_CMD_BXP_S_DEV_CLOSE:
				error_code = json_write_ble_bxp_s_dev_close(object);
				break;
			case JSON_CMD_BXP_S_GET_ADV_PARAM:
				error_code = json_write_ble_bxp_s_get_adv(object);
				break;
			case JSON_CMD_BXP_S_SET_ADV_PARAM:
				error_code = json_write_ble_bxp_s_set_adv(object);
				break;
			default:
				return;
	}
	json_msg_write_resp(msg_id,error_code);
}



static void json_report_bxp_s_conn_result(ble_dev_conn_result_t result,esp_bd_addr_t mac,bxp_s_dev_info_t *ble_info,bxp_s_dev_status_t *ble_status)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_S_CONN_RESULT))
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
			cJSON_AddNumberToObject(data,"axis_type",ble_info->sensor.axis_type);
			cJSON_AddNumberToObject(data,"th_type",ble_info->sensor.th_type);
			cJSON_AddNumberToObject(data,"light_type",ble_info->sensor.light_type);
			cJSON_AddNumberToObject(data,"pir_type",ble_info->sensor.pir_type);
			cJSON_AddNumberToObject(data,"tof_type",ble_info->sensor.tof_type);

			cJSON_AddNumberToObject(data,"battery_level",ble_status->batt_level);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_bxp_s_dev_info(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_s_dev_info_t *ble_info)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_S_DEVINFO))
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
			cJSON_AddNumberToObject(data,"axis_type",ble_info->sensor.axis_type);
			cJSON_AddNumberToObject(data,"th_type",ble_info->sensor.th_type);
			cJSON_AddNumberToObject(data,"light_type",ble_info->sensor.light_type);
			cJSON_AddNumberToObject(data,"pir_type",ble_info->sensor.pir_type);
			cJSON_AddNumberToObject(data,"tof_type",ble_info->sensor.tof_type);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_bxp_s_dev_status(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_s_dev_status_t *ble_status)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_S_STATUS))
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

static void json_report_bxp_s_cmd_result(ble_dev_cmd_result_t result,esp_bd_addr_t mac,uint16_t json_cmd,uint8_t *buf,uint8_t len)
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

		switch(json_cmd)
		{
			case JSON_CMD_BXP_S_GET_TH_SENSOR_PARAM_RESULT:
				if(buf)
				{
					bxp_s_th_sampling_rate_t rate = *((bxp_s_th_sampling_rate_t*)buf);
					cJSON_AddNumberToObject(data,"sampling_rate",rate);
				}
				break;
			case JSON_CMD_BXP_S_GET_HALL_COUNT_RESULT:
				if(buf)
				{
					bxp_s_hall_count_t count = *((bxp_s_hall_count_t*)buf);
					cJSON_AddNumberToObject(data,"num",count);
				}
				break;
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_bxp_s_get_adv_result(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_s_adv_channel_param_t *param)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_S_GET_ADV_PARAM_RESULT))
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
			for(uint8_t i=0 ; i<MAX_BXP_S_ADV_CHANNEL_NUM ; i++)
			{
				uint8_t enable = param[i].adv_type!=BXP_S_ADV_DISABLE ? 1:0;

				cJSON *adv_object = cJSON_CreateObject();
				cJSON_AddNumberToObject(adv_object,"channel",i);
				cJSON_AddNumberToObject(adv_object,"enable",enable);
				if(enable)
				{
					cJSON_AddNumberToObject(adv_object,"channel_type",param[i].channel_type);
					cJSON *normal_adv,*trigger_before_adv,*trigger_after_adv;
					switch(param[i].channel_type)
					{
						case BXP_S_ADV_NORMAL:
							cJSON_AddItemToObject(adv_object, "normal_adv", normal_adv = cJSON_CreateObject());
							cJSON_AddNumberToObject(normal_adv,"adv_type",param[i].normal.adv_type);
							cJSON_AddNumberToObject(normal_adv,"adv_interval",param[i].normal.adv_interval);
							cJSON_AddNumberToObject(normal_adv,"tx_power",param[i].normal.tx_power);
							break;
						case BXP_S_ADV_TRIGGER_AFTER:
							cJSON_AddItemToObject(adv_object, "trigger_after_adv", trigger_after_adv = cJSON_CreateObject());
							cJSON_AddNumberToObject(trigger_after_adv,"adv_type",param[i].trigger_after.adv_type);
							cJSON_AddNumberToObject(trigger_after_adv,"adv_interval",param[i].trigger_after.adv_interval);
							cJSON_AddNumberToObject(trigger_after_adv,"tx_power",param[i].trigger_after.tx_power);
							break;
						case BXP_S_ADV_TRIGGER_BEFORE_AND_AFTER:
							cJSON_AddItemToObject(adv_object, "trigger_before_adv", trigger_before_adv = cJSON_CreateObject());
							cJSON_AddNumberToObject(trigger_before_adv,"adv_type",param[i].trigger_before.adv_type);
							cJSON_AddNumberToObject(trigger_before_adv,"adv_interval",param[i].trigger_before.adv_interval);
							cJSON_AddNumberToObject(trigger_before_adv,"tx_power",param[i].trigger_before.tx_power);
							cJSON_AddItemToObject(adv_object, "trigger_after_adv", trigger_after_adv = cJSON_CreateObject());
							cJSON_AddNumberToObject(trigger_after_adv,"adv_type",param[i].trigger_after.adv_type);
							cJSON_AddNumberToObject(trigger_after_adv,"adv_interval",param[i].trigger_after.adv_interval);
							cJSON_AddNumberToObject(trigger_after_adv,"tx_power",param[i].trigger_after.tx_power);
							break;
					}
				}
				cJSON_AddItemToArray(adv_array,adv_object);
			}	
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_bxp_s_th_data(esp_bd_addr_t mac,bxp_s_th_t *th)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_S_TH_NOTIFY))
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

static void json_report_bxp_s_3axis_data(esp_bd_addr_t mac,bxp_s_3axis_data_t *axis_data)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_S_3AXIS_NOTIFY))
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

static void json_report_bxp_s_history_th(esp_bd_addr_t mac,uint8_t data_num,bxp_s_history_th_t *history)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_S_HISTORY_TH_NOTIFY))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);

		cJSON *history_array = cJSON_CreateArray();
		cJSON_AddItemToObject(data,"history",history_array);
		if(data_num && history)
		{
			for(uint8_t i=0 ; i<data_num ; i++)
			{
				cJSON *object = cJSON_CreateObject();

				cJSON_AddNumberToObject(object,"timestamp",history[i].timestamp);
				sprintf(tempstr,"%1.1f",(float)history[i].temperature/10);
				cJSON_AddRawToObject(object,"temperature",tempstr);
				sprintf(tempstr,"%1.1f",(float)history[i].humidity/10);
				cJSON_AddRawToObject(object,"humidity",tempstr);
				cJSON_AddItemToArray(history_array,object);
			}
		}
		

	}
	else
		return;
	json_print_send_send_cmn(&root);
}


static void bxp_s_dfu_cmd_rsp_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	if(memcmp(bxp_s_dfu_dev.ctrl.mac,mac,6)!=0)
		return ;
	bxp_s_package_cmd_format_t *rsp = (bxp_s_package_cmd_format_t*)buf;
	if(len != (rsp->len+MIN_BXP_S_COMM_PACKAGE_CMD_LEN))
		return;

	switch(uuid.char_uuid.uuid.uuid16)
	{
		case BXP_S_CMD_UUID:
			
			switch(rsp->cmd)
			{
				case BXP_S_CMD_SOFTWARE_VER:
					{
						char software_ver[20+1] = {0};
						memcpy(software_ver,rsp->data,rsp->len);
						if(strstr(software_ver,BXP_S_IDENTIFY))
						{
							bxp_s_dfu_dev.is_bxp_s = 1;
						}
					}
					break;
			}
			break;
		case BXP_S_PASSWD_VERTIFY_UUID:
			switch(rsp->cmd)
			{
				case BXP_S_CMD_PASSWD_VERIFY_EN:
					//不需要验证密码则认为密码验证通过
					if(rsp->data[0]==0)
					{
						bxp_s_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY;
					}
					else 
					{
						//这里直接认为密码校验失败，因为只有密码长度为0时才判断是否需要密码校验
						bxp_s_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
					}
					break;
				case BXP_S_CMD_PASSWD_VERIFY:
					if(rsp->data[0] == BXP_S_CMD_WRITE_SUCCESS)
					{
						bxp_s_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY;
					}
					else 
					{
						bxp_s_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
					}
					break;
			}
			break;
	}
	bxp_s_dfu_dev.cmd_send_flag = 0;
}




static void bxp_s_conn_cmd_rsp_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	struct ble_conn_dev_list_t * dev =  ble_conn_dev_list_find_mac_and_type(mac,BLE_CONN_BXP_S);
	if(dev==NULL)
		return;

	dev->conn_timeout_timer = get_sys_time_ms();


	bxp_s_dev_info_t *dev_info = &(dev->info.bxp_s.info);
	bxp_s_dev_status_t *dev_status = &(dev->info.bxp_s.status);
	switch(uuid.char_uuid.uuid.uuid16)
	{
		case BXP_S_CMD_UUID:
			{
				bxp_s_package_cmd_format_t *rsp = (bxp_s_package_cmd_format_t*)buf;
				if(len != (rsp->len+MIN_BXP_S_COMM_PACKAGE_CMD_LEN))
					return;
				switch(rsp->cmd)
				{
					case BXP_S_CMD_BATT_LEVEL:
						dev_status->batt_level = rsp->data[0];
						break;
					case BXP_S_CMD_CLEAR_HISTORY_TH:
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_S_CLEAR_HISTORY_TH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
						break;
					case BXP_S_CMD_TH_SAMPLING_RATE:
						if(rsp->flag == BXP_S_COMM_CMD_READ)
						{
							bxp_s_th_sampling_rate_t rate = *((uint16_t*)rsp->data);
							rate = mk_htons(rate);
							json_report_bxp_s_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_S_GET_TH_SENSOR_PARAM_RESULT,(uint8_t*)&rate,sizeof(bxp_s_th_sampling_rate_t));
						}
						else
						{
							json_report_bxp_s_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_S_SET_TH_SENSOR_PARAM_RESULT,NULL,0);
						}
						ble_conn_ctrl_list_del_head();
						break;
					case BXP_S_CMD_HALL_COUNT:
						if(rsp->flag == BXP_S_COMM_CMD_READ)
						{
							bxp_s_hall_count_t count = *((uint16_t*)rsp->data);
							count = mk_htons(count);
							json_report_bxp_s_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_S_GET_HALL_COUNT_RESULT,(uint8_t*)&count,sizeof(bxp_s_hall_count_t));
						}
						else
						{
							json_report_bxp_s_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_S_CLEAR_HALL_COUNT_RESULT,NULL,0);
						}
						ble_conn_ctrl_list_del_head();
						break;

					case BXP_S_CMD_CTRL_LED:
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_S_CTRL_LED_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
						break;


					case BXP_S_CMD_COMPANY_NAME:
						memset(dev_info->company_name,0,sizeof(dev_info->company_name));
						memcpy(dev_info->company_name,rsp->data,rsp->len);
						break;
					case BXP_S_CMD_FIRMWARE_VER:
						memset(dev_info->firmware_ver,0,sizeof(dev_info->firmware_ver));
						memcpy(dev_info->firmware_ver,rsp->data,rsp->len);
						break;
					case BXP_S_CMD_SOFTWARE_VER:
						memset(dev_info->software_ver,0,sizeof(dev_info->software_ver));
						memcpy(dev_info->software_ver,rsp->data,rsp->len);
						if(strstr(dev_info->software_ver,BXP_S_IDENTIFY))
						{
							dev->info.bxp_s.is_bxp_s = 1;
						}
						break;
					case BXP_S_CMD_HARDWARE_VER:
						memset(dev_info->hardware_ver,0,sizeof(dev_info->hardware_ver));
						memcpy(dev_info->hardware_ver,rsp->data,rsp->len);
						break;
					case BXP_S_CMD_PRODUCT_MODEL:
						memset(dev_info->product_model,0,sizeof(dev_info->product_model));
						memcpy(dev_info->product_model,rsp->data,rsp->len);
						break;
					case BXP_S_CMD_SYS_RUNTIME:
						{
							uint32_t runtime = mk_htonl(*((uint32_t*)rsp->data));
							//计算系统开机时间戳
							dev->info.bxp_s.dev_satart_timestamp = get_timestamp()-runtime;
						}
						break;
					case BXP_S_CMD_SENSOR_TYPE:
						dev_info->sensor = *((bxp_s_sensor_type_t*)rsp->data);
						break;
					case BXP_S_CMD_ADV_CHANNEL_TYPE:
						for(uint8_t i=0 ; i<MAX_BXP_S_ADV_CHANNEL_NUM ; i++)
						{
							dev->info.bxp_s.adv[i].adv_type = rsp->data[i];
						}
						break;
					case BXP_S_CMD_ADV_TRIGGER_TYPE:
						{
							bxp_s_trigger_param_t *param = (bxp_s_trigger_param_t*)rsp->data;
							dev->info.bxp_s.adv[param->channel].trigger_type = param->type;
						}
						break;
					case BXP_S_CMD_NORMAL_ADV_PARAM:
						if(rsp->flag == BXP_S_COMM_CMD_READ)
						{
							memcpy(&dev->info.bxp_s.adv[rsp->data[0]].normal,rsp->data,sizeof(dev->info.bxp_s.adv[rsp->data[0]].normal));
							dev->info.bxp_s.adv[rsp->data[0]].normal.adv_interval = mk_htons(dev->info.bxp_s.adv[rsp->data[0]].normal.adv_interval);
							dev->info.bxp_s.adv[rsp->data[0]].normal.active_time = mk_htons(dev->info.bxp_s.adv[rsp->data[0]].normal.active_time);
							dev->info.bxp_s.adv[rsp->data[0]].normal.sleep_time = mk_htons(dev->info.bxp_s.adv[rsp->data[0]].normal.sleep_time);
							dev->info.bxp_s.adv[rsp->data[0]].normal.adv_len = MAX_BXP_S_ADV_DATA_LEN - (sizeof(bxp_s_normal_adv_param_t) - rsp->len -sizeof(dev->info.bxp_s.adv[rsp->data[0]].normal.adv_len));
						}
						else
						{
							
						}
						break;
					case BXP_S_CMD_TRIGGER_BEFORE_ADV_PARAM:
						if(rsp->flag == BXP_S_COMM_CMD_READ)
						{
							memcpy(&dev->info.bxp_s.adv[rsp->data[0]].trigger_before,rsp->data,sizeof(dev->info.bxp_s.adv[rsp->data[0]].trigger_before));
							dev->info.bxp_s.adv[rsp->data[0]].trigger_before.adv_interval = mk_htons(dev->info.bxp_s.adv[rsp->data[0]].trigger_before.adv_interval);
							dev->info.bxp_s.adv[rsp->data[0]].trigger_before.active_time = mk_htons(dev->info.bxp_s.adv[rsp->data[0]].trigger_before.active_time);
							dev->info.bxp_s.adv[rsp->data[0]].trigger_before.sleep_time = mk_htons(dev->info.bxp_s.adv[rsp->data[0]].trigger_before.sleep_time);
							dev->info.bxp_s.adv[rsp->data[0]].trigger_before.adv_len = MAX_BXP_S_ADV_DATA_LEN - (sizeof(bxp_s_trigger_before_adv_param_t) - rsp->len -sizeof(dev->info.bxp_s.adv[rsp->data[0]].trigger_before.adv_len));
						}
						else
						{
							
						}
						break;
					case BXP_S_CMD_TRIGGER_AFTER_ADV_PARAM:
						if(rsp->flag == BXP_S_COMM_CMD_READ)
						{	
							memcpy(&dev->info.bxp_s.adv[rsp->data[0]].trigger_after,rsp->data,sizeof(dev->info.bxp_s.adv[rsp->data[0]].trigger_after));
							dev->info.bxp_s.adv[rsp->data[0]].trigger_after.adv_interval = mk_htons(dev->info.bxp_s.adv[rsp->data[0]].trigger_after.adv_interval);
							dev->info.bxp_s.adv[rsp->data[0]].trigger_after.adv_time = mk_htons(dev->info.bxp_s.adv[rsp->data[0]].trigger_after.adv_time);
							dev->info.bxp_s.adv[rsp->data[0]].trigger_after.adv_len = MAX_BXP_S_ADV_DATA_LEN - (sizeof(bxp_s_trigger_after_adv_param_t) - rsp->len -sizeof(dev->info.bxp_s.adv[rsp->data[0]].trigger_after.adv_len));
						}
						else
						{
							
						}
						break;
					case BXP_S_CMD_DEV_CLOSE:
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_S_DEV_CLOSE_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
						break;
				}
				//收到应答，命令发送完成
				dev->cmd_send_flag = 0;
			}
			break;
		case BXP_S_PASSWD_VERTIFY_UUID:
			{
				bxp_s_package_cmd_format_t *rsp = (bxp_s_package_cmd_format_t*)buf;
				if(len != (rsp->len+MIN_BXP_S_COMM_PACKAGE_CMD_LEN))
					return;
				switch(rsp->cmd)
				{
					case BXP_S_CMD_PASSWD_VERIFY_EN:
						//不需要验证密码则认为密码验证通过
						if(rsp->data[0]==0)
						{
							dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY;
						}
						else 
						{
							//这里直接认为密码校验失败，因为只有密码长度为0时才判断是否需要密码校验
							dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
						}
						break;
					case BXP_S_CMD_PASSWD_VERIFY:
						if(rsp->data[0] == BXP_S_CMD_WRITE_SUCCESS)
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
			break;
		case BXP_S_3AXIS_NOTIFY_UUID:
			{
				bxp_s_package_cmd_format_t *rsp = (bxp_s_package_cmd_format_t*)buf;
				if(len != (rsp->len+MIN_BXP_S_COMM_PACKAGE_CMD_LEN))
					return;
				bxp_s_3axis_data_t *data = (bxp_s_3axis_data_t*)rsp->data;
				data->x_axis_data = mk_htons(data->x_axis_data);
				data->y_axis_data = mk_htons(data->y_axis_data);
				data->z_axis_data = mk_htons(data->z_axis_data);
				json_report_bxp_s_3axis_data(mac,data);
			}
			break;
		case BXP_S_TH_NOTIFY_UUID:
			{
				bxp_s_package_cmd_format_t *rsp = (bxp_s_package_cmd_format_t*)buf;
				if(len != (rsp->len+MIN_BXP_S_COMM_PACKAGE_CMD_LEN))
					return;
				bxp_s_th_t *data = (bxp_s_th_t*)rsp->data;
				data->temperature = mk_htons(data->temperature);
				data->humidity = mk_htons(data->humidity);
				json_report_bxp_s_th_data(mac,data);
			}
			break;
		case BXP_S_HISTORY_TH_UUID:
			{
				bxp_s_unpackage_cmd_format_t *rsp = (bxp_s_unpackage_cmd_format_t*)buf;
				if(len != (rsp->len+MIN_BXP_S_COMM_UNPACKAGE_CMD_LEN))
					return;
				rsp->pack_num = mk_htons(rsp->pack_num);
				rsp->pack_seq = mk_htons(rsp->pack_seq);
				bxp_s_history_th_t *data = (bxp_s_history_th_t*)rsp->data;
				for(uint8_t i=0 ; i<rsp->len/sizeof(bxp_s_history_th_t) ; i++)
				{
					data[i].timestamp = mk_htonl(data[i].timestamp);
					//1577836800 为2020年1月1号，如时间戳大于此事件表示beacon同步过时间，
					//如果小于此时间则认为timestamp为系统运行秒数,则需要加上beacon开机的时间戳
					if(data[i].timestamp<1577836800)
					{
						data[i].timestamp += dev->info.bxp_s.dev_satart_timestamp;
					}
					data[i].temperature = mk_htons(data[i].temperature);
					data[i].humidity = mk_htons(data[i].humidity);
				}
				json_report_bxp_s_history_th(mac,rsp->len/sizeof(bxp_s_history_th_t),data);
				dev->comm_timer = get_sys_time_ms();
			}
			break;
	}
}
					

static uint8_t bxp_s_cmd_send(esp_bd_addr_t mac,uint8_t rw,uint8_t cmd_flag,uint8_t *buf,uint8_t len)
{
	ble_dev_uuid_t ctrl_uuid;
	uint8_t cmd_buf[MAX_BLE_WRITE_DATA_LEN];
	ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
	ctrl_uuid.service_uuid.uuid.uuid16 = BXP_S_USER_SERVICE_UUID;
	ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
	ctrl_uuid.char_uuid.uuid.uuid16 = BXP_S_CMD_UUID;
	if(cmd_flag==BXP_S_CMD_PASSWD_VERIFY || cmd_flag==BXP_S_CMD_PASSWD_VERIFY_EN)
	{
		ctrl_uuid.char_uuid.uuid.uuid16 = BXP_S_PASSWD_VERTIFY_UUID;
	}
	cmd_buf[0] = BXP_S_COMM_CMD_MASTER_HEAD;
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
		if(memcmp(bxp_s_dfu_dev.ctrl.mac,mac,6)==0)
		{
			bxp_s_dfu_dev.cmd_send_flag = 1;
			bxp_s_dfu_dev.comm_timer = get_sys_time_ms();
		}
		
		LOG(DLOG_INFO,"cmd send success");
	}
	return result;
	
}

static void bxp_s_conn_read_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{


}
static void bxp_s_dfu_read_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{

}
static void bxp_s_dfu_write_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t write_result)
{
	//已有连接设备的升级时bxp_s_dfu_dev未被赋值
//	if(memcmp(bxp_s_dfu_dev.ctrl.mac,mac,6)!=0)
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

static bool bxp_s_dfu_connect_apploader_judge(esp_bd_addr_t mac,ble_conn_type_t type,uint16_t mtu)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	//非升级情况不进入
	if(ctrl==NULL || ctrl->type!=BLE_CONN_ALL || ctrl->ctrl_type.all !=BLE_ALL_DEV_DFU)
	{
		return false;
	}
	//只有BXP-S设备升级才进入
	if(ctrl->multi_type==BLE_CONN_BXP_S && ctrl->ctrl_is_run)
	{
		update_siliconlabs_dfu_mtu(mtu);
        clear_silicon_cmd_send_flag(); //执行silicon DFU命令时将该标志置1，会断开silicon beacon再重连silicon beacon，此处置0表示命令执行完
		LOG(DLOG_INFO,"apploader connect success\r\n");
		return true;
	}
    return false;
}
static bool bxp_s_dfu_active_disconnect_judge_deal(esp_bd_addr_t mac)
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



void ble_conn_bxp_s_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param)
{

	switch(event)
	{
		case BLE_CENTRAL_EVENT_CONN:
			break;
		case BLE_CENTRAL_EVENT_DISCON:
			{
				if(bxp_s_dfu_active_disconnect_judge_deal(param->discon.mac))
                    return;
				
				struct ble_conn_dev_list_t * dev =  ble_conn_dev_list_find_mac(param->discon.mac);
				//已有连接断开处理，这里均是异常断开连接，因为主动断开连接时，设备均已被删除
				if(dev)
				{
					if(dev->type == BLE_CONN_BXP_S)
					{
						LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON err disc");
						json_report_ble_conn_discon(dev->mac,BLE_DISC_REASON_UNKNOW);

						//删除蓝牙连接设备列表中的设备
						ble_conn_dev_list_del_mac(dev->mac);

						//if ctrl no complete but discon, conn ctrl not del,so need del
						struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run(param->discon.mac,BLE_CONN_BXP_S);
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
					struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->discon.mac,BLE_CONN_BXP_S);
					if(ctrl==NULL || (ctrl && ctrl->ctrl_type.bxp_s!=BLE_BXP_S_CONN_CTRL_CONN))
						return;
					LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON deal ctrl");
					//连接失败处理,主动断开连接不会进入这里

					json_report_bxp_s_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
				}
			}
			break;
		case BLE_CENTRAL_EVENT_SRVC_DIS_CMPL:

			break;
		case BLE_CENTRAL_EVENT_MTU_UPDATE:
			{	//以MTU配置完成认为链接成功
				if(bxp_s_dfu_connect_apploader_judge(param->mtu.mac,BLE_CONN_BXP_T,param->mtu.mtu))
                    return;
				struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->mtu.mac,BLE_CONN_BXP_S);
				if(ctrl==NULL || (ctrl  &&  ctrl->ctrl_type.bxp_s!=BLE_BXP_S_CONN_CTRL_CONN))
					return;
				LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_MTU_UPDATE");
				ble_conn_dev_list_add(ctrl->type,ctrl->mac);
			}
			break;
		case BLE_CENTRAL_EVENT_READ:
			bxp_s_conn_read_deal(param->read.mac,param->read.uuid,param->read.data,param->read.len);
			bxp_s_dfu_read_deal(param->read.mac,param->read.uuid,param->read.data,param->read.len);
			break;
		case BLE_CENTRAL_EVENT_WRITE:
			bxp_s_dfu_write_deal(param->write.mac,param->write.uuid,param->write.write_result);
			break;
		case BLE_CENTRAL_EVENT_NOTIFY:
			bxp_s_dfu_cmd_rsp_deal(param->notify.mac,param->notify.uuid,param->notify.data,param->notify.len);
			bxp_s_conn_cmd_rsp_deal(param->notify.mac,param->notify.uuid,param->notify.data,param->notify.len);		
			break;
	}
}




void ble_conn_bxp_s_ctrl_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl!=NULL  && ctrl->type==BLE_CONN_BXP_S)
	{
	}
	else
		return;
		
	switch(ctrl->ctrl_type.bxp_s)
	{
		case BLE_BXP_S_CONN_CTRL_CONN:
		/*	if(get_ble_scan_state()==0)
			{
				json_report_bxp_s_conn_result(BLE_CONN_FALSE_BLE_CLOSE,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}*/
			if(ble_conn_dev_list_find_mac(ctrl->mac))
			{
				json_report_bxp_s_conn_result(BLE_CONN_FALSE_DEV_CONNECTED,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}
			if(ble_conn_dev_list_num()>=MAX_BLE_CENTRAL_CONN_NUM)
			{
				json_report_bxp_s_conn_result(BLE_CONN_FALSE_GW_MAX_CONN,ctrl->mac,NULL,NULL);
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
					json_report_bxp_s_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,ctrl->mac,NULL,NULL);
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
						json_report_bxp_s_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_ERR,"ble_central_connect ret=0");
					}
				}
				break;
			}
			break;
		case BLE_BXP_S_CONN_CTRL_GET_INFO:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						json_report_bxp_s_dev_info(BLE_DEV_CMD_SUCCESS,ctrl->mac,&ble_dev->info.bxp_s.info);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_s_dev_info(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_INFO,"ble not support");
					}
				}
				else
				{
					json_report_bxp_s_dev_info(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble not connect");
				}	
			}
			break;
		case BLE_BXP_S_CONN_CTRL_GET_STATUS:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						//等待处理
					}
					else
					{
						json_report_bxp_s_dev_status(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_INFO,"ble not support");
					}
				}
				else
				{
					json_report_bxp_s_dev_status(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble not connect");
				}	
			}
			break;
		case BLE_BXP_S_CONN_CTRL_TH_NOTIFY_SWITCH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						ble_dev_uuid_t ctrl_uuid;
						ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
						ctrl_uuid.service_uuid.uuid.uuid16 = BXP_S_USER_SERVICE_UUID;
						ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
						ctrl_uuid.char_uuid.uuid.uuid16 = BXP_S_TH_NOTIFY_UUID;
						ble_central_set_notify_state(ctrl->mac, ctrl_uuid, ctrl->buf[0]);
						
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_BXP_S_TH_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_TH_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_s_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_S_TH_NOTIFY_SWITCH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_S_CONN_CTRL_3AXIS_NOTIFY_SWITCH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						ble_dev_uuid_t ctrl_uuid;
						ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
						ctrl_uuid.service_uuid.uuid.uuid16 = BXP_S_USER_SERVICE_UUID;
						ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
						ctrl_uuid.char_uuid.uuid.uuid16 = BXP_S_3AXIS_NOTIFY_UUID;
						ble_central_set_notify_state(ctrl->mac, ctrl_uuid, ctrl->buf[0]);
						
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_BXP_S_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_s_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_S_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;

		case BLE_BXP_S_CONN_CTRL_GET_HISTORY_TH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						//等待处理
						
					}
					else
					{
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_GET_HISTORY_TH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_s_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_S_GET_HISTORY_TH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_S_CONN_CTRL_CLEAR_HISTORY_TH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						bxp_s_cmd_send(ctrl->mac,BXP_S_COMM_CMD_WRITE,BXP_S_CMD_CLEAR_HISTORY_TH,NULL,0);
					}
					else
					{
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_CLEAR_HISTORY_TH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_s_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_S_CLEAR_HISTORY_TH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_S_CONN_CTRL_GET_TH_SENSOR_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						bxp_s_cmd_send(ctrl->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_TH_SAMPLING_RATE,NULL,0);
					}
					else
					{
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_GET_TH_SENSOR_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_s_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_S_GET_TH_SENSOR_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_S_CONN_CTRL_SET_TH_SENSOR_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						bxp_s_th_sampling_rate_t rate = *((bxp_s_th_sampling_rate_t*)ctrl->buf);
						rate = mk_htons(rate);
						bxp_s_cmd_send(ctrl->mac,BXP_S_COMM_CMD_WRITE,BXP_S_CMD_TH_SAMPLING_RATE,(uint8_t*)&rate,sizeof(bxp_s_th_sampling_rate_t));
					}
					else
					{
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_SET_TH_SENSOR_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_s_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_S_SET_TH_SENSOR_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_S_CONN_CTRL_GET_HALL_COUNT:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						bxp_s_cmd_send(ctrl->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_HALL_COUNT,NULL,0);
					}
					else
					{
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_GET_HALL_COUNT_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_s_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_S_GET_HALL_COUNT_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_S_CONN_CTRL_CLEAR_HALL_COUNT:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						bxp_s_cmd_send(ctrl->mac,BXP_S_COMM_CMD_WRITE,BXP_S_CMD_HALL_COUNT,NULL,0);
					}
					else
					{
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_CLEAR_HALL_COUNT_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_s_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_S_CLEAR_HALL_COUNT_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		
		case BLE_BXP_S_CONN_CTRL_LED:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						bxp_s_ctrl_led_t *param = (bxp_s_ctrl_led_t*)ctrl->buf;
						param->flash_interval = mk_htons(param->flash_interval);
						param->flash_time = mk_htons(param->flash_time);
						bxp_s_cmd_send(ble_dev->mac,BXP_S_COMM_CMD_WRITE,BXP_S_CMD_CTRL_LED,(uint8_t*)param,sizeof(bxp_s_ctrl_led_t));
					}
					else
					{
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_CTRL_LED_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_s_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_S_CTRL_LED_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;

		case BLE_BXP_S_CONN_CTRL_DEV_CLOSE:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						bxp_s_cmd_send(ble_dev->mac,BXP_S_COMM_CMD_WRITE,BXP_S_CMD_DEV_CLOSE,NULL,0);
					}
					else
					{
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_DEV_CLOSE_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_s_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_S_DEV_CLOSE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_S_CONN_CTRL_GET_ADV_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						json_report_bxp_s_get_adv_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,ble_dev->info.bxp_s.adv);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_s_get_adv_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_s_get_adv_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_S_CONN_CTRL_SET_ADV_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				bxp_s_set_adv_t *set_adv = (bxp_s_set_adv_t*)ctrl->buf;
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_S)
					{
						//通道未使能
						if(ble_dev->info.bxp_s.adv[set_adv->channel].adv_type==BXP_S_ADV_DISABLE)
						{
							json_report_bxp_s_cmd_result(BLE_DEV_CMD_CHANNEL_NO_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_SET_ADV_PARAM_RESULT,NULL,0);
							ble_conn_ctrl_list_del_head();
							break;
						}
						//通道为normal，但是配置的不是
						if(ble_dev->info.bxp_s.adv[set_adv->channel].channel_type==BXP_S_ADV_NORMAL && set_adv->type!=BXP_S_ADV_NORMAL)
						{
							json_report_bxp_s_cmd_result(BLE_DEV_CMD_CHANNEL_NO_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_SET_ADV_PARAM_RESULT,NULL,0);
							ble_conn_ctrl_list_del_head();
							break;
						}
						//通道为trigger，但是配置的normal 或者normal+trigger
						if(ble_dev->info.bxp_s.adv[set_adv->channel].channel_type==BXP_S_ADV_TRIGGER_AFTER && (set_adv->type==BXP_S_ADV_TRIGGER_BEFORE_AND_AFTER||set_adv->type==BXP_S_ADV_NORMAL))
						{
							json_report_bxp_s_cmd_result(BLE_DEV_CMD_CHANNEL_NO_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_SET_ADV_PARAM_RESULT,NULL,0);
							ble_conn_ctrl_list_del_head();
							break;
						}
						//通道为normal+trigger 配置为normal
						if(ble_dev->info.bxp_s.adv[set_adv->channel].channel_type==BXP_S_ADV_TRIGGER_BEFORE_AND_AFTER && set_adv->type==BXP_S_ADV_NORMAL)
						{
							json_report_bxp_s_cmd_result(BLE_DEV_CMD_CHANNEL_NO_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_SET_ADV_PARAM_RESULT,NULL,0);
							ble_conn_ctrl_list_del_head();
							break;
						}
					}
					else
					{
						json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_S_SET_ADV_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{

					json_report_bxp_s_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_S_SET_ADV_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		default:
			break;
	}
}
void ble_conn_bxp_s_wait_scan_conn_deal(void)
{
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
	if(current==NULL)
		return;
	//设备类型不对，命令类型不对，设备正在连接都直接退出
	if(current->type!=BLE_CONN_BXP_S || current->ctrl_type.bxp_s!= BLE_BXP_S_CONN_CTRL_CONN || current->ctrl_is_run==0 || current->is_connecting)
		return ;


	//未连接，且等待扫描超时
	if(timepassed_ms(current->timer,BLE_CONN_WAIT_SCAN_TIMEOUT))
	{
		json_report_bxp_s_conn_result(BLE_CONN_FALSE_DEV_NOT_FOUND,current->mac,NULL,NULL);
		ble_conn_ctrl_list_del_head();
		return;
	}
			//设备被扫描到，发起连接
	struct gw_around_ble_list_t ble_dev;
	if(gw_around_ble_list_find_mac(current->mac,&ble_dev) )
	{
		if(ble_dev.connectable==0)
		{
			json_report_bxp_s_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,current->mac,NULL,NULL);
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
				json_report_bxp_s_conn_result(BLE_CONN_FALSE_CONN_FAIL,current->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_ERR,"ble_central_connect ret=0");
			}
			
		}
	}
}

void ble_conn_bxp_s_cmd_timeout_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl==NULL)
		return ;
	if(ctrl->type==BLE_CONN_BXP_S && ctrl->ctrl_is_run && timepassed_ms(ctrl->timer,BXP_S_COMM_ERROR_TIMEOUT))
	{
		uint16_t  mqtt_cmd=0;
		switch(ctrl->ctrl_type.bxp_s)
		{
			case BLE_BXP_S_CONN_CTRL_CLEAR_HISTORY_TH:
				mqtt_cmd = JSON_CMD_BXP_S_CLEAR_HISTORY_TH_RESULT;
				break;
			case BLE_BXP_S_CONN_CTRL_GET_TH_SENSOR_PARAM:
				mqtt_cmd = JSON_CMD_BXP_S_GET_TH_SENSOR_PARAM_RESULT;
				break;
			case BLE_BXP_S_CONN_CTRL_SET_TH_SENSOR_PARAM:
				mqtt_cmd = JSON_CMD_BXP_S_SET_TH_SENSOR_PARAM_RESULT;
				break;
			case BLE_BXP_S_CONN_CTRL_GET_HALL_COUNT:
				mqtt_cmd = JSON_CMD_BXP_S_GET_HALL_COUNT_RESULT;
				break;
			case BLE_BXP_S_CONN_CTRL_CLEAR_HALL_COUNT:
				mqtt_cmd = JSON_CMD_BXP_S_CLEAR_HALL_COUNT_RESULT;
				break;
			case BLE_BXP_S_CONN_CTRL_LED:
				mqtt_cmd = JSON_CMD_BXP_S_CTRL_LED_RESULT;
				break;

			case BLE_BXP_S_CONN_CTRL_DEV_CLOSE:
				mqtt_cmd = JSON_CMD_BXP_S_DEV_CLOSE_RESULT;
				break;
			default:
				return ;
				break;
		}
		json_report_bxp_s_cmd_result(BLE_DEV_CMD_NOT_RESP,ctrl->mac,mqtt_cmd,ctrl->buf,ctrl->len);
		ble_conn_ctrl_list_del_head();
	}
}

void ble_conn_bxp_s_comm_deal(void)
{
	//看命令列表头是否是bxp-s的命令
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl && ctrl->type==BLE_CONN_BXP_S && ctrl->ctrl_is_run)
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
			LOG(DLOG_INFO,"ble_bxp_s_comm_process start deal");
			dev->comm_state = 1;
			break;
		case 1:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BXP_S_USER_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BXP_S_PASSWD_VERTIFY_UUID;
			if(ble_central_check_uuid(dev->mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_WRITE|ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0)
			{
				json_report_bxp_s_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return;
			}
			else
			{
				ble_central_set_notify_state(dev->mac,ctrl_uuid,1);
				if(ctrl->len)
				{
					if(bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_WRITE,BXP_S_CMD_PASSWD_VERIFY,ctrl->buf,ctrl->len))
						dev->comm_state = 2;
				}
				else
				{
					if(bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_PASSWD_VERIFY_EN,NULL,0))
						dev->comm_state = 2;
				}	
			}
			break;
		case 2:
			//等待命令回复
			if(dev->cmd_send_flag==0)
			{
				if(dev->passwd_vertify_flag==BLE_PASSWD_VERTIFY_FAIL)
				{
					json_report_bxp_s_conn_result(BLE_CONN_FALSE_PASSWD_VERIFY_ERROR,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
					ble_conn_dev_list_del_mac(dev->mac);
					return ;
				}
				else if(dev->passwd_vertify_flag==BLE_PASSWD_VERTIFY)
				{
					ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.service_uuid.uuid.uuid16 = BXP_S_USER_SERVICE_UUID;
					ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.char_uuid.uuid.uuid16 = BXP_S_CMD_UUID;
					ble_central_set_notify_state(dev->mac,ctrl_uuid,1);
					if(bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_SOFTWARE_VER,NULL,0))	
						dev->comm_state = 3;
				}
			}
			//命令没有回复则可能是设备类型错误导致无回复
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				LOG(DLOG_ERR,"passwd vertify timeout fail");
				json_report_bxp_s_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return ;
			}
			break;
		case 3:
			if(dev->cmd_send_flag==0)
			{
				if(dev->info.bxp_s.is_bxp_s==0)
				{
					json_report_bxp_s_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
					ble_conn_dev_list_del_mac(dev->mac);
					return ;
				}
				if(bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_COMPANY_NAME,NULL,0))
					dev->comm_state = 4;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 2;
				dev->cmd_send_flag = 0;
			}
			break;
		case 4:
			if(dev->cmd_send_flag==0 && bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_FIRMWARE_VER,NULL,0))
			{
				dev->comm_state = 5;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 3;
				dev->cmd_send_flag = 0;
			}
			break;

		case 5:
			if(dev->cmd_send_flag==0 && bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_HARDWARE_VER,NULL,0))
			{	
				dev->comm_state = 6;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 4;
				dev->cmd_send_flag = 0;
			}
			break;
		case 6:
			if(dev->cmd_send_flag==0 && bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_PRODUCT_MODEL,NULL,0))
			{
				dev->comm_state = 7;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 5;
				dev->cmd_send_flag = 0;
			}
			break;
		case 7:
			if(dev->cmd_send_flag==0 && bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_SENSOR_TYPE,NULL,0))
			{
				dev->comm_state = 8;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 6;
				dev->cmd_send_flag = 0;
			}
			break;
		case 8:
			if(dev->cmd_send_flag==0 && bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_SYS_RUNTIME,NULL,0))
			{
				dev->comm_state = 10;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 7;
				dev->cmd_send_flag = 0;
			}
			break;

		//获取广播数据
		case 10:
			if(dev->cmd_send_flag==0 && bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_ADV_CHANNEL_TYPE,NULL,0))
			{
				dev->comm_state = 11;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 8;
				dev->cmd_send_flag = 0;
			}
			break;
		
		case 11:
			if(dev->cmd_send_flag==0)
			{
				for(; dev->info.bxp_s.adv_channel<MAX_BXP_S_ADV_CHANNEL_NUM ;dev->info.bxp_s.adv_channel++)
				{
					LOG(DLOG_INFO,"dev->info.bxp_s.adv_channel=%d,en=%d",dev->info.bxp_s.adv_channel,dev->info.bxp_s.adv[dev->info.bxp_s.adv_channel].adv_type);
					if(dev->info.bxp_s.adv[dev->info.bxp_s.adv_channel].adv_type!=BXP_S_ADV_DISABLE)
					{
						dev->comm_state = 12;
						break;
					}
				}
				if(dev->info.bxp_s.adv_channel==MAX_BXP_S_ADV_CHANNEL_NUM)
					dev->comm_state = 17;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 10;
				dev->cmd_send_flag = 0;
			}
			break;
		case 12:
			if(dev->cmd_send_flag==0 && bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_NORMAL_ADV_PARAM,&dev->info.bxp_s.adv_channel,1))
			{
				dev->comm_state = 13;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 11;
				dev->cmd_send_flag = 0;
			}
			break;

		case 13:
			if(dev->cmd_send_flag==0 && bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_TRIGGER_BEFORE_ADV_PARAM,&dev->info.bxp_s.adv_channel,1))
			{
				dev->comm_state = 14;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 12;
				dev->cmd_send_flag = 0;
			}
			break;
		case 14:
			if(dev->cmd_send_flag==0 && bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_TRIGGER_AFTER_ADV_PARAM,&dev->info.bxp_s.adv_channel,1))
			{
				dev->comm_state = 15;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 13;
				dev->cmd_send_flag = 0;
			}
			break;
		case 15:
			if(dev->cmd_send_flag==0 && bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_ADV_TRIGGER_TYPE,&dev->info.bxp_s.adv_channel,1))
			{
				dev->comm_state = 16;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 14;
				dev->cmd_send_flag = 0;
			}
			break;
		case 16:
			if(dev->cmd_send_flag==0)
			{
				if(dev->info.bxp_s.adv[dev->info.bxp_s.adv_channel].trigger_type!=BXP_S_TRIGGER_NO)
				{
					if(dev->info.bxp_s.adv[dev->info.bxp_s.adv_channel].trigger_before.adv_type!=BXP_S_ADV_DISABLE)
					{
						dev->info.bxp_s.adv[dev->info.bxp_s.adv_channel].channel_type = BXP_S_ADV_TRIGGER_BEFORE_AND_AFTER;
					}
					else
					{
						dev->info.bxp_s.adv[dev->info.bxp_s.adv_channel].channel_type = BXP_S_ADV_TRIGGER_AFTER;
					}
				}
				else
				{
					dev->info.bxp_s.adv[dev->info.bxp_s.adv_channel].channel_type = BXP_S_ADV_NORMAL;
				}
				dev->info.bxp_s.adv_channel++;
				if(dev->info.bxp_s.adv_channel<MAX_BXP_S_ADV_CHANNEL_NUM)
				{
					dev->comm_state = 11;
				}
				else
					dev->comm_state = 17;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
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
			if(dev->cmd_send_flag==0 && bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_BATT_LEVEL,NULL,0))
			{
				dev->comm_state = 21;
			}
			break;

		case 21:
			if(dev->cmd_send_flag==0)
			{
				//这里同时处理连接与获取设备状态，减少获取状态代码
				if(ctrl->ctrl_type.bxp_s == BLE_BXP_S_CONN_CTRL_CONN)
				{
					json_report_bxp_s_conn_result(BLE_CONN_SUCCESS,dev->mac,&dev->info.bxp_s.info,&dev->info.bxp_s.status);
				}
				else
				{
					json_report_bxp_s_dev_status(BLE_DEV_CMD_SUCCESS,dev->mac,&dev->info.bxp_s.status);
				}
				ble_conn_ctrl_list_del_head();
				dev->comm_state = 30;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 20;
				dev->cmd_send_flag = 0;
			}
			break;

			

			
		case 30:
			switch(ctrl->ctrl_type.bxp_s)
			{
				case BLE_BXP_S_CONN_CTRL_GET_STATUS:
					dev->comm_state = 20;
					break;
				case BLE_BXP_S_CONN_CTRL_SET_ADV_PARAM:
					dev->comm_state = 40;
					break;
				case BLE_BXP_S_CONN_CTRL_GET_HISTORY_TH:
					dev->comm_state = 50;
					break;
				default:
					break;
			}
			break;
			

		case 40:
			{
				bxp_s_set_adv_t *set_adv = (bxp_s_set_adv_t*)ctrl->buf;
				if(set_adv->normal.config_flag)
				{
					bxp_s_normal_adv_param_t param = dev->info.bxp_s.adv[set_adv->channel].normal;
					param.adv_interval = mk_htons(set_adv->normal.adv_interval);
					param.tx_power = set_adv->normal.tx_power;

					param.active_time = mk_htons(param.active_time);
					param.sleep_time = mk_htons(param.sleep_time);
					uint8_t len = sizeof(param) - (MAX_BXP_S_ADV_DATA_LEN - param.adv_len) - sizeof(param.adv_len);
					if(bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_WRITE,BXP_S_CMD_NORMAL_ADV_PARAM,(uint8_t*)&param,len))
					{
						dev->comm_state = 41;
					}
				}
				else
				{
					dev->comm_state = 41;;
				}	
			}
			break;
		case 41:
			if(dev->cmd_send_flag==0)
			{
				bxp_s_set_adv_t *set_adv = (bxp_s_set_adv_t*)ctrl->buf;
				if(set_adv->normal.config_flag)
				{
					dev->info.bxp_s.adv[set_adv->channel].normal.adv_interval = set_adv->normal.adv_interval;
					dev->info.bxp_s.adv[set_adv->channel].normal.tx_power = set_adv->normal.tx_power;
				}
				if(set_adv->trigger_after.config_flag)
				{
					bxp_s_trigger_after_adv_param_t param = dev->info.bxp_s.adv[set_adv->channel].trigger_after;
					param.adv_interval = mk_htons(set_adv->trigger_after.adv_interval);
					param.tx_power = set_adv->trigger_after.tx_power;
					
					param.adv_time = mk_htons(param.adv_time);
					uint8_t len = sizeof(param) - (MAX_BXP_S_ADV_DATA_LEN - param.adv_len) - sizeof(param.adv_len);
					if(bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_WRITE,BXP_S_CMD_TRIGGER_AFTER_ADV_PARAM,(uint8_t*)&param,len))
					{
						dev->comm_state = 42;
						break;
					}
				}
				else
				{
					dev->comm_state = 42;
				}
				break;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 40;
				dev->cmd_send_flag = 0;
			}
			break;
		case 42:
			if(dev->cmd_send_flag==0)
			{
				bxp_s_set_adv_t *set_adv = (bxp_s_set_adv_t*)ctrl->buf;
				if(set_adv->trigger_after.config_flag)
				{
					dev->info.bxp_s.adv[set_adv->channel].trigger_after.adv_interval = set_adv->trigger_after.adv_interval;
					dev->info.bxp_s.adv[set_adv->channel].trigger_after.tx_power = set_adv->trigger_after.tx_power;
				}
				if(set_adv->trigger_before.config_flag)
				{
					bxp_s_trigger_before_adv_param_t param = dev->info.bxp_s.adv[set_adv->channel].trigger_before;
					param.adv_interval = mk_htons(set_adv->trigger_before.adv_interval);
					param.tx_power = set_adv->trigger_before.tx_power;
					
					param.active_time = mk_htons(param.active_time);
					param.sleep_time = mk_htons(param.sleep_time);
					uint8_t len = sizeof(param) - (MAX_BXP_S_ADV_DATA_LEN - param.adv_len) - sizeof(param.adv_len);
					if(bxp_s_cmd_send(dev->mac,BXP_S_COMM_CMD_WRITE,BXP_S_CMD_TRIGGER_BEFORE_ADV_PARAM,(uint8_t*)&param,len))
					{
						dev->comm_state = 43;
						break;
					}
				}
				else
				{
					dev->comm_state = 43;
				}
				break;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 41;
				dev->cmd_send_flag = 0;
			}
			break;
		case 43:
			if(dev->cmd_send_flag==0)
			{
				bxp_s_set_adv_t *set_adv = (bxp_s_set_adv_t*)ctrl->buf;
				if(set_adv->trigger_before.config_flag)
				{
					dev->info.bxp_s.adv[set_adv->channel].trigger_before.adv_interval = set_adv->trigger_before.adv_interval;
					dev->info.bxp_s.adv[set_adv->channel].trigger_before.tx_power = set_adv->trigger_before.tx_power;
				}
				json_report_bxp_s_cmd_result(BLE_DEV_CMD_SUCCESS,dev->mac,JSON_CMD_BXP_S_SET_ADV_PARAM_RESULT,NULL,0);
				ble_conn_ctrl_list_del_head();
				dev->comm_state = 30;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 42;
				dev->cmd_send_flag = 0;
			}
			break;

		//历史温湿度获取
		case 50:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BXP_S_USER_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BXP_S_HISTORY_TH_UUID;
			if(ble_central_set_notify_state(dev->mac,ctrl_uuid,BLE_UUID_OPEN_INDICATE))
			{
				dev->comm_state = 51;
				dev->comm_timer = get_sys_time_ms();
				json_report_bxp_s_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_BXP_S_GET_HISTORY_TH_RESULT,NULL,0);
			}
			break;
		case 51:
			//超过一定的时间定时器没有刷新，则认为没有历史数据上发了
			if(timepassed_ms(dev->comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.service_uuid.uuid.uuid16 = BXP_S_USER_SERVICE_UUID;
				ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
				ctrl_uuid.char_uuid.uuid.uuid16 = BXP_S_HISTORY_TH_UUID;
				if(ble_central_set_notify_state(dev->mac,ctrl_uuid,0))
				{
					//20251029 by ysh等待无数据了在删除ctrl，否则在现有触发的机制下无法关闭indicate
					ble_conn_ctrl_list_del_head();
					dev->comm_state = 30;
				}
			}
			break;
	}
}


static void ble_conn_bxp_s_dfu_dev_init(ble_conn_dfu_ctrl_t ctrl)
{
	memset((uint8_t*)&bxp_s_dfu_dev,0,sizeof(bxp_s_dfu_dev));
	bxp_s_dfu_dev.ctrl = ctrl;
	bxp_s_dfu_dev.passwd_vertify_flag = BLE_PASSWD_NO_VERTIFY;
}
static ble_dev_vertify_result_t ble_conn_bxp_s_vertify(void)
{
	ble_dev_vertify_result_t ret = BLE_DEV_VERTIFY_PROCESS;
	ble_dev_uuid_t ctrl_uuid;
	//刚连接上就断开
	if(ble_central_get_dev_info(bxp_s_dfu_dev.ctrl.mac)==NULL)
	{
		bxp_s_dfu_dev.error_status = BLE_MULTI_DFU_CONN_FAIL;
		return BLE_DEV_VERTIFY_FAIL;
	}
	//设备已经在升级模式
	if(silicon_in_apploader_mode(bxp_s_dfu_dev.ctrl.mac))
	{
		//这里用于区分BXP_TAG,bxp_tag用silicon_in_apploader_mode函数会直接判断通过
		//当BXP-S处于2阶段升级模式时，是没有AA00的服务与特征，且TAG存在特征
		ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
		ctrl_uuid.service_uuid.uuid.uuid16 = BXP_S_USER_SERVICE_UUID;
		ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
		ctrl_uuid.char_uuid.uuid.uuid16 = BXP_S_CMD_UUID;
		if(ble_central_check_uuid(bxp_s_dfu_dev.ctrl.mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_WRITE|ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0)
		{
			return BLE_DEV_VERTIFY_SUCCESS;
		}
		else
		{
			bxp_s_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
			return BLE_DEV_VERTIFY_FAIL;
		}
	}
	switch(bxp_s_dfu_dev.state)
	{
		case 0:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BXP_S_USER_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BXP_S_PASSWD_VERTIFY_UUID;
			if(ble_central_check_uuid(bxp_s_dfu_dev.ctrl.mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_WRITE|ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0)
			{
				bxp_s_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}
			else
			{
				ble_central_set_notify_state(bxp_s_dfu_dev.ctrl.mac,ctrl_uuid,1);
				if(strlen(bxp_s_dfu_dev.ctrl.passwd))
				{
					if(bxp_s_cmd_send(bxp_s_dfu_dev.ctrl.mac,BXP_S_COMM_CMD_WRITE,BXP_S_CMD_PASSWD_VERIFY,(uint8_t*)bxp_s_dfu_dev.ctrl.passwd,strlen(bxp_s_dfu_dev.ctrl.passwd)))
						bxp_s_dfu_dev.state = 1;
				}
				else
				{
					if(bxp_s_cmd_send(bxp_s_dfu_dev.ctrl.mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_PASSWD_VERIFY_EN,NULL,0))
						bxp_s_dfu_dev.state = 1;
				}	
			}
			break;
		case 1:
			if(bxp_s_dfu_dev.cmd_send_flag==0)
			{
				if(bxp_s_dfu_dev.passwd_vertify_flag==BLE_PASSWD_VERTIFY_FAIL)
				{
					bxp_s_dfu_dev.error_status = BLE_MULTI_DFU_PASSWD_VERTIFY_FAIL;
					return BLE_DEV_VERTIFY_FAIL;
				}
				else if(bxp_s_dfu_dev.passwd_vertify_flag==BLE_PASSWD_VERTIFY)
				{
					ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.service_uuid.uuid.uuid16 = BXP_S_USER_SERVICE_UUID;
					ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.char_uuid.uuid.uuid16 = BXP_S_CMD_UUID;
					ble_central_set_notify_state(bxp_s_dfu_dev.ctrl.mac,ctrl_uuid,1);
					if(bxp_s_cmd_send(bxp_s_dfu_dev.ctrl.mac,BXP_S_COMM_CMD_READ,BXP_S_CMD_SOFTWARE_VER,NULL,0))	
						bxp_s_dfu_dev.state = 2;
				}
				break;
			}
			//命令没有回复则可能是设备类型错误导致无回复
			if(timepassed_ms(bxp_s_dfu_dev.comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				bxp_s_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}
			break;
		case 2:
			if(bxp_s_dfu_dev.cmd_send_flag==0)
			{
				if(bxp_s_dfu_dev.is_bxp_s==0)
				{
					bxp_s_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
					return BLE_DEV_VERTIFY_FAIL;
				}
				else
				{
					return BLE_DEV_VERTIFY_SUCCESS;
				}
			}
			//命令没有回复则可能是设备类型错误导致无回复
			if(timepassed_ms(bxp_s_dfu_dev.comm_timer,BXP_S_COMM_ERROR_TIMEOUT))
			{
				bxp_s_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}
			break;
		case 3:
			break;
	}
	return ret;
}
void ble_conn_bxp_s_dfu(void)
{
	static uint8_t state = 0;
	static uint32_t firmware_size=0;
	static uint32_t timer;
	static uint8_t run_flag = 0;
	
	static struct gw_around_ble_list_t gw_ble_dev;
	static struct ble_multi_dfu_ctrl_list_t *current_multi_ctrl_dev = NULL;
	
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();

	if(ctrl  && ctrl->multi_type==BLE_CONN_BXP_S && ctrl->ctrl_is_run )
	{
		
	}
	else
	{
		if(run_flag)
		{
			run_flag = 0;
			set_ble_dfu_flag(0);
			memset((uint8_t*)&bxp_s_dfu_dev,0,sizeof(bxp_s_dfu_dev));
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
					if(current_ble_dev->type !=BLE_CONN_BXP_S)
					{
						ble_conn_multi_dfu_ctrl_list_set_status(current_ble_dev->mac,BLE_MULTI_DFU_TYPE_ERROR);
						ble_conn_dev_list_del_mac(current_ble_dev->mac);
					}
					else
					{
						//已有连接不需要校验设备了
						state = 8;
						set_ble_dfu_flag(1);
						ble_conn_bxp_s_dfu_dev_init(current_multi_ctrl_dev->dev);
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
				memset((uint8_t*)&bxp_s_dfu_dev,0,sizeof(bxp_s_dfu_dev));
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
					ble_conn_bxp_s_dfu_dev_init(current_multi_ctrl_dev->dev);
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
				ble_dev_vertify_result_t ret = ble_conn_bxp_s_vertify();
				if(ret==BLE_DEV_VERTIFY_FAIL)
				{
					current_multi_ctrl_dev->status = bxp_s_dfu_dev.error_status;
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
				dfu_param.firmware_size = firmware_size;

				dfu_param.dfu_mtu = BXP_S_DFU_PACKET_DATA_SIZE;
				dfu_param.file_get = ble_dfu_file_read;
				set_ble_dfu_flag(1);
				ble_dfu_result_t dfu_result = ble_silicon_labs_SDKV4_beacon_dfu_process(&dfu_param);
				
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
			memset((uint8_t*)&bxp_s_dfu_dev,0,sizeof(bxp_s_dfu_dev));
			//20251020 by ysh,dfu结束时清除标志位，避免后续bxp-S/T异常连接时无法正常进入disconnect导致ctrl未删除
			clear_active_disconnect_flag();
			break;
	}
}


