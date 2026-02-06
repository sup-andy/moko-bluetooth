#ifndef __SL__BLE__USER__H__
#define __SL__BLE__USER__H__

#include <stdint.h>
#include <stdio.h>
//#include "esp_struct.h"
#include <sl_sys_cmd.h>
#include <sl_ble_gap_cmd.h>
#include <sl_ble_gatts_cmd.h>
#include <sl_ble_gattc_cmd.h>

//#include "hardware_config.h"
//#include "ota.h"



//#define SL_UART_PORT					UART_NUM_1
#define SL_UART_BAUD                    2000000      /* 波特率 */
#define SL_UART_RX_BUF_SIZE             4096
#define SL_UART_TX_BUF_SIZE             2048

///#define SL_UART_TX_PIN					SL_BLE_TX_PIN			
//#define SL_UART_RX_PIN					SL_BLE_RX_PIN



#define SL_UART_EVENT_QUEUE_SIZE        128

/*
 * @brief  		sl ble init,复位蓝牙模块，注册接口等
*/
void sl_ble_init();


/*
 * @brief  		获取sl ble dfu固件版本，需要等到sl_ble_init初始化后才能调用
 *
 * @retval		固件版本
*/
int get_sl_ble_version();


extern uint32_t sl_ble_task_num;
#endif
