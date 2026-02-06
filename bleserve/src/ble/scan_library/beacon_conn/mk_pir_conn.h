#ifndef __MK__PIR__CONN__H__
#define __MK__PIR__CONN__H__


//验证密码后判断software版本是不是TOF，不是TOF则是PIR
#define MK_PIR_NOT_IDENTIFY						"MK_ToF"

#define MK_PIR_USER_SERVICE_UUID			0XFF00

#define MK_PIR_TX_POWER_UUID				0XFF05
#define MK_PIR_PASSWD_VERTIFY_UUID			0XFF06
#define MK_PIR_ADV_INTERVAL_UUID			0XFF07
#define MK_PIR_SENSOR_STATUS_UUID			0XFF12
#define MK_PIR_CMD_UUID						0XFFE0



#define MK_PIR_COMM_CMD_MASTER_HEAD			0XEA
#define MK_PIR_COMM_CMD_SLAVE_HEAD			0XEB
#define MIN_MK_PIR_COMM_CMD_LEN				4

#define MK_PIR_CMD_WRITE_SUCCESS			0XAA
#define MK_PIR_CMD_WRITE_FALSE				0X00

#define MK_PIR_CMD_BATT_V					0X58
#define MK_PIR_CMD_DEV_RUN_TIME				0X59
#define MK_PIR_CMD_SET_PIR_SENSITIVITY		0X72
#define MK_PIR_CMD_GET_PIR_SENSITIVITY		0X73
#define MK_PIR_CMD_SET_PIR_DELAY			0X74
#define MK_PIR_CMD_GET_PIR_DELAY			0X75
#define MK_PIR_CMD_DEV_CLOSE				0X6D
#define MK_PIR_CMD_SYN_TIME					0X76



#define MK_PIR_COMM_ERROR_TIMEOUT					3000 //ms

#define MK_PIR_DFU_PACKET_DATA_SIZE			20

#pragma pack(1)


typedef struct
{
	char product_model[20+1];
	char hardware_ver[20+1];
	char software_ver[20+1];
	char firmware_ver[20+1];
	char company_name[30+1];
}mk_pir_dev_info_t;

typedef struct 
{
	uint16_t batt_v;
	uint32_t run_time;
}mk_pir_dev_status_t;

typedef struct
{
	uint8_t head;
	uint8_t cmd;
	uint8_t rfu; //固定为0X00
	uint8_t len;
	uint8_t data[];
}mk_pir_cmd_format_t;

typedef enum 
{
	MK_PIR_SENSITIVITY_LOW = 0,
	MK_PIR_SENSITIVITY_MID,
	MK_PIR_SENSITIVITY_HIGH,
}mk_pir_sensitivity_t;
typedef enum 
{
	MK_PIR_DELAY_STATUS_LOW = 0,
	MK_PIR_DELAY_STATUS_MID,
	MK_PIR_DELAY_STATUS_HIGH,
}mk_pir_delay_status_t;

#define MK_PIR_PASSWD_LEN					8
#define MK_PIR_PASSWD_VERTIFY_SUCCESS		0X00
#define MK_PIR_PASSWD_VERTIFY_FALSE			0X01

#define MIN_MK_PIR_ADV_INTERVAL				1
#define MAX_MK_PIR_ADV_INTERVAL				100

typedef struct 
{
	uint8_t hall_status;
	uint8_t pir_status;
}mk_pir_sensor_status_t;

#define MK_PIR_TIME_YEAR_OFFSET				2000
typedef struct 
{
	uint8_t year;
	uint8_t mon; 
	uint8_t day;
	uint8_t hour;
	uint8_t min;
	uint8_t sec;
}mk_pir_syn_time_t;

typedef struct 
{
	uint8_t adv_interval;
	int8_t tx_power;
}mk_pir_adv_param_t;


//目前 tx_power=[4,0,-4,-8,-12,-16,-20,-40,-40]
#define MIN_MK_PIR_TX_POWER_IDX				0
#define MAX_MK_PIR_TX_POWER_IDX				8

__attribute__((unused)) static uint8_t mk_pir_tx_power_is_ok(int8_t tx_power)
{
	const static int8_t power[] = {-40,-20,-16,-12,-8,-4,0,4};
	for(uint8_t i=0 ; i<(sizeof(power)/sizeof(int8_t)); i++)
	{
		if(tx_power==power[i])
			return 1;
	}
	return 0;
}

#pragma pack()

#endif

