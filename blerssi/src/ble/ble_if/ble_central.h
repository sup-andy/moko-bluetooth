#ifndef __BLE__CENTRAL__H__
#define  __BLE__CENTRAL__H__

#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>

#include "sl_ble_user.h"

#define MAX_BLE_CENTRAL_CONN_NUM	1
#define BLE_CMD_DATA_HEAD_LEN		3

typedef enum 
{
	BLE_CENTRAL_CONNECTING =0,
	BLE_CENTRAL_DISCONNECT,
	BLE_CENTRAL_DISCONNECTING,
	BLE_CENTRAL_CONNECTED
}ble_conn_status_t;


#pragma pack(1)

//蓝牙特征信息
typedef struct
{
	esp_gattc_char_elem_t char_info;
	uint8_t char_descr_num;
	uint8_t notify_state;
	uint8_t write_flag;
	esp_gattc_descr_elem_t *descr_p;
}ble_char_info_t;
//蓝牙服务信息
typedef struct
{
	esp_gattc_service_elem_t service_info;
	uint8_t char_num;
	ble_char_info_t *char_p;
}ble_service_info_t;
//蓝牙设备信息
typedef struct
{
	esp_gatt_if_t gattc_if;
	uint16_t conn_id;
	esp_bd_addr_t mac;
	uint16_t mtu;
	uint8_t service_num;
	ble_service_info_t *service_p;	
}ble_dev_info_t;
struct ble_dev_list_t
{
	ble_dev_info_t ble_dev;
	struct ble_dev_list_t *next;
};
//蓝牙操作UUID
typedef struct
{
	esp_bt_uuid_t service_uuid;
	esp_bt_uuid_t char_uuid;
}ble_dev_uuid_t;

//蓝牙连接数据类型
typedef struct
{
	esp_bd_addr_t mac;
	esp_ble_addr_type_t addr_type;
}ble_conn_data_t;

typedef enum
{
	BLE_CENTRAL_EVENT_CONN = 0,
	BLE_CENTRAL_EVENT_DISCON,
	BLE_CENTRAL_EVENT_SRVC_DIS_CMPL,
	BLE_CENTRAL_EVENT_MTU_UPDATE,
	BLE_CENTRAL_EVENT_READ,
	BLE_CENTRAL_EVENT_WRITE,
	BLE_CENTRAL_EVENT_NOTIFY
}ble_central_call_event_t;
typedef union
{
	struct ble_central_conn 
	{
		esp_bd_addr_t mac;
	}conn;

	struct ble_central_discon 
	{
		esp_bd_addr_t mac;
		esp_gatt_conn_reason_t reason;
		
	}discon;
	
	struct ble_central_srvc_dis_cmpl
	{
		esp_bd_addr_t mac;
	}srvc_dis;
	
	struct ble_central_mtu_update
	{
		esp_bd_addr_t mac;
		uint16_t mtu;
	}mtu;

	struct ble_central_read 
	{
		esp_gatt_status_t status;
		esp_bd_addr_t mac;
		ble_dev_uuid_t uuid;
		uint8_t *data;
		uint16_t len;
	}read;

	struct ble_central_write 
	{
		esp_bd_addr_t mac;
		ble_dev_uuid_t uuid;
		uint8_t write_result;
	}write;

	struct ble_central_notify 
	{
		esp_bd_addr_t mac;
		ble_dev_uuid_t uuid;
		uint8_t *data;
		uint16_t len;
	}notify;
}ble_central_event_param_t;

#pragma pack()


typedef void (*BLE_CENTRAL_CALL)(ble_central_call_event_t /*event*/,ble_central_event_param_t * /*param*/);



/*
func:蓝牙主机连接函数,使用前先通过get_ble_central_conn_state判断当前蓝牙是否正在连接
param: 	[in] conn,蓝牙连接所需信息结构体
retval: 连接函数执行结果，1/0
*/
uint8_t ble_central_connect(ble_conn_data_t conn);


/*
func：获取蓝牙主机当前连接状态
retval: 	BLE_CENTRAL_CONNECTING
			BLE_CENTRAL_DISCONNECT
			BLE_CENTRAL_CONNECTED
*/
ble_conn_status_t get_ble_central_conn_state(void);


/*
func：断开指定蓝牙设备连接
param：[in] mac，从机设备mac
*/
void ble_central_discon_mac(esp_bd_addr_t mac);


/*
func：断开所有蓝牙设备连接
*/
void ble_central_discon_all();

/*
func：获取当前蓝牙主机连接蓝牙设备数量
retval: 从机设备数量
*/
uint8_t get_ble_central_conn_num(void);

/*
func：检查设备是否存在指定的服务特征
param：[in] mac,从机设备MAC
       [in] uuid,特征操作uuid
       [in] prop,特征权限
retval ：执行结果,0/1
*/
uint8_t ble_central_check_uuid(esp_bd_addr_t mac,ble_dev_uuid_t uuid,esp_gatt_char_prop_t prop);


typedef enum 
{
	BLE_UUID_CLOSE_NOTIFY   = 0, //关闭所有
	BLE_UUID_OPEN_NOTIFY = 1,
	BLE_UUID_OPEN_INDICATE = 2,
}ble_uuid_notify_op_t;

/*
func：设置特征通知状态
param：[in] mac,从机设备MAC
       [in] uuid,特征操作uuid
       [in] state,0/1/2 关闭打开通知 看ble_uuid_notify_op_t
retval ：执行结果,0/1
*/
uint8_t ble_central_set_notify_state(esp_bd_addr_t mac,ble_dev_uuid_t uuid,ble_uuid_notify_op_t state);

/*
func：从指定特征写数据
param：[in] MAC,从机设备MAC
       [in] uuid,特征操作uuid
       [in] buf,数据指针
       [in] len,数据长度
retval ：执行结果,0/1
*/
uint8_t ble_central_write_char(esp_bd_addr_t mac,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len);

/*
func：从指定特征读数据
param：[in] ble_dev,从机设备指针
       [in] uuid,特征操作uuid
retval ：执行结果,0/1
*/
uint8_t ble_central_read_char(esp_bd_addr_t mac,ble_dev_uuid_t uuid);


/*
func：获取指定特征的权限
param：[in] mac,从机设备mac
       [in] uuid,特征操作uuid
retval ：特征操作权限
*/
esp_gatt_char_prop_t ble_central_get_char_prop(esp_bd_addr_t mac,ble_dev_uuid_t uuid);


/*
func：注册蓝牙设备处理函数
param：[in] call,回调函数指针

*/
void ble_central_reg_call(BLE_CENTRAL_CALL call);


/*
func：获取蓝牙连接的设备信息
param：[in] mac,从机mac
retval：指向蓝牙设备信息指针
*/
ble_dev_info_t * ble_central_get_dev_info(esp_bd_addr_t mac);


/*
func：获取蓝牙主机功能初始化
retval: 0/1
*/
void ble_central_init(void);

uint8_t ble_dev_list_num();



#endif

