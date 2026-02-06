#include <sys/wait.h>
#include "json_msg_deal.h"
#include "system_port.h"


#include "ble_user.h"
#include "json_common.h"
#include "bleserve.h"

extern bleserve_t syscfg;



void json_report_net_status(sys_net_type_t net_type,int rssi )
{
	cJSON *root = NULL;
	cJSON *data = NULL;
    char value[BUF_64] = {0};
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_NET_REPORT))
	{
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		cJSON_AddNumberToObject(data,"timestamp",get_timestamp());
		cJSON_AddNumberToObject(data,"timezone",syscfg.timezone);
		cJSON_AddNumberToObject(data,"net_interface",net_type);
		//以太网时 wifiRSSI没有意义
		if(net_type == NET_TYPE_WIFI)
		{
		    
			cJSON_AddNumberToObject(data,"wifi_rssi",rssi);
		}
        //以太网时 wifiRSSI没有意义
		if(net_type == NET_TYPE_LTE)
		{
		    r_file(LTE_CSQ_PATH, value);
			cJSON_AddStringToObject(data,"lte_csq", value);
		}
	}
	else 
		return;
	json_print_send_scanpub(&root);
}

void json_report_power_loss()
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD + JSON_CMD_POWER_LOSS_REPORT))
	{
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		cJSON_AddNumberToObject(data,"power_loss", 1);
	}
	else 
		return;
	json_print_send_scanpub(&root);
}

//
static json_msg_result_t json_write_restart(cJSON *object)
{	
	json_msg_result_t result = JSON_MSG_SUCCESS;
	int get_value = 0;
	result = cjson_number_legal_judgment(object,"reset",&get_value,0,0);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	safe_system("reboot -d 1", 1);
	return result;
}

static json_msg_result_t json_write_factory_reset(cJSON *object)
{	
	json_msg_result_t result = JSON_MSG_SUCCESS;
	int get_value = 0;
	result = cjson_number_legal_judgment(object,"factory_reset",&get_value,0,0);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	safe_system("sleep 1 && firstboot -y && reboot &", 1);
	return result;
}

static void json_read_dev_info(void)
{
    network_wan_t net = {0};
	sysinfo_t sys = {0};
    cJSON *root = NULL;
    cJSON *data = NULL;
    cJSON *deviceinfo = NULL;
    cJSON *networkinfo = NULL;
    static int *mem_disser = NULL;
    char value[BUF_8] = {0};

    if(mem_disser == NULL)
        mem_disser = new_memint(0x4321);

	if( json_msg_add_head(&root,JSON_READ_CMD+JSON_CMD_DEV_INFO))
	{
	    get_wan(&net);
        get_sysinfo(&sys);
        // data 对象
        cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
        
        // ---------- deviceinfo ----------
        cJSON_AddItemToObject(data, "deviceinfo", deviceinfo = cJSON_CreateObject());
        cJSON_AddStringToObject(deviceinfo, "model", sys.model);
        cJSON_AddStringToObject(deviceinfo, "devicename", sys.ssid);
        cJSON_AddStringToObject(deviceinfo, "macaddr", sys.macaddr);
        cJSON_AddStringToObject(deviceinfo, "macaddr5g", sys.macaddr5g);
        r_file(BLE_MAC_PATH0, value);
        cJSON_AddStringToObject(deviceinfo, "macaddrble1", value);
        r_file(BLE_MAC_PATH1, value);
        cJSON_AddStringToObject(deviceinfo, "macaddrble2", value);
        cJSON_AddStringToObject(deviceinfo, "lteimei", sys.lte_imei);
        cJSON_AddStringToObject(deviceinfo, "hwversion", sys.hwversion);
        cJSON_AddStringToObject(deviceinfo, "sysversion", sys.version);
        r_file(BLE_VERSION_PATH0, value);
        cJSON_AddStringToObject(deviceinfo, "bleversion1", value);
        r_file(BLE_VERSION_PATH1, value);
        cJSON_AddStringToObject(deviceinfo, "bleversion2", value);
        cJSON_AddStringToObject(deviceinfo, "localtime", sys.localtime);
        cJSON_AddStringToObject(deviceinfo, "uptime", sys.uptime);
        cJSON_AddStringToObject(deviceinfo, "cpuinfo", sys.cpuinfo);
        cJSON_AddStringToObject(deviceinfo, "meminfo", sys.meminfo);
        
        // ---------- networkinfo ----------
        cJSON_AddItemToObject(data, "networkinfo", networkinfo = cJSON_CreateObject());
        cJSON_AddStringToObject(networkinfo, "access", strupper(sys.access));
        snprintf(value, sizeof(value), "%d", !get_memint(mem_disser));
        cJSON_AddNumberToObject(networkinfo, "aclink", atoi(value));
        cJSON_AddNumberToObject(networkinfo, "ethlink", atoi(net.wan_eth.link));
        cJSON_AddNumberToObject(networkinfo, "wifilink", atoi(net.wan_wifi.link));
        cJSON_AddNumberToObject(networkinfo, "ltelink", atoi(net.wan_lte.link));
        cJSON_AddStringToObject(networkinfo, "ethip", net.wan_eth.statics.ipaddr);
        cJSON_AddStringToObject(networkinfo, "wifiip", net.wan_wifi.ra[0].statics.ipaddr);
        cJSON_AddStringToObject(networkinfo, "lteip", net.wan_lte.statics.ipaddr);

	}
	else
		return;
	json_print_send_send_rpc(&root);
}
static void json_read_net_wan(void)
{
    network_wan_t net = {0};

    cJSON *root = NULL;
    cJSON *data = NULL;
    cJSON *eth = NULL;
    cJSON *wifi = NULL;
    cJSON *wifi_basic = NULL;
    cJSON *wifi_first_ap = NULL;
    cJSON *wifi_second_ap = NULL;
    cJSON *lte = NULL;
    int ret;

	if( json_msg_add_head(&root,JSON_READ_CMD+JSON_CMD_NET_WAN))
	{
	    if (0 != (ret = get_wan(&net))) {
		    LOG(DLOG_ERR, "get_wan failed.");
        }
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
        
        	    //--------- 顶层 data 字段 ---------
        cJSON_AddStringToObject(data, "check_url", net.check_url);         // 如："9.9.9.9 1.1.1.1 8.8.8.8"

        //--------- eth ----------
        cJSON_AddItemToObject(data, "eth", eth = cJSON_CreateObject());
        cJSON_AddNumberToObject(eth, "enable", !atoi(net.wan_eth.disable));
        cJSON_AddStringToObject(eth, "proto", net.wan_eth.proto);
        cJSON_AddNumberToObject(eth, "priority", atoi(net.wan_eth.metric));
        cJSON_AddStringToObject(eth, "ipaddr", net.wan_eth.statics.ipaddr);
        cJSON_AddStringToObject(eth, "netmask", net.wan_eth.statics.netmask);
        cJSON_AddStringToObject(eth, "gateway", net.wan_eth.statics.gateway);
        cJSON_AddStringToObject(eth, "firdns", net.wan_eth.statics.dns1);
        cJSON_AddStringToObject(eth, "secdns", net.wan_eth.statics.dns2);

        //--------- wifi ----------
        cJSON_AddItemToObject(data, "wifi", wifi = cJSON_CreateObject());
        
        cJSON_AddNumberToObject(wifi, "enable", !atoi(net.wan_wifi.disable));
        cJSON_AddNumberToObject(wifi, "priority", atoi(net.wan_wifi.metric));
        cJSON_AddNumberToObject(wifi, "reconnecttime", atoi(net.wan_wifi.reconnect_intverval));
        cJSON_AddNumberToObject(wifi, "failover", atoi(net.wan_wifi.failover_enable));

        // wifi.first_ap
        cJSON_AddItemToObject(wifi, "first_ap", wifi_first_ap = cJSON_CreateObject());
        
        cJSON_AddStringToObject(wifi_first_ap, "proto", net.wan_wifi.ra[0].proto);
        cJSON_AddStringToObject(wifi_first_ap, "ipaddr", net.wan_wifi.ra[0].statics.ipaddr);
        cJSON_AddStringToObject(wifi_first_ap, "netmask", net.wan_wifi.ra[0].statics.netmask);
        cJSON_AddStringToObject(wifi_first_ap, "gateway", net.wan_wifi.ra[0].statics.gateway);
        cJSON_AddStringToObject(wifi_first_ap, "firdns", net.wan_wifi.ra[0].statics.dns1);
        cJSON_AddStringToObject(wifi_first_ap, "secdns", net.wan_wifi.ra[0].statics.dns2);
        
        cJSON_AddStringToObject(wifi_first_ap, "ssid", net.wan_wifi.ra[0].rpssid);
        cJSON_AddStringToObject(wifi_first_ap, "bssid", net.wan_wifi.ra[0].rpbssid);
        cJSON_AddStringToObject(wifi_first_ap, "encrypt", net.wan_wifi.ra[0].rpencrypt);
        cJSON_AddStringToObject(wifi_first_ap, "password", net.wan_wifi.ra[0].rppassword);
        cJSON_AddStringToObject(wifi_first_ap, "eap_type", net.wan_wifi.ra[0].eap_type);
        cJSON_AddStringToObject(wifi_first_ap, "eap_ca_cert", net.wan_wifi.ra[0].eap_ca_cert);
        cJSON_AddStringToObject(wifi_first_ap, "eap_client_cert", net.wan_wifi.ra[0].eap_client_cert);
        cJSON_AddStringToObject(wifi_first_ap, "eap_priv_key", net.wan_wifi.ra[0].eap_priv_key);
        cJSON_AddStringToObject(wifi_first_ap, "eap_identity", net.wan_wifi.ra[0].eap_identity);
        cJSON_AddStringToObject(wifi_first_ap, "eap_pwd", net.wan_wifi.ra[0].eap_pwd);

        // wifi.second_ap
        cJSON_AddItemToObject(wifi, "second_ap", wifi_second_ap = cJSON_CreateObject());
        
        cJSON_AddStringToObject(wifi_second_ap, "proto", net.wan_wifi.ra[1].proto);
        cJSON_AddStringToObject(wifi_second_ap, "ipaddr", net.wan_wifi.ra[1].statics.ipaddr);
        cJSON_AddStringToObject(wifi_second_ap, "netmask", net.wan_wifi.ra[1].statics.netmask);
        cJSON_AddStringToObject(wifi_second_ap, "gateway", net.wan_wifi.ra[1].statics.gateway);
        cJSON_AddStringToObject(wifi_second_ap, "firdns", net.wan_wifi.ra[1].statics.dns1);
        cJSON_AddStringToObject(wifi_second_ap, "secdns", net.wan_wifi.ra[1].statics.dns2);
        
        cJSON_AddStringToObject(wifi_second_ap, "ssid", net.wan_wifi.ra[1].rpssid);
        cJSON_AddStringToObject(wifi_second_ap, "bssid", net.wan_wifi.ra[1].rpbssid);
        cJSON_AddStringToObject(wifi_second_ap, "encrypt", net.wan_wifi.ra[1].rpencrypt);
        cJSON_AddStringToObject(wifi_second_ap, "password", net.wan_wifi.ra[1].rppassword);
        cJSON_AddStringToObject(wifi_second_ap, "eap_type", net.wan_wifi.ra[1].eap_type);
        cJSON_AddStringToObject(wifi_second_ap, "eap_ca_cert", net.wan_wifi.ra[1].eap_ca_cert);
        cJSON_AddStringToObject(wifi_second_ap, "eap_client_cert", net.wan_wifi.ra[1].eap_client_cert);
        cJSON_AddStringToObject(wifi_second_ap, "eap_priv_key", net.wan_wifi.ra[1].eap_priv_key);
        cJSON_AddStringToObject(wifi_second_ap, "eap_identity", net.wan_wifi.ra[1].eap_identity);
        cJSON_AddStringToObject(wifi_second_ap, "eap_pwd", net.wan_wifi.ra[1].eap_pwd);


        //--------- lte ----------
        cJSON_AddItemToObject(data, "lte", lte = cJSON_CreateObject());
        cJSON_AddNumberToObject(lte, "enable", !atoi(net.wan_lte.disable));
        cJSON_AddNumberToObject(lte, "priority", atoi(net.wan_lte.metric));
        cJSON_AddStringToObject(lte, "apn", net.wan_lte.apn);
        cJSON_AddStringToObject(lte, "uname", net.wan_lte.uname);
        cJSON_AddStringToObject(lte, "pwd", net.wan_lte.pwd);
        cJSON_AddStringToObject(lte, "pin", net.wan_lte.pin);
	}
	else
		return;
	json_print_send_send_rpc(&root);

}

static int json_read_net_wifi_scan(void)
{
    json_msg_result_t result = JSON_MSG_SUCCESS;
	cJSON *root = NULL;
	cJSON *data = NULL;
    site_node_t *p = NULL;	
	site_node_t *head = NULL;
    int i = 0, ret;

    if (0 != (ret = get_site_node(&head, "apcli0"))) {
        LOG(DLOG_ERR, "get_site_node failed!\n");
    }
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_NET_WIFI_SCAN))
	{
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		cJSON *ap_array = cJSON_CreateArray();
		cJSON_AddItemToObject(data, "wifi_scan_array", ap_array);
		for (p = head; p && (i < 128); p = p->next)
		{
			cJSON *ap_object = cJSON_CreateObject();
			cJSON_AddStringToObject(ap_object,"bssid",p->ssid);
			cJSON_AddStringToObject(ap_object,"ssid",p->mac);
			cJSON_AddNumberToObject(ap_object,"signal",p->signal);
            cJSON_AddStringToObject(ap_object,"channel",p->channel);
            cJSON_AddStringToObject(ap_object,"encrypt",p->security);
			cJSON_AddItemToArray(ap_array, ap_object);
		}
	}
	else 
		return;
    free_site_list(&head);
	json_print_send_send_rpc(&root);

}

static json_msg_result_t json_write_net_wan(cJSON *object)
{
    json_msg_result_t result = JSON_MSG_SUCCESS;
    network_wan_t net = {0};
    int ret = 0;
    int get_value;

    /* ------------ check_url ------------ */
    PARSE_JSON_STR(object, "check_url", net.check_url);


    /* ======================================================
     *                      ETH
     * ======================================================*/
    cJSON *eth = cJSON_GetObjectItem(object, "eth");
    if (eth) {
        result = cjson_number_legal_judgment(eth,"enable",&get_value,0,1);
    	if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        snprintf(net.wan_eth.disable, sizeof(net.wan_eth.disable), "%d", !get_value);
        PARSE_JSON_STR(eth, "proto",   net.wan_eth.proto);
        if(strcmp(net.wan_eth.proto, "dhcp") != 0 && strcmp(net.wan_eth.proto, "static") != 0)
        {
            result = JSON_MSG_VALUE_RANGE_ERROR;
            return result;
        }
        result = cjson_int_to_str_strict(eth, "priority", net.wan_eth.metric, sizeof(net.wan_eth.metric), 0 , 2);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        if(safe_strcasecmp(net.wan_eth.proto, "static") == 0)
        {
            PARSE_JSON_STR(eth, "ipaddr",  net.wan_eth.statics.ipaddr);
            PARSE_JSON_STR(eth, "netmask", net.wan_eth.statics.netmask);
            PARSE_JSON_STR(eth, "gateway", net.wan_eth.statics.gateway);
            PARSE_JSON_STR(eth, "firdns",  net.wan_eth.statics.dns1);
            PARSE_JSON_STR(eth, "secdns",  net.wan_eth.statics.dns2);
        }
    }

    /* ======================================================
     *                      WIFI
     * ======================================================*/
    cJSON *wifi = cJSON_GetObjectItem(object, "wifi");
    if (wifi) {

        /* ---------- WIFI BASIC ---------- */
        result = cjson_number_legal_judgment(wifi,"enable",&get_value,0,1);
    	if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        snprintf(net.wan_wifi.disable, sizeof(net.wan_wifi.disable), "%d", !get_value);
        result = cjson_int_to_str_strict(wifi, "priority", net.wan_wifi.metric, sizeof(net.wan_wifi.metric), 0 , 2);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        result = cjson_int_to_str_strict(wifi, "reconnecttime", net.wan_wifi.reconnect_intverval, sizeof(net.wan_wifi.reconnect_intverval), 300, 7200);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }
        result = cjson_int_to_str_strict(wifi, "failover", net.wan_wifi.failover_enable, sizeof(net.wan_wifi.failover_enable), 0 , 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}

        /* ---------- first_ap ---------- */
        cJSON *first = cJSON_GetObjectItem(wifi, "first_ap");
        if (first) {
            wifi_iface *w = &net.wan_wifi.ra[0];
            PARSE_JSON_STR(first, "proto",   w->proto);
            if(strcmp(w->proto, "dhcp") != 0 && strcmp(w->proto, "static") != 0)
            {
                result = JSON_MSG_VALUE_RANGE_ERROR;
                return result;
            }

            if(safe_strcasecmp(w->proto, "static") == 0)
            {
                
                PARSE_JSON_STR(first, "ipaddr",  w->statics.ipaddr);
                PARSE_JSON_STR(first, "netmask", w->statics.netmask);
                PARSE_JSON_STR(first, "gateway", w->statics.gateway);
                PARSE_JSON_STR(first, "firdns",  w->statics.dns1);
                PARSE_JSON_STR(first, "secdns",  w->statics.dns2);
            }

            PARSE_JSON_STR(first, "ssid",    w->rpssid);
            PARSE_JSON_STR(first, "bssid",   w->rpbssid);
            PARSE_JSON_STR(first, "encrypt", w->rpencrypt);
            PARSE_JSON_STR(first, "password",w->rppassword);
            PARSE_JSON_STR(first, "eap_type",w->eap_type);
            PARSE_JSON_STR(first, "cert_url",w->certurl);

            PARSE_JSON_STR(first, "eap_ca_cert",     w->eap_ca_cert);
            PARSE_JSON_STR(first, "eap_client_cert", w->eap_client_cert);
            PARSE_JSON_STR(first, "eap_priv_key",    w->eap_priv_key);
            PARSE_JSON_STR(first, "eap_identity",    w->eap_identity);
            PARSE_JSON_STR(first, "eap_pwd",         w->eap_pwd);
        }

        /* ---------- second_ap ---------- */
        cJSON *second = cJSON_GetObjectItem(wifi, "second_ap");
        if (second) {
            wifi_iface *w = &net.wan_wifi.ra[1];

            PARSE_JSON_STR(second, "proto",   w->proto);
            if(strcmp(w->proto, "dhcp") != 0 && strcmp(w->proto, "static") != 0)
            {
                result = JSON_MSG_VALUE_RANGE_ERROR;
                return result;
            }

            if(safe_strcasecmp(w->proto, "static") == 0)
            {
                
                PARSE_JSON_STR(second, "ipaddr",  w->statics.ipaddr);
                PARSE_JSON_STR(second, "netmask", w->statics.netmask);
                PARSE_JSON_STR(second, "gateway", w->statics.gateway);
                PARSE_JSON_STR(second, "firdns",  w->statics.dns1);
                PARSE_JSON_STR(second, "secdns",  w->statics.dns2);
            }

            PARSE_JSON_STR(second, "ssid", w->rpssid);
            PARSE_JSON_STR(second, "bssid", w->rpbssid);
            PARSE_JSON_STR(second, "encrypt", w->rpencrypt);
            PARSE_JSON_STR(second, "password", w->rppassword);
            PARSE_JSON_STR(second, "eap_type", w->eap_type);
            PARSE_JSON_STR(second, "cert_url", w->certurl);

            PARSE_JSON_STR(second, "eap_ca_cert",     w->eap_ca_cert);
            PARSE_JSON_STR(second, "eap_client_cert", w->eap_client_cert);
            PARSE_JSON_STR(second, "eap_priv_key",    w->eap_priv_key);
            PARSE_JSON_STR(second, "eap_identity",    w->eap_identity);
            PARSE_JSON_STR(second, "eap_pwd",         w->eap_pwd);
        }
    }

    /* ======================================================
     *                      LTE
     * ======================================================*/
    cJSON *lte = cJSON_GetObjectItem(object, "lte");
    if (lte) {
        result = cjson_number_legal_judgment(lte,"enable",&get_value,0,1);
    	if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        snprintf(net.wan_lte.disable, sizeof(net.wan_lte.disable), "%d", !get_value);
        result = cjson_int_to_str_strict(lte, "priority", net.wan_lte.metric, sizeof(net.wan_lte.metric), 0 , 2);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        PARSE_JSON_STR(lte, "apn",     net.wan_lte.apn);
        PARSE_JSON_STR(lte, "uname",   net.wan_lte.uname);
        PARSE_JSON_STR(lte, "pwd",     net.wan_lte.pwd);
        result = cjson_string_legal_judgment(lte, "pin", net.wan_lte.pin, 0, 8);
    	if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
    }
    if (0 != (ret = set_wan(&net))) {
        LOG(DLOG_ERR, "set_wan failed!\n");
        result = UNKNOWN_ERROR;
        return result;
    }
    delay_network_restart();
    safe_system("/usr/sbin/backconf-verify.sh &", 1);
    return result;
}


static void json_read_net_lan(void)
{

    cJSON *root = NULL;
    cJSON *data = NULL;
    int ret;
    wifi_iface ra = {0};
	network_lan_t net = {0};

	if( json_msg_add_head(&root,JSON_READ_CMD+JSON_CMD_NET_LAN))
	{
	    if (0 != (ret = get_wifi(&ra))) {
		    LOG(DLOG_ERR, "get_wifi failed.");
        }
        
    	if (0 != (ret = get_lan(&net))) {
            LOG(DLOG_ERR, "get_lan failed!\n");
        }
        
        cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());

        cJSON_AddNumberToObject(data, "enable", ra.enable);
        cJSON_AddStringToObject(data,"ssid", ra.ssid);
        cJSON_AddNumberToObject(data,"hidessid", ra.hidessid);
        cJSON_AddStringToObject(data,"password", ra.password);
        cJSON_AddStringToObject(data,"ipaddr", net.lan.statics.ipaddr);
        cJSON_AddStringToObject(data,"netmask", net.lan.statics.netmask);
        cJSON_AddNumberToObject(data,"dhcpserver",    net.dhcps.enable);
	}
	else
		return;
	json_print_send_send_rpc(&root);

}



static json_msg_result_t json_wirte_net_lan(cJSON *object)
{
    json_msg_result_t result = JSON_MSG_SUCCESS;
    wifi_iface ra = {0};
	network_lan_t net = {0};
    int ret = 0;

	result = cjson_number_legal_judgment(object,"enable",&ra.enable,0,1);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    result = cjson_string_legal_judgment(object, "ssid", ra.ssid, 1, 32);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    PARSE_JSON_STR(object, "password", ra.password);
    if(strlen(ra.password) > 0)
        safe_strcpy(ra.encrypt, "psk-mixed+tkip+ccmp");
    else
        safe_strcpy(ra.encrypt, "none");
	result = cjson_number_legal_judgment(object,"hidessid",&ra.hidessid,0,1);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    result = cjson_string_legal_judgment(object, "ipaddr", net.lan.statics.ipaddr, 7, 15);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    result = cjson_string_legal_judgment(object, "netmask", net.lan.statics.netmask, 7, 15);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	result = cjson_number_legal_judgment(object,"dhcpserver",&net.dhcps.enable,0,1);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	if (0 != (ret = set_lan_wifi(&net, &ra))) {
        LOG(DLOG_ERR, "set_lan_wifi failed!\n");
		result = UNKNOWN_ERROR;
        return result;
    }
    delay_network_restart();
    return result;
}


static void json_read_ble_service(void)
{
    cJSON *root = NULL;
    cJSON *data = NULL;
    cJSON *mqtt;
    cJSON *http;
    int ret;
	service_t sv = {0};

	if( json_msg_add_head(&root,JSON_READ_CMD+JSON_CMD_BLE_SERVICE))
	{
        if (0 != (ret = get_service(&sv))) {
            LOG(DLOG_ERR, "get_service failed!\n");
        }
        
        cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
        cJSON_AddStringToObject(data, "accessmode", strupper(sv.accessmode));
         // mqtt
         
        cJSON_AddItemToObject(data, "mqtt", mqtt = cJSON_CreateObject());
        cJSON_AddStringToObject(mqtt, "mqttproto", sv.mqtt.proto);
        cJSON_AddStringToObject(mqtt, "mqtturl", sv.mqtt.inter_host);
        cJSON_AddNumberToObject(mqtt, "mqttport", atoi(sv.mqtt.inter_port));
        cJSON_AddStringToObject(mqtt, "clientid", sv.mqtt.clientid);
        cJSON_AddNumberToObject(mqtt, "cleansession", atoi(sv.mqtt.clean_session));
        cJSON_AddNumberToObject(mqtt, "keepalive", atoi(sv.mqtt.keepalive));
        cJSON_AddStringToObject(mqtt, "mqttusername", sv.mqtt.username);
        cJSON_AddStringToObject(mqtt, "mqttpassword", sv.mqtt.password);
        cJSON_AddStringToObject(mqtt, "scanpubtopic", sv.mqtt.scanpubtopic);
        cJSON_AddNumberToObject(mqtt, "scanpubqos", atoi(sv.mqtt.scanpubqos));
        cJSON_AddStringToObject(mqtt, "rpcPubTop", sv.mqtt.rpcPubTop);
        cJSON_AddStringToObject(mqtt, "rpcSubTop", sv.mqtt.rpcSubTop);
        cJSON_AddStringToObject(mqtt, "communPubTop", sv.mqtt.communPubTop);
        cJSON_AddStringToObject(mqtt, "communSubTop", sv.mqtt.communSubTop);
        cJSON_AddNumberToObject(mqtt, "rpcQos", atoi(sv.mqtt.rpcQos));
        cJSON_AddStringToObject(mqtt, "certtype", strupper(sv.mqtt.certtype));
        cJSON_AddStringToObject(mqtt, "sca", sv.mqtt.sca);
        cJSON_AddStringToObject(mqtt, "ca", sv.mqtt.ca);
        cJSON_AddStringToObject(mqtt, "cert", sv.mqtt.cert);
        cJSON_AddStringToObject(mqtt, "key", sv.mqtt.key);
        cJSON_AddNumberToObject(mqtt, "lastwillset", sv.mqtt.lastwillset);
        cJSON_AddNumberToObject(mqtt, "lastwillqos", atoi(sv.mqtt.lastwillqos));
        cJSON_AddStringToObject(mqtt, "lastwillTop", sv.mqtt.lastwillTop);
        cJSON_AddStringToObject(mqtt, "lastwillpayload", sv.mqtt.lastwillpayload);

        // http
        cJSON_AddItemToObject(data, "http", http = cJSON_CreateObject());
        cJSON_AddStringToObject(http, "httpproto", sv.http.proto);
        cJSON_AddStringToObject(http, "httpusername", sv.http.username);
        cJSON_AddStringToObject(http, "httppassword", sv.http.password);
        cJSON_AddStringToObject(http, "httpurl", sv.http.url);
        cJSON_AddStringToObject(http, "certtype", strupper(sv.http.certtype));
        cJSON_AddStringToObject(http, "sca", sv.http.sca);

	}
	else
		return;
	json_print_send_send_rpc(&root);

}

static json_msg_result_t json_write_ble_service(cJSON *object)
{
    json_msg_result_t result = JSON_MSG_SUCCESS;
    service_t service = {0};
    int ret = 0;

    /* ======================================================
     *                   accessmode
     * ======================================================*/
    PARSE_JSON_STR(object, "accessmode", service.accessmode);


    /* ======================================================
     *                      MQTT
     * ======================================================*/
    cJSON *mqtt = cJSON_GetObjectItem(object, "mqtt");
    if (mqtt) {

        PARSE_JSON_STR(mqtt, "mqttproto",      service.mqtt.proto);
        PARSE_JSON_STR(mqtt, "mqtturl",        service.mqtt.inter_host);
        result = cjson_int_to_str_strict(mqtt, "mqttport", service.mqtt.inter_port, sizeof(service.mqtt.inter_port), 0 , 65535);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        PARSE_JSON_STR(mqtt, "clientid",       service.mqtt.clientid);
        result = cjson_int_to_str_strict(mqtt, "cleansession", service.mqtt.clean_session, sizeof(service.mqtt.clean_session), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        result = cjson_int_to_str_strict(mqtt, "keepalive", service.mqtt.keepalive, sizeof(service.mqtt.keepalive), 10, 120);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}

        PARSE_JSON_STR(mqtt, "mqttusername",   service.mqtt.username);
        PARSE_JSON_STR(mqtt, "mqttpassword",   service.mqtt.password);

        /* ---- MQTT Topics ---- */
        PARSE_JSON_STR(mqtt, "scanpubtopic",   service.mqtt.scanpubtopic);
        result = cjson_int_to_str_strict(mqtt, "scanpubqos", service.mqtt.scanpubqos, sizeof(service.mqtt.scanpubqos), 0, 2);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        PARSE_JSON_STR(mqtt, "rpcPubTop",      service.mqtt.rpcPubTop);
        PARSE_JSON_STR(mqtt, "rpcSubTop",      service.mqtt.rpcSubTop);
        PARSE_JSON_STR(mqtt, "communPubTop",   service.mqtt.communPubTop);
        PARSE_JSON_STR(mqtt, "communSubTop",   service.mqtt.communSubTop);
        result = cjson_int_to_str_strict(mqtt, "rpcQos", service.mqtt.rpcQos, sizeof(service.mqtt.rpcQos), 0, 2);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}

        /* ---- Cert/Key ---- */
        PARSE_JSON_STR(mqtt, "certtype",       service.mqtt.certtype);
        PARSE_JSON_STR(mqtt, "certurl",        service.mqtt.certurl);
        PARSE_JSON_STR(mqtt, "sca",            service.mqtt.sca);
        PARSE_JSON_STR(mqtt, "ca",             service.mqtt.ca);
        PARSE_JSON_STR(mqtt, "key",            service.mqtt.key);
        PARSE_JSON_STR(mqtt, "cert",           service.mqtt.cert);

        /* ---- Last Will ---- */
        result = cjson_number_legal_judgment(mqtt,"lastwillset",&service.mqtt.lastwillset,0,1);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }

        result = cjson_int_to_str_strict(mqtt, "lastwillqos", service.mqtt.lastwillqos, sizeof(service.mqtt.lastwillqos), 0, 2);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        PARSE_JSON_STR(mqtt, "lastwillTop",        service.mqtt.lastwillTop);
        PARSE_JSON_STR(mqtt, "lastwillpayload",    service.mqtt.lastwillpayload);
    }


    /* ======================================================
     *                      HTTP
     * ======================================================*/
    cJSON *http = cJSON_GetObjectItem(object, "http");
    if (http) {

        PARSE_JSON_STR(http, "httpproto",     service.http.proto);
        PARSE_JSON_STR(http, "httpusername",  service.http.username);
        PARSE_JSON_STR(http, "httppassword",  service.http.password);

        PARSE_JSON_STR(http, "httpurl",       service.http.url);
        PARSE_JSON_STR(http, "certtype",      service.http.certtype);
        PARSE_JSON_STR(http, "certurl",       service.http.certurl);
        PARSE_JSON_STR(http, "sca",           service.http.sca);
    }

    /* ======================================================
     *                      保存配置
     * ======================================================*/
    if (0 != (ret = set_service(&service, true))) {
        LOG(DLOG_ERR, "set_service failed!\n");
        result = UNKNOWN_ERROR;
        return result;
    }

    safe_system("(sleep 1; /etc/init.d/bleserve restart) &", 1);
    safe_system("/usr/sbin/backconf-verify.sh &", 1);
    
    return result;
}

static void json_read_ble_scan_upload(void)
{
    cJSON *root = NULL;
    cJSON *data = NULL;
    int ret;
	ble_t ble = {0};

	if( json_msg_add_head(&root,JSON_READ_CMD+JSON_CMD_BLE_SCAN_UPLOAD))
	{
        if (0 != (ret = get_ble(&ble))) {
            LOG(DLOG_ERR, "get_ble failed!\n");
        }
        
        cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
        cJSON_AddNumberToObject(data, "upintv", atoi(ble.upintv));
        cJSON_AddStringToObject(data, "upformat", ble.upformat);
        cJSON_AddNumberToObject(data,"maxdata", atoi(ble.maxdata));
        cJSON_AddNumberToObject(data,"Uptime", atoi(ble.Uptime));
        cJSON_AddNumberToObject(data,"Uptype", atoi(ble.Uptype));
        cJSON_AddNumberToObject(data,"Upconnectable", atoi(ble.Upconnectable));
        cJSON_AddNumberToObject(data,"Upadvdata", atoi(ble.Upadvdata));
        cJSON_AddNumberToObject(data,"Upscancount", atoi(ble.Upscancount));
        cJSON_AddNumberToObject(data,"offlinestore", atoi(ble.usbstore));
        cJSON_AddNumberToObject(data,"onlineintv", atoi(ble.onlineintv));
        cJSON_AddNumberToObject(data,"phytype", atoi(ble.phytype));
        cJSON_AddNumberToObject(data,"activescan", atoi(ble.activescan));

	}
	else
		return;
	json_print_send_send_rpc(&root);

}

static json_msg_result_t json_write_ble_scan_upload(cJSON *object)
{
    json_msg_result_t result = JSON_MSG_SUCCESS;
    ble_t ble = {0};
    int tmp_int;
    int ret = 0;

    result = cjson_int_to_str_strict(object, "upintv", ble.upintv, sizeof(ble.upintv), 0, 86400);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    PARSE_JSON_STR(object, "upformat",      ble.upformat);
    if(safe_strcmp(ble.upformat, "json_parse") && safe_strcmp(ble.upformat, "json_raw") 
        && safe_strcmp(ble.upformat, "hex"))
    {
        result = JSON_MSG_VALUE_RANGE_ERROR;
		return result;
	}
    result = cjson_int_to_str_strict(object, "maxdata", ble.maxdata, sizeof(ble.maxdata), 64, 512);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    result = cjson_int_to_str_strict(object, "Uptime", ble.Uptime, sizeof(ble.Uptime), 0, 1);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    result = cjson_int_to_str_strict(object, "Uptype", ble.Uptype, sizeof(ble.Uptype), 0, 1);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    result = cjson_int_to_str_strict(object, "Upconnectable", ble.Upconnectable, sizeof(ble.Upconnectable), 0, 1);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    result = cjson_int_to_str_strict(object, "Upadvdata", ble.Upadvdata, sizeof(ble.Upadvdata), 0, 1);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

    result = cjson_int_to_str_strict(object, "Upscancount", ble.Upscancount, sizeof(ble.Upscancount), 0, 1);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    result = cjson_int_to_str_strict(object, "offlinestore", ble.usbstore, sizeof(ble.usbstore), 0, 1);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	result = cjson_number_legal_judgment(object,"onlineintv",&tmp_int,0,86400);
    if (!(tmp_int == 0 || (tmp_int >= 30 && tmp_int <= 86400))) 
    {
        result = JSON_MSG_VALUE_RANGE_ERROR;
		return result;
	}
    snprintf(ble.onlineintv, sizeof(ble.onlineintv), "%d", tmp_int);

    result = cjson_int_to_str_strict(object, "phytype", ble.phytype, sizeof(ble.phytype), 0, 3);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    result = cjson_int_to_str_strict(object, "activescan", ble.activescan, sizeof(ble.activescan), 0, 1);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}


    /* ======================================================
     *                      保存配置
     * ======================================================*/
    if (0 != (ret = set_ble(&ble))) {
        LOG(DLOG_ERR, "set_ble failed!\n");
        result = UNKNOWN_ERROR;
        return result;
    }

    safe_system("sleep 1 && /etc/init.d/bleserve restart && /etc/init.d/ble2 restart &", 1);
    
    return result;
}

static void json_read_ble_filter(void)
{
    cJSON *root = NULL;
    cJSON *data = NULL;
    ble_filter_t flt = {0};
    int ret;

    if (json_msg_add_head(&root, JSON_READ_CMD + JSON_CMD_BLE_FILTER))
    {
        /* 从你的配置读取 ble filter 参数 */
        if (0 != (ret = get_ble_filter(&flt))) {
            LOG(DLOG_ERR, "get_ble_filter failed!\n");
        }

        cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());

        /* ========== 顶层 filter 字段 ========== */
        cJSON_AddNumberToObject(data, "fltrssi", atoi(flt.fltrssi));
        cJSON_AddStringToObject(data, "fltmac", flt.fltmac);
        cJSON_AddStringToObject(data, "fltname", flt.fltname);
        cJSON_AddStringToObject(data, "fltrule", flt.fltrule);
        cJSON_AddStringToObject(data, "fltdup", flt.fltdup);


        /* ========== ibeacon ========== */
        cJSON *ibeacon = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "ibeacon", ibeacon);
        cJSON_AddNumberToObject(ibeacon, "enable", atoi(flt.ibeacon.enable));
        cJSON_AddStringToObject(ibeacon, "uuid", flt.ibeacon.uuid);
        cJSON_AddNumberToObject(ibeacon, "min_major", atoi(flt.ibeacon.min_major));
        cJSON_AddNumberToObject(ibeacon, "max_major", atoi(flt.ibeacon.max_major));
        cJSON_AddNumberToObject(ibeacon, "min_minor", atoi(flt.ibeacon.min_minor));
        cJSON_AddNumberToObject(ibeacon, "max_minor", atoi(flt.ibeacon.max_minor));

        /* ========== Eddystone_UID ========== */
        cJSON *uid = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "eddystone_uid", uid);
        cJSON_AddNumberToObject(uid, "enable", atoi(flt.eddystone_uid.enable));
        cJSON_AddStringToObject(uid, "namespace", flt.eddystone_uid.namesp);
        cJSON_AddStringToObject(uid, "instance", flt.eddystone_uid.instance);

        /* ========== Eddystone_TLM ========== */
        cJSON *tlm = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "eddystone_tlm", tlm);
        cJSON_AddNumberToObject(tlm, "enable", atoi(flt.eddystone_tlm.enable));
        cJSON_AddNumberToObject(tlm, "version", atoi(flt.eddystone_tlm.version));

        /* ========== Eddystone_URL ========== */
        cJSON *url = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "eddystone_url", url);
        cJSON_AddNumberToObject(url, "enable", atoi(flt.eddystone_url.enable));
        cJSON_AddStringToObject(url, "url", flt.eddystone_url.url);

        /* ========== BXP Button ========== */
        cJSON *btn = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "bxp_button", btn);
        cJSON_AddNumberToObject(btn, "enable", atoi(flt.bxp_button.enable));
        cJSON_AddNumberToObject(btn, "single_press", atoi(flt.bxp_button.single_press));
        cJSON_AddNumberToObject(btn, "double_press", atoi(flt.bxp_button.double_press));
        cJSON_AddNumberToObject(btn, "long_press", atoi(flt.bxp_button.long_press));
        cJSON_AddNumberToObject(btn, "abnormal_inactivity", atoi(flt.bxp_button.abnormal_inactivity));

        /* ========== BXP Tag ========== */
        cJSON *tag = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "bxp_tag", tag);
        cJSON_AddNumberToObject(tag, "enable", atoi(flt.bxp_tag.enable));
        cJSON_AddStringToObject(tag, "tag_id", flt.bxp_tag.id);

        /* ========== BXP ACC ========== */
        cJSON *acc = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "bxp_acc", acc);
        cJSON_AddNumberToObject(acc, "enable", atoi(flt.bxp_acc.enable));

        /* ========== BXP TH ========== */
        cJSON *th = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "bxp_th", th);
        cJSON_AddNumberToObject(th, "enable", atoi(flt.bxp_th.enable));

        /* ========== BXP Device Info ========== */
        cJSON *dev = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "bxp_devinfo", dev);
        cJSON_AddNumberToObject(dev, "enable", atoi(flt.bxp_deviceinfo.enable));

        /* ========== mk_pir ========== */
        cJSON *pir = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "pir", pir);
        cJSON_AddNumberToObject(pir, "enable", atoi(flt.mk_pir.enable));
        cJSON_AddNumberToObject(pir, "delay_response_status", atoi(flt.mk_pir.delay_response_status));
        cJSON_AddNumberToObject(pir, "door_status", atoi(flt.mk_pir.door_status));
        cJSON_AddNumberToObject(pir, "sensor_sensitivity", atoi(flt.mk_pir.sensor_sensitivity));
        cJSON_AddNumberToObject(pir, "sensor_detection_status", atoi(flt.mk_pir.sensor_detection_status));
        cJSON_AddNumberToObject(pir, "min_major", atoi(flt.mk_pir.min_major));
        cJSON_AddNumberToObject(pir, "max_major", atoi(flt.mk_pir.max_major));
        cJSON_AddNumberToObject(pir, "min_minor", atoi(flt.mk_pir.min_minor));
        cJSON_AddNumberToObject(pir, "max_minor", atoi(flt.mk_pir.max_minor));

        /* ========== mk_tof ========== */
        cJSON *tof = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "mk_tof", tof);
        cJSON_AddNumberToObject(tof, "enable", atoi(flt.mk_tof.enable));
        cJSON_AddStringToObject(tof, "mfg_code", flt.mk_tof.mfg_code);

        /* ========== mk_nano ========== */
        cJSON *nano = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "nano_beacon_info", nano);
        cJSON_AddNumberToObject(nano, "enable", atoi(flt.mk_nano.enable));
        cJSON_AddStringToObject(nano, "mfg_code", flt.mk_nano.mf_id);
        cJSON_AddNumberToObject(nano, "adv_type", atoi(flt.mk_nano.adv_type));

        /* ========== unknown ========== */
        cJSON *unknown = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "other", unknown);
        cJSON_AddNumberToObject(unknown, "enable", atoi(flt.unknown.enable));
        cJSON_AddStringToObject(unknown, "raw", flt.unknown.raw);
    }
    else
        return;

    json_print_send_send_rpc(&root);
}

static json_msg_result_t json_write_ble_filter(cJSON *object)
{
    json_msg_result_t result = JSON_MSG_SUCCESS;
    int ret = 0;
    ble_filter_t flt;
    memset(&flt, 0, sizeof(ble_filter_t));

    /* ------------ 顶层字段 fltrssi fltmac fltname fltrule fltdup ------------ */
    //PARSE_JSON_STR(object, "fltrssi", flt.fltrssi);
    result = cjson_int_to_str_strict(object, "fltrssi", flt.fltrssi, sizeof(flt.fltrssi), -127, 0);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    PARSE_JSON_STR(object, "fltmac", flt.fltmac);
    PARSE_JSON_STR(object, "fltname", flt.fltname);
    PARSE_JSON_STR(object, "fltrule", flt.fltrule);
    PARSE_JSON_STR(object, "fltdup", flt.fltdup);


    /* ------------------------------ ibeacon ------------------------------ */
    cJSON *ibeacon = cJSON_GetObjectItem(object, "ibeacon");
    if (ibeacon) {
        result = cjson_int_to_str_strict(ibeacon, "enable", flt.ibeacon.enable, sizeof(flt.ibeacon.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        PARSE_JSON_STR(ibeacon, "uuid", flt.ibeacon.uuid);
        result = cjson_int_to_str_strict(ibeacon, "min_major", flt.ibeacon.min_major, sizeof(flt.ibeacon.min_major), 0, 65535);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        result = cjson_int_to_str_strict(ibeacon, "max_major", flt.ibeacon.max_major, sizeof(flt.ibeacon.max_major), 0, 65535);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        result = cjson_int_to_str_strict(ibeacon, "min_minor", flt.ibeacon.min_minor, sizeof(flt.ibeacon.min_minor), 0, 65535);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        result = cjson_int_to_str_strict(ibeacon, "max_minor", flt.ibeacon.max_minor, sizeof(flt.ibeacon.max_minor), 0, 65535);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
    }


    /* -------------------------- Eddystone_UID --------------------------- */
    cJSON *uid = cJSON_GetObjectItem(object, "eddystone_uid");
    if (uid) {
        result = cjson_int_to_str_strict(uid, "enable", flt.eddystone_uid.enable, sizeof(flt.eddystone_uid.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}

        PARSE_JSON_STR(uid, "namespace", flt.eddystone_uid.namesp);
        PARSE_JSON_STR(uid, "instance", flt.eddystone_uid.instance);
    }


    /* -------------------------- Eddystone_URL --------------------------- */
    cJSON *url = cJSON_GetObjectItem(object, "eddystone_url");
    if (url) {
        result = cjson_int_to_str_strict(url, "enable", flt.eddystone_url.enable, sizeof(flt.eddystone_url.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}

        PARSE_JSON_STR(url, "url", flt.eddystone_url.url);
    }


    /* -------------------------- Eddystone_TLM --------------------------- */
    cJSON *tlm = cJSON_GetObjectItem(object, "eddystone_tlm");
    if (tlm) {
        result = cjson_int_to_str_strict(tlm, "enable", flt.eddystone_tlm.enable, sizeof(flt.eddystone_tlm.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        result = cjson_int_to_str_strict(tlm, "version", flt.eddystone_tlm.version, sizeof(flt.eddystone_tlm.version), 0, 2);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
    }


    /* ------------------------------ bxp_button ------------------------------ */
    cJSON *btn = cJSON_GetObjectItem(object, "bxp_button");
    if (btn) {
        result = cjson_int_to_str_strict(btn, "enable", flt.bxp_button.enable, sizeof(flt.bxp_button.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        result = cjson_int_to_str_strict(btn, "single_press", flt.bxp_button.single_press, sizeof(flt.bxp_button.single_press), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        result = cjson_int_to_str_strict(btn, "double_press", flt.bxp_button.double_press, sizeof(flt.bxp_button.double_press), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        result = cjson_int_to_str_strict(btn, "long_press", flt.bxp_button.long_press, sizeof(flt.bxp_button.long_press), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        result = cjson_int_to_str_strict(btn, "abnormal_inactivity", flt.bxp_button.abnormal_inactivity, sizeof(flt.bxp_button.abnormal_inactivity), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
    }


    /* ------------------------------ bxp_tag ------------------------------ */
    cJSON *btag = cJSON_GetObjectItem(object, "bxp_tag");
    if (btag) {
        result = cjson_int_to_str_strict(btag, "enable", flt.bxp_tag.enable, sizeof(flt.bxp_tag.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
    	{
    		return result;
    	}
        PARSE_JSON_STR(btag, "tag_id", flt.bxp_tag.id);
    }


    /* ------------------------------ bxp_acc ------------------------------ */
    cJSON *acc = cJSON_GetObjectItem(object, "bxp_acc");
    if (acc) {
        result = cjson_int_to_str_strict(acc, "enable", flt.bxp_acc.enable, sizeof(flt.bxp_acc.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }

    }


    /* ------------------------------ bxp_th ------------------------------ */
    cJSON *bth = cJSON_GetObjectItem(object, "bxp_th");
    if (bth) {
        result = cjson_int_to_str_strict(bth, "enable", flt.bxp_th.enable, sizeof(flt.bxp_th.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }
    }


    /* ------------------------------ bxp_deviceinfo ------------------------------ */
    cJSON *bdi = cJSON_GetObjectItem(object, "bxp_devinfo");
    if (bdi) {
        result = cjson_int_to_str_strict(bdi, "enable", flt.bxp_deviceinfo.enable, sizeof(flt.bxp_deviceinfo.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }
    }


    /* ------------------------------ mk_pir ------------------------------ */
    cJSON *pir = cJSON_GetObjectItem(object, "pir");
    if (pir) {
        result = cjson_int_to_str_strict(pir, "enable", flt.mk_pir.enable, sizeof(flt.mk_pir.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }
        result = cjson_int_to_str_strict(pir, "delay_response_status", flt.mk_pir.delay_response_status, sizeof(flt.mk_pir.delay_response_status), 0, 3);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }
        result = cjson_int_to_str_strict(pir, "door_status", flt.mk_pir.door_status, sizeof(flt.mk_pir.door_status), 0, 2);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }
        result = cjson_int_to_str_strict(pir, "sensor_sensitivity", flt.mk_pir.sensor_sensitivity, sizeof(flt.mk_pir.sensor_sensitivity), 0, 3);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }
        result = cjson_int_to_str_strict(pir, "sensor_detection_status", flt.mk_pir.sensor_detection_status, sizeof(flt.mk_pir.sensor_detection_status), 0, 2);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }
        result = cjson_int_to_str_strict(pir, "min_major", flt.mk_pir.min_major, sizeof(flt.mk_pir.min_major), 0, 65535);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }
        result = cjson_int_to_str_strict(pir, "max_major", flt.mk_pir.max_major, sizeof(flt.mk_pir.max_major), 0, 65535);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }
        result = cjson_int_to_str_strict(pir, "min_minor", flt.mk_pir.min_minor, sizeof(flt.mk_pir.min_minor), 0, 65535);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }
        result = cjson_int_to_str_strict(pir, "max_minor", flt.mk_pir.max_minor, sizeof(flt.mk_pir.max_minor), 0, 65535);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }

    }


    /* ------------------------------ mk_tof ------------------------------ */
    cJSON *tof = cJSON_GetObjectItem(object, "mk_tof");
    if (tof) {
        result = cjson_int_to_str_strict(tof, "enable", flt.mk_tof.enable, sizeof(flt.mk_tof.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }

        PARSE_JSON_STR(tof, "mfg_code", flt.mk_tof.mfg_code);
    }


    /* ------------------------------ mk_nano ------------------------------ */
    cJSON *nano = cJSON_GetObjectItem(object, "nano_beacon_info");
    if (nano) {
        result = cjson_int_to_str_strict(nano, "enable", flt.mk_nano.enable, sizeof(flt.mk_nano.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }

        PARSE_JSON_STR(nano, "mfg_code", flt.mk_nano.mf_id);
        result = cjson_int_to_str_strict(nano, "adv_type", flt.mk_nano.adv_type, sizeof(flt.mk_nano.adv_type), 0, 2);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }

    }

    /* ------------------------------ unknown ------------------------------ */
    cJSON *unknown = cJSON_GetObjectItem(object, "other");
    if (unknown) {
        result = cjson_int_to_str_strict(unknown, "enable", flt.unknown.enable, sizeof(flt.unknown.enable), 0, 1);
        if(result!=JSON_MSG_SUCCESS)
        {
            return result;
        }

        PARSE_JSON_STR(unknown, "raw", flt.unknown.raw);
    }


    /* ------------------------------ 写入系统 ------------------------------ */
    ret = set_ble_filter(&flt);
    if (ret != 0) {
        LOG(DLOG_ERR, "set_ble_filter failed!");
        return UNKNOWN_ERROR;
    }

    return JSON_MSG_SUCCESS;
}


static void json_read_ble_adv(void)
{
    cJSON *root = NULL;
    cJSON *data = NULL;
    int ret;
    ble_adv_t adv = {0};

    /* 创建 JSON 消息头 */
    if (json_msg_add_head(&root, JSON_READ_CMD + JSON_CMD_BLE_ADV))
    {
        /* 获取 BLE 广播配置 */
        if (0 != (ret = get_ble_adv(&adv))) {
            LOG(DLOG_ERR, "get_ble_adv failed!");
        }

        /* 创建 data 对象 */
        cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());

        /* 添加字段到 data */
        cJSON_AddNumberToObject(data, "enable", atoi(adv.enable));
        cJSON_AddStringToObject(data, "uuid", adv.uuid);
        cJSON_AddNumberToObject(data, "minor", atoi(adv.minor));
        cJSON_AddNumberToObject(data, "major", atoi(adv.major));
        cJSON_AddNumberToObject(data, "rssi@1m", atoi(adv.rssi));
        cJSON_AddNumberToObject(data, "adv_interval", atoi(adv.adv_interval));
        cJSON_AddNumberToObject(data, "tx_power", atoi(adv.tx_power_seq));
    }
    else
    {
        return;
    }

    /* 发送 JSON 到远程 */
    json_print_send_send_rpc(&root);
}


static json_msg_result_t json_write_ble_adv(cJSON *object)
{
    json_msg_result_t result = JSON_MSG_SUCCESS;
    int ret = 0;
    ble_adv_t adv;
    memset(&adv, 0, sizeof(ble_adv_t));

    /* ------------------------------ 顶层字段 ------------------------------ */
    result = cjson_int_to_str_strict(object, "enable", adv.enable, sizeof(adv.enable), 0, 1);
    if(result!=JSON_MSG_SUCCESS)
    {
        return result;
    }
    result = cjson_string_legal_judgment(object, "uuid", adv.uuid, 32, 32);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    result = cjson_int_to_str_strict(object, "minor", adv.minor, sizeof(adv.minor), 0, 65535);
    if(result!=JSON_MSG_SUCCESS)
    {
        return result;
    }
    result = cjson_int_to_str_strict(object, "major", adv.major, sizeof(adv.major), 0, 65535);
    if(result!=JSON_MSG_SUCCESS)
    {
        return result;
    }
    result = cjson_int_to_str_strict(object, "rssi@1m", adv.rssi, sizeof(adv.rssi), -100, 0);
    if(result!=JSON_MSG_SUCCESS)
    {
        return result;
    }
    result = cjson_int_to_str_strict(object, "adv_interval", adv.adv_interval, sizeof(adv.adv_interval), 1, 100);
    if(result!=JSON_MSG_SUCCESS)
    {
        return result;
    }

    result = cjson_int_to_str_strict(object, "tx_power", adv.tx_power_seq, sizeof(adv.tx_power_seq), 0, 15);
    if(result!=JSON_MSG_SUCCESS)
    {
        return result;
    }

    /* ------------------------------ 写入系统 ------------------------------ */
    ret = set_ble_adv(&adv);
    if (ret != 0) {
        LOG(DLOG_ERR, "set_ble_adv failed!");
        return UNKNOWN_ERROR;
    }

    return JSON_MSG_SUCCESS;
}

static void json_read_ntp(void)
{
    cJSON *root = NULL;
    cJSON *data = NULL;
    int ret;
    ntpinfo_t ntp;

    if(json_msg_add_head(&root, JSON_READ_CMD+JSON_CMD_NTP)) {
        if (0 != (ret = get_ntp(&ntp))) {
            LOG(DLOG_ERR, "get_ntp failed!");
        }

        cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());

        //cJSON_AddStringToObject(data, "localtime", ntp.date);
        cJSON_AddStringToObject(data, "timezone", ntp.zonename);
        cJSON_AddNumberToObject(data, "ntpenable", atoi(ntp.enable));

        // ntpserver 数组
        cJSON *array = cJSON_CreateArray();
        char *p = strtok(ntp.server, " ");
        while(p != NULL) {
            cJSON_AddItemToArray(array, cJSON_CreateString(p));
            p = strtok(NULL, " ");
        }
        cJSON_AddItemToObject(data, "ntpserver", array);
    }
    else
        return;

    json_print_send_send_rpc(&root);
}
static json_msg_result_t json_write_ntp(cJSON *object)
{
    json_msg_result_t result = JSON_MSG_SUCCESS;
    int ret = 0;
    ntpinfo_t ntp = {0};

    /* ------------------------------ 顶层字段 ------------------------------ */
    result = cjson_int_to_str_strict(object, "ntpenable", ntp.enable, sizeof(ntp.enable), 0, 1);
    if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    result = cjson_string_legal_judgment(object, "timezone", ntp.zonename, 1, 64);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    if(NULL == get_timezone(ntp.zonename))
	{
	    result = JSON_MSG_VALUE_RANGE_ERROR;
		return result;
	}

    // 解析 ntpserver 数组为逗号分隔字符串
    cJSON *servers = cJSON_GetObjectItem(object, "ntpserver");
    if(cJSON_GetArraySize(servers) == 0)
	{
	    result = JSON_MSG_VALUE_RANGE_ERROR;
		return result;
	}

    if (servers && cJSON_IsArray(servers)) {
        char tmp[1024] = {0};
        int first = 1;
        cJSON *item = NULL;
        cJSON_ArrayForEach(item, servers) {
            if (cJSON_IsString(item)) {
                if(strlen(item->valuestring) > 64)
                {
                    result = JSON_MSG_VALUE_RANGE_ERROR;
		            return result;
                }
                if (!first) {
                    strncat(tmp, " ", sizeof(tmp) - strlen(tmp) - 1);
                }

                strncat(tmp, item->valuestring, sizeof(tmp) - strlen(tmp) - 1);
                first = 0;
            }
        }
        safe_strcpy(ntp.server, tmp);
    }


    /* ------------------------------ 写入系统 ------------------------------ */
    ret = set_ntp(&ntp);
    if (ret != 0) {
        LOG(DLOG_ERR, "set_ntp_config failed!");
        return UNKNOWN_ERROR;
    }

    // 可选：重启 NTP      和 ble 进程
    safe_system("(sleep 1;/etc/init.d/sysntpd restart;/etc/init.d/bleserve restart) &", 1);

    return JSON_MSG_SUCCESS;
}

static void json_read_led(void)
{
    cJSON *root = NULL;
    cJSON *data = NULL;
    led_t led = {0};

    // 假设你有个函数 get_led_config() 可以读取 LED 配置
    if (0 != get_led(&led)) {
        LOG(DLOG_ERR, "get_led failed!");
        return;
    }

    // 构建 JSON 消息头
    if (!json_msg_add_head(&root, JSON_READ_CMD + JSON_CMD_LED)) {
        return;
    }

    // 创建 data 对象
    cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());

    // 添加 LED 状态
    cJSON_AddNumberToObject(data, "ble", led.ble);
    cJSON_AddNumberToObject(data, "wifi", led.wifi);
    cJSON_AddNumberToObject(data, "lte", led.lte);
    cJSON_AddNumberToObject(data, "sys", led.sys);

    // 发送 JSON
    json_print_send_send_rpc(&root);
}

static json_msg_result_t json_write_led(cJSON *object)
{
    json_msg_result_t result = JSON_MSG_SUCCESS;
    led_t led = {0};
    int ret = 0;

    // 解析 JSON 中的 LED 状态
    result = cjson_number_legal_judgment(object, "ble", &led.ble, 0, 1);
    if (result != JSON_MSG_SUCCESS) {
        return result;
    }

    result = cjson_number_legal_judgment(object, "wifi", &led.wifi, 0, 1);
    if (result != JSON_MSG_SUCCESS) {
        return result;
    }

    result = cjson_number_legal_judgment(object, "lte", &led.lte, 0, 1);
    if (result != JSON_MSG_SUCCESS) {
        return result;
    }

    result = cjson_number_legal_judgment(object, "sys", &led.sys, 0, 1);
    if (result != JSON_MSG_SUCCESS) {
        return result;
    }

    // 写入系统 LED 配置
    ret = set_led(&led);
    if (ret != 0) {
        LOG(DLOG_ERR, "set_led failed!");
        return UNKNOWN_ERROR;
    }

    return JSON_MSG_SUCCESS;
}



static json_msg_result_t json_write_ncp_ota(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
    
	char firmware_url[BUF_256 +1];
    
	result = cjson_string_legal_judgment(object,"firmware_url",firmware_url,1,BUF_256);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    json_msg_write_resp(JSON_CMD_NCP_OTA + JSON_WRITE_CMD, result);
    if (0 != wget(firmware_url, HFS_PATH, BLE_FW_PATH, 15)) {
        result = JSON_MSG_DOWNLOAD_ERROR;
        return result;
    }
    syscfg.running_flag = 0;
    sleep_ms(20);
    pthread_join(syscfg.tid_uart_rcv, NULL);
    pthread_join(syscfg.tid_ble_deal, NULL);
    safe_close(syscfg.lwbt.uart_fd);
    
    
    if (1 != run_bletools("0", "upgrade")) {
        LOG(DLOG_ERR, "ble0 ota failed");
        safe_system("reboot -d 1", 1);
        result = JSON_MSG_UPGRADE_PROCESS_ERROR;
        return result;
    }
    safe_system("/etc/init.d/ble2 stop", 1);
    if (1 != run_bletools("1", "upgrade")) {
        LOG(DLOG_ERR, "ble1 ota failed");
        safe_system("reboot -d 1", 1);
        result = JSON_MSG_UPGRADE_PROCESS_ERROR;
        return result;
    }
    json_report_ota_or_cert_result(JSON_CMD_NCP_OTA_RESULT, JSON_MSG_SUCCESS);
    safe_system("reboot -d 1", 1);
    return result;
}


void json_report_ota_or_cert_result(uint16_t msgid,json_msg_result_t result_code)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD + msgid))
	{
        cJSON_AddNumberToObject(root,"result_code",result_code);
    
        result_code = (result_code>=UNKNOWN_ERROR)?UNKNOWN_ERROR:result_code;
        cJSON_AddStringToObject(root,"result_msg",get_error_code_string(result_code));
	}
	else
		return;
	json_print_send_send_rpc(&root);
}


static json_msg_result_t json_write_ota(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;

    int ret = 0;
	char url[BUF_256 +1];
    int savecfg = 0;
	char cmd_buf[BUF_256] = {0};
	char *firmware = NULL;
	int cmd_res = 0;
    
    #define HFS_UPGRADE_FILE_NAME "/tmp/hfs_uploadArchiveFile"	
    #define HUPGRADE_FILE_NAME "hfs_uploadArchiveFile"
    
	result = cjson_string_legal_judgment(object,"firmware_url",url,1,BUF_256);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	result = cjson_number_legal_judgment(object,"savecfg",&savecfg,0,1);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
    if(str_yes_null(url))
	{
		LOG(DLOG_ERR, "sysupgrade msg: url is NULL!");
        result = JSON_MSG_VALUE_RANGE_ERROR;
		return result;
	}
    json_msg_write_resp(JSON_CMD_OTA+JSON_WRITE_CMD,result);
	remove(HFS_UPGRADE_FILE_NAME);
	if (0 != wget(url, "/tmp", HUPGRADE_FILE_NAME, 30)) {
		result = JSON_MSG_DOWNLOAD_ERROR;
		return result;
	}
    firmware = HFS_UPGRADE_FILE_NAME;
    snprintf(cmd_buf, sizeof(cmd_buf), "/sbin/sysupgrade -T %s", firmware);

    ret = safe_system_value(cmd_buf, &cmd_res, 1);
    if (ret || cmd_res) {
        LOG(DLOG_ERR, "cmd error:%s", cmd_buf);
        result = JSON_MSG_FILE_CHECK_ERROR;
	    return result;
    }
    memset(cmd_buf, 0, sizeof(cmd_buf));
    if (savecfg)
        snprintf(cmd_buf, sizeof(cmd_buf), "sleep 1 && /sbin/sysupgrade %s &", firmware);
    else 
        snprintf(cmd_buf, sizeof(cmd_buf), "sleep 1 && /sbin/sysupgrade -n %s &", firmware);

    ret = safe_system_value(cmd_buf, &cmd_res, 1);
    if (ret || cmd_res) {
        LOG(DLOG_ERR, "cmd error:%s", cmd_buf);
        result = JSON_MSG_UPGRADE_PROCESS_ERROR;
	    return result;
    }
    json_report_ota_or_cert_result(JSON_CMD_OTA_RESULT, JSON_MSG_SUCCESS);

	return result;
}


static json_msg_result_t json_write_restore(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
    char *config = NULL;
	char url[BUF_256 +1];
    char cmd_buf[BUF_256] = {0};
    int ret = 0;
    int cmd_res = 0;

#define HFS_CONFIG_FILE_NAME "/tmp/hfs_restoreBackupFile"
#define HCONFIG_FILE_NAME "hfs_restoreBackupFile"
	result = cjson_string_legal_judgment(object,"url",url,1,BUF_256);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

    if(str_yes_null(url))
	{
		LOG(DLOG_ERR, "json_write_backup msg: url is NULL!");
        result = JSON_MSG_DATA_LEN_ERROR;
		return result;
	}
	remove(HFS_CONFIG_FILE_NAME);
	if (0 != wget(url, "/tmp", HCONFIG_FILE_NAME, 3)) {
		result = JSON_MSG_DOWNLOAD_ERROR;
		return result;
	}

	config = HFS_CONFIG_FILE_NAME;
	if (is_valid_config(config)) {
		LOG(DLOG_ERR, "invalid file:%s", url);
		result = JSON_MSG_FILE_CHECK_ERROR;
		return result;
	}	

	snprintf(cmd_buf, sizeof(cmd_buf), "sysupgrade -r %s", config);
	ret = safe_system_value(cmd_buf, &cmd_res, 1);	
	if (ret || cmd_res) {
		LOG(DLOG_ERR, "cmd error:%s", cmd_buf);
		result = JSON_MSG_UPGRADE_PROCESS_ERROR;
		return result;
	}
    safe_system("reboot -d 1", 1);
    return result;
}

static void json_read_allcfg(void)
{
    cJSON *root = NULL;
    cJSON *data = NULL;
    network_wan_t net_wan = {0};
    wifi_iface ra = {0};
	network_lan_t net_lan = {0};
    service_t sv = {0};
	ble_t ble = {0};
    ble_filter_t flt = {0};
    ble_adv_t adv = {0};
    ntpinfo_t ntp = {0};
    led_t led = {0};

	if( json_msg_add_head(&root,JSON_READ_CMD+JSON_CMD_ALLCFG))
	{

		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
        
        cJSON *wan = NULL;
        cJSON *eth = NULL;
        cJSON *wifi = NULL;
        cJSON *wifi_basic = NULL;
        cJSON *wifi_first_ap = NULL;
        cJSON *wifi_second_ap = NULL;
        cJSON *lte = NULL;
        if (0 != get_wan(&net_wan)) {
		    LOG(DLOG_ERR, "get_wan failed.");
        }
		cJSON_AddItemToObject(data, "network_wan", wan = cJSON_CreateObject());
        	    //--------- 顶层 data 字段 ---------
        cJSON_AddStringToObject(wan, "check_url", net_wan.check_url);         // 如："9.9.9.9 1.1.1.1 8.8.8.8"

        //--------- eth ----------
        cJSON_AddItemToObject(wan, "eth", eth = cJSON_CreateObject());
        cJSON_AddNumberToObject(eth, "enable", !atoi(net_wan.wan_eth.disable));
        cJSON_AddStringToObject(eth, "proto", net_wan.wan_eth.proto);
        cJSON_AddNumberToObject(eth, "priority", atoi(net_wan.wan_eth.metric));
        cJSON_AddStringToObject(eth, "ipaddr", net_wan.wan_eth.statics.ipaddr);
        cJSON_AddStringToObject(eth, "netmask", net_wan.wan_eth.statics.netmask);
        cJSON_AddStringToObject(eth, "gateway", net_wan.wan_eth.statics.gateway);
        cJSON_AddStringToObject(eth, "firdns", net_wan.wan_eth.statics.dns1);
        cJSON_AddStringToObject(eth, "secdns", net_wan.wan_eth.statics.dns2);

        //--------- wifi ----------
        cJSON_AddItemToObject(wan, "wifi", wifi = cJSON_CreateObject());
        
        cJSON_AddNumberToObject(wifi, "enable", !atoi(net_wan.wan_wifi.disable));
        cJSON_AddNumberToObject(wifi, "priority", atoi(net_wan.wan_wifi.metric));
        cJSON_AddNumberToObject(wifi, "reconnecttime", atoi(net_wan.wan_wifi.reconnect_intverval));
        cJSON_AddNumberToObject(wifi, "failover", atoi(net_wan.wan_wifi.failover_enable));

        // wifi.first_ap
        cJSON_AddItemToObject(wifi, "first_ap", wifi_first_ap = cJSON_CreateObject());
        
        cJSON_AddStringToObject(wifi_first_ap, "proto", net_wan.wan_wifi.ra[0].proto);
        cJSON_AddStringToObject(wifi_first_ap, "ipaddr", net_wan.wan_wifi.ra[0].statics.ipaddr);
        cJSON_AddStringToObject(wifi_first_ap, "netmask", net_wan.wan_wifi.ra[0].statics.netmask);
        cJSON_AddStringToObject(wifi_first_ap, "gateway", net_wan.wan_wifi.ra[0].statics.gateway);
        cJSON_AddStringToObject(wifi_first_ap, "firdns", net_wan.wan_wifi.ra[0].statics.dns1);
        cJSON_AddStringToObject(wifi_first_ap, "secdns", net_wan.wan_wifi.ra[0].statics.dns2);
        
        cJSON_AddStringToObject(wifi_first_ap, "ssid", net_wan.wan_wifi.ra[0].rpssid);
        cJSON_AddStringToObject(wifi_first_ap, "bssid", net_wan.wan_wifi.ra[0].rpbssid);
        cJSON_AddStringToObject(wifi_first_ap, "encrypt", net_wan.wan_wifi.ra[0].rpencrypt);
        cJSON_AddStringToObject(wifi_first_ap, "password", net_wan.wan_wifi.ra[0].rppassword);
        cJSON_AddStringToObject(wifi_first_ap, "eap_type", net_wan.wan_wifi.ra[0].eap_type);
        cJSON_AddStringToObject(wifi_first_ap, "eap_ca_cert", net_wan.wan_wifi.ra[0].eap_ca_cert);
        cJSON_AddStringToObject(wifi_first_ap, "eap_client_cert", net_wan.wan_wifi.ra[0].eap_client_cert);
        cJSON_AddStringToObject(wifi_first_ap, "eap_priv_key", net_wan.wan_wifi.ra[0].eap_priv_key);
        cJSON_AddStringToObject(wifi_first_ap, "eap_identity", net_wan.wan_wifi.ra[0].eap_identity);
        cJSON_AddStringToObject(wifi_first_ap, "eap_pwd", net_wan.wan_wifi.ra[0].eap_pwd);

        // wifi.second_ap
        cJSON_AddItemToObject(wifi, "second_ap", wifi_second_ap = cJSON_CreateObject());
        
        cJSON_AddStringToObject(wifi_second_ap, "proto", net_wan.wan_wifi.ra[1].proto);
        cJSON_AddStringToObject(wifi_second_ap, "ipaddr", net_wan.wan_wifi.ra[1].statics.ipaddr);
        cJSON_AddStringToObject(wifi_second_ap, "netmask", net_wan.wan_wifi.ra[1].statics.netmask);
        cJSON_AddStringToObject(wifi_second_ap, "gateway", net_wan.wan_wifi.ra[1].statics.gateway);
        cJSON_AddStringToObject(wifi_second_ap, "firdns", net_wan.wan_wifi.ra[1].statics.dns1);
        cJSON_AddStringToObject(wifi_second_ap, "secdns", net_wan.wan_wifi.ra[1].statics.dns2);
        
        cJSON_AddStringToObject(wifi_second_ap, "ssid", net_wan.wan_wifi.ra[1].rpssid);
        cJSON_AddStringToObject(wifi_second_ap, "bssid", net_wan.wan_wifi.ra[1].rpbssid);
        cJSON_AddStringToObject(wifi_second_ap, "encrypt", net_wan.wan_wifi.ra[1].rpencrypt);
        cJSON_AddStringToObject(wifi_second_ap, "password", net_wan.wan_wifi.ra[1].rppassword);
        cJSON_AddStringToObject(wifi_second_ap, "eap_type", net_wan.wan_wifi.ra[1].eap_type);
        cJSON_AddStringToObject(wifi_second_ap, "eap_ca_cert", net_wan.wan_wifi.ra[1].eap_ca_cert);
        cJSON_AddStringToObject(wifi_second_ap, "eap_client_cert", net_wan.wan_wifi.ra[1].eap_client_cert);
        cJSON_AddStringToObject(wifi_second_ap, "eap_priv_key", net_wan.wan_wifi.ra[1].eap_priv_key);
        cJSON_AddStringToObject(wifi_second_ap, "eap_identity", net_wan.wan_wifi.ra[1].eap_identity);
        cJSON_AddStringToObject(wifi_second_ap, "eap_pwd", net_wan.wan_wifi.ra[1].eap_pwd);

        //--------- lte ----------
        cJSON_AddItemToObject(wan, "lte", lte = cJSON_CreateObject());
        cJSON_AddNumberToObject(lte, "enable", !atoi(net_wan.wan_lte.disable));
        cJSON_AddNumberToObject(lte, "priority", atoi(net_wan.wan_lte.metric));
        cJSON_AddStringToObject(lte, "apn", net_wan.wan_lte.apn);
        cJSON_AddStringToObject(lte, "uname", net_wan.wan_lte.uname);
        cJSON_AddStringToObject(lte, "pwd", net_wan.wan_lte.pwd);
        cJSON_AddNumberToObject(lte, "pin", atoi(net_wan.wan_lte.pin));

        if (0 != get_wifi(&ra)) {
            LOG(DLOG_ERR, "get_wifi failed.");
        }
        
        if (0 != get_lan(&net_lan)) {
            LOG(DLOG_ERR, "get_lan failed!\n");
        }
        cJSON *lan = NULL;
        cJSON_AddItemToObject(data, "network_lan", lan = cJSON_CreateObject());
        
        cJSON_AddNumberToObject(lan, "enable", ra.enable);
        cJSON_AddStringToObject(lan, "ssid", ra.ssid);
        cJSON_AddNumberToObject(lan, "hidessid", ra.hidessid);
        cJSON_AddStringToObject(lan, "password", ra.password);
        cJSON_AddStringToObject(lan, "ipaddr", net_lan.lan.statics.ipaddr);
        cJSON_AddStringToObject(lan, "netmask", net_lan.lan.statics.netmask);
        cJSON_AddNumberToObject(lan, "dhcpserver",    net_lan.dhcps.enable);

        cJSON *serveraccess = NULL;
        cJSON *mqtt;
        cJSON *http;
        if (0 != get_service(&sv)) {
            LOG(DLOG_ERR, "get_service failed!\n");
        }
        
        cJSON_AddItemToObject(data, "ble_serveraccess", serveraccess = cJSON_CreateObject());
        cJSON_AddStringToObject(serveraccess, "accessmode", strupper(sv.accessmode));
         // mqtt
         
        cJSON_AddItemToObject(serveraccess, "mqtt", mqtt = cJSON_CreateObject());
        cJSON_AddStringToObject(mqtt, "mqttproto", sv.mqtt.proto);
        cJSON_AddStringToObject(mqtt, "mqtturl", sv.mqtt.inter_host);
        cJSON_AddNumberToObject(mqtt, "mqttport", atoi(sv.mqtt.inter_port));
        cJSON_AddStringToObject(mqtt, "clientid", sv.mqtt.clientid);
        cJSON_AddNumberToObject(mqtt, "cleansession", atoi(sv.mqtt.clean_session));
        cJSON_AddNumberToObject(mqtt, "keepalive", atoi(sv.mqtt.keepalive));
        cJSON_AddStringToObject(mqtt, "mqttusername", sv.mqtt.username);
        cJSON_AddStringToObject(mqtt, "mqttpassword", sv.mqtt.password);
        cJSON_AddStringToObject(mqtt, "scanpubtopic", sv.mqtt.scanpubtopic);
        cJSON_AddNumberToObject(mqtt, "scanpubqos", atoi(sv.mqtt.scanpubqos));
        cJSON_AddStringToObject(mqtt, "rpcPubTop", sv.mqtt.rpcPubTop);
        cJSON_AddStringToObject(mqtt, "rpcSubTop", sv.mqtt.rpcSubTop);
        cJSON_AddStringToObject(mqtt, "communPubTop", sv.mqtt.communPubTop);
        cJSON_AddStringToObject(mqtt, "communSubTop", sv.mqtt.communSubTop);
        cJSON_AddNumberToObject(mqtt, "rpcQos", atoi(sv.mqtt.rpcQos));
        cJSON_AddStringToObject(mqtt, "certtype", strupper(sv.mqtt.certtype));
        cJSON_AddStringToObject(mqtt, "sca", sv.mqtt.sca);
        cJSON_AddStringToObject(mqtt, "ca", sv.mqtt.ca);
        cJSON_AddStringToObject(mqtt, "cert", sv.mqtt.cert);
        cJSON_AddStringToObject(mqtt, "key", sv.mqtt.key);
        cJSON_AddNumberToObject(mqtt, "lastwillset", sv.mqtt.lastwillset);
        cJSON_AddNumberToObject(mqtt, "lastwillqos", atoi(sv.mqtt.lastwillqos));
        cJSON_AddStringToObject(mqtt, "lastwillTop", sv.mqtt.lastwillTop);
        cJSON_AddStringToObject(mqtt, "lastwillpayload", sv.mqtt.lastwillpayload);
        
        // http
        cJSON_AddItemToObject(serveraccess, "http", http = cJSON_CreateObject());
        cJSON_AddStringToObject(http, "httpproto", sv.http.proto);
        cJSON_AddStringToObject(http, "httpusername", sv.http.username);
        cJSON_AddStringToObject(http, "httppassword", sv.http.password);
        cJSON_AddStringToObject(http, "httpurl", sv.http.url);
        cJSON_AddStringToObject(http, "certtype", strupper(sv.http.certtype));
        cJSON_AddStringToObject(http, "sca", sv.http.sca);

        cJSON *ble_scan_and_upload = NULL;
        if (0 != get_ble(&ble)) {
            LOG(DLOG_ERR, "get_ble failed!\n");
        }
        
        cJSON_AddItemToObject(data, "ble_scan_and_upload", ble_scan_and_upload = cJSON_CreateObject());
        cJSON_AddNumberToObject(ble_scan_and_upload, "upintv", atoi(ble.upintv));
        cJSON_AddStringToObject(ble_scan_and_upload, "upformat", ble.upformat);
        cJSON_AddNumberToObject(ble_scan_and_upload,"maxdata", atoi(ble.maxdata));
        cJSON_AddNumberToObject(ble_scan_and_upload,"Uptime", atoi(ble.Uptime));
        cJSON_AddNumberToObject(ble_scan_and_upload,"Uptype", atoi(ble.Uptype));
        cJSON_AddNumberToObject(ble_scan_and_upload,"Upconnectable", atoi(ble.Upconnectable));
        cJSON_AddNumberToObject(ble_scan_and_upload,"Upadvdata", atoi(ble.Upadvdata));
        cJSON_AddNumberToObject(ble_scan_and_upload,"Upscancount", atoi(ble.Upscancount));
        cJSON_AddNumberToObject(ble_scan_and_upload,"offlinestore", atoi(ble.usbstore));
        cJSON_AddNumberToObject(ble_scan_and_upload,"onlineintv", atoi(ble.onlineintv));
        cJSON_AddNumberToObject(ble_scan_and_upload,"phytype", atoi(ble.phytype));
        cJSON_AddNumberToObject(ble_scan_and_upload,"activescan", atoi(ble.activescan));

        cJSON *ble_filter = NULL;
        if (0 != get_ble_filter(&flt)) {
            LOG(DLOG_ERR, "get_ble_filter failed!\n");
        }
        
        cJSON_AddItemToObject(data, "ble_filter", ble_filter = cJSON_CreateObject());
        
        /* ========== 顶层 filter 字段 ========== */
        cJSON_AddStringToObject(ble_filter, "fltrssi", flt.fltrssi);
        cJSON_AddStringToObject(ble_filter, "fltmac", flt.fltmac);
        cJSON_AddStringToObject(ble_filter, "fltname", flt.fltname);
        cJSON_AddStringToObject(ble_filter, "fltrule", flt.fltrule);
        cJSON_AddStringToObject(ble_filter, "fltdup", flt.fltdup);
        
        
        /* ========== ibeacon ========== */
        cJSON *ibeacon = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "ibeacon", ibeacon);
        cJSON_AddNumberToObject(ibeacon, "enable", atoi(flt.ibeacon.enable));
        cJSON_AddStringToObject(ibeacon, "uuid", flt.ibeacon.uuid);
        cJSON_AddNumberToObject(ibeacon, "min_major", atoi(flt.ibeacon.min_major));
        cJSON_AddNumberToObject(ibeacon, "max_major", atoi(flt.ibeacon.max_major));
        cJSON_AddNumberToObject(ibeacon, "min_minor", atoi(flt.ibeacon.min_minor));
        cJSON_AddNumberToObject(ibeacon, "max_minor", atoi(flt.ibeacon.max_minor));
        
        /* ========== Eddystone_UID ========== */
        cJSON *uid = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "eddystone_uid", uid);
        cJSON_AddNumberToObject(uid, "enable", atoi(flt.eddystone_uid.enable));
        cJSON_AddStringToObject(uid, "namespace", flt.eddystone_uid.namesp);
        cJSON_AddStringToObject(uid, "instance", flt.eddystone_uid.instance);
        
        /* ========== Eddystone_TLM ========== */
        cJSON *tlm = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "eddystone_tlm", tlm);
        cJSON_AddNumberToObject(tlm, "enable", atoi(flt.eddystone_tlm.enable));
        cJSON_AddNumberToObject(tlm, "version", atoi(flt.eddystone_tlm.version));
        
        /* ========== Eddystone_URL ========== */
        cJSON *url = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "eddystone_url", url);
        cJSON_AddNumberToObject(url, "enable", atoi(flt.eddystone_url.enable));
        cJSON_AddStringToObject(url, "url", flt.eddystone_url.url);
        
        /* ========== BXP Button ========== */
        cJSON *btn = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "bxp_button", btn);
        cJSON_AddNumberToObject(btn, "enable", atoi(flt.bxp_button.enable));
        cJSON_AddNumberToObject(btn, "single_press", atoi(flt.bxp_button.single_press));
        cJSON_AddNumberToObject(btn, "double_press", atoi(flt.bxp_button.double_press));
        cJSON_AddNumberToObject(btn, "long_press", atoi(flt.bxp_button.long_press));
        cJSON_AddNumberToObject(btn, "abnormal_inactivity", atoi(flt.bxp_button.abnormal_inactivity));
        
        /* ========== BXP Tag ========== */
        cJSON *tag = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "bxp_tag", tag);
        cJSON_AddNumberToObject(tag, "enable", atoi(flt.bxp_tag.enable));
        cJSON_AddStringToObject(tag, "tag_id", flt.bxp_tag.id);
        
        /* ========== BXP ACC ========== */
        cJSON *acc = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "bxp_acc", acc);
        cJSON_AddNumberToObject(acc, "enable", atoi(flt.bxp_acc.enable));
        
        /* ========== BXP TH ========== */
        cJSON *th = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "bxp_th", th);
        cJSON_AddNumberToObject(th, "enable", atoi(flt.bxp_th.enable));
        
        /* ========== BXP Device Info ========== */
        cJSON *dev = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "bxp_devinfo", dev);
        cJSON_AddNumberToObject(dev, "enable", atoi(flt.bxp_deviceinfo.enable));
        
        /* ========== mk_pir ========== */
        cJSON *pir = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "pir", pir);
        cJSON_AddNumberToObject(pir, "enable", atoi(flt.mk_pir.enable));
        cJSON_AddNumberToObject(pir, "delay_response_status", atoi(flt.mk_pir.delay_response_status));
        cJSON_AddNumberToObject(pir, "door_status", atoi(flt.mk_pir.door_status));
        cJSON_AddNumberToObject(pir, "sensor_sensitivity", atoi(flt.mk_pir.sensor_sensitivity));
        cJSON_AddNumberToObject(pir, "sensor_detection_status", atoi(flt.mk_pir.sensor_detection_status));
        cJSON_AddNumberToObject(pir, "min_major", atoi(flt.mk_pir.min_major));
        cJSON_AddNumberToObject(pir, "max_major", atoi(flt.mk_pir.max_major));
        cJSON_AddNumberToObject(pir, "min_minor", atoi(flt.mk_pir.min_minor));
        cJSON_AddNumberToObject(pir, "max_minor", atoi(flt.mk_pir.max_minor));
        
        /* ========== mk_tof ========== */
        cJSON *tof = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "mk_tof", tof);
        cJSON_AddNumberToObject(tof, "enable", atoi(flt.mk_tof.enable));
        cJSON_AddStringToObject(tof, "mfg_code", flt.mk_tof.mfg_code);
        
        /* ========== mk_nano ========== */
        cJSON *nano = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "nano_beacon_info", nano);
        cJSON_AddNumberToObject(nano, "enable", atoi(flt.mk_nano.enable));
        cJSON_AddStringToObject(nano, "mfg_code", flt.mk_nano.mf_id);
        cJSON_AddNumberToObject(nano, "adv_type", atoi(flt.mk_nano.adv_type));
        
        /* ========== unknown ========== */
        cJSON *other = cJSON_CreateObject();
        cJSON_AddItemToObject(ble_filter, "other", other);
        cJSON_AddNumberToObject(other, "enable", atoi(flt.unknown.enable));
        cJSON_AddStringToObject(other, "raw", flt.unknown.raw);

        /* 获取 BLE 广播配置 */
        if (0 != get_ble_adv(&adv)) {
            LOG(DLOG_ERR, "get_ble_adv failed!");
        }
        cJSON *ble_adv = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "ble_adv", ble_adv);

        /* 添加字段到 data */
        cJSON_AddNumberToObject(ble_adv, "enable", atoi(adv.enable));
        cJSON_AddStringToObject(ble_adv, "uuid", adv.uuid);
        cJSON_AddNumberToObject(ble_adv, "minor", atoi(adv.minor));
        cJSON_AddNumberToObject(ble_adv, "major", atoi(adv.major));
        cJSON_AddNumberToObject(ble_adv, "rssi@1m", atoi(adv.rssi));
        cJSON_AddNumberToObject(ble_adv, "adv_interval", atoi(adv.adv_interval));
        cJSON_AddNumberToObject(ble_adv, "tx_power", atoi(adv.tx_power_seq));

        /* 获取 NTP配置 */
        if (0 != get_ntp(&ntp)) {
            LOG(DLOG_ERR, "get_ntp failed!");
        }
        cJSON *js_ntp = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "ntp", js_ntp);

        cJSON_AddStringToObject(js_ntp, "timezone", ntp.zonename);
        cJSON_AddNumberToObject(js_ntp, "ntpenable", atoi(ntp.enable));

        // ntpserver 数组
        cJSON *array = cJSON_CreateArray();
        char *p = strtok(ntp.server, " ");
        while(p != NULL) {
            cJSON_AddItemToArray(array, cJSON_CreateString(p));
            p = strtok(NULL, " ");
        }
        cJSON_AddItemToObject(js_ntp, "ntpserver", array);

        
        if (0 != get_led(&led)) {
            LOG(DLOG_ERR, "get_led failed!");
            return;
        }
        // 创建 led 对象
        cJSON *js_led = cJSON_CreateObject();
        cJSON_AddItemToObject(data, "led", js_led);

        // 添加 LED 状态
        cJSON_AddNumberToObject(js_led, "ble", led.ble);
        cJSON_AddNumberToObject(js_led, "wifi", led.wifi);
        cJSON_AddNumberToObject(js_led, "lte", led.lte);
        cJSON_AddNumberToObject(js_led, "sys", led.sys);
            
	}
    // 发送 JSON
    json_print_send_send_rpc(&root);
}



void json_dev_param_deal(uint16_t msg_id,cJSON *object)
{

	if(JSON_MSG_CMD_READ(msg_id))
	{
		uint16_t cmd = msg_id - JSON_READ_CMD;
		switch(cmd)
		{
			case JSON_CMD_DEV_INFO:
				json_read_dev_info();
				break;
			case JSON_CMD_NTP:
				json_read_ntp();
				break;				
            case JSON_CMD_LED:
				json_read_led();
				break;
            case JSON_CMD_ALLCFG:
				json_read_allcfg();
				break;				
			case JSON_CMD_NET_WAN:
				json_read_net_wan();
				break;
			case JSON_CMD_NET_WIFI_SCAN:
				json_read_net_wifi_scan();
				break;
            case JSON_CMD_NET_LAN:
				json_read_net_lan();
				break;
            case JSON_CMD_BLE_SERVICE:
				json_read_ble_service();
				break;
            case JSON_CMD_BLE_SCAN_UPLOAD:
				json_read_ble_scan_upload();
				break;
            case JSON_CMD_BLE_FILTER:
				json_read_ble_filter();
				break;
            case JSON_CMD_BLE_ADV:
				json_read_ble_adv();
				break;

			default:
				return;
		}
	}
	else if(JSON_MSG_CMD_WRITE(msg_id))
	{
		json_msg_result_t error_code = UNKNOWN_ERROR;
		uint16_t cmd = msg_id - JSON_WRITE_CMD;
		switch(cmd)
		{
			case JSON_CMD_RESET:
				error_code = json_write_restart(object);
				
			 	break;
			case JSON_CMD_FACTORY_RESET:
				error_code = json_write_factory_reset(object);
				break;

			case JSON_CMD_NCP_OTA:
				error_code = json_write_ncp_ota(object);
				//在函数内部处理协议成功回复，在这里处理协议失败回复
				if(error_code!=JSON_MSG_SUCCESS)
                {
                    if(error_code < JSON_MSG_DOWNLOAD_ERROR)
                        json_msg_write_resp(msg_id,error_code);
                    else
                        json_report_ota_or_cert_result(JSON_CMD_NCP_OTA_RESULT,error_code);
                }
				return;
				break;

			case JSON_CMD_OTA:
				error_code = json_write_ota(object);
				//在函数内部处理协议成功回复，在这里处理协议失败回复
				if(error_code!=JSON_MSG_SUCCESS)
                {
                    if(error_code < JSON_MSG_DOWNLOAD_ERROR)
                        json_msg_write_resp(msg_id,error_code);
                    else
                        json_report_ota_or_cert_result(JSON_CMD_OTA_RESULT,error_code);
                }
				return;
				break;
            case JSON_CMD_NTP:
				error_code = json_write_ntp(object);
				break;
            case JSON_CMD_LED:
				error_code = json_write_led(object);
				break;				
            case JSON_CMD_RESTORE:
				error_code = json_write_restore(object);
				break;				
			case JSON_CMD_NET_WAN:
				error_code = json_write_net_wan(object);
				break;
            case JSON_CMD_NET_LAN:
				error_code = json_wirte_net_lan(object);
				break;
            case JSON_CMD_BLE_SERVICE:
				error_code = json_write_ble_service(object);
				break;
            case JSON_CMD_BLE_SCAN_UPLOAD:
				error_code = json_write_ble_scan_upload(object);
				break;
            case JSON_CMD_BLE_FILTER:
				error_code = json_write_ble_filter(object);
				break;
            case JSON_CMD_BLE_ADV:
				error_code = json_write_ble_adv(object);
				break;

			default: 
				return;
				break;
		}
		json_msg_write_resp(msg_id,error_code);
	}

}
