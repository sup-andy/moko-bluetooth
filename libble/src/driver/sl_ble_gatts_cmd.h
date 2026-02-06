#ifndef __SL__BLE__GATTS__CMD__H__
#define __SL__BLE__GATTS__CMD__H__

#include <stdio.h>
#include <stdint.h>
#include "esp_struct.h"


#define MAX_SL_BLE_GATTS_PROFILE    4
#define GATTS_APP_ID_0              0
#define GATTS_APP_ID_1              1
#define GATTS_APP_ID_2              2
#define GATTS_APP_ID_3              3


typedef enum {
        SL_BLE_GATTS_REG_APP = 0,
        SL_BLE_GATTS_CLOSE,
        SL_BLE_GATTS_CREATE_SERVICE,
        SL_BLE_GATTS_CREATE_ATTR_TAB,
        SL_BLE_GATTS_ADD_INCLUDE_SERVICE,
        SL_BLE_GATTS_ADD_CHAR,
        SL_BLE_GATTS_ADD_CHAR_DESCR,
        SL_BLE_GATTS_START_SERVICE,
        SL_BLE_GATTS_STOP_SERVICE,
        SL_BLE_GATTS_SEND_INDICATE,
        SL_BLE_GATTS_SET_ATTR_VALUE,
        SL_BLE_GATTS_GET_ATTR_VALUE,
        SL_BLE_GATTS_SEND_RESPONSE,

} sl_ble_gatts_ctrl_list_t;


typedef void (*SL_GATTS_EVENT_CALLBACK)(esp_gatts_cb_event_t /*event*/, esp_gatt_if_t /*gatts_if*/, esp_ble_gatts_cb_param_t * /*param*/);


struct gatts_profile_tab {
    uint16_t gatts_if;
    uint16_t app_id;
    uint16_t conn_id;
};


typedef struct {
    esp_gatt_if_t gatts_if;
    esp_gatt_srvc_id_t service_id;
    uint16_t num_handle;
} sl_ble_gatts_create_service_t;


typedef struct {
    esp_gatt_if_t gatts_if;
    uint8_t max_nb_attr;
    uint8_t srvc_inst_id;
    esp_gatts_attr_db_t *gatts_attr_db; //数据跟在后面
} sl_ble_gatts_create_attr_tab_t;


typedef struct {
    uint16_t service_handle;
    uint16_t include_service_handle;
} sl_ble_gatts_add_include_service_t;


typedef struct {
    uint16_t service_handle;
    esp_bt_uuid_t  char_uuid;
    esp_gatt_perm_t perm;
    esp_gatt_char_prop_t property;
    uint8_t char_val_null_flag;
    esp_attr_value_t char_val;
    uint8_t control_null_flag;
    esp_attr_control_t control;
} sl_ble_gatts_add_char_t;


typedef struct {
    uint16_t service_handle;
    esp_bt_uuid_t  descr_uuid;
    esp_gatt_perm_t perm;
    uint8_t char_descr_val_null_flag;
    esp_attr_value_t char_descr_val;
    uint8_t control_null_flag;
    esp_attr_control_t control;
} sl_ble_gatts_add_char_descr_t;


typedef struct {
    esp_gatt_if_t gatts_if;
    uint16_t conn_id;
    uint16_t attr_handle;
    bool need_confirm;
    uint16_t value_len;
    uint8_t *value; //数据将跟在后面
} sl_ble_gatts_send_indicate_t;


typedef struct {
    uint16_t attr_handle;
    uint16_t length;
    uint8_t *value; //数据将跟在后面
} sl_ble_gatts_set_attr_value_t;

typedef struct {
    esp_gatt_if_t gatts_if;
    uint16_t conn_id;
    uint32_t trans_id;
    esp_gatt_status_t status;
    uint8_t rsp_null_flag;
} sl_ble_gatts_send_response_t;

/*
 * @brief		gatts层事件处理函数注册
 *
 * @param 		[in],sys_cb,事件处理函数指针
 *
*/
void sl_gatts_event_reg_cb(SL_GATTS_EVENT_CALLBACK sys_cb);

/**
 * @brief           This function is called to register application identifier
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_app_register(uint16_t appid);

/**
 * @brief           Close a connection  a remote device.
 *
 * @param[in]       gatts_if: GATT server access interface
 * @param[in]       conn_id: connection ID to be closed.
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_close(esp_gatt_if_t gatts_if, uint16_t conn_id);

/**
 * @brief           Create a service. When service creation is done, a callback
 *                  event ESP_GATTS_CREATE_EVT is called to report status
 *                  and service ID to the profile. The service ID obtained in
 *                  the callback function needs to be used when adding included
 *                  service and characteristics/descriptors into the service.
 *
 * @param[in]       gatts_if: GATT server access interface
 * @param[in]       service_id: service ID.
 * @param[in]       num_handle: number of handle requested for this service.
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_create_service(esp_gatt_if_t gatts_if,
                                    esp_gatt_srvc_id_t *service_id,
                                    uint16_t num_handle);

/**
 * @brief               Create a service attribute tab.
 * @param[in]       gatts_attr_db: the pointer to the service attr tab
 * @param[in]       gatts_if: GATT server access interface
 * @param[in]       max_nb_attr: the number of attribute to be added to the service database.
 * @param[in]       srvc_inst_id: the instance id of the service
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_create_attr_tab(const esp_gatts_attr_db_t *gatts_attr_db,
                                        esp_gatt_if_t gatts_if,
                                        uint16_t max_nb_attr,
                                        uint8_t srvc_inst_id);

/**
 * @brief           This function is called to add an included service. This function have to be called between
 *                  'esp_ble_gatts_create_service' and 'esp_ble_gatts_add_char'.  After included
 *                  service is included, a callback event ESP_GATTS_ADD_INCL_SRVC_EVT
 *                  is reported the included service ID.
 *
 * @param[in]       service_handle: service handle to which this included service is to
 *                  be added.
 * @param[in]       included_service_handle: the service ID to be included.
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_add_include_service(uint16_t service_handle, uint16_t included_service_handle);

/**
 * @brief           This function is called to add a characteristic into a service.
 *
 * @param[in]       service_handle: service handle to which this included service is to
 *                  be added.
 * @param[in]       char_uuid : Characteristic UUID.
 * @param[in]       perm      : Characteristic value declaration attribute permission.
 * @param[in]       property  : Characteristic Properties
 * @param[in]       char_val    : Characteristic value
 * @param[in]       control : attribute response control byte
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_add_char(uint16_t service_handle,
                                esp_bt_uuid_t *char_uuid,
                                esp_gatt_perm_t perm,
                                esp_gatt_char_prop_t property,
                                esp_attr_value_t *char_val,
                                esp_attr_control_t *control);

/**
 * @brief           This function is called to add characteristic descriptor. When
 *                  it's done, a callback event ESP_GATTS_ADD_DESCR_EVT is called
 *                  to report the status and an ID number for this descriptor.
 *
 * @param[in]       service_handle: service handle to which this characteristic descriptor is to
 *                              be added.
 * @param[in]       perm: descriptor access permission.
 * @param[in]       descr_uuid: descriptor UUID.
 * @param[in]       char_descr_val  : Characteristic descriptor value
 * @param[in]       control : attribute response control byte
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_add_char_descr(uint16_t service_handle,
                                    esp_bt_uuid_t *descr_uuid,
                                    esp_gatt_perm_t perm,
                                    esp_attr_value_t *char_descr_val,
                                    esp_attr_control_t *control);

/**
 * @brief           This function is called to start a service.
 *
 * @param[in]       service_handle: the service handle to be started.
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_start_service(uint16_t service_handle);

/**
 * @brief           This function is called to stop a service.
 *
 * @param[in]       service_handle - service to be topped.
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_stop_service(uint16_t service_handle);

/**
 * @brief           Send indicate or notify to GATT client.
 *                  Set param need_confirm as false will send notification, otherwise indication.
 *
 * @param[in]       gatts_if: GATT server access interface
 * @param[in]       conn_id - connection id to indicate.
 * @param[in]       attr_handle - attribute handle to indicate.
 * @param[in]       value_len - indicate value length.
 * @param[in]       value: value to indicate.
 * @param[in]       need_confirm - Whether a confirmation is required.
 *                  false sends a GATT notification, true sends a GATT indication.
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_send_indicate(esp_gatt_if_t gatts_if,
                                    uint16_t conn_id,
                                    uint16_t attr_handle,
                                    uint16_t value_len,
                                    uint8_t *value,
                                    bool need_confirm);

/**
 * @brief           This function is called to set the attribute value by the application
 *
 * @param[in]       attr_handle: the attribute handle which to be set
 * @param[in]       length: the value length
 * @param[in]       value: the pointer to the attribute value
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_set_attr_value(uint16_t attr_handle,
                                    uint16_t length,
                                    const uint8_t *value);

/**
 * @brief           This function is called to send a response to a request.
 *
 * @param[in]       gatts_if: GATT server access interface
 * @param[in]       conn_id - connection identifier.
 * @param[in]       trans_id - transfer id
 * @param[in]       status - response status
 * @param[in]       rsp - response data.
 *
 * @return
 *                  - ESP_OK : success
 *                  - other  : failed
 *
 */
esp_err_t sl_ble_gatts_send_response(esp_gatt_if_t gatts_if, uint16_t conn_id, uint32_t trans_id,
                                      esp_gatt_status_t status, esp_gatt_rsp_t *rsp);

/*
 * @brief		gatts event处理函数接口，调用注册的事件处理函数处理事件
 *
 * @param 		[in],cmd,gatts层命令码
 * @param		[in],buf,gatts数据指针
 * @param       [in],len,gatts数据长度
 *
 * @retval		0/1
*/
uint8_t sl_cmd_ble_gatts_event(uint8_t cmd, uint8_t *buf, uint16_t len);

/*
 * @brief		gatts层数据解析函数，用于处理gap命令的回复
 *
 * @param 		[in],cmd,gatts层命令码
 * @param		[in],buf,gatts数据指针
 * @param       [in],len,gatts数据长度
 *
 * @retval		目前无意义
*/
uint8_t sl_cmd_ble_gatts_prase(uint8_t cmd, uint8_t *buf, uint16_t len);

#endif  /* __SL__BLE__GATTS__CMD__H__ */

