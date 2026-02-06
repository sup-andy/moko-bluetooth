#include "bxp_deviceinfo.h"


/* BeaconX Pro-DeviceInfo 设备类型判断 */
uint8_t bxp_deviceinfo_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    if(raw_data==NULL)
        return 0;

    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(BXP_DEVICEINFO_JUDGE_ADV_TYPE,&adv_data,&parse_data)==0)
        return 0;
    if( (parse_data.data_len+1) != BXP_DEVICEINFO_JUDGE_ADV_LEN )
        return 0;

    bxp_deviceinfo_raw_t *deviceinfo = (bxp_deviceinfo_raw_t *)parse_data.p_data;
    if(deviceinfo->service_uuid !=BXP_DEVICEINFO_JUDGE_SERVICE_UUID ||deviceinfo->frame_type!=BXP_DEVICEINFO_JUDGE_FRAME_TYPE)
        return 0;

    return 1;
}

/* BeaconX Pro-DeviceInfo 设备类型过滤 */
uint8_t bxp_deviceinfo_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_deviceinfo_rule_t *rule)
{
    if(raw_data==NULL || rule==NULL)
        return 0;

    if(rule->enable == 0)
        return 0;

    
    return 1;
}


/*
 *  BeaconX Pro-DeviceInfo 设备数据解析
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
uint8_t bxp_deviceinfo_parse(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,bxp_deviceinfo_parse_t *get_parse)
{
    if(raw_data==NULL || get_parse==NULL)
        return 0;


    /*广播数据解析*/
    data_t  adv_data;
    data_t  parse_data;
    adv_data.p_data = raw_data;
    adv_data.data_len = raw_len;
    if(adv_report_parse(BXP_DEVICEINFO_JUDGE_ADV_TYPE,&adv_data,&parse_data)==0)
        return 0;

    bxp_deviceinfo_raw_t *deviceinfo = (bxp_deviceinfo_raw_t *)parse_data.p_data;
	memset(get_parse,0,sizeof(bxp_deviceinfo_parse_t));
    get_parse->adv.ranging_data = deviceinfo->ranging_data;
    get_parse->adv.adv_interval = deviceinfo->adv_interval*BXP_DEVINFO_ADV_INTERVAL_UNIT;
    get_parse->adv.battery_voltage = mk_htons(deviceinfo->battery_voltage);
	if((deviceinfo->device_property_indicator&0x03)==0)
	{
		get_parse->adv.passwd_verify = 1;
	}
	else
		get_parse->adv.passwd_verify = 0;
	
	if((deviceinfo->device_property_indicator&0x04))
	{
		get_parse->adv.have_light_sensor = 1;
	}
	else
		get_parse->adv.have_light_sensor = 0;
	
	if((deviceinfo->switch_status_indicator&0x02))
	{
		get_parse->adv.light_sensor_status = 1;
	}
	else
		get_parse->adv.light_sensor_status = 0;
	get_parse->adv.major_ver = (mk_htons(deviceinfo->fw_version)>>12)&0x000f;
	get_parse->adv.minor_ver = (mk_htons(deviceinfo->fw_version)>>8)&0x000f;
    get_parse->adv.patch_ver = mk_htons(deviceinfo->fw_version)&0x00ff;

    if(adv_report_parse(BXP_TX_POWER_TYPE,&adv_data,&parse_data) ==0)
        return 0;
    get_parse->adv.tx_power = (int8_t)parse_data.p_data[0];

	//20240221 by ysh,后续beacon可以只以广播包来广播数据，所以后续我们直接在广播数据中查找是否存在需要解析的数据
	if(prase_adv_name(get_parse->rsp.adv_name,raw_data,raw_len))
	{
		get_parse->rsp.have_data_flag = 1;
	}

    return 1;
}

