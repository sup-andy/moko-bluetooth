#ifndef __BEACONX_PRO_IBEACON_H__
#define __BEACONX_PRO_IBEACON_H__
#include "beacon_common.h"

/* BXP_iBeacon adv judge define */
#define BXP_IBEACON_ADV_SERVICE_DATA_TYPE_LEN       0x1A
#define BXP_IBEACON_ADV_SERVICE_DATA_TYPE           0xFF
#define BXP_IBEACON_ADV_SERVICE_UUID                0x004c
#define BXP_IBEACON_ADV_DATA_TYPE                   0x02
#define BXP_IBEACON_ADV_DATA_LEN                    0x15

/* BXP_iBeacon rsp judge define */
#define BXP_IBEACON_RSP_SERVICE_DATA_TYPE_LEN   	0x1A
#define BXP_IBEACON_RSP_SERVICE_DATA_TYPE       	0x16
#define BXP_IBEACON_RSP_SERVICE_UUID            	0xFEAB
#define BXP_IBEACON_RSP_FRAME_TYPE              	0x50

#define	BXP_IBEACON_NAME_STR			"Moko BeaconX Pro-iBeacon"

#pragma pack(1)


typedef struct 
{
    uint16_t service_uuid;  //0x4C00
    uint8_t data_type;      //0x02
    uint8_t len;        //0x15
    uint8_t uuid[IBEACON_UUID_LEN];
    uint16_t major;
    uint16_t minor;
    int8_t rssi_1m;
}bxp_ibeacon_adv_t;

typedef struct 
{
    uint16_t service_uuid;  //0xFEAB
    uint8_t frame_type;     //0x50
    int8_t rssi_1m; //0~127
    uint8_t adv_interval;   //1~100
    uint8_t uuid[IBEACON_UUID_LEN];
    uint16_t major;
    uint16_t minor;
}bxp_ibeacon_rsp_t;


typedef struct 
{
	uint8_t enable;
	uint16_t min_major;
	uint16_t max_major;
	uint16_t min_minor;
	uint16_t max_minor;
	char uuid[BUF_256];
	uint8_t uuid_len;
}bxp_ibeacon_rule_t;

typedef struct 
{
    int8_t tx_power;
    int8_t rssi_1m;
    uint8_t adv_interval;   //1~100
    uint8_t uuid[IBEACON_UUID_LEN];
    uint16_t major;
    uint16_t minor;
}bxp_ibeacon_parse_t;


#pragma pack()


uint8_t bxp_ibeacon_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t bxp_ibeacon_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_ibeacon_rule_t *rule);
uint8_t bxp_ibeacon_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_ibeacon_parse_t *get_parse);

#endif



