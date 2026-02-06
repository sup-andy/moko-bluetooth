/**
 *
 * Beacon设备识别、过滤等功能需要用到的通用函数接口.
 *
 */


#ifndef __LIBRARY_COMMON_H__
#define __LIBRARY_COMMON_H__

#include "library_config.h"
#include "common.h"

#define IBEACON_UUID_LEN                    16
#define BLE_MAC_LEN                         6
#define EDDYSTONE_UID_NAMESPACE_LEN         10
#define EDDYSTONE_UID_INSTANCE_LEN          6
#define MAX_ADV_NAME_LEN                    29
#define BLE_ADV_SHORT_NAME_TYPE             0X08
#define BLE_ADV_COMPLETE_NAME_TYPE          0X09
#define BXP_TX_POWER_TYPE                   0x0A

#ifdef mk_htonl
#undef mk_htonl
#endif
#define mk_htonl(x)    ( (x<<24 &0xff000000)|(x<<8 & 0x00ff0000)|(x>>8 &0x0000ff00)|(x>>24 &0x000000ff))

#ifdef mk_htons
#undef mk_htons
#endif
#define mk_htons(x)	((x<<8 &0xff00)|(x>>8 &0x00ff))


typedef uint8_t (*FIND_HEX_FUN)(uint8_t *buf,uint16_t buflen,uint8_t *matchbuf,uint16_t matchlen);
typedef uint8_t (*FIND_ASCII_FUN)(char *buf,uint16_t buflen,char *matchbuf,uint16_t matchlen);


#pragma pack(1)


typedef struct{
    uint8_t     *p_data;    /**< Pointer to data. */
    uint16_t    data_len;   /**< Length of data. */
} data_t;

#pragma pack()

uint32_t adv_report_parse(uint8_t type, data_t * p_advdata, data_t * p_typedata);
uint8_t adv_parse_type_uuid(uint8_t type, uint16_t uuid,data_t * p_advdata, data_t * p_typedata);

/* 模糊查找HEX*/
uint8_t imprecise_find_hex(uint8_t *buf,uint16_t buflen,uint8_t *findbuf,uint16_t findlen);

/* 精准查找HEX*/
uint8_t precise_find_hex(uint8_t *buf,uint16_t buflen,uint8_t *matchbuf,uint16_t matchlen);

/* 模糊查找ASCII*/
uint8_t imprecise_find_ascii(char* buf,uint16_t buflen,char* findbuf,uint16_t findlen);

/* 精准查找ASCII*/
uint8_t precise_find_ascii(char *buf,uint16_t buflen,char *matchbuf,uint16_t matchlen);

/* tx_power合法性检测 */
uint8_t tx_power_check(int8_t tx_power);

/* 广播名称查找 */
uint8_t prase_adv_name(char *adv_name,uint8_t *raw_data,uint8_t raw_len);

/* tx_power查找 */
uint8_t prase_tx_power(int8_t *tx_power,uint8_t *raw_data,uint8_t raw_len);

#endif

