#include "mk_tof.h"

/* MK-TOF 设备类型判断 */
uint8_t mk_tof_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    if(raw_data==NULL)
        return 0;
    data_t  adv_data;
    data_t  parse_data;

    adv_data.p_data = raw_data;
    adv_data.data_len = adv_len;
    if(adv_report_parse(MK_TOF_ADV_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;
    if( (parse_data.data_len+1) != MK_TOF_ADV_SERVICE_DATA_TYPE_LEN )
        return 0;
    mk_tof_adv_t *mk_tof_adv = (mk_tof_adv_t *)parse_data.p_data;
    if(mk_tof_adv->beacon_type !=MK_TOF_ADV_BEACON_CODE ||mk_tof_adv->sub_type!=MK_TOF_ADV_SUB_TYPE )
        return 0;

    return 1;
}



/* MK-TOF 设备类型过滤 */
uint8_t mk_tof_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_tof_rule_t *rule)
{
    if(raw_data==NULL || rule==NULL)
        return 0;

    if(rule->enable==0)
    {
        return 0;
    }
	

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(MK_TOF_ADV_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;

    mk_tof_adv_t *mk_tof_adv = (mk_tof_adv_t *)parse_data.p_data;

    char company_id_str[BUF_512] = {0};
    uint16_t mfg_code;
    mfg_code = mk_htons(mk_tof_adv->company_id);
    hex_to_string(company_id_str, (uint8_t*)(&mfg_code), sizeof(mfg_code));
    if(0 == string_match(company_id_str, rule->mfg_code))
        return 1;


    return 0;
}


uint8_t mk_tof_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_tof_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;

    if(adv_report_parse(MK_TOF_ADV_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;

    mk_tof_adv_t *mk_tof_adv = (mk_tof_adv_t *)parse_data.p_data;
	memset(get_parse,0,sizeof(mk_tof_parse_t));

	get_parse->adv.mfg_code = mk_tof_adv->company_id;
	get_parse->adv.beacon_code = mk_tof_adv->beacon_type;
	get_parse->adv.batt_vol = mk_tof_adv->batt_vol;
	memcpy(get_parse->adv.user_data,mk_tof_adv->user_data,MK_TOF_USER_DATA_LEN);
	get_parse->adv.ranging_distance = mk_tof_adv->ranging_distance;
    get_parse->adv.sub_type = mk_tof_adv->sub_type;
	
    /*20240223 by xll,后续beacon可以只以广播包来广播数据(广播包包括协议中广播包和回应包)，所以后续我们直接在广播数据中查找是否存在需要解析的数据*/
    if(prase_adv_name(get_parse->rsp.adv_name,raw_data,raw_len) == 1){
        get_parse->rsp.have_data_flag = 1;
    }

	return 1;
}


