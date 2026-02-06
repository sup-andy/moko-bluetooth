#ifndef __BXP__C__CONN__H__
#define __BXP__C__CONN__H__
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "eddystone_conn.h"

//通过2A26特征读取固件版本识别设备，固件版本包含bxp-c
//BXP-C密码验证以及广播参数的配置均通过eddystone标准服务特征

#define BXP_C_IDENTIFY			"BXP-C"

const static uint8_t bxp_c_user_service_uuid[] = {0x01,0x08,0x97,0x4e,0xb7,0xf5,0x27,0x93,0x28,0x4f,0x62,0x13,0x01,0x00,0x2a,0xe6};

//基于bxp_c_user_service_uuid 的uuid16偏移
#define BXP_C_COMM_CMD_WRITE_UUID					0X0002
#define BXP_C_COMM_CMD_NOTIFY_UUID					0X0003
#define BXP_C_ADV_CHANNEL_STATUS_UUID				0X0005
#define BXP_C_3AXIS_NOTIFY_UUID						0X0008
#define BXP_C_TH_NOTIFY_UUID						0X0009
#define BXP_C_HISTORY_TH_NOTIFY_UUID				0X000A


#define BXP_C_COMM_CMD_MASTER_HEAD					0XEA
#define BXP_C_COMM_CMD_SLAVE_HEAD					0XEB
#define BXP_C_COMM_CMD_SET_FIAL						0X0D
#define MIN_BXP_C_COMM_CMD_LEN						4


#define BXP_C_CMD_SYN_TIME							0X35
#define BXP_C_CMD_DEV_CLOSE							0X26
#define BXP_C_CMD_CLEAR_HISTORY_TH					0X24
#define BXP_C_CMD_READ_SENSOR_STATE					0X4B
#define BXP_C_CMD_READ_TH_SAMPLING_RATE				0X23
#define BXP_C_CMD_WRITE_TH_SAMPLING_RATE			0X33
#define BXP_C_CMD_READ_TRIGGER_TYPE					0X29
#define BXP_C_CMD_READ_3AXIS_PARAM					0X21



#define MIN_BXP_C_PASSWD_LEN						1
#define MAX_BXP_C_PASSWD_LEN						16


#define BXP_C_COMM_ERROR_TIMEOUT					2000 //ms

#define BXP_C_DFU_PACKET_DATA_SIZE					20


#pragma pack(1)

typedef struct
{
	char product_model[20+1];
	char hardware_ver[20+1];
	char software_ver[20+1];
	char firmware_ver[20+1];
	char company_name[30+1];
	uint8_t sensor_status;
}bxp_c_dev_info_t;

typedef struct
{
	uint8_t batt_level;
}bxp_c_dev_status_t;

typedef struct
{
	uint8_t head;
	uint8_t cmd;
	uint8_t rfu; //固定为0X00
	uint8_t len;
	uint8_t data[];
}bxp_c_cmd_format_t;

typedef struct 
{
	uint8_t sampling_rate;
	uint8_t full_scale;
	uint8_t sensitivity;
}bxp_c_3axis_param_t;

typedef enum 
{
	BXP_C_3AXIS_2G = 0,
	BXP_C_3AXIS_4G = 1,
	BXP_C_3AXIS_8G = 2,
	BXP_C_3AXIS_16G = 3,
}bxp_c_3axis_full_scale_t;

static const uint8_t bxp_c_3axis_unit[4] = {1,2,4,12}; // mg
#define BXP_C_3AXIS_DATA_OFFSET			16

typedef struct
{
	int16_t temperature;
	uint16_t humidity;
}bxp_c_th_t;

#define BXP_C_TIME_YEAR_OFFSET		2000

typedef struct 
{
	uint8_t year;
	uint8_t mon;
	uint8_t day;
	uint8_t hour;
	uint8_t min;
	uint8_t sec;
}bxp_c_syn_time_t;

typedef struct
{
	uint8_t year;
	uint8_t mon;
	uint8_t day;
	uint8_t hour;
	uint8_t min;
	uint8_t sec;
	int16_t temperature;
	uint16_t humidity;
}bxp_c_history_th_t;


typedef struct 
{
	int16_t x_axis_data;
	int16_t y_axis_data;
	int16_t z_axis_data;
}bxp_c_3axis_data_t;
typedef struct 
{
	uint8_t chip_type;
	uint8_t sensor_status;
}bxp_c_sensor_status_t;
#define MIN_BXP_C_TH_SAMPLING_RATE		1
#define MAX_BXP_C_TH_SAMPLING_RATE		65535

#define MAX_BXP_C_ADV_CHANNEL_NUM		6
#define MIN_BXP_C_ADV_INTERVAL		100
#define MAX_BXP_C_ADV_INTERVAL		10000

typedef enum 
{
	BXP_C_ADV_UID 		= 0X00,
	BXP_C_ADV_URL 		= 0X10,
	BXP_C_ADV_TLM		= 0X20,
	BXP_C_ADV_EID		= 0X30,
	BXP_C_ADV_DEVINFO	= 0X40,
	BXP_C_ADV_IBEACON 	= 0X50,
	BXP_C_ADV_3AXIS		= 0X60,
	BXP_C_ADV_TH		= 0X70,
	BXP_C_ADV_DISABLE	= 0XFF,
}bxp_c_adv_type_t;

__attribute__((unused)) static uint8_t bxp_c_tx_power_is_ok(int8_t tx_power)
{
	const static int8_t power[] = {-40,-20,-16,-12,-8,-4,0,3,4};
	for(uint8_t i=0 ; i<(sizeof(power)/sizeof(int8_t)); i++)
	{
		if(tx_power==power[i])
			return 1;
	}
	return 0;
}


#pragma pack()

#endif

