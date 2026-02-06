#include "unknown.h"


/*任何设备都可以被识别为unknown类型*/
uint8_t unknown_judge(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len)
{
    return 1;
}


uint8_t unknown_filter(uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,unknown_rule_t *rule)
{
    if(raw_data==NULL || rule==NULL)
        return 0;
    if(rule->enable == 0)
        return 0;

    if(strlen(rule->rule.data) == 0)
        return 1;

    char RawStrData[BUF_512] = {0};
    hex_to_string(RawStrData, raw_data, raw_len);
    if(0 != string_match(RawStrData, rule->rule.data))
        return 0;

    return 1;
}

