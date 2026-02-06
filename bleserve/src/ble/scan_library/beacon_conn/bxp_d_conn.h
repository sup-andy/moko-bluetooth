#ifndef __BXP__D__CONN__H__
#define __BXP__D__CONN__H__
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "eddystone_conn.h"


//BXP-d密码验证以及广播参数的配置均通过eddystone标准服务特征

//bxp-d识别需要通过应用服务特征读取固件版本，固件版本中包含bxp-d
#define BXP_D_IDENTIFY		"BXP-D"

const static uint8_t bxp_d_user_service_uuid[] = {0x01,0x08,0x97,0x4e,0xb7,0xf5,0x27,0x93,0x28,0x4f,0x62,0x13,0x01,0x00,0x2a,0xe6};

//基于bxp_d_user_service_uuid 的uuid16偏移
#define BXP_D_COMM_CMD_WRITE_UUID				0X0002
#define BXP_D_COMM_CMD_NOTIFY_UUID				0X0003
#define BXP_D_ADV_CHANNEL_STATUS_UUID			0x0005
#define BXP_D_BATT_UUID							0X0006
#define BXP_D_3AXIS_NOTIFY_UUID					0X0008


#define BXP_D_COMM_CMD_MASTER_HEAD				0XEA
#define BXP_D_COMM_CMD_SLAVE_HEAD				0XEB
#define BXP_D_COMM_CMD_SET_FIAL					0X0D
#define MIN_BXP_D_COMM_CMD_LEN					4


#define BXP_D_CMD_DEV_CLOSE							0X26
#define BXP_D_CMD_READ_COMPANY_INFO					0X2A
#define BXP_D_CMD_READ_FIRMWARE_VER					0X2B
#define BXP_D_CMD_READ_SOFTWARE_VER					0X2C
#define BXP_D_CMD_READ_HARDWARE_VER					0X2D
#define BXP_D_CMD_READ_PRODUCT_MODEL				0X2E
#define BXP_D_CMD_READ_3AXIS_PARAM					0X21
#define BXP_D_CMD_WRITE_3AXIS_PARAM					0X31
#define BXP_D_CMD_READ_3AXIS_ACCURACY				0X45
#define BXP_D_CMD_WRITE_3AXIS_ACCURACY				0X55	
#define BXP_D_CMD_READ_TRIGGER_TYPE					0x29



#define MIN_BXP_D_PASSWD_LEN						1
#define MAX_BXP_D_PASSWD_LEN						16

#define BXP_D_COMM_ERROR_TIMEOUT					2000 //ms

#define BXP_D_DFU_PACKET_DATA_SIZE					20
	
#pragma pack(1)

typedef struct
{
	char product_model[20+1];
	char hardware_ver[20+1];
	char software_ver[20+1];
	char firmware_ver[20+1];
	char company_name[30+1];
}bxp_d_dev_info_t;

typedef struct 
{
	uint16_t batt_v;
}bxp_d_dev_status_t;

typedef struct
{
	uint8_t head;
	uint8_t cmd;
	uint8_t rfu; //固定为0X00
	uint8_t len;
	uint8_t data[];
}bxp_d_cmd_format_t;

typedef enum 
{
	BXP_D_3AXIS_2G = 0,
	BXP_D_3AXIS_4G = 1,
	BXP_D_3AXIS_8G = 2,
	BXP_D_3AXIS_16G = 3,
}bxp_d_3axis_full_scale_t;

enum 
{
	MAX_BXP_D_3AXIS_2G_SENSITIVITY	= 20,
	MAX_BXP_D_3AXIS_4G_SENSITIVITY	= 40,
	MAX_BXP_D_3AXIS_8G_SENSITIVITY	= 80,
	MAX_BXP_D_3AXIS_16G_SENSITIVITY	= 160,
};

static const uint8_t bxp_d_3axis_unit[4] = {1,2,4,12}; // mg
#define BXP_D_3AXIS_DATA_OFFSET			16



#define MIN_BXP_D_3AXIS_SAMPLING_RATE	0
#define MAX_BXP_D_3AXIS_SAMPLING_RATE	4
#define MIN_BXP_D_3AXIS_SENSITIVITY		1
#define MAX_BXP_D_3AXIS_SENSITIVITY		160

typedef struct
{
	uint8_t sampling_rate;
	uint8_t full_scale;
	uint8_t sensitivity;
}bxp_d_3axis_param_t;

#define MIN_BXP_D_3AXIS_ACCURACY		0
#define MAX_BXP_D_3AXIS_ACCURACY		2
typedef uint8_t bxp_d_3axis_accuracy_t;

typedef struct 
{
	int16_t x_axis_data;
	int16_t y_axis_data;
	int16_t z_axis_data;
}bxp_d_3axis_data_t;

typedef enum 
{
	BXP_D_ADV_UID 		= 0X00,
	BXP_D_ADV_URL 		= 0X10,
	BXP_D_ADV_TLM		= 0X20,
	BXP_D_ADV_EID		= 0X30,
	BXP_D_ADV_DEVINFO	= 0X40,
	BXP_D_ADV_IBEACON 	= 0X50,
	BXP_D_ADV_3AXIS		= 0X60,
	BXP_D_ADV_TH		= 0X70,
	BXP_D_ADV_DISABLE	= 0XFF,
}bxp_d_adv_type_t;


#define MAX_BXP_D_ADV_CHANNEL_NUM		6

#define MIN_BXP_D_ADV_INTERVAL			100
#define MAX_BXP_D_ADV_INTERVAL			10000

__attribute__((unused)) static uint8_t bxp_d_tx_power_is_ok(int8_t tx_power)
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

