//#include "freertos/FreeRTOS.h"
//#include "freertos/task.h"

#include "dbg.h"
#include "system_time.h"
#include "sl_sys_cmd.h"
#include <string.h>
#include "system_port.h"


#define SL_SYS_WAIT_MS		1000

static uint8_t sl_cmd_sys_reset_flag = 0;

static uint8_t sl_cmd_sys_read_ble_mac_flag = 0;
static uint8_t ble_mac[BLE_MAC_LEN];

static uint8_t sl_cmd_tx_power_set_flag = 0;
static esp_err_t sl_cmd_tx_power_set_ret;


SL_SYS_EVENT_CALLBACK sl_sys_event_cb = NULL;

void sl_sys_event_reg_cb(SL_SYS_EVENT_CALLBACK sys_cb)
{
    sl_sys_event_cb = sys_cb;
}



/**
  * @brief  重启ESP32
  * @param  null
  * @retval null
  */
static void sl_cmd_sys_reset_deal(void)
{
    sl_cmd_sys_reset_flag = 1;
}


esp_err_t sl_cmd_sys_reset_ctl(uint16_t wait_ms)
{
    uint8_t buf[2];
    uint32_t t_ms;
    uint8_t sta;

    if (wait_ms <= 0) {
        wait_ms = 5;
    }

    sl_cmd_sys_reset_flag = 0;
    /* 发送reset的命令，payload可以为空 */
    sl_cmd_tx(SL_FUNC_SYS, SL_SYS_RESET, buf, 0);
    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, wait_ms);
    while((!sta) && (!sl_cmd_sys_reset_flag)) {
        sta = timepassed_ms(t_ms, wait_ms);
        sl_rsp_list_find_deal(SL_FUNC_SYS, SL_SYS_RESET);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_cmd_sys_reset_ctl timeout");
        return ESP_ERR_TIMEOUT;
    } else {
        return ESP_OK;
    }
}



/**
  * @brief  读取ESP32的蓝牙mac地址
  */
static void sl_cmd_sys_read_ble_mac_deal(uint8_t *buf, uint16_t len)
{
    if ((NULL == buf) || (BLE_MAC_LEN != len)) {
        LOG(DLOG_ERR,"func(sl_cmd_sys_read_ble_mac_deal) error, len = %d \n", len);
    } else {
        memcpy(ble_mac, buf, len);
    }
    sl_cmd_sys_read_ble_mac_flag = 1;
}

esp_err_t sl_cmd_sys_read_ble_mac_ctl(uint16_t wait_ms, uint8_t *mac)
{
    uint8_t buf[2];
    uint32_t t_ms;
    uint8_t sta;

    if (wait_ms <= 0) {
        wait_ms = 5;
    }

    sl_cmd_sys_read_ble_mac_flag = 0;
    /* 发送获取BLE的mac地址的命令，payload可以为空 */
    sl_cmd_tx(SL_FUNC_SYS, SL_SYS_BLE_MAC, buf, 0);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    //printf("t_ms = %d \n");
    sta = timepassed_ms(t_ms, wait_ms);
    while((!sta) && (!sl_cmd_sys_read_ble_mac_flag)) {
        sta = timepassed_ms(t_ms, wait_ms);
        sl_rsp_list_find_deal(SL_FUNC_SYS, SL_SYS_BLE_MAC);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_cmd_sys_read_ble_mac_ctl timeout");
        return ESP_ERR_TIMEOUT;
    } else {
        memcpy(mac, ble_mac, BLE_MAC_LEN);
        return ESP_OK;
    }
}




static uint8_t sl_cmd_sys_dfu_rsp_flag = 0;
static esp_err_t sl_cmd_sys_dfu_ret;

/**
  * @brief  ESP32固件升级
  */
static void sl_cmd_sys_dfu_deal(uint8_t *buf, uint16_t len)
{
	sl_cmd_sys_dfu_rsp_flag = 1;
	sl_cmd_sys_dfu_ret = *(esp_err_t *)buf;
}

esp_err_t sl_cmd_sys_dfu(uint32_t firmware_len,uint32_t firmware_offset,uint8_t *buf,uint16_t len)
{
	uint32_t t_ms;
    uint8_t sta;
	if((len+4+4)>SL_CMD_MAX_DATA_LEN)
	{
		LOG(DLOG_ERR,"sl_cmd_sys_dfu cmd len over");
		return ESP_ERR_INVALID_SIZE;
	}
	uint8_t *data = malloc(len+8);
	if(data==NULL)
	{
		LOG(DLOG_ERR,"sl_cmd_sys_dfu no heap to malloc");
		return ESP_ERR_NO_MEM;
	}
	*((uint32_t *)data) = firmware_len;
	*((uint32_t *)(data+4)) = firmware_offset;
	memcpy(data+8,buf,len);
	sl_cmd_tx(SL_FUNC_SYS, SL_SYS_DFU, data, len+8);
	sl_cmd_sys_dfu_rsp_flag = 0;

	t_ms = get_sys_time_ms();
	//固件写入的第一帧超时时间大概在8S左右
    sta = timepassed_ms(t_ms, 10000);
    while((!sta) && (!sl_cmd_sys_dfu_rsp_flag)) {
        sta = timepassed_ms(t_ms, 10000);
        sl_rsp_list_find_deal(SL_FUNC_SYS, SL_SYS_DFU);
    }
	if (sta) {
        /* 超时 */
		safe_free(data);
		LOG(DLOG_ERR,"sl_cmd_sys_dfu timeout");
        return ESP_ERR_TIMEOUT;
    }
    if (sl_cmd_sys_dfu_ret) {
        LOG(DLOG_ERR,"sl_cmd_sys_dfu_ret = %x \n", sl_cmd_sys_dfu_ret);
    }
	safe_free(data);
    return sl_cmd_sys_dfu_ret;
}

/**
  * @brief  设置 tx power
  */
static void sl_cmd_tx_power_set_deal(uint8_t *buf, uint16_t len)
{
    sl_cmd_tx_power_set_ret = *(esp_err_t *)buf;
    sl_cmd_tx_power_set_flag = 1;
}


esp_err_t sl_cmd_tx_power_set(esp_ble_power_type_t power_type, esp_power_level_t power_level)
{
    uint8_t buf[2];
    uint32_t t_ms;
    uint8_t sta;

    buf[0] = power_type;
    buf[1] = power_level;

    sl_cmd_tx_power_set_flag = 0;
    /* 发送获取BLE的mac地址的命令，payload可以为空 */
    sl_cmd_tx(SL_FUNC_SYS, SL_SYS_TX_POWER_SET, buf, 2);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    //printf("t_ms = %d \n");
    sta = timepassed_ms(t_ms, SL_SYS_WAIT_MS);
    while((!sta) && (!sl_cmd_tx_power_set_flag)) {
        sta = timepassed_ms(t_ms, SL_SYS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_SYS, SL_SYS_TX_POWER_SET);
    }

	if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_cmd_tx_power_set timeout");
        return ESP_ERR_TIMEOUT;
    }
    if (sl_cmd_tx_power_set_ret) {
        LOG(DLOG_ERR,"sl_cmd_tx_power_set_ret = %x \n", sl_cmd_tx_power_set_ret);
    }

    return sl_cmd_tx_power_set_ret;
}


static uint8_t sl_cmd_get_version_flag = 0;
static char *sl_cmd_get_version_p;


/**
  * @brief  查询ESP32的固件版本
  */
static void sl_cmd_get_version_deal(uint8_t *buf, uint16_t len)
{
    sl_cmd_get_version_flag = 1;
    memcpy(sl_cmd_get_version_p, buf, len);
}


esp_err_t sl_cmd_get_version(char *version_buf)
{
    uint8_t buf[2];
    uint32_t t_ms;
    uint8_t sta;

    sl_cmd_get_version_flag = 0;
    sl_cmd_get_version_p = version_buf;
    /* 发送reset的命令，payload可以为空 */
    sl_cmd_tx(SL_FUNC_SYS, SL_SYS_GET_VERSION, buf, 0);

    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, SL_SYS_WAIT_MS);
    while((!sta) && (!sl_cmd_get_version_flag)) {
        sta = timepassed_ms(t_ms, SL_SYS_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_SYS, SL_SYS_GET_VERSION);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_cmd_get_version timeout");
        return ESP_ERR_TIMEOUT;
    } else {
        return ESP_OK;
    }
}



/**
  * @brief  串口收到的系统事件处理
  */
uint8_t sl_cmd_sys_event(sl_sys_event_list_t cmd, uint8_t *buf, uint16_t len)
{
    if (sl_sys_event_cb) {
        sl_sys_event_cb(cmd, buf,len);
    }

    return 0;
}
/**
  * @brief  系统命令解析
  */
uint8_t sl_cmd_sys_prase(sl_sys_func_list_t cmd, uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        return 1;
    }

    switch (cmd) {
        case SL_SYS_RESET:
            sl_cmd_sys_reset_deal();
            break;

        case SL_SYS_BLE_MAC:
            sl_cmd_sys_read_ble_mac_deal(buf, len);
            break;

        case SL_SYS_DFU:
            sl_cmd_sys_dfu_deal(buf, len);
            break;

        case SL_SYS_TX_POWER_SET:
            sl_cmd_tx_power_set_deal(buf, len);
            break;

        case SL_SYS_GET_VERSION:
            sl_cmd_get_version_deal(buf, len);
            break;
        
        default:
            break;
    }

    return 0;
}

