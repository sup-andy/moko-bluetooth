#include "system_time.h"
#include "sl_ble_gap_cmd.h"
#include "sl_cmd.h"
#include "dbg.h"
#include "system_port.h"




#define SL_BLE_GAP_TAG      "sl_ble_gap"

#define GAP_WAIT_MS         1000


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_adv_set_param_ret_t;

static gap_adv_set_param_ret_t gap_adv_set_param_ret;


SL_GAP_EVENT_CALLBACK sl_gap_event_cb = NULL;

void sl_gap_event_reg_cb(SL_GAP_EVENT_CALLBACK sys_cb)
{
    sl_gap_event_cb = sys_cb;
}


/**
  * @brief  设置广播参数回复
  */
static void sl_ble_gap_adv_set_param_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gap_adv_set_param_ret.flag = 0xff;
    } else {
        gap_adv_set_param_ret.ret = *(esp_err_t *)buf;
        gap_adv_set_param_ret.flag = 1;
    }

}


esp_err_t sl_ble_gap_ext_adv_set_param(uint8_t instance, const esp_ble_gap_ext_adv_params_t *params)
{
    uint16_t len = sizeof(esp_ble_gap_ext_adv_params_t) + 1;
    uint32_t t_ms;
    uint8_t sta;

    if (NULL == params) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t *buf = (uint8_t *)malloc(len);
    if (NULL == buf) {
        LOG(DLOG_ERR,"malloc error \n");
        return ESP_ERR_NO_MEM;
    }

    buf[0] = instance;
    memcpy(&buf[1], params, sizeof(esp_ble_gap_ext_adv_params_t));

    gap_adv_set_param_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_ADV_SET_PARAM, buf, len);
    safe_free(buf);
    buf = NULL;

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_adv_set_param_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_ADV_SET_PARAM);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gap_ext_adv_set_param timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gap_adv_set_param_ret.ret) {
        LOG(DLOG_ERR,"gap_adv_set_param_ret.ret = %x \n", gap_adv_set_param_ret.ret);
    }

    return gap_adv_set_param_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_adv_set_raw_data_ret_t;

static gap_adv_set_raw_data_ret_t gap_adv_set_raw_data_ret;


/**
  * @brief  设置 raw advertising data 回复
  */
static void sl_ble_gap_adv_set_raw_data_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gap_adv_set_raw_data_ret.flag = 0xff;
    } else {
        gap_adv_set_raw_data_ret.ret = *(esp_err_t *)buf;
        gap_adv_set_raw_data_ret.flag = 1;
    }

}


esp_err_t sl_ble_gap_ext_adv_set_raw_data(uint8_t instance, uint16_t length, const uint8_t *data)
{
    uint8_t *buf;
    uint16_t len;
    uint32_t t_ms;
    uint8_t sta;

    len = length + 1;

    if (NULL == data) {
        return ESP_ERR_INVALID_ARG;
    }

    buf = (uint8_t *)malloc(len);
    if (NULL == buf) {
        LOG(DLOG_ERR,"malloc error \n");
        return ESP_ERR_NO_MEM;
    }
    buf[0] = instance;
    memcpy(&buf[1], data, length);
    gap_adv_set_raw_data_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_ADV_SET_RAW_DATA, buf, len);
    safe_free(buf);
    buf = NULL;

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_adv_set_raw_data_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_ADV_SET_RAW_DATA);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gap_ext_adv_set_raw_data timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gap_adv_set_raw_data_ret.ret) {
        LOG(DLOG_ERR,"gap_adv_set_raw_data_ret.ret = %x \n", gap_adv_set_raw_data_ret.ret);
    }

    return gap_adv_set_raw_data_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_adv_set_rsp_data_ret_t;

static gap_adv_set_rsp_data_ret_t gap_adv_set_rsp_data_ret;


/**
  * @brief  设置 raw scan response data 回复
  */
static void sl_ble_gap_adv_set_rsp_data_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gap_adv_set_rsp_data_ret.flag = 0xff;
    } else {
        gap_adv_set_rsp_data_ret.ret = *(esp_err_t *)buf;
        gap_adv_set_rsp_data_ret.flag = 1;
    }

}

esp_err_t sl_ble_gap_ext_adv_set_rsp_data(uint8_t instance, uint16_t length, const uint8_t *scan_rsp_data)
{
    uint8_t *buf;
    uint16_t len;
    uint32_t t_ms;
    uint8_t sta;

    if (NULL == scan_rsp_data) {
        return ESP_ERR_INVALID_ARG;
    }

    len = length + 1;
    buf = (uint8_t *)malloc(len);
    buf[0] = instance;
    memcpy(&buf[1], scan_rsp_data, length);
    gap_adv_set_rsp_data_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_ADV_SET_RSP_DATA, buf, len);
    safe_free(buf);
    buf = NULL;

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_adv_set_rsp_data_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_ADV_SET_RSP_DATA);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gap_ext_adv_set_rsp_data timeout");
        return ESP_ERR_TIMEOUT;
    }


    if (gap_adv_set_rsp_data_ret.ret) {
        LOG(DLOG_ERR,"gap_adv_set_rsp_data_ret.ret = %x \n", gap_adv_set_rsp_data_ret.ret);
    }

    return gap_adv_set_rsp_data_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_adv_start_ret_t;

static gap_adv_start_ret_t gap_adv_start_ret;


/**
  * @brief  控制开启蓝牙广播 回复
  */
static void sl_ble_gap_adv_start_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    gap_adv_start_ret.flag = 0xff;
    } else {
        gap_adv_start_ret.ret = *(esp_err_t *)buf;
        gap_adv_start_ret.flag = 1;
    }

}

esp_err_t sl_ble_gap_ext_adv_start(uint8_t num_adv, const esp_ble_gap_ext_adv_t *ext_adv)
{
    uint8_t *buf;
    uint16_t len = 0;
    uint16_t i = 0;
    uint16_t j = 0;
    uint32_t t_ms;
    uint8_t sta;

    if ((NULL == ext_adv) && (0 != num_adv)) {
        return ESP_ERR_INVALID_ARG;
    }

    len = (sizeof(esp_ble_gap_ext_adv_t) * num_adv) + 1;
    buf = (uint8_t *)malloc(len);
    if (NULL == buf) {
        return ESP_ERR_NO_MEM;
    }

    buf[j++] = num_adv;
    for (i = 0; i < num_adv; i++) {
        memcpy(&buf[j], &ext_adv[i], sizeof(esp_ble_gap_ext_adv_t));
        j += sizeof(esp_ble_gap_ext_adv_t);
    }

    gap_adv_start_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_ADV_START, buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_adv_start_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_ADV_START);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gap_ext_adv_start timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gap_adv_start_ret.ret) {
        LOG(DLOG_ERR,"gap_adv_start_ret.ret = %x \n", gap_adv_start_ret.ret);
    }

    return gap_adv_start_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_adv_stop_ret_t;

static gap_adv_stop_ret_t gap_adv_stop_ret;


/**
  * @brief  控制关闭蓝牙广播 回复
  */
static void sl_ble_gap_adv_stop_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gap_adv_stop_ret.flag = 0xff;
    } else {
        gap_adv_stop_ret.ret = *(esp_err_t *)buf;
        gap_adv_stop_ret.flag = 1;
    }

}

esp_err_t sl_ble_gap_ext_adv_stop(uint8_t num_adv, const uint8_t *ext_adv_inst)
{
    uint8_t *buf;
    uint16_t len = 0;
    uint32_t t_ms;
    uint8_t sta;

    if ((NULL == ext_adv_inst) && (0 != num_adv)) {
        return ESP_ERR_INVALID_ARG;
    }

    len = (sizeof(uint8_t) * num_adv) + 1;
    buf = (uint8_t *)malloc(len);
    if (NULL == buf) {
        return ESP_ERR_NO_MEM;
    }

    buf[0] = num_adv;
    memcpy(&buf[1], ext_adv_inst, num_adv);

    gap_adv_stop_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_ADV_STOP, buf, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_adv_stop_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_ADV_STOP);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gap_ext_adv_stop timeout");
        return ESP_ERR_TIMEOUT;
    }


    if (gap_adv_stop_ret.ret) {
        LOG(DLOG_ERR,"gap_adv_stop_ret.ret = %x \n", gap_adv_stop_ret.ret);
    }

    return gap_adv_stop_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_scan_set_param_ret_t;

static gap_scan_set_param_ret_t gap_scan_set_param_ret;


/**
  * @brief  设置扫描参数 回复
  */
static void sl_ble_gap_scan_set_param_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    gap_scan_set_param_ret.flag = 0xff;
    } else {
        gap_scan_set_param_ret.ret = *(esp_err_t *)buf;
        gap_scan_set_param_ret.flag = 1;
    }

}

esp_err_t sl_ble_gap_ext_scan_set_param(esp_ble_ext_scan_params_t *scan_params)
{
    uint16_t len = sizeof(esp_ble_ext_scan_params_t);
    uint32_t t_ms;
    uint8_t sta;

    if ((NULL == scan_params) || (0 == len)) {
        return ESP_ERR_INVALID_ARG;
    }

    gap_scan_set_param_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_SCAN_SET_PARAM, (uint8_t *)scan_params, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_scan_set_param_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_SCAN_SET_PARAM);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gap_ext_scan_set_param timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gap_scan_set_param_ret.ret) {
        LOG(DLOG_ERR,"gap_scan_set_param_ret.ret = %x \n", gap_scan_set_param_ret.ret);
    }
	
    return gap_scan_set_param_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_scan_start_ret_t;

static gap_scan_start_ret_t gap_scan_start_ret;


/**
  * @brief  控制开启扫描 回复
  */
static void sl_ble_gap_scan_start_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gap_scan_start_ret.flag = 0xff;
    } else {
        gap_scan_start_ret.ret = *(esp_err_t *)buf;
        gap_scan_start_ret.flag = 1;
    }

}

esp_err_t sl_ble_gap_ext_scan_start(void)
{
    uint8_t buf[2];
    uint32_t t_ms;
    uint8_t sta;

    gap_scan_start_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_SCAN_START, buf, 0);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_scan_start_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_SCAN_START);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gap_ext_scan_start timeout");
        return ESP_ERR_TIMEOUT;
    }


    if (gap_scan_start_ret.ret) {
        LOG(DLOG_ERR,"gap_scan_start_ret.ret = %x \n", gap_scan_start_ret.ret);
    }

    return gap_scan_start_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_scan_stop_ret_t;

static gap_scan_stop_ret_t gap_scan_stop_ret;


/**
  * @brief  控制关闭扫描 回复
  */
static void sl_ble_gap_scan_stop_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gap_scan_stop_ret.flag = 0xff;
    } else {
        gap_scan_stop_ret.ret = *(esp_err_t *)buf;
        gap_scan_stop_ret.flag = 1;
    }

}

esp_err_t sl_ble_gap_ext_scan_stop(void)
{
    uint8_t buf[2];
    uint32_t t_ms;
    uint8_t sta;

    gap_scan_stop_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_SCAN_STOP, buf, 0);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_scan_stop_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_SCAN_STOP);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gap_ext_scan_stop timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gap_scan_stop_ret.ret) {
        LOG(DLOG_ERR,"gap_scan_stop_ret.ret = %x \n", gap_scan_stop_ret.ret);
    }

    return gap_scan_stop_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_update_conn_param_ret_t;

static gap_update_conn_param_ret_t gap_update_conn_param_ret;


/**
  * @brief  控制关闭扫描 回复
  */
static void sl_ble_gap_update_conn_param_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
    //    gap_update_conn_param_ret.flag = 0xff;
    } else {
        gap_update_conn_param_ret.ret = *(esp_err_t *)buf;
        gap_update_conn_param_ret.flag = 1;
    }

}

esp_err_t sl_ble_gap_update_conn_param(esp_ble_conn_update_params_t *update_params)
{
    uint16_t len = sizeof(esp_ble_conn_update_params_t);
    uint32_t t_ms;
    uint8_t sta;

    if ((NULL == update_params) || (0 == len)) {
        return 1;
    }

    gap_update_conn_param_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_UPDATE_CONN_PARAM, (uint8_t *)update_params, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_update_conn_param_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_UPDATE_CONN_PARAM);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gap_update_conn_param timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gap_update_conn_param_ret.ret) {
        LOG(DLOG_ERR,"gap_update_conn_param_ret.ret = %x \n", gap_update_conn_param_ret.ret);
    }

    return gap_update_conn_param_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_set_device_name_ret_t;

static gap_set_device_name_ret_t gap_set_device_name_ret;

/**
  * @brief  sl_ble_gap_set_device_name 回复
  */
static void sl_ble_gap_set_device_name_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gap_set_device_name_ret.flag = 0xff;
    } else {
        gap_set_device_name_ret.ret = *(esp_err_t *)buf;
        gap_set_device_name_ret.flag = 1;
    }

}

esp_err_t sl_ble_gap_set_device_name(const char *name)
{
    uint32_t t_ms;
    uint8_t sta;
    uint16_t len;

    if (NULL == name) {
        return ESP_ERR_INVALID_ARG;
    }

    len = strlen(name);
    gap_set_device_name_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_SET_DEVICE_NAME, (uint8_t *)name, len);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_set_device_name_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_SET_DEVICE_NAME);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gap_set_device_name timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gap_set_device_name_ret.ret) {
        LOG(DLOG_ERR,"gap_set_device_name_ret.ret = %x \n", gap_set_device_name_ret.ret);
    }

    return gap_set_device_name_ret.ret;
}


typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_set_local_mtu_ret_t;

static gap_set_local_mtu_ret_t gap_set_local_mtu_ret;

/**
  * @brief  sl_ble_gatt_set_local_mtu 回复
  */
static void sl_ble_gatt_set_local_mtu_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
     //   gap_set_local_mtu_ret.flag = 0xff;
    } else {
        gap_set_local_mtu_ret.ret = *(esp_err_t *)buf;
        gap_set_local_mtu_ret.flag = 1;
    }

}


esp_err_t sl_ble_gatt_set_local_mtu(uint16_t mtu)
{
    uint32_t t_ms;
    uint8_t sta;

    gap_set_local_mtu_ret.flag = 0;
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_SET_LOCAL_MTU, (uint8_t *)&mtu, sizeof(mtu));

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_set_local_mtu_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_SET_LOCAL_MTU);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gatt_set_local_mtu timeout");
        return ESP_ERR_TIMEOUT;
    }


    if (gap_set_local_mtu_ret.ret) {
        LOG(DLOG_ERR,"gap_set_local_mtu_ret.ret = %x \n", gap_set_local_mtu_ret.ret);
    }

    return gap_set_local_mtu_ret.ret;
}

typedef struct 
{
    esp_bd_addr_t addr;
    esp_ble_gap_phy_mask_t mask;
    uint8_t enable_phy_1m;
    uint8_t enable_phy_2m;
    uint8_t enable_phy_coded;
    esp_ble_gap_conn_params_t phy_1m;
    esp_ble_gap_conn_params_t phy_2m;
    esp_ble_gap_conn_params_t phy_coded;
}sl_gap_ext_conn_param_t;

typedef struct {
    uint8_t flag;
    esp_err_t ret;
} gap_set_ext_conn_params_ret_t;

static gap_set_ext_conn_params_ret_t gap_set_ext_conn_params_ret;

static void sl_ble_gap_ext_conn_params_set_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
      //  gap_set_ext_conn_params_ret.flag = 0xff;
    } else {
        gap_set_ext_conn_params_ret.ret = *(esp_err_t *)buf;
        gap_set_ext_conn_params_ret.flag = 1;
    }

}


esp_err_t sl_ble_gap_ext_conn_params_set(esp_bd_addr_t addr,
                                           esp_ble_gap_phy_mask_t phy_mask,
                                           const esp_ble_gap_conn_params_t *phy_1m_conn_params,
                                           const esp_ble_gap_conn_params_t *phy_2m_conn_params,
                                           const esp_ble_gap_conn_params_t *phy_coded_conn_params)
{
    uint32_t t_ms;
    uint8_t sta;

    gap_set_ext_conn_params_ret.flag = 0;
	sl_gap_ext_conn_param_t conn_param;
	memset(&conn_param,0,sizeof(sl_gap_ext_conn_param_t));
	memcpy(conn_param.addr,addr,6);
	conn_param.mask = phy_mask;
	if(phy_1m_conn_params)
	{
		conn_param.enable_phy_1m = 1;
		memcpy(&conn_param.phy_1m,phy_1m_conn_params,sizeof(esp_ble_gap_conn_params_t));
	}
	if(phy_2m_conn_params)
	{
		conn_param.enable_phy_2m = 1;
		memcpy(&conn_param.phy_2m,phy_2m_conn_params,sizeof(esp_ble_gap_conn_params_t));
	}
	if(phy_coded_conn_params)
	{
		conn_param.enable_phy_coded = 1;
		memcpy(&conn_param.phy_coded,phy_coded_conn_params,sizeof(esp_ble_gap_conn_params_t));
	}
	
    sl_cmd_tx(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_EXT_CONN_PARAM_SET, (uint8_t *)&conn_param, sizeof(sl_gap_ext_conn_param_t));

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, GAP_WAIT_MS);
    while((!sta) && (!gap_set_ext_conn_params_ret.flag)) {
        sta = timepassed_ms(t_ms, GAP_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_BLE_GAP_CTRL, SL_BLE_GAP_EXT_CONN_PARAM_SET);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_ble_gap_ext_conn_params_set timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (gap_set_ext_conn_params_ret.ret) {
        LOG(DLOG_ERR,"gap_set_ext_conn_params_ret.ret = %x \n", gap_set_ext_conn_params_ret.ret);
    }

    return gap_set_local_mtu_ret.ret;
}


/**
  * @brief  串口收到的gap事件处理
  */
uint8_t sl_cmd_ble_gap_event(esp_gap_ble_cb_event_t cmd, uint8_t *buf, uint16_t len)
{
    if ((NULL == buf) || (0 == len)) {
        return 1;
    }
    esp_ble_gap_cb_param_t *param = (esp_ble_gap_cb_param_t *)buf;
    if (sl_gap_event_cb) {
        sl_gap_event_cb(cmd, param);
    }

    return 0;
}


uint8_t sl_cmd_ble_gap_prase(uint8_t cmd, uint8_t *buf, uint16_t len)
{
    switch(cmd) {
        case SL_BLE_GAP_ADV_SET_PARAM: {
            sl_ble_gap_adv_set_param_deal(buf, len);
            break;
        }

        case SL_BLE_GAP_ADV_SET_RAW_DATA: {
            sl_ble_gap_adv_set_raw_data_deal(buf, len);
            break;
        }

        case SL_BLE_GAP_ADV_SET_RSP_DATA: {
            sl_ble_gap_adv_set_rsp_data_deal(buf, len);
            break;
        }

        case SL_BLE_GAP_ADV_START: {
            sl_ble_gap_adv_start_deal(buf, len);
            break;
        }

        case SL_BLE_GAP_ADV_STOP: {
            sl_ble_gap_adv_stop_deal(buf, len);
            break;
        }

        case SL_BLE_GAP_SCAN_SET_PARAM: {
            sl_ble_gap_scan_set_param_deal(buf, len);
            break;
        }

        case SL_BLE_GAP_SCAN_START: {
            sl_ble_gap_scan_start_deal(buf, len);
            break;
        }

        case SL_BLE_GAP_SCAN_STOP: {
            sl_ble_gap_scan_stop_deal(buf, len);
            break;
        }

        case SL_BLE_GAP_UPDATE_CONN_PARAM: {
            sl_ble_gap_update_conn_param_deal(buf, len);
            break;
        }

        case SL_BLE_GAP_SET_DEVICE_NAME: {
            sl_ble_gap_set_device_name_deal(buf, len);
            break;
        }

        case SL_BLE_GAP_SET_LOCAL_MTU: {
            sl_ble_gatt_set_local_mtu_deal(buf, len);
            break;
        }

		case SL_BLE_GAP_EXT_CONN_PARAM_SET:{
			sl_ble_gap_ext_conn_params_set_deal(buf,len);
			}
        default:
            break;
    }
	return 0;
}

