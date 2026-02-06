#ifndef __USER_LIB_H__
#define __USER_LIB_H__

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#include "common.h"

#ifdef mk_htond
#undef mk_htond
#endif
#define mk_htond(x)    ( (x<<56 &0xff00000000000000)|(x<<40 & 0x00ff000000000000)|(x<<24 & 0x0000ff0000000000)|(x<<8 & 0x000000ff00000000)\
	|(x>>8 &0x00000000ff000000)|(x>>24 &0x0000000000ff0000)|(x>>40 &0x000000000000ff00)|(x>>56 &0x00000000000000ff))

					

#ifdef mk_htonl
#undef mk_htonl
#endif
#define mk_htonl(x)    ( (x<<24 &0xff000000)|(x<<8 & 0x00ff0000)|(x>>8 &0x0000ff00)|(x>>24 &0x000000ff))

#ifdef mk_htons
#undef mk_htons
#endif
#define mk_htons(x)	((x<<8 &0xff00)|(x>>8 &0x00ff))

enum 
{
	RESULT_ERROR = 0,
    RESULT_OK = 1,
};


uint16_t crc16( uint8_t * pucFrame, uint16_t usLen );
char hex_to_char(uint8_t _hex);
uint8_t char_to_hex(char c);
void hex_to_string(char *outbuf,uint8_t * inbuf, uint16_t inlen);//将十六进制数组转化为字符串
void hex_reserve_to_string(char *outbuf,uint8_t * inbuf, uint16_t inlen);//将十六进制数组反序转化为字符串
void string_to_hex(char * inbuf, uint8_t *outbuf, uint16_t *outlen);//将字符串组转化为十六进制数
uint8_t judge_visible_char(uint8_t *buf,uint8_t len);
uint8_t judge_hex_string(char *hex_string);
uint8_t  strlen_legal_judgment(const char *s,uint16_t min,uint16_t max);//长度范围检测
uint8_t  value_range_legal_judgment(int64_t value,int64_t min,int64_t max);//数值范围检测
//反序memcpy
void memcpy_reserve(uint8_t *buf1,uint8_t *buf2,uint16_t len);

//数字0-9转换为字符
void number_to_char(uint8_t number, uint8_t *data_out);

void number_to_string(uint32_t data_in,uint8_t *str);

void sleep_ms(unsigned long a);



//#define safe_free(p)  do {if (NULL != p) { free(p); p = NULL; }} while(0)
#endif