#ifndef __BLE__DATA__REPORT__DEAL__H__
#define __BLE__DATA__REPORT__DEAL__H__
#include "scan_dup_filter.h"
#include "cJSON.h"
#include "bleserve.h"


//20241217 by ysh,修改此值时需要对应修改配置mbedtls的outbuf len
#define MAX_BLE_REPORT_LEN		3000


//使用字符串处理添加beacon数据时，beacon数据缓存大小
#define BEACON_CACHE_SIZE				1000

#define REPORT_JSON_BUF_SIZE			(1024*512)

#define BEACON_REPORT_TIMEOUT			500

typedef struct report_data_t
{
    cJSON *root_json;
    cJSON *data_json;
	char data[MAX_HEXBUF_SIZE];
    uint16_t item_num;
}report_data_t;


/*
 * @brief		清除扫描上报的数据
*/
void clear_scan_report_data(void);

/*
 * @brief		扫描上报数据json组包添加，当json包长超过MAX_BLE_REPORT_LEN会自动触发数据包上报
 * 
 * @param		[in],ble_data,需要添加到json中的ble数据
*/
void scan_data_json_add(scan_beacon_t *ble_data);

/*
 * @brief		扫描上报json组包超时处理，超时上报
*/
void scan_data_report_timeout_deal(void);

void scan_data_json_format();

#endif


