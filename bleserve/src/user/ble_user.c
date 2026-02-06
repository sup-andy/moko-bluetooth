#include "ble_user.h"
#include "scan_filter_lib.h"
#include "ble_conn_comm.h"
#include "scan_dup_filter.h"
#include "json_msg_deal.h"
#include "cJSON.h"
#include "ble_data_report_deal.h"
#include "ble_conn_comm.h"
#include "system_port.h"
#include "bleserve.h"


#define MAX_ADV_FIFO	50

static ble_scan_data_t g_scan_data_report[MAX_ADV_FIFO] = {0};
static uint16_t adv_fifo_in=0,adv_fifo_out=0;
static uint8_t celan_scan_data_flag = 0;

extern bleserve_t syscfg;

scan_beacon_list_t scan_root = {0};

static uint8_t period_report_state = 0;

uint16_t get_scan_beacon_num(void)
{
	return scan_root.count;
}

uint32_t scan_in_num=0;
uint32_t scan_out_num=0;
uint32_t filter_num = 0;
uint32_t combine_num = 0;

static void clear_scan_data_fifo(void)
{
	adv_fifo_in = adv_fifo_out;
}
void ble_scan_data_fifo_in(ble_scan_data_t *new_data)
{
	if(new_data==NULL)
		return;
	memset(&g_scan_data_report[adv_fifo_in],0,sizeof(g_scan_data_report[adv_fifo_in]));
	memcpy(&g_scan_data_report[adv_fifo_in],new_data,sizeof(ble_scan_data_t));
	adv_fifo_in++;
	adv_fifo_in%=MAX_ADV_FIFO;
	scan_in_num ++;
    if(((adv_fifo_in + MAX_ADV_FIFO - adv_fifo_out) % MAX_ADV_FIFO) >= ADV_FIFO_PROCESS_THRESHOLD)
    {
        sem_post(syscfg.lwbt.blescan_process_sem);
    }
}
static void ble_scan_error_data_deal(uint8_t *data,uint8_t *raw_len,uint8_t *adv_len)
{
	if(data==NULL || raw_len==NULL || adv_len==NULL)
		return;
	uint8_t *adv_data = data;
	uint8_t *rsp_data = data+*adv_len;
	uint8_t rsp_len = *raw_len-*adv_len;
	uint8_t current_adv_len=0;
	uint8_t current_rsp_len=0;
	while(current_adv_len<*adv_len)
	{
		if(adv_data[current_adv_len]!=0)
		{
			current_adv_len += adv_data[current_adv_len]+1;
		}
		else
			break;
	}
	//基本上不存在这个情况，假设有不处理
	if(current_adv_len>*adv_len)
		return;
	static uint32_t timer;
	timer = get_sys_time_ms();
	while(current_rsp_len<rsp_len)
	{
		if(timepassed_ms(timer,3000))
		{
		}
		if(rsp_data[current_rsp_len]!=0)
		{
			current_rsp_len += rsp_data[current_rsp_len]+1;
		}
		else
			break;

	}
	//基本上不存在这个情况，假设有不处理
	if(current_rsp_len>rsp_len)
	{
		//LOG(DLOG_ERR,"current_rsp_len=%d,rsp_len=%d,raw_len=%d,adv_len=%d",current_rsp_len,rsp_len,*raw_len,*adv_len);
		return;
	}
	if(current_adv_len && *adv_len!=current_adv_len)
	{
		*adv_len = current_adv_len;
		*raw_len = *adv_len + rsp_len;
	}
	if(current_rsp_len && rsp_len!=current_rsp_len)
	{
		*raw_len = current_adv_len + current_rsp_len;
		memcpy(adv_data+current_adv_len,rsp_data,current_rsp_len);
	}
	//在广播包和回应包分开的情况出现过一个设备异常，原始数据长度31，广播包长度为0（实际不为0），其实回应包长度也为0,原始数据值全为0的情况
	if(current_adv_len==0 && current_rsp_len==0)
	{
		*raw_len = 0;
		*adv_len = 0;
	}
	
}
void scan_data_fifo_out(void)
{
	ble_scan_data_t *p_adv = NULL;
	
	while(adv_fifo_in != adv_fifo_out)
	{
		p_adv = &g_scan_data_report[adv_fifo_out];
		adv_fifo_out++;
		adv_fifo_out%=MAX_ADV_FIFO;
		scan_out_num++;
		//有一个客户固件的插座，广播包和回应包后面都带着很多00
		ble_scan_error_data_deal(p_adv->adv_data,&p_adv->raw_len,&p_adv->adv_len);
		
		scan_combine_add(p_adv->conn_data.mac,p_adv->rssi,p_adv->adv_data,p_adv->raw_len,p_adv->raw_len-p_adv->adv_len,p_adv->connectable,p_adv->conn_data.addr_type);
	}
}








void scan_combine_data_deal(scan_beacon_t *beacon)
{
	beacon_type_t beacon_type = filter_all_rules(beacon,&syscfg.lwbt.config.ble_filter_rule);
	if(beacon_type!=BEACON_TYPE_ERROR)
	{
		filter_num ++;

		beacon->type = beacon_type;

		//by ysh,限制扫描和上报的链表数量，加起来不超过MAX_DUP_FILTER_BEACON_NUM，便于有足够的内存处理处理发送
		if((scan_beacon_num(&scan_root))>=MAX_DUP_FILTER_BEACON_NUM)
			scan_beacon_free_head(&scan_root);
        if(syscfg.serv.postintv == 0)
            scan_dup_filter(&scan_root,beacon, DUP_FILTER_RULE_NONE);
        else
		    scan_dup_filter(&scan_root,beacon,syscfg.lwbt.config.ble_dup_rule);
	}
}



static uint8_t ble_scan_switch_need_open(void)
{
	//20250628 ble_scan_switch表示上报开关，扫描一直开启不管是否连接上服务器
	if(/*syscfg.ble_scan_switch && get_mqtt_conn_state()*/1)
		return 1;
	else
		return 0;
}


void  ble_scan_switch_process(void)
{
	static uint8_t switch_state = 0;
    static uint32_t  timer;
	//正在连接蓝牙时、网关给beaconDFU、ota固件时不处理,因为他们都会对蓝牙扫描进行关闭
	if(get_ble_central_conn_state() != BLE_CENTRAL_DISCONNECT || get_ble_dfu_flag())
		return;
	switch(switch_state)
	{
		case 0:
            if(get_ble_scan_state()==0)
            {
                ble_scan_set_phy(syscfg.lwbt.config.at.phytype);
                ble_scan_set_scanmode(syscfg.lwbt.config.at.activescan);
    			ble_scan_set_start();
    			switch_state = 1;
                timer = get_sys_time_ms();
            }
			break;
		case 1:
			if(get_ble_scan_state() == 0 && timepassed_ms(timer,1000))
			{
				switch_state = 0;
			}
			break;
	}
}



void set_clear_scan_datat_flag(void)
{
	celan_scan_data_flag = 1;
}

