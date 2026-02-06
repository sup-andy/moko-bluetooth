#ifndef __BXP__B__D__CONN__H__
#define __BXP__B__D__CONN__H__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>


//v1.0.8之前固件通过180A特征获取固件版本
//V2.0.X固件通过AA01下02B命令获取固件版本

//通过AA01特征读取软件版本识别设备
//20250818 by ysh,为了兼容一些特殊固件后续不在使用BXP_B_D_IDENTIFY是被bxp-b-d而是用bxp_b_d_judge
#define BXP_B_D_IDENTIFY							"BXP-B-D"

#define BXP_B_D_COMM_SERVICE						0XAA00
#define BXP_B_D_COMM_WRITE_UUID						0XAA01
#define BXP_B_D_COMM_NOTIFY_UUID					0XAA01
#define BXP_B_D_COMM_3AXIS_NOTIFY_UUID				0XAA06
#define BXP_B_D_COMM_PASSWD_VERTIFY_UUID			0XAA07


#define BXP_B_D_COMM_CMD_MASTER_HEAD				0XEA
#define BXP_B_D_COMM_CMD_SLAVE_HEAD					0XEB
#define BXP_B_D_COMM_CMD_READ						0X00
#define BXP_B_D_COMM_CMD_WRITE						0X01
#define BXP_B_D_COMM_CMD_NOTIFY						0X02
#define MIN_BXP_B_D_COMM_CMD_LEN					4

#define BXP_B_D_WRITE_SUCCESS_FLAG					0XAA
#define BXP_B_D_WRITE_FALSE_FLAG					0X00

#define BXP_B_D_CMD_PASSWD_VERIFY_EN				0X23
#define BXP_B_D_CMD_PASSWD_VERIFY					0X55
#define BXP_B_D_CMD_BATT							0X4A
#define BXP_B_D_CMD_SINGLE_ALARM_NUM				0X52
#define BXP_B_D_CMD_DOUBLE_ALARM_NUM				0X53
#define BXP_B_D_CMD_LONG_ALARM_NUM					0X54
#define BXP_B_D_CMD_ALARM_STATUS					0x59
#define BXP_B_D_CMD_REMOVE_ALARM					0X41
#define BXP_B_D_CMD_CTRL_LED						0X3E
#define BXP_B_D_CMD_CTRL_BUZZER						0X40
#define BXP_B_D_CMD_DEL_SINGLE_RECORD				0X47
#define BXP_B_D_CMD_DEL_DOUBLE_RECORD				0X48
#define BXP_B_D_CMD_DEL_LONG_RECORD					0X49
#define BXP_B_D_CMD_DEV_CLOSE						0X26
#define BXP_B_D_CMD_DEV_TYPE						0X4F

#define BXP_B_D_CMD_COMPANY_NAME					0X2A
#define BXP_B_D_CMD_FIRMWARE_VER					0X2B  //仅2.0.x固件可以获取
#define BXP_B_D_CMD_SOFTWARE_VER					0X2C
#define BXP_B_D_CMD_HARDWARE_VER					0X2D
#define BXP_B_D_CMD_PRODUCT_MODEL					0X2E

#define BXP_B_D_CMD_ADV_CHANNEL_EN					0X32
#define BXP_B_D_CMD_ADV_TYPE						0X33  //仅2.0.X固件可以获取
#define BXP_B_D_CMD_NORMAL_ADV_PARAM				0X34
#define BXP_B_D_CMD_TRIGGER_ADV_PARAM				0X35
#define BXP_B_D_CMD_TRIGGER_BEFORE_SWITCH			0X36



#define MIN_BXP_B_D_PASSWD_LEN						1
#define MAX_BXP_B_D_PASSWD_LEN						16


#define BXP_B_D_COMM_ERROR_TIMEOUT				2000 //ms


#define BXP_B_D_DFU_PACKET_DATA_SIZE			20

#pragma pack(1)
typedef struct
{
	char product_model[20+1];
	char hardware_ver[20+1];
	char software_ver[20+1];
	char firmware_ver[20+1];
	char company_name[30+1];
	uint8_t sensor_status;
}bxp_b_d_dev_info_t;

typedef struct
{
	uint16_t batt_v;
	uint16_t single_alarm_num;
	uint16_t double_alarm_num;
	uint16_t long_alarm_num;
	uint8_t  alarm_status;
}bxp_b_d_dev_status_t;

typedef struct
{
	uint8_t head;
	uint8_t flag;
	uint8_t cmd;
	uint8_t len;
	uint8_t data[];
}bxp_b_d_cmd_format_t;


#define MIN_BXP_B_D_LED_FLASH_TIME		1
#define MAX_BXP_B_D_LED_FLASH_TIME		6000
#define MIN_BXP_B_D_LED_FLASH_INTERVAL	0
#define MAX_BXP_B_D_LED_FLASH_INTERVAL	100

typedef struct
{
	uint16_t flash_time;
	uint16_t flash_interval;
}bxp_b_d_ctrl_led_param_t;

#define MIN_BXP_B_D_BUZZER_RING_TIME		1
#define MAX_BXP_B_D_BUZZER_RING_TIME		6000
#define MIN_BXP_B_D_BUZZER_RING_INTERVAL	0
#define MAX_BXP_B_D_BUZZER_RING_INTERVAL	100

typedef struct
{
	uint16_t ring_time;
	uint16_t ring_interval;
}bxp_b_d_ctrl_buzzer_param_t;



#define MAX_BXP_B_D_ADV_CHANNEL_NUM			4
#define MIN_BXP_B_D_ADV_INTERVAL			20
#define MAX_BXP_B_D_ADV_INTERVAL			10000
__attribute__((unused)) static uint8_t bxp_b_d_tx_power_is_ok(int8_t tx_power)
{
	const static int8_t power[] = {-40,-20,-16,-12,-8,-4,0,3,4};
	for(uint8_t i=0 ; i<(sizeof(power)/sizeof(int8_t)); i++)
	{
		if(tx_power==power[i])
			return 1;
	}
	return 0;
}

__attribute__((unused)) static uint8_t bxp_b_d_judge(char *type)
{
	if(type==NULL)
		return 0;
	if(strstr(type,"BXP-B"))
	{
		if(strstr(strstr(type,"BXP-B"),"-D"))
			return 1;
	}
	return 0;
}


typedef struct 
{
	uint8_t channel;
	uint8_t enable;
	int8_t rssi;
	uint16_t adv_interval;
	int8_t tx_power;
}bxp_b_d_normal_adv_param_t;

typedef struct
{
	uint8_t channel;
	uint8_t enable;
	int8_t rssi;
	uint16_t adv_interval;
	int8_t tx_power;
	uint16_t trigger_time;
}bxp_b_d_trigger_adv_param_t;

typedef enum 
{
	BXP_B_D_ADV_NORMAL,
	BXP_B_D_ADV_TRIGGER,
	BXP_B_D_ADV_NORMAL_TRIGGER,
}bxp_b_d_adv_channel_type_t;
typedef enum 
{
	BXP_B_D_ADV_TYPE_DEFAULT,
	BXP_B_D_ADV_TYPE_EDDYSTONE_UID,
	BXP_B_D_ADV_TYPE_IBEACON,
}bxp_b_d_adv_type_t;
	
typedef struct
{
	uint8_t adv_en;
	bxp_b_d_adv_channel_type_t channel_type;
	bxp_b_d_adv_type_t adv_type;
	bxp_b_d_normal_adv_param_t normal;
	uint8_t trigger_before_switch;
	bxp_b_d_trigger_adv_param_t trigger;
}bxp_b_d_adv_channel_param_t;

typedef struct 
{
	int16_t x_axis_data;
	int16_t y_axis_data;
	int16_t z_axis_data;
}bxp_b_d_3axis_data_t;

#pragma pack()

#endif

