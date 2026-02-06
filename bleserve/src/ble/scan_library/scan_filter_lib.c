/**
 * 扫描数据按过滤规则进行过滤总接口.
 * 
 */
#include "scan_filter_lib.h"



/* 检查MAC过滤规则是否为空 */
static uint8_t is_mac_rule_empty( mac_rule_t *param )
{
#if 0
	/*所有规则都为空视为空*/
	for(uint16_t i=0;i<MAC_RULE_NUMBER;i++)
	{
		if( param->rule[i].len!=0 )
			return 0;
	}
#else
	/*第一组规则为空就直接视为空*/
	if( strlen(param->mac) != 0 )
		return 0;
#endif

	return 1;
}

/* 检查NAME过滤规则是否为空 */
static uint8_t is_name_rule_empty( name_rule_t *param )
{

#if 0
	/*所有规则都为空视为空*/
	for(uint16_t i=0;i<NAME_RULE_NUMBER;i++)
	{
		if( strlen(param->rule[i].name) !=0 )
		{
			return 0;
		}
	}
#else
	/*第一组规则为空就直接视为空*/
	if( strlen(param->name) !=0 )
		return 0;
#endif

	return 1;
}


/*RAW_DATA过滤*/
static uint8_t filter_raw_func(struct scan_beacon *scan,raw_rule_t *rule,beacon_type_t *current_type)
{
	uint8_t result = 0;
	beacon_type_t type = BEACON_TYPE_ERROR;

	/*第识别设备类型*/
	type = scan_type_judge(scan->raw_data, scan->raw_len, scan->adv_len);
    
	/*根据设备类型进行过滤*/
	result = scan_type_filter(scan->raw_data, scan->raw_len, scan->adv_len, type ,rule);

	*current_type = type;

	return result;
}

/*mac过滤*/
static uint8_t filter_mac_func(uint8_t *mac,mac_rule_t *param )
{
    
    bool filter = false;
    char MacStrData[BUF_16] = {0};
    
    /*name过滤开关打开,但没有过滤内容,直接默认成功*/
	if( is_mac_rule_empty(param) )
		return true;
    
    hex_to_string(MacStrData, mac, 6);
    if( 0 == string_match(MacStrData, param->mac))
        filter = true;
    return filter;

}




/*name过滤*/
static uint8_t filter_name_func(uint8_t *raw_data,uint8_t raw_len,name_rule_t *param)
{
    bool filter = false;

	/*name过滤开关打开,但没有过滤内容,直接默认成功*/
	if( is_name_rule_empty(param) )
		return true;


	char	adv_name[MAX_ADV_NAME_LEN+1];
	memset(adv_name,0,sizeof(adv_name));
	if( prase_adv_name(adv_name,raw_data,raw_len)==0 )
		return false;/*没有广播名称直接认为过滤失败*/

	if( 0 == string_match(adv_name, param->name))
		filter = true;

	return filter;
}


/*RSSI过滤*/
static uint8_t filter_rssi_func(int8_t current_rssi,int8_t filt_rssi)
{
	if(current_rssi>=filt_rssi)
		return 1;
	return 0;
}


/*
 *	规则过滤	
 *	过滤raw data时会根据几种类型开关切换设备类型,所有开关都关闭时会返回0,无需再做类型过滤。
 */
static beacon_type_t filter_rules_func(struct scan_beacon *scan,scan_filter_rule_t *rule)
{
	beacon_type_t	type = BEACON_TYPE_ERROR;
	
	switch(rule->relationship)
	{
		case RELATIONSHIP_NONE:
			type = scan_type_judge(scan->raw_data,scan->raw_len,scan->adv_len);
			break;
		case RELATIONSHIP_MAC:
			if( filter_mac_func(scan->mac, &rule->mac) )
				type = scan_type_judge(scan->raw_data,scan->raw_len,scan->adv_len);
			break;
		case RELATIONSHIP_NAME:
			if( filter_name_func(scan->raw_data,scan->raw_len, &rule->name) )
				type = scan_type_judge(scan->raw_data,scan->raw_len,scan->adv_len);
			break;
		case RELATIONSHIP_RAW:
			if( filter_raw_func(scan,&rule->raw,&type) == 0 )
				type = BEACON_TYPE_ERROR;
			break;
		case RELATIONSHIP_NAME_AND_RAW:
			if(filter_name_func(scan->raw_data,scan->raw_len, &rule->name)==0)
				return BEACON_TYPE_ERROR;
			if(filter_raw_func(scan,&rule->raw,&type)==0)
				return BEACON_TYPE_ERROR;
			break;
		case RELATIONSHIP_ALL:
			if(filter_mac_func(scan->mac, &rule->mac)==0)
				return BEACON_TYPE_ERROR;
			if(filter_name_func(scan->raw_data,scan->raw_len, &rule->name)==0)
				return BEACON_TYPE_ERROR;
			if(filter_raw_func(scan,&rule->raw,&type)==0)
				return BEACON_TYPE_ERROR;
			break;
		case RELATIONSHIP_NAME_OR_RAW:
			if(filter_name_func(scan->raw_data,scan->raw_len, &rule->name))
				return scan_type_judge(scan->raw_data,scan->raw_len,scan->adv_len);
			else if(filter_raw_func(scan,&rule->raw,&type))
				return type;
			else
				return BEACON_TYPE_ERROR;
			break;
		case RELATIONSHIP_NAME_AND_MAC:
			if(filter_name_func(scan->raw_data,scan->raw_len, &rule->name)==0)
				return BEACON_TYPE_ERROR;
			if( filter_mac_func(scan->mac, &rule->mac)==0)
				return BEACON_TYPE_ERROR;
			type = scan_type_judge(scan->raw_data,scan->raw_len,scan->adv_len);
			break;
		default:
			break;
	}

	return type;
}


/**@brief 扫描过滤总接口.
 * @node  包含rssi、mac、name、raw_data过滤。
 *
 * @param[in] scan:       蓝牙扫描数据.
 * @param[in] rule:       扫描过滤规则
 *
 * @return                过滤成功：返回过滤后的设备类型.
 *                        过滤失败：返回BEACON_TYPE_ERROR.
 
                          BEACON_TYPE_IBEACON：            iBeacon 设备类型
                          BEACON_TYPE_EDDYSTONE_UID：      EddyStone-UID 设备类型
                          BEACON_TYPE_EDDYSTONE_URL：      EddyStone-URL设备类型
                          BEACON_TYPE_EDDYSTONE_TLM：      EddyStone-TLM 设备类型
                          BEACON_TYPE_BXP_IBEACON：        Moko BeaconX Pro-iBeacon 设备类型
                          BEACON_TYPE_BXP_DEVICEINFO：     Moko BeaconX Pro-DeviceInfo 设备类型
                          BEACON_TYPE_BXP_ACC：            Moko BeaconX Pro-ACC 设备类型
                          BEACON_TYPE_BXP_TH：             Moko BeaconX Pro-T&H 设备类型
                          BEACON_TYPE_BXP_BUTTON：         Moko BeaconX Pro-AlarmButton 设备类型
                          BEACON_TYPE_BXP_TAG：            Moko BeaconX Pro-TagInfo  设备类型
                          BEACON_TYPE_UNKNOWN：            Unknown 设备类型
                          BEACON_TYPE_ERROR：              表示过滤失败.
 */
beacon_type_t filter_all_rules(scan_beacon_t *scan,scan_filter_rule_t *rule)
{
	if( rule == NULL )
		return BEACON_TYPE_ERROR;

	if( filter_rssi_func(scan->rssi, rule->rssi )==0)
		return BEACON_TYPE_ERROR;

	return filter_rules_func(scan,rule);
}


