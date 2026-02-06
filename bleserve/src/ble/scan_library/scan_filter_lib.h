#ifndef __SCAN_FILTER_LIB_H__
#define __SCAN_FILTER_LIB_H__

#include "scan_combine.h"
#include "beacon_includes.h"

#include "beacon_conn_include.h"


#define MAC_RULE_NUMBER                     10  //MAC过滤规则最大数量
#define NAME_RULE_NUMBER                    10  //NAME过滤规则最大数量
#define MAX_FILTER_NAME_LEN                 20  //NAME过滤规则最大长度
#define MIN_FILTER_RSSI						-127
#define MAX_FILTER_RSSI						0

#pragma pack(1)
typedef enum 
{
    RELATIONSHIP_NONE,
    RELATIONSHIP_MAC,
    RELATIONSHIP_NAME,
    RELATIONSHIP_RAW,
    RELATIONSHIP_NAME_AND_RAW,
    RELATIONSHIP_ALL,
    RELATIONSHIP_NAME_OR_RAW, 
    RELATIONSHIP_NAME_AND_MAC
}RulesRelation_t;/*MAC/NAME/RAW三者之间的关系*/


typedef struct
{
    char mac[BUF_256];
}mac_rule_t;


typedef struct
{
    char name[BUF_256];
}name_rule_t;


typedef struct
{
    int8_t                  rssi;
    RulesRelation_t         relationship;
    mac_rule_t              mac;
    name_rule_t             name;
    raw_rule_old_t              raw;
}scan_filter_rule_old_t;

typedef struct
{
    int8_t                  rssi;
    RulesRelation_t         relationship;
    mac_rule_t              mac;
    name_rule_t             name;
    raw_rule_t              raw;
}scan_filter_rule_t;

typedef enum
{
    DUP_FILTER_RULE_NONE,
    DUP_FILTER_RULE_MAC,
    DUP_FILTER_RULE_MAC_TYPE,
    DUP_FILTER_RULE_MAC_RAW,
}dup_rule_t;

#define MAX_DUP_FILTER_BEACON_NUM		1024

typedef struct scan_beacon
{
    beacon_type_t     type;//beacon设备类型
	uint8_t 	connectable;
    uint32_t    timer;
    uint64_t    timestamp;
    int8_t      rssi;
    uint8_t     mac[BLE_MAC_LEN];
    uint64_t    mac_key;   // 新增
    uint16_t    scan_count;
    uint8_t    adv_len;
    uint8_t    raw_len;
	uint8_t    *raw_data;
	struct scan_beacon *next;
} scan_beacon_t;

typedef struct scan_beacon_list {
    scan_beacon_t *head;
    scan_beacon_t *tail;
    uint32_t count;   // 维护节点数
} scan_beacon_list_t;




#pragma pack()


/**@brief 扫描过滤总接口.
 * @node  包含rssi、mac、name、raw_data过滤。
 *
 * @param[in] scan:       蓝牙扫描数据.
 * @param[in] rule:       扫描过滤规则
 *
 * @return                过滤成功：返回过滤后的设备类型.
 *                        过滤失败：返回BEACON_TYPE_ERROR.
 * retval:   			  看beacon_type_t
 */
beacon_type_t filter_all_rules(scan_beacon_t *scan,scan_filter_rule_t *rule);

#endif

