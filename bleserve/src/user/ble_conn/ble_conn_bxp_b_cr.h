#ifndef __BLE__CONN__BXP__B__CR__H__
#define __BLE__CONN__BXP__B__CR__H__


#include "ble_central.h"
#include "bxp_b_cr_conn.h"
#include "cJSON.h"

typedef enum 
{
	BLE_BXP_B_CR_CONN_CTRL_CONN = 0,
	BLE_BXP_B_CR_CONN_CTRL_GET_INFO,
	BLE_BXP_B_CR_CONN_CTRL_GET_STATUS,
	BLE_BXP_B_CR_CONN_CTRL_REMOVE_ALARM,
	BLE_BXP_B_CR_CONN_CTRL_LED,
	BLE_BXP_B_CR_CONN_CTRL_BUZZER,
	BLE_BXP_B_CR_CONN_CTRL_DEL_TRIGGER_RECORD,
	BLE_BXP_B_CR_CONN_CTRL_3AXIS_NOTIFY_SWITCH,
	BLE_BXP_B_CR_CONN_CTRL_DEV_CLOSE,
	BLE_BXP_B_CR_CONN_CTRL_MOTOR,
	BLE_BXP_B_CR_CONN_CTRL_RECORD_NOTIFY_SWITCH,
	BLE_BXP_B_CR_CONN_CTRL_GET_ADV_PARAM,
	BLE_BXP_B_CR_CONN_CTRL_SET_ADV_PARAM,
}ble_bxp_b_cr_conn_ctrl_type_t;

typedef enum 
{
	BXP_B_CR_SINGLE_RECORD = 0,
	BXP_B_CR_DOUBLE_RECORD,
	BXP_B_CR_LONG_RECORD,
}ble_bxp_b_cr_record_type_t;

#pragma pack(1)
typedef struct 
{
	uint8_t is_bxp_b_cr;
	uint8_t is_firmware_v1;
	bxp_b_cr_dev_info_t info;
	bxp_b_cr_dev_status_t status;
	uint8_t adv_channel;
	bxp_b_cr_adv_channel_param_t adv[MAX_BXP_B_CR_ADV_CHANNEL_NUM];
}bxp_b_cr_comm_data_t;

typedef struct 
{
	uint8_t channel;
	bxp_b_cr_adv_type_t type;
	struct 
	{
		uint8_t config_flag;
		uint16_t adv_interval;
		int8_t tx_power;
	}normal;
	struct 
	{
		uint8_t config_flag;
		uint16_t adv_interval;
		int8_t tx_power;
	}trigger;
}bxp_b_cr_set_adv_t;

typedef struct 
{
	uint8_t type;
	uint8_t switch_value;
}bxp_b_cr_record_notify_set_t;

#pragma pack()

void ble_conn_bxp_b_cr_json_msg_deal(uint16_t msg_id,cJSON *object);
void ble_conn_bxp_b_cr_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param);
void ble_conn_bxp_b_cr_ctrl_deal(void);
void ble_conn_bxp_b_cr_wait_scan_conn_deal(void);
void ble_conn_bxp_b_cr_cmd_timeout_deal(void);
void ble_conn_bxp_b_cr_comm_deal(void);
void ble_conn_bxp_b_cr_dfu(void);




#endif
