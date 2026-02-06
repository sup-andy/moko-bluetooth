#ifndef __BLE__CONN__MK__TOF__H__
#define __BLE__CONN__MK__TOF__H__

#include "ble_central.h"
#include "mk_tof_conn.h"
#include "cJSON.h"

typedef enum 
{
	BLE_MK_TOF_CONN_CTRL_CONN = 0,
	BLE_MK_TOF_CONN_CTRL_GET_INFO,
	BLE_MK_TOF_CONN_CTRL_GET_STATUS,
	BLE_MK_TOF_CONN_CTRL_3AXIS_NOTIFY_SWITCH,
	BLE_MK_TOF_CONN_CTRL_DEV_CLOSE,
	BLE_MK_TOF_CONN_CTRL_GET_ADV_PARAM,
	BLE_MK_TOF_CONN_CTRL_SET_ADV_PARAM,
	BLE_MK_TOF_CONN_CTRL_GET_SAMPLING_PARAM,
	BLE_MK_TOF_CONN_CTRL_SET_SAMPLING_PARAM,
	BLE_MK_TOF_CONN_CTRL_GET_DISTANCE_MODE,
	BLE_MK_TOF_CONN_CTRL_SET_DISTANCE_MODE,
	BLE_MK_TOF_CONN_CTRL_DISTANCE_NOTIFY_SWITCH,
}ble_mk_tof_conn_ctrl_type_t;


#pragma pack(1)


typedef struct 
{
	uint8_t is_mk_tof;
	mk_tof_dev_info_t info;
	mk_tof_dev_status_t status;
	mk_tof_adv_param_t adv;
	mk_tof_sampling_param_t sampling;
}mk_tof_comm_data_t;




#pragma pack()

void ble_conn_mk_tof_json_msg_deal(uint16_t msg_id,cJSON *object);
void ble_conn_mk_tof_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param);
void ble_conn_mk_tof_ctrl_deal(void);
void ble_conn_mk_tof_wait_scan_conn_deal(void);
void ble_conn_mk_tof_cmd_timeout_deal(void);
void ble_conn_mk_tof_comm_deal(void);
void ble_conn_mk_tof_dfu(void);

#endif



