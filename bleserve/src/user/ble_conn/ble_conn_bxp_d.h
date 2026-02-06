#ifndef __BLE__CONN__BXP__D__H__
#define __BLE__CONN__BXP__D__H__

#include "ble_central.h"
#include "bxp_d_conn.h"
#include "cJSON.h"

typedef enum 
{
	BLE_BXP_D_CONN_CTRL_CONN = 0,
	BLE_BXP_D_CONN_CTRL_GET_INFO,
	BLE_BXP_D_CONN_CTRL_GET_STATUS,
	BLE_BXP_D_CONN_CTRL_GET_3AXIS_PARAM,
	BLE_BXP_D_CONN_CTRL_SET_3AXIS_PARAM,
	BLE_BXP_D_CONN_CTRL_GET_3AXIS_ACCURACY,
	BLE_BXP_D_CONN_CTRL_SET_3AXIS_ACCURACY,
	BLE_BXP_D_CONN_CTRL_3AXIS_NOTIFY_SWITCH,
	BLE_BXP_D_CONN_CTRL_DEV_CLOSE,
	BLE_BXP_D_CONN_CTRL_GET_ADV_PARAM,
	BLE_BXP_D_CONN_CTRL_SET_ADV_PARAM,
}ble_bxp_d_conn_ctrl_type_t;


#pragma pack(1)
typedef struct 
{
	uint8_t adv_type;
	uint8_t trigger_type;
	uint16_t adv_interval;
	int8_t tx_power;
}bxp_d_adv_channel_param_t;
typedef struct 
{
	uint8_t is_bxp_d;
	uint8_t unlock_value[16];
	bxp_d_dev_info_t info;
	bxp_d_dev_status_t status;
	bxp_d_3axis_param_t axis_param;
	uint8_t adv_channel;
	bxp_d_adv_channel_param_t adv[MAX_BXP_D_ADV_CHANNEL_NUM];
}bxp_d_comm_data_t;

typedef struct 
{
	uint8_t channel;
	uint16_t adv_interval;
	int8_t tx_power;
}bxp_d_set_adv_t;



#pragma pack()

void ble_conn_bxp_d_json_msg_deal(uint16_t msg_id,cJSON *object);
void ble_conn_bxp_d_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param);
void ble_conn_bxp_d_ctrl_deal(void);
void ble_conn_bxp_d_wait_scan_conn_deal(void);
void ble_conn_bxp_d_cmd_timeout_deal(void);
void ble_conn_bxp_d_comm_deal(void);
void ble_conn_bxp_d_dfu(void);


#endif

