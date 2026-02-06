#include "eddystone_tlm.h"


/* Eddystone-TLM 设备类型判断 */
uint8_t eddystone_tlm_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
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
    if(prase_data.data_len != sizeof(eddystone_tlm_raw_t))
        return 0;
    if(*((uint16_t *)prase_data.p_data) !=EDDYSTONE_UUID)
        return 0;
    if(prase_data.p_data[2]==EDDYSTONE_TLM)
    {
        return 1;
    }
    return 0;
}


/* Eddystone-TLM 设备广播数据过滤 */
uint8_t eddystone_tlm_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_tlm_rule_t *rule)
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
    eddystone_tlm_raw_t *eddystone = (eddystone_tlm_raw_t *)prase_data.p_data;

    uint8_t result =0;

    switch(rule->version)
    {
        case TLM_VERSION_FILTER_0: //过滤0x00
            result = (eddystone->tlm_version==0x00)?1:0;
            break;
        case TLM_VERSION_FILTER_1: //过滤0x01
            result = (eddystone->tlm_version==0x01)?1:0;
            break;
        case TLM_VERSION_FILTER_ALL: //all
            result = 1;
            break;
    }

    return result;
}



/*
 *  Eddystone-TLM 设备数据解析
 *
 *  返回：
 *      0：解析失败. 传入空指针、查找某个字段失败.
 *      1：解析成功.
 *
 *  识别内容：
 *      tlm_version + batt_vol + chip_temp + adv_cnt + sec_cnt.
 */
uint8_t eddystone_tlm_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,eddystone_tlm_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;

    data_t     adv_data;
    data_t     parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(EDDYSTONE_ADV_TYPE2,&adv_data,&parse_data)==0)
        return 0;
    eddystone_tlm_raw_t *eddystone = (eddystone_tlm_raw_t *)parse_data.p_data;
	memset(get_parse,0,sizeof(eddystone_tlm_parse_t));
    get_parse->tlm_version = eddystone->tlm_version;
    get_parse->batt_vol = mk_htons(eddystone->batt_vol);
    get_parse->chip_temp = mk_htons(eddystone->chip_temp);
    get_parse->adv_cnt = mk_htonl(eddystone->adv_cnt);
    get_parse->sec_cnt = mk_htonl(eddystone->sec_cnt);
	return 1;
}


