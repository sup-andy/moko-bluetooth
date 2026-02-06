#include "ble_init.h"
#include "dbg.h"
#include "bleserve.h"
#include "sys_lib.h"



#define BLE_TAG	 "BLE"


static uint8_t g_ble_adv_state;
static uint8_t g_ble_scan_state;


static BLE_SCAN_CALLBACK ble_scan_cb=NULL;
static ble_scan_data_t ble_scan_data;
static ble_phy_filter_t ble_scan_phy = BLE_PHY_42_1M;


uint8_t get_ble_mac(uint8_t *mac)
{
	static esp_bd_addr_t ble_mac;
	static uint8_t flag = 0;
	memset(mac,0,6);
	if(flag ==0 )
	{
		if(sl_cmd_sys_read_ble_mac_ctl(1000,ble_mac)==ESP_OK)
		{
			//20250630 byysh,防止从模块异常返回全0的MAC
			uint8_t unknow_mac[6] = {0};
			if(memcmp(ble_mac,unknow_mac,6)==0)
				return 0;
			flag = 1;
		}
		else
		{
			return 0;
		}
	}
	memcpy(mac,ble_mac,6);
	return 1;
}
uint8_t ble_scan_phy_filter(esp_ble_gap_adv_type_t type,esp_ble_gap_pri_phy_t primary_phy)
{
	//传统广播
	if(type>=0X10)
	{
		if(ble_scan_phy==BLE_PHY_42_1M || ble_scan_phy==BLE_PHY_42_50_1M)
			return 1;
		else
			return 0;
	}
	//扩展广播
	else
	{
		if(primary_phy==ESP_BLE_GAP_PRI_PHY_1M)
		{
			if(ble_scan_phy==BLE_PHY_50_1M || ble_scan_phy==BLE_PHY_42_50_1M)
				return 1;
			else
				return 0;
		}
		else
		{
			if(ble_scan_phy==BLE_PHY_CODED)
				return 1;
			else
				return 0;
		}
	}
}
uint32_t scan_int_num = 0;
uint32_t scan_int_deal_num=0;
uint32_t scan_error_num = 0;

static void esp_gap_cb(esp_gap_ble_cb_event_t event, esp_ble_gap_cb_param_t *param)
{
    switch (event) {
	case ESP_GAP_BLE_EXT_ADV_SET_PARAMS_COMPLETE_EVT:
		 //LOG(DLOG_INFO,  "adv param set complete,status=%d",param->ext_adv_set_params.status);
		 break;
	
	 case ESP_GAP_BLE_EXT_ADV_DATA_SET_COMPLETE_EVT:
		 LOG(DLOG_INFO,  "adv data set complete");
		 
		 break;
	
	 case ESP_GAP_BLE_EXT_SCAN_RSP_DATA_SET_COMPLETE_EVT:
		 LOG(DLOG_INFO,  "rsp data set complete");
		 
		 break;
	
	 case ESP_GAP_BLE_EXT_ADV_START_COMPLETE_EVT:
		 LOG(DLOG_INFO,  "adv start");
		 g_ble_adv_state = 1;
		 break;
	
	 case ESP_GAP_BLE_EXT_ADV_STOP_COMPLETE_EVT:
		 LOG(DLOG_INFO,  "adv stop");
		 g_ble_adv_state = 0;
		 break;
	
	 case ESP_GAP_BLE_SET_EXT_SCAN_PARAMS_COMPLETE_EVT:
		 LOG(DLOG_INFO,  "scan param set complete,status=%d",param->set_ext_scan_params.status); 
		 break;
	
	 case ESP_GAP_BLE_EXT_SCAN_START_COMPLETE_EVT:
		 LOG(DLOG_INFO,  "scan start");
		 g_ble_scan_state = 1;
		 
		 break;
	
	 case ESP_GAP_BLE_EXT_SCAN_STOP_COMPLETE_EVT:
		 LOG(DLOG_INFO,  "scan stop");
		 g_ble_scan_state = 0;
		 break;
	
	
	 case ESP_GAP_BLE_EXT_ADV_REPORT_EVT:
	 	{
	 	/*	uint8_t mac[] = {0XCd,0x10,0x2a,0x54,0xd4,0x40};
			if(memcmp(mac,param->ext_adv_report.params.addr,6)==0)
			{
				 LOG(DLOG_INFO, "ext scan result mac=%02x%02x%02x%02x%02x%02x,advlen=%d",
				 param->ext_adv_report.params.addr[0],
				 param->ext_adv_report.params.addr[1],
				 param->ext_adv_report.params.addr[2],
				 param->ext_adv_report.params.addr[3],
				 param->ext_adv_report.params.addr[4],
				 param->ext_adv_report.params.addr[5],
				 param->ext_adv_report.params.adv_data_len);
				 
				 LOG(DLOG_INFO, "EXT SCAN adv type=%02x,primary phy=%d,second phy=%d",
				 param->ext_adv_report.params.event_type,
				 param->ext_adv_report.params.primary_phy,
				 param->ext_adv_report.params.secondly_phy
				 );
			}*/
	
	 	}

		{
			scan_int_num++;
			esp_ble_gap_cb_param_t *scan_result = (esp_ble_gap_cb_param_t *)param;
			memcpy(ble_scan_data.conn_data.mac,scan_result->ext_adv_report.params.addr,sizeof(esp_bd_addr_t));
           	ble_scan_data.conn_data.addr_type = scan_result->ext_adv_report.params.addr_type;
		   	ble_scan_data.rssi = scan_result->ext_adv_report.params.rssi;
			ble_scan_data.raw_len = scan_result->ext_adv_report.params.adv_data_len;
		   	
			//当广播设备的广播类型为ADV_IND时，不管是否存在回应包，扫描设备均会发起一下扫描请求。然后无扫描数据
			if(ble_scan_data.raw_len==0)
			{
				scan_error_num++;
				break;
			}
			if(ble_scan_phy_filter(scan_result->ext_adv_report.params.event_type,scan_result->ext_adv_report.params.primary_phy)==0)
			{
				//phy filter error
				break;
			}

		   	if(scan_result->ext_adv_report.params.event_type==ESP_BLE_ADV_REPORT_EXT_ADV_IND ||
				scan_result->ext_adv_report.params.event_type==ESP_BLE_LEGACY_ADV_TYPE_IND)
		   	{
		   		ble_scan_data.connectable = 1;
		   	}
			else
			{
				ble_scan_data.connectable = 0;
			}
			//回应包判断
			if(scan_result->ext_adv_report.params.event_type ==ESP_BLE_LEGACY_ADV_TYPE_SCAN_RSP_TO_ADV_IND ||
				scan_result->ext_adv_report.params.event_type ==ESP_BLE_LEGACY_ADV_TYPE_SCAN_RSP_TO_ADV_SCAN_IND)
			{
				ble_scan_data.adv_len = 0;
			}
			else
			{
				ble_scan_data.adv_len = scan_result->ext_adv_report.params.adv_data_len;
			}
			
			
		   	memcpy(ble_scan_data.adv_data,scan_result->ext_adv_report.params.adv_data,ble_scan_data.raw_len);
			if(ble_scan_cb)
			{
				scan_int_deal_num ++;
				ble_scan_cb(&ble_scan_data);
			}
		}	
		 break;
	
	 case ESP_GAP_BLE_UPDATE_CONN_PARAMS_EVT:
		 LOG(DLOG_INFO,  "update connection params status = %d, min_int = %d, max_int = %d,conn_int = %d,latency = %d, timeout = %d",
				  param->update_conn_params.status,
				  param->update_conn_params.min_int,
				  param->update_conn_params.max_int,
				  param->update_conn_params.conn_int,
				  param->update_conn_params.latency,
				  param->update_conn_params.timeout);
		 
		 break;

    default:
        break;
		
    }
}

esp_ble_gap_ext_adv_params_t ext_adv_params = {
    .type = ESP_BLE_GAP_SET_EXT_ADV_PROP_LEGACY_IND,
    .interval_min = 0xa0, //100MS
    .interval_max = 0xa0, //100MS
    .channel_map = ADV_CHNL_ALL,
    .filter_policy = ADV_FILTER_ALLOW_SCAN_ANY_CON_ANY,
    .primary_phy = ESP_BLE_GAP_PHY_1M,
    .max_skip = 0,
    .secondary_phy = ESP_BLE_GAP_PHY_1M,
    .sid = 0,
    .scan_req_notif = false,
    .own_addr_type = BLE_ADDR_TYPE_PUBLIC,
    .tx_power = EXT_ADV_TX_PWR_NO_PREFERENCE,//EXT_ADV_TX_PWR_NO_PREFERENCE,
};
static esp_ble_gap_ext_adv_t ext_adv[1] = {
    // instance, duration, peroid
    [0] = {0, 0, 0},
};
	
static esp_ble_ext_scan_params_t ext_scan_params = {
    .own_addr_type = BLE_ADDR_TYPE_PUBLIC,
    .filter_policy = BLE_SCAN_FILTER_ALLOW_ALL,
    .scan_duplicate = BLE_SCAN_DUPLICATE_DISABLE,
    .cfg_mask = ESP_BLE_GAP_EXT_SCAN_CFG_UNCODE_MASK | ESP_BLE_GAP_EXT_SCAN_CFG_CODE_MASK, 
    .uncoded_cfg = {BLE_SCAN_TYPE_ACTIVE, 40, 40}, 
    .coded_cfg = {BLE_SCAN_TYPE_ACTIVE, 40, 40},
};




void ble_ibeacon_adv(ble_ibeacon_adv_t ibeacon)
{
	sl_cmd_tx_power_set(ESP_BLE_PWR_TYPE_ADV,ibeacon.tx_power_seq);
	if(ibeacon.connectable)
	{
		ext_adv_params.type = ESP_BLE_GAP_SET_EXT_ADV_PROP_LEGACY_IND;
	}
	else
	{
		ext_adv_params.type = ESP_BLE_GAP_SET_EXT_ADV_PROP_LEGACY_SCAN;
	}
	ext_adv_params.interval_min = ext_adv_params.interval_max = ibeacon.adv_interval*BLE_ADV_IBEACON_INTERVAL_UNIT/0.625;
	sl_ble_gap_ext_adv_set_param(0,&ext_adv_params);

	static uint8_t adv[31];
	uint8_t adv_len=0;
	adv[adv_len++] = 0x02;
	adv[adv_len++] = 0x01;
	adv[adv_len++] = 0x06;

	adv[adv_len++] = IBEACON_SERVICE_DATA_TYPE_LEN;
	adv[adv_len++] = IBEACON_SERVICE_DATA_TYPE;
	ibeacon_raw_t *ibeacon_data = (ibeacon_raw_t *)(adv+adv_len);
	ibeacon_data->service_uuid = IBEACON_SERVICE_UUID;
	ibeacon_data->type = IBEACON_FRAME_TYPE;
	ibeacon_data->len = IBEACON_DATA_LEN;
	memcpy(ibeacon_data->uuid,ibeacon.uuid,IBEACON_UUID_LEN);
	ibeacon_data->major = mk_htons(ibeacon.major);
	ibeacon_data->minor = mk_htons(ibeacon.minor);
	ibeacon_data->rssi_1m = ibeacon.rssi_1m;
	adv_len+= sizeof(ibeacon_raw_t);
	
	sl_ble_gap_ext_adv_set_raw_data(0,adv_len,adv);

	static uint8_t rsp[31];
	uint8_t rsp_len = 0;

	rsp[rsp_len++] = 0x04;
	rsp[rsp_len++] = 0x16;
	*((uint16_t*)(rsp+rsp_len)) = BLE_DEV_UUID;
	rsp_len+=2;
	rsp[rsp_len++] = DEVICE_TYPE;

    char device_name[MAX_DEVICE_INFO_LEN+1];

    sprintf(device_name,"%s",DEFAULT_DEV_MODEL);

	rsp[rsp_len++] = strlen(device_name) +1;
	rsp[rsp_len++] = 0x09;
	memcpy(rsp+rsp_len,device_name,strlen(device_name));
	rsp_len += strlen(device_name);

	esp_err_t ret;
	ret =sl_ble_gap_ext_adv_set_rsp_data(0,rsp_len,rsp);
    LOG(DLOG_NOTICE, "sl_ble_gap_ext_adv_set_rsp_data ret=%x",ret);
	ret = sl_ble_gap_set_device_name(device_name);
    LOG(DLOG_NOTICE, "sl_ble_gap_set_device_name ret=%x",ret);

	
	sl_ble_gap_ext_adv_start(1,&ext_adv[0]);
	

}


void ble_scan_set_phy(ble_phy_filter_t phy)
{
	ble_scan_phy = phy;
	switch(phy)
	{
		case BLE_PHY_42_1M:
		case BLE_PHY_50_1M:
		case BLE_PHY_42_50_1M:
			ext_scan_params.cfg_mask = ESP_BLE_GAP_EXT_SCAN_CFG_UNCODE_MASK;
			break;
		case BLE_PHY_CODED:
			ext_scan_params.cfg_mask = ESP_BLE_GAP_EXT_SCAN_CFG_CODE_MASK;
			break;
	}
}
void ble_scan_set_scanmode(esp_ble_scan_type_t scan_type)
{
    ext_scan_params.uncoded_cfg.scan_type = scan_type;
    ext_scan_params.coded_cfg.scan_type = scan_type;
}
void ble_scan_set_scan_param(bleserve_t syscfg)
{
    ble_scan_set_phy(syscfg.lwbt.config.phytype);
    ble_scan_set_scanmode(syscfg.lwbt.config.activescan);
}


void ble_scan_set_start(void)
{
	if(g_ble_scan_state)
		return;
	sl_ble_gap_ext_scan_set_param(&ext_scan_params);
	sl_ble_gap_ext_scan_start();
}
void ble_scan_stop(void)
{
	if(g_ble_scan_state==0)
		return;
	sl_ble_gap_ext_scan_stop();
}
void ble_scan_reg_cb(BLE_SCAN_CALLBACK cb)
{
	ble_scan_cb = cb;
}
uint8_t get_ble_adv_state(void)
{
     return  g_ble_adv_state ;
}
uint8_t get_ble_scan_state(void)
{
     return  g_ble_scan_state ;
}





void ble_init(void)
{
    sl_ble_init();
    //register the  callback function to the gap module
    sl_gap_event_reg_cb(esp_gap_cb);

    esp_err_t local_mtu_ret = sl_ble_gatt_set_local_mtu(247);
    if (local_mtu_ret){
        LOG(DLOG_ERR,  "set local  MTU failed, error code = %x", local_mtu_ret);
    }
}
void ble_gatt_init(void)
{
	ble_perip_init();
	ble_central_init();
}
