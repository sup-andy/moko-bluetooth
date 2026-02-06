#ifndef __IBEACON_H__
#define __IBEACON_H__

#include "beacon_common.h"

/* ibeacon define */
#define IBEACON_NAME_STR                "iBeacon"

/* ibeacon judge define */
#define IBEACON_SERVICE_DATA_TYPE_LEN   0X1A
#define IBEACON_SERVICE_DATA_TYPE       0xFF
#define IBEACON_SERVICE_UUID            0x004c
#define IBEACON_FRAME_TYPE              0X02
#define IBEACON_DATA_LEN                0X15


#pragma pack(1) 
typedef struct 
{
    uint16_t service_uuid;
    uint8_t type;
    uint8_t len;
    uint8_t uuid[IBEACON_UUID_LEN];
    uint16_t major;
    uint16_t minor;
    int8_t rssi_1m;
}ibeacon_raw_t;




typedef struct 
{
    uint8_t enable;//0:不保留beacon 1 保留beacon.
    uint16_t min_major;
    uint16_t max_major;
    uint16_t min_minor;
    uint16_t max_minor;
    char uuid[BUF_256];
    //uint8_t uuid_len;
}ibeacon_rule_t;

typedef struct
{
    uint16_t major;
    uint16_t minor;
    int8_t rssi_1m;
    uint8_t uuid[IBEACON_UUID_LEN];
}ibeacon_parse_t;



#pragma pack() 


uint8_t ibeacon_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t ibeacon_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,ibeacon_rule_t *rule);
uint8_t ibeacon_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,ibeacon_parse_t *get_parse);


#endif

