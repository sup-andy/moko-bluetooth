#include "bxp_th.h"


/* Moko BeaconX Pro-T&H 设备识别 */
uint8_t bxp_th_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    if(raw_data==NULL)
        return 0;

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(BXP_TH_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;
    if( (parse_data.data_len+1) != BXP_TH_SERVICE_DATA_TYPE_LEN )
        return 0;

    bxp_th_raw_t *bxp_th = (bxp_th_raw_t *)parse_data.p_data;
    if(bxp_th->service_uuid !=BXP_TH_SERVICE_UUID ||bxp_th->frame_type!=BXP_TH_FRAME_TYPE)
        return 0;

    return 1;

}

/* Moko BeaconX Pro-T&H 设备过滤 */
uint8_t bxp_th_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_th_rule_t *rule)
{
    if(raw_data==NULL || rule==NULL)
        return 0;

    if(rule->enable == 0)
        return 0;
    
    return 1;
}


/*
 *  BeaconX Pro-T&H 设备数据解析
 *
 *  返回：
 *      0：解析失败. 传入空指针、查找某个字段失败.
 *      1：解析成功.
 *
 *  说明：
 *      所有解析数据都在广播包中,无回应包.
 *
 */
uint8_t bxp_th_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_th_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(BXP_TH_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;

    bxp_th_raw_t *bxp_th = (bxp_th_raw_t *)parse_data.p_data;
	
	memset(get_parse,0,sizeof(bxp_th_parse_t));

    get_parse->ranging_data = bxp_th->ranging_data;
    get_parse->adv_interval = bxp_th->adv_interval*BXP_TH_ADV_INTERVAL_UNIT;
    get_parse->temperature = mk_htons(bxp_th->temperature);
    get_parse->humidity = mk_htons(bxp_th->humidity);
    get_parse->batt_vol = mk_htons(bxp_th->batt_vol);
    get_parse->dev_type = bxp_th->dev_type;

    if(adv_report_parse(BXP_TX_POWER_TYPE,&adv_data,&parse_data) ==0)
        return 0;
    get_parse->tx_power = parse_data.p_data[0];

    return 1;
}



