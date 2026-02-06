#ifndef __BXP_TAG_INFO_H__
#define __BXP_TAG_INFO_H__
#include "beacon_common.h"


/* BXP_Tag judge define */
#define BXP_TAG_SERVICE_DATA_TYPE       0x16
#define BXP_TAG_SERVICE_UUID            0xEA01
#define BXP_TAG_FRAME_TYPE              0x80


#define BXP_TAG_INFO_NAME_STR           "Moko BeaconX Pro-Tag Info"
#define MAX_TAG_ID_LEN                  (6)
#define MAX_TAG_ID_RULE_NUM             (10)
#define BXP_TAG_TAG_ID_OFFSET			20
#define BXP_TAG_MAX_NAME_LEN            (20)


#pragma pack(1) 
typedef struct 
{
    uint16_t service_uuid;  //0xEA01
    uint8_t frame_type;     //0x10
    uint8_t sensor_status;
    uint16_t hall_trigger_event_count;
    uint16_t motion_trigger_event_count;
    uint16_t x_axis;
    uint16_t y_axis;
    uint16_t z_axis;
	//20231017 by ysh,兼容bxp-s
    int16_t temperature;
	uint16_t humidity;
    uint16_t batt_vol;  //2000~4142
    uint8_t tag_id[0];
} bxp_tag_adv_t;

typedef struct 
{
    uint8_t enable;
    uint8_t precise;
    uint8_t reverse;
    char id[BUF_256];

}bxp_tag_rule_t;


typedef struct 
{
    struct
    {
       // uint8_t sensor_status;
       	uint8_t rfu							:2;
	   	uint8_t have_flash					:1;
		uint8_t have_humidity_sensor		:1;
		uint8_t have_temperature_sensor		:1;
		uint8_t have_accelerometer_sensor	:1;
		uint8_t accelerometer_check_move	:1;
       	uint8_t hall_sensor_status			:1;
	   	
        uint16_t hall_trigger_event_count;
        uint16_t motion_trigger_event_count;
        int16_t x_axis;
        int16_t y_axis;
        int16_t z_axis;
		//精度0.1°
		int16_t temperature;
		//精度0.1%
		uint16_t humidity;
        uint16_t batt_vol;  //2000~4142
        uint8_t tag_id_len;
        uint8_t tag_id[MAX_TAG_ID_LEN];
    }adv;

    struct
    {
        uint8_t have_data_flag;//0无回应包数据,1有回应包数据
        char adv_name[MAX_ADV_NAME_LEN+1];
    }rsp;

} bxp_tag_parse_t;



#pragma pack() 


uint8_t bxp_tag_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t bxp_tag_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_tag_rule_t *rule);
uint8_t bxp_tag_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_tag_parse_t *get_parse);


#endif



