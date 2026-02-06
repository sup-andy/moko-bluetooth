#include "wsIntrn.h"
#include "webs.h"
#include "websSSL.h"
#include "wireless.h"
#include "management.h"
#include "network.h"

static void FormGetWifi(webs_t wp, char_t *path, char_t *query)
{
	int ret = 0;
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";
    wifi_iface ra = {0};
	network_lan_t net = {0};
	
	if (0 != (ret = get_wifi(&ra))) {
		LOG(DLOG_ERR, "get_wifi failed.");
		goto exit;
    }
    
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
                        V_OBJ, "data",          7,
                        V_INT, "enable",      	ra.enable,
                        V_STR, "ssid",          ra.ssid,
                        V_INT, "hidessid",      ra.hidessid,
                        //V_STR, "encrypt",       ra.encrypt,
                        V_STR, "password",      ra.password,
                        V_STR, "ipaddr",        net.lan.statics.ipaddr,
                        V_STR, "netmask",       net.lan.statics.netmask,
                        V_INT, "dhcpserver",    net.dhcps.enable);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}

static void FormSetWifi(webs_t wp, char_t *path, char_t *query)
{	
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
    wifi_iface ra = {0};
	network_lan_t net = {0};
	
	if (0 != (ret = Prase_Json_String(query, 7,
									V_INT, "enable",      	&ra.enable,
                                    V_STR, "ssid",          ra.ssid,
                                    //V_STR, "encrypt",       ra.encrypt,
                                    V_STR, "password",      ra.password,
                                    V_INT, "hidessid",      &ra.hidessid,
                                  	V_STR, "ipaddr",       	net.lan.statics.ipaddr,
                                    V_STR, "netmask",     	net.lan.statics.netmask,
                                  	V_INT, "dhcpserver",   	&net.dhcps.enable)))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	if(strlen(ra.password))
        safe_strcpy(ra.encrypt, "psk-mixed+tkip+ccmp");
    else
        safe_strcpy(ra.encrypt, "none");
        
	if (0 != (ret = set_wifi(&ra))) {
        LOG(DLOG_ERR, "set_wifi failed!\n");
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

static void FormGetWifiSite(webs_t wp, char_t *path, char_t *query) 
{
	int ret = 0;
	int i = 0, len = 0;
	int code = CODE_OK;
	JSON *site[128] = {NULL};
	char *out = NULL;
	char resp_msg[BUF_64] = "ok";
	site_node_t *p = NULL;	
	site_node_t *head = NULL;
	
	if (0 != (ret = get_site_node(&head, "apcli0"))) {
        LOG(DLOG_ERR, "get_site_node failed!\n");
        goto exit;
    }
	//show_site_list(head);
	for (p = head; p && (i < 128); p = p->next) 
	{
		site[i++] = Create_Json(5,
				                V_STR, "ssid",      p->ssid,	
	                            V_STR, "macaddr",   p->mac,
		                        V_IMS, "signal",    p->signal,
		                        V_STR, "channel",   p->channel,
		                        V_STR, "encrypt",   p->security);
	}


exit:
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg, "internal error");
	}
    out = Create_Json_String(&len, 2,
	                          V_OBJ, "state", 2,
                              V_INT, "code",  code,
                              V_STR, "msg",   resp_msg,
                              V_OBJ, "data", 1,
                              V_LOBJ,"site", i, site);
	websWriteResp(wp, len, out);
	free_site_list(&head);
	safe_free(out);
	return;	
}

void formDefineWireless(void)
{
	websFormDefine(T("get_wifi"), FormGetWifi);
	websFormDefine(T("set_wifi"), FormSetWifi);
	websFormDefine(T("get_wifisite"), FormGetWifiSite);
}

