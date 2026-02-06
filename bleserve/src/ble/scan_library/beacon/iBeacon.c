#include "iBeacon.h"


/* iBeacon设备类型判断 */
uint8_t ibeacon_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    if(raw_data==NULL)
        return 0;
    data_t  adv_data;
    data_t  prase_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(IBEACON_SERVICE_DATA_TYPE,&adv_data,&prase_data)==0)
        return 0;
    if( (prase_data.data_len+1) != IBEACON_SERVICE_DATA_TYPE_LEN )
        return 0;

    ibeacon_raw_t *ibeacon = (ibeacon_raw_t *)prase_data.p_data;
    if(ibeacon->service_uuid !=IBEACON_SERVICE_UUID ||ibeacon->type!=IBEACON_FRAME_TYPE ||ibeacon->len!=IBEACON_DATA_LEN)
        return 0;
    return 1;
}


/* iBeacon设备类型过滤 */
uint8_t ibeacon_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,ibeacon_rule_t *rule)
{
    if(raw_data==NULL || rule==NULL)
        return 0;

    if(rule->enable==0)
        return 0;

    data_t  adv_data;
    data_t  prase_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(IBEACON_SERVICE_DATA_TYPE,&adv_data,&prase_data)==0)
        return 0;

    ibeacon_raw_t *ibeacon = (ibeacon_raw_t *)prase_data.p_data;

    uint16_t current_major = mk_htons(ibeacon->major);
    if(current_major < rule->min_major || current_major > rule->max_major)
    {
        return 0;
    }

    uint16_t current_minor  = mk_htons(ibeacon->minor);
    if((current_minor < rule->min_minor) || (current_minor > rule->max_minor))
    {
        return 0;
    }

    char uuid_str[BUF_128] = {0};
    hex_to_string(uuid_str, ibeacon->uuid, sizeof(ibeacon->uuid));

    if( 0 != string_match(uuid_str, rule->uuid))
		return 0;

    return 1;
}


/*
 *  iBeacon设备数据解析
 *
 *  返回：
 *      0：解析失败. 传入空指针、查找某个字段失败.
 *      1：解析成功.
 *
 *  识别内容：
 *      rssi_1m + major + minor + uuid.
 */
uint8_t ibeacon_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,ibeacon_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;
 
    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(IBEACON_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;

    ibeacon_raw_t *ibeacon = (ibeacon_raw_t *)parse_data.p_data;
	memset(get_parse,0,sizeof(ibeacon_parse_t));
    get_parse->rssi_1m = ibeacon->rssi_1m;
    get_parse->major = mk_htons(ibeacon->major);
    get_parse->minor = mk_htons(ibeacon->minor);
    memcpy(get_parse->uuid,ibeacon->uuid,IBEACON_UUID_LEN);

    return 1;
}



