#ifndef __JSON__DEV__PARAM__PROTOCOL__H__
#define __JSON__DEV__PARAM__PROTOCOL__H__
#include <stdio.h>
#include "cJSON.h"
#include "iface.h"



#define PARSE_JSON_STR(obj, key, buf) \
    do { \
        result = cjson_string_legal_judgment((obj), (key), (buf), 0, sizeof(buf)-1); \
        if (result != JSON_MSG_SUCCESS) return result; \
    } while(0)

#define PARSE_JSON_INT_TO_STR(obj, key, buf)  \
    do { \
        cJSON *item = cJSON_GetObjectItem(obj, key); \
        if (item) { \
            if (cJSON_IsNumber(item)) { \
                snprintf(buf, sizeof(buf), "%d", item->valueint); \
            } else if (cJSON_IsString(item)) { \
                safe_strcpy(buf, item->valuestring); \
            } \
        } \
    } while(0)

typedef enum
{
    OTA_NO_START    =   0,
    OTA_PROCESSING = 1,
    OTA_SUCCESS = 2,
    OTA_FALSE = 3,
}OTA_STATUS;


void json_dev_param_deal(uint16_t msg_id,cJSON *object);
void json_report_net_status(sys_net_type_t net_type, int rssi);
void json_report_ota_or_cert_result(uint16_t msgid,json_msg_result_t result_code);
void json_report_key_factory_reset(void);
void json_report_wifi_scan_result();
void json_report_power_loss();



#endif
