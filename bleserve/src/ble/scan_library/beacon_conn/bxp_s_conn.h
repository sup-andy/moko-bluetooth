#ifndef __BXP__S__CONN__H__
#define __BXP__S__CONN__H__

//通过读取AA01特征下0X2C 软件版本判断类型

#define BXP_S_IDENTIFY						"BXP-S"

#define BXP_S_USER_SERVICE_UUID				0XAA00

#define BXP_S_CMD_UUID						0XAA01
#define BXP_S_3AXIS_NOTIFY_UUID				0XAA03
#define BXP_S_PASSWD_VERTIFY_UUID			0XAA04
#define BXP_S_TH_NOTIFY_UUID				0XAA06
#define BXP_S_HISTORY_TH_UUID				0XAA09


#define BXP_S_COMM_CMD_MASTER_HEAD			0XEA
#define BXP_S_COMM_CMD_SLAVE_HEAD			0XEB

#define BXP_S_COMM_CMD_READ					0X00
#define BXP_S_COMM_CMD_WRITE				0X01
#define BXP_S_COMM_CMD_NOTIFY				0X02
#define BXP_S_COMM_CMD_INDICATE				0X03


#define BXP_S_CMD_WRITE_SUCCESS				0XAA
#define BXP_S_CMD_WRITE_FALSE				0X00


#define BXP_S_CMD_DEV_CLOSE					0X26
#define BXP_S_CMD_FIRMWARE_VER				0X29
#define BXP_S_CMD_COMPANY_NAME				0X2A
#define BXP_S_CMD_SOFTWARE_VER				0X2C
#define BXP_S_CMD_HARDWARE_VER				0X2D
#define BXP_S_CMD_PRODUCT_MODEL				0X2E
#define BXP_S_CMD_ADV_CHANNEL_TYPE			0X30
#define BXP_S_CMD_ADV_TRIGGER_TYPE			0X31
#define BXP_S_CMD_TRIGGER_BEFORE_ADV_PARAM 	0X32
#define BXP_S_CMD_TRIGGER_AFTER_ADV_PARAM	0X33
#define BXP_S_CMD_NORMAL_ADV_PARAM			0X34
#define BXP_S_CMD_SYS_RUNTIME				0X3E
#define BXP_S_CMD_TH_SAMPLING_RATE			0X41
#define BXP_S_CMD_CLEAR_HISTORY_TH			0X42
#define BXP_S_CMD_DEV_TYPE					0X49
#define BXP_S_CMD_SENSOR_TYPE				0X4A
#define BXP_S_CMD_PASSWD_VERIFY				0X51
#define BXP_S_CMD_PASSWD_VERIFY_EN			0X53
#define BXP_S_CMD_CTRL_LED					0X61
#define BXP_S_CMD_HALL_COUNT				0X68
#define BXP_S_CMD_BATT_LEVEL						0X6B



#define MIN_BXP_S_PASSWD_LEN				1
#define MAX_BXP_S_PASSWD_LEN				16

#define MIN_BXP_S_TH_SAMPLING_RATE			1
#define MAX_BXP_S_TH_SAMPLING_RATE			65535

#define MIN_BXP_S_COMM_PACKAGE_CMD_LEN		4
#define MIN_BXP_S_COMM_UNPACKAGE_CMD_LEN	8


#define BXP_S_COMM_ERROR_TIMEOUT			2000 //ms

#define BXP_S_DFU_PACKET_DATA_SIZE			20

#pragma pack(1)


typedef struct
{
	uint8_t head;
	uint8_t flag;
	uint8_t cmd;
	uint8_t len;
	uint8_t data[];
}bxp_s_package_cmd_format_t;

typedef struct 
{
	uint8_t head;
	uint8_t flag;
	uint8_t cmd;
	uint16_t pack_num;
	uint16_t pack_seq;
	uint8_t len;
	uint8_t data[];
}bxp_s_unpackage_cmd_format_t;

typedef struct
{
	uint8_t axis_type;
	uint8_t th_type;
	uint8_t light_type;
	uint8_t pir_type;
	uint8_t tof_type;
}bxp_s_sensor_type_t;
typedef struct
{
	char product_model[20+1];
	char hardware_ver[20+1];
	char software_ver[20+1];
	char firmware_ver[20+1];
	char company_name[30+1];
	bxp_s_sensor_type_t sensor;
}bxp_s_dev_info_t;
typedef struct
{
	uint8_t batt_level;
}bxp_s_dev_status_t;

typedef struct 
{
	int16_t temperature;
	uint16_t humidity;
}bxp_s_th_t;

typedef struct 
{
	uint32_t timestamp;
	int16_t temperature;
	uint16_t humidity;
}bxp_s_history_th_t;
typedef uint16_t bxp_s_th_sampling_rate_t;

typedef uint16_t bxp_s_hall_count_t;

#define MIN_BXP_S_LED_FLASH_TIME		10
#define MAX_BXP_S_LED_FLASH_TIME		6000
#define MIN_BXP_S_LED_FLASH_INTERVAL	100
#define MAX_BXP_S_LED_FLASH_INTERVAL	10000

typedef struct 
{
	uint8_t color_io;
	uint16_t flash_interval;
	uint16_t flash_time;
}bxp_s_ctrl_led_t;

//20241125 by ysh,目前设备不区分灯颜色
__attribute__((unused)) static uint8_t bxp_s_color_to_io(const char * color, uint8_t *io)
{
	if(color==NULL || io==NULL)
		return 0;
	if(strcmp(color,"red")==0)
	{
		*io = 3;
		return 1;
	}
	else if(strcmp(color,"blue")==0)
	{
		*io = 3;
		return 1;
	}
	else if(strcmp(color,"green")==0)
	{
		*io = 3;
		return 1;
	}
	return 0;
}




#define MAX_BXP_S_ADV_CHANNEL_NUM		3

typedef enum 
{
	BXP_S_ADV_UID 		= 0X00,
	BXP_S_ADV_URL 		= 0X10,
	BXP_S_ADV_TLM		= 0X20,
	BXP_S_ADV_IBEACON 	= 0X50,
	BXP_S_ADV_TH		= 0X70,
	BXP_S_ADV_TAG		= 0X80,
	BXP_S_ADV_DISABLE	= 0XFF,
}bxp_s_adv_type_t;
typedef enum 
{
	BXP_S_TRIGGER_NO = 0,
	BXP_S_TRIGGER_TEMPERATURE,
	BXP_S_TRIGGER_HUMIDITY,
	BXP_S_TRIGGER_MOVING,
	BXP_S_TRIGGER_HALL,
}bxp_s_trigger_type_t;
typedef struct 
{
	uint8_t channel;
	uint8_t type;
	uint8_t condition;
	uint16_t threshold;
	uint8_t adv_switch;
	uint16_t idle_judge_time;
}bxp_s_trigger_param_t;

#define MAX_BXP_S_ADV_DATA_LEN	29
typedef struct
{
	uint8_t channel;
	uint16_t adv_interval;
	uint16_t active_time;
	uint16_t sleep_time;
	int8_t rssi;
	int8_t tx_power;
	uint8_t adv_type;
	uint8_t adv_data[MAX_BXP_S_ADV_DATA_LEN];
	uint8_t adv_len;
}bxp_s_trigger_before_adv_param_t;
typedef struct
{
	uint8_t channel;
	uint16_t adv_interval;
	uint16_t adv_time;
	int8_t rssi;
	int8_t tx_power;
	uint8_t adv_type;
	uint8_t adv_data[MAX_BXP_S_ADV_DATA_LEN];
	uint8_t adv_len;
}bxp_s_trigger_after_adv_param_t;

typedef enum 
{
	BXP_S_ADV_NORMAL,
	BXP_S_ADV_TRIGGER_AFTER,
	BXP_S_ADV_TRIGGER_BEFORE_AND_AFTER,
}bxp_s_adv_channel_type_t;

typedef bxp_s_trigger_before_adv_param_t bxp_s_normal_adv_param_t;

typedef struct 
{
	bxp_s_adv_type_t adv_type; //仅用于判断通道是否enable
	bxp_s_trigger_type_t trigger_type;
	bxp_s_adv_channel_type_t channel_type;
	bxp_s_trigger_before_adv_param_t trigger_before;
	bxp_s_trigger_after_adv_param_t trigger_after;
	bxp_s_normal_adv_param_t normal;
}bxp_s_adv_channel_param_t;




#define MIN_BXP_S_ADV_INTERVAL			20
#define MAX_BXP_S_ADV_INTERVAL			65535
__attribute__((unused)) static uint8_t bxp_s_tx_power_is_ok(int8_t tx_power)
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
	int16_t x_axis_data;
	int16_t y_axis_data;
	int16_t z_axis_data;
}bxp_s_3axis_data_t;


#pragma pack()

#endif

