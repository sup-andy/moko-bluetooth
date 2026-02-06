#ifndef __TLV__DATA__H__
#define __TLV__DATA__H__
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define TLV_DATA_LEN_SIZE		1

#pragma pack(1)
typedef struct
{
	uint8_t type;
	#if TLV_DATA_LEN_SIZE==1
	uint8_t len;
	#else
	uint16_t len;
	#endif
	uint8_t *buf;
}tlv_data_t ;
#pragma pack()



void tlv_data_add_buf(uint8_t *out,uint16_t*outlen,uint8_t type,uint8_t *inbuf,uint16_t inlen);
void tlv_data_add_num8(uint8_t *out,uint16_t*outlen,uint8_t type,uint8_t value);
void tlv_data_add_num16(uint8_t *out,uint16_t*outlen,uint8_t type,uint16_t value);
void tlv_data_add_num32(uint8_t *out,uint16_t*outlen,uint8_t type,uint32_t value);
void tlv_data_add_str(uint8_t *out,uint16_t*outlen,uint8_t type,char *str);
uint8_t tlv_data_serialize(uint8_t *buf,uint16_t len,tlv_data_t *tlv,uint8_t max_tlv_num,uint8_t *tlv_num);
uint8_t tlv_find_type_num(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type);
uint8_t tlv_get_type_seq(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,uint16_t min_len,uint16_t max_len,uint8_t* tlv_data_seq);
uint8_t tlv_get_unsigned8(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,uint8_t *value,uint8_t min_value,uint8_t max_value);
uint8_t tlv_get_signed8(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,int8_t *value,int8_t min_value,int8_t max_value);
uint8_t tlv_get_unsigned16(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,uint16_t *value,uint16_t min_value,uint16_t max_value);
uint8_t tlv_get_signed16(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,int16_t *value,int16_t min_value,int16_t max_value);
uint8_t tlv_get_unsigned32(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,uint32_t *value,uint32_t min_value,uint32_t max_value);
uint8_t tlv_get_signed32(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,int32_t *value,int32_t min_value,int32_t max_value);
uint8_t tlv_get_str(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,char *str,uint16_t min_len,uint16_t max_len);
uint8_t tlv_get_buf(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,uint8_t *buf,uint16_t *len,uint16_t min_len,uint16_t max_len);



#endif
