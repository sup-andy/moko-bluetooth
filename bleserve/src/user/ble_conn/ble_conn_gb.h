#ifndef __BLE__CONN__GB__H__
#define __BLE__CONN__GB__H__

#include "ble_central.h"
#include "cJSON.h"



typedef enum 
{
	BLE_GB_CONN_CTRL_CONN = 0,
	BLE_GB_CONN_CTRL_GET_SERVICE,
	BLE_GB_CONN_CTRL_SET_NOTIFY,
	BLE_GB_CONN_CTRL_READ,
	BLE_GB_CONN_CTRL_WRITE
}ble_gb_conn_ctrl_type_t;


typedef enum 
{
	BLE_GB_CMD_SUCCESS = 0,
	BLE_GB_CMD_DEV_NOT_CONNECT,
	BLE_GB_CMD_NO_SUPPORT,
	BLE_GB_CMD_CHAR_NOT_SUPPORT,
	BLE_GB_CMD_WRITE_MTU_LIMIT,
	BLE_GB_CMD_WRITE_ERROR,
}ble_gb_cmd_result_t;
	


void ble_conn_gb_json_msg_deal(uint16_t msg_id,cJSON *object);
void ble_conn_gb_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param);
void ble_conn_gb_ctrl_deal(void);
void ble_conn_gb_wait_scan_conn_deal(void);


#endif

