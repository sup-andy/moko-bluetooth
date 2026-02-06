/**
 *
 * beacon设备类型识别接口.
 *
 */


#include "beacon_includes.h"



/**@brief 获取beacon设备的字符串名称.
 * @note  Beacon的名称在各自的头文件中宏定义
 *
 * @param[in] type:   beacon类型.
 * @return            beacon的字符串名称.
 */
char *get_scan_judge_string_type(beacon_type_t type)
{
    char *namestring = NULL;

    switch(type)
    {
        case BEACON_TYPE_IBEACON:
            namestring = IBEACON_NAME_STR;
            break;
        case BEACON_TYPE_EDDYSTONE_UID:
            namestring = EDDYSTONE_UID_NAME_STR;
            break;
        case BEACON_TYPE_EDDYSTONE_URL:
            namestring = EDDYSTONE_URL_NAME_STR;
            break;
        case BEACON_TYPE_EDDYSTONE_TLM:
            namestring = EDDYSTONE_TLM_NAME_STR;
            break;
     /*   case BEACON_TYPE_BXP_IBEACON:
            namestring = BXP_IBEACON_NAME_STR;
            break;*/
        case BEACON_TYPE_BXP_DEVICEINFO:
            namestring = BXP_DEVICE_INFO_NAME_STR;
            break;
        case BEACON_TYPE_BXP_ACC:
            namestring = BXP_ACC_NAME_STR;
            break;
        case BEACON_TYPE_BXP_TH:
            namestring = BXP_TH_NAME_STR;
            break;
        case BEACON_TYPE_BXP_BUTTON:
            namestring = BXP_BUTTON_NAME_STR;
            break;
        case BEACON_TYPE_BXP_TAG:
            namestring = BXP_TAG_INFO_NAME_STR;
            break;
        case BEACON_TYPE_MK_PIR:
            namestring = MK_PIR_NAME_STR;
            break;
        case BEACON_TYPE_UNKNOWN:
             namestring = UNKNOWN_NAME_STR;
             break;
		case BEACON_TYPE_MK_TOF:
			namestring = MK_TOF_NAME_STR;
			break;
        case BEACON_TYPE_ERROR:
             namestring = "Error Type";
             break;
		default:
			break;
    }

    return namestring;
}


/**@brief beacon设备类型识别.
 *
 * @param[in] raw_data:   蓝牙广播包和回应包原始数据.
 * @param[in] raw_len:    广播包和回应包的总长度
 * @param[in] adv_len:    广播包的长度
 * @return                beacon类型
 */
beacon_type_t scan_type_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    beacon_type_t result = BEACON_TYPE_ERROR;

  /*  if(bxp_ibeacon_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_BXP_IBEACON;
    }
    else*/ if(bxp_deviceinfo_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_BXP_DEVICEINFO;
    }
    else if(bxp_acc_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_BXP_ACC;
    }
    else if(bxp_th_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_BXP_TH;
    }
    else if(bxp_button_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_BXP_BUTTON;
    }
    else if(bxp_tag_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_BXP_TAG;
    }
    else if(mk_pir_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_MK_PIR;
    }
    else if(ibeacon_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_IBEACON;
    }
    else if(eddystone_uid_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_EDDYSTONE_UID;
    }
    else if(eddystone_url_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_EDDYSTONE_URL;
    }
    else if(eddystone_tlm_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_EDDYSTONE_TLM;
    }
	else if(mk_tof_judge(raw_data, raw_len, adv_len))
	{
		result = BEACON_TYPE_MK_TOF;
	}
    else if(mk_nano_judge(raw_data, raw_len, adv_len))
	{
		result = BEACON_TYPE_MK_NANO;
	}
    else if(unknown_judge(raw_data, raw_len, adv_len))
    {
        result = BEACON_TYPE_UNKNOWN;
    }

    return result;
}




