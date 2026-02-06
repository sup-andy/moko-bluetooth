#include "mk_nano.h"

/* MK-TOF 设备类型判断 */
uint8_t mk_nano_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    if(raw_data==NULL)
        return 0;
    data_t  adv_data;
    data_t  parse_data;

    adv_data.p_data = raw_data;
    adv_data.data_len = adv_len;
    if(adv_report_parse(MK_NANO_ADV_SERVICE_DATA_TYPE1,&adv_data,&parse_data)==0)
        return 0;
    if(adv_report_parse(MK_NANO_ADV_SERVICE_DATA_TYPE2,&adv_data,&parse_data)==0)
        return 0;
    if( (parse_data.data_len+1) != MK_NANO_ADV_SERVICE_DATA_TYPE_LEN )
        return 0;
    
    mk_nano_adv_t *mk_nano_adv = (mk_nano_adv_t *)parse_data.p_data;
    if(mk_nano_adv->adv_type !=MK_NANO_ADV_TYPE_NORNAL && mk_nano_adv->adv_type!=MK_NANO_ADV_TYPE_TIRGGER )
        return 0;
    return 1;
}



/* MK-TOF 设备类型过滤 */
uint8_t mk_nano_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_nano_rule_t *rule)
{
    if(raw_data==NULL || rule==NULL)
        return 0;

    if(rule->enable==0)
    {
        return 0;
    }
	
	//不存在过滤规则，所有都通过

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(MK_NANO_ADV_SERVICE_DATA_TYPE2,&adv_data,&parse_data)==0)
        return 0;

    mk_nano_adv_t *mk_nano_adv = (mk_nano_adv_t *)parse_data.p_data;

    char mf_id_str[BUF_512] = {0};
    hex_to_string(mf_id_str, (uint8_t*)(&mk_nano_adv->mf_id), sizeof(mk_nano_adv->mf_id));
    if(0 != string_match(mf_id_str, rule->mf_id))
        return 0;
    if (rule->adv_type != MK_NANO_ADV_TYPE_ALL)
    {
        if(rule->adv_type != mk_nano_adv->adv_type)
            return 0;
    }

    return 1;
}


uint8_t mk_nano_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_nano_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;

    if(adv_report_parse(MK_NANO_ADV_SERVICE_DATA_TYPE2,&adv_data,&parse_data)==0)
        return 0;

    mk_nano_adv_t *mk_nano_adv = (mk_nano_adv_t *)parse_data.p_data;
	memset(get_parse,0,sizeof(mk_nano_parse_t));

	get_parse->mf_id = mk_nano_adv->mf_id;
	get_parse->adv_type = mk_nano_adv->adv_type;
	get_parse->batt_vol = mk_nano_adv->batt_vol;
    get_parse->temperature = mk_nano_adv->temperature;
    get_parse->sec_cnt = mk_nano_adv->sec_cnt;
	get_parse->trigger_status = mk_nano_adv->trigger_status;

    if(prase_adv_name(get_parse->adv_name,raw_data,adv_len)==0)
    {  
    	return 0;
    }

	return 1;
}


