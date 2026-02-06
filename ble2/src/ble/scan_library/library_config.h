
#ifndef __LIBRARY_CONFIG_H__
#define __LIBRARY_CONFIG_H__

// <<< Use Configuration Wizard in Context Menu >>>\n
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
//#include "system_port.h"

/*
 *  需要移植.
 *  时间片为1ms,因为扫描组包超时时长为5ms
 */
//==========================================================
#include "system_time.h"
#define     library_get_time_ms         get_sys_time_ms
#define     library_timepassed_ms       timepassed_ms
//==========================================================

#define     SCAN_LIBRARY_VERSION        "V1.0.1"

//目前没有用到
// <q> BLE_5_0_SET_PHY_SUPPORT
#define     LIBRARY_SUPPORT_BLE_5_0                 0

#if (LIBRARY_SUPPORT_BLE_5_0)
#define     MAX_BLE_ADV_LEN                         255
#else
#define     MAX_BLE_ADV_LEN                         31
#endif

#endif

