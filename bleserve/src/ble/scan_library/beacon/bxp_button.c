#include "bxp_button.h"

static char *scale_str[] = {"2g","4g","8g","16g"};

/* Moko BeaconX Pro-AlarmButton 设备识别 */
uint8_t bxp_button_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    if(raw_data==NULL)
        return 0;

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = adv_len; //这里只能查广播包的内容,因为回应包里也有TYPE:0x16
    if(adv_report_parse(BXP_BUTTON_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;
    if(parse_data.data_len < sizeof(bxp_button_adv_t))
        return 0;
    bxp_button_adv_t *adv = (bxp_button_adv_t *)parse_data.p_data;
    if(adv->service_uuid !=BXP_BUTTON_SERVICE_UUID)
        return 0;

    if(adv->frame_type<BXP_BUTTON_MIN_FRAME_TYPE || adv->frame_type>BXP_BUTTON_MAX_FRAME_TYPE)
        return 0;

    return 1;
}

/* Moko BeaconX Pro-AlarmButton  设备类型过滤 */
uint8_t bxp_button_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_button_rule_t *rule)
{
    if(raw_data==NULL || rule==NULL)
        return 0;

    if(rule->enable == 0)
        return 0;


    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = adv_len; //这里只能查广播包的内容,因为回应包里也有TYPE:0x16
    if(adv_report_parse(BXP_BUTTON_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;

    bxp_button_adv_t *adv = (bxp_button_adv_t *)parse_data.p_data;

    uint8_t result = 1;

    switch(adv->frame_type)
    {
        case 0x20:
            if(rule->single_press == 0)
                result = 0;
            break;
        case 0x21:
            if(rule->double_press == 0)
                result = 0;
            break;
        case 0x22:
            if(rule->long_press == 0)
                result = 0;
            break;
        case 0x23:
            if(rule->abnormal_inactivity == 0)
                result = 0;
            break;
        default:
            result = 0;/*BeaconX Pro-Button后期如果增加其他frame_type,先按不通过处理*/
            break;
    }

    return result;
}


/*
 *  BeaconX Pro-AlarmButton 设备数据解析
 *
 *  返回：
 *      0：解析失败. 传入空指针、查找某个字段失败.
 *      1：解析成功.
 *
 *  说明：
 *      广播包和回应包中都有需要解析的数据.
 *      如果未扫描到回应包，则回应包解析数据中的flag为0.
 *
 */
uint8_t bxp_button_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_button_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;


    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_parse_type_uuid(BXP_BUTTON_SERVICE_DATA_TYPE,BXP_BUTTON_SERVICE_UUID,&adv_data,&parse_data)==0)
        return 0;
    memset(get_parse,0,sizeof(bxp_button_parse_t));
    bxp_button_adv_t *bxp_button_adv = (bxp_button_adv_t *)parse_data.p_data;

    get_parse->adv.frame_type = bxp_button_adv->frame_type-BXP_BUTTON_FRAME_TYPE_OFFSET;
	get_parse->adv.passwd_verify = bxp_button_adv->status_flag&0x01;
	get_parse->adv.alarm_status = (bxp_button_adv->status_flag>>1)&0x01;
    get_parse->adv.trigger_count = mk_htons(bxp_button_adv->trigger_count);
    get_parse->adv.dev_id_len = parse_data.data_len - 8;
    memcpy(get_parse->adv.dev_id,bxp_button_adv->other,get_parse->adv.dev_id_len);
    get_parse->adv.fw_type = parse_data.p_data[parse_data.data_len-2];

    if(prase_adv_name(get_parse->adv.adv_name,raw_data,adv_len)==0)
    {  
    	return 0;
    }
	//20240221 by ysh,后续beacon可以只以广播包来广播数据，所以后续我们直接在广播数据中查找是否存在需要解析的数据
	if(adv_parse_type_uuid(BXP_BUTTON_RSP_SERVICE_DATA_TYPE,BXP_BUTTON_RSP_SERVICE_UUID,&adv_data,&parse_data))
	{
        if(parse_data.data_len == sizeof(bxp_button_rsp_t))
        {
            bxp_button_rsp_t *bxp_button_rsp = (bxp_button_rsp_t *)parse_data.p_data;

            get_parse->rsp.have_data_flag = 1;
            get_parse->rsp.frame_type = bxp_button_rsp->type;
            if(bxp_button_rsp->full_scale>= (sizeof(scale_str)/sizeof(scale_str[0])))
                return 0;
            strcpy(get_parse->rsp.scale_str,scale_str[bxp_button_rsp->full_scale]);
            get_parse->rsp.motion_threshold = mk_htons(bxp_button_rsp->motion_threshold);
            get_parse->rsp.x_axis = (int16_t)mk_htons(bxp_button_rsp->x_axis);
            get_parse->rsp.y_axis = (int16_t)mk_htons(bxp_button_rsp->y_axis);
            get_parse->rsp.z_axis = (int16_t)mk_htons(bxp_button_rsp->z_axis);
            get_parse->rsp.temperature = mk_htons(bxp_button_rsp->temperature);
            get_parse->rsp.ranging_data = bxp_button_rsp->ranging_data;
            get_parse->rsp.batt_vol = mk_htons(bxp_button_rsp->batt_vol);
        }
        if(adv_report_parse(BXP_TX_POWER_TYPE,&adv_data,&parse_data) ==0)
            return 0;
        get_parse->rsp.tx_power = parse_data.p_data[0];
	}

	return 1;
}

