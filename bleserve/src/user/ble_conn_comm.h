#ifndef __BLE__CONN__COMM__H__
#define __BLE__CONN__COMM__H__
#include "ble_init.h"
#include "scan_filter_lib.h"

#include "ble_conn_common.h"
#include "ble_conn_dfu_common.h"





void ble_conn_comm_json_msg_deal(uint16_t msg_id,cJSON *object);

/*
 * @brief		蓝牙连接通讯处理
 *
*/
void ble_conn_comm_deal();






#endif
