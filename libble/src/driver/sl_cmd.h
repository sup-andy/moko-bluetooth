#ifndef __SL_CMD_H__
#define __SL_CMD_H__

#include <stdint.h>

#define SL_CMD_EVENT_BUF_SIZE	(4096+2048) //20251011 byysh 增大缓存（ble dfu下载文件后写flash导致处理速度跟不上，需要定义大一点的缓存）
#define SL_CMD_BUF_SIZE     	4096

/*
uart cmd format:
    head(2) + flag(2, major func + minor func) + len(2) + data+end(2)
*/
typedef struct 
{
    uint16_t head ;
    uint8_t major_func;
    uint8_t minor_func;
    uint16_t len;
}__attribute__((packed)) sl_cmd_head_t;
typedef uint16_t sl_cmd_end_t;
#define SL_CMD_HEAD_LEN		sizeof(sl_cmd_head_t)
#define SL_CMD_MIN_LEN      (sizeof(sl_cmd_head_t) +sizeof(sl_cmd_end_t) )     /* 串口一个数据帧最少字节数 */
#define SL_CMD_HEAD         0XEDED
#define Sl_CMD_END			0X5555

#define SL_CMD_MAX_DATA_LEN 1024
#define SL_CMD_MAX_LEN      (SL_CMD_MIN_LEN + SL_CMD_MAX_DATA_LEN)
#define SL_CMD_MAX_DFU_DATA_LEN		(SL_CMD_MAX_DATA_LEN-8) //减去传输时的数据协议头



typedef void (*SL_UART_TX_CALLBACK)(uint8_t* /*buf*/, uint16_t /*len*/);

extern SL_UART_TX_CALLBACK sl_uart_tx_cb;


/*
flag: major func
*/
typedef enum {
    SL_FUNC_SYS = 1,
    SL_FUNC_SYS_EVENT,
    SL_FUNC_BLE_GAP_CTRL,
    SL_FUNC_BLE_GAP_EVENT,
    SL_FUNC_BLE_GATTS_CTRL,
    SL_FUNC_BLE_GATTS_EVENT,
    SL_FUNC_BLE_GATTC_CTRL,
    SL_FUNC_BLE_GATTC_EVENT,
    SL_FUNC_WIFI_CTRL,
    SL_FUNC_WIFI_EVENT,
} sl_func_list_t;


/*
 * @brief 		sl 回复命令查询处理，此函数为SDK内部调用
 *
 * @param		[in],maojr_func,查询的主功能代码，看sl_func_list_t
 * @param		[in],minor_func,查询的次功能代码，根据主功能代码相对应的次功能代码
 *
*/
void sl_rsp_list_find_deal(uint8_t maojr_func,uint8_t minor_func);

/*
 * @brief 		sl 命令发送，此函数为SDK内部调用
 *
 * @param		[in],maojr_func,发送的主功能代码
 * @param		[in],minor_func,发送的次功能代码
 * @param		[in],buf,发送的数据
 * @param		[in],len,发送的数据长度
 *
*/
void sl_cmd_tx(uint8_t major_func, uint8_t minor_func, uint8_t *buf, uint16_t len);

typedef void (*SL_UART_RX_CALLBACK)(uint8_t* /*buf*/, uint16_t /*len*/);

/**
 * @brief  	注册串口发送函数，需要注册此函数
 * @param  	[in],tx_cb 串口发送函数
 * @retval 	0 成功； 1 错误
 */
uint8_t sl_uart_reg_cb(SL_UART_TX_CALLBACK tx_cb);


/*
 * @brief 		sl SDK数据接收函数，串口接收到的数据都需要通过此函数给到SDK
 *
 * @param		[in],buf,接收的数据
 * @param		[in],len,接收的数据长度
 *
*/
void sl_cmd_recv(uint8_t *buf, uint16_t len);

/*
 * @brief 		sl cmd 数据处理，将此函数放入main或者创建单独线程
 *
*/
void sl_cmd_recv_deal_process(void);

/*
 * @brief 		sl cmd 初始化
 *
*/
void sl_cmd_init(void);

extern uint32_t sl_uart_rx_error;
extern uint32_t sl_gap_event_num;
#endif
