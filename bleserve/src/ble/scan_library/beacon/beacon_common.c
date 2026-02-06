/**
 *
 * Beacon设备识别、过滤等功能需要用到的通用函数接口.
 *
 */


#include "beacon_common.h"

uint32_t adv_report_parse(uint8_t type, data_t * p_advdata, data_t * p_typedata)
{
	uint32_t   index = 0;
	uint8_t  * p_data;

	p_data = p_advdata->p_data;

	//by ysh 防止蓝牙数据格式错误
	/* while (index < p_advdata->data_len)*/
	while ((index+3) <= p_advdata->data_len  )
	{
		uint8_t field_length = p_data[index];
		uint8_t field_type	 = p_data[index + 1];

		/*Plight设备在广播包和回应包之间有一串0x00,
		所以在检测到数据不合法的情况下继续检查下一字节,
		避免无法解析回应包内容*/
		if( field_length == 0 )
		{
            index ++;
            continue;
        }
		//by ysh 防止数据内容错误	
		if((field_length+index)>=p_advdata->data_len)
			return 0;
		if (field_type == type)
		{
			p_typedata->p_data	 = &p_data[index + 2];
			p_typedata->data_len = field_length - 1;
			return 1;
		}
		index += field_length + 1;
	}
	return 0;
}

uint8_t adv_parse_type_uuid(uint8_t type, uint16_t uuid,data_t * p_advdata, data_t * p_typedata)
{
	uint32_t   index = 0;
	uint8_t  * p_data;

	p_data = p_advdata->p_data;

	//by ysh 防止蓝牙数据格式错误
	/* while (index < p_advdata->data_len)*/
	while ((index+3) <= p_advdata->data_len  )
	{
		uint8_t field_length = p_data[index];
		uint8_t field_type	 = p_data[index + 1];

		/*Plight设备在广播包和回应包之间有一串0x00,
		所以在检测到数据不合法的情况下继续检查下一字节,
		避免无法解析回应包内容*/
		if( field_length == 0 )
		{
            index ++;
            continue;
        }
		//by ysh 防止数据内容错误	
		if((field_length+index)>=p_advdata->data_len)
			return 0;
		if (field_type == type)
		{
			p_typedata->p_data	 = &p_data[index + 2];
			p_typedata->data_len = field_length - 1;
			if(p_typedata->data_len>=sizeof(uuid))
			{
				uint16_t type_uuid = *((uint16_t*)p_typedata->p_data);
				if(type_uuid==uuid)
					return 1;
			}
		}
		index += field_length + 1;
	}
	return 0;
}


/* 模糊查找 */
uint8_t imprecise_find_hex(uint8_t *buf,uint16_t buflen,uint8_t *findbuf,uint16_t findlen)
{
	uint16_t start = 0;
	uint16_t remain = buflen;
	if(buf==NULL || findbuf==NULL)
		return 0;
	while(remain>= findlen)
	{
		if(memcmp(buf+start,findbuf,findlen)==0)
		{
			return 1;
		}
		else
		{
			start ++;
			remain--;
		}
	}
	return 0;
}

/* 精准查找 */
uint8_t precise_find_hex(uint8_t *buf,uint16_t buflen,uint8_t *matchbuf,uint16_t matchlen)
{
	if(buflen < matchlen)
		return 0;
	if(buf==NULL ||matchbuf==NULL)
		return 0;
	if(memcmp(buf,matchbuf,matchlen)==0)
		return 1;
	return 0;
}
/* 模糊查找,不区分大小写	*/
uint8_t imprecise_find_ascii(char* buf,uint16_t buflen,char* findbuf,uint16_t findlen)
{
	uint8_t start = 0;
	uint8_t remain = buflen;
	if(buf==NULL || findbuf==NULL)
		return 0;
	while(remain>= findlen)
	{
		if(strncasecmp (buf+start,findbuf,findlen)==0)
		{
			return 1;
		}
		else
		{
			start ++;
			remain--;
		}
	}
	return 0;
}

/* 精准查找,不区分大小写 */
uint8_t precise_find_ascii(char *buf,uint16_t buflen,char *matchbuf,uint16_t matchlen)
{
	if(buflen < matchlen)
		return 0;
	if(buf==NULL ||matchbuf==NULL)
		return 0;
	if(strncasecmp(buf,matchbuf,matchlen)==0)
		return 1;
	return 0;
}

uint8_t tx_power_check(int8_t tx_power)
{
	const int8_t tx_power_buff[9] = {4,3,0,-4,-8,-12,-16,-20,-40};
	
	uint8_t result = 0;
	for(uint8_t i=0;i<sizeof(tx_power_buff);i++)
	{
		if(tx_power == tx_power_buff[i])
		{
			result = 1;
			break;
		}
	}
	
	return result;
}

uint8_t prase_adv_name(char *adv_name,uint8_t *raw_data,uint8_t raw_len)
{
	data_t	adv_data;
	data_t	prase_data;
	adv_data.p_data = raw_data;
	adv_data.data_len = raw_len;
	if((adv_report_parse(BLE_ADV_SHORT_NAME_TYPE,&adv_data,&prase_data)||adv_report_parse(BLE_ADV_COMPLETE_NAME_TYPE,&adv_data,&prase_data)) ==0)
		return 0;/*没有广播名称*/
	if(prase_data.data_len <= MAX_ADV_NAME_LEN)
	{
		memcpy(adv_name,prase_data.p_data,prase_data.data_len);
	}
	else{
		return 0;
	}
	
	return 1;
}

uint8_t prase_tx_power(int8_t *tx_power,uint8_t *raw_data,uint8_t raw_len)
{
	data_t	adv_data;
	data_t	prase_data;
	adv_data.p_data = raw_data;
	adv_data.data_len = raw_len;
	if(adv_report_parse(BXP_TX_POWER_TYPE,&adv_data,&prase_data) ==0)
		return 0;
	
	*tx_power = (int8_t)prase_data.p_data[0];

	return 1;
}




