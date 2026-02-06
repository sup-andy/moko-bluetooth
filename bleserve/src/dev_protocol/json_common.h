#ifndef __JSON__COMMON__H__
#define __JSON__COMMON__H__

#include "sys_lib.h"
#include "cJSON.h"

typedef enum 
{
	JSON_MSG_SUCCESS = 0,
	JSON_MSG_DATA_LEN_ERROR,    //msg data len error
	JSON_MSG_DATA_TYPE_ERROR,		//msg data type error
	JSON_MSG_VALUE_RANGE_ERROR,		//msg data value range error
	JSON_MSG_LACK_OBJECT_ERROR,		//msg data lack object error
	JSON_MSG_DOWNLOAD_ERROR,		//msg file downlaod error
	JSON_MSG_FILE_CHECK_ERROR,		//msg file check error
	JSON_MSG_UPGRADE_PROCESS_ERROR,	//msg upgrade process error
	UNKNOWN_ERROR,
}json_msg_result_t;
__attribute__((unused)) static const char *json_msg_error_string[] = 
{
	"success",				
	"length error", 		
	"type error",			
	"range error",			
	"no object error",
	"file download error",
	"file check error",
	"upgrade process error",
	"unknow error",
};
__attribute__((unused)) static const char * get_error_code_string(json_msg_result_t error_code)
{
	return json_msg_error_string[error_code];
}



json_msg_result_t cjson_double_legal_judgment(cJSON *object,const char *string,int32_t *outdata,int64_t minvalue,int64_t maxvalue);
json_msg_result_t cjson_number_legal_judgment(cJSON *object,const char *string,int32_t *outdata,int32_t minvalue,int32_t maxvalue);
json_msg_result_t cjson_string_legal_judgment(cJSON *object,const char *string,char *outdata,uint32_t minlen,uint32_t maxlen);
json_msg_result_t cjson_hex_legal_judgment(cJSON *object,const char *string,uint16_t minsize,uint16_t maxsize,uint8_t *outdata,uint16_t *outlen);
json_msg_result_t cjson_array_legal_judgment(cJSON *object,const char *string,uint8_t *array_num);
void cjson_add_null_or_str(cJSON *object,const char *key,const char *str);


#endif

