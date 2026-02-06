/**
 *
 * Beacon设备过滤总接口.
 *
 */

#include "beacon_includes.h"


/**@brief 根据蓝牙设备类型进行过滤.
 *
 * @param[in] raw_data:   蓝牙广播包和回应包原始数据.
 * @param[in] raw_len:    广播包和回应包的总长度
 * @param[in] adv_len:    广播包的长度
 * @param[in] type:       Beacon的类型
 * @param[in] rule:       Beacon的过滤规则
 *
 * @return                0过滤失败/1过滤成功
 */
uint8_t scan_type_filter( uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,beacon_type_t type,raw_rule_t *rule)
{
    uint8_t result = 0;
    switch(type)
    {
        case BEACON_TYPE_IBEACON:
            result = ibeacon_filter( raw_data,  raw_len, adv_len, &rule->ibeacon );
            break;
        case BEACON_TYPE_EDDYSTONE_UID:
            result = eddystone_uid_filter( raw_data,  raw_len, adv_len, &rule->eddystone_uid );
            break;
        case BEACON_TYPE_EDDYSTONE_URL:
            result = eddystone_url_filter( raw_data,  raw_len, adv_len, &rule->eddystone_url );
            break;
        case BEACON_TYPE_EDDYSTONE_TLM:
            result = eddystone_tlm_filter( raw_data,  raw_len, adv_len, &rule->eddystone_tlm );
            break;
    /*    case BEACON_TYPE_BXP_IBEACON:
            result = bxp_ibeacon_filter( raw_data, raw_len, adv_len, &rule->bxp_ibeacon );
            break;*/
        case BEACON_TYPE_BXP_DEVICEINFO:
            result = bxp_deviceinfo_filter( raw_data, raw_len, adv_len, &rule->bxp_deviceinfo );
            break;
        case BEACON_TYPE_BXP_ACC:
            result = bxp_acc_filter( raw_data, raw_len, adv_len, &rule->bxp_acc );
            break;
        case BEACON_TYPE_BXP_TH:
            result = bxp_th_filter( raw_data, raw_len, adv_len, &rule->bxp_th );
            break;
        case BEACON_TYPE_BXP_BUTTON:
            result = bxp_button_filter( raw_data, raw_len, adv_len, &rule->bxp_button );
            break;
        case BEACON_TYPE_BXP_TAG:
            result = bxp_tag_filter( raw_data, raw_len, adv_len, &rule->bxp_tag );
            break;
        case BEACON_TYPE_MK_PIR:
            result = mk_pir_filter( raw_data, raw_len, adv_len, &rule->mk_pir );
            break;
        case BEACON_TYPE_UNKNOWN:
             result = unknown_filter( raw_data, raw_len, adv_len, &rule->unknown );
             break;
		case BEACON_TYPE_MK_TOF:
			result = mk_tof_filter( raw_data, raw_len, adv_len, &rule->mk_tof );
			break;
        case BEACON_TYPE_MK_NANO:
			result = mk_nano_filter( raw_data, raw_len, adv_len, &rule->mk_nano );
			break;
        case BEACON_TYPE_ERROR:
             break;
		default:
			break;
    }

    return result;

}



