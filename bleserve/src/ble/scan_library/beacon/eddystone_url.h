#ifndef __EDDYSTONE_URL_H__
#define __EDDYSTONE_URL_H__

#include "beacon_common.h"

/* eddystone define */
#define EDDYSTONE_ADV_TYPE1             0x03
#define EDDYSTONE_ADV_TYPE1_DATA_LEN    0x02
#define EDDYSTONE_ADV_TYPE2             0X16
#define EDDYSTONE_ADV_TYPE2_DATA_MIN_LEN  0X05
#define EDDYSTONE_UUID                  0xFEAA
#define EDDYSTONE_UID                   0X00
#define EDDYSTONE_URL                   0X10    
#define EDDYSTONE_TLM                   0X20
#define EDDYSTONE_URL_NAME_STR          "EddyStone-URL"

#define MAX_EDDYSTONE_URL_HEX_LEN		18 //包括一字节的URL Scheme
#define MAX_EDDYSTONE_URL_LEN			114  //考虑所有的Encoded URL 都是最长encoding value的情况
#define MAX_EDDYSTONE_URL_FILTER_LEN	37  //兼容之前，之前过滤长度一直都是37，37一般也够了

#pragma pack(1)

typedef struct
{
    uint8_t enable;
    char url[BUF_256];
}eddystone_url_rule_t;


typedef struct
{
    int8_t rssi_0m;
    uint8_t url_hex_len;//url的hex数据长度
    uint8_t url_hex_data[MAX_EDDYSTONE_URL_HEX_LEN];//hex数据
    char url_str_data[MAX_EDDYSTONE_URL_LEN+1];//url转化后的string数据
}eddystone_url_parse_t;


#pragma pack()





char *url_parse(uint8_t *url_data,uint8_t data_len);
uint8_t eddystone_url_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len);
uint8_t eddystone_url_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_url_rule_t *rule);
uint8_t eddystone_url_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_url_parse_t *get_parse);

#endif
