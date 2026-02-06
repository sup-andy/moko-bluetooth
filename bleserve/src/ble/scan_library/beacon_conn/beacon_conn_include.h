#ifndef __BEACON__CONN__INCLUDE__H__
#define __BEACON__CONN__INCLUDE__H__
#include "eddystone_conn.h"
#include "bxp_b_d_conn.h"
#include "bxp_b_cr_conn.h"
#include "bxp_c_conn.h"
#include "bxp_d_conn.h"
#include "bxp_tag_conn.h"
#include "bxp_s_conn.h"
#include "mk_pir_conn.h"
#include "mk_tof_conn.h"
#include "nordic_conn_dfu.h"
#include "siliconlabs_conn_dfu.h"


#define BLE_DEV_INFO_SERVICE_UUID			0X180A
#define BLE_DEV_INFO_PRODUCT_MODEL_UUID		0X2A24
#define BLE_DEV_INFO_FIRMWARE_UUID			0X2A26
#define BLE_DEV_INFO_HARDWARE_UUID			0X2A27
#define BLE_DEV_INFO_SOFTWARE_UUID			0X2A28
#define BLE_DEV_INFO_COMPANY_NAME_UUID		0X2A29

#define BLE_DEV_BATT_SERVICE_UUID			0X180F
#define BLE_DEV_BATT_LEVEL_UUID				0X2A19


#endif
