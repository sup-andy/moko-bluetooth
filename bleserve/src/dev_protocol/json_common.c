#include "json_common.h"




json_msg_result_t cjson_double_legal_judgment(cJSON *object,const char *string,int32_t *outdata,int64_t minvalue,int64_t maxvalue)
{
	if(object==NULL)
		return JSON_MSG_LACK_OBJECT_ERROR;

	int64_t value = 0;
	cJSON *value_json = cJSON_GetObjectItem(object, string);
	if (value_json != NULL)
	{
		if (value_json->type == cJSON_Number) 
		{
			value = value_json->valuedouble;
			if(value_range_legal_judgment(value,minvalue,maxvalue)==0)
			{
				return JSON_MSG_VALUE_RANGE_ERROR;
			}
		}
		else
			return JSON_MSG_DATA_TYPE_ERROR;
	}
	else 
	{
		return JSON_MSG_LACK_OBJECT_ERROR;
	}

	*outdata = value;
	return	JSON_MSG_SUCCESS;
}

json_msg_result_t cjson_number_legal_judgment(cJSON *object,const char *string,int32_t *outdata,int32_t minvalue,int32_t maxvalue)
{
	if(object==NULL)
		return JSON_MSG_LACK_OBJECT_ERROR;

	int value = 0;
	cJSON *value_json = cJSON_GetObjectItem(object, string);
	if (value_json != NULL)
	{
		if (value_json->type == cJSON_Number) 
		{
			value = value_json->valueint;
			if(value_range_legal_judgment(value,minvalue,maxvalue)==0)
			{
				return JSON_MSG_VALUE_RANGE_ERROR;
			}
		}
		else
			return JSON_MSG_DATA_TYPE_ERROR;
	}
	else 
	{
		return JSON_MSG_LACK_OBJECT_ERROR;
	}

	*outdata = value;
	return	JSON_MSG_SUCCESS;
}

json_msg_result_t cjson_int_to_str_strict(cJSON *obj, const char *key, char *buf, size_t buflen, int32_t minvalue, int32_t maxvalue)
{
    int32_t value;
    if (!obj || !key || !buf || buflen == 0)
        return JSON_MSG_LACK_OBJECT_ERROR;

    cJSON *item = cJSON_GetObjectItem(obj, key);
    if (!item)
        return JSON_MSG_LACK_OBJECT_ERROR;

    /* 只接受 Number 类型 */
    if (!cJSON_IsNumber(item))
        return JSON_MSG_DATA_TYPE_ERROR;

    value = item->valueint;

    /* 范围校验 */
    if(value_range_legal_judgment(value,minvalue,maxvalue)==0)
    {
        return JSON_MSG_VALUE_RANGE_ERROR;
    }

    snprintf(buf, buflen, "%d", value);
    return JSON_MSG_SUCCESS;
}

json_msg_result_t cjson_string_legal_judgment(cJSON *object,const char *string,char *outdata,uint32_t minlen,uint32_t maxlen)
{
	if(NULL == object ) return JSON_MSG_LACK_OBJECT_ERROR;

	char *get_data = NULL;
	cJSON *get_data_json = cJSON_GetObjectItem(object, string);

	if (get_data_json != NULL) 
	{
		if (get_data_json->type == cJSON_String)
		{
			get_data = get_data_json->valuestring;
			
			if(strlen_legal_judgment(get_data,minlen,maxlen)==0)
			{
				return JSON_MSG_DATA_LEN_ERROR;
			}
		}
		else if(get_data_json->type==cJSON_NULL && minlen==0)
		{
			outdata[0] = '\0';
			return	JSON_MSG_SUCCESS;
		}
		else
		{
			return JSON_MSG_DATA_TYPE_ERROR;
		}
	}
	else
	{
		return JSON_MSG_LACK_OBJECT_ERROR;
	}

	memcpy(outdata,get_data,strlen(get_data)+1);
	return	JSON_MSG_SUCCESS;
}

json_msg_result_t cjson_hex_legal_judgment(cJSON *object,const char *string,uint16_t minsize,uint16_t maxsize,uint8_t *outdata,uint16_t *outlen)
{
	if(NULL == object ) return JSON_MSG_LACK_OBJECT_ERROR;

	cJSON *get_data_json = cJSON_GetObjectItem(object, string);
	if (get_data_json != NULL) 
	{
		if (get_data_json->type == cJSON_String) 
		{
			if(strlen_legal_judgment(get_data_json->valuestring,minsize*2,maxsize*2)==0)
			{
				return JSON_MSG_DATA_LEN_ERROR;
			}
			//长度不是2的倍数
			if(strlen(get_data_json->valuestring)%2)
			{
				return JSON_MSG_DATA_LEN_ERROR;
			}
		}
		else if(get_data_json->type==cJSON_NULL && minsize==0)
		{
			*outlen = 0;
			return	JSON_MSG_SUCCESS;
		}
		else 
		{
			return JSON_MSG_DATA_TYPE_ERROR; 
		}
	}
	else
	{
		return JSON_MSG_LACK_OBJECT_ERROR;
	}

	if(judge_hex_string(get_data_json->valuestring)==0)
	{
		return JSON_MSG_VALUE_RANGE_ERROR;
	}
	
	string_to_hex(get_data_json->valuestring,outdata,outlen);

	return	JSON_MSG_SUCCESS;
}

json_msg_result_t cjson_array_legal_judgment(cJSON *object,const char *string,uint8_t *array_num)
{
	if(NULL == object ) return JSON_MSG_LACK_OBJECT_ERROR;

	cJSON *get_data_json = cJSON_GetObjectItem(object, string);

	if (get_data_json != NULL) 
	{
		if (get_data_json->type == cJSON_Array)
		{
			*array_num = cJSON_GetArraySize(get_data_json);
		}
		else
		{
			return JSON_MSG_DATA_TYPE_ERROR;
		}
	}
	else
	{
		return JSON_MSG_LACK_OBJECT_ERROR;
	}
	return	JSON_MSG_SUCCESS;
}

void cjson_add_null_or_str(cJSON *object,const char *key,const char *str)
{
	if(object==NULL || key==NULL || str==NULL)
		return ;
	if(strlen(str)==0)
	{
		cJSON_AddNullToObject(object,key);
	}
	else
	{
		cJSON_AddStringToObject(object,key,str);
	}
}

