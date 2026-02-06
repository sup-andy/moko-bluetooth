#ifndef __BEACONX_PRO_ACC_H__
#define __BEACONX_PRO_ACC_H__

#include "beacon_common.h"

/* bxp_acc judge define */
#define BXP_ACC_SERVICE_DATA_TYPE_LEN   0x18
#define BXP_ACC_SERVICE_DATA_TYPE       0x16
#define BXP_ACC_SERVICE_UUID            0xFEAB
#define BXP_ACC_FRAME_TYPE              0x60


#define BXP_ACC_NAME_STR            "Moko BeaconX Pro-ACC"

#define BXP_ACC_ADV_INTERVAL_UNIT	100//MS
#define BXP_ACC_MOTION_THRESHOLD_UNIT	100//mg

#pragma pack(1)

typedef struct
{
    uint16_t service_uuid;  //0xFEAB
    uint8_t frame_type;     //0x60
    int8_t ranging_data;
    uint8_t adv_interval;
    uint8_t data_rate;
    uint8_t scale;
    uint8_t threshold;
	//需要除以16 然后乘以量程对应的精度
    int16_t x_axis;
    int16_t y_axis;
    int16_t z_axis;
    uint16_t batt_vol;
    uint8_t rfu;
    uint8_t mac[BLE_MAC_LEN];
}bxp_acc_raw_t;


typedef struct 
{
    uint8_t enable;
}bxp_acc_rule_t;


typedef struct
{
    int8_t tx_power;
    int8_t ranging_data;
    uint16_t adv_interval;
    uint8_t rate;
    char scale_str[4];
    uint16_t motion_threshold;
	//转换后的三轴数据，单位mg
    int16_t x_axis;
    int16_t y_axis;
    int16_t z_axis;
    uint16_t batt_vol;
}bxp_acc_parse_t;



#pragma pack()


uint8_t bxp_acc_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t bxp_acc_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_acc_rule_t *rule);
uint8_t bxp_acc_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_acc_parse_t *get_parse);


#endif


