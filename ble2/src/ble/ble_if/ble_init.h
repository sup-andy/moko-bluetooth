#ifndef __BLE__INIT__H__
#define __BLE__INIT__H__

#include <stdint.h>
#include <string.h>
#include "ble_central.h"
#include "ble_peripheral.h"
#include "sl_ble_user.h"






#pragma pack(1)
typedef struct
{
	ble_conn_data_t conn_data;
	uint8_t connectable;
	int8_t rssi;
	uint8_t adv_data[251];
	//所有的广播长度
	uint8_t raw_len;
	//广播包长度
	uint8_t adv_len;
}ble_scan_data_t;
#pragma pack()

typedef enum
{
	BLE_PHY_42_1M=0,
	BLE_PHY_50_1M,
	BLE_PHY_42_50_1M,
	BLE_PHY_CODED,
}ble_phy_filter_t;

#define MIN_BLE_ADV_IBEACON_INTERVAL	1
#define MAX_BLE_ADV_IBEACON_INTERVAL	100

#define BLE_ADV_IBEACON_INTERVAL_UNIT	100 //ms
#define MAX_BLE_ADV_IBEACON_TXPOWER_SEQ	ESP_PWR_LVL_P21
#define MIN_BLE_ADV_IBEACON_RSSI_1M		-100
#define MAX_BLE_ADV_IBEACON_RSSI_1M		0



typedef void (*BLE_SCAN_CALLBACK)(ble_scan_data_t *);


/*
 * @brief		蓝牙初始化
 *
*/
void ble_init(void);

/*
 * @brief		获取蓝牙mac地址
 *
 * @param[out]	mac,指向mac的指针
 *
 * @retval		0/1
*/
uint8_t get_ble_mac(uint8_t *mac);

/*
 * @brief		设置蓝牙广播内容，以及开始蓝牙广播
 *
*/
void ble_adv_set_start(void);

/*
 * @brief		设置蓝牙广播内容，以及开始蓝牙广播
 *
*/
void ble_adv_stop(void);

/*
 * @brief		设置蓝牙扫描参数以及开始扫描
 *
*/
void ble_scan_set_start(void);

/*
 * @brief		停止蓝牙扫描
 *
*/
void ble_scan_stop(void);


/*
 * @brief		注册蓝牙扫描到设备回调处理函数
 *
 * @param[in]	cb,回调函数
*/
void ble_scan_reg_cb(BLE_SCAN_CALLBACK cb);


/*
 * @brief		获取当前蓝牙广播状态
 *
 * @retval		0/1
*/
uint8_t get_ble_adv_state(void);


/*
 * @brief		获取当前蓝牙扫描状态
 *
 * @retval		0/1
*/
uint8_t get_ble_scan_state(void);

/*
 * @brief		设备扫描phy，需要重启开启扫描生效
 *
 * @param[in]	phy,看ble_phy_filter_t
*/
void ble_scan_set_phy(ble_phy_filter_t phy);

/*
 * @brief		设备扫描方式，需要重启开启扫描生效
 *
 * @param[in]	scan_type,看esp_ble_scan_type_t
*/

void ble_scan_set_scanmode(esp_ble_scan_type_t scan_type);


/*
 * @brief		ibeacon广播设置以及开始广播
 *
 * @param[in]	ibeacon,ibeacon参数
*/
//void ble_ibeacon_adv(ble_ibeacon_adv_t ibeacon);

/*
 * @brief		ble gatt层面初始化
 *
*/

void ble_gatt_init(void);

extern uint32_t scan_int_num ;
extern uint32_t scan_error_num ;
extern uint32_t scan_int_deal_num;

#endif

