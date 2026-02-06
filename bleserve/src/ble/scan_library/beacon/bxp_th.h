#ifndef __BEACONX_PRO_TH_H__
#define __BEACONX_PRO_TH_H__

#include "beacon_common.h"


#define BXP_TH_SERVICE_DATA_TYPE_LEN    0x13
#define BXP_TH_SERVICE_DATA_TYPE        0x16
#define BXP_TH_SERVICE_UUID             0xFEAB
#define BXP_TH_FRAME_TYPE               0x70

#define BXP_TH_NAME_STR         "Moko BeaconX Pro-T&H"

#define BXP_TH_ADV_INTERVAL_UNIT	100//MS
#pragma pack(1)
typedef struct
{
    uint16_t service_uuid;   //0xFEAB
    uint8_t frame_type; //0x70
    int8_t ranging_data;
    uint8_t adv_interval;
	//精度0.1°
    int16_t temperature;
	//精度0.1%
    uint16_t humidity;
    uint16_t batt_vol;
    uint8_t dev_type;
    uint8_t mac[BLE_MAC_LEN];
}bxp_th_raw_t;



typedef struct 
{
    uint8_t enable;
}bxp_th_rule_t;


typedef struct
{
    int8_t tx_power;
    int8_t ranging_data;
    uint16_t adv_interval;
    int16_t temperature;
    uint16_t humidity;
    uint16_t batt_vol;
    uint8_t dev_type;
}bxp_th_parse_t;

#pragma pack()





uint8_t bxp_th_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t bxp_th_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_th_rule_t *rule);
uint8_t bxp_th_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_th_parse_t *get_parse);

#endif

