#ifndef __UNKNOWN_H__
#define __UNKNOWN_H__

#include "beacon_common.h"

#define MAX_FILTER_RAW_RULE_LEN                 29
#define UNKNOWN_RULE_NUMBER                     3
#define UNKNOWN_NAME_STR                        "Unknown"
#pragma pack(1) 

typedef enum 
{
    RELATIONSHIP_A,
    RELATIONSHIP_A_AND_B,
    RELATIONSHIP_A_OR_B,
    RELATIONSHIP_A_AND_B_AND_C,
    RELATIONSHIP_A_AND_B_OR_C,
    RELATIONSHIP_A_OR_B_OR_C,
}unknown_relationship_t;

typedef struct
{
    char data[BUF_256];
}raw_range_rule_t;

typedef struct 
{
    uint8_t                     enable;
    //unknown_relationship_t      relationship;
    //raw_range_rule_t            rule[UNKNOWN_RULE_NUMBER];
    raw_range_rule_t            rule;
}unknown_rule_t;


#define UNKNOWN_REPORT_MAC_MASK                 (1<<0)
#define UNKNOWN_REPORT_RSSI_MASK                (1<<1)
#define UNKNOWN_REPORT_TIMESTAMP_MASK           (1<<2)
#define UNKNOWN_REPORT_ADV_RAW_MASK             (1<<3)
#define UNKNOWN_REPORT_RSP_RAW_MASK             (1<<4)


uint8_t unknown_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,unknown_rule_t *rule);
uint8_t unknown_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);


#pragma pack() 
#endif

