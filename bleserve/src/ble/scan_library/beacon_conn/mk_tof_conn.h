#ifndef __MK__TOF__CONN__H__
#define __MK__TOF__CONN__H__

//tof通过180A服务下2A26特征识别
#define MK_TOF_IDENTIFY						"MK_ToF"

#define MK_TOF_USER_SERVICE_UUID				0XFF00

#define MK_TOF_TX_POWER_UUID					0XFF05
#define MK_TOF_PASSWD_VERTIFY_UUID				0XFF06
#define MK_TOF_ADV_INTERVAL_UUID				0XFF07
#define MK_TOF_DISTANCE_NOTIFY_UUID				0XFF11
#define MK_TOF_CMD_UUID							0XFFE0


#define MK_TOF_COMM_CMD_MASTER_HEAD				0XEA
#define MK_TOF_COMM_CMD_SLAVE_HEAD				0XEB
#define MIN_MK_TOF_COMM_CMD_LEN					4

#define MK_TOF_CMD_WRITE_SUCCESS				0XAA
#define MK_TOF_CMD_WRITE_FALSE					0X00

#define MK_TOF_CMD_BATT_V						0X58
#define MK_TOF_CMD_3AXIS_NOTIFY					0X6C
#define MK_TOF_CMD_SET_SAMPLING_INTERVAL		0X72
#define MK_TOF_CMD_GET_SAMPLING_INTERVAL		0X73
#define MK_TOF_CMD_SYN_TIME						0X74
#define MK_TOF_CMD_GET_PERIOD_SAMPLING_COUNT	0x79
#define MK_TOF_CMD_SET_PERIOD_SAMPLING_COUNT	0x78
#define MK_TOF_CMD_GET_SAMPLING_TIME			0X7B
#define MK_TOF_CMD_SET_SAMPLING_TIME			0X7A
#define MK_TOF_CMD_SET_DISTANCE_MODE			0X7C
#define MK_TOF_CMD_GET_DISTANCE_MODE			0X7D
#define MK_TOF_CMD_DEV_CLOSE					0X6D


#define MK_TOF_COMM_ERROR_TIMEOUT				2000 //ms


#define MK_TOF_DFU_PACKET_DATA_SIZE				20




#pragma pack(1)


typedef struct
{
	char product_model[20+1];
	char hardware_ver[20+1];
	char software_ver[20+1];
	char firmware_ver[20+1];
	char company_name[30+1];
}mk_tof_dev_info_t;

typedef struct 
{
	uint16_t batt_v;
}mk_tof_dev_status_t;

typedef struct
{
	uint8_t head;
	uint8_t cmd;
	uint8_t rfu; //固定为0X00
	uint8_t len;
	uint8_t data[];
}mk_tof_cmd_format_t;


#define MK_TOF_PASSWD_LEN					8
#define MK_TOF_PASSWD_VERTIFY_SUCCESS		0X00
#define MK_TOF_PASSWD_VERTIFY_FALSE			0X01


typedef struct 
{
	uint8_t adv_interval[3];
	int8_t tx_power;
}mk_tof_adv_param_t;

typedef uint64_t mk_tof_timestamp_t;

typedef uint16_t mk_tof_distance_t;

#define MIN_MK_TOF_SAMPLING_INTERVAL		1
#define MAX_MK_TOF_SAMPLING_INTERVAL		86400
#define MIN_MK_TOF_PERIOD_SAMPLING_COUNT	2
#define MAX_MK_TOF_PERIOD_SAMPLING_COUNT	255
#define MIN_MK_TOF_SAMPLING_TIME			8
#define MAX_MK_TOF_SAMPLING_TIME			140

typedef struct 
{
	uint8_t interval[3];
	uint8_t count;
	uint8_t time;
}mk_tof_sampling_param_t;

__attribute__((unused)) static uint8_t mk_tof_sampling_param_is_ok(mk_tof_sampling_param_t sampling)
{
	uint32_t interval = (sampling.interval[0]*0x10000+ sampling.interval[1]*0x100+sampling.interval[2])*1000;
	uint32_t all_time = (sampling.count+1)*sampling.time;
	if(all_time>interval)
		return 0;
	return 1;
}


typedef enum 
{
	MK_TOF_DISTANCE_MODE_SHORT = 1,
	MK_TOF_DISTANCE_MODE_LONG = 2,
}mk_tof_distance_mode_t;


#define MIN_MK_TOF_ADV_INTERVAL				1
#define MAX_MK_TOF_ADV_INTERVAL				86400

//目前 tx_power=[4,0,-4,-8,-12,-16,-20,-40,-40]
#define MIN_MK_TOF_TX_POWER_IDX				0
#define MAX_MK_TOF_TX_POWER_IDX				8


__attribute__((unused)) static uint8_t mk_tof_tx_power_is_ok(int8_t tx_power)
{
	const static int8_t power[] = {-40,-20,-16,-12,-8,-4,0,4};
	for(uint8_t i=0 ; i<(sizeof(power)/sizeof(int8_t)); i++)
	{
		if(tx_power==power[i])
			return 1;
	}
	return 0;
}

typedef struct 
{
	uint16_t x_axis_data;
	uint16_t y_axis_data;
	uint16_t z_axis_data;
}mk_tof_3axis_data_t;


#pragma pack()

#endif

