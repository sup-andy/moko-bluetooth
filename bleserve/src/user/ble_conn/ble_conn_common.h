#ifndef __BLE__CONN__COMMON__H__
#define __BLE__CONN__COMMON__H__

#include "beacon_conn_include.h"
#include "ble_conn_gb.h"
#include "ble_conn_bxp_b_d.h"
#include "ble_conn_bxp_b_cr.h"
#include "ble_conn_bxp_c.h"
#include "ble_conn_bxp_d.h"
#include "ble_conn_bxp_tag.h"
#include "ble_conn_bxp_s.h"
#include "ble_conn_mk_pir.h"
#include "ble_conn_mk_tof.h"



#define GW_AROUND_BLE_DEV_TIMEOUT		20000 //ms
#define BLE_CONN_WAIT_SCAN_TIMEOUT		20000//ms

#define MAX_GW_AROUND_BLE_DEV_NUM		400
#define MAX_BLE_WRITE_DATA_LEN			244


#define MIN_BLE_CONN_COMM_TIMEOUT		0
#define MAX_BLE_CONN_COMM_TIMEOUT		60


typedef enum 
{
	BLE_CONN_GB = 0,
	BLE_CONN_BXP_B_D,
	BLE_CONN_BXP_B_CR,
	BLE_CONN_BXP_C,
	BLE_CONN_BXP_D,
	BLE_CONN_BXP_T,
	BLE_CONN_BXP_S,
	BLE_CONN_MK_PIR,
	BLE_CONN_MK_TOF,
	BLE_CONN_ALL,
}ble_conn_type_t;

typedef enum 
{	
	BLE_CONN_SUCCESS=0,
	BLE_CONN_FALSE_BLE_CLOSE,
	BLE_CONN_FALSE_GW_MAX_CONN,
	BLE_CONN_FALSE_DEV_CONNECTED,
	BLE_CONN_FALSE_DEV_NOT_FOUND,
	BLE_CONN_FALSE_DEV_CANNOT_CONN,
	BLE_CONN_FALSE_CONN_FAIL,
	BLE_CONN_FALSE_DEV_TYPE_ERROR,
	BLE_CONN_FALSE_PASSWD_VERIFY_ERROR,
}ble_dev_conn_result_t;
__attribute__((unused)) static const char *ble_conn_result_msg[] = {"Connect succeed","BLE scan disabled","Exceed the connectable number","BLE device connected",
								"BLE device out of range","BLE device unconnectable","Connect fail","BLE device type error","Password error"};

typedef enum 
{
	BLE_DEV_CMD_SUCCESS = 0,
	BLE_DEV_CMD_DEV_NOT_CONNECT,
	BLE_DEV_CMD_NOT_SUPPORT,
	BLE_DEV_CMD_NOT_RESP,
	BLE_DEV_CMD_CHANNEL_NO_SUPPORT,
}ble_dev_cmd_result_t;

typedef enum 
{
	BLE_DISC_REASON_UNKNOW = 0,
	BLE_DISC_REASON_TIMEOUT,
}ble_dev_disc_reason_t;




#pragma pack(1)



typedef union
{
	bxp_b_d_comm_data_t bxp_b_d;
	bxp_b_cr_comm_data_t bxp_b_cr;
	bxp_c_comm_data_t bxp_c;
	bxp_d_comm_data_t bxp_d;
	bxp_tag_comm_data_t bxp_tag;
	bxp_s_comm_data_t bxp_s;
	mk_pir_comm_data_t mk_pir;
	mk_tof_comm_data_t mk_tof;
	
}ble_conn_dev_info_t;

typedef enum 
{
	BLE_PASSWD_NO_VERTIFY = 0,
	BLE_PASSWD_VERTIFY = 1,
	BLE_PASSWD_VERTIFY_FAIL = 2,
}ble_dev_passwd_vertify_t;
typedef enum 
{
	BLE_DEV_VERTIFY_FAIL = -1,
	BLE_DEV_VERTIFY_PROCESS = 0,
	BLE_DEV_VERTIFY_SUCCESS = 1,
}ble_dev_vertify_result_t;


struct ble_conn_dev_list_t
{
	ble_conn_type_t type;
	uint8_t comm_state;
	esp_bd_addr_t mac;
	uint32_t conn_timeout_timer;
	uint32_t comm_timer;
	uint8_t comm_fail_num;
	uint8_t cmd_send_flag;
	ble_dev_passwd_vertify_t passwd_vertify_flag;
	uint8_t notify_flag;
	ble_conn_dev_info_t info;
	struct ble_conn_dev_list_t *next;
};



typedef enum 
{
	BLE_ALL_DEV_DISCON = 0,
	BLE_ALL_DEV_DFU,
}ble_all_conn_ctrl_type_t;






typedef union
{
	ble_gb_conn_ctrl_type_t gb;
	ble_all_conn_ctrl_type_t all;
	ble_bxp_b_d_conn_ctrl_type_t bxp_b_d;
	ble_bxp_b_cr_conn_ctrl_type_t bxp_b_cr;
	ble_bxp_c_conn_ctrl_type_t bxp_c;
	ble_bxp_d_conn_ctrl_type_t bxp_d;
	ble_bxp_tag_conn_ctrl_type_t bxp_tag;
	ble_bxp_s_conn_ctrl_type_t bxp_s;
	ble_mk_pir_conn_ctrl_type_t mk_pir;
	ble_mk_tof_conn_ctrl_type_t mk_tof;
}ble_conn_ctrl_type_t;	






struct gw_around_ble_list_t
{
	uint32_t timer;
//	beacon_type_t type;
	uint8_t connectable;
	ble_conn_data_t conn_data;
    uint64_t mac_key;   // 新增
	struct gw_around_ble_list_t *next;
};

typedef struct {
    struct gw_around_ble_list_t *head;
    struct gw_around_ble_list_t *tail;
    int count;
} gw_list_root_t;

#define MAX_BLE_DFU_URL_LEN	256
struct ble_conn_ctrl_list_t
{
	// 操作beacon类型
	ble_conn_type_t type;
	//蓝牙mac
	esp_bd_addr_t mac;
	//操作类型
	ble_conn_ctrl_type_t ctrl_type;

	//多设备操作时操作的连接类型
	ble_conn_type_t multi_type;
	//命令执行定时器
	uint32_t timer;
	//命令是否已执行
	uint8_t ctrl_is_run;
	//是否正在连接
	uint8_t is_connecting;
	//操作uuid,通用连接使用
	ble_dev_uuid_t uuid;
	//动态数据，如写payload,DFU文件路劲等
	uint8_t *buf;
	uint16_t len;

	char *dfu_firmware_url;
	char *dfu_init_data_url;
	struct ble_conn_ctrl_list_t *next;
};
#pragma pack()






void ble_uuid128_change_uuid16_offset(const uint8_t *uuid128_in,uint8_t* uuid128_out,uint16_t uuid16);
uint16_t get_ble_uuid128_uuid16_offset(const uint8_t *uuid128_in);


/*
 * @brief		网关周边蓝牙设备链表添加
 *
 * @param		[in],ble_dev,添加的蓝牙设备
*/
void gw_around_ble_dev_add(struct gw_around_ble_list_t *ble_dev);

/*
 * @brief		网关周边蓝牙设备链表处理
 * @note		超时删除，链表限制
 *
*/
void gw_around_ble_dev_deal(void);

/*
 * @brief		网关周边蓝牙设备链表释放
 *
*/
void gw_around_ble_list_free(void);

uint8_t gw_around_ble_list_find_mac(esp_bd_addr_t mac,struct gw_around_ble_list_t *ble_dev);


void ble_conn_dev_list_add(ble_conn_type_t type,esp_bd_addr_t mac);
uint8_t ble_conn_dev_list_num(void);
void ble_conn_dev_list_free(void);
struct ble_conn_dev_list_t *  ble_conn_dev_list_find_mac(esp_bd_addr_t mac);
struct ble_conn_dev_list_t *  ble_conn_dev_list_find_mac_and_type(esp_bd_addr_t mac,ble_conn_type_t type);

void ble_conn_dev_list_del_mac(esp_bd_addr_t mac);
struct ble_conn_dev_list_t *ble_conn_dev_list_get_root(void);


void ble_conn_ctrl_list_add(struct ble_conn_ctrl_list_t *ctrl);
struct ble_conn_ctrl_list_t* ble_conn_ctrl_list_head_judge_mac_and_run(esp_bd_addr_t mac);

struct ble_conn_ctrl_list_t* ble_conn_ctrl_list_head_judge_mac_type_and_run(esp_bd_addr_t mac,ble_conn_type_t type);

struct ble_conn_ctrl_list_t* ble_conn_ctrl_list_head_judge_dfu(void);
void ble_conn_ctrl_list_free(void);
void ble_conn_ctrl_list_del_head(void);
struct ble_conn_ctrl_list_t *ble_conn_ctrl_list_get_root(void);


void json_report_ble_conn_discon(esp_bd_addr_t mac,ble_dev_disc_reason_t reason);

void ble_conn_common_init(void);
void ble_conn_comm_init_mutex();




#endif

