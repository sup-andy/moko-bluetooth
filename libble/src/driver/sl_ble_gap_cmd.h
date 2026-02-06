#ifndef __SL__BLE__GAP__CMD__H__
#define __SL__BLE__GAP__CMD__H__

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "esp_struct.h"




/*
SL_FUNC_BLE_GAP_CTRL + flag: minor func
*/
typedef enum {
    SL_BLE_GAP_ADV_SET_PARAM = 0,
    SL_BLE_GAP_ADV_SET_RAW_DATA,
    SL_BLE_GAP_ADV_SET_RSP_DATA,
    SL_BLE_GAP_ADV_START,
    SL_BLE_GAP_ADV_STOP,
    SL_BLE_GAP_SCAN_SET_PARAM,
    SL_BLE_GAP_SCAN_START,
    SL_BLE_GAP_SCAN_STOP,
    SL_BLE_GAP_UPDATE_CONN_PARAM,
    SL_BLE_GAP_SET_DEVICE_NAME,
    SL_BLE_GAP_SET_LOCAL_MTU,
    SL_BLE_GAP_EXT_CONN_PARAM_SET,
} sl_ble_gap_ctrl_list_t;


typedef void (*SL_GAP_EVENT_CALLBACK)(esp_gap_ble_cb_event_t /*cmd*/, esp_ble_gap_cb_param_t * /*param*/);


/*
 * @brief		gap层事件处理函数注册
 *
 * @param 		[in],sys_cb,事件处理函数指针
 *
*/
void sl_gap_event_reg_cb(SL_GAP_EVENT_CALLBACK sys_cb);

/**
* @brief           This function is used by the Host to set the advertising parameters.
*
* @param[in]       instance : identifies the advertising set whose parameters are being configured.
* @param[in]       params   : advertising parameters
*
* @return            - ESP_OK : success
*                    - other  : failed
*
*/
esp_err_t sl_ble_gap_ext_adv_set_param(uint8_t instance, const esp_ble_gap_ext_adv_params_t *params);

/**
* @brief           This function is used to set the data used in advertising PDUs that have a data field
*
* @param[in]       instance : identifies the advertising set whose data are being configured
* @param[in]       length   : data length
* @param[in]       data     : data information
*
* @return            - ESP_OK : success
*                    - other  : failed
*
*/
esp_err_t sl_ble_gap_ext_adv_set_raw_data(uint8_t instance, uint16_t length, const uint8_t *data);

/**
* @brief           This function is used to provide scan response data used in scanning response PDUs
*
* @param[in]       instance : identifies the advertising set whose response data are being configured.
* @param[in]       length : responsedata length
* @param[in]       scan_rsp_data : response data information
*
* @return            - ESP_OK : success
*                    - other  : failed
*
*/
esp_err_t sl_ble_gap_ext_adv_set_rsp_data(uint8_t instance, uint16_t length, const uint8_t *scan_rsp_data);

/**
* @brief           This function is used to request the Controller to enable one or more
*                  advertising sets using the advertising sets identified by the instance parameter.
*
* @param[in]       num_adv : Number of advertising sets to enable or disable
* @param[in]       ext_adv : adv parameters
*
* @return            - ESP_OK : success
*                    - other  : failed
*
*/
esp_err_t sl_ble_gap_ext_adv_start(uint8_t num_adv, const esp_ble_gap_ext_adv_t *ext_adv);

/**
* @brief           This function is used to request the Controller to disable one or more
*                  advertising sets using the advertising sets identified by the instance parameter.
*
* @param[in]       num_adv : Number of advertising sets to enable or disable
* @param[in]       ext_adv_inst : ext adv instance
*
* @return            - ESP_OK : success
*                    - other  : failed
*
*/
esp_err_t sl_ble_gap_ext_adv_stop(uint8_t num_adv, const uint8_t *ext_adv_inst);

/**
* @brief           This function is used to set the extended scan parameters to be used on the advertising channels.
*
* @param[in]       params : scan parameters
*
* @return            - ESP_OK : success
*                    - other  : failed
*
*/
esp_err_t sl_ble_gap_ext_scan_set_param(esp_ble_ext_scan_params_t *scan_params);

/**
* @brief           This function is used to enable scanning.
*
* @return            - ESP_OK : success
*                    - other  : failed
*
*/
esp_err_t sl_ble_gap_ext_scan_start(void);

/**
* @brief           This function is used to disable scanning.
*
* @return            - ESP_OK : success
*                    - other  : failed
*
*/
esp_err_t sl_ble_gap_ext_scan_stop(void);

/**
 * @brief           Update connection parameters, can only be used when connection is up.
 *
 * @param[in]       params   -  connection update parameters
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gap_update_conn_param(esp_ble_conn_update_params_t *update_params);

/**
 * @brief           Set device name to the local device
 *
 * @param[in]       name   -  device name.
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gap_set_device_name(const char *name);

/**
 * @brief           This function is called to set local MTU,
 *                  the function is called before BLE connection.
 *
 * @param[in]       mtu: the size of MTU.
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_err_t sl_ble_gatt_set_local_mtu(uint16_t mtu);


/**
* @brief           This function is used to set aux connection parameters
*
* @param[in]       addr : device address
* @param[in]       phy_mask : indicates the PHY(s) on which the advertising packets should be received on the primary advertising channel and the PHYs for which connection parameters have been specified.
* @param[in]       phy_1m_conn_params : Scan connectable advertisements on the LE 1M PHY. Connection parameters for the LE 1M PHY are provided.
* @param[in]       phy_2m_conn_params : Connection parameters for the LE 2M PHY are provided.
* @param[in]       phy_coded_conn_params : Scan connectable advertisements on the LE Coded PHY. Connection parameters for the LE Coded PHY are provided.
*
* @return            - ESP_OK : success
*                    - other  : failed
*
*/
esp_err_t sl_ble_gap_ext_conn_params_set(esp_bd_addr_t addr,
                                           esp_ble_gap_phy_mask_t phy_mask,
                                           const esp_ble_gap_conn_params_t *phy_1m_conn_params,
                                           const esp_ble_gap_conn_params_t *phy_2m_conn_params,
                                           const esp_ble_gap_conn_params_t *phy_coded_conn_params);

/*
 * @brief		gap event处理函数接口，调用注册的事件处理函数处理事件
 *
 * @param 		[in],cmd,gap层命令码
 * @param		[in],buf,gap数据指针
 * @param       [in],len,gap数据长度
 *
 * @retval		0/1
*/
uint8_t sl_cmd_ble_gap_event(esp_gap_ble_cb_event_t cmd, uint8_t *buf, uint16_t len);

/*
 * @brief		gap层数据解析函数，用于处理gap命令的回复
 *
 * @param 		[in],cmd,gap层命令码
 * @param		[in],buf,gap数据指针
 * @param       [in],len,gap数据长度
 *
 * @retval		目前无意义
*/
uint8_t sl_cmd_ble_gap_prase(uint8_t cmd, uint8_t *buf, uint16_t len);

#endif

