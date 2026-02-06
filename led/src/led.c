#ifdef __cplusplus
#if __cplusplus
    extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */
#include "led.h"
#include "msg.h" 
#include "system.h"
#include "osapi.h"

int *mem_enable;
int *mem_disser;
int *mem_disble;
int *mem_disnet;
int *mem_netsts;

int *mem_ltests;
int *mem_lterssi;



int ltefd = -1;

void open_ltefd(void)
{
	if(ltefd == -1){
		ltefd = open_uart("/dev/ttyUSB0", 115200, 8, 'N', 1);
		if(ltefd == -1)
			LOG(DLOG_DEBUG, "open_ltefd failed...\n");
		else
			LOG(DLOG_DEBUG, "open_ltefd ok...\n");
	}
}
void close_ltefd(void)
{
	safe_close(ltefd);
	LOG(DLOG_DEBUG, "close_ltefd...\n");
}

#define AT_EXCHANGE_TIMEOUT 1000
int MsgExchange(int iFd, char *at, char *buf, uint32_t len, uint32_t *rlen, uint32_t timeout)
{
	int irc = -1;
	int outlen = 0;
	irc = MsgSend(iFd, (const char *)at, strlen(at));
	Nil_Goto(!irc, exit);
	
	memset(buf, 0, len);
	while(1){
		irc = MsgReceive(iFd, buf+outlen, len-outlen, timeout, rlen);
		if((irc <= 0) || (*rlen <= 0)){
			*rlen = outlen;
			break;
		}
#if 1		
		MsgPrintf(buf+outlen, "recv", *rlen, RX_MSG);
#endif
		if(NULL == strstr(buf+outlen, "OK")){
			outlen += *rlen;
		}else{
			outlen += *rlen;
			*rlen = outlen;
			break;
		}
	}
exit:
	return irc;
}
int detect_lte(int gaps);

void restart_lte(void)
{
	static long last_reset = 0;

	if((get_system_uptime() - last_reset) < 30)
		return;
	last_reset = get_system_uptime();
	if(last_reset < 60)
		return;

	close_ltefd();
	safe_system("/sbin/lte &", 1);
}

int detect_lte(int gaps)
{
	static long last_detect = 0;
    char value[BUF_64] = {0};

	if(gaps){
		if((get_system_uptime() - last_detect) < gaps)
			goto exit;
		last_detect = get_system_uptime();
	}
    r_file("/tmp/lte/status", value);
	set_memint(mem_ltests, atoi(value));
    r_file("/tmp/lte/rssi", value);
	set_memint(mem_lterssi, atoi(value));
exit:
    return get_memint(mem_ltests) == LTE_OK;
}

int get_sysled(int *ori_sysled)
{
	int sysled = LED_COLOR_NOBLINK_YELLOW;	
	int disble = get_memint(mem_disble);

	sysled = disble ? LED_COLOR_NOBLINK_RED : LED_COLOR_GREEN;
	sysled = (get_memint(mem_ltests) == LTE_ERR) ? LED_COLOR_NOBLINK_RED : sysled;

	//sysled = LED_COLOR_NOBLINK_RED;
	
	if(sysled == *ori_sysled)
		sysled = LED_COLOR_KEEP;
	else
		*ori_sysled = sysled;
	
	return sysled;
}

int get_netled(int *ori_netled)
{
	int netpri = 0;
	int netled = LED_COLOR_NOBLINK_YELLOW;		
	char wanip[BUF_32] = {0};
	char ssid[BUF_64] = {0};
	char value[BUF_32] = {0};
    char wanifname[BUF_32] = {0};
	int netsts = 0;
	static int lte_discnt = 1;

	uci_get_value("network.globals.netpri", value);
	netpri = !!atoi(value);
	
	if(netpri){
	    uci_get_value("network.wan.ifname", wanifname);
		get_ip_addr(wanifname, wanip);
		if(0 == safe_strncmp(wanifname, "eth", 3)) {
			if(str_not_null(wanip)) {
				if(port_link(0)){
					netsts |= eth_mask;
				}else{
					netsts &= ~eth_mask;
				}
			}else{
				netsts &= ~eth_mask;
			}
		}
		uci_get_value("network.globals.primode", value);
		if(!netsts && safe_strcasecmp(value, "EL")) {	
			uci_get_value("network.wan1.ifname", wanifname);
			get_ip_addr(wanifname, wanip);
			if(0 == safe_strncmp(wanifname, "apcli", 5)){
				if(str_not_null(wanip)) {
					if(iw_get_essid("apcli0", ssid)){
						netsts |= wifi_mask;
					}else
					{
						netsts &= ~wifi_mask;
					}
				}else{
					netsts &= ~wifi_mask;
				}
			}
		}
		if(!netsts && get_memint(mem_ltests) && safe_strcasecmp(value, "EW")) {
			uci_get_value("network.wan2.ifname", wanifname);
			get_ip_addr(wanifname, wanip);
			if(0 == safe_strncmp(wanifname, "usb", 3)){
				if(str_not_null(wanip)) {
					if(detect_lte(lte_discnt ? 10 : 15)){
						lte_discnt = 0;
						netsts |= lte_mask;
					}else{
						lte_discnt++;
						if(lte_discnt > 1){
							lte_discnt = 0;
							netsts &= ~lte_mask;
						}
					}
				}else{
					netsts &= ~lte_mask;
					//restart_lte();
				}
			}
		} 
		if(!netsts) {
			netled = LED_COLOR_NOBLINK_YELLOW;
			set_memint(mem_disnet, 1);
		} else {
			if(0 == safe_strcasecmp(value, "ELW")){
				if(netsts & eth_mask)
					netled = LED_COLOR_GREEN;
				else if(netsts & lte_mask)
					netled = LED_COLOR_PURPLE;	
				else if(netsts & wifi_mask)
					netled = LED_COLOR_BLUE;
			}else{
				if(netsts & eth_mask)
					netled = LED_COLOR_GREEN;
				else if(netsts & wifi_mask)
					netled = LED_COLOR_BLUE;
				else if(netsts & lte_mask)
					netled = LED_COLOR_PURPLE;
			}
			set_memint(mem_disnet, 0);
		}
		set_memint(mem_netsts, netsts);
	}else {
		if(get_memint(mem_ltests)) {
			uci_get_value("network.wan.defaultroute", value);
			if(0 == safe_strncmp(value, "0", 1))
				sprintf(wanifname, "usb0");
			else
				uci_get_value("network.wan.ifname", wanifname);
		}else{
	    	uci_get_value("network.wan.ifname", wanifname);
		}
		get_ip_addr(wanifname, wanip);
		if(0 == safe_strncmp(wanifname, "eth", 3)){
			if(str_not_null(wanip)) {
				if(port_link(0)){
					netled = LED_COLOR_GREEN;
					set_memint(mem_disnet, 0);
				}else{
					netled = LED_COLOR_NOBLINK_YELLOW;
					set_memint(mem_disnet, 1);
				}
			}else{
			    netled = LED_COLOR_NOBLINK_YELLOW;
				set_memint(mem_disnet, 1);
			}
		}else if(0 == safe_strncmp(wanifname, "apcli", 5)){
			if(str_not_null(wanip)) {
				if(iw_get_essid("apcli0", ssid)){
					netled = LED_COLOR_BLUE;
					set_memint(mem_disnet, 0);
				}else{
					netled = LED_COLOR_NOBLINK_YELLOW;
					set_memint(mem_disnet, 1);
				}
			}else{
				netled = LED_COLOR_NOBLINK_YELLOW;
				set_memint(mem_disnet, 1);
			}
		}else if(0 == safe_strncmp(wanifname, "usb0", 4)){
			if(str_not_null(wanip)) {
				if(detect_lte(lte_discnt ? 10 : 15)){
					lte_discnt = 0;
					netled = LED_COLOR_PURPLE;
					set_memint(mem_disnet, 0);
				}else{
					lte_discnt++;
					if(lte_discnt > 1){
						lte_discnt = 0;
						netled = LED_COLOR_NOBLINK_YELLOW;
						set_memint(mem_disnet, 1);
					}
				}
			}else{
				netled = LED_COLOR_NOBLINK_YELLOW;
				set_memint(mem_disnet, 1);
				//restart_lte();
			}
		}else{
		    netled = LED_COLOR_NOBLINK_YELLOW;
			set_memint(mem_disnet, 1);
		}
	}
	
	if(netled == *ori_netled)
		netled = LED_COLOR_KEEP;
	else
		*ori_netled = netled;
	
	return netled;
}

int get_serled(int *ori_serled)
{
	int serled = LED_COLOR_NOBLINK_YELLOW;	
	int disser = get_memint(mem_disnet) | get_memint(mem_disser);

	serled = disser ? LED_COLOR_NOBLINK_YELLOW : LED_COLOR_GREEN;
	
	if(serled == *ori_serled)
		serled = LED_COLOR_KEEP;
	else
		*ori_serled = serled;
	
	return serled;
}

int get_mqtt_connstatus(int *ori_serled)
{
    int state_change = 0;
	int disser = get_memint(mem_disser);
	
	if(disser != *ori_serled)
    {   
		*ori_serled = disser;
        state_change = 1;
    }
	
	return state_change;
}

static bool detect_usb(void)
{
	DIR *dp = NULL;
	struct stat st = {0};
	char usbpath[BUF_256] = {0};
	const char *dir = "/mnt/";
	struct dirent *dirp = NULL;
    bool ret = false;

	if (NULL == (dp = opendir(dir)))
		goto exit;

	while((dirp = readdir(dp)) != NULL)
    {
        if(dirp->d_name[0] == '.')
            continue;   
        if(strncmp(dirp->d_name, "sd", 2))
            continue;
		sprintf(usbpath, "%s%s/", dir, dirp->d_name);
		if(stat(usbpath, &st))
			continue;
		if(st.st_size == 0)
			continue;
		Err_Goto(ret, true, out);
    }
out:
    closedir(dp);
exit: 
    return ret;
}

int get_sysledblink(int sysled, int *ori_sysledblink)
{
	int sysledblink = STOP_BLINK;
	int local_detusb = 0;

	if(sysled & INTER_LED_COLOR_NOBLINK)
		return KEEPPRE_BLINK;

	local_detusb = detect_usb();
	if(local_detusb)
		sysledblink = LONG_BLINK;
	else	
		sysledblink = STOP_BLINK;
	
	if(sysledblink == *ori_sysledblink)
		sysledblink = KEEPPRE_BLINK;
	else
		*ori_sysledblink = sysledblink;
	
	return sysledblink;
}

int get_netledblink(int netled, int *ori_netledblink)
{
	int netledblink = STOP_BLINK;

	if(netled & INTER_LED_COLOR_NOBLINK)
		return KEEPPRE_BLINK;

	if(netled == LED_COLOR_YELLOW){
		if(get_memint(mem_lterssi) == 99)
			netledblink = SHORT_BLINK;
		else if(get_memint(mem_lterssi) >= 20)
			netledblink = STOP_BLINK;
		else if((get_memint(mem_lterssi) >= 10) && (get_memint(mem_lterssi) < 20))
			netledblink = LONG_BLINK;
		else
			netledblink = SHORT_BLINK;
	}
	
	if(netledblink == *ori_netledblink)
		netledblink = KEEPPRE_BLINK;
	else
		*ori_netledblink = netledblink;
	
	return netledblink;	

}

int reload_cfg(cfg_led *led){
	char *p = NULL;
	char value[BUF_64] = {0};
	struct stat st = {0};
    if(0 != stat(LED_CONFIG_FILE, &st))
		goto exit;
	if(led->ctime == st.st_mtime)
		goto exit;
	
	led->ctime = st.st_mtime;
	uci_get_value("system.led.enable", value);
	led->enable = !!atoi(value);
	uci_get_value("system.led.autooff", value);
	led->autooff = !!atoi(value);
	if(led->autooff) 
{
		uci_get_value("system.led.offstarttime", value);
		if(NULL == (p = strchr(value,':')))
		{
			LOG(DLOG_ERR, "invalid offstarttime = %s", value);
			led->autooff = 0;
			goto exit;
		}
		*p++ = 0;
		led->offstart = atoi(value)* 60 + atoi(p);
		
		uci_get_value("system.led.offendtime", value);
		if(NULL == (p = strchr(value,':')))
		{
			LOG(DLOG_ERR, "invalid offendtime = %s", value);
			led->autooff = 0;
			goto exit;
		}
		*p++ = 0;
		led->offend = atoi(value) * 60 + atoi(p);
		//LOG(DLOG_INFO, "time = %d, %d", led->offstart, led->offend);
	}
exit:
	return 0;
}

int exec_autooff(cfg_led *led)
{
	time_t t;
	struct timeval tv ={0};
	struct timezone tz = {0};
	int hours = 0, mins = 0, cur = 0;

	reload_cfg(led);
	set_memint(mem_enable, led->enable);
	if(led->enable && led->autooff)
	{
		m_gettimeofday(&tv, &tz);
		t = tv.tv_sec - tz.tz_minuteswest * 60;
		hours = t%86400/3600;
		mins = t%3600/60;
		cur = hours * 60 + mins;
		//LOG(DLOG_INFO, "cur = %d", cur);
		if(led->offstart == led->offend) {
			if(led->offstart == cur)
				set_memint(mem_enable, 0);
			else
				set_memint(mem_enable, 1);			
		} else if(led->offstart < led->offend) {
			if((led->offstart <= cur) && (cur <= led->offend))
				set_memint(mem_enable, 0);
			else
				set_memint(mem_enable, 1);
		} else {
			if((led->offstart <= cur) || (cur <= led->offend))
				set_memint(mem_enable, 0);
			else
				set_memint(mem_enable, 1);
		}
	}
	return 0;
}

int main(int argc, char *argv[])
{
	int ret = 0;
    int serled = -1;
	uint32_t debuglog = 0;
	char value[BUF_32] = {0};
    network_t net_wan = {0};
    int led3_status_change = 0;

	mem_enable = new_memint(0x4320);
	mem_disser = new_memint(0x4321);
	mem_disble = new_memint(0x4322);
	mem_disnet = new_memint(0x4323);
	mem_netsts = new_memint(0x4324);

	mem_ltests = new_memint(0x4420);
	set_memint(mem_ltests, 0);
	mem_lterssi = new_memint(0x4421);
	set_memint(mem_lterssi, 0);

    if (0 != (ret = get_wan(&net_wan))) {
        LOG(DLOG_ERR, "get_wan failed!\n");
    }

	while (1)
	{
		usleep(500000);
	    if (0 != (ret = get_wan(&net_wan))) {
            LOG(DLOG_ERR, "get_wan failed!\n");
        }
		if((debuglog++ % 10) == 0){
			LOG(DLOG_DEBUG, "led progress running(%d)", debuglog);
			if((!get_memint(mem_ltests)) && (0 == access("/tmp/lte/status", 0)))
			{
				r_file("/tmp/lte/status", value);
				set_memint(mem_ltests, atoi(value));
			}
		}
		led3_status_change = get_mqtt_connstatus(&serled);
        if(led3_status_change)
        {
            if(serled)
            {
                system("killall -9 setled3");
                system("setled3 disconn &");
            }
            else
            {
                if(0 == strcmp(net_wan.mode, "ETH"))
                {
                    system("killall -9 setled3");
                    system("setled3 conn_eth &");
                }
                else if(0 == strcmp(net_wan.mode, "WIFI"))
                {
                    system("killall -9 setled3");
                    system("setled3 conn_wifi &");
                }
            }
        }

		
	}
	put_memint(mem_enable);
	put_memint(mem_disser);
	put_memint(mem_disble);	
	put_memint(mem_disnet);
	return ret;
}
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */
