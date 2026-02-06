#ifndef __BLE__CONN__DFU__COMMON__H__
#define __BLE__CONN__DFU__COMMON__H__

#include "nordic_conn_dfu.h"
#include "ble_central.h"


#define MAX_BLE_CONN_MULTI_DEV_CTRL_NUM		20


//根据分区文件以及编译结果，可以知道目前mem已经用到了0X386000,备份参数使用了56k
#define DFU_FILE_START_ADDR   	0x3A0000
#define MAX_DFU_FILE_SIZE		0X40000
#define DFU_BEACON_FW_PATH      "/tmp/beacom_fw"
#define DFU_DOWNLOAD_TIMEOUT    10



#pragma pack(1)
typedef struct 
{
	esp_bd_addr_t mac;
	uint32_t firmware_size;
	uint8_t init_data[NORDIC_DFU_INIT_DATA_SIZE];
	uint8_t dfu_mtu;
	void (*file_get)(uint32_t /*addr*/,uint8_t * /*get out buf*/,uint32_t /*get len*/);
}ble_dfu_param_t;
typedef enum 
{
	BLE_DFU_IN_PROCESSING	= 0,
	BLE_DFU_SUCCESS ,
	BLE_DFU_FAIL,
}ble_dfu_result_t;
typedef enum 
{
	BLE_DFU_STATUS_START,
	BLE_DFU_STATUS_SUCCESS,
	BLE_DFU_STATUS_FAIL
}ble_dfu_status_t;


typedef struct
{
	esp_bd_addr_t mac;
	//目前所有beacon密码最长16字符
	char passwd[16+1];
}ble_conn_dfu_ctrl_t;




	
typedef enum 
{
	MULIT_DFU_GET_FILE_ERROR = 0,
	MULIT_DFU_COMPLETE,
}ble_multi_dfu_result_t;

typedef enum 
{
	BLE_MULTI_DFU_NO_FOUND = 0,
	BLE_MULTI_DFU_CONN_FAIL,
	BLE_MULTI_DFU_PASSWD_VERTIFY_FAIL,
	BLE_MULTI_DFU_CTRL_FAIL,
	BLE_MULTI_DFU_TYPE_ERROR,
}ble_multi_dfu_status_t;
	
struct ble_multi_dfu_ctrl_list_t
{
	ble_conn_dfu_ctrl_t dev;
	ble_multi_dfu_status_t status;
	struct ble_multi_dfu_ctrl_list_t *next;
};
#pragma pack()


void ble_conn_multi_dfu_ctrl_list_add(ble_conn_dfu_ctrl_t *dev);
void ble_conn_multi_dfu_ctrl_list_del(esp_bd_addr_t mac);
struct ble_multi_dfu_ctrl_list_t * ble_conn_multi_dfu_ctrl_list_find(esp_bd_addr_t mac);
void ble_conn_multi_dfu_ctrl_list_set_status(esp_bd_addr_t mac,ble_multi_dfu_status_t status);
void ble_conn_multi_dfu_ctrl_list_free(void);
uint8_t ble_conn_multi_dfu_find_need_ctrl_num(void);
struct ble_multi_dfu_ctrl_list_t * ble_conn_multi_dfu_find_conn_dev(void *ble_dev);
struct ble_multi_dfu_ctrl_list_t *ble_conn_multi_dfu_ctrl_list_get_root(void);

void ble_dfu_file_erase(uint32_t file_size);
void ble_dfu_file_write(uint32_t addr,uint8_t *buf,uint32_t len);
void ble_dfu_file_read(uint32_t addr,uint8_t *buf,uint32_t len);
void set_ble_dfu_flag(bool state);
bool get_ble_dfu_flag(void);


uint32_t  ble_dfu_http_download_task(const char *url, const char *filepath, int timeout);

void json_report_ble_dfu_status(esp_bd_addr_t mac,ble_dfu_status_t status);
void json_report_ble_dfu_percent(esp_bd_addr_t mac,uint8_t percent);
void json_report_ble_multi_dfu_result(ble_multi_dfu_result_t result,struct ble_multi_dfu_ctrl_list_t *list);


#endif

