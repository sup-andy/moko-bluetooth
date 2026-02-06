#ifndef __BLE__CONN__SILICON__DFU__H__
#define __BLE__CONN__SILICON__DFU__H__
#include "ble_init.h"
#include "ble_conn_dfu_common.h"


uint8_t silicon_in_apploader_mode(esp_bd_addr_t mac);
ble_dfu_result_t ble_silicon_labs_SDKV3_beacon_dfu_process(ble_dfu_param_t *param);
ble_dfu_result_t ble_silicon_labs_SDKV4_beacon_dfu_process(ble_dfu_param_t *param);
void clear_silicon_cmd_send_flag(void);
void clear_active_disconnect_flag(void);
uint8_t get_active_disconnect_flag(void);
void update_siliconlabs_dfu_mtu(uint16_t mtu);






#endif

