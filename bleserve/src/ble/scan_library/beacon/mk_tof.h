#ifndef __MK__TOF__H__
#define __MK__TOF__H__
#include "beacon_common.h"

/* MK-PIR adv judge define */
#define MK_TOF_ADV_SERVICE_DATA_TYPE_LEN       0x12
#define MK_TOF_ADV_SERVICE_DATA_TYPE           0xFF

#define MK_TOF_ADV_BEACON_CODE				   0X6C07
#define MK_TOF_ADV_SUB_TYPE					   0X01


#define MK_TOF_NAME_STR           	 		"MK-TOF"

#define MK_TOF_USER_DATA_LEN					2
#define MAX_MK_TOF_MFG_RULE_NUM					10
#define MK_TOF_MFG_CODE_LEN						2



#pragma pack(1)

//广播数据均为小端模式
typedef struct 
{
    uint16_t company_id;
    uint16_t beacon_type;
    uint16_t batt_vol;
    uint8_t reserve1;
	uint16_t reserve2;
	uint16_t ranging_distance;
	uint8_t user_data[MK_TOF_USER_DATA_LEN];
	uint8_t sub_type;
	uint8_t last_mac[2];
	uint8_t reserve3;
}mk_tof_adv_t;

typedef struct 
{
    uint8_t                     enable;
	//uint8_t 					mfg_code_num;
	char 					mfg_code[BUF_256];
}mk_tof_rule_t;

typedef struct 
{
    struct
    {
        uint16_t beacon_code;
		uint16_t mfg_code;
		uint16_t batt_vol;
		uint8_t user_data[MK_TOF_USER_DATA_LEN];
		uint16_t ranging_distance;
        uint8_t sub_type;
    }adv;

    struct
    {
        uint8_t have_data_flag;//0无回应包数据,1有回应包数据
        char adv_name[MAX_ADV_NAME_LEN+1];
    }rsp;
}mk_tof_parse_t;

#pragma pack()


uint8_t mk_tof_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t mk_tof_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_tof_rule_t *rule);
uint8_t mk_tof_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_tof_parse_t *get_parse);

#endif



