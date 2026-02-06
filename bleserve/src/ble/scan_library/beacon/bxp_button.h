#ifndef __MOKO_BXP_BUTTON_H__
#define __MOKO_BXP_BUTTON_H__

#include "beacon_common.h"

/* BXP_Button judge define */
#define BXP_BUTTON_SERVICE_DATA_TYPE        0x16
#define BXP_BUTTON_SERVICE_UUID             0xFEE0
#define BXP_BUTTON_MIN_FRAME_TYPE           0x20
#define BXP_BUTTON_MAX_FRAME_TYPE           0x3F

#define BXP_BUTTON_RSP_SERVICE_DATA_TYPE	0X16
#define BXP_BUTTON_RSP_SERVICE_UUID			0XEA00

#define BXP_BUTTON_DEVICE_ID_MAX_LEN        6
#define BXP_BUTTON_ADV_NAME_MAX_LEN         10

#define BXP_BUTTON_NAME_STR         "Moko BeaconX Pro-AlarmButton"

#define BXP_BUTTON_FRAME_TYPE_OFFSET	0X20
typedef enum 
{
	SINGLE_PRESS_MODE = 0,
	DOUBLE_PRESS_MODE,
	LONG_PRESS_MODE,
	ABNORMAL_PRESS_MODE
}bxp_button_frame_type_t;

#pragma pack(1)

typedef struct 
{
    uint16_t service_uuid;  //0xFEE0
    uint8_t frame_type;
    uint8_t status_flag;
    uint16_t trigger_count;
    uint8_t other[0]; //后面不定长
} bxp_button_adv_t;

typedef struct 
{
    uint16_t service_uuid;
    uint8_t type;
    uint8_t full_scale;
    uint16_t motion_threshold;
    int16_t x_axis;
    int16_t y_axis;
    int16_t z_axis;
    int16_t temperature;
    int8_t  ranging_data;
    uint16_t batt_vol;
    uint8_t mac[BLE_MAC_LEN];
} bxp_button_rsp_t;  //回应包数据


typedef struct 
{
    uint8_t enable;
    uint8_t single_press;
    uint8_t double_press;
    uint8_t long_press;
    uint8_t abnormal_inactivity;
}bxp_button_rule_t;

typedef struct 
{
    struct
    {
        bxp_button_frame_type_t frame_type;
		uint8_t passwd_verify;
		uint8_t alarm_status;
     //   uint8_t status_flag;
        uint16_t trigger_count;
        uint8_t dev_id_len;
        uint8_t dev_id[BXP_BUTTON_DEVICE_ID_MAX_LEN];
        uint8_t fw_type;
        char adv_name[MAX_ADV_NAME_LEN+1];
    }adv;

    struct
    {
        uint8_t have_data_flag;//0无回应包数据,1有回应包数据
        uint8_t frame_type;
        char scale_str[4];
        uint16_t motion_threshold;
        int16_t x_axis;
        int16_t y_axis;
        int16_t z_axis;
		//精度0.1
        int16_t temperature;
        int8_t  ranging_data;
        uint16_t batt_vol;
        int8_t tx_power;
    }rsp;

} bxp_button_parse_t;

#pragma pack()


uint8_t bxp_button_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t bxp_button_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_button_rule_t *rule);
uint8_t bxp_button_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_button_parse_t *get_parse);

#endif



