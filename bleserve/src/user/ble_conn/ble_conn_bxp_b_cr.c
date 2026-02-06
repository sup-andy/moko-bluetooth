#include "ble_conn_bxp_b_cr.h"
#include "json_msg_deal.h"
#include "ble_conn_common.h"
#include "ble_conn_dfu_common.h"
#include "ble_conn_nordic_dfu.h"
#include "ble_init.h"


static const char *TAG = "bxp_b_cr";
typedef struct 
{
	uint8_t state;
	uint8_t is_firmware_v1;
	uint32_t comm_timer;
	ble_conn_dfu_ctrl_t ctrl;
	uint8_t cmd_send_flag;
	ble_dev_passwd_vertify_t passwd_vertify_flag;
	uint8_t is_bxp_b_cr; 
	char software_ver[20+1];
	ble_multi_dfu_status_t error_status;
}bxp_b_cr_dfu_dev_t;

static bxp_b_cr_dfu_dev_t bxp_b_cr_dfu_dev;


static json_msg_result_t json_write_ble_bxp_b_cr_conn(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	char passwd[MAX_BXP_B_CR_PASSWD_LEN+1] = {0};
	result = cjson_string_legal_judgment(object,"passwd",passwd,0,MAX_BXP_B_CR_PASSWD_LEN);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_CONN;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)passwd;
	ble_ctrl.len = strlen(passwd);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


static json_msg_result_t json_write_ble_bxp_b_cr_get_info(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_GET_INFO;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_b_cr_get_status(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_GET_STATUS;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_b_cr_remove_alarm(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_REMOVE_ALARM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_b_cr_ctrl_led(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	bxp_b_cr_ctrl_led_param_t param;
	int flash_interval,flash_time;
	result = cjson_number_legal_judgment(object,"flash_time",&flash_time,MIN_BXP_B_CR_LED_FLASH_TIME,MAX_BXP_B_CR_LED_FLASH_TIME);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	result = cjson_number_legal_judgment(object,"flash_interval",&flash_interval,MIN_BXP_B_CR_LED_FLASH_INTERVAL,MAX_BXP_B_CR_LED_FLASH_INTERVAL);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	param.flash_interval = flash_interval;
	param.flash_time = flash_time;
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_LED;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_b_cr_ctrl_buzzer(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	bxp_b_cr_ctrl_buzzer_param_t param;
	int ring_interval,ring_time;
	result = cjson_number_legal_judgment(object,"ring_time",&ring_time,MIN_BXP_B_CR_BUZZER_RING_TIME,MAX_BXP_B_CR_BUZZER_RING_TIME);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	result = cjson_number_legal_judgment(object,"ring_interval",&ring_interval,MIN_BXP_B_CR_BUZZER_RING_INTERVAL,MAX_BXP_B_CR_BUZZER_RING_INTERVAL);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	param.ring_interval = ring_interval;
	param.ring_time = ring_time;
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_BUZZER;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_b_cr_del_record(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	int type;
	result = cjson_number_legal_judgment(object,"type",&type,BXP_B_CR_SINGLE_RECORD,BXP_B_CR_LONG_RECORD);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_DEL_TRIGGER_RECORD;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&type;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_b_cr_3axis_notify(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_3AXIS_NOTIFY_SWITCH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&switch_value;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_b_cr_dev_close(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_DEV_CLOSE;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_b_cr_ctrl_motor(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	bxp_b_cr_ctrl_motor_param_t param;
	int shake_interval,shake_time;                                                                     
	result = cjson_number_legal_judgment(object,"shake_time",&shake_time,MIN_BXP_B_CR_MOTOR_SHAKE_TIME,MAX_BXB_B_CR_MOTOR_SHAKE_TIME);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	result = cjson_number_legal_judgment(object,"shake_interval",&shake_interval,MIN_BXP_B_CR_MOTOR_SHAKE_INTERVAL,MAX_BXP_B_CR_MOTOR_SHAKE_INTERVAL);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	param.shake_interval = shake_interval;
	param.shake_time = shake_time;
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_MOTOR;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_bxp_b_cr_record_notify(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	int type;
	result = cjson_number_legal_judgment(object,"type",&type,BXP_B_CR_SINGLE_RECORD,BXP_B_CR_LONG_RECORD);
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

	bxp_b_cr_record_notify_set_t param;
	param.type = type;
	param.switch_value = switch_value;
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_RECORD_NOTIFY_SWITCH;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(bxp_b_cr_record_notify_set_t);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_bxp_b_cr_get_adv(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_GET_ADV_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);

	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


static json_msg_result_t json_write_ble_bxp_b_cr_set_adv(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	bxp_b_cr_set_adv_t param;
	int adv_interval;
	int tx_power;
	int channel;
	memset(&param,0,sizeof(param));
	result = cjson_number_legal_judgment(object,"channel",&channel,0,MAX_BXP_B_CR_ADV_CHANNEL_NUM-1);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	param.channel = channel;


	cJSON *normal_adv = cJSON_GetObjectItem(object, "normal_adv");
	if(normal_adv)
	{
		result = cjson_number_legal_judgment(normal_adv,"adv_interval",&adv_interval,MIN_BXP_B_CR_ADV_INTERVAL,MAX_BXP_B_CR_ADV_INTERVAL);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		result = cjson_number_legal_judgment(normal_adv,"tx_power",&tx_power,-128,127);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		if(bxp_b_d_tx_power_is_ok((int8_t)tx_power)==0)
			return JSON_MSG_VALUE_RANGE_ERROR;
		param.normal.config_flag = 1;
		param.normal.adv_interval = adv_interval;
		param.normal.tx_power = tx_power;
	}
	cJSON *trigger_before_adv = cJSON_GetObjectItem(object, "trigger_before_adv");
	if(trigger_before_adv)
	{
		result = cjson_number_legal_judgment(trigger_before_adv,"adv_interval",&adv_interval,MIN_BXP_B_CR_ADV_INTERVAL,MAX_BXP_B_CR_ADV_INTERVAL);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		result = cjson_number_legal_judgment(trigger_before_adv,"tx_power",&tx_power,-128,127);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		if(bxp_b_d_tx_power_is_ok((int8_t)tx_power)==0)
			return JSON_MSG_VALUE_RANGE_ERROR;
		param.normal.config_flag = 1;
		param.normal.adv_interval = adv_interval;
		param.normal.tx_power = tx_power;
	}
	cJSON *trigger_after_adv = cJSON_GetObjectItem(object, "trigger_after_adv");

	if(trigger_after_adv)
	{
		result = cjson_number_legal_judgment(trigger_after_adv,"adv_interval",&adv_interval,MIN_BXP_B_CR_ADV_INTERVAL,MAX_BXP_B_CR_ADV_INTERVAL);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		result = cjson_number_legal_judgment(trigger_after_adv,"tx_power",&tx_power,-128,127);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
		if(bxp_b_cr_tx_power_is_ok(tx_power)==0)
			return JSON_MSG_VALUE_RANGE_ERROR;
		param.trigger.config_flag = 1;
		param.trigger.adv_interval = adv_interval;
		param.trigger.tx_power = tx_power;
	}

	if(normal_adv)
	{
		if(trigger_before_adv || trigger_after_adv)
			return JSON_MSG_VALUE_RANGE_ERROR;
		param.type = BXP_B_CR_ADV_NORMAL;
	}
	if(normal_adv==NULL && trigger_before_adv==NULL && trigger_after_adv==NULL)
		return JSON_MSG_LACK_OBJECT_ERROR;
	if(trigger_after_adv)
	{
		param.type = BXP_B_CR_ADV_TRIGGER;
	}
	if(trigger_before_adv)
	{
		param.type = BXP_B_CR_ADV_NORMAL_TRIGGER;
	}

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_BXP_B_CR;
	ble_ctrl.ctrl_type.bxp_b_cr = BLE_BXP_B_CR_CONN_CTRL_SET_ADV_PARAM;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = (uint8_t *)&param;
	ble_ctrl.len = sizeof(param);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}


void ble_conn_bxp_b_cr_json_msg_deal(uint16_t msg_id,cJSON *object)
{
	json_msg_result_t error_code;
	if(JSON_MSG_CMD_WRITE(msg_id)==0)
		return;
	uint16_t cmd = msg_id - JSON_WRITE_CMD;
	switch(cmd)
	{
		case JSON_CMD_BXP_B_CR_CONN:
			error_code = json_write_ble_bxp_b_cr_conn(object);
			break;
		case JSON_CMD_BXP_B_CR_GET_DEVINFO:
			error_code = json_write_ble_bxp_b_cr_get_info(object);
			break;
		case JSON_CMD_BXP_B_CR_GET_STATUS:
			error_code = json_write_ble_bxp_b_cr_get_status(object);
			break;
		case JSON_CMD_BXP_B_CR_REMOVE_ALARM:
			error_code = json_write_ble_bxp_b_cr_remove_alarm(object);
			break;
		case JSON_CMD_BXP_B_CR_CTRL_LED:
			error_code = json_write_ble_bxp_b_cr_ctrl_led(object);
			break;
		case JSON_CMD_BXP_B_CR_CTRL_BUZZER:
			error_code = json_write_ble_bxp_b_cr_ctrl_buzzer(object);
			break;
		case JSON_CMD_BXP_B_CR_DEL_TRIGGER_RECORD:
			error_code = json_write_ble_bxp_b_cr_del_record(object);
			break;
		case JSON_CMD_BXP_B_CR_3AXIS_NOTIFY_SWITCH:
			error_code = json_write_ble_bxp_b_cr_3axis_notify(object);
			break;
		case JSON_CMD_BXP_B_CR_DEV_CLOSE:
			error_code = json_write_ble_bxp_b_cr_dev_close(object);
			break;
		case JSON_CMD_BXP_B_CR_CTRL_MOTOR:
			error_code = json_write_ble_bxp_b_cr_ctrl_motor(object);
			break;
		case JSON_CMD_BXP_B_CR_TRIGGER_NOTIFY_SWITCH:
			error_code = json_write_ble_bxp_b_cr_record_notify(object);
			break;
		case JSON_CMD_BXP_B_CR_GET_ADV_PARAM:
			error_code = json_write_ble_bxp_b_cr_get_adv(object);
			break;
		case JSON_CMD_BXP_B_CR_SET_ADV_PARAM:
			error_code = json_write_ble_bxp_b_cr_set_adv(object);
			break;
		default:
			return;
	}
	json_msg_write_resp(msg_id,error_code);
}


static void json_report_bxp_b_cr_conn_result(ble_dev_conn_result_t result,esp_bd_addr_t mac,bxp_b_cr_dev_info_t *ble_info,bxp_b_cr_dev_status_t *ble_status)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_B_CR_CONN_RESULT))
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
			cJSON_AddNumberToObject(data,"single_alarm_num",ble_status->single_alarm_num);
			cJSON_AddNumberToObject(data,"double_alarm_num",ble_status->double_alarm_num);
			cJSON_AddNumberToObject(data,"long_alarm_num",ble_status->long_alarm_num);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_bxp_b_cr_dev_info(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_b_cr_dev_info_t *ble_info)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_B_CR_DEVINFO))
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

static void json_report_bxp_b_cr_dev_status(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_b_cr_dev_status_t *ble_status)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_B_CR_STATUS))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);

		if(result==BLE_DEV_CMD_SUCCESS )
		{
			cJSON_AddNumberToObject(data,"battery_v",ble_status->batt_v);
			cJSON_AddNumberToObject(data,"single_alarm_num",ble_status->single_alarm_num);
			cJSON_AddNumberToObject(data,"double_alarm_num",ble_status->double_alarm_num);
			cJSON_AddNumberToObject(data,"long_alarm_num",ble_status->long_alarm_num);
		//	cJSON_AddNumberToObject(data,"alarm_status",ble_status->alarm_status);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_bxp_b_cr_cmd_result(ble_dev_cmd_result_t result,esp_bd_addr_t mac,uint16_t json_cmd,uint8_t *buf,uint8_t len)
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
			case JSON_CMD_BXP_B_CR_DEL_TRIGGER_RECORD_RESULT:
				if(buf)
					cJSON_AddNumberToObject(data,"type",buf[0]);
				break;
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_bxp_b_cr_get_adv_result(ble_dev_cmd_result_t result,esp_bd_addr_t mac,bxp_b_cr_adv_channel_param_t *param)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_B_CR_GET_ADV_PARAM_RESULT))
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
			for(uint8_t i=0 ; i<MAX_BXP_B_CR_ADV_CHANNEL_NUM ; i++)
			{
				cJSON *adv_object = cJSON_CreateObject();
				cJSON_AddNumberToObject(adv_object,"channel",i);
				cJSON_AddNumberToObject(adv_object,"enable",param[i].adv_en);
				if(param[i].adv_en)
				{
					cJSON_AddNumberToObject(adv_object,"channel_type",param[i].adv_type);
					cJSON *normal_adv,*trigger_before_adv,*trigger_after_adv;
					switch(param[i].adv_type)
					{
						case BXP_B_CR_ADV_NORMAL:
							cJSON_AddItemToObject(adv_object, "normal_adv", normal_adv = cJSON_CreateObject());
							cJSON_AddNumberToObject(normal_adv,"adv_interval",param[i].normal.adv_interval);
							cJSON_AddNumberToObject(normal_adv,"tx_power",param[i].normal.tx_power);
							break;
						case BXP_B_CR_ADV_TRIGGER:
							cJSON_AddItemToObject(adv_object, "trigger_after_adv", trigger_after_adv = cJSON_CreateObject());
							cJSON_AddNumberToObject(trigger_after_adv,"adv_interval",param[i].trigger.adv_interval);
							cJSON_AddNumberToObject(trigger_after_adv,"tx_power",param[i].trigger.tx_power);
							break;
						case BXP_B_CR_ADV_NORMAL_TRIGGER:
							cJSON_AddItemToObject(adv_object, "trigger_before_adv", trigger_before_adv = cJSON_CreateObject());
							cJSON_AddNumberToObject(trigger_before_adv,"adv_interval",param[i].normal.adv_interval);
							cJSON_AddNumberToObject(trigger_before_adv,"tx_power",param[i].normal.tx_power);
							cJSON_AddItemToObject(adv_object, "trigger_after_adv", trigger_after_adv = cJSON_CreateObject());
							cJSON_AddNumberToObject(trigger_after_adv,"adv_interval",param[i].trigger.adv_interval);
							cJSON_AddNumberToObject(trigger_after_adv,"tx_power",param[i].trigger.tx_power);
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


static void json_report_bxp_b_cr_3axis_data(esp_bd_addr_t mac,bxp_b_cr_3axis_data_t *axis_data)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_B_CR_3AXIS_NOTIFY))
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
static void json_report_bxp_b_cr_record_data(esp_bd_addr_t mac,bxp_b_cr_record_data_t *record)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BXP_B_CR_TRIGGER_NOTIFY))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);

		cJSON_AddNumberToObject(data,"timestamp",record->timestamp);
		cJSON_AddNumberToObject(data,"type",record->type);
	}
	else
		return;
	json_print_send_send_cmn(&root);
}


static void bxp_b_cr_dfu_cmd_rsp_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	if(memcmp(bxp_b_cr_dfu_dev.ctrl.mac,mac,6)!=0)
		return ;
	bxp_b_cr_cmd_format_t *rsp = (bxp_b_cr_cmd_format_t*)buf;
	if(len != (rsp->len+MIN_BXP_B_CR_COMM_CMD_LEN))
		return;

	switch(uuid.char_uuid.uuid.uuid16)
	{
		case BXP_B_CR_COMM_PASSWD_VERTIFY_UUID:
			switch(rsp->cmd)
			{
				case BXP_B_CR_CMD_PASSWD_VERIFY_EN:
					//不需要验证密码则认为密码验证通过
					if(rsp->data[0]==0)
					{
						bxp_b_cr_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY;
					}
					else
					{
						bxp_b_cr_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
					}
					break;
				case BXP_B_CR_CMD_PASSWD_VERIFY:
					if(rsp->data[0] == BXP_B_D_WRITE_SUCCESS_FLAG)
					{
						bxp_b_cr_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY;
					}
					else
					{
						bxp_b_cr_dfu_dev.passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
					}
					break;
			}
			bxp_b_cr_dfu_dev.cmd_send_flag = 0;
			break;
		case BXP_B_CR_COMM_NOTIFY_UUID:
			switch(rsp->cmd)
			{
				case BXP_B_CR_CMD_SOFTWARE_VER:
					memset(bxp_b_cr_dfu_dev.software_ver,0,sizeof(bxp_b_cr_dfu_dev.software_ver));
					memcpy(bxp_b_cr_dfu_dev.software_ver,rsp->data,rsp->len);
					if(strstr(bxp_b_cr_dfu_dev.software_ver,BXP_B_CR_IDENTIFY))
					{
						bxp_b_cr_dfu_dev.is_bxp_b_cr = 1;
					}
					break;
			}
			bxp_b_cr_dfu_dev.cmd_send_flag = 0;
			break;
	}
}




static void bxp_b_cr_conn_cmd_rsp_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	struct ble_conn_dev_list_t * dev =  ble_conn_dev_list_find_mac_and_type(mac,BLE_CONN_BXP_B_CR);
	if(dev==NULL)
		return;
	if(len<MIN_BXP_B_CR_COMM_CMD_LEN)
		return;
	dev->conn_timeout_timer = get_sys_time_ms();
	bxp_b_cr_cmd_format_t *rsp = (bxp_b_cr_cmd_format_t*)buf;
	if(len != (rsp->len+MIN_BXP_B_CR_COMM_CMD_LEN))
		return;



	bxp_b_cr_dev_info_t *dev_info = &(dev->info.bxp_b_cr.info);
	bxp_b_cr_dev_status_t *dev_status = &(dev->info.bxp_b_cr.status);
	switch(uuid.char_uuid.uuid.uuid16)
	{
		case BXP_B_CR_COMM_PASSWD_VERTIFY_UUID:
			switch(rsp->cmd)
			{
				case BXP_B_CR_CMD_PASSWD_VERIFY_EN:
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
				case BXP_B_CR_CMD_PASSWD_VERIFY:
					if(rsp->data[0] == BXP_B_D_WRITE_SUCCESS_FLAG)
					{
						dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY;
					}
					else
					{
						dev->passwd_vertify_flag = BLE_PASSWD_VERTIFY_FAIL;
					}
					break;
			}
			dev->cmd_send_flag = 0;
			break;
		case BXP_B_CR_COMM_NOTIFY_UUID:
			
			switch(rsp->cmd)
			{
				case BXP_B_CR_CMD_BATT:
					dev_status->batt_v = mk_htons(*((uint16_t*)rsp->data));
					break;
				case BXP_B_CR_CMD_SINGLE_ALARM_NUM:
					dev_status->single_alarm_num = mk_htons(*((uint16_t*)rsp->data));
					break;
				case BXP_B_CR_CMD_DOUBLE_ALARM_NUM:
					dev_status->double_alarm_num = mk_htons(*((uint16_t*)rsp->data));
					break;
				case BXP_B_CR_CMD_LONG_ALARM_NUM:
					dev_status->long_alarm_num = mk_htons(*((uint16_t*)rsp->data));
					break;
			/*	case BXP_B_CR_CMD_ALARM_STATUS:
					dev_status->alarm_status = rsp->data[0];
					break;
				*/	
				case BXP_B_CR_CMD_REMOVE_ALARM:
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_B_CR_REMOVE_ALARM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
					break;
				case BXP_B_CR_CMD_CTRL_LED:
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_B_CR_CTRL_LED_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
					break;
				case BXP_B_CR_CMD_CTRL_BUZZER:
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_B_CR_CTRL_BUZZER_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
					break;

				case BXP_B_CR_CMD_COMPANY_NAME:
					memset(dev_info->company_name,0,sizeof(dev_info->company_name));
					memcpy(dev_info->company_name,rsp->data,rsp->len);
					break;
				case BXP_B_CR_CMD_FIRMWARE_VER:
					memset(dev_info->firmware_ver,0,sizeof(dev_info->firmware_ver));
					memcpy(dev_info->firmware_ver,rsp->data,rsp->len);
					break;
				case BXP_B_CR_CMD_SOFTWARE_VER:
					memset(dev_info->software_ver,0,sizeof(dev_info->software_ver));
					memcpy(dev_info->software_ver,rsp->data,rsp->len);
					if(strstr(dev_info->software_ver,BXP_B_CR_IDENTIFY))
					{
						dev->info.bxp_b_cr.is_bxp_b_cr = 1;
					}
					break;
				case BXP_B_CR_CMD_HARDWARE_VER:
					memset(dev_info->hardware_ver,0,sizeof(dev_info->hardware_ver));
					memcpy(dev_info->hardware_ver,rsp->data,rsp->len);
					break;
				case BXP_B_CR_CMD_PRODUCT_MODEL:
					memset(dev_info->product_model,0,sizeof(dev_info->product_model));
					memcpy(dev_info->product_model,rsp->data,rsp->len);
					break;

				case BXP_B_CR_CMD_DEV_TYPE:
					if(dev->info.bxp_b_cr.is_firmware_v1)
					{
						dev_info->sensor_status = rsp->data[0];
					}
					else
					{
						dev_info->sensor_status = rsp->data[1];
					}
					break;
				case BXP_B_CR_CMD_ADV_CHANNEL_EN:
					for(uint8_t i=0 ; i<MAX_BXP_B_CR_ADV_CHANNEL_NUM ; i++)
					{
						dev->info.bxp_b_cr.adv[i].adv_en = rsp->data[i];
					}
					break;
				case BXP_B_CR_CMD_NORMAL_ADV_PARAM:
					if(rsp->flag == BXP_B_CR_COMM_CMD_READ)
					{
						memcpy(&dev->info.bxp_b_cr.adv[rsp->data[0]].normal,rsp->data,sizeof(dev->info.bxp_b_cr.adv[rsp->data[0]].normal));
						dev->info.bxp_b_cr.adv[rsp->data[0]].normal.adv_interval = mk_htons(dev->info.bxp_b_cr.adv[rsp->data[0]].normal.adv_interval);
					}
					else
					{
						
					}
					break;
				case BXP_B_CR_CMD_TRIGGER_BEFORE_SWITCH:
					if(rsp->flag == BXP_B_CR_COMM_CMD_READ)
					{
						dev->info.bxp_b_cr.adv[rsp->data[0]].trigger_before_switch = rsp->data[1];
					}
					else
					{
						
					}
					break;
				case BXP_B_CR_CMD_TRIGGER_ADV_PARAM:
					if(rsp->flag == BXP_B_CR_COMM_CMD_READ)
					{	
						memcpy(&dev->info.bxp_b_cr.adv[rsp->data[0]].trigger,rsp->data,sizeof(dev->info.bxp_b_cr.adv[rsp->data[0]].trigger));
						dev->info.bxp_b_cr.adv[rsp->data[0]].trigger.adv_interval = mk_htons(dev->info.bxp_b_cr.adv[rsp->data[0]].trigger.adv_interval);
						dev->info.bxp_b_cr.adv[rsp->data[0]].trigger.trigger_time = mk_htons(dev->info.bxp_b_cr.adv[rsp->data[0]].trigger.trigger_time);
					}
					else
					{
						
					}
					break;
				case BXP_B_CR_CMD_DEL_SINGLE_RECORD:
					{
						uint8_t type = (uint8_t)BXP_B_CR_SINGLE_RECORD;
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_B_CR_DEL_TRIGGER_RECORD_RESULT,&type,1);
						ble_conn_ctrl_list_del_head();
					}
					break;
				case BXP_B_CR_CMD_DEL_DOUBLE_RECORD:
					{
						uint8_t type = (uint8_t)BXP_B_CR_DOUBLE_RECORD;
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_B_CR_DEL_TRIGGER_RECORD_RESULT,&type,1);
						ble_conn_ctrl_list_del_head();
					}
					break;
				case BXP_B_CR_CMD_DEL_LONG_RECORD:
					{
						uint8_t type = (uint8_t)BXP_B_CR_LONG_RECORD;
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_B_CR_DEL_TRIGGER_RECORD_RESULT,&type,1);
						ble_conn_ctrl_list_del_head();
					}
					break;
				case BXP_B_CR_CMD_DEV_CLOSE:
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_B_CR_DEV_CLOSE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
					break;
				case BXP_B_CR_CMD_CTRL_MOTOR:
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,mac,JSON_CMD_BXP_B_CR_CTRL_MOTOR_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
					break;
			}
			//收到应答，命令发送完成
			dev->cmd_send_flag = 0;
			break;
		case BXP_B_CR_COMM_SINGLE_RECORD_NOTIFY_UUID:
		case BXP_B_CR_COMM_DOUBLE_RECORD_NOTIFY_UUID:
		case BXP_B_CR_COMM_LONG_RECORD_NOTIFY_UUID:
			{
				bxp_b_cr_record_data_t *data = (bxp_b_cr_record_data_t *)rsp->data;
				data->timestamp = mk_htond(data->timestamp);
				json_report_bxp_b_cr_record_data(mac,data);
			}
			break;
		case BXP_B_CR_COMM_3AXIS_NOTIFY_UUID:
			{
				bxp_b_cr_3axis_data_t *data = (bxp_b_cr_3axis_data_t*)rsp->data;
				data->x_axis_data = mk_htons(data->x_axis_data);
				data->y_axis_data = mk_htons(data->y_axis_data);
				data->z_axis_data = mk_htons(data->z_axis_data);
				json_report_bxp_b_cr_3axis_data(mac,data);
			}
			break;
	}
}
					

static uint8_t bxp_b_cr_cmd_send(esp_bd_addr_t mac,uint8_t rw,uint8_t cmd_flag,uint8_t *buf,uint8_t len)
{
	ble_dev_uuid_t ctrl_uuid;
	uint8_t cmd_buf[MAX_BLE_WRITE_DATA_LEN];
	ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
	ctrl_uuid.service_uuid.uuid.uuid16 = BXP_B_CR_COMM_SERVICE;
	ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
	ctrl_uuid.char_uuid.uuid.uuid16 = BXP_B_CR_COMM_WRITE_UUID;
	if(cmd_flag==BXP_B_CR_CMD_PASSWD_VERIFY || cmd_flag==BXP_B_CR_CMD_PASSWD_VERIFY_EN)
	{
		ctrl_uuid.char_uuid.uuid.uuid16 = BXP_B_CR_COMM_PASSWD_VERTIFY_UUID;
	}
	cmd_buf[0] = BXP_B_CR_COMM_CMD_MASTER_HEAD;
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
		if(memcmp(bxp_b_cr_dfu_dev.ctrl.mac,mac,6)==0)
		{
			bxp_b_cr_dfu_dev.cmd_send_flag = 1;
			bxp_b_cr_dfu_dev.comm_timer = get_sys_time_ms();
		}
		
		LOG(DLOG_INFO,"cmd send success");
	}
	return result;
	
}

static void bxp_b_cr_dfu_read_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	if(memcmp(bxp_b_cr_dfu_dev.ctrl.mac,mac,6)!=0)
		return ;
	
	if(!(uuid.service_uuid.len ==ESP_UUID_LEN_16 && uuid.service_uuid.uuid.uuid16 == BLE_DEV_INFO_SERVICE_UUID))
		return;

	switch(uuid.char_uuid.uuid.uuid16)
	{
		case BLE_DEV_INFO_SOFTWARE_UUID:
			{
				memset(bxp_b_cr_dfu_dev.software_ver,0,sizeof(bxp_b_cr_dfu_dev.software_ver));
				memcpy(bxp_b_cr_dfu_dev.software_ver,buf,len);
			}
			break;
		default:
			break;
	}

}

static void bxp_b_cr_conn_read_deal(esp_bd_addr_t mac ,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	struct ble_conn_dev_list_t * dev =	ble_conn_dev_list_find_mac_and_type(mac,BLE_CONN_BXP_B_CR);
	if(dev==NULL)
		return;
	
	if(!(uuid.service_uuid.len ==ESP_UUID_LEN_16 && uuid.service_uuid.uuid.uuid16 == BLE_DEV_INFO_SERVICE_UUID))
		return;

	switch(uuid.char_uuid.uuid.uuid16)
	{
		case BLE_DEV_INFO_PRODUCT_MODEL_UUID:
			memset(dev->info.bxp_b_cr.info.product_model,0,sizeof(dev->info.bxp_b_cr.info.product_model));
			memcpy(dev->info.bxp_b_cr.info.product_model,buf,len);
			break;
		case BLE_DEV_INFO_FIRMWARE_UUID:
			memset(dev->info.bxp_b_cr.info.firmware_ver,0,sizeof(dev->info.bxp_b_cr.info.firmware_ver));
			memcpy(dev->info.bxp_b_cr.info.firmware_ver,buf,len);
			if(memcmp(dev->info.bxp_b_cr.info.firmware_ver,"V1",2)==0)
			{
				dev->info.bxp_b_cr.is_firmware_v1 = 1;
			}
			else
				dev->info.bxp_b_cr.is_firmware_v1 = 0;
			break;
		case BLE_DEV_INFO_HARDWARE_UUID:
			memset(dev->info.bxp_b_cr.info.hardware_ver,0,sizeof(dev->info.bxp_b_cr.info.hardware_ver));
			memcpy(dev->info.bxp_b_cr.info.hardware_ver,buf,len);
			break;
		case BLE_DEV_INFO_SOFTWARE_UUID:
			memset(dev->info.bxp_b_cr.info.software_ver,0,sizeof(dev->info.bxp_b_cr.info.software_ver));
			memcpy(dev->info.bxp_b_cr.info.software_ver,buf,len);
			break;
		case BLE_DEV_INFO_COMPANY_NAME_UUID:
			memset(dev->info.bxp_b_cr.info.company_name,0,sizeof(dev->info.bxp_b_cr.info.company_name));
			memcpy(dev->info.bxp_b_cr.info.company_name,buf,len);
			break;
	}

}


void ble_conn_bxp_b_cr_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param)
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
					if(dev->type == BLE_CONN_BXP_B_CR)
					{
						LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON err disc");
						json_report_ble_conn_discon(dev->mac,BLE_DISC_REASON_UNKNOW);

						//删除蓝牙连接设备列表中的设备
						ble_conn_dev_list_del_mac(dev->mac);

						//if ctrl no complete but discon, conn ctrl not del,so need del
						struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run(param->discon.mac,BLE_CONN_BXP_B_CR);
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
					struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->discon.mac,BLE_CONN_BXP_B_CR);
					if(ctrl==NULL || (ctrl && ctrl->ctrl_type.bxp_b_cr!=BLE_BXP_B_CR_CONN_CTRL_CONN))
						return;
					LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON deal ctrl");
					//连接失败处理,主动断开连接不会进入这里

					json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
				}
			}
			break;
		case BLE_CENTRAL_EVENT_SRVC_DIS_CMPL:

			break;
		case BLE_CENTRAL_EVENT_MTU_UPDATE:
			{	//以MTU配置完成认为链接成功
				struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->mtu.mac,BLE_CONN_BXP_B_CR);
				if(ctrl==NULL || (ctrl  &&  ctrl->ctrl_type.bxp_b_cr!=BLE_BXP_B_CR_CONN_CTRL_CONN))
					return;
				LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_MTU_UPDATE");
				ble_conn_dev_list_add(ctrl->type,ctrl->mac);
			}
			break;
		case BLE_CENTRAL_EVENT_READ:
			bxp_b_cr_conn_read_deal(param->read.mac,param->read.uuid,param->read.data,param->read.len);
			bxp_b_cr_dfu_read_deal(param->read.mac,param->read.uuid,param->read.data,param->read.len);
			break;
		case BLE_CENTRAL_EVENT_WRITE:
			break;
		case BLE_CENTRAL_EVENT_NOTIFY:
			if(memcmp(param->notify.uuid.service_uuid.uuid.uuid128,ble_dfu_service_uuid,ESP_UUID_LEN_128)==0)
			{
				if(memcmp(bxp_b_cr_dfu_dev.ctrl.mac,param->notify.mac,6)!=0)
					return ;
				nordic_dfu_resp_deal(param->notify.data,param->notify.len);
				//后续不用处理了
				return;
			}
			bxp_b_cr_dfu_cmd_rsp_deal(param->notify.mac,param->notify.uuid,param->notify.data,param->notify.len);
			bxp_b_cr_conn_cmd_rsp_deal(param->notify.mac,param->notify.uuid,param->notify.data,param->notify.len);		
			break;
	}
}




void ble_conn_bxp_b_cr_ctrl_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl!=NULL && ctrl->type==BLE_CONN_BXP_B_CR)
	{
	}
	else
		return;
		
	switch(ctrl->ctrl_type.bxp_b_cr)
	{
		case BLE_BXP_B_CR_CONN_CTRL_CONN:
		/*	if(get_ble_scan_state()==0)
			{
				json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_BLE_CLOSE,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}*/
			if(ble_conn_dev_list_find_mac(ctrl->mac))
			{
				json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_DEV_CONNECTED,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}
			if(ble_conn_dev_list_num()>=MAX_BLE_CENTRAL_CONN_NUM)
			{
				json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_GW_MAX_CONN,ctrl->mac,NULL,NULL);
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
					json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,ctrl->mac,NULL,NULL);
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
						json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_ERR,"ble_central_connect ret=0");
					}
				}
				break;
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_GET_INFO:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						json_report_bxp_b_cr_dev_info(BLE_DEV_CMD_SUCCESS,ctrl->mac,&ble_dev->info.bxp_b_cr.info);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_b_cr_dev_info(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_INFO,"ble not support");
					}
				}
				else
				{
					json_report_bxp_b_cr_dev_info(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble not connect");
				}	
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_GET_STATUS:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						//等待处理
					}
					else
					{
						json_report_bxp_b_cr_dev_status(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
						LOG(DLOG_INFO,"ble not support");
					}
				}
				else
				{
					json_report_bxp_b_cr_dev_status(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble not connect");
				}	
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_REMOVE_ALARM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						bxp_b_cr_cmd_send(ble_dev->mac,BXP_B_CR_COMM_CMD_WRITE,BXP_B_CR_CMD_REMOVE_ALARM,NULL,0);
					}
					else
					{
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_REMOVE_ALARM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_B_CR_REMOVE_ALARM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_LED:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						bxp_b_cr_ctrl_led_param_t *param = (bxp_b_cr_ctrl_led_param_t*)ctrl->buf;
						param->flash_interval = mk_htons(param->flash_interval);
						param->flash_time = mk_htons(param->flash_time);
						bxp_b_cr_cmd_send(ble_dev->mac,BXP_B_CR_COMM_CMD_WRITE,BXP_B_CR_CMD_CTRL_LED,(uint8_t*)param,sizeof(bxp_b_cr_ctrl_led_param_t));
					}
					else
					{
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_CTRL_LED_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_B_CR_CTRL_LED_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_BUZZER:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						bxp_b_cr_ctrl_buzzer_param_t *param = (bxp_b_cr_ctrl_buzzer_param_t*)ctrl->buf;
						param->ring_interval = mk_htons(param->ring_interval);
						param->ring_time = mk_htons(param->ring_time);
						bxp_b_cr_cmd_send(ble_dev->mac,BXP_B_CR_COMM_CMD_WRITE,BXP_B_CR_CMD_CTRL_BUZZER,(uint8_t*)param,sizeof(bxp_b_cr_ctrl_buzzer_param_t));
					}
					else
					{
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_CTRL_BUZZER_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_B_CR_CTRL_BUZZER_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_DEL_TRIGGER_RECORD:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				ble_bxp_b_cr_record_type_t type = (ble_bxp_b_cr_record_type_t)ctrl->buf[0];
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						
						uint8_t cmd = 0;
						switch(type)
						{
							case BXP_B_CR_SINGLE_RECORD:
								cmd = BXP_B_CR_CMD_DEL_SINGLE_RECORD;
								break;
							case BXP_B_CR_DOUBLE_RECORD:
								cmd = BXP_B_CR_CMD_DEL_DOUBLE_RECORD;
								break;
							case BXP_B_CR_LONG_RECORD:
								cmd = BXP_B_CR_CMD_DEL_LONG_RECORD;
								break;
						}
					
						bxp_b_cr_cmd_send(ble_dev->mac,BXP_B_CR_COMM_CMD_WRITE,cmd,NULL,0);
					}
					else
					{
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_DEL_TRIGGER_RECORD_RESULT,ctrl->buf,1);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_B_CR_DEL_TRIGGER_RECORD_RESULT,ctrl->buf,1);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_3AXIS_NOTIFY_SWITCH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						ble_dev_uuid_t ctrl_uuid;
						ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
						ctrl_uuid.service_uuid.uuid.uuid16 = BXP_B_CR_COMM_SERVICE;
						ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
						ctrl_uuid.char_uuid.uuid.uuid16 = BXP_B_CR_COMM_3AXIS_NOTIFY_UUID;
						ble_central_set_notify_state(ctrl->mac, ctrl_uuid, ctrl->buf[0]);
						
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_BXP_B_CR_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_B_CR_3AXIS_NOTIFY_SWITCH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_DEV_CLOSE:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						bxp_b_cr_cmd_send(ble_dev->mac,BXP_B_CR_COMM_CMD_WRITE,BXP_B_CR_CMD_DEV_CLOSE,NULL,0);
					}
					else
					{
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_DEV_CLOSE_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_B_CR_DEV_CLOSE_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_MOTOR:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						bxp_b_cr_ctrl_motor_param_t *param = (bxp_b_cr_ctrl_motor_param_t*)ctrl->buf;
						param->shake_interval = mk_htons(param->shake_interval);
						param->shake_time = mk_htons(param->shake_time);
						bxp_b_cr_cmd_send(ble_dev->mac,BXP_B_CR_COMM_CMD_WRITE,BXP_B_CR_CMD_CTRL_MOTOR,(uint8_t*)param,sizeof(bxp_b_cr_ctrl_motor_param_t));
					}
					else
					{
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_CTRL_MOTOR_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_B_CR_CTRL_MOTOR_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_RECORD_NOTIFY_SWITCH:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						ble_dev_uuid_t ctrl_uuid;
						ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
						ctrl_uuid.service_uuid.uuid.uuid16 = BXP_B_CR_COMM_SERVICE;
						ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
						bxp_b_cr_record_notify_set_t *param = (bxp_b_cr_record_notify_set_t*)ctrl->buf;
						switch(param->type)
						{
							case BXP_B_CR_SINGLE_RECORD:
								ctrl_uuid.char_uuid.uuid.uuid16 = BXP_B_CR_COMM_SINGLE_RECORD_NOTIFY_UUID;
								break;
							case BXP_B_CR_DOUBLE_RECORD:
								ctrl_uuid.char_uuid.uuid.uuid16 = BXP_B_CR_COMM_DOUBLE_RECORD_NOTIFY_UUID;
								break;
							case BXP_B_CR_LONG_RECORD:
								ctrl_uuid.char_uuid.uuid.uuid16 = BXP_B_CR_COMM_LONG_RECORD_NOTIFY_UUID;
								break;
						}
						ble_central_set_notify_state(ctrl->mac, ctrl_uuid, param->switch_value);
						
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,JSON_CMD_BXP_B_CR_TRIGGER_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_TRIGGER_NOTIFY_SWITCH_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_B_CR_TRIGGER_NOTIFY_SWITCH_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_GET_ADV_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						json_report_bxp_b_cr_get_adv_result(BLE_DEV_CMD_SUCCESS,ctrl->mac,ble_dev->info.bxp_b_cr.adv);
						ble_conn_ctrl_list_del_head();
					}
					else
					{
						json_report_bxp_b_cr_get_adv_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_bxp_b_cr_get_adv_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_BXP_B_CR_CONN_CTRL_SET_ADV_PARAM:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				bxp_b_cr_set_adv_t *set_adv = (bxp_b_cr_set_adv_t*)ctrl->buf;
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_BXP_B_CR)
					{
						//通道未使能
						if(ble_dev->info.bxp_b_cr.adv[set_adv->channel].adv_en==0)
						{
							json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_CHANNEL_NO_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_SET_ADV_PARAM_RESULT,NULL,0);
							ble_conn_ctrl_list_del_head();
							break;
						}
						//通道为normal，但是配置的不是
						if(ble_dev->info.bxp_b_cr.adv[set_adv->channel].adv_type==BXP_B_CR_ADV_NORMAL && set_adv->type!=BXP_B_CR_ADV_NORMAL)
						{
							json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_CHANNEL_NO_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_SET_ADV_PARAM_RESULT,NULL,0);
							ble_conn_ctrl_list_del_head();
							break;
						}
						//通道为trigger，但是配置的normal 或者normal+trigger
						if(ble_dev->info.bxp_b_cr.adv[set_adv->channel].adv_type==BXP_B_CR_ADV_TRIGGER && (set_adv->type==BXP_B_CR_ADV_NORMAL_TRIGGER||set_adv->type==BXP_B_CR_ADV_NORMAL))
						{
							json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_CHANNEL_NO_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_SET_ADV_PARAM_RESULT,NULL,0);
							ble_conn_ctrl_list_del_head();
							break;
						}
						//通道为normal+trigger 配置为normal
						if(ble_dev->info.bxp_b_cr.adv[set_adv->channel].adv_type==BXP_B_CR_ADV_NORMAL_TRIGGER && set_adv->type==BXP_B_CR_ADV_NORMAL)
						{
							json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_CHANNEL_NO_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_SET_ADV_PARAM_RESULT,NULL,0);
							ble_conn_ctrl_list_del_head();
							break;
						}
					}
					else
					{
						json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_NOT_SUPPORT,ctrl->mac,JSON_CMD_BXP_B_CR_SET_ADV_PARAM_RESULT,NULL,0);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{

					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_DEV_NOT_CONNECT,ctrl->mac,JSON_CMD_BXP_B_CR_SET_ADV_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		default:
			break;
	}
}
void ble_conn_bxp_b_cr_wait_scan_conn_deal(void)
{
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
	if(current==NULL)
		return;
	//设备类型不对，命令类型不对，设备正在连接都直接退出
	if(current->type!=BLE_CONN_BXP_B_CR || current->ctrl_type.bxp_b_cr!= BLE_BXP_B_CR_CONN_CTRL_CONN || current->ctrl_is_run==0 ||current->is_connecting)
		return ;


	//未连接，且等待扫描超时
	if(timepassed_ms(current->timer,BLE_CONN_WAIT_SCAN_TIMEOUT))
	{
		json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_DEV_NOT_FOUND,current->mac,NULL,NULL);
		ble_conn_ctrl_list_del_head();
		return;
	}
			//设备被扫描到，发起连接
	struct gw_around_ble_list_t ble_dev;
	if(gw_around_ble_list_find_mac(current->mac,&ble_dev) )
	{
		if(ble_dev.connectable==0)
		{
			json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,current->mac,NULL,NULL);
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
				json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_CONN_FAIL,current->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_ERR,"ble_central_connect ret=0");
			}
			
		}
	}
}

void ble_conn_bxp_b_cr_cmd_timeout_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl==NULL)
		return ;
	if(ctrl->type==BLE_CONN_BXP_B_CR && ctrl->ctrl_is_run && timepassed_ms(ctrl->timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
	{
		uint16_t  mqtt_cmd=0;
		switch(ctrl->ctrl_type.bxp_b_cr)
		{
			case BLE_BXP_B_CR_CONN_CTRL_REMOVE_ALARM:
				mqtt_cmd = JSON_CMD_BXP_B_CR_REMOVE_ALARM_RESULT;
				break;
			case BLE_BXP_B_CR_CONN_CTRL_LED:
				mqtt_cmd = JSON_CMD_BXP_B_CR_CTRL_LED_RESULT;
				break;
			case BLE_BXP_B_CR_CONN_CTRL_BUZZER:
				mqtt_cmd = JSON_CMD_BXP_B_CR_CTRL_BUZZER_RESULT;
				break;
			case BLE_BXP_B_CR_CONN_CTRL_DEL_TRIGGER_RECORD:
				mqtt_cmd = JSON_CMD_BXP_B_CR_DEL_TRIGGER_RECORD_RESULT;
				break;
			case BLE_BXP_B_CR_CONN_CTRL_DEV_CLOSE:
				mqtt_cmd = JSON_CMD_BXP_B_CR_DEV_CLOSE_RESULT;
				break;
			case BLE_BXP_B_CR_CONN_CTRL_MOTOR:
				mqtt_cmd = JSON_CMD_BXP_B_CR_CTRL_MOTOR_RESULT;
				break;
			default:
				return ;
				break;
		}
		json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_NOT_RESP,ctrl->mac,mqtt_cmd,ctrl->buf,ctrl->len);
		ble_conn_ctrl_list_del_head();
	}
}

void ble_conn_bxp_b_cr_comm_deal(void)
{
	//看命令列表头是否是bxp-b-cr的命令
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl && ctrl->type==BLE_CONN_BXP_B_CR && ctrl->ctrl_is_run)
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
			LOG(DLOG_INFO,"ble_bxp_b_cr_comm_process start deal");
			dev->comm_state = 1;
			break;
		case 1:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BXP_B_CR_COMM_SERVICE;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BXP_B_CR_COMM_PASSWD_VERTIFY_UUID;
			if(ble_central_check_uuid(dev->mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_WRITE|ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0)
			{
				json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return;
			}
			else
			{
				ble_central_set_notify_state(dev->mac,ctrl_uuid,1);
				dev->passwd_vertify_flag=BLE_PASSWD_VERTIFY_FAIL;
				if(ctrl->len)
				{
					if(bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_WRITE,BXP_B_CR_CMD_PASSWD_VERIFY,ctrl->buf,ctrl->len))
						dev->comm_state = 2;
				}
				else
				{
					if(bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_PASSWD_VERIFY_EN,NULL,0))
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
					json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_PASSWD_VERIFY_ERROR,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
					ble_conn_dev_list_del_mac(dev->mac);
					return ;
				}
				else if(dev->passwd_vertify_flag==BLE_PASSWD_VERTIFY)
				{
					ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.service_uuid.uuid.uuid16 = BXP_B_CR_COMM_SERVICE;
					ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.char_uuid.uuid.uuid16 = BXP_B_CR_COMM_NOTIFY_UUID;
					ble_central_set_notify_state(dev->mac,ctrl_uuid,1);
					dev->comm_state = 3;
				}
			}
			//命令没有回复则可能是设备类型错误导致无回复
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				LOG(DLOG_ERR,"passwd vertify timeout fail");
				json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return ;
			}
			break;
		case 3:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
			//V1固件存在180A服务,V2固件不存在需要通过AA01发指令判断
			if(ble_central_check_uuid(dev->mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_READ))
			{
				dev->info.bxp_b_cr.is_firmware_v1 = 1;
				dev->comm_state = 4;
			}
			else
			{
				dev->comm_state = 5;
			}
			break;
			
		case 4:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
			if(ble_central_check_uuid(dev->mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_READ)==0)
			{
				json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				ble_conn_dev_list_del_mac(dev->mac);
				return ;
			}
			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
			ble_central_read_char(dev->mac,ctrl_uuid);
			

			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_PRODUCT_MODEL_UUID;
			ble_central_read_char(dev->mac,ctrl_uuid);

			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_FIRMWARE_UUID;
			ble_central_read_char(dev->mac,ctrl_uuid);

			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_HARDWARE_UUID;
			ble_central_read_char(dev->mac,ctrl_uuid);

			ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_COMPANY_NAME_UUID;
			ble_central_read_char(dev->mac,ctrl_uuid);
			dev->comm_state = 6;
			dev->comm_timer = get_sys_time_ms();
			break;

			
		case 5:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_SOFTWARE_VER,NULL,0))
			{	
				dev->comm_state = 6;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 5;
				dev->cmd_send_flag = 0;
			}
			break;
		case 6:
			if(dev->cmd_send_flag==0)
			{
				if(strlen(dev->info.bxp_b_cr.info.software_ver))
				{
					LOG(DLOG_INFO,"software is %s",dev->info.bxp_b_cr.info.software_ver);
					if(strstr(dev->info.bxp_b_cr.info.software_ver,BXP_B_CR_IDENTIFY)==NULL)
					{
						json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
						ble_conn_ctrl_list_del_head();
						ble_conn_dev_list_del_mac(dev->mac);
						return ;
					}
				//	if(bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_DEV_TYPE,NULL,0))
					if(dev->info.bxp_b_cr.is_firmware_v1)
					{
						dev->comm_state = 11;
					}
					else
					{
						dev->comm_state = 7;
					}	
				}
				else if(timepassed_ms(dev->comm_timer,200))
				{
					dev->comm_state = 3;
				}
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				//读取设备型号失败，可能是因为类型不对不支持此命令
				dev->comm_state = 5;
				dev->cmd_send_flag = 0;
				dev->comm_fail_num ++;
				if(dev->comm_fail_num>3)
				{
					json_report_bxp_b_cr_conn_result(BLE_CONN_FALSE_DEV_TYPE_ERROR,ctrl->mac,NULL,NULL);
					ble_conn_ctrl_list_del_head();
					ble_conn_dev_list_del_mac(dev->mac);
					return ;
				}
			}
			break;
		case 7:
			if(bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_COMPANY_NAME,NULL,0))
			{	
				dev->comm_state = 8;
			}
			break;
		case 8:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_FIRMWARE_VER,NULL,0))
			{
				dev->comm_state = 9;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 7;
				dev->cmd_send_flag = 0;
			}
			break;
		case 9:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_HARDWARE_VER,NULL,0))
			{
				dev->comm_state = 10;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 8;
				dev->cmd_send_flag = 0;
			}
			break;
		case 10:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_PRODUCT_MODEL,NULL,0))
			{
				dev->comm_state = 11;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 9;
				dev->cmd_send_flag = 0;
			}
			break;
			
		case 11:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_DEV_TYPE,NULL,0))
			{
				dev->comm_state = 12;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				if(dev->info.bxp_b_cr.is_firmware_v1==0)
				{
					dev->comm_state = 10;
				}
				dev->cmd_send_flag = 0;
			}
			break;
		case 12:
			if(dev->cmd_send_flag==0)
			{
				uint64_t time = get_timestamp_to_ms();
				uint8_t buf[8];
				uint8_t *p = (uint8_t*)&time;
				
				for(uint8_t i=0 ; i<8 ; i++)
				{
					buf[i] = p[8-i-1];
				}
				
				if(bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_WRITE,BXP_B_CR_CMD_SYN_TIME,buf,8))
				{
					dev->comm_state = 20;
				}
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 11;
				dev->cmd_send_flag = 0;
			}
			break;



		//获取广播数据
		case 20:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_ADV_CHANNEL_EN,NULL,0))
			{
				dev->comm_state = 21;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 12;
				dev->cmd_send_flag = 0;
			}
			break;
		
		case 21:
			if(dev->cmd_send_flag==0)
			{
				for(; dev->info.bxp_b_cr.adv_channel<MAX_BXP_B_CR_ADV_CHANNEL_NUM ;dev->info.bxp_b_cr.adv_channel++)
				{
					LOG(DLOG_INFO,"dev->info.bxp_b_cr.adv_channel=%d,en=%d",dev->info.bxp_b_cr.adv_channel,dev->info.bxp_b_cr.adv[dev->info.bxp_b_cr.adv_channel].adv_en);
					if(dev->info.bxp_b_cr.adv[dev->info.bxp_b_cr.adv_channel].adv_en)
					{
						dev->comm_state = 22;
						break;
					}
				}
				if(dev->info.bxp_b_cr.adv_channel==MAX_BXP_B_CR_ADV_CHANNEL_NUM)
					dev->comm_state = 26;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 20;
				dev->cmd_send_flag = 0;
			}
			break;
		case 22:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_NORMAL_ADV_PARAM,&dev->info.bxp_b_cr.adv_channel,1))
			{
				dev->comm_state = 23;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 21;
				dev->cmd_send_flag = 0;
			}
			break;

		case 23:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_TRIGGER_ADV_PARAM,&dev->info.bxp_b_cr.adv_channel,1))
			{
				dev->comm_state = 24;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 22;
				dev->cmd_send_flag = 0;
			}
			break;
		case 24:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_TRIGGER_BEFORE_SWITCH,&dev->info.bxp_b_cr.adv_channel,1))
			{
				dev->comm_state = 25;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 23;
				dev->cmd_send_flag = 0;
			}
			break;
		case 25:
			if(dev->cmd_send_flag==0)
			{
				if(dev->info.bxp_b_cr.adv[dev->info.bxp_b_cr.adv_channel].trigger.enable)
				{
					if(dev->info.bxp_b_cr.adv[dev->info.bxp_b_cr.adv_channel].trigger_before_switch)
					{
						dev->info.bxp_b_cr.adv[dev->info.bxp_b_cr.adv_channel].adv_type = BXP_B_CR_ADV_NORMAL_TRIGGER;
					}
					else
					{
						dev->info.bxp_b_cr.adv[dev->info.bxp_b_cr.adv_channel].adv_type = BXP_B_CR_ADV_TRIGGER;
					}
				}
				else
				{
					dev->info.bxp_b_cr.adv[dev->info.bxp_b_cr.adv_channel].adv_type = BXP_B_CR_ADV_NORMAL;
				}
				dev->info.bxp_b_cr.adv_channel++;
				if(dev->info.bxp_b_cr.adv_channel<MAX_BXP_B_CR_ADV_CHANNEL_NUM)
				{
					dev->comm_state = 21;
				}
				else
					dev->comm_state = 26;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 24;
				dev->cmd_send_flag = 0;
			}
			break;
		case 26:
			dev->comm_state = 30;
			break;


		//获取设备状态数据	
		case 30:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_BATT,NULL,0))
			{
				dev->comm_state = 31;
			}
			break;
		case 31:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_SINGLE_ALARM_NUM,NULL,0))
			{
				dev->comm_state = 32;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 30;
				dev->cmd_send_flag = 0;
			}
			break;
		case 32:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_DOUBLE_ALARM_NUM,NULL,0))
			{
				dev->comm_state = 33;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 31;
				dev->cmd_send_flag = 0;
			}
			break;
		case 33:
			if(dev->cmd_send_flag==0 && bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_LONG_ALARM_NUM,NULL,0))
			{
				dev->comm_state = 34;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 32;
				dev->cmd_send_flag = 0;
			}
			break;
		case 34:
			if(dev->cmd_send_flag==0)
			{
				//这里同时处理连接与获取设备状态，减少获取状态代码
				if(ctrl->ctrl_type.bxp_b_cr == BLE_BXP_B_CR_CONN_CTRL_CONN)
				{
					json_report_bxp_b_cr_conn_result(BLE_CONN_SUCCESS,dev->mac,&dev->info.bxp_b_cr.info,&dev->info.bxp_b_cr.status);
				}
				else
				{
					json_report_bxp_b_cr_dev_status(BLE_DEV_CMD_SUCCESS,dev->mac,&dev->info.bxp_b_cr.status);
				}
				ble_conn_ctrl_list_del_head();
				dev->comm_state = 40;
			}
			else if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 33;
				dev->cmd_send_flag = 0;
			}
			break;

			

			
		case 40:
			switch(ctrl->ctrl_type.bxp_b_cr)
			{
				case BLE_BXP_B_CR_CONN_CTRL_GET_STATUS:
					dev->comm_state = 30;
					break;
				case BLE_BXP_B_CR_CONN_CTRL_SET_ADV_PARAM:
					dev->comm_state = 50;
					break;
				default:
					break;
			}
			break;
			

		case 50:
			{
				bxp_b_cr_set_adv_t *set_adv = (bxp_b_cr_set_adv_t*)ctrl->buf;
				if(set_adv->normal.config_flag)
				{
					bxp_b_cr_normal_adv_param_t param = dev->info.bxp_b_cr.adv[set_adv->channel].normal;
					param.adv_interval = mk_htons(set_adv->normal.adv_interval);
					param.tx_power = set_adv->normal.tx_power;
					if(bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_WRITE,BXP_B_CR_CMD_NORMAL_ADV_PARAM,(uint8_t*)&param,sizeof(param)))
					{
						dev->comm_state = 51;
					}
				}
				else
				{
					dev->comm_state = 51;
				}	
			}
			break;
		case 51:
			if(dev->cmd_send_flag==0)
			{
				bxp_b_cr_set_adv_t *set_adv = (bxp_b_cr_set_adv_t*)ctrl->buf;
				if(set_adv->normal.config_flag)
				{
					dev->info.bxp_b_cr.adv[set_adv->channel].normal.adv_interval = set_adv->normal.adv_interval;
					dev->info.bxp_b_cr.adv[set_adv->channel].normal.tx_power = set_adv->normal.tx_power;
				}
				if(set_adv->trigger.config_flag)
				{
					bxp_b_cr_trigger_adv_param_t param = dev->info.bxp_b_cr.adv[set_adv->channel].trigger;
					param.adv_interval = mk_htons(set_adv->trigger.adv_interval);
					param.tx_power = set_adv->trigger.tx_power;
					param.trigger_time = mk_htons(param.trigger_time);
					if(bxp_b_cr_cmd_send(dev->mac,BXP_B_CR_COMM_CMD_WRITE,BXP_B_CR_CMD_TRIGGER_ADV_PARAM,(uint8_t*)&param,sizeof(param)))
					{
						dev->comm_state = 52;
						break;
					}
				}
				else
				{
					json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,dev->mac,JSON_CMD_BXP_B_CR_SET_ADV_PARAM_RESULT,NULL,0);
					ble_conn_ctrl_list_del_head();
					dev->comm_state = 40;
				}
				break;
			}
			if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 50;
				dev->cmd_send_flag = 0;
			}
			break;
		case 52:
			if(dev->cmd_send_flag==0)
			{
				bxp_b_cr_set_adv_t *set_adv = (bxp_b_cr_set_adv_t*)ctrl->buf;
				dev->info.bxp_b_cr.adv[set_adv->channel].trigger.adv_interval = set_adv->trigger.adv_interval;
				dev->info.bxp_b_cr.adv[set_adv->channel].trigger.tx_power = set_adv->trigger.tx_power;
				json_report_bxp_b_cr_cmd_result(BLE_DEV_CMD_SUCCESS,dev->mac,JSON_CMD_BXP_B_CR_SET_ADV_PARAM_RESULT,NULL,0);
				ble_conn_ctrl_list_del_head();
				dev->comm_state = 40;
				break;
			}
			if(timepassed_ms(dev->comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				dev->comm_state = 51;
				dev->cmd_send_flag = 0;
			}
			break;
	}
}


static void ble_conn_bxp_b_cr_dfu_dev_init(ble_conn_dfu_ctrl_t ctrl)
{
	memset((uint8_t*)&bxp_b_cr_dfu_dev,0,sizeof(bxp_b_cr_dfu_dev));
	bxp_b_cr_dfu_dev.ctrl = ctrl;
	bxp_b_cr_dfu_dev.passwd_vertify_flag = BLE_PASSWD_NO_VERTIFY;
}
static ble_dev_vertify_result_t ble_conn_bxp_b_cr_vertify(void)
{
	ble_dev_vertify_result_t ret = BLE_DEV_VERTIFY_PROCESS;
	ble_dev_uuid_t ctrl_uuid;
	//刚连接上就断开
	if(ble_central_get_dev_info(bxp_b_cr_dfu_dev.ctrl.mac)==NULL)
	{
		bxp_b_cr_dfu_dev.error_status = BLE_MULTI_DFU_CONN_FAIL;
		return BLE_DEV_VERTIFY_FAIL;
	}
	switch(bxp_b_cr_dfu_dev.state)
	{
		case 0:
			ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.service_uuid.uuid.uuid16 = BXP_B_CR_COMM_SERVICE;
			ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
			ctrl_uuid.char_uuid.uuid.uuid16 = BXP_B_CR_COMM_PASSWD_VERTIFY_UUID;
			if(ble_central_check_uuid(bxp_b_cr_dfu_dev.ctrl.mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_WRITE|ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0)
			{
				bxp_b_cr_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}
			else
			{
				ble_central_set_notify_state(bxp_b_cr_dfu_dev.ctrl.mac,ctrl_uuid,1);
				bxp_b_cr_dfu_dev.passwd_vertify_flag=BLE_PASSWD_VERTIFY_FAIL;
				if(strlen(bxp_b_cr_dfu_dev.ctrl.passwd))
				{
					if(bxp_b_cr_cmd_send(bxp_b_cr_dfu_dev.ctrl.mac,BXP_B_CR_COMM_CMD_WRITE,BXP_B_CR_CMD_PASSWD_VERIFY,(uint8_t*)bxp_b_cr_dfu_dev.ctrl.passwd,strlen(bxp_b_cr_dfu_dev.ctrl.passwd)))
						bxp_b_cr_dfu_dev.state = 1;
				}
				else
				{
					if(bxp_b_cr_cmd_send(bxp_b_cr_dfu_dev.ctrl.mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_PASSWD_VERIFY_EN,NULL,0))
						bxp_b_cr_dfu_dev.state = 1;
				}	
			}
			break;
		case 1:
			if(bxp_b_cr_dfu_dev.cmd_send_flag==0)
			{
				if(bxp_b_cr_dfu_dev.passwd_vertify_flag==BLE_PASSWD_VERTIFY_FAIL)
				{
					bxp_b_cr_dfu_dev.error_status = BLE_MULTI_DFU_PASSWD_VERTIFY_FAIL;
					return BLE_DEV_VERTIFY_FAIL;
				}
				else if(bxp_b_cr_dfu_dev.passwd_vertify_flag==BLE_PASSWD_VERTIFY)
				{
					ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.service_uuid.uuid.uuid16 = BLE_DEV_INFO_SERVICE_UUID;
					ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
					ctrl_uuid.char_uuid.uuid.uuid16 = BLE_DEV_INFO_SOFTWARE_UUID;
					//V1固件存在180A服务,V2固件不存在需要通过AA01发指令判断
					if(ble_central_check_uuid(bxp_b_cr_dfu_dev.ctrl.mac,ctrl_uuid,ESP_GATT_CHAR_PROP_BIT_READ))
					{
						bxp_b_cr_dfu_dev.is_firmware_v1 = 1;
						if(ble_central_read_char(bxp_b_cr_dfu_dev.ctrl.mac,ctrl_uuid))
						{
							bxp_b_cr_dfu_dev.state = 4;
							bxp_b_cr_dfu_dev.comm_timer = get_sys_time_ms();
						}
					}
					else
					{
						ctrl_uuid.service_uuid.len = ESP_UUID_LEN_16;
						ctrl_uuid.service_uuid.uuid.uuid16 = BXP_B_CR_COMM_SERVICE;
						ctrl_uuid.char_uuid.len = ESP_UUID_LEN_16;
						ctrl_uuid.char_uuid.uuid.uuid16 = BXP_B_CR_COMM_NOTIFY_UUID;
						ble_central_set_notify_state(bxp_b_cr_dfu_dev.ctrl.mac,ctrl_uuid,1);
						bxp_b_cr_dfu_dev.state = 2;
					}	
				}
				break;
			}
			//命令没有回复则可能是设备类型错误导致无回复
			else if(timepassed_ms(bxp_b_cr_dfu_dev.comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				bxp_b_cr_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}
			break;
		case 2:
			if(bxp_b_cr_cmd_send(bxp_b_cr_dfu_dev.ctrl.mac,BXP_B_CR_COMM_CMD_READ,BXP_B_CR_CMD_SOFTWARE_VER,NULL,0))
			{	
				bxp_b_cr_dfu_dev.state = 3;
			}
			break;
		case 3:
			if(bxp_b_cr_dfu_dev.cmd_send_flag==0)
			{
				bxp_b_cr_dfu_dev.state = 4;
			}
			//命令没有回复则可能是设备类型错误导致无回复
			else if(timepassed_ms(bxp_b_cr_dfu_dev.comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				bxp_b_cr_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}
			break;
		case 4:
			if(strlen(bxp_b_cr_dfu_dev.software_ver))
			{
				if(strstr(bxp_b_cr_dfu_dev.software_ver,BXP_B_CR_IDENTIFY)==NULL)
				{
					bxp_b_cr_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
					return BLE_DEV_VERTIFY_FAIL;
				}
				else
				{
					return BLE_DEV_VERTIFY_SUCCESS;
				}
			}
			//命令没有回复则可能是设备类型错误导致无回复
			else if(timepassed_ms(bxp_b_cr_dfu_dev.comm_timer,BXP_B_CR_COMM_ERROR_TIMEOUT))
			{
				bxp_b_cr_dfu_dev.error_status = BLE_MULTI_DFU_TYPE_ERROR;
				return BLE_DEV_VERTIFY_FAIL;
			}
			break;
	}
	return ret;
}
void ble_conn_bxp_b_cr_dfu(void)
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

	if(ctrl  && ctrl->multi_type==BLE_CONN_BXP_B_CR && ctrl->ctrl_is_run )
	{
		
	}
	else
	{
		if(run_flag)
		{
			run_flag = 0;
			set_ble_dfu_flag(0);
			memset((uint8_t*)&bxp_b_cr_dfu_dev,0,sizeof(bxp_b_cr_dfu_dev));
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
					if(current_ble_dev->type !=BLE_CONN_BXP_B_CR)
					{
						ble_conn_multi_dfu_ctrl_list_set_status(current_ble_dev->mac,BLE_MULTI_DFU_TYPE_ERROR);
						ble_conn_dev_list_del_mac(current_ble_dev->mac);
					}
					else
					{
						//已有连接不需要校验设备了
						state = 8;
						set_ble_dfu_flag(1);
						ble_conn_bxp_b_cr_dfu_dev_init(current_multi_ctrl_dev->dev);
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
				memset((uint8_t*)&bxp_b_cr_dfu_dev,0,sizeof(bxp_b_cr_dfu_dev));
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
					ble_conn_bxp_b_cr_dfu_dev_init(current_multi_ctrl_dev->dev);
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
				ble_dev_vertify_result_t ret = ble_conn_bxp_b_cr_vertify();
				if(ret==BLE_DEV_VERTIFY_FAIL)
				{
					current_multi_ctrl_dev->status = bxp_b_cr_dfu_dev.error_status;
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
				dfu_param.dfu_mtu = BXP_B_CR_DFU_PACKET_DATA_SIZE;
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
			memset((uint8_t*)&bxp_b_cr_dfu_dev,0,sizeof(bxp_b_cr_dfu_dev));
			break;
	}
}

