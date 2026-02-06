#ifndef __BLE__PERIPHERAL__H__
#define __BLE__PERIPHERAL__H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sl_ble_user.h"


#pragma pack(1)
#define MAX_DEV_INFO_LEN	20
//0x180a 服务下数据定义，如有需要可扩展
typedef struct
{
	char model[MAX_DEV_INFO_LEN+1];
	char fw[MAX_DEV_INFO_LEN+1];
	char hw[MAX_DEV_INFO_LEN+1];
	char sw[MAX_DEV_INFO_LEN+1];
	char manu_name[MAX_DEV_INFO_LEN+1];
}dev_info_service_data_t;
#pragma pack()

enum
{
    IDX_SVC_INFO,
		
  	IDX_CHAR_MODEL,
    IDX_CHAR_VAL_MODEL, 
	
    IDX_CHAR_FW,
    IDX_CHAR_VAL_FW,

    IDX_CHAR_HW,
    IDX_CHAR_VAL_HW,

	IDX_CHAR_SW,
    IDX_CHAR_VAL_SW, 

	IDX_CHAR_MANU_NAME,
    IDX_CHAR_VAL_MANU_NAME, 

    HRS_IDX_NB_INFO,
};//设备信息服务


/* Attributes State Machine */
enum
{
    IDX_SVC,
		
    IDX_CHAR_0,
    IDX_CHAR_0_VAL,
    IDX_CHAR_0_CFG,

	IDX_CHAR_1,
    IDX_CHAR_1_VAL,
    IDX_CHAR_1_CFG,

	IDX_CHAR_2,
    IDX_CHAR_2_VAL,
    IDX_CHAR_2_CFG,

	IDX_CHAR_3,
    IDX_CHAR_3_VAL,
    IDX_CHAR_3_CFG,
    
    HRS_IDX_NB,
};
#define SERVICE_UUID				0XAA00
#define SERVICE_CHAR0_UUID			0XAA00
#define SERVICE_CHAR1_UUID			0XAA01
#define SERVICE_CHAR2_UUID			0XAA02
#define SERVICE_CHAR3_UUID			0XAA03

//uuid为用户服务下的特征uuid
typedef void (*BLE_PERIP_RECV_DEAL)(uint16_t /*UUID*/,uint8_t * /*buf*/,uint16_t /*len*/);

/*
func:设置0X180A服务下特征的一些信息
param: [in] data,服务特征下数据
*/
void dev_info_service_data_set(dev_info_service_data_t *data);

/*
func:主动断开蓝牙连接
*/
void ble_perip_discon(void);

/*
func:作为peripheral在用户服务特征下发送数据，
param: [in] uuid,用户自定义特征uuid，如OXAA00
	   [in] buf,数据发送指针
	   [in] len,数据发送长度
retval: 发送结果0/1
*/
uint8_t ble_perip_send(uint16_t uuid,uint8_t *buf,uint16_t len);

/*
func:注册用户服务的接收回调函数
param: [in] deal,用户接收回调函数指针
*/
void ble_perip_reg_recv_deal(BLE_PERIP_RECV_DEAL deal);

/*
func:获取从机蓝牙连接状态
retval: 0/1
*/
uint8_t get_ble_perip_conn_state(void);

/*
func:蓝牙从机功能初始化
*/
void ble_perip_init(void);



#endif
