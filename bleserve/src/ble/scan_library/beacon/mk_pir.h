#ifndef __MK_PIR_H__
#define __MK_PIR_H__
#include "beacon_common.h"

/* MK-PIR adv judge define */
#define MK_PIR_ADV_SERVICE_DATA_TYPE_LEN       0x1A
#define MK_PIR_ADV_SERVICE_DATA_TYPE           0xFF
#define MK_PIR_ADV_COMPANY_ID                  0x620A
#define MK_PIR_ADV_DATA_TYPE                   0x02
#define MK_PIR_ADV_DATA_LEN                    0x15

#define MK_PIR_NAME_STR            "MK-PIR"



/* MK-PIR Device-Status mask define */
#define GET_MK_PIR_SENSOR_DETECTION_STATUS(x)           ((x&0x01)>>0)
#define GET_MK_PIR_SENSOR_SENSITIVITY(x)                ((x&0x06)>>1)
#define GET_MK_PIR_DOOR_STATUS(x)                       ((x&0x08)>>3)
#define GET_MK_PIR_DELAY_RESPONSE_STATUS(x)             ((x&0x30)>>4)
#define GET_MK_PIR_DEVICE_STATUS_RFU(x)                 ((x&0xC0)>>6)

/* MK-PIR sensor_detection_status Value define */
#define MK_PIR_DELAY_RESPONSE_STATUS_LOW_VALUE                  0x00
#define MK_PIR_DELAY_RESPONSE_STATUS_MED_VALUE                  0x01
#define MK_PIR_DELAY_RESPONSE_STATUS_HIGH_VALUE                 0x02

/* MK-PIR door_status Value define */
#define MK_PIR_DOOR_STATUS_CLOSE_VALUE                          0x00
#define MK_PIR_DOOR_STATUS_OPEN_VALUE                           0x01

/* MK-PIR sensor_sensitivity Value define */
#define MK_PIR_SENSOR_SENSITIVITY_LOW_VALUE                     0x00
#define MK_PIR_SENSOR_SENSITIVITY_MED_VALUE                     0x01
#define MK_PIR_SENSOR_SENSITIVITY_HIGH_VALUE                    0x02

/* MK-PIR sensor_detection_status Value define */
#define MK_PIR_SENSOR_DETECTION_STATUS_NO_EFFECTIVE_VALUE       0x00
#define MK_PIR_SENSOR_DETECTION_STATUS_EFFECTIVE_VALUE          0x01





typedef enum//delay_response_status filter
{
    DELAY_RESPONSE_STATUS_LOW                  =   0,
    DELAY_RESPONSE_STATUS_MEDIUM               =   1,
    DELAY_RESPONSE_STATUS_HIGH                 =   2,
    DELAY_RESPONSE_STATUS_ALL                  =   3,
}delay_response_status_t;
    
typedef enum//door_status filter
{
    DOOR_STATUS_CLOSE                       =   0,
    DOOR_STATUS_OPEN                        =   1,
    DOOR_STATUS_ALL                         =   2,
}door_status_t;
    
typedef enum//sensor_sensitivity filter
{
	SENSOR_SENSITIVITY_LOW					=	0,
	SENSOR_SENSITIVITY_MEDIUM				=	1,
    SENSOR_SENSITIVITY_HIGH                 =   2,
    SENSOR_SENSITIVITY_ALL                  =   3,
}sensor_sensitivity_t;

typedef enum//sensor_detection_status filter
{
    SENSOR_DETECTION_STATUS_NO_EFFECTIVE    =   0,
    SENSOR_DETECTION_STATUS_EFFECTIVE       =   1,
    SENSOR_DETECTION_STATUS_ALL             =   2,
}sensor_detection_status_t;


#pragma pack(1)


typedef struct 
{
    uint16_t company_id;
    uint8_t type;
    uint8_t len;
    uint8_t dev_status;
    uint8_t rfu;
    uint8_t mac[BLE_MAC_LEN];
    uint8_t time[6];
    uint16_t batt_vol;
    uint16_t major;
    uint16_t minor;
    int8_t rssi_1m;
}mk_pir_adv_t;


typedef struct 
{
    uint8_t                     enable;
    delay_response_status_t     delay_response_status;
    door_status_t               door_status;
    sensor_sensitivity_t        sensor_sensitivity;
    sensor_detection_status_t   sensor_detection_status;
    uint16_t                    min_major;
    uint16_t                    max_major;
    uint16_t                    min_minor;
    uint16_t                    max_minor;
}mk_pir_rule_t;

typedef struct 
{
    struct
    {
        uint8_t delay_response_status;
        uint8_t door_status;
        uint8_t sensor_sensitivity;
        uint8_t sensor_detection_status;
        uint8_t time[6];//YY-MM-DD HH:MM:SS
        uint16_t batt_vol;
        uint16_t major;
        uint16_t minor;
        int8_t rssi_1m;
    }adv;

    struct
    {
        uint8_t have_data_flag;//0无回应包数据,1有回应包数据
        int8_t tx_power;
        char adv_name[MAX_ADV_NAME_LEN+1];
    }rsp;
}mk_pir_parse_t;


#pragma pack()


uint8_t mk_pir_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t mk_pir_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_pir_rule_t *rule);
uint8_t mk_pir_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_pir_parse_t *get_parse);

#endif



