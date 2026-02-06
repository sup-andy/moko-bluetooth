/**
 *
 * Beacon设备过滤总接口.
 *
 */


#ifndef __BEACON_FILTER_API_H__
#define __BEACON_FILTER_API_H__

#include "beacon_judge_api.h"

#pragma pack(1)


typedef struct 
{

    unknown_rule_t          unknown;


    ibeacon_rule_t          ibeacon;


    eddystone_uid_rule_t    eddystone_uid;


    eddystone_url_rule_t    eddystone_url;


    eddystone_tlm_rule_t    eddystone_tlm;


    bxp_acc_rule_t          bxp_acc;


    bxp_th_rule_t           bxp_th;


    bxp_button_rule_t       bxp_button;


    bxp_tag_rule_t          bxp_tag;


    bxp_ibeacon_rule_t      bxp_ibeacon;


    bxp_deviceinfo_rule_t   bxp_deviceinfo;

    mk_pir_rule_t           mk_pir;


}raw_rule_old_t;

typedef struct 
{

    unknown_rule_t          unknown;


    ibeacon_rule_t          ibeacon;


    eddystone_uid_rule_t    eddystone_uid;


    eddystone_url_rule_t    eddystone_url;


    eddystone_tlm_rule_t    eddystone_tlm;


    bxp_acc_rule_t          bxp_acc;


    bxp_th_rule_t           bxp_th;


    bxp_button_rule_t       bxp_button;


    bxp_tag_rule_t          bxp_tag;


    bxp_ibeacon_rule_t      bxp_ibeacon;


    bxp_deviceinfo_rule_t   bxp_deviceinfo;

    mk_pir_rule_t           mk_pir;

	mk_tof_rule_t			mk_tof;

    mk_nano_rule_t			mk_nano;

	//预留1000字节用于扩展扫描过滤参数
	uint8_t 				reserve[974];

}raw_rule_t;



#pragma pack()


/**@brief 根据蓝牙设备类型进行过滤.
 *
 * @param[in] raw_data:   蓝牙广播包和回应包原始数据.
 * @param[in] raw_len:    广播包和回应包的总长度
 * @param[in] adv_len:    广播包的长度
 * @param[in] type:       Beacon的类型
 * @param[in] rule:       Beacon的过滤规则
 *
 * @return                0过滤失败/1过滤成功
 */
uint8_t scan_type_filter( uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,beacon_type_t type,raw_rule_t *rule);

#endif



