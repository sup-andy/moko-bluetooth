#ifndef	__SCAN_DATA_COMBINE_H__
#define __SCAN_DATA_COMBINE_H__

#include <stdint.h>
#include "ble_init.h"


#define SCAN_RSP_TIMEOUT_MS	10
#define MAX_SCAN_COMBINE_LIST_NUM	400


#pragma pack(1) 
struct scan_data_get
{
	uint32_t timer;
	uint8_t mac[6];
	esp_ble_addr_type_t addr_type;
	int8_t rssi;
	uint8_t  connectable;
	uint8_t adv_len;
	uint8_t raw_len;
	uint8_t *raw_data;
	struct scan_data_get *next;
};
typedef struct scan_data_get scan_data_get_t;

#pragma pack()
typedef  void( *SCAN_COMBINE_DEAL_FUN)(struct scan_data_get *);



/**@brief 扫描数据广播包和回应包组包初始化.
 *
 * @param[in] callback:       组包完成后回调函数.
 */
void scan_combine_init(SCAN_COMBINE_DEAL_FUN callback);


/**@brief 组包缓存清除
 * @node  关闭扫描时调用.
 */
void scan_data_get_list_free(void);


/**@brief 扫描数据加入组包缓存.
 *
 * @param[in] mac:        蓝牙设备MAC.
 * @param[in] rssi:       蓝牙设备RSSI
 * @param[in] raw_data:   蓝牙设备广播数据
 * @param[in] raw_len:    蓝牙设备广播数据长度
 * @param[in] is_rsp:     广播数据是否是回应包
 */
void scan_combine_add(uint8_t *mac,int8_t rssi,uint8_t *raw_data,uint8_t raw_len,uint8_t is_rsp,uint8_t connectable,esp_ble_addr_type_t addr_type);


/**@brief 扫描数据广播包和回应包组包处理.
 * @node  需要在主循环中调用。
 */
void scan_combine_process(void);

extern uint32_t scan_combine_in_num1;
extern uint32_t scan_combine_in_num2;
extern uint32_t scan_combine_in_num3;
extern uint32_t scan_combine_in_num4;



extern uint32_t scan_combine_out_num;

#endif
