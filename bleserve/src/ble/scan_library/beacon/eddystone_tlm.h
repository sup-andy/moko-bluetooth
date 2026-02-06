#ifndef __EDDYSTONE_TLM_H__
#define __EDDYSTONE_TLM_H__

#include "beacon_common.h"

/* eddystone define */
#define EDDYSTONE_ADV_TYPE1             0x03
#define EDDYSTONE_ADV_TYPE1_DATA_LEN    0x02
#define EDDYSTONE_ADV_TYPE2             0X16
#define EDDYSTONE_UUID                  0xFEAA
#define EDDYSTONE_UID                   0X00
#define EDDYSTONE_URL                   0X10
#define EDDYSTONE_TLM                   0X20
#define EDDYSTONE_TLM_NAME_STR          "EddyStone-TLM"

#pragma pack(1)
typedef enum
{
    TLM_VERSION_FILTER_0    =   0,
    TLM_VERSION_FILTER_1    =   1,
    TLM_VERSION_FILTER_ALL  =   2,
}tlm_version_filter_t;


typedef struct 
{
    uint16_t service_uuid;
    uint8_t frame_type;
    uint8_t tlm_version;
    uint16_t batt_vol;
    int16_t chip_temp;    
    uint32_t adv_cnt;
    uint32_t sec_cnt;
}eddystone_tlm_raw_t;

typedef struct
{
    uint8_t                     enable; //0:不保留beacon 1 保留beacon.
    tlm_version_filter_t        version;  //0:0x00 / 1:0x01 /2:all 
}eddystone_tlm_rule_t;


typedef struct 
{
    uint8_t tlm_version;
    uint16_t batt_vol;
	//此值需要除以256，实际值有小数部分
    int16_t chip_temp;    
    uint32_t adv_cnt;
    uint32_t sec_cnt;
}eddystone_tlm_parse_t;


#pragma pack()


uint8_t eddystone_tlm_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t eddystone_tlm_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_tlm_rule_t *rule);
uint8_t eddystone_tlm_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_tlm_parse_t *get_parse);

#endif
