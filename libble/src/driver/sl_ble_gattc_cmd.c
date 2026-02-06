#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "dbg.h"
#include "sl_cmd.h"
#include "system_time.h"
#include "sl_ble_gattc_cmd.h"
#include "sl_ble_gap_cmd.h"
#include "system_port.h"



#define GATTC_WAIT_MS               1000





SL_GATTC_EVENT_CALLBACK sl_gattc_event_cb = NULL;

void sl_gattc_event_reg_cb(SL_GATTC_EVENT_CALLBACK sys_cb)
{
    sl_gattc_event_cb = sys_cb;
}



/**
  * @brief  串口发送gattc控制消息
  * @param  null
  * @retval null
  */
static void sl_ble_gattc_ctrl_send(uint8_t event, uint8_t *buf, uint16_t len)
{
    sl_cmd_tx(SL_FUNC_BLE_GATTC_CTRL, event, buf, len);
}


typedef union {
    struct gattc_app_reg_ret_t {
        uint8_t flag;
        esp_err_t ret;
    }app_reg;

    struct gattc_connect_ret_t {
        uint8_t flag;
        esp_err_t ret;
    }connect;

    struct gattc_close_ret_t {
        uint8_t flag;
        esp_err_t ret;
    }close;

    struct gattc_get_attr_count_ret_t {
        uint8_t flag;
        esp_gatt_status_t ret;
        uint16_t count;
    }get_attr_count;


    struct gattc_get_service_ret_t {
        uint8_t flag;
        esp_gatt_status_t ret;
        uint16_t count;
        uint16_t ret_count;
        esp_gattc_service_elem_t *p_service_array;
    }get_service;

    struct gattc_get_all_char_ret_t {
        uint8_t flag;
        esp_gatt_status_t ret;
        uint16_t count;
        uint16_t ret_count;
        esp_gattc_char_elem_t *p_char_array;
    }get_all_char;

    struct gattc_get_all_descr_ret_t {
        uint8_t flag;
        esp_gatt_status_t ret;
        uint16_t count;
        uint16_t ret_count;
        esp_gattc_descr_elem_t *p_descr_array;
    }get_all_descr;
	
    struct gattc_register_for_notify_ret_t {
        uint8_t flag;
        esp_err_t ret;
    }register_for_notify;

    struct gattc_write_char_descr_ret_t {
        uint8_t flag;
        esp_err_t ret;
    }write_char_descr;

    struct gattc_write_char_ret_t {
        uint8_t flag;
        esp_err_t ret;
    }write_char;

    struct gattc_read_char_ret_t {
        uint8_t flag;
        esp_err_t ret;
    }read_char;

    struct gattc_send_mtu_req_t {
        uint8_t flag;
        esp_err_t ret;
    }send_mtu_req;
} sl_gattc_ret_t;

static sl_gattc_ret_t sl_gattc;


/**
  * @brief  sl_esp_ble_gattc_app_register 的回复
  */
static void sl_esp_ble_gattc_app_register_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
   //     sl_gattc.app_reg.flag = 0xff;
    } else {
        sl_gattc.app_reg.ret = *((esp_err_t*)buf);
        sl_gattc.app_reg.flag = 1;
    }
}


esp_err_t sl_esp_ble_gattc_app_register(uint16_t app_id)
{
    uint8_t buff[4];
    uint16_t len = 0;
    uint32_t t_ms;
    uint8_t sta;

    if (app_id >= MX_BLE_GATTC_PROFILE_NUM) {
        return 1;
    }

    *(uint16_t *)&buff[len] = app_id;
    len += sizeof(uint16_t);

    sl_gattc.app_reg.flag = 0;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_APP_REG, buff, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.app_reg.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_APP_REG);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_esp_ble_gattc_app_register timeout");
        return ESP_ERR_TIMEOUT;
    }
	
    if (sl_gattc.app_reg.ret) {
        LOG(DLOG_ERR,"sl_gattc.app_reg.ret = %x \n", sl_gattc.app_reg.ret);
    }

    return sl_gattc.app_reg.ret;
}


/**
  * @brief  sl_esp_ble_gattc_connect 的回复
  */
static void sl_esp_ble_gattc_connect_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
      //  sl_gattc.connect.flag = 0xff;
    } else {
        sl_gattc.connect.ret = *((esp_err_t*)buf);
        sl_gattc.connect.flag = 1;
    }
}


esp_err_t sl_esp_ble_gattc_open(esp_gatt_if_t gattc_if, esp_bd_addr_t remote_bda, esp_ble_addr_type_t remote_addr_type, bool is_direct)
{
    sl_ble_conn_data_t param;
    uint8_t *buf = (uint8_t *)&param;
    uint16_t len = sizeof(sl_ble_conn_data_t);
    uint32_t t_ms;
    uint8_t sta;

    param.gattc_if = gattc_if;
    memcpy(param.remote_bda, remote_bda, sizeof(esp_bd_addr_t));
    param.remote_addr_type = remote_addr_type;
    param.is_direct = is_direct;

    sl_gattc.connect.flag = 0;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_CONNECT, buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.connect.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_CONNECT);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_esp_ble_gattc_open timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (sl_gattc.connect.ret) {
        LOG(DLOG_ERR,"sl_gattc.connect.ret = %x \n", sl_gattc.connect.ret);
    }
    return sl_gattc.connect.ret;
}


/**
  * @brief  sl_esp_ble_gattc_close 的回复
  */
static void sl_esp_ble_gattc_close_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    sl_gattc.close.flag = 0xff;
    } else {
        sl_gattc.close.ret = *(esp_err_t *)buf;
        sl_gattc.close.flag = 1;
    }
}

esp_err_t sl_esp_ble_gattc_close(esp_gatt_if_t gattc_if, uint16_t conn_id)
{
    uint8_t buff[4];
    uint16_t len = 0;
    uint32_t t_ms;
    uint8_t sta;

    memset(buff, 0x00, sizeof(buff));
    buff[len++] = gattc_if;
    *(uint16_t *)&buff[len] = conn_id;
    len += sizeof(uint16_t);

    sl_gattc.close.flag = 0;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_CLOSE, buff, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.close.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_CLOSE);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_esp_ble_gattc_close timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (sl_gattc.close.ret) {
        LOG(DLOG_ERR,"sl_gattc.close.ret = %x \n", sl_gattc.close.ret);
    }

    return sl_gattc.close.ret;
}


/**
  * @brief  sl_esp_ble_gattc_get_attr_count 的回复
  */
static void sl_esp_ble_gattc_get_attr_count_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   sl_gattc.get_attr_count.flag = 0xff;
    } else {
        sl_gattc.get_attr_count.ret = *((uint32_t *)buf);
        sl_gattc.get_attr_count.count = *((uint16_t *)(buf+4));
        sl_gattc.get_attr_count.flag = 1;
    }
}


esp_gatt_status_t sl_esp_ble_gattc_get_attr_count(esp_gatt_if_t gattc_if,
                                        uint16_t conn_id,
                                        esp_gatt_db_attr_type_t type,
                                        uint16_t start_handle,
                                        uint16_t end_handle,
                                        uint16_t char_handle,
                                        uint16_t *count)
{
    sl_gattc_get_attr_count_t param;
    uint8_t *buf = (uint8_t *)&param;
    uint16_t len = sizeof(sl_gattc_get_attr_count_t);
    uint32_t t_ms;
    uint8_t sta;

    param.gattc_if = gattc_if;
    param.conn_id = conn_id;
    param.type = type;
    param.start_handle = start_handle;
    param.end_handle = end_handle;
    param.char_handle = char_handle;

    sl_gattc.get_attr_count.flag = 0;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_GET_ATTR_ACCOUNT, buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.get_attr_count.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_GET_ATTR_ACCOUNT);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_esp_ble_gattc_get_attr_count timeout");
        return ESP_GATT_ERROR;
    }


    if (sl_gattc.get_attr_count.ret) {
        LOG(DLOG_ERR,"sl_gattc.get_attr_count.ret = %x \n", sl_gattc.get_attr_count.ret);
    }

    *count = sl_gattc.get_attr_count.count;
    return sl_gattc.get_attr_count.ret;
}


/**
  * @brief  sl_esp_ble_gattc_get_service 的回复
  */
static void sl_esp_ble_gattc_get_service_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    sl_gattc.get_service.flag = 0xff;
    } else {
        sl_gattc.get_service.ret = *((uint32_t *)buf);
        if (0 == sl_gattc.get_service.ret) {    /* 确定没有错误才进行解析 */
            sl_gattc.get_service.ret_count = *(uint16_t *)&buf[4];  /* esp_ble_gattc_get_service函数每次返回的都是最大的service个数 */
            if (0 != sl_gattc.get_service.ret_count) {
                uint16_t p_buf_len = sl_gattc.get_service.count * sizeof(esp_gattc_service_elem_t); /* 这里是我们所请求的service个数 */
                if ((p_buf_len + 6) == len) {
                    memcpy(sl_gattc.get_service.p_service_array, &buf[6], p_buf_len);
                    sl_gattc.get_service.flag = 1;
                } else {
                    LOG(DLOG_ERR,"(p_buf_len + 6) != len \n");
                }
            } else {
                sl_gattc.get_service.flag = 1;
            }
        }
    }
}


esp_gatt_status_t sl_esp_ble_gattc_get_service(esp_gatt_if_t gattc_if,
                                        uint16_t conn_id,
                                        esp_bt_uuid_t *svc_uuid,
                                        esp_gattc_service_elem_t *result,
                                        uint16_t *count,
                                        uint16_t offset)
{
    sl_gattc_get_service_t param;
    uint8_t *buf = (uint8_t *)&param;
    uint16_t len = sizeof(sl_gattc_get_service_t);
    uint32_t t_ms;
    uint8_t sta;

    if ((NULL == result) || (0 == *count)) {
        return ESP_GATT_INVALID_CFG;
    }

    param.gattc_if = gattc_if;
    param.conn_id = conn_id;
    if (NULL == svc_uuid) {
        param.svc_uuid_null_flag = 1;
    } else {
        param.svc_uuid_null_flag = 0;
        memcpy(&param.svc_uuid, svc_uuid, sizeof(esp_bt_uuid_t));
    }
    param.count = *count;
    param.offset = offset;

    sl_gattc.get_service.flag = 0;
    sl_gattc.get_service.count = *count;
    sl_gattc.get_service.p_service_array = result;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_GET_SERVICE, buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.get_service.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_GET_SERVICE);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_esp_ble_gattc_get_service timeout");
        return ESP_GATT_ERROR;
    }

    if (sl_gattc.get_service.ret) {
        LOG(DLOG_ERR,"sl_gattc.get_service.ret = %x \n", sl_gattc.get_service.ret);
    }

    return sl_gattc.get_service.ret;
}


/**
  * @brief  sl_esp_ble_gattc_get_all_char 的回复
  */
static void sl_esp_ble_gattc_get_all_char_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    sl_gattc.get_all_char.flag = 0xff;
    } else {
        sl_gattc.get_all_char.ret = *((uint32_t *)buf);
        sl_gattc.get_all_char.ret_count = *(uint16_t *)&buf[4];
        if (0 != sl_gattc.get_all_char.ret_count) {
            uint16_t p_buf_len = sl_gattc.get_all_char.count * sizeof(esp_gattc_char_elem_t);
            if ((p_buf_len + 6) == len) {
                memcpy(sl_gattc.get_all_char.p_char_array, &buf[6], p_buf_len);
                sl_gattc.get_all_char.flag = 1;
            } else {
                LOG(DLOG_ERR,"(p_buf_len + 6) != len \n");
            }
        }
    }
}

esp_gatt_status_t sl_esp_ble_gattc_get_all_char(esp_gatt_if_t gattc_if,
                                        uint16_t conn_id,
                                        uint16_t start_handle,
                                        uint16_t end_handle,
                                        esp_gattc_char_elem_t *result,
                                        uint16_t *count,
                                        uint16_t offset)
{
    sl_gattc_get_all_char_t param;
    uint8_t *buf = (uint8_t *)&param;
    uint16_t len = sizeof(sl_gattc_get_all_char_t);
    uint32_t t_ms;
    uint8_t sta;

    if ((NULL == result) || (0 == *count)) {
        return ESP_GATT_INVALID_CFG;
    }

    param.gattc_if = gattc_if;
    param.conn_id = conn_id;
    param.start_handle = start_handle;
    param.end_handle = end_handle;
    param.count = *count;
    param.offset = offset;

    sl_gattc.get_all_char.flag = 0;
    sl_gattc.get_all_char.count = *count;
    sl_gattc.get_all_char.p_char_array = result;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_GET_ALL_CHAR, buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.get_all_char.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_GET_ALL_CHAR);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_esp_ble_gattc_get_all_char timeout");
        return ESP_GATT_ERROR;
    }

    if (sl_gattc.get_all_char.ret) {
        LOG(DLOG_ERR,"sl_gattc.get_all_char.ret = %x \n", sl_gattc.get_all_char.ret);
    }

    return sl_gattc.get_all_char.ret;
}


/**
  * @brief  sl_esp_ble_gattc_get_all_descr 的回复
  */
static void sl_esp_ble_gattc_get_all_descr_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    sl_gattc.get_all_descr.flag = 0xff;
    } else {
        sl_gattc.get_all_descr.ret = *((uint32_t *)buf);
        sl_gattc.get_all_descr.ret_count = *(uint16_t *)&buf[4];
        if (0 != sl_gattc.get_all_descr.ret_count) {
            uint16_t p_buf_len = sl_gattc.get_all_descr.count * sizeof(esp_gattc_descr_elem_t);
            if ((p_buf_len + 6) == len) {
                memcpy(sl_gattc.get_all_descr.p_descr_array, &buf[6], p_buf_len);
                sl_gattc.get_all_descr.flag = 1;
            } else {
                LOG(DLOG_ERR,"(p_buf_len + 6) != len");
            }
        }
    }
}

esp_gatt_status_t sl_esp_ble_gattc_get_all_descr(esp_gatt_if_t gattc_if,
                                        uint16_t conn_id,
                                        uint16_t char_handle,
                                        esp_gattc_descr_elem_t *result,
                                        uint16_t *count, 
                                        uint16_t offset)
{
    sl_gattc_get_all_descr_t param;
    uint8_t *buf = (uint8_t *)&param;
    uint16_t len = sizeof(sl_gattc_get_all_descr_t);
    uint32_t t_ms;
    uint8_t sta;

    param.gattc_if = gattc_if;
    param.conn_id = conn_id;
    param.char_handle = char_handle;
    param.count = *count;
    param.offset = offset;

    sl_gattc.get_all_descr.flag = 0;
    sl_gattc.get_all_descr.count = *count;
    sl_gattc.get_all_descr.p_descr_array = result;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_GET_ALL_DESCR, buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.get_all_descr.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_GET_ALL_DESCR);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_esp_ble_gattc_get_all_descr timeout");
        return ESP_GATT_ERROR;
    }

    if (sl_gattc.get_all_descr.ret) {
        LOG(DLOG_ERR,"sl_gattc.get_all_descr.ret = %x \n", sl_gattc.get_all_descr.ret);
    }

    return sl_gattc.get_all_descr.ret;
}


/**
  * @brief  sl_esp_ble_gattc_register_for_notify 的回复
  */
static void sl_esp_ble_gattc_register_for_notify_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   sl_gattc.register_for_notify.flag = 0xff;
    } else {
        sl_gattc.register_for_notify.ret = *((uint32_t *)buf);
        sl_gattc.register_for_notify.flag = 1;
    }
}

esp_err_t sl_esp_ble_gattc_register_for_notify(esp_gatt_if_t gattc_if, esp_bd_addr_t server_bda, uint16_t handle)
{
    sl_gattc_register_for_notify_t param;
    uint8_t *buf = (uint8_t *)&param;
    uint16_t len = sizeof(sl_gattc_register_for_notify_t);
    uint32_t t_ms;
    uint8_t sta;

    param.gattc_if = gattc_if;
    memcpy(param.server_bda, server_bda, ESP_BD_ADDR_LEN);
    param.handle = handle;

    sl_gattc.register_for_notify.flag = 0;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_REG_FOR_NOTIFY, buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.register_for_notify.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_REG_FOR_NOTIFY);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_esp_ble_gattc_register_for_notify timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (sl_gattc.register_for_notify.ret) {
        LOG(DLOG_ERR,"sl_gattc.register_for_notify.ret = %x \n", sl_gattc.register_for_notify.ret);
    }

    return sl_gattc.register_for_notify.ret;
}


/**
  * @brief  sl_esp_ble_gattc_write_char_descr 的回复
  */
static void sl_esp_ble_gattc_write_char_descr_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    sl_gattc.write_char_descr.flag = 0xff;
    } else {
        sl_gattc.write_char_descr.ret = *((uint32_t *)buf);
        sl_gattc.write_char_descr.flag = 1;
    }
}


esp_err_t sl_esp_ble_gattc_write_char_descr(esp_gatt_if_t gattc_if,
                                          uint16_t conn_id, uint16_t handle,
                                          uint16_t value_len,
                                          uint8_t *value,
                                          esp_gatt_write_type_t write_type,
                                          esp_gatt_auth_req_t auth_req)
{
    sl_gattc_write_char_descr_t *p_param;
    uint16_t i = 0;
    uint16_t len = sizeof(sl_gattc_write_char_descr_t) + value_len;
    uint32_t t_ms;
    uint8_t sta;

    uint8_t *p_buf = (uint8_t *)malloc(len);
    if (NULL == p_buf) {
        LOG(DLOG_ERR,"malloc error \n");
        return ESP_ERR_NO_MEM;
    }

    p_param = (sl_gattc_write_char_descr_t *)&p_buf[0];
    p_param->gattc_if = gattc_if;
    p_param->conn_id = conn_id;
    p_param->handle = handle;
    p_param->value_len = value_len;
    p_param->write_type = write_type;
    p_param->auth_req = auth_req;
    i += sizeof(sl_gattc_write_char_descr_t);

    memcpy(&p_buf[i], value, value_len);

    sl_gattc.write_char_descr.flag = 0;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_WRITE_CHAR_DESCR, p_buf, len);

    safe_free(p_buf);
    p_buf = NULL;

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.write_char_descr.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_WRITE_CHAR_DESCR);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_esp_ble_gattc_write_char_descr timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (sl_gattc.write_char_descr.ret) {
        LOG(DLOG_ERR,"sl_gattc.write_char_descr.ret = %x \n", sl_gattc.write_char_descr.ret);
    }

    return sl_gattc.write_char_descr.ret;
}


/**
  * @brief  sl_esp_ble_gattc_write_char 的回复
  */
static void sl_esp_ble_gattc_write_char_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   sl_gattc.write_char.flag = 0xff;
    } else {
        sl_gattc.write_char.ret = *((uint32_t *)buf);
        sl_gattc.write_char.flag = 1;
    }
}


esp_err_t sl_esp_ble_gattc_write_char(esp_gatt_if_t gattc_if,
                                    uint16_t conn_id, 
                                    uint16_t handle,
                                    uint16_t value_len,
                                    uint8_t *value,
                                    esp_gatt_write_type_t write_type,
                                    esp_gatt_auth_req_t auth_req)
{
    sl_gattc_write_char_t *p_param;
    uint16_t i = 0;
    uint16_t len = sizeof(sl_gattc_write_char_t) + value_len;
    uint32_t t_ms;
    uint8_t sta;

    uint8_t *p_buf = (uint8_t *)malloc(len);
    if (NULL == p_buf) {
        LOG(DLOG_ERR,"malloc error \n");
        return ESP_ERR_NO_MEM;
    }

    p_param = (sl_gattc_write_char_t *)&p_buf[0];
    p_param->gattc_if = gattc_if;
    p_param->conn_id = conn_id;
    p_param->handle = handle;
    p_param->value_len = value_len;
    p_param->write_type = write_type;
    p_param->auth_req = auth_req;
    i += sizeof(sl_gattc_write_char_t);

    memcpy(&p_buf[i], value, value_len);

    sl_gattc.write_char.flag = 0;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_WRITE_CHAR, p_buf, len);

    safe_free(p_buf);
    p_buf = NULL;

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.write_char.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_WRITE_CHAR);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_esp_ble_gattc_write_char timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (sl_gattc.write_char.ret) {
        LOG(DLOG_ERR,"sl_gattc.write_char.ret = %x \n", sl_gattc.write_char.ret);
    }

    return  sl_gattc.write_char.ret;
}


/**
  * @brief  sl_esp_ble_gattc_read_char 的回复
  */
static void sl_esp_ble_gattc_read_char_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    sl_gattc.read_char.flag = 0xff;
    } else {
        sl_gattc.read_char.ret = *((uint32_t *)buf);
        sl_gattc.read_char.flag = 1;
    }
}

esp_err_t sl_esp_ble_gattc_read_char(esp_gatt_if_t gattc_if, uint16_t conn_id, uint16_t handle, esp_gatt_auth_req_t auth_req)
{
    sl_gattc_read_char_t param;
    uint16_t len = sizeof(sl_gattc_read_char_t);
    uint8_t *buf;
    uint32_t t_ms;
    uint8_t sta;

    param.gattc_if = gattc_if;
    param.conn_id = conn_id;
    param.handle = handle;
    param.auth_req = auth_req;

    sl_gattc.read_char.flag = 0;
    buf = (uint8_t *)&param;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_READ_CHAR, buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.read_char.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_READ_CHAR);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_esp_ble_gattc_read_char timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (sl_gattc.read_char.ret) {
        LOG(DLOG_ERR,"sl_gattc.read_char.ret = %x \n", sl_gattc.read_char.ret);
    }

    return sl_gattc.read_char.ret;
}


/**
  * @brief  sl_ble_gattc_send_mtu_req 的回复
  */
static void sl_ble_gattc_send_mtu_req_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    sl_gattc.send_mtu_req.flag = 0xff;
    } else {
        sl_gattc.send_mtu_req.ret = *((uint32_t *)buf);
        sl_gattc.send_mtu_req.flag = 1;
    }
}


esp_err_t sl_ble_gattc_send_mtu_req(esp_gatt_if_t gattc_if, uint16_t conn_id)
{
    sl_gattc_send_mtu_req_t param;
    uint16_t len = sizeof(sl_gattc_send_mtu_req_t);
    uint8_t *buf;
    uint32_t t_ms;
    uint8_t sta;

    param.gattc_if = gattc_if;
    param.conn_id = conn_id;

    sl_gattc.send_mtu_req.flag = 0;
    buf = (uint8_t *)&param;
    sl_ble_gattc_ctrl_send(SL_BLE_GATTC_SEND_MTU_REQ, buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
    while((!sta) && (!sl_gattc.send_mtu_req.flag)) {
        sta = timepassed_ms(t_ms, GATTC_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GATTC_CTRL, SL_BLE_GATTC_SEND_MTU_REQ);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gattc_send_mtu_req timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (sl_gattc.send_mtu_req.ret) {
        LOG(DLOG_ERR,"sl_gattc.send_mtu_req.ret = %x \n", sl_gattc.send_mtu_req.ret);
    }

    return sl_gattc.send_mtu_req.ret;
}



uint8_t sl_cmd_ble_gattc_event(uint8_t cmd, uint8_t *buf, uint16_t len)
{
    if ((NULL == buf) || (0 == len)) {
        return 1;
    }

    esp_gatt_if_t gattc_if = *(esp_gatt_if_t *)buf;
    uint16_t index = sizeof(esp_gatt_if_t);
    esp_ble_gattc_cb_param_t *param = (esp_ble_gattc_cb_param_t *)&buf[index];

    switch (cmd) {
        case ESP_GATTC_NOTIFY_EVT: {
            index += sizeof(param->notify);
            param->notify.value = &buf[index];
            break;
        }

        case ESP_GATTC_READ_CHAR_EVT: {
            index += sizeof(param->read);
            param->read.value = &buf[index];
            break;
        }

        default:
            break;
    }

    if (sl_gattc_event_cb) {
        sl_gattc_event_cb(cmd, gattc_if, param);
    }

    return 0;
}


uint8_t sl_cmd_ble_gattc_prase(uint8_t cmd, uint8_t *buf, uint16_t len)
{
    switch(cmd) {
        case SL_BLE_GATTC_APP_REG: {
            sl_esp_ble_gattc_app_register_deal(buf, len);
            break;
        }

        case SL_BLE_GATTC_CONNECT: {
            sl_esp_ble_gattc_connect_deal(buf, len);
            break;
        }


        case SL_BLE_GATTC_CLOSE: {
            sl_esp_ble_gattc_close_deal(buf, len);
            break;
        }

        case SL_BLE_GATTC_GET_ATTR_ACCOUNT: {
            sl_esp_ble_gattc_get_attr_count_deal(buf, len);
            break;
        }

        case SL_BLE_GATTC_GET_SERVICE: {
            sl_esp_ble_gattc_get_service_deal(buf, len);
            break;
        }

        case SL_BLE_GATTC_GET_ALL_CHAR: {
            sl_esp_ble_gattc_get_all_char_deal(buf, len);
            break;
        }

        case SL_BLE_GATTC_GET_ALL_DESCR: {
            sl_esp_ble_gattc_get_all_descr_deal(buf, len);
            break;
        }

        case SL_BLE_GATTC_REG_FOR_NOTIFY: {
            sl_esp_ble_gattc_register_for_notify_deal(buf, len);
            break;
        }
		case SL_BLE_GATTC_WRITE_CHAR_DESCR:{
			sl_esp_ble_gattc_write_char_descr_deal(buf, len);
			break;
		}
			
        case SL_BLE_GATTC_WRITE_CHAR: {
            sl_esp_ble_gattc_write_char_deal(buf, len);
            break;
        }

        case SL_BLE_GATTC_READ_CHAR: {
            sl_esp_ble_gattc_read_char_deal(buf, len);
            break;
        }

        case SL_BLE_GATTC_SEND_MTU_REQ: {
            sl_ble_gattc_send_mtu_req_deal(buf, len);
            break;
        }

        default:
            break;
    }
	return 0;
}

