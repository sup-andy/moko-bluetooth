#ifndef __BEACONX_PRO_DEVICE_INFO_H__
#define __BEACONX_PRO_DEVICE_INFO_H__
#include "beacon_common.h"

/* BXP_DeviceInfo judge define */
#define BXP_DEVICEINFO_JUDGE_ADV_LEN            0x12
#define BXP_DEVICEINFO_JUDGE_ADV_TYPE           0x16
#define BXP_DEVICEINFO_JUDGE_SERVICE_UUID       0xFEAB
#define BXP_DEVICEINFO_JUDGE_FRAME_TYPE         0x40


#define BXP_DEVICE_INFO_NAME_STR            "Moko BeaconX Pro-DeviceInfo"


#define BXP_DEVINFO_ADV_INTERVAL_UNIT		100// MS
#pragma pack(1) 

typedef struct 
{
    uint16_t service_uuid;
    uint8_t frame_type;
    int8_t ranging_data;
    uint8_t adv_interval;
    uint16_t battery_voltage;
    uint8_t device_property_indicator;
    uint8_t switch_status_indicator;
    uint8_t mac[BLE_MAC_LEN];
    uint16_t fw_version;
}bxp_deviceinfo_raw_t;



typedef struct 
{
    uint8_t enable;
}bxp_deviceinfo_rule_t;



typedef struct 
{
    struct
    {
        int8_t tx_power;
        int8_t ranging_data;
        uint16_t adv_interval;
        uint16_t battery_voltage;
		uint8_t passwd_verify;
		uint8_t have_light_sensor;
		//不需要此数据，在底层可以知道是否可连接
	//	uint8_t connectable;
		uint8_t light_sensor_status;
      //  uint8_t device_property_indicator;
      //  uint8_t switch_status_indicator;
      	uint8_t major_ver;
	  	uint8_t minor_ver;
		uint8_t patch_ver;
     //   uint16_t fw_version;
    }adv;

    struct
    {
        uint8_t have_data_flag;//0无回应包数据,1有回应包数据
        char adv_name[MAX_ADV_NAME_LEN+1];
    }rsp;
}bxp_deviceinfo_parse_t;


#pragma pack() 



uint8_t bxp_deviceinfo_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t bxp_deviceinfo_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_deviceinfo_rule_t *rule);
uint8_t bxp_deviceinfo_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_deviceinfo_parse_t *get_parse);


#endif
