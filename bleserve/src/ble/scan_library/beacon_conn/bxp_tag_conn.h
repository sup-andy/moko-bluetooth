#ifndef __BXP__TAG__CONN__H__
#define __BXP__TAG__CONN__H__
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//通过2A28标准特征获取软件版本，软件版本包含bxp-t
#define BXP_T_IDENTIFY	"BXP-T"

#define BXP_T_COMM_SERVICE_UUID					0XAA00
#define BXP_T_COMM_CMD_UUID						0XAA01
#define BXP_T_COMM_NOTIFY_UUID					0XAA01
#define BXP_T_COMM_3AXIS_NOTIFY_UUID			0XAA06
#define BXP_T_COMM_PASSWD_VERTIFY_UUID			0XAA07


#define BXP_T_COMM_CMD_MASTER_HEAD				0XEA
#define BXP_T_COMM_CMD_SLAVE_HEAD				0XEB
#define BXP_T_COMM_CMD_READ						0X00
#define BXP_T_COMM_CMD_WRITE					0X01
#define BXP_T_COMM_CMD_NOTIFY					0X02
#define MIN_BXP_T_COMM_CMD_LEN					4

#define BXP_T_WRITE_SUCCESS_FLAG				0XAA
#define BXP_T_WRITE_FALSE_FLAG					0X00

#define BXP_T_CMD_PASSWD_VERIFY_EN				0X53
#define BXP_T_CMD_PASSWD_VERIFY					0X51
#define BXP_T_CMD_BATT_V						0X4A
#define BXP_T_CMD_SENSOR_STATUS					0X4f
#define BXP_T_CMD_3AXIS_PARAM					0X21
#define BXP_T_CMD_CLOSE_DEV						0X26
#define BXP_T_CMD_GET_CHANNEL_TYPE				0X31
#define BXP_T_CMD_GET_CHANNEL_TRIGGER_PARAM		0X24
#define BXP_T_CMD_MOTION_TRIGGER_NUM			0X4D
#define BXP_T_CMD_CTRL_LED						0X59
#define BXP_T_CMD_CHANNEL_ADV_PARAM				0X22
					


#define MIN_BXP_T_PASSWD_LEN						1
#define MAX_BXP_T_PASSWD_LEN						16

#define BXP_T_COMM_ERROR_TIMEOUT					2000 //ms

#pragma pack(1)

typedef struct
{
	char product_model[20+1];
	char hardware_ver[20+1];
	char software_ver[20+1];
	char firmware_ver[20+1];
	char company_name[30+1];
	uint8_t sensor_status;
}bxp_tag_dev_info_t;
typedef struct 
{
	uint16_t batt_v;
}bxp_tag_dev_status_t;
typedef struct
{
	uint8_t head;
	uint8_t flag;
	uint8_t cmd; 
	uint8_t len;
	uint8_t data[];
}bxp_tag_cmd_format_t;

#define  BXP_T_ADV_CHANNEL_NUM		6
typedef struct
{
	uint8_t channel_type[BXP_T_ADV_CHANNEL_NUM];
}bxp_tag_channel_type_t;

typedef uint16_t bxp_tag_motion_trigger_num_t;


typedef struct 
{
	uint8_t dev_type;
	uint8_t sensor_state;
}bxp_tag_sensor_state_t;




#define BXP_T_GREEN_IO		1
#define BXP_T_BLUE_IO		2
#define BXP_T_RED_IO		3

#define MIN_BXP_T_LED_FLASH_INTERVAL	100
#define MAX_BXP_T_LED_FLASH_INTERVAL	10000
#define MIN_BXP_T_LED_FLASH_TIME		1
#define MAX_BXP_T_LED_FLASH_TIME		600

typedef struct 
{
	uint8_t led_io;
	uint16_t flash_interval;
	uint16_t flash_time;
}bxp_tag_ctrl_led_t;

typedef enum 
{
	BXP_T_3AXIS_2G = 0,
	BXP_T_3AXIS_4G = 1,
	BXP_T_3AXIS_8G = 2,
	BXP_T_3AXIS_16G = 3,
}bxp_tag_3axis_full_scale_t;


#define MIN_BXP_T_3AXIS_SAMPLING_RATE	0
#define MAX_BXP_T_3AXIS_SAMPLING_RATE	4
#define MIN_BXP_T_3AXIS_SENSITIVITY		1
#define MAX_BXP_T_3AXIS_SENSITIVITY		255

typedef struct
{
	uint8_t sampling_rate;
	uint8_t full_scale;
	uint8_t sensitivity;
}bxp_tag_3axis_param_t;

typedef struct 
{
	int16_t x_axis_data;
	int16_t y_axis_data;
	int16_t z_axis_data;
}bxp_tag_3axis_data_t;

#define MAX_BXP_T_ADV_CHANNEL_NUM		6
#define MIN_BXP_T_ADV_INTERVAL			1
#define MAX_BXP_T_ADV_INTERVAL			100
typedef enum 
{
	BXP_T_ADV_UID 		= 0X00,
	BXP_T_ADV_URL 		= 0X10,
	BXP_T_ADV_TLM		= 0X20,
	BXP_T_ADV_IBEACON 	= 0X50,
	BXP_T_ADV_TAG		= 0X80,
	BXP_T_ADV_DISABLE	= 0XFF,
}bxp_tag_adv_type_t;

__attribute__((unused)) static uint8_t bxp_tag_tx_power_is_ok(int8_t tx_power)
{
	const static int8_t power[] = {-20,-16,-12,-8,-4,0,3,4,6};
	for(uint8_t i=0 ; i<(sizeof(power)/sizeof(int8_t)); i++)
	{
		if(tx_power==power[i])
			return 1;
	}
	return 0;
}
typedef struct 
{
	uint8_t channel;
	uint8_t adv_interval;
	uint16_t adv_time;
	uint16_t adv_stop_time;
	int8_t	rssi;
	int8_t tx_power;
}bxp_tag_adv_param_t;

#pragma pack()

#endif

