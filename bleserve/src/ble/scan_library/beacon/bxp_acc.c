#include "bxp_acc.h"

static uint8_t bxp_acc_rate[] = {1,10,25,50,100};
static char *scale_str[] = {"2g","4g","8g","16g"};
static uint8_t axis_unit[] = {1,2,4,12}; //单位mg
/* Moko BeaconX Pro–ACC 设备识别 */
uint8_t bxp_acc_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    if(raw_data==NULL)
        return 0;

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(BXP_ACC_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;
    if( (parse_data.data_len+1) != BXP_ACC_SERVICE_DATA_TYPE_LEN )
        return 0;

    bxp_acc_raw_t *bxp_acc = (bxp_acc_raw_t *)parse_data.p_data;
    if(bxp_acc->service_uuid !=BXP_ACC_SERVICE_UUID ||bxp_acc->frame_type!=BXP_ACC_FRAME_TYPE)
        return 0;

    return 1;
}

/* Moko BeaconX Pro–ACC 设备过滤 */
uint8_t bxp_acc_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_acc_rule_t *rule)
{
    if(raw_data==NULL || rule==NULL)
        return 0;

    if(rule->enable == 0)
        return 0;

    
    return 1;
}



/*
 *  BeaconX Pro-ACC 设备数据解析
 *
 *  返回：
 *      0：解析失败. 传入空指针、查找某个字段失败.
 *      1：解析成功.
 *
 *  说明：
 *      所有解析数据都在广播包中,无回应包.
 *
 */
uint8_t bxp_acc_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_acc_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(BXP_ACC_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;
    if( (parse_data.data_len+1) != BXP_ACC_SERVICE_DATA_TYPE_LEN )
        return 0;

    bxp_acc_raw_t *bxp_acc = (bxp_acc_raw_t *)parse_data.p_data;
    memset(get_parse,0,sizeof(bxp_acc_parse_t));
    get_parse->ranging_data = bxp_acc->ranging_data;
    get_parse->adv_interval = bxp_acc->adv_interval*BXP_ACC_ADV_INTERVAL_UNIT;
	if(bxp_acc->data_rate >= (sizeof(bxp_acc_rate)/sizeof(bxp_acc_rate[0])))
		return 0;
    get_parse->rate = bxp_acc_rate[bxp_acc->data_rate];
	if(bxp_acc->scale >= (sizeof(scale_str)/sizeof(scale_str[0])))
		return 0;
	strcpy(get_parse->scale_str,scale_str[bxp_acc->scale]);

    get_parse->motion_threshold = bxp_acc->threshold*BXP_ACC_MOTION_THRESHOLD_UNIT;
    get_parse->x_axis = (int16_t)mk_htons(bxp_acc->x_axis);
	get_parse->x_axis = get_parse->x_axis /16*axis_unit[bxp_acc->scale];
    get_parse->y_axis = (int16_t)mk_htons(bxp_acc->y_axis);
	get_parse->y_axis = get_parse->y_axis /16*axis_unit[bxp_acc->scale];
    get_parse->z_axis = (int16_t)mk_htons(bxp_acc->z_axis);
	get_parse->z_axis = get_parse->z_axis /16*axis_unit[bxp_acc->scale];
    get_parse->batt_vol = mk_htons(bxp_acc->batt_vol);


    if(adv_report_parse(BXP_TX_POWER_TYPE,&adv_data,&parse_data) ==0)
        return 0;
    get_parse->tx_power = parse_data.p_data[0];
	return 1;
}



