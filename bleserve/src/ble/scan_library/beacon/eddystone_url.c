#include "eddystone_url.h"


#define EDDYSTONE_URL_HEAD_NUMBER           4
#define EDDYSTONE_URL_END_NUMBER            14

const char* eddyston_url_head[EDDYSTONE_URL_HEAD_NUMBER] =
{
    "http://www.",
    "https://www.",
    "http://",
    "https://",
};

const char* eddyston_url_end[EDDYSTONE_URL_END_NUMBER] =
{
    ".com/",
    ".org/",
    ".edu/",
    ".net/",
    ".info/",
    ".biz/",
    ".gov/",
    ".com",
    ".org",
    ".edu",
    ".net",
    ".info",
    ".biz",
    ".gov",
};

static char current_url_str[MAX_EDDYSTONE_URL_LEN+1];

/* Eddystone-URL 设备URL解析 */
char *url_parse(uint8_t *url_data,uint8_t url_data_len)
{
    uint8_t url_head;
    uint8_t url_end;

    memset(current_url_str,0,sizeof(current_url_str));
    url_head = url_data[0];
    if(url_head>=EDDYSTONE_URL_HEAD_NUMBER)  //包头不合法
    {
        memcpy(current_url_str,url_data,url_data_len);
        return current_url_str;
    }

    uint8_t offset = 0;
    memcpy(current_url_str,eddyston_url_head[url_head],strlen(eddyston_url_head[url_head]));
    offset += strlen(eddyston_url_head[url_head]);

    for(uint8_t i=0;i<url_data_len-1;i++)
    {
        if(url_data[i+1]<' ' || url_data[i+1]>'~')
        {
            url_end = url_data[i+1];
            if(url_end<EDDYSTONE_URL_END_NUMBER)
            {
                memcpy(current_url_str+offset,eddyston_url_end[url_end],strlen(eddyston_url_end[url_end]));
                offset += strlen(eddyston_url_end[url_end]);
            }
        }
        else
        {
            *(current_url_str+offset) = url_data[i+1];
            offset++;
        }
    }
    
    return current_url_str;
}

/* Eddystone-URL 设备类型判断 */
uint8_t eddystone_url_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    if(raw_data==NULL)
        return 0;
    data_t     adv_data;
    data_t     prase_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(EDDYSTONE_ADV_TYPE1,&adv_data,&prase_data)==0)
        return 0;
    if(prase_data.data_len != EDDYSTONE_ADV_TYPE1_DATA_LEN)
        return 0;
    if(*((uint16_t *)prase_data.p_data) !=EDDYSTONE_UUID)
        return 0;
    if(adv_report_parse(EDDYSTONE_ADV_TYPE2,&adv_data,&prase_data)==0)
        return 0;
    if(prase_data.data_len < EDDYSTONE_ADV_TYPE2_DATA_MIN_LEN)
        return 0;
    if(*((uint16_t *)prase_data.p_data) !=EDDYSTONE_UUID)
        return 0;
    if(prase_data.p_data[2]==EDDYSTONE_URL)
    {
        return 1;
    }
    return 0;
}

/* Eddystone-URL 设备广播数据过滤 */
uint8_t eddystone_url_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_url_rule_t *rule)
{
    if(raw_data==NULL || rule==NULL)
        return 0;
    if(rule->enable == 0)
        return 0;

    data_t     adv_data;
    data_t     prase_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;

    if(adv_report_parse(EDDYSTONE_ADV_TYPE2,&adv_data,&prase_data)==0)
      return 0;

    char *current_url = url_parse(prase_data.p_data+4,prase_data.data_len-4);
    if( 0 != string_match(current_url, rule->url))
		return 0;

    return 1;
}



/*
 *  Eddystone-URL 设备数据解析
 *
 *  返回：
 *      0：解析失败. 传入空指针、查找某个字段失败.
 *      1：解析成功.
 *
 *  识别内容：
 *      HEX格式URL + String格式URL.
 */
uint8_t eddystone_url_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_url_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;

    data_t     adv_data;
    data_t     parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;

    if(adv_report_parse(EDDYSTONE_ADV_TYPE2,&adv_data,&parse_data)==0)
      return 0;
	memset(get_parse,0,sizeof(eddystone_url_parse_t));
    get_parse->rssi_0m = parse_data.p_data[3];

    get_parse->url_hex_len = parse_data.data_len-4;
    memcpy(get_parse->url_hex_data,parse_data.p_data+4,parse_data.data_len-4);

    char *current_url = url_parse(parse_data.p_data+4,parse_data.data_len-4);
    memcpy(get_parse->url_str_data,current_url,strlen(current_url)+1);
	return 1;
}

