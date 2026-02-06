#include "monitor.h"
#include <signal.h>
#include <time.h>
#include <sys/time.h>

int load_foverconfig(failover_et *fover)
{
	int i = 0;
	char *p = NULL;
	char value[BUF_256] = {0};
	char applyssid[MAX_SSID_NAME_LEN] = {0};
	char confsecopt[BUF_128] = {0};
	
	uci_get_value("network.wan.ifname", value);
	if(0 != safe_strcmp(value, "apcli0"))
		Err_Goto(fover->enable, false, exit);
	
	uci_get_value("wireless.@wifi-iface[0].ApCliEnable", value);
	if(0 == atoi(value))
		Err_Goto(fover->enable, false, exit);
	uci_get_value("wireless.@wifi-iface[0].ApCliSsid", applyssid);

	uci_get_value("failover.failover.enable", 	value);
	fover->enable = atoi(value);
	if(0 == fover->enable)
		goto exit;
	
	uci_get_value("failover.netcheck.proto", 	value);
	if(0 == safe_strcmp(value, "http"))
		fover->proto = ND_PROTO_HTTP;
	else if(0 == safe_strcmp(value, "https"))
		fover->proto = ND_PROTO_HTTPS;	
	else if(0 == safe_strcmp(value, "ping"))
		fover->proto = ND_PROTO_ICMP;
	else {
		LOG(DLOG_ERR, "not support net detect proto: %s.\n", value);
		exit(1);
	}	
	
	uci_get_value("failover.netcheck.url", 		value);		
	if(NULL != (p = strchr(value, ':'))) {
		*p++ = '\0';
		sprintf(fover->host, value);
		sprintf(fover->port, p);
	} else {
		sprintf(fover->host, value);
		if(fover->proto == ND_PROTO_HTTP)
			sprintf(fover->port, "80");
		else if(fover->proto == ND_PROTO_HTTPS)
			sprintf(fover->port, "443");
		else if(fover->proto == ND_PROTO_ICMP)
			sprintf(fover->port, "0");	
	}
		
	uci_get_value("failover.netcheck.retry", 	value);
	fover->nckretry = atoi(value);
	if(fover->nckretry == 0)
		fover->nckretry = 3;
	uci_get_value("failover.netcheck.intv", 	value);
	fover->nckintv = atoi(value);
	if(fover->nckintv == 0)
		fover->nckintv = 5;	
	uci_get_value("failover.netcheck.cycle", 	value);
	fover->nckcyc = atoi(value);
	if(fover->nckcyc == 0)
		fover->nckcyc = 5;

	fover->applyidx = 0;
	memset(fover->sta, 0, sizeof(sta_iface) * MAX_NETCHECK_LIST);
	for(i = 0; i < MAX_NETCHECK_LIST; i++)
	{
		sprintf(confsecopt, "failover.@apcli-iface[%d].occupy", i);
		uci_get_value(confsecopt, fover->sta[i].rpenable);
		if(!atoi(fover->sta[i].rpenable))
			break;
		sprintf(confsecopt, "failover.@apcli-iface[%d].ssid", i);
		uci_get_value(confsecopt, fover->sta[i].rpssid);
		if(0 == safe_strcmp(fover->sta[i].rpssid, applyssid))
			fover->applyidx = i;
		sprintf(confsecopt, "failover.@apcli-iface[%d].bssid", i);
		uci_get_value(confsecopt, fover->sta[i].rpbssid);
		sprintf(confsecopt, "failover.@apcli-iface[%d].encryption", i);
		uci_get_value(confsecopt, fover->sta[i].rpencrypt);
		sprintf(confsecopt, "failover.@apcli-iface[%d].key", i);
		uci_get_value(confsecopt, fover->sta[i].rppassword);	
		
		sprintf(confsecopt, "failover.@apcli-iface[%d].proto", i);
		uci_get_value(confsecopt, fover->sta[i].rpproto);
		sprintf(confsecopt, "failover.@apcli-iface[%d].ipaddr", i);
		uci_get_value(confsecopt, fover->sta[i].rpipaddr);
		sprintf(confsecopt, "failover.@apcli-iface[%d].netmask", i);
		uci_get_value(confsecopt, fover->sta[i].rpnetmask);
		sprintf(confsecopt, "failover.@apcli-iface[%d].gateway", i);
		uci_get_value(confsecopt, fover->sta[i].rpgateway);
		sprintf(confsecopt, "failover.@apcli-iface[%d].dns", i);
		uci_get_value(confsecopt,	 value);
		if(NULL != (p = strchr(value, ' ')))
		{
			*p++ = '\0';
			safe_strcpy(fover->sta[i].rpdns2, p);
		}
		safe_strcpy(fover->sta[i].rpdns1, value);	
	}
	
	if(i < 1)
		Err_Goto(fover->enable, false, exit);
exit:
	return 0;
}

int load_foverstatusconfig(failover_et *fover)
{
	int i = 0;
	char confsecopt[BUF_128] = {0};
	
	memset(fover->sta_status, 0, sizeof(int) * MAX_NETCHECK_LIST);
	for(i = 0; i < MAX_NETCHECK_LIST; i++)
	{	
		sprintf(confsecopt, "failover_status.@apcli-iface[%d].status", i);
		uci_get_value(confsecopt, fover->sta[i].rpstatus);
		if(0 == safe_strcmp(fover->sta[i].rpstatus, "Connected"))
			fover->sta_status[i] = CONNECTED;
		else if(0 == safe_strcmp(fover->sta[i].rpstatus, "DisConnected"))
			fover->sta_status[i] = DIS_CONNECTED;
		else
			fover->sta_status[i] = NOT_CONNECTED;	
	}
exit:
	return 0;
}

int fix_applyidx(failover_et *fover)
{
	int i = 0;
	int applyidx = 0;
	char ssid[BUF_64] = {0};
	char bssid[BUF_64] = {0};

	uci_get_value("wireless.@wifi-iface[0].ApCliSsid", ssid);
	uci_get_value("wireless.@wifi-iface[0].ApCliBssid", bssid);
	
	for(i = 0; i < MAX_NETCHECK_LIST; i++)
	{	
		if(0 == safe_strcmp(fover->sta[i].rpssid, ssid))
		{			
			if(str_not_null(bssid)){
				if(0 == safe_strcmp(fover->sta[i].rpbssid, bssid)) {
					applyidx = i;
					break;
				}	
			}else{
				applyidx = i;
				break;
			}
		}
	}
	fover->applyidx = applyidx;
	return 0;
}

int mark_connect_status(int i, int *sta_status, bool linkon)
{
	char confsecopt[BUF_128] = {0};
	int oldstatus = sta_status[i];

	if(linkon == false) {
		switch(sta_status[i])
		{
			case NOT_CONNECTED:
				sta_status[i] = DIS_CONNECTED;
				sprintf(confsecopt, "failover_status.@apcli-iface[%d].status", i);	
				uci_set_value(confsecopt, "DisConnected", true);
				break;
			case CONNECTED:
				sta_status[i] = DIS_CONNECTED;
				sprintf(confsecopt, "failover_status.@apcli-iface[%d].status", i);
				uci_set_value(confsecopt, "DisConnected", true);
				break;	
			case DIS_CONNECTED:
				break;	
		}
	} else {
		switch(sta_status[i])
		{
			case NOT_CONNECTED:
				sta_status[i] = CONNECTED;
				sprintf(confsecopt, "failover_status.@apcli-iface[%d].status", i);
				uci_set_value(confsecopt, "Connected", true);
				break;
			case CONNECTED:
				break;
			case DIS_CONNECTED:
				sta_status[i] = CONNECTED;
				sprintf(confsecopt, "failover_status.@apcli-iface[%d].status", i);
				uci_set_value(confsecopt, "Connected", true);	
				break;	
		}	
	}
	
LOG(DLOG_INFO, "applyidx=[%d] old=%d, new=%d.\n", i, oldstatus, sta_status[i]);
}

int http_init(failover_et *fover)
{
	if((fover->proto == ND_PROTO_HTTPS) && (fover->method == NULL))
	{
		#if(SSLEAY_VERSION_NUMBER < 0x1010007fL)
			OPENSSL_add_all_algorithms_conf();
			SSL_library_init();
			fover->method = (SSL_METHOD *)TLSv1_2_client_method();
		#else
			fover->method = (SSL_METHOD *)TLS_client_method();
		#endif
	}
	
	if(fover->saddr == NULL)
		fover->saddr = getHostInfo(fover->host, fover->port, PROTO_TCP);

	if(fover->clientfd <= 0) {	
printf("@@%s %d,host[%s],port[%s]\n", __FUNCTION__,__LINE__,fover->host,fover->port);		
		fover->clientfd = establishConnection(fover->saddr, HTTP_CON_TIMEOUT);
		if(fover->clientfd > 0)
		{
			if(fover->proto == ND_PROTO_HTTPS)
			{
				fover->ctx = SSL_CTX_new(fover->method);
				fover->ssl = SSL_new(fover->ctx);
				SSL_set_fd(fover->ssl, fover->clientfd);
				SSL_connect(fover->ssl);
				ShowCerts(fover->ssl);
				SSL_get_cipher(fover->ssl);	
			}
			//make_skt_nonblock(fover->clientfd);
		}
	}

	return fover->clientfd;
}

int http_close(failover_et *fover)
{
	if(fover->clientfd > 0)
	{
		if(fover->proto == ND_PROTO_HTTPS)
		{
			SSL_shutdown(fover->ssl);	
			SSL_CTX_free(fover->ctx);
			SSL_free(fover->ssl);
			fover->ctx = NULL;
			fover->ssl = NULL;
		}
		
		safe_close(fover->clientfd);
	}
}

bool http_detect(failover_et *fover)
{
	bool link = true;
	char buff[65536] = {0};

	http_init(fover);
	printf("@@clientfd = %d\n", __FUNCTION__,__LINE__,fover->clientfd);

	if(fover->clientfd == -1) 
		Err_Goto(link, false, exit);

	sprintf(buff, HTTP_GET_HEADER, fover->host, fover->port);
	if(common_write(fover->ssl, fover->clientfd, buff, strlen(buff), 0, HTTP_DT_WTIMEOUT) <= 0)
	{
		http_close(fover);
		printf("@@ERROR%s %d\n", __FUNCTION__,__LINE__);
		Err_Goto(link, false, exit);
	}
	if(common_read(fover->ssl, fover->clientfd, buff, sizeof(buff), 1, HTTP_DT_RTIMEOUT) <= 0)
	{
		http_close(fover);
		printf("@@ERROR%s %d\n", __FUNCTION__,__LINE__);
		Err_Goto(link, false, exit);
	}

exit:
	return link;
}

int detect_net(failover_et *fover)
{
	bool link = true;
	int disnet; 
	int disser;
	int clientfd = -1;
	
	disnet = get_memint(fover->disnet);
	if(disnet)
		Err_Goto(link, false, exit);
	
	disser = get_memint(fover->disser);
	if(!disser)
		Err_Goto(link, true, exit);
	
	if(str_yes_null(fover->host) || str_yes_null(fover->port))
		Err_Goto(link, true, exit);
	
	switch(fover->proto)
	{
		case ND_PROTO_HTTP:
			link = http_detect(fover);
			break;
		case ND_PROTO_HTTPS:
			link = http_detect(fover);
			break;
		case ND_PROTO_ICMP:
			//link = ping_detect(fover);
			break;
		default:
			link = false;
	}
exit:	
	return link;
}

bool transform_net(failover_et *fover)
{
	bool ret = true;
	int oriapplyidx = fover->applyidx;

	fover->applyidx = apply_netchecklist(fover->applyidx, fover->sta);
	if(fover->applyidx != oriapplyidx)
	{	
		mark_connect_status(fover->applyidx, fover->sta_status, false);
		if(safe_strcmp(fover->sta[oriapplyidx].rpproto, fover->sta[fover->applyidx].rpproto))
			network_restart();
		else
			wireless_restart();
	}

	return ret;
}

int free_fover(failover_et *fover)
{
	fover->failcnt = 0;
	http_close(fover);
	if(fover->saddr != NULL);
	{
		freeaddrinfo(fover->saddr);
		fover->saddr = NULL;
	}	
}

int main(int argc, char *argv[])
{
	time_t tm, tm1, tm2;
	bool linkon = false;
	bool enable = false;
	int sleep_time = 0;
	failover_et fover = {0};
	char ipaddr[BUF_256] = {0};
	
	while(get_ip_addr("br-lan", ipaddr))
	{
		LOG(DLOG_INFO, "network has not completed...\n");
		sleep(2);
	}
	
	sleep(NETWORK_STARTTIME);
	fover.disser = new_memint(0x4321);
	fover.disnet = new_memint(0x4323);
	
	while(true)
	{
		sleep_time = NETWORK_STARTTIME;
		enable = fover.enable;
		tm = get_modtime(FAILOVER_CONFIG);
		tm1 = get_modtime(WIRELESS_CONFIG);
		tm2 = get_modtime(NETWORK_CONFIG);
		if(fover.tm_cfg != tm)
		{
			free_fover(&fover);
			load_foverconfig(&fover);
			fix_applyidx(&fover);
printf("@@%s %d\n", __FUNCTION__,__LINE__);
			if(fover.tm_cfg)
			{
				sleep(sleep_time);
				sleep_time = 0;
			}
			fover.tm_cfg = tm;
printf("@@%s %d\n", __FUNCTION__,__LINE__);			
		}
		if(fover.tm_wirelesscfg != tm1 || fover.tm_networkcfg != tm2)
		{
			free_fover(&fover);
			fix_applyidx(&fover);
printf("@@%s %d\n", __FUNCTION__,__LINE__);			
			if((fover.tm_wirelesscfg) || (fover.tm_networkcfg))
				sleep(sleep_time);
printf("@@%s %d\n", __FUNCTION__,__LINE__);				
			fover.tm_wirelesscfg = tm1;
			fover.tm_networkcfg = tm2;
			
		}
		if(fover.tm_statuscfg != (tm = get_modtime(FAILOVER_STATUS_CONFIG)))
		{
			load_foverstatusconfig(&fover);
			fover.tm_statuscfg = tm;
		}
		if(enable != fover.enable){
			if(fover.enable == false)
			{			
				free_fover(&fover);
				continue;
			}
		} else {
			if(fover.enable == false)
			{		
				sleep(1);
				continue;
			}
		}

		linkon = detect_net(&fover);
		if(!linkon)
			fover.failcnt++;
		else
			fover.failcnt = 0;
printf("@@%s %d,proto=%d,url=%s:%s\n", __FUNCTION__,__LINE__,fover.proto,fover.host,fover.port);
		
LOG(DLOG_INFO, "@@@@ssid=%s, fover.failcnt=%d.\n", fover.sta[fover.applyidx].rpssid, fover.failcnt);		
		mark_connect_status(fover.applyidx, fover.sta_status, linkon);
		if(fover.failcnt >= fover.nckretry) {
printf("@@%s %d\n", __FUNCTION__,__LINE__);				
			free_fover(&fover);
			transform_net(&fover);
			sleep(fover.nckcyc);
		} else {
			sleep(fover.nckintv);
		}		
	}	
}

