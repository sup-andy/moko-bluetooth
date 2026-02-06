#include "mk_pir.h"


/* MK-PIR 设备类型判断 */
uint8_t mk_pir_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    if(raw_data==NULL)
        return 0;
    data_t  adv_data;
    data_t  parse_data;

    adv_data.p_data = raw_data;
    adv_data.data_len = adv_len;
    if(adv_report_parse(MK_PIR_ADV_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;
    if( (parse_data.data_len+1) != MK_PIR_ADV_SERVICE_DATA_TYPE_LEN )
        return 0;

    mk_pir_adv_t *mk_pir_adv = (mk_pir_adv_t *)parse_data.p_data;
    if(mk_pir_adv->company_id !=MK_PIR_ADV_COMPANY_ID ||mk_pir_adv->type!=MK_PIR_ADV_DATA_TYPE ||mk_pir_adv->len!=MK_PIR_ADV_DATA_LEN)
        return 0;

    return 1;
}



/* MK-PIR 设备类型过滤 */
uint8_t mk_pir_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_pir_rule_t *rule)
{
    if(raw_data==NULL || rule==NULL)
        return 0;

    if(rule->enable == 0)
        return 0;

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(MK_PIR_ADV_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;

    mk_pir_adv_t *mk_pir_adv = (mk_pir_adv_t *)parse_data.p_data;


    //delay_response_status 过滤
    switch( rule->delay_response_status )
    {
        case SENSOR_SENSITIVITY_ALL:
            break;
        case SENSOR_SENSITIVITY_HIGH:
            if( GET_MK_PIR_DELAY_RESPONSE_STATUS(mk_pir_adv->dev_status) != MK_PIR_DELAY_RESPONSE_STATUS_HIGH_VALUE )
                return 0;
            break;
        case SENSOR_SENSITIVITY_MEDIUM:
            if( GET_MK_PIR_DELAY_RESPONSE_STATUS(mk_pir_adv->dev_status) != MK_PIR_DELAY_RESPONSE_STATUS_MED_VALUE )
                return 0;
            break;
        case SENSOR_SENSITIVITY_LOW:
            if( GET_MK_PIR_DELAY_RESPONSE_STATUS(mk_pir_adv->dev_status) != MK_PIR_DELAY_RESPONSE_STATUS_LOW_VALUE )
                return 0;
            break;
    }

    //door_status 过滤
    switch( rule->door_status )
    {
        case DOOR_STATUS_ALL:
            break;
        case DOOR_STATUS_CLOSE:
            if( GET_MK_PIR_DOOR_STATUS(mk_pir_adv->dev_status) != MK_PIR_DOOR_STATUS_CLOSE_VALUE )
                return 0;
            break;
        case DOOR_STATUS_OPEN:
            if( GET_MK_PIR_DOOR_STATUS(mk_pir_adv->dev_status) != MK_PIR_DOOR_STATUS_OPEN_VALUE )
                return 0;
            break;
    }

    //sensor_sensitivity 过滤
    switch( rule->sensor_sensitivity )
    {
        case SENSOR_SENSITIVITY_ALL:
            break;
        case SENSOR_SENSITIVITY_HIGH:
            if( GET_MK_PIR_SENSOR_SENSITIVITY(mk_pir_adv->dev_status) != MK_PIR_SENSOR_SENSITIVITY_HIGH_VALUE )
                return 0;
            break;
        case SENSOR_SENSITIVITY_MEDIUM:
            if( GET_MK_PIR_SENSOR_SENSITIVITY(mk_pir_adv->dev_status) != MK_PIR_SENSOR_SENSITIVITY_MED_VALUE )
                return 0;
            break;
        case SENSOR_SENSITIVITY_LOW:
            if( GET_MK_PIR_SENSOR_SENSITIVITY(mk_pir_adv->dev_status) != MK_PIR_SENSOR_SENSITIVITY_LOW_VALUE )
                return 0;
            break;
    }

    //sensor_detection_status 过滤
    switch( rule->sensor_detection_status )
    {
        case SENSOR_DETECTION_STATUS_ALL:
            break;
        case SENSOR_DETECTION_STATUS_NO_EFFECTIVE:
            if( GET_MK_PIR_SENSOR_DETECTION_STATUS(mk_pir_adv->dev_status) != MK_PIR_SENSOR_DETECTION_STATUS_NO_EFFECTIVE_VALUE )
                return 0;
            break;
        case SENSOR_DETECTION_STATUS_EFFECTIVE:
            if( GET_MK_PIR_SENSOR_DETECTION_STATUS(mk_pir_adv->dev_status) != MK_PIR_SENSOR_DETECTION_STATUS_EFFECTIVE_VALUE)
                return 0;
            break;
    }


    //major 过滤
    uint16_t current_major = mk_htons(mk_pir_adv->major);
    if(current_major < rule->min_major || current_major > rule->max_major)
    {
        return 0;
    }

    //minor 过滤
    uint16_t current_minor  = mk_htons(mk_pir_adv->minor);
    if((current_minor < rule->min_minor) || (current_minor > rule->max_minor))
    {
        return 0;
    }
    
    return 1;
}



uint8_t mk_pir_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,mk_pir_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;

    if(adv_report_parse(MK_PIR_ADV_SERVICE_DATA_TYPE,&adv_data,&parse_data)==0)
        return 0;

    mk_pir_adv_t *mk_pir_adv = (mk_pir_adv_t *)parse_data.p_data;
	memset(get_parse,0,sizeof(mk_pir_parse_t));

    get_parse->adv.delay_response_status = GET_MK_PIR_DELAY_RESPONSE_STATUS(mk_pir_adv->dev_status);
    get_parse->adv.door_status = GET_MK_PIR_DOOR_STATUS(mk_pir_adv->dev_status);
    get_parse->adv.sensor_sensitivity = GET_MK_PIR_SENSOR_SENSITIVITY(mk_pir_adv->dev_status);
    get_parse->adv.sensor_detection_status = GET_MK_PIR_SENSOR_DETECTION_STATUS(mk_pir_adv->dev_status);
    get_parse->adv.batt_vol = mk_htons(mk_pir_adv->batt_vol);
    get_parse->adv.major = mk_htons(mk_pir_adv->major);
    get_parse->adv.minor = mk_htons(mk_pir_adv->minor);
    get_parse->adv.rssi_1m = mk_pir_adv->rssi_1m;
    memcpy(get_parse->adv.time,mk_pir_adv->time,6);


	//20240221 by ysh,后续beacon可以只以广播包来广播数据，所以后续我们直接在广播数据中查找是否存在需要解析的数据
	if(adv_report_parse(BXP_TX_POWER_TYPE,&adv_data,&parse_data))
	{
		get_parse->rsp.tx_power = (int8_t)parse_data.p_data[0];
		get_parse->rsp.have_data_flag = 1;
	}
	if(prase_adv_name(get_parse->rsp.adv_name,raw_data,raw_len))
	{
		get_parse->rsp.have_data_flag = 1;
	}
    
	return 1;
}


