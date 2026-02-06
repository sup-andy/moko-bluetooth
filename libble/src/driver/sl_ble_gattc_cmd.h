#ifndef __SL__BLE__GATTC__CMD__H__
#define __SL__BLE__GATTC__CMD__H__

#include <stdio.h>
#include "esp_struct.h"


/*
SL_FUNC_BLE_GATTC_CTRL + flag: minor func
*/
typedef enum {
    SL_BLE_GATTC_APP_REG = 0,
    SL_BLE_GATTC_CONNECT,
    SL_BLE_GATTC_CLOSE,
    SL_BLE_GATTC_GET_ATTR_ACCOUNT,
    SL_BLE_GATTC_GET_SERVICE,
    SL_BLE_GATTC_GET_ALL_CHAR,
    SL_BLE_GATTC_GET_ALL_DESCR,
    SL_BLE_GATTC_REG_FOR_NOTIFY,
    SL_BLE_GATTC_WRITE_CHAR_DESCR,
    SL_BLE_GATTC_WRITE_CHAR,
    SL_BLE_GATTC_READ_CHAR,
    SL_BLE_GATTC_SEND_MTU_REQ,
} sl_ble_gattc_ctrl_list_t;


typedef void (*SL_GATTC_EVENT_CALLBACK)(esp_gattc_cb_event_t /*event*/,esp_gatt_if_t /*gattif*/, esp_ble_gattc_cb_param_t * /*param*/);




//蓝牙连接数据类型
typedef struct {
    esp_gatt_if_t gattc_if;
    esp_bd_addr_t remote_bda;
    esp_ble_addr_type_t remote_addr_type;
    bool is_direct;
} sl_ble_conn_data_t;


typedef struct {
    esp_gatt_if_t gattc_if;
    uint16_t conn_id;
    esp_gatt_db_attr_type_t type;
    uint16_t start_handle;
    uint16_t end_handle;
    uint16_t char_handle;
} sl_gattc_get_attr_count_t;


typedef struct {
    esp_gatt_if_t gattc_if;
    uint16_t conn_id;
    uint8_t svc_uuid_null_flag;
    esp_bt_uuid_t svc_uuid;
    uint16_t count;
    uint16_t offset;
} sl_gattc_get_service_t;


typedef struct {
    esp_gatt_if_t gattc_if;
    uint16_t conn_id;
    uint16_t start_handle;
    uint16_t end_handle;
    uint16_t count;
    uint16_t offset;
} sl_gattc_get_all_char_t;


typedef struct {
    esp_gatt_if_t gattc_if;
    uint16_t conn_id;
    uint16_t char_handle;
    uint16_t count;
    uint16_t offset;
} sl_gattc_get_all_descr_t;


typedef struct {
    esp_gatt_if_t gattc_if;
    esp_bd_addr_t server_bda;
    uint16_t handle;
} sl_gattc_register_for_notify_t;


typedef struct {
    esp_gatt_if_t gattc_if;
    uint16_t conn_id;
    uint16_t handle;
    uint16_t value_len;
    esp_gatt_write_type_t write_type;
    esp_gatt_auth_req_t auth_req;
} sl_gattc_write_char_descr_t;


typedef struct {
    esp_gatt_if_t gattc_if;
    uint16_t conn_id;
    uint16_t handle;
    uint16_t value_len;
    esp_gatt_write_type_t write_type;
    esp_gatt_auth_req_t auth_req;
} sl_gattc_write_char_t;


typedef struct {
    esp_gatt_if_t gattc_if;
    uint16_t conn_id;
    uint16_t handle;
    esp_gatt_auth_req_t auth_req;
} sl_gattc_read_char_t;

typedef struct {
    esp_gatt_if_t gattc_if;
    uint16_t conn_id;
}sl_gattc_send_mtu_req_t;




#define MAX_BLE_GATTC_CONN_NUM    		4
#define MX_BLE_GATTC_PROFILE_NUM   		4

/*
 * @brief		gattc层事件处理函数注册
 *
 * @param 		[in],sys_cb,事件处理函数指针
 *
*/
void sl_gattc_event_reg_cb(SL_GATTC_EVENT_CALLBACK sys_cb);

/**
 * @brief           This function is called to register application callbacks
 *                  with GATTC module.
 *
 * @param[in]       app_id : Application Identify (UUID), for different application
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_err_t sl_esp_ble_gattc_app_register(uint16_t app_id);

/**
 * @brief           Open a direct connection or add a background auto connection
 *
 * @param[in]       gattc_if: Gatt client access interface.
 * @param[in]       remote_bda: remote device bluetooth device address.
 * @param[in]       remote_addr_type: remote device bluetooth device the address type.
 * @param[in]       is_direct: direct connection or background auto connection(by now, background auto connection is not supported).
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_err_t sl_esp_ble_gattc_open(esp_gatt_if_t gattc_if, esp_bd_addr_t remote_bda, esp_ble_addr_type_t remote_addr_type, bool is_direct);

/**
 * @brief           Close the virtual connection to the GATT server. gattc may have multiple virtual GATT server connections when multiple app_id registered,
 *                  this API only close one virtual GATT server connection. if there exist other virtual GATT server connections,
 *                  it does not disconnect the physical connection.
 *                  if you want to disconnect the physical connection directly, you can use esp_ble_gap_disconnect(esp_bd_addr_t remote_device).
 *
 * @param[in]       gattc_if: Gatt client access interface.
 * @param[in]       conn_id: connection ID to be closed.
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_err_t sl_esp_ble_gattc_close(esp_gatt_if_t gattc_if, uint16_t conn_id);

/**
 * @brief           Find the attribute count with the given service or characteristic in the gattc cache
 *
 * @param[in]       gattc_if: Gatt client access interface.
 * @param[in]       conn_id: connection ID which identify the server.
 * @param[in]       type: the attribute type.
 * @param[in]       start_handle: the attribute start handle, if the type is ESP_GATT_DB_DESCRIPTOR, this parameter should be ignore
 * @param[in]       end_handle: the attribute end handle, if the type is ESP_GATT_DB_DESCRIPTOR, this parameter should be ignore
 * @param[in]       char_handle: the characteristic handle, this parameter valid when the type is ESP_GATT_DB_DESCRIPTOR. If the type
 *                               isn't ESP_GATT_DB_DESCRIPTOR, this parameter should be ignore.
 * @param[out]      count: output the number of attribute has been found in the gattc cache with the given attribute type.
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_gatt_status_t sl_esp_ble_gattc_get_attr_count(esp_gatt_if_t gattc_if,
                                        uint16_t conn_id,
                                        esp_gatt_db_attr_type_t type,
                                        uint16_t start_handle,
                                        uint16_t end_handle,
                                        uint16_t char_handle,
                                        uint16_t *count);

/**
 * @brief           Find all the service with the given service uuid in the gattc cache, if the svc_uuid is NULL, find all the service.
 *                  Note: It just get service from local cache, won't get from remote devices. If want to get it from remote device, need
 *                  to used the esp_ble_gattc_cache_refresh, then call esp_ble_gattc_get_service again.
 *
 * @param[in]       gattc_if: Gatt client access interface.
 * @param[in]       conn_id: connection ID which identify the server.
 * @param[in]       svc_uuid: the pointer to the service uuid.
 * @param[out]      result: The pointer to the service which has been found in the gattc cache.
 * @param[inout]   count: input the number of service want to find,
 *                         it will output the number of service has been found in the gattc cache with the given service uuid.
 * @param[in]       offset: Offset of the service position to get.
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_gatt_status_t sl_esp_ble_gattc_get_service(esp_gatt_if_t gattc_if,
                                        uint16_t conn_id,
                                        esp_bt_uuid_t *svc_uuid,
                                        esp_gattc_service_elem_t *result,
                                        uint16_t *count,
                                        uint16_t offset);
/**
 * @brief           Find all the characteristic with the given service in the gattc cache
 *                  Note: It just get characteristic from local cache, won't get from remote devices.
 *
 * @param[in]       gattc_if: Gatt client access interface.
 * @param[in]       conn_id: connection ID which identify the server.
 * @param[in]       start_handle: the attribute start handle.
 * @param[in]       end_handle: the attribute end handle
 * @param[out]      result: The pointer to the characteristic in the service.
 * @param[inout]   count: input the number of characteristic want to find,
 *                         it will output the number of characteristic has been found in the gattc cache with the given service.
 * @param[in]       offset: Offset of the characteristic position to get.
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_gatt_status_t sl_esp_ble_gattc_get_all_char(esp_gatt_if_t gattc_if,
                                        uint16_t conn_id,
                                        uint16_t start_handle,
                                        uint16_t end_handle,
                                        esp_gattc_char_elem_t *result,
                                        uint16_t *count,
                                        uint16_t offset);
/**
 * @brief           Find all the descriptor with the given characteristic in the gattc cache
 *                  Note: It just get descriptor from local cache, won't get from remote devices.
 *
 * @param[in]       gattc_if: Gatt client access interface.
 * @param[in]       conn_id: connection ID which identify the server.
 * @param[in]       char_handle: the given characteristic handle
 * @param[out]      result: The pointer to the descriptor in the characteristic.
 * @param[inout]    count: input the number of descriptor want to find,
 *                         it will output the number of descriptor has been found in the gattc cache with the given characteristic.
 * @param[in]       offset: Offset of the descriptor position to get.
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_gatt_status_t sl_esp_ble_gattc_get_all_descr(esp_gatt_if_t gattc_if,
                                        uint16_t conn_id,
                                        uint16_t char_handle,
                                        esp_gattc_descr_elem_t *result,
                                        uint16_t *count, 
                                        uint16_t offset);
/**
 * @brief           This function is called to register for notification of a service.
 *
 * @param[in]       gattc_if: Gatt client access interface.
 * @param[in]       server_bda : target GATT server.
 * @param[in]       handle : GATT characteristic handle.
 *
 * @return
 *                  - ESP_OK: registration succeeds
 *                  - other: failed
 *
 */
esp_err_t sl_esp_ble_gattc_register_for_notify(esp_gatt_if_t gattc_if, esp_bd_addr_t server_bda, uint16_t handle);


/**
 * @brief           This function is called to write characteristic descriptor value.
 *
 * @param[in]       gattc_if: Gatt client access interface.
 * @param[in]       conn_id : connection ID
 * @param[in]       handle : descriptor hadle to write.
 * @param[in]       value_len: length of the value to be written.
 * @param[in]       value : the value to be written.
 * @param[in]       write_type : the type of attribute write operation.
 * @param[in]       auth_req : authentication request.
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_err_t sl_esp_ble_gattc_write_char_descr (esp_gatt_if_t gattc_if,
                                          uint16_t conn_id, uint16_t handle,
                                          uint16_t value_len,
                                          uint8_t *value,
                                          esp_gatt_write_type_t write_type,
                                          esp_gatt_auth_req_t auth_req);

/**
 * @brief           This function is called to write characteristic value.
 *
 * @param[in]       gattc_if: Gatt client access interface.
 * @param[in]       conn_id : connection ID.
 * @param[in]       handle : characteristic handle to write.
 * @param[in]       value_len: length of the value to be written.
 * @param[in]       value : the value to be written.
 * @param[in]       write_type : the type of attribute write operation.
 * @param[in]       auth_req : authentication request.
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_err_t sl_esp_ble_gattc_write_char(esp_gatt_if_t gattc_if,
                                    uint16_t conn_id, 
                                    uint16_t handle,
                                    uint16_t value_len,
                                    uint8_t *value,
                                    esp_gatt_write_type_t write_type,
                                    esp_gatt_auth_req_t auth_req);

/**
 * @brief           This function is called to read a service's characteristics of
 *                  the given characteristic handle
 *
 * @param[in]       gattc_if: Gatt client access interface.
 * @param[in]       conn_id : connection ID.
 * @param[in]       handle : characteritic handle to read.
 * @param[in]       auth_req : authenticate request type
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_err_t sl_esp_ble_gattc_read_char(esp_gatt_if_t gattc_if, uint16_t conn_id, uint16_t handle, esp_gatt_auth_req_t auth_req);

/**
 * @brief           Configure the MTU size in the GATT channel. This can be done
 *                  only once per connection. Before using, use esp_ble_gatt_set_local_mtu()
 *                  to configure the local MTU size.
 *
 *
 * @param[in]       gattc_if: Gatt client access interface.
 * @param[in]       conn_id: connection ID.
 *
 * @return
 *                  - ESP_OK: success
 *                  - other: failed
 *
 */
esp_err_t sl_ble_gattc_send_mtu_req(esp_gatt_if_t gattc_if, uint16_t conn_id);

/*
 * @brief		gattc event处理函数接口，调用注册的事件处理函数处理事件
 *
 * @param 		[in],cmd,gattc层命令码
 * @param		[in],buf,gattc数据指针
 * @param       [in],len,gattc数据长度
 *
 * @retval		0/1
*/
uint8_t sl_cmd_ble_gattc_event(uint8_t cmd, uint8_t *buf, uint16_t len);

/*
 * @brief		gattc层数据解析函数，用于处理gap命令的回复
 *
 * @param 		[in],cmd,gattc层命令码
 * @param		[in],buf,gattc数据指针
 * @param       [in],len,gattc数据长度
 *
 * @retval		目前无意义
*/
uint8_t sl_cmd_ble_gattc_prase(uint8_t cmd, uint8_t *buf, uint16_t len);

#endif

