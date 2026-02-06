#include "bxp_tag.h"


/* MOKO_TagInfo 设备类型判断 */
uint8_t bxp_tag_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    if(raw_data==NULL)
        return 0;

    data_t  adv_data;
    data_t  prase_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(BXP_TAG_SERVICE_DATA_TYPE,&adv_data,&prase_data)==0)
        return 0;
    if(prase_data.data_len < sizeof(bxp_tag_adv_t))
        return 0;
    bxp_tag_adv_t *bxp_tag = (bxp_tag_adv_t *)prase_data.p_data;
    if(bxp_tag->service_uuid !=BXP_TAG_SERVICE_UUID ||bxp_tag->frame_type!=BXP_TAG_FRAME_TYPE)
        return 0;

    return 1;
}


/* 检查TAG过滤规则是否为空 */
static uint8_t is_tag_rule_empty( bxp_tag_rule_t *param )
{
#if 0
    /*所有规则都为空视为空*/
    for(uint16_t i=0;i<MAX_TAG_ID_RULE_NUM;i++)
    {
        if( param->rules[i].len!=0 )
            return 0;
    }
#else
    /*第一组规则为空就直接视为空*/
    if( strlen(param->id)!=0 )
        return 0;
#endif

    return 1;
}


/* MOKO BeaconX Pro-TagInfo 设备类型过滤 */
uint8_t bxp_tag_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_tag_rule_t *rule)
{

    if(raw_data==NULL || rule==NULL)
        return 0;

    if(rule->enable == 0)
        return 0;

    uint8_t result = 1;

    FIND_HEX_FUN find_hex = (rule->precise)?precise_find_hex:imprecise_find_hex;

    if( is_tag_rule_empty(rule) )
    {
        return 1;/*没有过滤内容,直接默认成功*/
    }

    data_t  adv_data;
    data_t  prase_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = adv_len;
    if(adv_report_parse(BXP_TAG_SERVICE_DATA_TYPE,&adv_data,&prase_data)==0)
        return 0;

    bxp_tag_adv_t *bxp_tag = (bxp_tag_adv_t *)prase_data.p_data;
    uint8_t tag_len = prase_data.data_len - BXP_TAG_TAG_ID_OFFSET;


    char tag_str[BUF_128] = {0};
    hex_to_string(tag_str, bxp_tag->tag_id, tag_len);

    if( 0 != string_match(tag_str, rule->id))
		return 0;


    return result;
}


/*
 *  BeaconX Pro-TagInfo 设备数据解析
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
uint8_t bxp_tag_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_tag_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;

    data_t  adv_data;
    data_t  prase_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;

	memset(get_parse,0,sizeof(bxp_tag_parse_t));
    if(adv_report_parse(BXP_TAG_SERVICE_DATA_TYPE,&adv_data,&prase_data)==0)
        return 0;
	

    bxp_tag_adv_t *bxp_tag = (bxp_tag_adv_t *)prase_data.p_data;

	get_parse->adv.hall_sensor_status = bxp_tag->sensor_status&0x01;
	get_parse->adv.accelerometer_check_move = (bxp_tag->sensor_status>>1)&0x01;
	get_parse->adv.have_accelerometer_sensor = (bxp_tag->sensor_status>>2)&0x01;
	get_parse->adv.have_temperature_sensor = (bxp_tag->sensor_status>>3)&0x01;
	get_parse->adv.have_humidity_sensor = (bxp_tag->sensor_status>>4)&0x01;
	get_parse->adv.have_flash = (bxp_tag->sensor_status>>5)&0x01;


	
    get_parse->adv.hall_trigger_event_count = mk_htons(bxp_tag->hall_trigger_event_count);
    get_parse->adv.motion_trigger_event_count = mk_htons(bxp_tag->motion_trigger_event_count);
    get_parse->adv.x_axis = (int16_t)mk_htons(bxp_tag->x_axis);
    get_parse->adv.y_axis = (int16_t)mk_htons(bxp_tag->y_axis);
    get_parse->adv.z_axis = (int16_t)mk_htons(bxp_tag->z_axis);

	if(get_parse->adv.have_temperature_sensor)
		get_parse->adv.temperature = (int16_t)mk_htons(bxp_tag->temperature);
	if(get_parse->adv.have_humidity_sensor)
		get_parse->adv.humidity = (uint16_t)mk_htons(bxp_tag->humidity);
	
    get_parse->adv.batt_vol = mk_htons(bxp_tag->batt_vol);
    get_parse->adv.tag_id_len = prase_data.data_len - BXP_TAG_TAG_ID_OFFSET;
    memcpy(get_parse->adv.tag_id,bxp_tag->tag_id,get_parse->adv.tag_id_len);

	//20240221 by ysh,后续beacon可以只以广播包来广播数据，所以后续我们直接在广播数据中查找是否存在需要解析的数据
	if(prase_adv_name(get_parse->rsp.adv_name,raw_data,raw_len))
	{
		get_parse->rsp.have_data_flag = 1;
	}

    return 1;
}


