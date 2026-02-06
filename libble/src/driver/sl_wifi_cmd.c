#include "sl_wifi_cmd.h"
#include "sl_cmd.h"
#include "dbg.h"
#include "system_time.h"



#define SL_WIFI_TAG 		"SL_WIFI"
#define SL_WIFI_WAIT_MS		1000


SL_WIFI_EVENT_CALLBACK sl_wifi_event_cb = NULL;

void sl_wifi_event_reg_cb(SL_WIFI_EVENT_CALLBACK sys_cb)
{
    sl_wifi_event_cb = sys_cb;
}

static void sl_wifi_ctrl_send(sl_wifi_list_t cmd,uint8_t *buf,uint16_t len)
{
	sl_cmd_tx(SL_FUNC_WIFI_CTRL, cmd, buf, len);
}

typedef union 
{
	struct wifi_set_promiscuous_ret_t
	{
		uint8_t flag;
		esp_err_t ret;
	}set_promiscuous;

	struct wifi_get_promiscuous_ret_t
	{
		uint8_t flag;
		esp_err_t ret;
		bool en;
	}get_promiscuous;

	struct wifi_set_channel_ret_t
	{
		uint8_t flag;
		esp_err_t ret;
	}set_channel;

	struct wifi_get_channel_ret_t
	{
		uint8_t flag;
		esp_err_t ret;
		uint8_t  primary;
		wifi_second_chan_t second;
	}get_channel;
}sl_wifi_ret_t;

static sl_wifi_ret_t sl_wifi;



/**
  * @brief  sl_wifi_set_promiscuous 的回复
  */
static void sl_wifi_set_promiscuous_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
      //  sl_wifi.set_promiscuous.flag = 0xff;
    } else {
        sl_wifi.set_promiscuous.ret = *((esp_err_t*)buf);
		sl_wifi.set_promiscuous.flag = 1;
    }
}
esp_err_t sl_wifi_set_promiscuous(bool en)
{

    uint32_t t_ms;
    uint8_t sta;

	sl_wifi.set_promiscuous.flag = 0;
	sl_wifi_ctrl_send(SL_WIFI_SET_PROMISCUOUS,&en,1);
	    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, SL_WIFI_WAIT_MS);
    while((!sta) && (!sl_wifi.set_promiscuous.flag)) {
        sta = timepassed_ms(t_ms, SL_WIFI_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_WIFI_CTRL, SL_WIFI_SET_PROMISCUOUS);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_wifi_set_promiscuous timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (sl_wifi.set_promiscuous.ret) {
        LOG(DLOG_ERR,"sl_wifi.set_promiscuous.ret = %x \n", sl_wifi.set_promiscuous.ret);
    }
    return sl_wifi.set_promiscuous.ret;
}



/**
  * @brief  sl_wifi_get_promiscuous 的回复
  */
static void sl_wifi_get_promiscuous_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
      //  sl_wifi.get_promiscuous.flag = 0xff;
    } else {
        sl_wifi.get_promiscuous.ret = *((esp_err_t*)buf);
		sl_wifi.get_promiscuous.en = buf[4];
		sl_wifi.get_promiscuous.flag = 1;
    }
}
esp_err_t sl_wifi_get_promiscuous(bool *en)
{

    uint32_t t_ms;
    uint8_t sta;

	sl_wifi.get_promiscuous.flag = 0;
	sl_wifi_ctrl_send(SL_WIFI_GET_PROMISCUOUS,NULL,0);
	    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, SL_WIFI_WAIT_MS);
    while((!sta) && (!sl_wifi.get_promiscuous.flag)) {
        sta = timepassed_ms(t_ms, SL_WIFI_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_WIFI_CTRL, SL_WIFI_GET_PROMISCUOUS);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_wifi_get_promiscuous timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (sl_wifi.get_promiscuous.ret) {
        LOG(DLOG_ERR,"sl_wifi.get_promiscuous.ret = %x \n", sl_wifi.get_promiscuous.ret);
    }
	*en = sl_wifi.get_promiscuous.en;
    return sl_wifi.get_promiscuous.ret;
}


/**
  * @brief  sl_wifi_set_channel 的回复
  */
static void sl_wifi_set_channel_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
      //  sl_wifi.set_channel.flag = 0xff;
    } else {
        sl_wifi.set_channel.ret = *((esp_err_t*)buf);
		sl_wifi.set_channel.flag = 1;
    }
}
esp_err_t sl_wifi_set_channel(uint8_t primary,wifi_second_chan_t second)
{
	uint8_t buf[2];
    uint32_t t_ms;
    uint8_t sta;

	buf[0] = primary;
	buf[1] = second;

	sl_wifi.set_channel.flag = 0;
	sl_wifi_ctrl_send(SL_WIFI_SET_CHANNEL,buf,2);
	    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, SL_WIFI_WAIT_MS);
    while((!sta) && (!sl_wifi.set_channel.flag)) {
        sta = timepassed_ms(t_ms, SL_WIFI_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_WIFI_CTRL, SL_WIFI_SET_CHANNEL);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_wifi_set_channel timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (sl_wifi.set_channel.ret) {
        LOG(DLOG_ERR,"sl_wifi.set_channel.ret = %x \n", sl_wifi.set_channel.ret);
    }
    return sl_wifi.set_channel.ret;
}


/**
  * @brief  sl_wifi_get_channel 的回复
  */
static void sl_wifi_get_channel_deal(uint8_t *buf, uint16_t len)
{
    if (NULL == buf) {
        LOG(DLOG_ERR,"buff = NULL \n");
      //  sl_wifi.get_channel.flag = 0xff;
    } else {
        sl_wifi.get_channel.ret = *((esp_err_t*)buf);
		sl_wifi.get_channel.flag = 1;
		sl_wifi.get_channel.primary = buf[4];
		sl_wifi.get_channel.second = buf[5];
    }
}
esp_err_t sl_wifi_get_channel(uint8_t *primary,wifi_second_chan_t *second)
{
    uint32_t t_ms;
    uint8_t sta;


	sl_wifi.get_channel.flag = 0;
	sl_wifi_ctrl_send(SL_WIFI_GET_CHANNEL,NULL,0);
	    /* 等待回复，超时提示错误 */
    t_ms = get_sys_time_ms();
    sta = timepassed_ms(t_ms, SL_WIFI_WAIT_MS);
    while((!sta) && (!sl_wifi.get_channel.flag)) {
        sta = timepassed_ms(t_ms, SL_WIFI_WAIT_MS);
        sl_rsp_list_find_deal(SL_FUNC_WIFI_CTRL, SL_WIFI_GET_CHANNEL);
    }

    if (sta) {
        /* 超时 */
		LOG(DLOG_ERR,"sl_wifi_get_channel timeout");
        return ESP_ERR_TIMEOUT;
    }

    if (sl_wifi.get_channel.ret) {
        LOG(DLOG_ERR,"sl_wifi.get_channel.ret = %x \n", sl_wifi.get_channel.ret);
    }
	*primary = sl_wifi.get_channel.primary;
	*second = sl_wifi.get_channel.second;
    return sl_wifi.get_channel.ret;
}



/**
  * @brief  串口收到的gap事件处理
  */
uint8_t sl_cmd_wifi_event(sl_wifi_event_list_t cmd, uint8_t *buf, uint16_t len)
{
    if ((NULL == buf) || (0 == len)) {
        return 1;
    }
    
    if (sl_wifi_event_cb) {
        sl_wifi_event_cb(cmd, buf,len);
    }

    return 0;
}

/**
  * @brief  系统命令解析
  * @param  null
  * @retval null
  */
void sl_cmd_wifi_prase(sl_wifi_list_t cmd, uint8_t *buf, uint16_t len)
{
    switch (cmd) {
        case SL_WIFI_SET_PROMISCUOUS:
            sl_wifi_set_promiscuous_deal(buf, len);
            break;

        case SL_WIFI_GET_PROMISCUOUS:
            sl_wifi_get_promiscuous_deal(buf, len);
            break;

        case SL_WIFI_SET_CHANNEL:
            sl_wifi_set_channel_deal(buf, len);
            break;

        case SL_WIFI_GET_CHANNEL:
            sl_wifi_get_channel_deal(buf, len);
            break;

        default:
            break;
    }
}

