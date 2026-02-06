#ifndef __BLE__CONN__BXP__C__H__
#define __BLE__CONN__BXP__C__H__

#include "ble_central.h"
#include "bxp_c_conn.h"
#include "cJSON.h"

typedef enum 
{
	BLE_BXP_C_CONN_CTRL_CONN = 0,
	BLE_BXP_C_CONN_CTRL_GET_INFO,
	BLE_BXP_C_CONN_CTRL_GET_STATUS,
	BLE_BXP_C_CONN_CTRL_TH_NOTIFY_SWITCH,
	BLE_BXP_C_CONN_CTRL_3AXIS_NOTIFY_SWITCH,
	BLE_BXP_C_CONN_CTRL_HISTORY_TH_NOTIFY_SWITCH,
	BLE_BXP_C_CONN_CTRL_CLEAR_HISTORY_TH,
	BLE_BXP_C_CONN_CTRL_DEV_CLOSE,
	BLE_BXP_C_CONN_CTRL_GET_TH_SAMPLING_RATE,
	BLE_BXP_C_CONN_CTRL_SET_TH_SAMPLING_RATE,
	BLE_BXP_C_CONN_CTRL_GET_ADV_PARAM,
	BLE_BXP_C_CONN_CTRL_SET_ADV_PARAM,
}ble_bxp_c_conn_ctrl_type_t;


#pragma pack(1)
typedef struct 
{
	uint8_t adv_type;
	uint8_t trigger_type;
	uint16_t adv_interval;
	int8_t tx_power;
}bxp_c_adv_channel_param_t;
typedef struct 
{
	uint8_t is_bxp_c;
	uint8_t unlock_value[16];
	bxp_c_dev_info_t info;
	bxp_c_dev_status_t status;
	bxp_c_3axis_param_t axis_param;
	uint8_t adv_channel;
	bxp_c_adv_channel_param_t adv[MAX_BXP_C_ADV_CHANNEL_NUM];
}bxp_c_comm_data_t;

typedef struct 
{
	uint8_t channel;
	uint16_t adv_interval;
	int8_t tx_power;
}bxp_c_set_adv_t;



#pragma pack()

void ble_conn_bxp_c_json_msg_deal(uint16_t msg_id,cJSON *object);
void ble_conn_bxp_c_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param);
void ble_conn_bxp_c_ctrl_deal(void);
void ble_conn_bxp_c_wait_scan_conn_deal(void);
void ble_conn_bxp_c_cmd_timeout_deal(void);
void ble_conn_bxp_c_comm_deal(void);
void ble_conn_bxp_c_dfu(void);





#endif

