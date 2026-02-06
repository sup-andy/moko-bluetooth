#ifndef __MK__NANO__H__
#define __MK__NANO__H__
#include "beacon_common.h"

/* MK-PIR adv judge define */
#define MK_NANO_ADV_SERVICE_DATA_TYPE1           0x09

#define MK_NANO_ADV_SERVICE_DATA_TYPE2           0xFF
#define MK_NANO_ADV_SERVICE_DATA_TYPE_LEN        0x12


#define MK_NANO_NAME_STR           	 		"MK-NANO"


typedef enum//tirgger_status filter
{
    MK_NANO_ADV_TYPE_NORNAL                       =   0X00,
    MK_NANO_ADV_TYPE_TIRGGER                      =   0X01,
    MK_NANO_ADV_TYPE_ALL                          =   0X02,
}adv_type_e;


typedef enum//tirgger_status filter
{
    MK_NANO_TRIGGER_STATUS_NO_ALARM                           =   0xDD,
    MK_NANO_TRIGGER_STATUS_CUTOFF_ALARM                       =   0xFD,
    MK_NANO_TRIGGER_STATUS_BUTTON_ALARM                       =   0xCD,
    MK_NANO_TRIGGER_STATUS_BUTTON_AND_CUTOFF_ALARM            =   0xED
}trigger_status_e;


#define MK_NANO_TRIGGER_STATUS_NO_ALARM_STR                     "no_alarm"
#define MK_NANO_TRIGGER_STATUS_CUTOFF_ALARM_STR                 "cutoff_alarm"
#define MK_NANO_TRIGGER_STATUS_BUTTON_ALARM_STR                 "button_alarm"
#define MK_NANO_TRIGGER_STATUS_BUTTON_AND_CUTOFF_ALARM_STR      "button_and_cutoff_alarm"


#pragma pack(1)

//广播数据均为小端模式
typedef struct 
{
    uint16_t mf_id;
    uint8_t  adv_type;
    uint8_t  batt_vol;
    int16_t temperature;
    uint32_t sec_cnt;
    uint8_t  trigger_status;
    uint8_t mac_addr[MAC_HEX_LEN];
}mk_nano_adv_t;

typedef struct 
{
    uint8_t                     enable;
	char 					    mf_id[BUF_256];
    adv_type_e 					adv_type;
}mk_nano_rule_t;

typedef struct 
{
    uint16_t mf_id;
    uint8_t  adv_type;
    uint8_t  batt_vol;
    int16_t temperature;
    uint32_t sec_cnt;
    trigger_status_e  trigger_status;
    char adv_name[MAX_ADV_NAME_LEN+1];
}mk_nano_parse_t;

#pragma pack()


uint8_t mk_nano_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t mk_nano_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_nano_rule_t *rule);
uint8_t mk_nano_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_nano_parse_t *get_parse);

#endif



