#ifndef __SL__SYS__CMD__H__
#define __SL__SYS__CMD__H__

#include "esp_struct.h"
#include "sl_cmd.h"
#include <stdint.h>
#include <stdlib.h>


#define BLE_MAC_LEN     6


/*
SL_FUNC_SYS + flag: minor func
*/
typedef enum {
    SL_SYS_RESET = 0,
    SL_SYS_BLE_MAC,
    SL_SYS_DFU,
    SL_SYS_TX_POWER_SET,
    SL_SYS_GET_VERSION,
} sl_sys_func_list_t;

//SL_FUNC_SYS_EVENT
typedef enum {
    SL_SYS_EVENT_START = 0,
} sl_sys_event_list_t;

typedef uint8_t (*SL_SYS_EVENT_CALLBACK)(sl_sys_event_list_t /*cmd*/, uint8_t* /*buf*/, uint16_t /*len*/);
extern SL_SYS_EVENT_CALLBACK sl_sys_event_cb;




/*
 * @brief		sl ble sys层事件处理函数注册
 *
 * @param 		[in],sys_cb,事件处理函数指针
 *
*/
void sl_sys_event_reg_cb(SL_SYS_EVENT_CALLBACK sys_cb);

/*
 * @brief		控制sl ble重启
 *
 * @param 		[in],wait_ms,命令回复等待时间
 *
 * @retval 		ESP_OK - success, other - failed
*/
esp_err_t sl_cmd_sys_reset_ctl(uint16_t wait_ms);

/*
 * @brief		read sl ble mac
 *
 * @param 		[in],wait_ms,命令回复等待时间
 * @param 		[out],mac,读取的mac地址
 *
 * @retval 		ESP_OK - success, other - failed
*/
esp_err_t sl_cmd_sys_read_ble_mac_ctl(uint16_t wait_ms, uint8_t *mac);

/**
 * @brief  Set BLE TX power
 *         Connection Tx power should only be set after connection created.
 * @param  power_type : The type of which tx power, could set Advertising/Connection/Default and etc
 * @param  power_level: Power level(index) corresponding to absolute value(dbm)
 * @return              ESP_OK - success, other - failed
 */
esp_err_t sl_cmd_tx_power_set(esp_ble_power_type_t power_type, esp_power_level_t power_level);

/*
 * @brief		read sl ble 固件版本
 *
 * @param 		[out],version_buf,读取的固件版本
 *
 * @retval 		ESP_OK - success, other - failed
*/
esp_err_t sl_cmd_get_version(char *version_buf);

/*
 * @brief		sl_ble 设备升级,当写入的固件长度=固件总长度时，sl_ble升级完成
 *
 * @param 		[in],firmware_len,固件总长度
 * @param 		[in],firmware_offset,写入的固件偏移
 * @param 		[in],buf,固件数据
 * @param 		[in],len,固件长度
 *
 * @retval 		ESP_OK - success, other - failed
*/
esp_err_t sl_cmd_sys_dfu(uint32_t firmware_len,uint32_t firmware_offset,uint8_t *buf,uint16_t len);




uint8_t sl_cmd_sys_event(sl_sys_event_list_t cmd, uint8_t *buf, uint16_t len);
/*
 * @brief		sl ble sys层数据解析函数，用于处理sys命令的回复
 *
 * @param 		[in],cmd,命令码
 * @param		[in],buf,数据指针
 * @param       [in],len,数据长度
 *
 * @retval		目前无意义
*/
uint8_t sl_cmd_sys_prase(sl_sys_func_list_t cmd, uint8_t *buf, uint16_t len);

#endif
