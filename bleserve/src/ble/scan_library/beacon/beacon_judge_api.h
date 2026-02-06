#ifndef __BEACON_JUDGE_API_H__
#define __BEACON_JUDGE_API_H__

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "beacon_includes.h"


typedef enum 
{
    BEACON_TYPE_IBEACON 			= 0,
    BEACON_TYPE_EDDYSTONE_UID 		= 1,
    BEACON_TYPE_EDDYSTONE_URL		= 2,
    BEACON_TYPE_EDDYSTONE_TLM		= 3,
    //不在使用
  //  BEACON_TYPE_BXP_IBEACON,
    BEACON_TYPE_BXP_DEVICEINFO		= 4,
    BEACON_TYPE_BXP_ACC				= 5,
    BEACON_TYPE_BXP_TH				= 6,
    BEACON_TYPE_BXP_BUTTON			= 7,
    BEACON_TYPE_BXP_TAG				= 8,
    BEACON_TYPE_MK_PIR				= 9,
    BEACON_TYPE_UNKNOWN				= 10,
    BEACON_TYPE_MK_TOF				= 11,
    BEACON_TYPE_MK_NANO				= 12,
    BEACON_TYPE_ERROR,

}beacon_type_t;


/**@brief 获取beacon设备的字符串名称.
 * @note  Beacon的名称在各自的头文件中宏定义
 *
 * @param[in] type:   beacon类型.
 * @return            beacon的字符串名称.
 */

char *get_scan_judge_string_type(beacon_type_t type);


/**@brief beacon设备类型识别.
 *
 * @param[in] raw_data:   蓝牙广播包和回应包原始数据.
 * @param[in] raw_len:    广播包和回应包的总长度
 * @param[in] adv_len:    广播包的长度
 * @return                beacon类型
 */
beacon_type_t scan_type_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);


#endif


