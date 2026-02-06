#include "bxp_ibeacon.h"


/* BeaconX Pro-iBeacon 设备类型判断 */
uint8_t bxp_ibeacon_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    if(raw_data==NULL)
        return 0;
    data_t  adv_data;
    data_t  parse_data;

    //检查广播包
    adv_data.p_data = raw_data;
    adv_data.data_len = adv_len;
    if(adv_report_parse(BXP_IBEACON_ADV_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;
    if( (parse_data.data_len+1) != BXP_IBEACON_ADV_SERVICE_DATA_TYPE_LEN )
        return 0;

    bxp_ibeacon_adv_t *bxp_ibeacon_adv = (bxp_ibeacon_adv_t *)parse_data.p_data;
    if(bxp_ibeacon_adv->service_uuid !=BXP_IBEACON_ADV_SERVICE_UUID ||bxp_ibeacon_adv->data_type!=BXP_IBEACON_ADV_DATA_TYPE ||bxp_ibeacon_adv->len!=BXP_IBEACON_ADV_DATA_LEN)
        return 0;


    //检查回应包
    adv_data.p_data = raw_data+adv_len;
    adv_data.data_len = raw_len-adv_len;
    if(adv_report_parse(BXP_IBEACON_RSP_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;
    if( (parse_data.data_len+1) != BXP_IBEACON_RSP_SERVICE_DATA_TYPE_LEN )
        return 0;

    bxp_ibeacon_rsp_t *bxp_ibeacon_rsp = (bxp_ibeacon_rsp_t *)parse_data.p_data;
    if(bxp_ibeacon_rsp->service_uuid !=BXP_IBEACON_RSP_SERVICE_UUID ||bxp_ibeacon_rsp->frame_type!=BXP_IBEACON_RSP_FRAME_TYPE)
        return 0;

    return 1;
}



/* BeaconX Pro-iBeacon 设备类型过滤 */
uint8_t bxp_ibeacon_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_ibeacon_rule_t *rule)
{
    if(raw_data==NULL || rule==NULL)
        return 0;

    if(rule->enable == 0)
        return 0;

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(BXP_IBEACON_ADV_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;

    bxp_ibeacon_adv_t *bxp_ibeacon_adv = (bxp_ibeacon_adv_t *)parse_data.p_data;

    uint16_t current_major = mk_htons(bxp_ibeacon_adv->major);
    if(current_major < rule->min_major || current_major > rule->max_major)
    {
        return 0;
    }

    uint16_t current_minor  = mk_htons(bxp_ibeacon_adv->minor);
    if((current_minor < rule->min_minor) || (current_minor > rule->max_minor))
    {
        return 0;
    }

    if( imprecise_find_hex(bxp_ibeacon_adv->uuid,IBEACON_UUID_LEN,rule->uuid,rule->uuid_len)==0 )
    {
        return 0;
    }

    return 1;
}


/*
 *  BeaconX Pro-iBeacon 设备数据解析
 *
 *  返回：
 *      0：解析失败. 传入空指针、查找某个字段失败.
 *      1：解析成功.
 *
 *  说明：
 *      所有解析数据都在回应包中,但不需要判断是否有回应包,因为没有回应包会识别为iBeacon设备.
 *  
 *  解析内容：
 *      tx_power + major + minor + uuid + rssi_1m + adv_interval.
 */
uint8_t bxp_ibeacon_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_ibeacon_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;

    data_t  rsp_data;
    data_t  parse_data;
    rsp_data.p_data = raw_data+adv_len;
    rsp_data.data_len = raw_len-adv_len;

    if(adv_report_parse(BXP_TX_POWER_TYPE,&rsp_data,&parse_data) ==0)
    {   
    	return 0;
    }
	
	memset(get_parse,0,sizeof(bxp_ibeacon_parse_t));
	
    get_parse->tx_power = parse_data.p_data[0];
    if(adv_report_parse(BXP_IBEACON_RSP_SERVICE_DATA_TYPE,&rsp_data,&parse_data)==0)
        return 0;

    bxp_ibeacon_rsp_t *bxp_ibeacon_rsp = (bxp_ibeacon_rsp_t *)parse_data.p_data;

    get_parse->major = mk_htons(bxp_ibeacon_rsp->major);
    get_parse->minor = mk_htons(bxp_ibeacon_rsp->minor);
    get_parse->rssi_1m = bxp_ibeacon_rsp->rssi_1m;
    get_parse->adv_interval = bxp_ibeacon_rsp->adv_interval;
    memcpy(get_parse->uuid,bxp_ibeacon_rsp->uuid,IBEACON_UUID_LEN);
	return 1;
}


