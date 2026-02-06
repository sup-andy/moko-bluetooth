#include <stdlib.h>
#include "dbg.h"
#include "system_time.h"
#include "sl_ble_gatts_cmd.h"
#include "sl_cmd.h"
#include "system_port.h"



#define GATTS_WAIT_MS       1000




typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_reg_app_ret_t;

static gatts_reg_app_ret_t gatts_reg_app_ret;


SL_GATTS_EVENT_CALLBACK sl_gatts_event_cb = NULL;

void sl_gatts_event_reg_cb(SL_GATTS_EVENT_CALLBACK sys_cb)
{
    sl_gatts_event_cb = sys_cb;
}


/**
  * @brief  sl_ble_gatts_app_register 的回复
  */
static void sl_ble_gatts_app_register_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    gatts_reg_app_ret.flag = 0xff;
    } else {
        gatts_reg_app_ret.ret = *(esp_err_t *)buf;
        gatts_reg_app_ret.flag = 1;
    }

}

esp_err_t sl_ble_gatts_app_register(uint16_t appid)
{
    uint32_t t_ms;
    uint8_t sta;

    gatts_reg_app_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_REG_APP, (uint8_t *)&appid, sizeof(appid));

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
    while((!sta) && (!gatts_reg_app_ret.flag)) {
        sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_REG_APP);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_app_register timeout");
        return ESP_ERR_TIMEOUT;
    }


    if (gatts_reg_app_ret.ret) {
        LOG(DLOG_ERR,"gatts_reg_app_ret.ret = %x \n", gatts_reg_app_ret.ret);
    }

    return gatts_reg_app_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_close_ret_t;

static gatts_close_ret_t gatts_close_ret;

/**
  * @brief  sl_esp_ble_gatts_close 的回复
  */
static void sl_ble_gatts_close_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gatts_close_ret.flag = 0xff;
    } else {
        gatts_close_ret.ret = *(esp_err_t *)buf;
        gatts_close_ret.flag = 1;
    }

}

esp_err_t sl_ble_gatts_close(esp_gatt_if_t gatts_if, uint16_t conn_id)
{
    uint8_t buff[4];
    uint8_t len = 0;
    uint32_t t_ms;
    uint8_t sta;

    gatts_close_ret.flag = 0;

    *(esp_gatt_if_t *)&buff[len] = gatts_if;
    len += sizeof(esp_gatt_if_t);
    *(uint16_t *)&buff[len] = conn_id;
    len += sizeof(uint16_t);
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_CLOSE, buff, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
    while((!sta) && (!gatts_close_ret.flag)) {
        sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_CLOSE);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_close timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gatts_close_ret.ret) {
        LOG(DLOG_ERR,"gatts_close_ret.ret = %x \n", gatts_close_ret.ret);
    }

    return gatts_close_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_create_service_ret_t;

static gatts_create_service_ret_t gatts_create_service_ret;

/**
  * @brief  sl_ble_gatts_create_service 的回复
  */
static void sl_ble_gatts_create_service_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
   //     gatts_create_service_ret.flag = 0xff;
    } else {
        gatts_create_service_ret.ret = *(esp_err_t *)buf;
        gatts_create_service_ret.flag = 1;
    }

}


esp_err_t sl_ble_gatts_create_service(esp_gatt_if_t gatts_if,
                                    esp_gatt_srvc_id_t *service_id,
                                    uint16_t num_handle)
{
    sl_ble_gatts_create_service_t param;
    uint16_t len = sizeof(sl_ble_gatts_create_service_t);
    uint8_t *buf = (uint8_t *)&param;
    uint32_t t_ms;
    uint8_t sta;

    if (NULL == service_id) {
        return ESP_ERR_INVALID_ARG;
    }

    param.gatts_if = gatts_if;
    memcpy(&param.service_id, service_id, sizeof(esp_gatt_srvc_id_t));
    param.num_handle = num_handle;

    gatts_create_service_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_CREATE_SERVICE, (uint8_t *)buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, 2 * GATTS_WAIT_MS);
    while((!sta) && (!gatts_create_service_ret.flag)) {
        sta = timepassed_ms(t_ms, 2 * GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_CREATE_SERVICE);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_create_service timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gatts_create_service_ret.ret) {
        LOG(DLOG_ERR,"gatts_create_service_ret.ret = %x \n", gatts_create_service_ret.ret);
    }

    return gatts_create_service_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_create_attr_tab_ret_t;

static gatts_create_attr_tab_ret_t gatts_create_attr_tab_ret;

/**
  * @brief  sl_ble_gatts_create_service 的回复
  */
static void sl_ble_gatts_create_attr_tab_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gatts_create_attr_tab_ret.flag = 0xff;
    } else {
        gatts_create_attr_tab_ret.ret = *(esp_err_t *)buf;
        gatts_create_attr_tab_ret.flag = 1;
    }

}

esp_err_t sl_ble_gatts_create_attr_tab(const esp_gatts_attr_db_t *gatts_attr_db,
                                        esp_gatt_if_t gatts_if,
                                        uint16_t max_nb_attr,
                                        uint8_t srvc_inst_id)
{
    uint8_t *buf;
    uint16_t len;
    uint16_t i;
    uint16_t j;
    uint32_t t_ms;
    uint8_t sta;

    if ((NULL == gatts_attr_db) || (0 == max_nb_attr)) {
        return ESP_ERR_INVALID_ARG;
    }

    /* 计算所需要申请的内存 */
    len = sizeof(gatts_if) + sizeof(max_nb_attr) + sizeof(srvc_inst_id) + (sizeof(esp_gatts_attr_db_t) * max_nb_attr);
    for (i = 0; i < max_nb_attr; i++) {
        len += gatts_attr_db[i].att_desc.uuid_length;
        len += gatts_attr_db[i].att_desc.length;
    }
    LOG(DLOG_ERR,"len = %d \n", len);

    buf = (uint8_t *)malloc(len);
    if (NULL == buf) {
        LOG(DLOG_ERR,"malloc error \n");
        return ESP_ERR_NO_MEM;
    }

    j = 0;
    *(esp_gatt_if_t *)&buf[j] = gatts_if;
    j += sizeof(esp_gatt_if_t);
    *(uint16_t *)&buf[j] = max_nb_attr;
    j += sizeof(uint16_t);
    buf[j] = srvc_inst_id;
    j += 1;
    for (i = 0; i < max_nb_attr; i++) {
        memcpy(&buf[j], &gatts_attr_db[i], sizeof(esp_gatts_attr_db_t));
        j += sizeof(esp_gatts_attr_db_t);
    }

    for (i = 0; i < max_nb_attr; i++) {
        if (gatts_attr_db[i].att_desc.uuid_length) {
            memcpy(&buf[j], gatts_attr_db[i].att_desc.uuid_p, gatts_attr_db[i].att_desc.uuid_length);
            j += gatts_attr_db[i].att_desc.uuid_length;
        }
        if (gatts_attr_db[i].att_desc.length) {
            memcpy(&buf[j], gatts_attr_db[i].att_desc.value, gatts_attr_db[i].att_desc.length);
            j += gatts_attr_db[i].att_desc.length;
        }
    }

    gatts_create_attr_tab_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_CREATE_ATTR_TAB, (uint8_t *)buf, len);
    safe_free(buf);
    buf = NULL;

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
    while((!sta) && (!gatts_create_attr_tab_ret.flag)) {
        sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_CREATE_ATTR_TAB);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_create_attr_tab timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gatts_create_attr_tab_ret.ret) {
        LOG(DLOG_ERR,"gatts_create_attr_tab_ret.ret = %x \n", gatts_create_attr_tab_ret.ret);
    }

    return gatts_create_attr_tab_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_add_include_service_ret_t;

static gatts_add_include_service_ret_t gatts_add_include_service_ret;

/**
  * @brief  sl_ble_gatts_add_include_service 的回复
  */
static void sl_ble_gatts_add_include_service_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gatts_add_include_service_ret.flag = 0xff;
    } else {
        gatts_add_include_service_ret.ret = *(esp_err_t *)buf;
        gatts_add_include_service_ret.flag = 1;
    }

}

esp_err_t sl_ble_gatts_add_include_service(uint16_t service_handle, uint16_t included_service_handle)
{
    sl_ble_gatts_add_include_service_t param;
    uint16_t len = sizeof(sl_ble_gatts_add_include_service_t);
    uint8_t *buf = (uint8_t *)&param;
    uint32_t t_ms;
    uint8_t sta;

    param.service_handle = service_handle;
    param.include_service_handle = included_service_handle;

    gatts_add_include_service_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_ADD_INCLUDE_SERVICE, (uint8_t *)buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
    while((!sta) && (!gatts_add_include_service_ret.flag)) {
        sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_ADD_INCLUDE_SERVICE);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_add_include_service timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gatts_add_include_service_ret.ret) {
        LOG(DLOG_ERR,"gatts_add_include_service_ret.ret = %x \n", gatts_add_include_service_ret.ret);
    }

    return gatts_add_include_service_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_add_char_ret_t;

static gatts_add_char_ret_t gatts_add_char_ret;

/**
  * @brief  sl_ble_gatts_add_char 的回复
  */
static void sl_ble_gatts_add_char_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    gatts_add_char_ret.flag = 0xff;
    } else {
        gatts_add_char_ret.ret = *(esp_err_t *)buf;
        gatts_add_char_ret.flag = 1;
    }

}


esp_err_t sl_ble_gatts_add_char(uint16_t service_handle,
                                esp_bt_uuid_t *char_uuid,
                                esp_gatt_perm_t perm,
                                esp_gatt_char_prop_t property,
                                esp_attr_value_t *char_val,
                                esp_attr_control_t *control)
{
    sl_ble_gatts_add_char_t param;
    uint16_t len;
    uint8_t *buf;
    uint32_t t_ms;
    uint8_t sta;

    /* char_uuid 不能为NULL，char_val 和 control 可以为NULL */
    if (NULL == char_uuid) {
        return ESP_ERR_INVALID_ARG;
    }

    param.service_handle = service_handle;
    memcpy(&param.char_uuid, char_uuid, sizeof(esp_bt_uuid_t));
    param.perm = perm;
    param.property = property;
    if (NULL == char_val) {
        param.char_val_null_flag = 1;
    } else {
        param.char_val_null_flag = 0;
        memcpy(&param.char_val, char_val, sizeof(esp_attr_value_t));
    }
    if (NULL == control) {
        param.control_null_flag = 1;
    } else {
        param.control_null_flag = 0;
        memcpy(&param.control, control, sizeof(esp_attr_control_t));
    }

    buf = (uint8_t *)&param;
    len = sizeof(sl_ble_gatts_add_char_t);

    gatts_add_char_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_ADD_CHAR, buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
    while((!sta) && (!gatts_add_char_ret.flag)) {
        sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_ADD_CHAR);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_add_char timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gatts_add_char_ret.ret) {
        LOG(DLOG_ERR,"gatts_add_char_ret.ret = %x \n", gatts_add_char_ret.ret);
    }

    return gatts_add_char_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_add_char_descr_ret_t;

static gatts_add_char_descr_ret_t gatts_add_char_descr_ret;

/**
  * @brief  sl_ble_gatts_add_char_descr 的回复
  */
static void sl_ble_gatts_add_char_descr_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gatts_add_char_descr_ret.flag = 0xff;
    } else {
        gatts_add_char_descr_ret.ret = *(esp_err_t *)buf;
        gatts_add_char_descr_ret.flag = 1;
    }

}


esp_err_t sl_ble_gatts_add_char_descr(uint16_t service_handle,
                                    esp_bt_uuid_t *descr_uuid,
                                    esp_gatt_perm_t perm,
                                    esp_attr_value_t *char_descr_val,
                                    esp_attr_control_t *control)
{
    sl_ble_gatts_add_char_descr_t param;
    uint16_t len;
    uint8_t *buf;
    uint32_t t_ms;
    uint8_t sta;

    /* descr_uuid 不能为NULL，char_descr_val 和 control 可以为NULL */
    if (NULL == descr_uuid) {
        return ESP_ERR_INVALID_ARG;
    }

    param.service_handle = service_handle;
    memcpy(&param.descr_uuid, descr_uuid, sizeof(esp_bt_uuid_t));
    param.perm = perm;
    if (NULL == char_descr_val) {
        param.char_descr_val_null_flag = 1;
    } else {
        param.char_descr_val_null_flag = 0;
        memcpy(&param.char_descr_val, char_descr_val, sizeof(esp_attr_value_t));
    }
    if (NULL == control) {
        param.control_null_flag = 1;
    } else {
        param.control_null_flag = 0;
        memcpy(&param.control, control, sizeof(esp_attr_control_t));
    }

    buf = (uint8_t *)&param;
    len = sizeof(sl_ble_gatts_add_char_descr_t);
    gatts_add_char_descr_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_ADD_CHAR_DESCR, (uint8_t *)buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
    while((!sta) && (!gatts_add_char_descr_ret.flag)) {
        sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_ADD_CHAR_DESCR);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_add_char_descr timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gatts_add_char_descr_ret.ret) {
        LOG(DLOG_ERR,"gatts_add_char_descr_ret.ret = %x \n", gatts_add_char_descr_ret.ret);
    }

    return gatts_add_char_descr_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_start_service_ret_t;

static gatts_start_service_ret_t gatts_start_service_ret;

/**
  * @brief  sl_ble_gatts_start_service 的回复
  */
static void sl_ble_gatts_start_service_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gatts_start_service_ret.flag = 0xff;
    } else {
        gatts_start_service_ret.ret = *(esp_err_t *)buf;
        gatts_start_service_ret.flag = 1;
    }

}

esp_err_t sl_ble_gatts_start_service(uint16_t service_handle)
{
    uint32_t t_ms;
    uint8_t sta;

    gatts_start_service_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_START_SERVICE, (uint8_t *)&service_handle, sizeof(service_handle));

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
    while((!sta) && (!gatts_start_service_ret.flag)) {
        sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_START_SERVICE);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_start_service timeout");
        return ESP_ERR_TIMEOUT;
    }


    if (gatts_start_service_ret.ret) {
        LOG(DLOG_ERR,"gatts_start_service_ret.ret = %x \n", gatts_start_service_ret.ret);
    }

    return gatts_start_service_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_stop_service_ret_t;

static gatts_stop_service_ret_t gatts_stop_service_ret;

/**
  * @brief  sl_ble_gatts_stop_service 的回复
  */
static void sl_ble_gatts_stop_service_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
   //     gatts_stop_service_ret.flag = 0xff;
    } else {
        gatts_stop_service_ret.ret = *(esp_err_t *)buf;
        gatts_stop_service_ret.flag = 1;
    }

}

esp_err_t sl_ble_gatts_stop_service(uint16_t service_handle)
{
    uint32_t t_ms;
    uint8_t sta;

    gatts_stop_service_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_STOP_SERVICE, (uint8_t *)&service_handle, sizeof(service_handle));

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
    while((!sta) && (!gatts_stop_service_ret.flag)) {
        sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_STOP_SERVICE);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_stop_service timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gatts_stop_service_ret.ret) {
        LOG(DLOG_ERR,"gatts_stop_service_ret.ret = %x \n", gatts_stop_service_ret.ret);
    }

    return gatts_stop_service_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_send_indicate_ret_t;

static gatts_send_indicate_ret_t gatts_send_indicate_ret;

/**
  * @brief  sl_ble_gatts_send_indicate 的回复
  */
static void sl_ble_gatts_send_indicate_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
      //  gatts_send_indicate_ret.flag = 0xff;
    } else {
        gatts_send_indicate_ret.ret = *(esp_err_t *)buf;
        gatts_send_indicate_ret.flag = 1;
    }

}


esp_err_t sl_ble_gatts_send_indicate(esp_gatt_if_t gatts_if,
                                    uint16_t conn_id,
                                    uint16_t attr_handle,
                                    uint16_t value_len,
                                    uint8_t *value,
                                    bool need_confirm)
{
    uint8_t *buf;
    uint16_t len;
    uint16_t i = 0;
    sl_ble_gatts_send_indicate_t *p_param;
    uint32_t t_ms;
    uint8_t sta;

    if (NULL == value) {
        return ESP_ERR_INVALID_ARG;
    }

    len = sizeof(sl_ble_gatts_send_indicate_t) + value_len;
    buf = (uint8_t *)malloc(len);
    if (NULL == buf) {
        return ESP_ERR_NO_MEM;
    }

    p_param = (sl_ble_gatts_send_indicate_t *)&buf[i];
    i += sizeof(sl_ble_gatts_send_indicate_t);
    p_param->gatts_if = gatts_if;
    p_param->conn_id = conn_id;
    p_param->attr_handle = attr_handle;
    p_param->value_len = value_len;
    p_param->need_confirm = need_confirm;
    memcpy(&buf[i], value, value_len);

    gatts_send_indicate_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_SEND_INDICATE, (uint8_t *)buf, len);
    safe_free(buf);
    buf = NULL;

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
    while((!sta) && (!gatts_send_indicate_ret.flag)) {
        sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_SEND_INDICATE);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_send_indicate timeout");
        return ESP_ERR_TIMEOUT;
    }


    if (gatts_send_indicate_ret.ret) {
        LOG(DLOG_ERR,"gatts_send_indicate_ret.ret = %x \n", gatts_send_indicate_ret.ret);
    }

    return gatts_send_indicate_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_set_attr_value_ret_t;

static gatts_set_attr_value_ret_t gatts_set_attr_value_ret;

/**
  * @brief  sl_ble_gatts_set_attr_value 的回复
  */
static void sl_ble_gatts_set_attr_value_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    gatts_set_attr_value_ret.flag = 0xff;
    } else {
        gatts_set_attr_value_ret.ret = *(esp_err_t *)buf;
        gatts_set_attr_value_ret.flag = 1;
    }

}

esp_err_t sl_ble_gatts_set_attr_value(uint16_t attr_handle,
                                    uint16_t length,
                                    const uint8_t *value)
{
    uint8_t *buf;
    uint16_t len;
    uint16_t i = 0;
  //  sl_ble_gatts_set_attr_value_t *p_param;
    uint32_t t_ms;
    uint8_t sta;

    if (NULL == value) {
        return ESP_ERR_INVALID_ARG;
    }

    len = sizeof(sl_ble_gatts_set_attr_value_t) + length;
    buf = (uint8_t *)malloc(len);
    if (NULL == buf) {
        return ESP_ERR_NO_MEM;
    }
   // p_param = (sl_ble_gatts_set_attr_value_t *)&buf[i];
    i += sizeof(sl_ble_gatts_set_attr_value_t);
    memcpy(&buf[i], value, length);

    gatts_set_attr_value_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_SET_ATTR_VALUE, (uint8_t *)buf, len);
    safe_free(buf);
    buf = NULL;

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
    while((!sta) && (!gatts_set_attr_value_ret.flag)) {
        sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_SET_ATTR_VALUE);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_set_attr_value timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gatts_set_attr_value_ret.ret) {
        LOG(DLOG_ERR,"gatts_set_attr_value_ret.ret = %x \n", gatts_set_attr_value_ret.ret);
    }

    return gatts_set_attr_value_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gatts_send_response_ret_t;

static gatts_send_response_ret_t gatts_send_response_ret;

/**
  * @brief  sl_ble_gatts_send_response 的回复
  */
static void sl_ble_gatts_send_response_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gatts_send_response_ret.flag = 0xff;
    } else {
        gatts_send_response_ret.ret = *(esp_err_t *)buf;
        gatts_send_response_ret.flag = 1;
    }

}

esp_err_t sl_ble_gatts_send_response(esp_gatt_if_t gatts_if, uint16_t conn_id, uint32_t trans_id,
                                      esp_gatt_status_t status, esp_gatt_rsp_t *rsp)
{
    uint8_t *buf;
    uint16_t len;
    uint16_t i = 0;
    sl_ble_gatts_send_response_t *p_param;
    uint32_t t_ms;
    uint8_t sta;

    len = sizeof(sl_ble_gatts_send_response_t) + sizeof(esp_gatt_rsp_t);
    buf = (uint8_t *)malloc(len);
    if (NULL == buf) {
        return ESP_ERR_NO_MEM;
    }
    p_param = (sl_ble_gatts_send_response_t *)&buf[i];
    p_param->gatts_if = gatts_if;
    p_param->conn_id = conn_id;
    p_param->trans_id = trans_id;
    p_param->status = status;
    if (rsp) {
        p_param->rsp_null_flag = 0; /* 标记不是 NULL */
        i += sizeof(sl_ble_gatts_send_response_t);
        memcpy(&buf[i], rsp, sizeof(esp_gatt_rsp_t));
    } else {
        p_param->rsp_null_flag = 1; /* 标记是 NULL */
    }

    gatts_send_response_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_SEND_RESPONSE, (uint8_t *)buf, len);
    safe_free(buf);
    buf = NULL;

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
    while((!sta) && (!gatts_send_response_ret.flag)) {
        sta = timepassed_ms(t_ms, GATTS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTS_CTRL, SL_BLE_GATTS_SEND_RESPONSE);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatts_send_response timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gatts_send_response_ret.ret) {
        LOG(DLOG_ERR,"gatts_send_response_ret.ret = %x \n", gatts_send_response_ret.ret);
    }

    return gatts_send_response_ret.ret;
}

uint16_t service_handle;        /*!< Service attribute handle */


uint8_t sl_cmd_ble_gatts_event(uint8_t cmd, uint8_t *buf, uint16_t len)
{
    if ((NULL == buf) || (0 == len)) {
        return 1;
    }

    esp_gatt_if_t gatts_if = *(esp_gatt_if_t *)buf;
    uint16_t index = sizeof(esp_gatt_if_t);
    esp_ble_gatts_cb_param_t *param = (esp_ble_gatts_cb_param_t *)&buf[index];

    switch (cmd) {
        case ESP_GATTS_WRITE_EVT:
            index += sizeof(param->write);
            param->write.value = &buf[index];
            break;

        case ESP_GATTS_CREAT_ATTR_TAB_EVT: {
            index += sizeof(param->add_attr_tab);
            param->add_attr_tab.handles = (uint16_t *)&buf[index];
            break;
        }

        default:
            break;
    }

    if (sl_gatts_event_cb) {
        sl_gatts_event_cb(cmd, gatts_if, param);
    }

    return 0;
}


uint8_t sl_cmd_ble_gatts_prase(uint8_t cmd, uint8_t *buf, uint16_t len)
{
    switch(cmd) {
        case SL_BLE_GATTS_REG_APP: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_REG_APP \n");
            sl_ble_gatts_app_register_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_CLOSE: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_CLOSE \n");
            sl_ble_gatts_close_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_CREATE_SERVICE: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_CREATE_SERVICE \n");
            sl_ble_gatts_create_service_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_CREATE_ATTR_TAB: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_CREATE_ATTR_TAB \n");
            sl_ble_gatts_create_attr_tab_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_ADD_INCLUDE_SERVICE: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_ADD_INCLUDE_SERVICE \n");
            sl_ble_gatts_add_include_service_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_ADD_CHAR: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_ADD_CHAR \n");
            sl_ble_gatts_add_char_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_ADD_CHAR_DESCR: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_ADD_CHAR_DESCR \n");
            sl_ble_gatts_add_char_descr_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_START_SERVICE: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_START_SERVICE \n");
            sl_ble_gatts_start_service_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_STOP_SERVICE: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_STOP_SERVICE \n");
            sl_ble_gatts_stop_service_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_SEND_INDICATE: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_SEND_INDICATE \n");
            sl_ble_gatts_send_indicate_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_SET_ATTR_VALUE: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_SET_ATTR_VALUE \n");
            sl_ble_gatts_set_attr_value_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_GET_ATTR_VALUE: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_GET_ATTR_VALUE \n");
         //   sl_ble_gatts_get_attr_value_deal(buf, len);
            break;
        }

        case SL_BLE_GATTS_SEND_RESPONSE: {
            LOG(DLOG_ERR,"SL_BLE_GATTS_SEND_RESPONSE \n");
            sl_ble_gatts_send_response_deal(buf, len);
            break;
        }

        default:
            break;
    }
	return 0;
}

