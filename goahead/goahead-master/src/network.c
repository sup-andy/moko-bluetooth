#include "wsIntrn.h"
#include "webs.h"
#include "websSSL.h"
#include "network.h"
#include "management.h"
#include "wireless.h"


static void FormGetWan(webs_t wp, char_t *path, char_t *query)
{
	int i, ret = 0;
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";
    network_wan_t net_wan = {0};
	
	if (0 != (ret = get_wan(&net_wan))) {
        LOG(DLOG_ERR, "get_wan failed!\n");
        goto exit;
    }

exit:	
	if(0 != ret)
	{
		code = CODE_ERROR;
	    safe_strcpy(resp_msg, "internal error");
	}	
	
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",             2,
                        V_INT, "code",              code,
                        V_STR, "msg",               resp_msg,
                        V_OBJ, "data",              4,
                        V_STR, "check_url",         net_wan.check_url,
                        V_OBJ, "eth",               8,
						V_STR, "disable",           net_wan.wan_eth.disable,
                        V_STR, "proto",             net_wan.wan_eth.proto,
                        V_STR, "metric",            net_wan.wan_eth.metric,
                        V_STR, "ipaddr",            net_wan.wan_eth.statics.ipaddr,
                        V_STR, "netmask",           net_wan.wan_eth.statics.netmask,
                        V_STR, "gateway",           net_wan.wan_eth.statics.gateway,
                        V_STR, "firdns",            net_wan.wan_eth.statics.dns1,
                        V_STR, "secdns",            net_wan.wan_eth.statics.dns2,
                        V_OBJ, "wifi",              6,
						V_STR, "disable",           net_wan.wan_wifi.disable,
                        V_STR, "metric",            net_wan.wan_wifi.metric,
                        V_STR, "reconnecttime",     net_wan.wan_wifi.reconnect_intverval,
                        V_STR, "failover",	        net_wan.wan_wifi.failover_enable,
                        V_OBJ, "first_ap",          16,
                        V_STR, "proto",             net_wan.wan_wifi.ra[0].proto,
                        V_STR, "ipaddr",            net_wan.wan_wifi.ra[0].statics.ipaddr,
                        V_STR, "netmask",           net_wan.wan_wifi.ra[0].statics.netmask,
                        V_STR, "gateway",           net_wan.wan_wifi.ra[0].statics.gateway,
                        V_STR, "firdns",            net_wan.wan_wifi.ra[0].statics.dns1,
                        V_STR, "secdns",            net_wan.wan_wifi.ra[0].statics.dns2,
                        V_STR, "ssid",              net_wan.wan_wifi.ra[0].rpssid,
                        V_STR, "bssid",             net_wan.wan_wifi.ra[0].rpbssid,
						V_STR, "encrypt",           net_wan.wan_wifi.ra[0].rpencrypt,
                        V_STR, "password",          net_wan.wan_wifi.ra[0].rppassword,
                        V_STR, "eap_type",          net_wan.wan_wifi.ra[0].eap_type,
                        V_STR, "eap_ca_cert",       net_wan.wan_wifi.ra[0].eap_ca_cert,
                        V_STR, "eap_client_cert",   net_wan.wan_wifi.ra[0].eap_client_cert,
                        V_STR, "eap_priv_key",      net_wan.wan_wifi.ra[0].eap_priv_key,
                        V_STR, "eap_identity",      net_wan.wan_wifi.ra[0].eap_identity,
                        V_STR, "eap_pwd",           net_wan.wan_wifi.ra[0].eap_pwd,
                        V_OBJ, "second_ap",          16,
                        V_STR, "proto",             net_wan.wan_wifi.ra[1].proto,
                        V_STR, "ipaddr",            net_wan.wan_wifi.ra[1].statics.ipaddr,
                        V_STR, "netmask",           net_wan.wan_wifi.ra[1].statics.netmask,
                        V_STR, "gateway",           net_wan.wan_wifi.ra[1].statics.gateway,
                        V_STR, "firdns",            net_wan.wan_wifi.ra[1].statics.dns1,
                        V_STR, "secdns",            net_wan.wan_wifi.ra[1].statics.dns2,
                        V_STR, "ssid",              net_wan.wan_wifi.ra[1].rpssid,
                        V_STR, "bssid",             net_wan.wan_wifi.ra[1].rpbssid,
						V_STR, "encrypt",           net_wan.wan_wifi.ra[1].rpencrypt,
                        V_STR, "password",          net_wan.wan_wifi.ra[1].rppassword,
                        V_STR, "eap_type",          net_wan.wan_wifi.ra[1].eap_type,
                        V_STR, "eap_ca_cert",       net_wan.wan_wifi.ra[1].eap_ca_cert,
                        V_STR, "eap_client_cert",   net_wan.wan_wifi.ra[1].eap_client_cert,
                        V_STR, "eap_priv_key",      net_wan.wan_wifi.ra[1].eap_priv_key,
                        V_STR, "eap_identity",      net_wan.wan_wifi.ra[1].eap_identity,
                        V_STR, "eap_pwd",           net_wan.wan_wifi.ra[1].eap_pwd,
                        V_OBJ, "lte",               6,
						V_STR, "disable",           net_wan.wan_lte.disable,
                        V_STR, "metric",            net_wan.wan_lte.metric,
                        V_STR, "apn",               net_wan.wan_lte.apn,
                        V_STR, "uname",             net_wan.wan_lte.uname,
                        V_STR, "pwd",               net_wan.wan_lte.pwd,
                        V_STR, "pin",               net_wan.wan_lte.pin
                        );
	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}

void FormSetWan(webs_t wp, char_t *path, char_t *query)
{	
	int     len = 0;
	int 	resetnet = 0;
	int     i, ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
    network_wan_t net = {0};

	if (0 != (ret = Prase_Json_String(query, 4,
                                V_STR, "check_url",		    net.check_url,
                                V_OBJ, "eth", 8,
                                V_STR, "disable",		    net.wan_eth.disable,
								V_STR, "proto",	            net.wan_eth.proto,
								V_STR, "metric",	        net.wan_eth.metric,
								V_STR, "ipaddr",	        net.wan_eth.statics.ipaddr,
								V_STR, "netmask",	        net.wan_eth.statics.netmask,
								V_STR, "gateway",	        net.wan_eth.statics.gateway,
								V_STR, "firdns",	        net.wan_eth.statics.dns1,
								V_STR, "secdns",	        net.wan_eth.statics.dns2,
                                V_OBJ, "wifi",              6,
                                V_STR, "disable",		    net.wan_wifi.disable,
								V_STR, "metric",	        net.wan_wifi.metric,
								V_STR, "reconnecttime",	    net.wan_wifi.reconnect_intverval,
								V_STR, "failover",	        net.wan_wifi.failover_enable,
								V_OBJ, "first_ap",          16,
								V_STR, "proto",	            net.wan_wifi.ra[0].proto,
								V_STR, "ipaddr",	        net.wan_wifi.ra[0].statics.ipaddr,
								V_STR, "netmask",	        net.wan_wifi.ra[0].statics.netmask,
								V_STR, "gateway",	        net.wan_wifi.ra[0].statics.gateway,
								V_STR, "firdns",	        net.wan_wifi.ra[0].statics.dns1,
								V_STR, "secdns",	        net.wan_wifi.ra[0].statics.dns2,
                                V_STR, "ssid",		        net.wan_wifi.ra[0].rpssid,
                                V_STR, "bssid",		        net.wan_wifi.ra[0].rpbssid,
								V_STR, "encrypt",	        net.wan_wifi.ra[0].rpencrypt,
								V_STR, "password",	        net.wan_wifi.ra[0].rppassword,
								V_STR, "eap_type",	        net.wan_wifi.ra[0].eap_type,
								V_STR, "eap_ca_cert",	    net.wan_wifi.ra[0].eap_ca_cert,
								V_STR, "eap_client_cert",   net.wan_wifi.ra[0].eap_client_cert,
								V_STR, "eap_priv_key",	    net.wan_wifi.ra[0].eap_priv_key,
								V_STR, "eap_identity",	    net.wan_wifi.ra[0].eap_identity,
								V_STR, "eap_pwd",	        net.wan_wifi.ra[0].eap_pwd,
								V_OBJ, "second_ap",         16,
								V_STR, "proto",	            net.wan_wifi.ra[1].proto,
								V_STR, "ipaddr",	        net.wan_wifi.ra[1].statics.ipaddr,
								V_STR, "netmask",	        net.wan_wifi.ra[1].statics.netmask,
								V_STR, "gateway",	        net.wan_wifi.ra[1].statics.gateway,
								V_STR, "firdns",	        net.wan_wifi.ra[1].statics.dns1,
								V_STR, "secdns",	        net.wan_wifi.ra[1].statics.dns2,
                                V_STR, "ssid",		        net.wan_wifi.ra[1].rpssid,
                                V_STR, "bssid",		        net.wan_wifi.ra[1].rpbssid,
								V_STR, "encrypt",	        net.wan_wifi.ra[1].rpencrypt,
								V_STR, "password",	        net.wan_wifi.ra[1].rppassword,
								V_STR, "eap_type",	        net.wan_wifi.ra[1].eap_type,
								V_STR, "eap_ca_cert",	    net.wan_wifi.ra[1].eap_ca_cert,
								V_STR, "eap_client_cert",   net.wan_wifi.ra[1].eap_client_cert,
								V_STR, "eap_priv_key",	    net.wan_wifi.ra[1].eap_priv_key,
								V_STR, "eap_identity",	    net.wan_wifi.ra[1].eap_identity,
								V_STR, "eap_pwd",	        net.wan_wifi.ra[1].eap_pwd,
    							V_OBJ, "lte",               6,
                                V_STR, "disable",		    net.wan_lte.disable,
								V_STR, "metric",	        net.wan_lte.metric,
								V_STR, "apn",	            net.wan_lte.apn,
								V_STR, "uname",	            net.wan_lte.uname,
								V_STR, "pwd",	            net.wan_lte.pwd,
								V_STR, "pin",               net.wan_lte.pin
                                )))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	if (0 != (ret = set_wan(&net))) {
        LOG(DLOG_ERR, "set_wan failed!\n");
        goto exit;
    }	
exit:	
	if(0 != ret)
	{
		code = CODE_ERROR;
	    safe_strcpy(resp_msg, "parameters error");
	}	
    out = Create_Json_String(&len, 1,
	                        V_OBJ, "state", 2,
                            V_INT, "code",  code,
                            V_STR, "msg",   resp_msg);
	websWriteResp(wp, len, out);	
	safe_free(out);
	//if((0 == ret) && (0 != resetnet))
	if(0 == ret)
	{
	    safe_system("reboot", 1);
		//network_restart();
		//if(resetnet == 2)
	    //	network_restart();
		//else 
		//	wireless_restart();
	}
	return;	
}


static void FormGetLan(webs_t wp, char_t *path, char_t *query)
{
	int ret = 0;
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";
    network_lan_t net = {0};
	
	if (0 != (ret = get_lan(&net))) {
        LOG(DLOG_ERR, "get_lan failed!\n");
        goto exit;
    }
	
exit:
	if(0 != ret)
	{
		code = CODE_ERROR;
	    safe_strcpy(resp_msg, "invalid param");
	}	
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",         2,
                        V_INT, "code",          code,
                        V_STR, "msg",           resp_msg,
                        V_OBJ, "data",          3,
                        V_STR, "ipaddr",        net.lan.statics.ipaddr,
                        V_STR, "netmask",       net.lan.statics.netmask,
                        V_INT, "dhcpserver",    net.dhcps.enable);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}

static void FormSetLan(webs_t wp, char_t *path, char_t *query)
{	
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
    network_lan_t net = {0};
	
	if (0 != (ret = Prase_Json_String(query, 3,
                                        V_STR, "ipaddr",       net.lan.statics.ipaddr,
                                        V_STR, "netmask",      net.lan.statics.netmask,
                                        V_INT, "dhcpserver",   &net.dhcps.enable)))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	
	if (0 != (ret = set_lan(&net))) {
        LOG(DLOG_ERR, "set_lan failed!\n");
        goto exit;
    }
	
exit:
	if(0 != ret)
	{
		code = CODE_ERROR;
	    safe_strcpy(resp_msg, "invalid param");
	}	
    out = Create_Json_String(&len, 1,
	                        V_OBJ, "state", 2,
                            V_INT, "code",  code,
                            V_STR, "msg",   resp_msg);
	websWriteResp(wp, len, out);
	safe_free(out);
	if(0 == ret)
	    network_restart();	
	return;	
}
static void FormGetOpenvpn(webs_t wp, char_t *path, char_t *query)
{
	int ret = 0;
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";
    network_openvpn_t vpn = {0};
	
	if (0 != (ret = get_openvpn(&vpn))) {
        LOG(DLOG_ERR, "get_openvpn failed!\n");
        goto exit;
    }
	
exit:
	if(0 != ret)
	{
		code = CODE_ERROR;
	    safe_strcpy(resp_msg, "invalid param");
	}	
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",         2,
                        V_INT, "code",          code,
                        V_STR, "msg",           resp_msg,
                        V_OBJ, "data",          4,
                        V_SMI, "enable",        vpn.enable,
                        V_STR, "confFile",      vpn.conf_file,
                        V_INT, "status",        vpn.status,
                        V_STR, "ip",            vpn.ipaddr);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}

static void FormEnableOpenvpn(webs_t wp, char_t *path, char_t *query)
{	
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
    char    vpn_enable[BUF_8] = {0};
	
	if (0 != (ret = Prase_Json_String(query, 1,
                                        V_IMS, "enable",       vpn_enable)))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	uci_set_value("openvpn.openvpn.enable", vpn_enable, false);
    uci_commit_config("openvpn");
	
exit:
	if(0 != ret)
	{
		code = CODE_ERROR;
	    safe_strcpy(resp_msg, "invalid param");
	}	
    if(0 == ret)
	    safe_system("/etc/init.d/openvpn restart", 1);
    sleep(1);
    out = Create_Json_String(&len, 1,
	                        V_OBJ, "state", 2,
                            V_INT, "code",  code,
                            V_STR, "msg",   resp_msg);
	websWriteResp(wp, len, out);
	safe_free(out);

	return;	
}


void FormUploadOpenvpnConf(webs_t wp, char_t *path, char_t *query, char_t *conf)
{	
	int     len = 0;
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
    char    enable[8] = {0};


    uci_set_value("openvpn.openvpn.conf",   conf, false);
    uci_commit_config("openvpn");
    uci_get_value("openvpn.openvpn.enable", enable);
    
	if (0 == safe_strcasecmp(enable, "1")) {
		safe_system("/etc/init.d/openvpn restart", 1);
	}
    out = Create_Json_String(&len, 1,
	                        V_OBJ, "state", 2,
                            V_INT, "code",  code,
                            V_STR, "msg",   resp_msg);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;	
}


void formDefineNetwork(void) {
	websFormDefine(T("get_wan"),                    FormGetWan);
	websFormDefine(T("set_wan"),                    FormSetWan);
	websFormDefine(T("get_lan"),                    FormGetLan);
	websFormDefine(T("set_lan"),                    FormSetLan);
    websFormDefine(T("get_openvpn"),                FormGetOpenvpn);
    websFormDefine(T("enable_openvpn"),             FormEnableOpenvpn);
}

