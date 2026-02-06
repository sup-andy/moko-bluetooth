#include "ble_data_report_deal.h"
#include "cJSON.h"
#include "json_msg_deal.h"
#include "sys_lib.h"
#include "bleserve.h"

extern bleserve_t syscfg;

static char *ble_type_msg[] = {"ibeacon","eddystone-uid","eddystone-url","eddystone-tlm"
						,"bxp-devinfo","bxp-acc","bxp-th","bxp-button","bxp-tag","pir","other","tof","nano_beacon_info"};


report_data_t report_data = {0};
static char beacon_str[BEACON_CACHE_SIZE]={0};


#define REPORT_TIMESTAMP_EN		    (syscfg.serv.rpt.timestamp)
#define REPORT_ADV_DATA_EN		    (syscfg.serv.rpt.data)
#define REPORT_CONNECTABLE_EN       (syscfg.serv.rpt.connectable)
#define REPORT_FRAME_TYPE_EN        (syscfg.serv.rpt.type)
#define REPORT_SCANNUMBER_EN        (syscfg.serv.rpt.scan_count)



char report_json_buf[REPORT_JSON_BUF_SIZE];


void scan_data_json_format()
{
    st_serv *serv = &syscfg.serv;
    if (cJSON_PrintPreallocated(report_data.root_json,report_json_buf,sizeof(report_json_buf), 0)) 
    {
        serv->postbuff = report_json_buf;
        serv->postlen  = strlen(report_json_buf);
    }
    report_data.item_num = 0 ;
	cJSON_Delete(report_data.root_json);
	report_data.root_json = NULL;
    report_data.data_json = NULL;
}


static void scan_data_report_func(void)
{

	json_print_send_scanpub(report_data.root_json);

	report_data.item_num = 0 ;
	cJSON_Delete(report_data.root_json);
	report_data.root_json = NULL;
	report_data.data_json = NULL;
}
void clear_scan_report_data(void)
{
    report_data.item_num = 0 ;
	cJSON_Delete(report_data.root_json);
	report_data.root_json = NULL;
	report_data.data_json = NULL;
}


static void report_data_insert_data_and_len(cJSON *array_json,uint16_t len)
{
    if(array_json==NULL)
    {
        return;
    }
	if(report_data.root_json ==NULL)
	{
		json_msg_add_head(&report_data.root_json,JSON_CMD_BLE_REPORT_DATA+JSON_REPORT_CMD);
		cJSON_AddItemToObject(report_data.root_json,"data", report_data.data_json = cJSON_CreateArray());
	}

    if(report_data.data_json!=NULL)
    {
        cJSON_AddItemToArray(report_data.data_json,array_json);
		report_data.item_num += 1; //加1 用于添加多个数组之间的 ','
    }
}


static void scan_report_data_array_str_insert(cJSON *value_json,uint16_t len)
{
	if(value_json==NULL || report_data.item_num >= MSG_MAX_JSON)
		return;
	
	report_data_insert_data_and_len(value_json,len);	
}



static void  json_str_add_num(char *json_str,char *name,int64_t number)
{
	uint16_t len = strlen(json_str);
	if(len==0)
	{
		sprintf(json_str,"{\"%s\":%lld}",name,number);
	}
	else
	{
		sprintf(json_str+len-1,",\"%s\":%lld}",name,number);
	}
}
static void  json_str_add_str(char *json_str,char *name,char *str)
{
	if(json_str==NULL || name==NULL || str==NULL)
		return;
	uint16_t len = strlen(json_str);
	if(len==0)
	{
		sprintf(json_str,"{\"%s\":\"%s\"}",name,str);
	}
	else
	{
		sprintf(json_str+len-1,",\"%s\":\"%s\"}",name,str);
	}
}
static void  json_str_add_raw_str(char *json_str,char *name,char *str)
{
	uint16_t len = strlen(json_str);
	if(len==0)
	{
		sprintf(json_str,"{\"%s\":%s}",name,str);
	}
	else
	{
		sprintf(json_str+len-1,",\"%s\":%s}",name,str);
	}
}

static void json_str_add_data_json(void)
{
	cJSON *value_json;
    value_json = cJSON_CreateRaw(beacon_str);
	uint16_t json_len = strlen(beacon_str);
	
	scan_report_data_array_str_insert(value_json,json_len);

	beacon_str[0] = 0;
}

static void scan_data_json_ibeacon_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};
    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);
	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}


    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
    	ibeacon_parse_t ibeacon;
    	//这里肯定可以解析成功
    	if(ibeacon_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&ibeacon))
    	{
    		memset(temp_string, 0, sizeof(temp_string));
    	    hex_to_string(temp_string,ibeacon.uuid,IBEACON_UUID_LEN);
    	    json_str_add_str(beacon_str,"uuid",temp_string);
    	    json_str_add_num(beacon_str,"major",ibeacon.major);
    	    json_str_add_num(beacon_str,"minor",ibeacon.minor);
    	    json_str_add_num(beacon_str,"rssi_1m",ibeacon.rssi_1m);
    	}
    }

	json_str_add_data_json();	
}


static void scan_data_json_eddystone_uid_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

	if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);
	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}

    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
    	eddystone_uid_parse_t eddystone_uid;
    	//这里肯定可以解析成功
    	if(eddystone_uid_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&eddystone_uid))
    	{
    	    hex_to_string(temp_string,eddystone_uid.namespace,EDDYSTONE_UID_NAMESPACE_LEN);
    	    json_str_add_str(beacon_str,"namespace",temp_string);
    		hex_to_string(temp_string,eddystone_uid.instance,EDDYSTONE_UID_INSTANCE_LEN);
    	    json_str_add_str(beacon_str,"instance",temp_string);
    	    json_str_add_num(beacon_str,"rssi_0m",eddystone_uid.rssi_0m);
    	}
    }
	json_str_add_data_json();
}


static void scan_data_json_eddystone_url_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);

	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}



    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
    	eddystone_url_parse_t eddystone_url;
    	//这里肯定可以解析成功
    	if(eddystone_url_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&eddystone_url))
    	{
       		json_str_add_str(beacon_str,"url",eddystone_url.url_str_data);
        	json_str_add_num(beacon_str,"rssi_0m",eddystone_url.rssi_0m);
    	}
    }
	json_str_add_data_json();
}


static void scan_data_json_eddystone_tlm_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);

	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}



    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
    	eddystone_tlm_parse_t eddystone_tlm;
    	//这里肯定可以解析成功
    	if(eddystone_tlm_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&eddystone_tlm))
    	{
    	    json_str_add_num(beacon_str,"tlm_version",eddystone_tlm.tlm_version);
    		json_str_add_num(beacon_str,"batt_vol",eddystone_tlm.batt_vol);

    		float tem = (float)eddystone_tlm.chip_temp/256;
    		sprintf(temp_string,"%1.1f",tem);
    		json_str_add_raw_str(beacon_str,"temperature",temp_string);
    		json_str_add_num(beacon_str,"adv_count",eddystone_tlm.adv_cnt);
    		//sec精度为0.1S
    		uint32_t sys_sec = eddystone_tlm.sec_cnt/10;
    		uint8_t  remain_cnt = eddystone_tlm.sec_cnt%10;
    		uint16_t day = sys_sec/86400;
    		uint8_t hour = sys_sec%86400/3600;
    		uint8_t min =sys_sec%3600/60;
    		uint8_t sec = sys_sec%60;
    		sprintf(temp_string,"%dd%dh%dm%d.%dS",day,hour,min,sec,remain_cnt);
    		json_str_add_str(beacon_str,"runtime",temp_string);
    	}
    }
	json_str_add_data_json();
}




static void scan_data_json_bxp_devinfo_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);

	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}


    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
    	bxp_deviceinfo_parse_t bxp_devinfo;
    	//这里肯定可以解析成功
    	if(bxp_deviceinfo_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&bxp_devinfo))
    	{
    		json_str_add_num(beacon_str,"ranging_data",bxp_devinfo.adv.ranging_data);
    		json_str_add_num(beacon_str,"adv_interval",bxp_devinfo.adv.adv_interval);
    		json_str_add_num(beacon_str,"batt_vol",bxp_devinfo.adv.battery_voltage);
    		json_str_add_num(beacon_str,"passwd_verification",bxp_devinfo.adv.passwd_verify);
    		json_str_add_num(beacon_str,"have_light_sensor",bxp_devinfo.adv.have_light_sensor);
    		json_str_add_num(beacon_str,"light_sensor_status",bxp_devinfo.adv.light_sensor_status);

    		sprintf(temp_string,"V%d.%d.%d",bxp_devinfo.adv.major_ver,bxp_devinfo.adv.minor_ver,bxp_devinfo.adv.patch_ver);
    		json_str_add_str(beacon_str,"firmware_ver",temp_string);
    		if(bxp_devinfo.rsp.have_data_flag)
    			json_str_add_str(beacon_str,"adv_name",bxp_devinfo.rsp.adv_name);
    	}
    }
	json_str_add_data_json();
}


static void scan_data_json_bxp_acc_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);

	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}


    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
    	bxp_acc_parse_t bxp_acc;
    	//这里肯定可以解析成功
    	if(bxp_acc_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&bxp_acc))
    	{
    		json_str_add_num(beacon_str,"ranging_data",bxp_acc.ranging_data);
    		json_str_add_num(beacon_str,"adv_interval",bxp_acc.adv_interval);
    		json_str_add_num(beacon_str,"sampling_rate",bxp_acc.rate);
    		json_str_add_str(beacon_str,"full_scale",bxp_acc.scale_str);
    		json_str_add_num(beacon_str,"motion_threshold",bxp_acc.motion_threshold);
    		json_str_add_num(beacon_str,"x_axis_data",bxp_acc.x_axis);
    		json_str_add_num(beacon_str,"y_axis_data",bxp_acc.y_axis);
    		json_str_add_num(beacon_str,"z_axis_data",bxp_acc.z_axis);
    		json_str_add_num(beacon_str,"batt_vol",bxp_acc.batt_vol);
    	}
    }
	json_str_add_data_json();
}



static void scan_data_json_bxp_th_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);

	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}

    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
        bxp_th_parse_t bxp_th;
        	//这里肯定可以解析成功
        if(bxp_th_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&bxp_th))
        {
        	json_str_add_num(beacon_str,"txpower",bxp_th.tx_power);
            json_str_add_num(beacon_str,"ranging_data",bxp_th.ranging_data);
        	json_str_add_num(beacon_str,"adv_interval",bxp_th.adv_interval);

        	sprintf(temp_string,"%1.1f",(float)bxp_th.temperature/10);
        	json_str_add_raw_str(beacon_str,"temperature",temp_string);
        	sprintf(temp_string,"%1.1f",(float)bxp_th.humidity/10);
        	json_str_add_raw_str(beacon_str,"humidity",temp_string);		
        	json_str_add_num(beacon_str,"batt_vol",bxp_th.batt_vol);
        }
    }
	json_str_add_data_json();
}


static void scan_data_json_bxp_button_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);

    if(REPORT_CONNECTABLE_EN)
        json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}

    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
    	bxp_button_parse_t bxp_button;
    		//这里肯定可以解析成功
    	if(bxp_button_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&bxp_button))
    	{
    		json_str_add_num(beacon_str,"frame_type",bxp_button.adv.frame_type);
    		json_str_add_num(beacon_str,"passwd_verification",bxp_button.adv.passwd_verify);
    		json_str_add_num(beacon_str,"alarm_status",bxp_button.adv.alarm_status);
    		json_str_add_num(beacon_str,"trigger_count",bxp_button.adv.trigger_count);

    		hex_to_string(temp_string,bxp_button.adv.dev_id,bxp_button.adv.dev_id_len);
    		json_str_add_str(beacon_str,"device_id",temp_string);
    		json_str_add_str(beacon_str,"adv_name",bxp_button.adv.adv_name);

    		if(bxp_button.rsp.have_data_flag)
    		{
    			json_str_add_str(beacon_str,"full_scale",bxp_button.rsp.scale_str);
    			json_str_add_num(beacon_str,"motion_threshold",bxp_button.rsp.motion_threshold);
    			json_str_add_num(beacon_str,"x_axis_data",bxp_button.rsp.x_axis);
    			json_str_add_num(beacon_str,"y_axis_data",bxp_button.rsp.y_axis);
    			json_str_add_num(beacon_str,"z_axis_data",bxp_button.rsp.z_axis);

    			sprintf(temp_string,"%1.1f",(float)bxp_button.rsp.temperature/10);
    			json_str_add_raw_str(beacon_str,"temperature",temp_string);
    			
    			json_str_add_num(beacon_str,"ranging_data",bxp_button.rsp.ranging_data);
                if(bxp_button.rsp.batt_vol <= 100)
                {
                    json_str_add_num(beacon_str,"batt_level",bxp_button.rsp.batt_vol);
                }
                else
                {
                    json_str_add_num(beacon_str,"batt_vol",bxp_button.rsp.batt_vol);
                }
    			json_str_add_num(beacon_str,"txpower",bxp_button.rsp.tx_power);
    		}		
           }
    }
	json_str_add_data_json();
}


static void scan_data_json_bxp_tag_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);

    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}

    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
    	bxp_tag_parse_t bxp_tag;
    		//这里肯定可以解析成功
    	if(bxp_tag_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&bxp_tag))
    	{
    		json_str_add_num(beacon_str,"hall_sensor_status",bxp_tag.adv.hall_sensor_status);
    		json_str_add_num(beacon_str,"have_accelerometer_sensor",bxp_tag.adv.have_accelerometer_sensor);
    		json_str_add_num(beacon_str,"accelerometer_check_move",bxp_tag.adv.accelerometer_check_move);
    		json_str_add_num(beacon_str,"have_tempersture_sensor",bxp_tag.adv.have_temperature_sensor);
    		json_str_add_num(beacon_str,"have_humidity_sensor",bxp_tag.adv.have_humidity_sensor);
    		json_str_add_num(beacon_str,"have_flash",bxp_tag.adv.have_flash);
    		json_str_add_num(beacon_str,"hall_trigger_count",bxp_tag.adv.hall_trigger_event_count);
    		json_str_add_num(beacon_str,"motion_trigger_count",bxp_tag.adv.motion_trigger_event_count);
    		if(bxp_tag.adv.have_temperature_sensor)
    		{
    			sprintf(temp_string,"%1.1f",(float)bxp_tag.adv.temperature/10);
    			json_str_add_raw_str(beacon_str,"temperature",temp_string);
    		}
    		if(bxp_tag.adv.have_humidity_sensor)
    		{
    			sprintf(temp_string,"%1.1f",(float)bxp_tag.adv.humidity/10);
    			json_str_add_raw_str(beacon_str,"humidity",temp_string);
    		}
    		json_str_add_num(beacon_str,"x_axis_data",bxp_tag.adv.x_axis);
    		json_str_add_num(beacon_str,"y_axis_data",bxp_tag.adv.y_axis);
    		json_str_add_num(beacon_str,"z_axis_data",bxp_tag.adv.z_axis);
    		json_str_add_num(beacon_str,"batt_vol",bxp_tag.adv.batt_vol);

    		hex_to_string(temp_string,bxp_tag.adv.tag_id,bxp_tag.adv.tag_id_len);
    		json_str_add_str(beacon_str,"tagid",temp_string);

    		if(bxp_tag.rsp.have_data_flag)
    		{
    			json_str_add_str(beacon_str,"adv_name",bxp_tag.rsp.adv_name);
    		}		
       }
	}
	json_str_add_data_json();
}



static void scan_data_json_mk_pir_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);

    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}

    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
    	mk_pir_parse_t mk_pir;
    		//这里肯定可以解析成功
    	if(mk_pir_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&mk_pir))
    	{
    		json_str_add_num(beacon_str,"delay_response_status",mk_pir.adv.delay_response_status);
    		json_str_add_num(beacon_str,"door_status",mk_pir.adv.door_status);
    		json_str_add_num(beacon_str,"sensor_sensitivity",mk_pir.adv.sensor_sensitivity);
    		json_str_add_num(beacon_str,"sensor_detection_status",mk_pir.adv.sensor_detection_status);
    		json_str_add_num(beacon_str,"batt_vol",mk_pir.adv.batt_vol);
    		json_str_add_num(beacon_str,"major",mk_pir.adv.major);
    		json_str_add_num(beacon_str,"minor",mk_pir.adv.minor);
    		json_str_add_num(beacon_str,"rssi_1m",mk_pir.adv.rssi_1m);

    		if(mk_pir.rsp.have_data_flag)
    		{
    			json_str_add_num(beacon_str,"txpower",mk_pir.rsp.tx_power);
    			json_str_add_str(beacon_str,"adv_name",mk_pir.rsp.adv_name);
    		}		
    	}
    }
	json_str_add_data_json();
}

static void scan_data_json_other_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);

    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}


	json_str_add_data_json();
}

static void scan_data_json_mk_tof_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);

    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}

    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
    	mk_tof_parse_t mk_tof;
    		//这里肯定可以解析成功
    	if(mk_tof_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&mk_tof))
    	{
    		mk_tof.adv.beacon_code = mk_htons(mk_tof.adv.beacon_code);
    		hex_to_string(temp_string,(uint8_t*)&mk_tof.adv.beacon_code,2);
    		json_str_add_str(beacon_str,"beacon_code",temp_string);
    		mk_tof.adv.mfg_code = mk_htons(mk_tof.adv.mfg_code);
    		hex_to_string(temp_string,(uint8_t*)&mk_tof.adv.mfg_code,2);
    		json_str_add_str(beacon_str,"mfg_code",temp_string);

    		json_str_add_num(beacon_str,"batt_vol",mk_tof.adv.batt_vol);
    		json_str_add_num(beacon_str,"ranging_distance",mk_tof.adv.ranging_distance);

    		hex_to_string(temp_string,mk_tof.adv.user_data,MK_TOF_USER_DATA_LEN);
    		json_str_add_str(beacon_str,"user_data",temp_string);
    		json_str_add_num(beacon_str,"sub_type",mk_tof.adv.sub_type);

    		if(mk_tof.rsp.have_data_flag)
    		{
    			json_str_add_str(beacon_str,"adv_name",mk_tof.rsp.adv_name);
    		}		
    	}
    }
	json_str_add_data_json();
}

static void scan_data_json_mk_nano_add(scan_beacon_t *ble_data)
{
    char temp_string[65] = {0};

    if(REPORT_TIMESTAMP_EN)
	{
		json_str_add_num(beacon_str,"timestamp",ble_data->timestamp);
		json_str_add_num(beacon_str,"timezone",syscfg.timezone);
	}
    if(REPORT_FRAME_TYPE_EN)
    {
    	json_str_add_num(beacon_str,"type_code",ble_data->type);
    	json_str_add_str(beacon_str,"type",ble_type_msg[ble_data->type]);
    }
	json_str_add_num(beacon_str,"rssi",ble_data->rssi);
    if(REPORT_SCANNUMBER_EN)
    	json_str_add_num(beacon_str,"scan_count",ble_data->scan_count);

    if(REPORT_CONNECTABLE_EN)
	    json_str_add_num(beacon_str,"connectable",ble_data->connectable);
	hex_to_string(temp_string,ble_data->mac,6);
	json_str_add_str(beacon_str,"mac",temp_string);
	if(REPORT_ADV_DATA_EN)
	{
		//原始数据在蓝牙5.0的情况下长度可能会长，这里动态分配处理数据
		char *str = malloc(ble_data->raw_len*2+1);
		if(str==NULL)
			return;
	    hex_to_string(str,ble_data->raw_data,ble_data->raw_len);
		json_str_add_str(beacon_str,"raw_data",str);
		safe_free(str);
	}
    if(syscfg.serv.rptfmt == RPT_JSON_PARSE && REPORT_ADV_DATA_EN)
    {
    	mk_nano_parse_t mk_nano = {0};
    		//这里肯定可以解析成功
    	if(mk_nano_parse(ble_data->raw_data,ble_data->raw_len,ble_data->adv_len,&mk_nano))
    	{
    		hex_to_string(temp_string,(uint8_t*)&mk_nano.mf_id, sizeof(mk_nano.mf_id));
    		json_str_add_str(beacon_str,"mf_id",temp_string);
    		json_str_add_num(beacon_str,"adv_type",mk_nano.adv_type);
    		json_str_add_num(beacon_str,"batt_vol",mk_nano.batt_vol);
            
    		float tem = (float)mk_nano.temperature * 0.01;
    		sprintf(temp_string,"%1.1f",tem);
    		json_str_add_raw_str(beacon_str,"temperature",temp_string);

    		json_str_add_num(beacon_str,"sec_cnt",mk_nano.sec_cnt);
            switch(mk_nano.trigger_status)
        	{
        		case MK_NANO_TRIGGER_STATUS_NO_ALARM:
        			json_str_add_str(beacon_str,"trigger status",MK_NANO_TRIGGER_STATUS_NO_ALARM_STR);
        			break;
        		case MK_NANO_TRIGGER_STATUS_CUTOFF_ALARM:
        			json_str_add_str(beacon_str,"trigger status",MK_NANO_TRIGGER_STATUS_CUTOFF_ALARM_STR);
        			break;
                case MK_NANO_TRIGGER_STATUS_BUTTON_ALARM:
        			json_str_add_str(beacon_str,"trigger status",MK_NANO_TRIGGER_STATUS_BUTTON_ALARM_STR);
        			break;
                case MK_NANO_TRIGGER_STATUS_BUTTON_AND_CUTOFF_ALARM:
        			json_str_add_str(beacon_str,"trigger status",MK_NANO_TRIGGER_STATUS_BUTTON_AND_CUTOFF_ALARM_STR);
        			break;
        		default:
        			break;
        	}
    	}
    	if(strlen(mk_nano.adv_name) >= 0)
    	{
    		json_str_add_str(beacon_str,"adv_name",mk_nano.adv_name);
    	}		
    }
	json_str_add_data_json();
}

uint32_t scan_report_num=0;
void scan_data_json_add(scan_beacon_t *ble_data)
{
	scan_report_num ++;
	switch(ble_data->type)
	{
		case BEACON_TYPE_IBEACON:
			scan_data_json_ibeacon_add(ble_data);
			break;
		case BEACON_TYPE_EDDYSTONE_UID:
			scan_data_json_eddystone_uid_add(ble_data);
			break;
		case BEACON_TYPE_EDDYSTONE_URL:
			scan_data_json_eddystone_url_add(ble_data);
			break;
		case BEACON_TYPE_EDDYSTONE_TLM:
			scan_data_json_eddystone_tlm_add(ble_data);
			break;
		case BEACON_TYPE_BXP_DEVICEINFO:
			scan_data_json_bxp_devinfo_add(ble_data);
			break;
		case BEACON_TYPE_BXP_ACC:
			scan_data_json_bxp_acc_add(ble_data);
			break;
		case BEACON_TYPE_BXP_TH:
			scan_data_json_bxp_th_add(ble_data);
			break;
		case BEACON_TYPE_BXP_BUTTON:
			scan_data_json_bxp_button_add(ble_data);
			break;
		case BEACON_TYPE_BXP_TAG:
			scan_data_json_bxp_tag_add(ble_data);
			break;
		case BEACON_TYPE_MK_PIR:
			scan_data_json_mk_pir_add(ble_data);
			break;
		case BEACON_TYPE_UNKNOWN:
			scan_data_json_other_add(ble_data);
			break;
		case BEACON_TYPE_MK_TOF:
			scan_data_json_mk_tof_add(ble_data);
			break;
        case BEACON_TYPE_MK_NANO:
			scan_data_json_mk_nano_add(ble_data);
			break;
		default:
			break;
	}
}




