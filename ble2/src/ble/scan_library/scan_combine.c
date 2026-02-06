/*
 *
 *	广播包和回应包组包功能.
 *
 */
#include "scan_combine.h"
#include "library_config.h"
#include "common.h"

static struct scan_data_get *scan_data_get_raw = NULL;
static struct scan_data_get *scan_data_get_out = NULL;
static SCAN_COMBINE_DEAL_FUN data_out_deal;


static void scan_data_get_list_add(struct scan_data_get **root,uint8_t *mac,int8_t rssi,uint8_t *raw_data,uint8_t raw_len,uint8_t adv_len,uint8_t connectable,esp_ble_addr_type_t addr_type)
{
    struct scan_data_get *current = *root;
    struct scan_data_get *new_node = NULL;
    if(mac==NULL || raw_data==NULL)
        return;
    uint16_t mallo_len = sizeof(struct scan_data_get ) + raw_len;
    new_node = (struct scan_data_get*)malloc(mallo_len);
    if(new_node==NULL)
    {
        return;
    }
    memset((uint8_t *)new_node,0,mallo_len);
    new_node->raw_data = (uint8_t *)new_node + sizeof(struct scan_data_get);
    memcpy(new_node->mac,mac,6);
    new_node->rssi = rssi;
    new_node->raw_len = raw_len;
    new_node->adv_len = adv_len;
	new_node->connectable = connectable;
	new_node->addr_type = addr_type;
    new_node->timer = library_get_time_ms();
    memcpy(new_node->raw_data,raw_data,raw_len);
    if(current==NULL)
        *root = new_node;
    else
    {
        while(current->next!=NULL)
            current = current->next;
        current->next = new_node;
    }
}

void scan_data_get_list_free()
{
    struct scan_data_get *current = scan_data_get_raw;
    while(current!=NULL)
    {
        scan_data_get_raw = scan_data_get_raw->next;
        safe_free(current);
        current = scan_data_get_raw;
    }
    current = scan_data_get_out;
    while(current!=NULL)
    {
        scan_data_get_out = scan_data_get_out->next;
        safe_free(current);
        current = scan_data_get_out;
    }
}

uint16_t scan_data_get_list_num(struct scan_data_get **root)
{
    uint16_t len = 0;
    struct scan_data_get *current = *root;
    while(current!=NULL)
    {
        len ++;
        current = current->next;
    }
    return len;
}

uint32_t scan_combine_in_num1;
uint32_t scan_combine_in_num2;
uint32_t scan_combine_in_num3;
uint32_t scan_combine_in_num4;



uint32_t scan_combine_out_num;

/**@brief 扫描数据加入组包缓存.
 *
 * @param[in] mac:        蓝牙设备MAC.
 * @param[in] rssi:       蓝牙设备RSSI
 * @param[in] raw_data:   蓝牙设备广播数据
 * @param[in] raw_len:    蓝牙设备广播数据长度
 * @param[in] is_rsp:     广播数据是否是回应包
 */
void scan_combine_add(uint8_t *mac,int8_t rssi,uint8_t *raw_data,uint8_t raw_len,uint8_t is_rsp,uint8_t connectable,esp_ble_addr_type_t addr_type)
{
    uint8_t buf[62];
    uint8_t buflen = 0;


	if(scan_data_get_list_num(&scan_data_get_raw)>=MAX_SCAN_COMBINE_LIST_NUM)
	{
	//	LOG(DLOG_INFO, "scan_combine_add","NUM=%d",scan_data_get_list_num(&scan_data_get_raw));
		return;
	}

	scan_combine_in_num1 ++;
    if(is_rsp)
    {
        struct scan_data_get *current = scan_data_get_raw;
        struct scan_data_get *pre = NULL;
		uint32_t cycle_num=0;
        while(current!=NULL)
        {
            if(memcmp(current->mac,mac,6)==0)
            {
                memcpy(buf,current->raw_data,current->raw_len);
                buflen += current->raw_len;
                memcpy(buf+buflen,raw_data,raw_len);
                buflen += raw_len;
                scan_combine_in_num2 ++;
                scan_data_get_list_add(&scan_data_get_out,mac,rssi,buf,buflen,current->raw_len,current->connectable,addr_type);
                if(current==scan_data_get_raw)
                {
                    scan_data_get_raw = scan_data_get_raw->next;
                    safe_free(current);  
                }
                else
                {
                    pre->next = current->next;
                    safe_free(current);
                }
			//	printf("scan_combine_add cycle num=%d\r\n",cycle_num);
                return;
            }
			
            pre = current;
            current = current->next;
			cycle_num ++;
        }
		scan_combine_in_num3 ++;
	
        //这里这个情况可能存在扫描数据处理不及时导致广播数据丢失，仅存在扫描数据的情况，这种情况直接把扫描数据
        //丢弃
    //  scan_data_get_list_add(&scan_data_get_out,mac,rssi,raw_data,raw_len,0,connectable,addr_type);

    }
    else
    {
        scan_data_get_list_add(&scan_data_get_raw,mac,rssi,raw_data,raw_len,raw_len,connectable,addr_type);
    }
}




/**@brief 扫描数据广播包和回应包组包处理.
 * @node  需要在主循环中调用。
 */
void scan_combine_process(void)
{
	
    while(scan_data_get_raw && library_timepassed_ms(scan_data_get_raw->timer,SCAN_RSP_TIMEOUT_MS) )
    {
    	scan_combine_in_num4 ++;
        struct scan_data_get *current = scan_data_get_raw;
        scan_data_get_raw = scan_data_get_raw->next;
		if(data_out_deal)
            data_out_deal(current);
        safe_free(current);
    }
    while(scan_data_get_out)
    {
    	scan_combine_out_num ++;
        struct scan_data_get *current = scan_data_get_out;
        scan_data_get_out = scan_data_get_out->next;
        if(data_out_deal)
            data_out_deal(current);
        safe_free(current);
    }
}


/**@brief 扫描数据广播包和回应包组包初始化.
 *
 * @param[in] callback:       组包完成后回调函数.
 */
void scan_combine_init(SCAN_COMBINE_DEAL_FUN callback)
{
    scan_data_get_list_free();
    data_out_deal = callback;
}






