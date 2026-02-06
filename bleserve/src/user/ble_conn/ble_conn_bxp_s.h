#ifndef __BLE__CONN__BXP__S__H__
#define __BLE__CONN__BXP__S__H__

#include "ble_central.h"
#include "bxp_s_conn.h"
#include "cJSON.h"

typedef enum 
{
	BLE_BXP_S_CONN_CTRL_CONN = 0,
	BLE_BXP_S_CONN_CTRL_GET_INFO,
	BLE_BXP_S_CONN_CTRL_GET_STATUS,
	BLE_BXP_S_CONN_CTRL_TH_NOTIFY_SWITCH,
	BLE_BXP_S_CONN_CTRL_3AXIS_NOTIFY_SWITCH,
	BLE_BXP_S_CONN_CTRL_GET_HISTORY_TH,
	BLE_BXP_S_CONN_CTRL_CLEAR_HISTORY_TH,
	BLE_BXP_S_CONN_CTRL_GET_TH_SENSOR_PARAM,
	BLE_BXP_S_CONN_CTRL_SET_TH_SENSOR_PARAM,
	BLE_BXP_S_CONN_CTRL_GET_HALL_COUNT,
	BLE_BXP_S_CONN_CTRL_CLEAR_HALL_COUNT,
	BLE_BXP_S_CONN_CTRL_LED,
	BLE_BXP_S_CONN_CTRL_DEV_CLOSE,
	BLE_BXP_S_CONN_CTRL_GET_ADV_PARAM,
	BLE_BXP_S_CONN_CTRL_SET_ADV_PARAM,
}ble_bxp_s_conn_ctrl_type_t;



#pragma pack(1)
typedef struct 
{
	uint8_t is_bxp_s;
	bxp_s_dev_info_t info;
	bxp_s_dev_status_t status;
	uint8_t adv_channel;
	uint32_t dev_satart_timestamp;
	bxp_s_adv_channel_param_t adv[MAX_BXP_S_ADV_CHANNEL_NUM];
}bxp_s_comm_data_t;

typedef struct 
{
	uint8_t channel;
	bxp_s_adv_channel_type_t type;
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
	}trigger_before;
	struct 
	{
		uint8_t config_flag;
		uint16_t adv_interval;
		int8_t tx_power;
	}trigger_after;
}bxp_s_set_adv_t;



#pragma pack()

void ble_conn_bxp_s_json_msg_deal(uint16_t msg_id,cJSON *object);
void ble_conn_bxp_s_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param);
void ble_conn_bxp_s_ctrl_deal(void);
void ble_conn_bxp_s_wait_scan_conn_deal(void);
void ble_conn_bxp_s_cmd_timeout_deal(void);
void ble_conn_bxp_s_comm_deal(void);
void ble_conn_bxp_s_dfu(void);






#endif



