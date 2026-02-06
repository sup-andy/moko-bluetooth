#ifndef __EDDYSTONE_UID_H__
#define __EDDYSTONE_UID_H__

#include "beacon_common.h"

/* eddystone define */
#define EDDYSTONE_ADV_TYPE1             0x03
#define EDDYSTONE_ADV_TYPE1_DATA_LEN    0x02
#define EDDYSTONE_ADV_TYPE2             0X16
#define EDDYSTONE_ADV_TYPE2_DATA_LEN    0x16
#define EDDYSTONE_UUID                  0xFEAA
#define EDDYSTONE_UID                   0X00
#define EDDYSTONE_URL                   0X10    
#define EDDYSTONE_TLM                   0X20
#define EDDYSTONE_UID_NAME_STR          "EddyStone-UID"

#pragma pack(1)

typedef struct 
{
    uint16_t service_uuid;
    uint8_t frame_type;
    int8_t rssi_0m;
    uint8_t namespace[EDDYSTONE_UID_NAMESPACE_LEN];
    uint8_t instance[EDDYSTONE_UID_INSTANCE_LEN];
}eddystone_uid_raw_t;



typedef struct 
{
    uint8_t enable; //0:不保留beacon 1 保留beacon.
    char namespace[BUF_256];
    char instance[BUF_256];
}eddystone_uid_rule_t;


typedef struct 
{
    int8_t rssi_0m;
    uint8_t namespace[EDDYSTONE_UID_NAMESPACE_LEN];
    uint8_t instance[EDDYSTONE_UID_INSTANCE_LEN];
}eddystone_uid_parse_t;


#pragma pack()


uint8_t eddystone_uid_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t eddystone_uid_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_uid_rule_t *rule);
uint8_t eddystone_uid_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_uid_parse_t *get_parse);


#endif


