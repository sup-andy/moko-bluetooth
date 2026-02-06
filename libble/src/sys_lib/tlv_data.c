#include "tlv_data.h"
#include "sys_lib.h"


void tlv_data_add_buf(uint8_t *out,uint16_t*outlen,uint8_t type,uint8_t *inbuf,uint16_t inlen)
{
	if(out==NULL || outlen==NULL || inbuf==NULL)
		return;
	uint16_t len = 0;
	out[len++] = type;
	#if TLV_DATA_LEN_SIZE==1
	out[len++] = inlen;
	#else
	*((uint16_t *)(out+len)) = mk_htons(inlen);
	len+=2;
	#endif
	
	memcpy(out+len,inbuf,inlen);
	len += inlen;
	*outlen = len;
}
void tlv_data_add_num8(uint8_t *out,uint16_t*outlen,uint8_t type,uint8_t value)
{
	if(out==NULL || outlen==NULL)
		return;
	uint16_t len = 0;
	out[len++] = type;
	#if TLV_DATA_LEN_SIZE==1
	out[len++] = sizeof(uint8_t);
	#else
	*((uint16_t *)(out+len)) = mk_htons(sizeof(uint8_t));
	len+=2;
	#endif
	
	out[len++] = value;
	*outlen = len;
}
void tlv_data_add_num16(uint8_t *out,uint16_t*outlen,uint8_t type,uint16_t value)
{
	if(out==NULL || outlen==NULL)
		return;
	uint16_t len = 0;
	out[len++] = type;
	#if TLV_DATA_LEN_SIZE==1
	out[len++] = sizeof(uint16_t);
	#else
	*((uint16_t *)(out+len)) = mk_htons(sizeof(uint16_t));
	len+=2;
	#endif
	
	*((uint16_t *)(out+len)) = mk_htons(value);
	len+=sizeof(uint16_t);
	*outlen = len;
}
void tlv_data_add_num32(uint8_t *out,uint16_t*outlen,uint8_t type,uint32_t value)
{
	if(out==NULL || outlen==NULL )
		return;
	uint16_t len = 0;
	out[len++] = type;
	#if TLV_DATA_LEN_SIZE==1
	out[len++] = sizeof(uint32_t);
	#else
	*((uint16_t *)(out+len)) = mk_htons(sizeof(uint32_t));
	len+=2;
	#endif
	
	*((uint32_t *)(out+len)) = mk_htonl(value);
	len += sizeof(uint32_t);
	*outlen = len;
}

void tlv_data_add_str(uint8_t *out,uint16_t*outlen,uint8_t type,char *str)
{
	if(out==NULL || outlen==NULL || str==NULL)
		return;
	tlv_data_add_buf(out,outlen,type,(uint8_t*)str,strlen(str));
}


uint8_t tlv_data_serialize(uint8_t *buf,uint16_t len,tlv_data_t *tlv,uint8_t max_tlv_num,uint8_t *tlv_num)
{
	if(buf==NULL || tlv==NULL || tlv_num==NULL)
		return 0;
	uint8_t tlv_data_num = 0;
	uint16_t index = 0;
	*tlv_num = 0;
	//1 是type的size
	while((index+1+sizeof(tlv[0].len))<=len)
	{
		uint8_t type = buf[index];
		#if TLV_DATA_LEN_SIZE==1
		uint8_t data_len = buf[index+1];
		#else
		uint16_t data_len = mk_htons(*((uint16_t*)(buf+index+1)));
		#endif
		if(data_len<= (len-index-(1+sizeof(tlv[0].len))))
		{
			tlv[tlv_data_num].type = type;
			tlv[tlv_data_num].len = data_len;
			tlv[tlv_data_num].buf = buf+index+1+sizeof(tlv[tlv_data_num].len);
			tlv_data_num ++;
			index += 1+sizeof(tlv[tlv_data_num].len)+data_len;
		}
		else
			return 0;
	}
	//解析结束
	//所有数据已正确解析
	if(index==len)
	{
		*tlv_num = tlv_data_num;
		return 1;
	}
	return 0;
}

uint8_t tlv_find_type_num(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type)
{
	uint8_t num = 0;
	for(uint8_t i=0 ; i<tlv_num ; i++)
	{
		if(tlv[i].type==type)
		{
			num++;
		}
	}
	return num;
}

uint8_t tlv_get_type_seq(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,uint16_t min_len,uint16_t max_len,uint8_t* tlv_data_seq)
{
	for(uint8_t i=(*tlv_data_seq) ; i<tlv_num ; i++)
	{
		if(tlv[i].type==type && tlv[i].len>=min_len && tlv[i].len<=max_len)
		{
			*tlv_data_seq = i;
			return 1;
		}
	}
	return 0;
}

uint8_t tlv_get_unsigned8(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,uint8_t *value,uint8_t min_value,uint8_t max_value)
{
	uint8_t tlv_seq=0;
	if(tlv_get_type_seq(tlv,tlv_num,type,sizeof(uint8_t),sizeof(uint8_t),&tlv_seq)==0)
		return 0;
	uint8_t temp = tlv[tlv_seq].buf[0];
	if(temp>=min_value && temp<=max_value)
	{
		*value = temp;
		return 1;
	}
	return 0;
}

uint8_t tlv_get_signed8(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,int8_t *value,int8_t min_value,int8_t max_value)
{
	uint8_t tlv_seq=0;
	if(tlv_get_type_seq(tlv,tlv_num,type,sizeof(int8_t),sizeof(int8_t),&tlv_seq)==0)
		return 0;
	int8_t temp = (int8_t)tlv[tlv_seq].buf[0];
	if(temp>=min_value && temp<=max_value)
	{
		*value = temp;
		return 1;
	}
	return 0;
}

uint8_t tlv_get_unsigned16(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,uint16_t *value,uint16_t min_value,uint16_t max_value)
{
	uint8_t tlv_seq=0;
	if(tlv_get_type_seq(tlv,tlv_num,type,sizeof(uint16_t),sizeof(uint16_t),&tlv_seq)==0)
		return 0;
	int32_t temp = mk_htons(*((uint16_t *)tlv[tlv_seq].buf));
	if(temp>=min_value && temp<=max_value)
	{
		*value = temp;
		return 1;
	}
	return 0;
}
uint8_t tlv_get_signed16(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,int16_t *value,int16_t min_value,int16_t max_value)
{
	uint8_t tlv_seq=0;
	if(tlv_get_type_seq(tlv,tlv_num,type,sizeof(int16_t),sizeof(int16_t),&tlv_seq)==0)
		return 0;
	int32_t temp = (int16_t)mk_htons(*((uint16_t *)tlv[tlv_seq].buf));
	if(temp>=min_value && temp<=max_value)
	{
		*value = temp;
		return 1;
	}
	return 0;
}


uint8_t tlv_get_unsigned32(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,uint32_t *value,uint32_t min_value,uint32_t max_value)
{
	uint8_t tlv_seq=0;
	if(tlv_get_type_seq(tlv,tlv_num,type,sizeof(uint32_t),sizeof(uint32_t),&tlv_seq)==0)
		return 0;
	int64_t temp = mk_htonl(*((uint32_t *)tlv[tlv_seq].buf));
	if(temp>=min_value && temp<=max_value)
	{
		*value = temp;
		return 1;
	}
	return 0;
}
uint8_t tlv_get_signed32(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,int32_t *value,int32_t min_value,int32_t max_value)
{
	uint8_t tlv_seq=0;
	if(tlv_get_type_seq(tlv,tlv_num,type,sizeof(int32_t),sizeof(int32_t),&tlv_seq)==0)
		return 0;
	int64_t temp = (int32_t)mk_htonl(*((uint32_t *)tlv[tlv_seq].buf));
	if(temp>=min_value && temp<=max_value)
	{
		*value = temp;
		return 1;
	}
	return 0;
}


uint8_t tlv_get_str(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,char *str,uint16_t min_len,uint16_t max_len)
{
	uint8_t tlv_seq=0;
	if(tlv_get_type_seq(tlv,tlv_num,type,min_len,max_len,&tlv_seq)==0)
		return 0;
	if(tlv[tlv_seq].len)
	{
		if(judge_visible_char(tlv[tlv_seq].buf,tlv[tlv_seq].len)==0)
			return 0;
		memcpy(str,tlv[tlv_seq].buf,tlv[tlv_seq].len);
	}
	str[tlv[tlv_seq].len] = 0;
	return 1;
}

uint8_t tlv_get_buf(tlv_data_t *tlv,uint8_t tlv_num,uint8_t type,uint8_t *buf,uint16_t *len,uint16_t min_len,uint16_t max_len)
{
	uint8_t tlv_seq=0;
	if(tlv_get_type_seq(tlv,tlv_num,type,min_len,max_len,&tlv_seq)==0)
		return 0;
	if(tlv[tlv_seq].len)
		memcpy(buf,tlv[tlv_seq].buf,tlv[tlv_seq].len);
	*len = tlv[tlv_seq].len;
	return 1;
}








