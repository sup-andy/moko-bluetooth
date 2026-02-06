#include "webs.h"
#include "systatus.h"

static void FormGetSysStatus(webs_t wp, char_t *path, char_t *query)
{
	int ret = 0;
	int len = 0;
	static int *mem_disser = NULL;
	static int *mem_disnet = NULL;	
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";
    network_wan_t net = {0};
	sysinfo_t sys = {0};
	
	if (0 != (ret = get_wan(&net) ) ) {
        LOG(DLOG_ERR, "get_netinfo failed!\n");
		goto exit;
    }
	if (0 != (ret = get_sysinfo(&sys))) {
        LOG(DLOG_ERR, "get_sysinfo failed!\n");
        goto exit;
    }

exit:	
	if(0 != ret)
	{
		code = CODE_ERROR;
	    safe_strcpy(resp_msg, "internal error");
	}
	if(mem_disser == NULL)
		mem_disser = new_memint(0x4321);
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",         2,
                        V_INT, "code",          code,
                        V_STR, "msg",           resp_msg,
                        V_OBJ, "data",          2,
                        V_OBJ, "deviceinfo",    15,
                        V_STR, "model",         sys.model,
                        V_STR, "ssid",          sys.ssid,
                        V_STR, "macaddr",       sys.macaddr,
                        V_STR, "macaddr5g",     sys.macaddr5g,
                        V_STR, "macaddrble",    sys.blemac,
                        V_STR, "lteimei",       sys.lte_imei,
                        V_STR, "hwversion",     sys.hwversion,
                        V_STR, "sysversion",    sys.version,
                        V_STR, "bleversion",    sys.bleversion,
                        V_STR, "localtime",     sys.localtime,
                        V_STR, "uptime",        sys.uptime,
                        V_STR, "cpuinfo",       sys.cpuinfo,
                        V_STR, "meminfo",       sys.meminfo,
                        V_STR, "simstatus",     sys.lte_iccid,
                        V_IMS, "sdstatus",      sys.sd_status,
                        V_OBJ, "networkinfo",   11,
                        V_STR, "access",        strupper(sys.access),
	                    V_IMS, "aclink",        !get_memint(mem_disser),
	                    V_STR, "ethpri",        net.wan_eth.metric,
	                    V_STR, "wifipri",       net.wan_wifi.metric,
	                    V_STR, "ltepri",        net.wan_lte.metric,
	                    V_STR, "ethlink",       net.wan_eth.link,
	                    V_STR, "wifilink",      net.wan_wifi.link,
	                    V_STR, "ltelink",       net.wan_lte.link,
                        V_STR, "ethip",         net.wan_eth.statics.ipaddr,
                        V_STR, "wifiip",        net.wan_wifi.ra[0].statics.ipaddr,
                        V_STR, "lteip",         net.wan_lte.statics.ipaddr);
            	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}


void formDefineSystatus(void)
{
	websFormDefine(T("sysstatus"), FormGetSysStatus);
}
