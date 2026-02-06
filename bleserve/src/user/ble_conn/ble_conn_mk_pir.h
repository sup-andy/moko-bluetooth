#ifndef __BLE__CONN__MK__PIR__H__
#define __BLE__CONN__MK__PIR__H__

#include "ble_central.h"
#include "mk_pir_conn.h"
#include "cJSON.h"

typedef enum 
{
	BLE_MK_PIR_CONN_CTRL_CONN = 0,
	BLE_MK_PIR_CONN_CTRL_GET_INFO,
	BLE_MK_PIR_CONN_CTRL_GET_STATUS,
	BLE_MK_PIR_CONN_CTRL_NOTIFY_SWITCH,
	BLE_MK_PIR_CONN_CTRL_GET_SENSITIVITY,
	BLE_MK_PIR_CONN_CTRL_SET_SENSITIVITY,
	BLE_MK_PIR_CONN_CTRL_GET_DELAY_STATUS,
	BLE_MK_PIR_CONN_CTRL_SET_DELAY_STATUS,
	BLE_MK_PIR_CONN_CTRL_DEV_CLOSE,
	BLE_MK_PIR_CONN_CTRL_GET_ADV_PARAM,
	BLE_MK_PIR_CONN_CTRL_SET_ADV_PARAM,
}ble_mk_pir_conn_ctrl_type_t;


#pragma pack(1)
typedef struct 
{
	uint8_t is_mk_pir;
	mk_pir_dev_info_t info;
	mk_pir_dev_status_t status;
	mk_pir_adv_param_t adv;
}mk_pir_comm_data_t;





#pragma pack()

void ble_conn_mk_pir_json_msg_deal(uint16_t msg_id,cJSON *object);
void ble_conn_mk_pir_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param);
void ble_conn_mk_pir_ctrl_deal(void);
void ble_conn_mk_pir_wait_scan_conn_deal(void);
void ble_conn_mk_pir_cmd_timeout_deal(void);
void ble_conn_mk_pir_comm_deal(void);
void ble_conn_mk_pir_dfu(void);

#endif

