#include "eddystone_uid.h"


/* Eddystone-UID设备类型判断 */
uint8_t eddystone_uid_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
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
    if( (prase_data.data_len) != EDDYSTONE_ADV_TYPE2_DATA_LEN )
        return 0;
    if(*((uint16_t *)prase_data.p_data) !=EDDYSTONE_UUID)
        return 0;
    if(prase_data.p_data[2]==EDDYSTONE_UID)
    {
        return 1;
    }
    return 0;
}


/* Eddystone-UID设备类型过滤 */
uint8_t eddystone_uid_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_uid_rule_t *rule)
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

    eddystone_uid_raw_t *eddystone_uid = (eddystone_uid_raw_t *)prase_data.p_data;

    char namespace_str[BUF_256] = {0};
    hex_to_string(namespace_str, eddystone_uid->namespace, sizeof(eddystone_uid->namespace));
    if( 0 != string_match(namespace_str, rule->namespace))
		return 0;

    char instance_str[BUF_256] = {0};
    hex_to_string(instance_str, eddystone_uid->instance, sizeof(eddystone_uid->instance));

    if( 0 != string_match(instance_str, rule->instance))
		return 0;
    return 1;
}



/*
 *  Eddystone-UID设备数据解析
 *
 *  返回：
 *      0：解析失败. 传入空指针、查找某个字段失败.
 *      1：解析成功.
 *
 *  识别内容：
 *      rssi_0m + instance + namespace.
 */
uint8_t eddystone_uid_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_uid_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;

    data_t     adv_data;
    data_t     parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(EDDYSTONE_ADV_TYPE2,&adv_data,&parse_data)==0)
      return 0;

    eddystone_uid_raw_t *eddystone_uid = (eddystone_uid_raw_t *)parse_data.p_data;
	memset(get_parse,0,sizeof(eddystone_uid_parse_t));

    get_parse->rssi_0m = eddystone_uid->rssi_0m;
    memcpy(get_parse->instance,eddystone_uid->instance,EDDYSTONE_UID_INSTANCE_LEN);
    memcpy(get_parse->namespace,eddystone_uid->namespace,EDDYSTONE_UID_NAMESPACE_LEN);
	return 1;
}



