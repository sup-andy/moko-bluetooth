#ifndef __BLE__USER__H__
#define __BLE__USER__H__
#include "ble_init.h"
#include "ble_conn_comm.h"
#include "scan_dup_filter.h"


#define ADV_FIFO_PROCESS_THRESHOLD	5

/*
 * @brief		ble 应用处理
*/
void ble_process(void);

/*
 * @brief		设置清除ble扫描数据
*/
void set_clear_scan_datat_flag(void);

extern uint32_t scan_in_num;
extern uint32_t scan_out_num;
extern uint32_t filter_num;

uint16_t get_scan_beacon_num(void);
void scan_combine_data_deal(scan_beacon_t *scan_data);
void ble_scan_data_fifo_in(ble_scan_data_t *new_data);
void  ble_scan_switch_process(void);
void scan_data_fifo_out(void);




#endif
