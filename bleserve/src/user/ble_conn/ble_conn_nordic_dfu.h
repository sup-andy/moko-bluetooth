#ifndef __BLE__CONN__NORDIC__DFU__H__
#define __BLE__CONN__NORDIC__DFU__H__

#include "ble_conn_dfu_common.h"




uint8_t nordic_dfu_service_find(esp_bd_addr_t mac);

void nordic_dfu_resp_deal(uint8_t *buf,uint8_t len);

void nordic_dfu_init(void);

ble_dfu_result_t ble_nordic_beacon_dfu_process(ble_dfu_param_t *param );









#endif

