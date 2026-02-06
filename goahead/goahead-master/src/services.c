#include "wsIntrn.h"
#include "webs.h"
#include "websSSL.h"
#include "services.h"
#include "serve.h"
#if 0
static int get_ble(ble_t *ble)
{
	int ret = 0;
	uci_get_value("bleserve.blescan.fltrssi",	ble->fltrssi);
	uci_get_value("bleserve.blescan.fltrule",	ble->fltrule);
	if(str_yes_null(ble->fltrule))
		sprintf(ble->fltrule, "mac&name&raw");	
	uci_get_value("bleserve.blescan.fltmac", 	ble->fltmac);
	uci_get_value("bleserve.blescan.fltname", 	ble->fltname);
	uci_get_value("bleserve.blescan.fltraw", 	ble->fltraw);	
	uci_get_value("bleserve.blescan.fltdup", 	ble->fltdup);
	if(str_yes_null(ble->fltdup))
		sprintf(ble->fltdup, "none");
	uci_get_value("bleserve.blescan.RawData", 	ble->RawData);
    uci_get_value("bleserve.blescan.iBeacon", 	ble->iBeacon);
	uci_get_value("bleserve.blescan.MkiBeacon", ble->MkiBeacon);
    uci_get_value("bleserve.blescan.MkiBeacon_3Axis",	ble->MkiBeacon_3Axis);
	uci_get_value("bleserve.blescan.BeaconXPro_HT", 	ble->BeaconXPro_HT);
    uci_get_value("bleserve.blescan.BeaconXPro_3Axis",	ble->BeaconXPro_3Axis);
	uci_get_value("bleserve.blescan.Eddystone_TLM",		ble->Eddystone_TLM);
    uci_get_value("bleserve.blescan.Eddystone_UID", 	ble->Eddystone_UID);
    uci_get_value("bleserve.blescan.Eddystone_URL", 	ble->Eddystone_URL);
	
	uci_get_value("bleserve.server.upformat",	ble->upformat);
	uci_get_value("bleserve.server.Uptime", 	ble->Uptime);
	uci_get_value("bleserve.server.Uptype",     ble->Uptype);
	uci_get_value("bleserve.server.Upmac",     	ble->Upmac);
	uci_get_value("bleserve.server.Uprssi", 	ble->Uprssi);
	uci_get_value("bleserve.server.Upadvtype", 	ble->Upadvtype);
	uci_get_value("bleserve.server.Upadvdata", 	ble->Upadvdata);
	uci_get_value("bleserve.server.upintv", 	ble->upintv);
	uci_get_value("bleserve.server.upunit", 	ble->upunit);
	uci_get_value("bleserve.server.usbstore", 	ble->usbstore);	

	uci_get_value("bleserve.blescan.scanintv",	ble->scanintv);
	uci_get_value("bleserve.blescan.scanwindow",ble->scanwindow);
	uci_get_value("bleserve.blescan.phytype", 	ble->phytype);
	uci_get_value("bleserve.blescan.activescan",ble->activescan);		
	return ret;
}

static int check_set_ble(ble_t *ble)
{
	int ret = -1;

	if(str_not_null(ble->fltrssi) && (atoi(ble->fltrssi) < -100 || atoi(ble->fltrssi) > 0))
		goto exit;
	
	ret = 0;
exit:
	return ret;
}

static int set_ble(ble_t *ble)
{
	int ret = -1;
	
	if(check_set_ble(ble))
		goto exit;

	uci_set_value("bleserve.blescan.fltrssi",	ble->fltrssi, false);
	uci_set_value("bleserve.blescan.fltrule",	ble->fltrule, false);
	uci_set_value("bleserve.blescan.fltmac", 	ble->fltmac, false);
	uci_set_value("bleserve.blescan.fltname", 	ble->fltname, false);
	uci_set_value("bleserve.blescan.fltraw", 	ble->fltraw, false);	
	uci_set_value("bleserve.blescan.fltdup", 	ble->fltdup, false);
	uci_set_value("bleserve.blescan.RawData", 	ble->RawData, false);
    uci_set_value("bleserve.blescan.iBeacon", 	ble->iBeacon, false);
	uci_set_value("bleserve.blescan.MkiBeacon", ble->MkiBeacon, false);
    uci_set_value("bleserve.blescan.MkiBeacon_3Axis",	ble->MkiBeacon_3Axis, false);
	uci_set_value("bleserve.blescan.BeaconXPro_HT", 	ble->BeaconXPro_HT, false);
    uci_set_value("bleserve.blescan.BeaconXPro_3Axis",	ble->BeaconXPro_3Axis, false);
	uci_set_value("bleserve.blescan.Eddystone_TLM",		ble->Eddystone_TLM, false);
    uci_set_value("bleserve.blescan.Eddystone_UID", 	ble->Eddystone_UID, false);
    uci_set_value("bleserve.blescan.Eddystone_URL", 	ble->Eddystone_URL, true);
	
	uci_set_value("bleserve.server.upformat",	ble->upformat, false);
	uci_set_value("bleserve.server.Uptime", 	ble->Uptime, false);
	uci_set_value("bleserve.server.Uptype",     ble->Uptype, false);
	uci_set_value("bleserve.server.Upmac",     	ble->Upmac, false);
	uci_set_value("bleserve.server.Uprssi", 	ble->Uprssi, false);
	uci_set_value("bleserve.server.Upadvtype", 	ble->Upadvtype, false);
	uci_set_value("bleserve.server.Upadvdata", 	ble->Upadvdata, false);
	uci_set_value("bleserve.server.upintv", 	ble->upintv, false);
	uci_set_value("bleserve.server.upunit", 	ble->upunit, false);
	uci_set_value("bleserve.server.usbstore", 	ble->usbstore, false);	

	uci_set_value("bleserve.blescan.scanintv",	ble->scanintv, false);
	uci_set_value("bleserve.blescan.scanwindow",ble->scanwindow, false);
	uci_set_value("bleserve.blescan.phytype", 	ble->phytype, false);
	uci_set_value("bleserve.blescan.activescan",ble->activescan, true);

	safe_system("/etc/init.d/bleserve restart", 1);
	ret = 0;
exit:	
	return ret;	
}

static int get_service(service_t *sv)
{
	int ret = 0;
	char *p = NULL;
	http_st *http = &sv->http;
	mqtt_st *mqtt = &sv->mqtt;
	tcp_st *tcp = &sv->tcp;
	udp_st *udp = &sv->udp;	
	char value[BUF_256] = {0};
	
	uci_get_value("bleserve.server.type", sv->accessmode);

	uci_get_value("bleserve.mqtt.type", mqtt->proto);
	uci_get_value("bleserve.mqtt.host", mqtt->inter_host);
	uci_get_value("bleserve.mqtt.port", mqtt->inter_port);
	if(str_not_null(mqtt->inter_host) && str_not_null(mqtt->inter_port))
		sprintf(mqtt->url, "%s:%s", mqtt->inter_host, mqtt->inter_port);
	uci_get_value("bleserve.mqtt.username", mqtt->username);
	uci_get_value("bleserve.mqtt.password", mqtt->password);	
	sprintf(mqtt->proxyproto, "socks5h");
	uci_get_value("bleserve.mqtt.proxyhost", mqtt->inter_proxyhost);
	uci_get_value("bleserve.mqtt.proxyport", mqtt->inter_proxyport);
	uci_get_value("bleserve.mqtt.proxyusername", mqtt->inter_proxyusername);
	uci_get_value("bleserve.mqtt.proxypassword", mqtt->inter_proxyusername);
	if(str_not_null(mqtt->inter_proxyhost) && str_not_null(mqtt->inter_proxyport))
	{
		if(str_not_null(mqtt->inter_proxyusername)) {
			if(str_not_null(mqtt->inter_proxypassword))
				sprintf(mqtt->proxyurl, "%s:%s@%s:%s", mqtt->inter_proxyusername, mqtt->inter_proxypassword, mqtt->inter_proxyhost, mqtt->inter_proxyport);
			else
				sprintf(mqtt->proxyurl, "%s@%s:%s", mqtt->inter_proxyusername, mqtt->inter_proxyhost, mqtt->inter_proxyport);
		} else {
			sprintf(mqtt->proxyurl, "%s:%s", mqtt->inter_proxyhost, mqtt->inter_proxyport);
		}
	}
	uci_get_value("bleserve.mqtt.certtype", mqtt->certtype);
	if(str_yes_null(mqtt->certtype))
		strcpy(mqtt->certtype, "SE_SIGN");
	uci_get_value("bleserve.mqtt.certfrom", mqtt->certfrom);
	if(str_yes_null(mqtt->certfrom))
		strcpy(mqtt->certfrom, "web");
	uci_get_value("bleserve.mqtt.certurl", mqtt->certurl);
	uci_get_value("bleserve.mqtt.cacertFile", mqtt->cacertFile);
	uci_get_value("bleserve.mqtt.caFile", mqtt->caFile);
	uci_get_value("bleserve.mqtt.clientcertFile", mqtt->clientcertFile);
	uci_get_value("bleserve.mqtt.clientkeyFile", mqtt->clientkeyFile);
	
	uci_get_value("bleserve.mqtt.clientid", mqtt->clientid);
	uci_get_value("bleserve.mqtt.qos",  mqtt->qos);

  	uci_get_value("bleserve.mqtt.scanpubtopic", mqtt->scanpubtopic);
	uci_get_value("bleserve.mqtt.rpcPubTop", mqtt->rpcPubTop);
	uci_get_value("bleserve.mqtt.rpcSubTop", mqtt->rpcSubTop);
	uci_get_value("bleserve.mqtt.communPubTop", mqtt->communPubTop);
	uci_get_value("bleserve.mqtt.communSubTop", mqtt->communSubTop);
	
	uci_get_value("bleserve.mqtt.keepalive",mqtt->heartbeat);
    uci_get_value("bleserve.mqtt.contimeout", mqtt->contimeout);
	
	uci_get_value("bleserve.mqtt.sca",  mqtt->sca);		
	uci_get_value("bleserve.mqtt.ca",   mqtt->ca);	
	uci_get_value("bleserve.mqtt.cert", mqtt->cert);	
	uci_get_value("bleserve.mqtt.key",  mqtt->key);

	uci_get_value("bleserve.http.url",      http->inter_url);
	if(NULL != (p = strchr(http->inter_url, ':'))) {
		*p++='\0';
		*p++='\0';
		*p++='\0';
		sprintf(http->proto, http->inter_url);
		sprintf(http->url, p);
	} else {
		sprintf(http->proto, "http");
	}
	uci_get_value("bleserve.http.username", http->username);
	uci_get_value("bleserve.http.password", http->password);

	sprintf(tcp->proto, "tcp");
	uci_get_value("bleserve.tcp.host",     tcp->inter_host);
	uci_get_value("bleserve.tcp.port",     tcp->inter_port);
	if(str_not_null(tcp->inter_host) && str_not_null(tcp->inter_port))
		sprintf(tcp->url, "%s:%s", tcp->inter_host, tcp->inter_port);

	sprintf(udp->proto, "udp");
	uci_get_value("bleserve.udp.host",     udp->inter_host);
	uci_get_value("bleserve.udp.port",     udp->inter_port);
	if(str_not_null(udp->inter_host) && str_not_null(udp->inter_port))
		sprintf(udp->url, "%s:%s", udp->inter_host, udp->inter_port);

	if(get_custom_enable())
	{
		int i = 0;
		for(i = 0; (i < MAX_UCI) && str_not_null(sv->uci[i]); i++)
		{
			uci_get_value(sv->uci[i], value);
			strcat(sv->uci[i],"=");
			strcat(sv->uci[i],value);
		}
	}
	
	return ret;
}
static int prev_set_service(service_t *sv)
{
	int ret = -1;
	char *p = NULL;
	char *port = NULL;
	mqtt_st *mqtt = &sv->mqtt;
	http_st *http = &sv->http;
	tcp_st *tcp = &sv->tcp;
	udp_st *udp = &sv->udp;

	if(0 == safe_strcasecmp(sv->accessmode, "MQTT")) {
		if(NULL == (port = strchr(mqtt->url,':')))
			goto exit;
		*port++ = '\0';
		safe_strcpy(mqtt->inter_host, mqtt->url);
		safe_strcpy(mqtt->inter_port, port);
		if(str_not_null(mqtt->proxyurl)) {
			p = strchr(mqtt->proxyurl, '@');
			if(p == NULL){
				if(NULL == (port = strchr(mqtt->proxyurl,':')))
					goto exit;
				*port++ = '\0';
				safe_strcpy(mqtt->inter_proxyhost, mqtt->proxyurl);
				safe_strcpy(mqtt->inter_proxyport, port);
			} else {
				char *proxyhostport = NULL;
				char *proxyuserpwd = NULL;
				*p++ = '\0';
				proxyhostport = p;
				proxyuserpwd = mqtt->proxyurl;
				if(NULL == (p = strchr(proxyuserpwd,':'))){
					safe_strcpy(mqtt->inter_proxyusername, proxyuserpwd);
				} else {
					*p++ = '\0';
					safe_strcpy(mqtt->inter_proxyusername, proxyuserpwd);
					safe_strcpy(mqtt->inter_proxypassword, p);
				}
				if(NULL == (port = strchr(proxyhostport,':')))
					goto exit;
				*port++ = '\0';
				safe_strcpy(mqtt->inter_proxyhost, proxyhostport);
				safe_strcpy(mqtt->inter_proxyport, port);
			}
		}	
	} else if(0 == safe_strcasecmp(sv->accessmode, "HTTP")) {
		snprintf(http->inter_url, sizeof(http->inter_url), "%s://%s", http->proto, http->url);
	} else if(0 == safe_strcasecmp(sv->accessmode, "TCP")) {
		if(NULL == (port = strchr(tcp->url,':')))
			goto exit;
		*port++ = '\0';
		safe_strcpy(tcp->inter_host, tcp->url);
		safe_strcpy(tcp->inter_port, port);
	} else if(0 == safe_strcasecmp(sv->accessmode, "UDP")) {
		if(NULL == (port = strchr(udp->url,':')))
			goto exit;
		*port++ = '\0';
		safe_strcpy(udp->inter_host, udp->url);
		safe_strcpy(udp->inter_port, port);
	}else{
		goto exit;
	}
	ret = 0;
exit:
	return ret;
}

static int check_set_service(service_t *sv)
{
	int ret = -1;
	http_st *http = &sv->http;
	mqtt_st *mqtt = &sv->mqtt;	
	tcp_st *tcp = &sv->tcp;
	udp_st *udp = &sv->udp;
	if(0 == safe_strcasecmp(sv->accessmode, "MQTT")) {
		if(string_match(mqtt->inter_host, DOMAIN_PATTERN) && !check_ip(mqtt->inter_host))
		    goto exit;
		if((atoi(mqtt->inter_port) <= 1) || (atoi(mqtt->inter_port) > 65535))
			goto exit;

		if(str_not_null(mqtt->proxyurl))
		{
			if(string_match(mqtt->inter_proxyhost, DOMAIN_PATTERN) && !check_ip(mqtt->inter_proxyhost))
		    	goto exit;
			if((atoi(mqtt->inter_proxyport) <= 1) || (atoi(mqtt->inter_proxyport) > 65535))
				goto exit;
		}
		if(0 == safe_strcasecmp(mqtt->proto, "ssl")) {
			if(0 == safe_strcasecmp(mqtt->certfrom, "web")){
				if(0 == safe_strcasecmp(mqtt->certtype, "CA_CERT")) {
					if( access(FILE_SCA, F_OK) )
						goto exit;
				} else if(0 == safe_strcasecmp(mqtt->certtype, "CA_SIGN")) {
				} else if(0 == safe_strcasecmp(mqtt->certtype, "SE_SIGN")) {
					if( access(FILE_CA, F_OK) || \
	    			    access(FILE_CERT, F_OK) || \
	    			    access(FILE_KEY, F_OK) )
				        goto exit;
				} else {
				        goto exit;
				}
			} else if(0 == safe_strcasecmp(mqtt->certfrom, "usb")) {
				if(0 == safe_strcasecmp(mqtt->certtype, "CA_CERT")) {
					if(str_yes_null(mqtt->cacertFile))
						goto exit;
				} else if(0 == safe_strcasecmp(mqtt->certtype, "CA_SIGN")) {
				} else if(0 == safe_strcasecmp(mqtt->certtype, "SE_SIGN")) {
					if(str_yes_null(mqtt->caFile) || str_yes_null(mqtt->clientcertFile) || str_yes_null(mqtt->clientkeyFile))
						goto exit;
				} else {
				        goto exit;
				}
			} else if(0 == safe_strcasecmp(mqtt->certfrom, "hfs")) {
				if(string_match(mqtt->certurl, HTTP_URL_PATTERN))
					goto exit; 
				if(0 == safe_strcasecmp(mqtt->certtype, "CA_CERT")) {
					if(str_yes_null(mqtt->cacertFile))
						goto exit;
				} else if(0 == safe_strcasecmp(mqtt->certtype, "CA_SIGN")) {
				} else if(0 == safe_strcasecmp(mqtt->certtype, "SE_SIGN")) {
					if(str_yes_null(mqtt->caFile) || str_yes_null(mqtt->clientcertFile) || str_yes_null(mqtt->clientkeyFile))
						goto exit;
				} else {
				        goto exit;
				}
			} else {
				goto exit;
			}
		} else if(0 == safe_strcasecmp(mqtt->proto, "tcp")) {
		} else {
		    goto exit;
		}
		if(str_yes_null(mqtt->scanpubtopic))
			goto exit;
		if((atoi(mqtt->heartbeat) < 5) || (atoi(mqtt->contimeout) < 0))
			goto exit;
	}else if(0 == safe_strcasecmp(sv->accessmode, "HTTP")) {
		if(string_match(http->inter_url, HTTP_URL_PATTERN))
			goto exit;    
	} else if(0 == safe_strcasecmp(sv->accessmode, "TCP")) {
		if(string_match(tcp->inter_host, DOMAIN_PATTERN) && !check_ip(tcp->inter_host))
	    	goto exit;
	} else if(0 == safe_strcasecmp(sv->accessmode, "UDP")) {
		if(string_match(udp->inter_host, DOMAIN_PATTERN) && !check_ip(udp->inter_host))
	    	goto exit;
	} else{
        goto exit;
	}
	
	ret = 0;
exit:
	return ret;
}
static int set_service(service_t *sv)
{
	int ret = -1;
	http_st *http = &sv->http;
	mqtt_st *mqtt = &sv->mqtt;	
	tcp_st *tcp = &sv->tcp;
	udp_st *udp = &sv->udp;
	char path[BUF_128] = {0};

	if(prev_set_service(sv))
		goto exit;
	if(check_set_service(sv))
		goto exit;
	
	if(0 == safe_strcasecmp(sv->accessmode, "MQTT")){
    	if(0 == safe_strcasecmp(mqtt->proto, "ssl"))
    	{
    		if(0 == safe_strcasecmp(mqtt->certfrom, "web")){
				if(0 == safe_strcasecmp(mqtt->certtype, "SE_SIGN"))
				{
	    			if((access(FILE_CA, F_OK) == 0) \
	    			&& (access(FILE_CERT, F_OK) == 0) \
	    			&& (access(FILE_KEY, F_OK) == 0)){
						if(str_not_null(mqtt->ca))
							uci_set_value("bleserve.mqtt.ca",   mqtt->ca, false);
						if(str_not_null(mqtt->cert))
							uci_set_value("bleserve.mqtt.cert", mqtt->cert, false);
						if(str_not_null(mqtt->key))
							uci_set_value("bleserve.mqtt.key",  mqtt->key, false);
	    			}else{
	    			    remove(FILE_CA);
	    				remove(FILE_CERT);
	    				remove(FILE_KEY);
	    				goto exit;
	    			}
				} else if(0 == safe_strcasecmp(mqtt->certtype, "CA_CERT")) {
					if(access(FILE_SCA, F_OK) == 0)
					{
						printf("sca=%s.\n", mqtt->sca);
						if(str_not_null(mqtt->sca))
	    					uci_set_value("bleserve.mqtt.sca",   mqtt->sca, false);
					}
				}
    		} else if(0 == safe_strcasecmp(mqtt->certfrom, "usb")) {
				
				if(0 == safe_strcasecmp(mqtt->certtype, "SE_SIGN"))
				{
					char usb_ca[BUF_256] = {0};
					char usb_clientcert[BUF_256] = {0};
					char usb_clientkey[BUF_256] = {0};
					if(!usb_file(usb_ca, mqtt->caFile))
						Err_Goto(ret, 1, exit);
					if(!usb_file(usb_clientcert, mqtt->clientcertFile))
						Err_Goto(ret, 1, exit);
					if(!usb_file(usb_clientkey, mqtt->clientkeyFile))
						Err_Goto(ret, 1, exit);
					copy(usb_ca, FILE_CA, 0);
					copy(usb_clientcert, FILE_CERT, 0);
					copy(usb_clientkey, FILE_KEY, 0);

					uci_set_value("bleserve.mqtt.ca",   mqtt->caFile, false);
					uci_set_value("bleserve.mqtt.cert", mqtt->clientcertFile, false);
					uci_set_value("bleserve.mqtt.key",  mqtt->clientkeyFile, false);
				}else if(0 == safe_strcasecmp(mqtt->certtype, "CA_CERT")) {
					char usb_sca[BUF_256] = {0};
					if(!usb_file(usb_sca, mqtt->cacertFile))
						Err_Goto(ret, 1, exit);
					move(usb_sca, FILE_SCA, 0);
					uci_set_value("bleserve.mqtt.sca",   mqtt->cacertFile, false);
				}
			} else if(0 == safe_strcasecmp(mqtt->certfrom, "hfs")) {
				char hfs_url[BUF_256] = {0};
				if(access("/tmp/hfs", F_OK) == 0)
					system("rm -rf /tmp/hfs/*");
				else
					mkdir("/tmp/hfs", S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);
				if(0 == safe_strcasecmp(mqtt->certtype, "SE_SIGN"))
				{
					snprintf(hfs_url, BUF_256, "%s/%s", mqtt->certurl, mqtt->caFile);
					if (0 != wget(hfs_url, "/tmp/hfs", mqtt->caFile)) {
						Err_Goto(ret, 2, exit);
					}
					snprintf(hfs_url, BUF_256, "%s/%s", mqtt->certurl, mqtt->clientcertFile);
					if (0 != wget(hfs_url, "/tmp/hfs", mqtt->clientcertFile)) {
						Err_Goto(ret, 2, exit);
					}
					snprintf(hfs_url, BUF_256, "%s/%s", mqtt->certurl, mqtt->clientkeyFile);
					if (0 != wget(hfs_url, "/tmp/hfs", mqtt->clientkeyFile)) {
						Err_Goto(ret, 2, exit);
					}
					snprintf(hfs_url, BUF_256, "/tmp/hfs/%s", mqtt->caFile);
					move(hfs_url, FILE_CA, 0);
					snprintf(hfs_url, BUF_256, "/tmp/hfs/%s", mqtt->clientcertFile);
					move(hfs_url, FILE_CERT, 0);
					snprintf(hfs_url, BUF_256, "/tmp/hfs/%s", mqtt->clientkeyFile);
					move(hfs_url, FILE_KEY, 0);
					uci_set_value("bleserve.mqtt.ca",   mqtt->caFile, false);
					uci_set_value("bleserve.mqtt.cert", mqtt->clientcertFile, false);
					uci_set_value("bleserve.mqtt.key",  mqtt->clientkeyFile, false);
				}else if(0 == safe_strcasecmp(mqtt->certtype, "CA_CERT")) {
					snprintf(hfs_url, BUF_256, "%s/%s", mqtt->certurl, mqtt->cacertFile);
					if (0 != wget(hfs_url, "/tmp/hfs", mqtt->cacertFile)) {
						Err_Goto(ret, 2, exit);
					}
					snprintf(hfs_url, BUF_256, "/tmp/hfs/%s", mqtt->cacertFile);
					move(hfs_url, FILE_SCA, 0);
					uci_set_value("bleserve.mqtt.sca",   mqtt->cacertFile, false);
				}
    		}
    	}			

    	uci_set_value("bleserve.mqtt.type", mqtt->proto, false);
    	uci_set_value("bleserve.mqtt.host", mqtt->inter_host, false);
    	uci_set_value("bleserve.mqtt.port", mqtt->inter_port, false);
    	uci_set_value("bleserve.mqtt.username", mqtt->username, false);
    	uci_set_value("bleserve.mqtt.password", mqtt->password, false);
    	uci_set_value("bleserve.mqtt.proxyhost", mqtt->inter_proxyhost, false);
    	uci_set_value("bleserve.mqtt.proxyport", mqtt->inter_proxyport, false);
    	uci_set_value("bleserve.mqtt.proxyusername", mqtt->inter_proxyusername, false);
    	uci_set_value("bleserve.mqtt.proxypassword", mqtt->inter_proxypassword, false);
		
		uci_set_value("bleserve.mqtt.certtype", mqtt->certtype, false);
		uci_set_value("bleserve.mqtt.certfrom", mqtt->certfrom, false);
		uci_set_value("bleserve.mqtt.certurl", mqtt->certurl, false);
		uci_set_value("bleserve.mqtt.cacertFile", mqtt->cacertFile, false);
		uci_set_value("bleserve.mqtt.caFile", mqtt->caFile, false);
		uci_set_value("bleserve.mqtt.clientcertFile", mqtt->clientcertFile, false);
		uci_set_value("bleserve.mqtt.clientkeyFile", mqtt->clientkeyFile, false);
	
    	uci_set_value("bleserve.mqtt.clientid", mqtt->clientid, false);
    	uci_set_value("bleserve.mqtt.qos",  mqtt->qos, false);

    	uci_set_value("bleserve.mqtt.scanpubtopic", mqtt->scanpubtopic, false);
    	uci_set_value("bleserve.mqtt.rpcPubTop", mqtt->rpcPubTop, false);
    	uci_set_value("bleserve.mqtt.rpcSubTop", mqtt->rpcSubTop, false);
    	uci_set_value("bleserve.mqtt.communPubTop", mqtt->communPubTop, false);
    	uci_set_value("bleserve.mqtt.communSubTop", mqtt->communSubTop, false);
		
    	uci_set_value("bleserve.mqtt.keepalive",mqtt->heartbeat, false);
	    uci_set_value("bleserve.mqtt.contimeout", mqtt->contimeout, false);
	}else if (0 == safe_strcasecmp(sv->accessmode, "HTTP")) { 
		uci_set_value("bleserve.http.url",      http->inter_url, false);
    	uci_set_value("bleserve.http.username", http->username, false);
    	uci_set_value("bleserve.http.password", http->password, false);
	}else if (0 == safe_strcasecmp(sv->accessmode, "TCP")) { 
		uci_set_value("bleserve.tcp.host",     tcp->inter_host, false);
		uci_set_value("bleserve.tcp.port",     tcp->inter_port, false);
	}else if (0 == safe_strcasecmp(sv->accessmode, "UDP")) { 
		uci_set_value("bleserve.udp.host",     udp->inter_host, false);
		uci_set_value("bleserve.udp.port",     udp->inter_port, false);
	} else {
	    goto exit;
    }
	uci_set_value("bleserve.server.type", sv->accessmode, false);		
    uci_commit_config("bleserve");
	if(get_custom_enable())
	{
		int i = 0;
		char *key = NULL;
		char *value = NULL;
		for(i = 0; (i < MAX_UCI) && str_not_null(sv->uci[i]); i++)
		{
			value = strchr(sv->uci[i], '=');
			if(value == NULL) continue;
			key = sv->uci[i];
			*(value++) = '\0';
			uci_set_value(key, value, true);
		}
	}	
	safe_system("/etc/init.d/bleserve restart", 1);
	
	if(get_custom_enable() && str_not_null(sv->shell))
		safe_system(sv->shell, 1);
	
	ret = 0;
exit:	
	return ret;	
}
#endif

static void FormGetBle(webs_t wp, char_t *path, char_t *query)
{
	int ret = 0;
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";
    ble_t ble = {0};
	
	if (0 != (ret = get_ble(&ble))) {
        LOG(DLOG_ERR, "get_service failed!\n");
        goto exit;
    }

exit:
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg,"invalid param.");
	}		
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",         2,
                        V_INT, "code",          code,
                        V_STR, "msg",           resp_msg,
                        V_OBJ, "data",          12,
						V_STR, "upintv",    	ble.upintv,
                        V_STR, "upformat",    	ble.upformat,
                        V_STR, "maxdata",	    ble.maxdata,
                        V_SMI, "Uptime",     	ble.Uptime,
						V_SMI, "Uptype",     	ble.Uptype,
						V_SMI, "Upconnectable", ble.Upconnectable,
						V_SMI, "Upadvdata",   	ble.Upadvdata,
						V_SMI, "Upscancount",   ble.Upscancount,
						V_SMI, "usbstore",   	ble.usbstore,
						V_STR, "onlineintv",    ble.onlineintv,
						V_STR, "phytype",     	ble.phytype,
						V_SMI, "activescan",    ble.activescan);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}

static void FormSetBle(webs_t wp, char_t *path, char_t *query)
{	
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
    ble_t   ble = {0};
	
	if (0 != (ret = Prase_Json_String(query,    12,
						V_STR, "upintv",      	ble.upintv,
						V_STR, "upformat",      ble.upformat,
						V_STR, "maxdata",      	ble.maxdata,
						V_IMS, "Uptime",      	ble.Uptime,
						V_IMS, "Uptype",      	ble.Uptype,
						V_IMS, "Upconnectable", ble.Upconnectable,
						V_IMS, "Upadvdata",     ble.Upadvdata,
                        V_IMS, "Upscancount",   ble.Upscancount,
                        V_IMS, "usbstore",      ble.usbstore,
                        V_STR, "onlineintv",    ble.onlineintv,
                        V_STR, "phytype",   	ble.phytype,
                        V_IMS, "activescan",    ble.activescan)))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	
	if (0 != (ret = set_ble(&ble))) {
        LOG(DLOG_ERR, "set_ble failed!\n");
        goto exit;
    }
	
exit:
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg,"invalid param.");
	} else {
        safe_system("sleep 1 && /etc/init.d/bleserve restart && /etc/init.d/ble2 restart &", 1);
	}
    out = Create_Json_String(&len, 1,
	                        V_OBJ, "state", 2,
                            V_INT, "code",  code,
                            V_STR, "msg",   resp_msg);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;	
}

static void FormGetBleFilter(webs_t wp, char_t *path, char_t *query)
{
	int ret = 0;
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";
    ble_filter_t filter = {0};
	
	if (0 != (ret = get_ble_filter(&filter))) {
        LOG(DLOG_ERR, "get_ble_filter failed!\n");
        goto exit;
    }

exit:
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg,"invalid param.");
	}		
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",                 2,
                        V_INT, "code",                  code,
                        V_STR, "msg",                   resp_msg,
                        V_OBJ, "data",                  18,
						V_STR, "fltrssi",      	        filter.fltrssi,
						V_STR, "fltmac",      	        filter.fltmac,
						V_STR, "fltname",      	        filter.fltname,
						V_STR, "fltrule",      	        filter.fltrule,
						V_STR, "fltdup",      	        filter.fltdup,
   						V_OBJ, "ibeacon",               6,
                        V_SMI, "enable",                filter.ibeacon.enable,
                        V_STR, "uuid",                  filter.ibeacon.uuid,
                        V_SMI, "min_major",             filter.ibeacon.min_major,
                        V_SMI, "max_major",             filter.ibeacon.max_major,
                        V_SMI, "min_minor",             filter.ibeacon.min_minor,
                        V_SMI, "max_minor",             filter.ibeacon.max_minor,
   						V_OBJ, "Eddystone_UID",         3,
                        V_SMI, "enable",                filter.eddystone_uid.enable,
                        V_STR, "namespace",             filter.eddystone_uid.namesp,
                        V_STR, "instance",              filter.eddystone_uid.instance,
   						V_OBJ, "Eddystone_TLM",         2,
                        V_SMI, "enable",                filter.eddystone_tlm.enable,
                        V_SMI, "version",               filter.eddystone_tlm.version,
   						V_OBJ, "Eddystone_URL",         2,
                        V_SMI, "enable",                filter.eddystone_url.enable,
                        V_STR, "url",                   filter.eddystone_url.url,
   						V_OBJ, "bxp_button",            5,
                        V_SMI, "enable",                filter.bxp_button.enable,
                        V_SMI, "single_press",          filter.bxp_button.single_press,
                        V_SMI, "double_press",          filter.bxp_button.double_press,
                        V_SMI, "long_press",            filter.bxp_button.long_press,
                        V_SMI, "abnormal_inactivity",   filter.bxp_button.abnormal_inactivity,
   						V_OBJ, "bxp_tag",               2,
                        V_SMI, "enable",                filter.bxp_tag.enable,
                        V_STR, "tag_id",                filter.bxp_tag.id,
                        V_OBJ, "mk_pir",                9,
                        V_SMI, "enable",                filter.mk_pir.enable,
                        V_SMI, "delay_response_status", filter.mk_pir.delay_response_status,
                        V_SMI, "door_status",           filter.mk_pir.door_status,
                        V_SMI, "sensor_sensitivity",    filter.mk_pir.sensor_sensitivity,
                        V_SMI, "sensor_detection_status", filter.mk_pir.sensor_detection_status,
                        V_SMI, "min_major",             filter.mk_pir.min_major,
                        V_SMI, "max_major",             filter.mk_pir.max_major,
                        V_SMI, "min_minor",             filter.mk_pir.min_minor,
                        V_SMI, "max_minor",             filter.mk_pir.max_minor,
   						V_OBJ, "mk_tof",                2,
                        V_SMI, "enable",                filter.mk_tof.enable,
                        V_STR, "mfg_code",              filter.mk_tof.mfg_code,
   						V_OBJ, "mk_nano",               3,
                        V_SMI, "enable",                filter.mk_nano.enable,
                        V_STR, "mfg_code",              filter.mk_nano.mf_id,
                        V_SMI, "adv_type",              filter.mk_nano.adv_type,
   						V_OBJ, "bxp_deviceinfo",        1,
                        V_SMI, "enable",                filter.bxp_deviceinfo.enable,
   						V_OBJ, "bxp_acc",               1,
                        V_SMI, "enable",                filter.bxp_acc.enable,
   						V_OBJ, "bxp_th",                1,
                        V_SMI, "enable",                filter.bxp_th.enable,
   						V_OBJ, "unknown",               2,
   						V_SMI, "enable",                filter.unknown.enable,
                        V_STR, "raw",                   filter.unknown.raw
                        );
	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}


static void FormSetBleFilter(webs_t wp, char_t *path, char_t *query)
{	
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
    ble_filter_t   filter = {0};
	
	if (0 != (ret = Prase_Json_String(query,    18,
						V_STR, "fltrssi",      	        filter.fltrssi,
						V_STR, "fltmac",      	        filter.fltmac,
						V_STR, "fltname",      	        filter.fltname,
						V_STR, "fltrule",      	        filter.fltrule,
						V_STR, "fltdup",      	        filter.fltdup,
   						V_OBJ, "ibeacon",               6,
                        V_IMS, "enable",                filter.ibeacon.enable,
                        V_STR, "uuid",                  filter.ibeacon.uuid,
                        V_IMS, "min_major",             filter.ibeacon.min_major,
                        V_IMS, "max_major",             filter.ibeacon.max_major,
                        V_IMS, "min_minor",             filter.ibeacon.min_minor,
                        V_IMS, "max_minor",             filter.ibeacon.max_minor,
   						V_OBJ, "Eddystone_UID",         3,
                        V_IMS, "enable",                filter.eddystone_uid.enable,
                        V_STR, "namespace",             filter.eddystone_uid.namesp,
                        V_STR, "instance",              filter.eddystone_uid.instance,
   						V_OBJ, "Eddystone_TLM",         2,
                        V_IMS, "enable",                filter.eddystone_tlm.enable,
                        V_IMS, "version",               filter.eddystone_tlm.version,
   						V_OBJ, "Eddystone_URL",         2,
                        V_IMS, "enable",                filter.eddystone_url.enable,
                        V_STR, "url",                   filter.eddystone_url.url,
   						V_OBJ, "bxp_button",            5,
                        V_IMS, "enable",                filter.bxp_button.enable,
                        V_IMS, "single_press",          filter.bxp_button.single_press,
                        V_IMS, "double_press",          filter.bxp_button.double_press,
                        V_IMS, "long_press",            filter.bxp_button.long_press,
                        V_IMS, "abnormal_inactivity",   filter.bxp_button.abnormal_inactivity,
   						V_OBJ, "bxp_tag",               2,
                        V_IMS, "enable",                filter.bxp_tag.enable,
                        V_STR, "tag_id",                filter.bxp_tag.id,
                        V_OBJ, "mk_pir",                9,
                        V_IMS, "enable",                filter.mk_pir.enable,
                        V_IMS, "delay_response_status", filter.mk_pir.delay_response_status,
                        V_IMS, "door_status",           filter.mk_pir.door_status,
                        V_IMS, "sensor_sensitivity",    filter.mk_pir.sensor_sensitivity,
                        V_IMS, "sensor_detection_status", filter.mk_pir.sensor_detection_status,
                        V_IMS, "min_major",             filter.mk_pir.min_major,
                        V_IMS, "max_major",             filter.mk_pir.max_major,
                        V_IMS, "min_minor",             filter.mk_pir.min_minor,
                        V_IMS, "max_minor",             filter.mk_pir.max_minor,
   						V_OBJ, "mk_tof",                2,
                        V_IMS, "enable",                filter.mk_tof.enable,
                        V_STR, "mfg_code",              filter.mk_tof.mfg_code,
   						V_OBJ, "mk_nano",               3,
                        V_IMS, "enable",                filter.mk_nano.enable,
                        V_STR, "mfg_code",              filter.mk_nano.mf_id,
                        V_IMS, "adv_type",              filter.mk_nano.adv_type,
   						V_OBJ, "bxp_deviceinfo",        1,
                        V_IMS, "enable",                filter.bxp_deviceinfo.enable,
   						V_OBJ, "bxp_acc",               1,
                        V_IMS, "enable",                filter.bxp_acc.enable,
   						V_OBJ, "bxp_th",                1,
                        V_IMS, "enable",                filter.bxp_th.enable,
   						V_OBJ, "unknown",               2,
   						V_IMS, "enable",                filter.unknown.enable,
                        V_STR, "raw",                   filter.unknown.raw)))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	
	if (0 != (ret = set_ble_filter(&filter))) {
        LOG(DLOG_ERR, "set_ble failed!\n");
        goto exit;
    }
	
exit:
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg,"invalid param.");
	} else {
		delay_bleserve_restart();	
	}
    out = Create_Json_String(&len, 1,
	                        V_OBJ, "state", 2,
                            V_INT, "code",  code,
                            V_STR, "msg",   resp_msg);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;	
}
static void FormGetBleAdv(webs_t wp, char_t *path, char_t *query)
{
	int ret = 0;
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";
    ble_adv_t adv = {0};
	
	if (0 != (ret = get_ble_adv(&adv))) {
        LOG(DLOG_ERR, "get_ble_adv failed!\n");
        goto exit;
    }

exit:
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg,"invalid param.");
	}		
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",                 2,
                        V_INT, "code",                  code,
                        V_STR, "msg",                   resp_msg,
                        V_OBJ, "data",                  7,
                        V_SMI, "enable",                adv.enable,
                        V_STR, "uuid",                  adv.uuid,
                        V_SMI, "minor",                 adv.minor,
                        V_SMI, "major",                 adv.major,
                        V_SMI, "rssi",                  adv.rssi,
                        V_SMI, "adv_interval",          adv.adv_interval,
                        V_SMI, "tx_power_seq",          adv.tx_power_seq
                        );
	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}


static void FormSetBleAdv(webs_t wp, char_t *path, char_t *query)
{	
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
    ble_adv_t   adv = {0};
	
	if (0 != (ret = Prase_Json_String(query,    7,
                        V_IMS, "enable",                adv.enable,
                        V_STR, "uuid",                  adv.uuid,
                        V_IMS, "minor",                 adv.minor,
                        V_IMS, "major",                 adv.major,
                        V_IMS, "rssi",                  adv.rssi,
                        V_IMS, "adv_interval",          adv.adv_interval,
                        V_IMS, "tx_power_seq",          adv.tx_power_seq)))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	
	if (0 != (ret = set_ble_adv(&adv))) {
        LOG(DLOG_ERR, "set_ble_adv failed!\n");
        goto exit;
    }
	
exit:
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg,"invalid param.");
	} else {
		delay_bleserve_restart();
	}
    out = Create_Json_String(&len, 1,
	                        V_OBJ, "state", 2,
                            V_INT, "code",  code,
                            V_STR, "msg",   resp_msg);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;	
}

static void FormGetService(webs_t wp, char_t *path, char_t *query)
{
	int arr = 0;
	int ret = 0;
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";
    service_t sv = {0};
	
	if (0 != (ret = get_service(&sv))) {
        LOG(DLOG_ERR, "get_service failed!\n");
        goto exit;
    }

exit:	
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg,"invalid param.");
	}

    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",         2,
                        V_INT, "code",          code,
                        V_STR, "msg",           resp_msg,
                        V_OBJ, "data",          3,
                        V_STR, "accessmode",    strupper(sv.accessmode),
                        V_OBJ, "mqtt",          24,
						V_STR, "mqttproto", 	sv.mqtt.proto,
						V_STR, "mqtturl",		sv.mqtt.inter_host,
						V_STR, "mqttport",		sv.mqtt.inter_port,
						V_STR, "clientid",		sv.mqtt.clientid,
						V_STR, "cleansession",	sv.mqtt.clean_session,
						V_STR, "keepalive",	    sv.mqtt.keepalive,
						V_STR, "mqttusername",	sv.mqtt.username,
						V_STR, "mqttpassword",	sv.mqtt.password,
						V_STR, "scanpubtopic",	sv.mqtt.scanpubtopic,
						V_STR, "scanpubqos",	sv.mqtt.scanpubqos,
						V_STR, "rpcPubTop", 	sv.mqtt.rpcPubTop,
						V_STR, "rpcSubTop", 	sv.mqtt.rpcSubTop,
						V_STR, "communPubTop",	sv.mqtt.communPubTop,  
						V_STR, "communSubTop",	sv.mqtt.communSubTop,
						V_STR, "rpcQos",	    sv.mqtt.rpcQos,
						V_STR, "certtype",		strupper(sv.mqtt.certtype), 
                        V_STR, "sca",           sv.mqtt.sca,
                        V_STR, "ca",            sv.mqtt.ca,
                        V_STR, "cert",          sv.mqtt.cert,
                        V_STR, "key",           sv.mqtt.key,
                        V_INT, "lastwillset",   sv.mqtt.lastwillset,
                        V_STR, "lastwillqos",   sv.mqtt.lastwillqos,
                        V_STR, "lastwillTop",   sv.mqtt.lastwillTop,
                        V_STR, "lastwillpayload",sv.mqtt.lastwillpayload, 
                        V_OBJ, "http",          6,
						V_STR, "httpproto", 	sv.http.proto,	   
						V_STR, "httpusername",	sv.http.username,
						V_STR, "httppassword",	sv.http.password,  
						V_STR, "httpurl",		sv.http.url,
						V_STR, "certtype",		strupper(sv.http.certtype), 
						V_STR, "sca",           sv.http.sca);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}

void FormSetService(webs_t wp, char_t *path, char_t *query, char_t *sca, char_t *ca, char_t *cert, char_t *key, char_t *sca_https)
{	
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
    service_t sv = {0};
	//char *strings = "{\"accessmode\":\"MQTT\",\"mqtt\":{\"interval\":\"10\",\"type\":\"TCP\",\"host\":\"47.104.172.169\",\"port\":\"1883\",\"clientid\":\"000c435608bd\",\"qos\":\"0\",\"username\":\"\",\"password\":\"\",\"pubtopic\":\"/gw/pub/000c435608bd\",\"msgpubtopic\":\"/gw/manpub/000c435608bd\",\"subtopic\":\"/gw/sub/000c435608bd\",\"msgsubtopic\":\"/gw/mansub/000c435608bd\",\"heartbeat\":\"60\",\"hbenable\":1,\"ca\":\"\",\"cert\":\"\",\"key\":\"\",\"sca\":\"\",\"certtype\":\"SE_SIGN\"},\"http\":{\"interval\":\"10\",\"username\":\"\",\"password\":\"\",\"url\":\"\"}, \"uci_set\":[\"bleserve.custom.fifo=raw\",\"bleserve.custom.enx=2\"], \"shell\":\"echo xx111 >/tmp/lich\"}";
	if (0 != (ret = Prase_Json_String(query, 3,
                                V_STR, "accessmode",    sv.accessmode,
                                V_OBJ, "mqtt",          20,
                                V_STR, "mqttproto",     sv.mqtt.proto,
                                V_STR, "mqtturl",       sv.mqtt.inter_host,
                                V_STR, "mqttport",      sv.mqtt.inter_port,
                                V_STR, "certtype",      sv.mqtt.certtype, 
	                            V_STR, "clientid",      sv.mqtt.clientid,
	                            V_STR, "cleansession",  sv.mqtt.clean_session,
	                            V_STR, "keepalive",     sv.mqtt.keepalive,
	                            V_STR, "mqttusername",  sv.mqtt.username,
                                V_STR, "mqttpassword",  sv.mqtt.password,
                                V_STR, "scanpubtopic",  sv.mqtt.scanpubtopic,
                                V_STR, "scanpubqos",    sv.mqtt.scanpubqos,
                                V_STR, "rpcPubTop",     sv.mqtt.rpcPubTop,
                                V_STR, "rpcSubTop",     sv.mqtt.rpcSubTop,
                                V_STR, "communPubTop",  sv.mqtt.communPubTop,
                                V_STR, "communSubTop",  sv.mqtt.communSubTop,
                                V_STR, "rpcQos",        sv.mqtt.rpcQos,
                                V_INT, "lastwillset",   &sv.mqtt.lastwillset,
                                V_STR, "lastwillqos",   sv.mqtt.lastwillqos,
                                V_STR, "lastwillTop",   sv.mqtt.lastwillTop,
                                V_STR, "lastwillpayload",sv.mqtt.lastwillpayload, 
                                V_OBJ, "http",          5,
                                V_STR, "httpproto",     sv.http.proto,     
                                V_STR, "httpusername",  sv.http.username,
                                V_STR, "httppassword",  sv.http.password,
                                V_STR, "certtype",      sv.http.certtype, 
                                V_STR, "httpurl",       sv.http.url)))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }

	safe_strcpy(sv.mqtt.sca, sca);
	safe_strcpy(sv.mqtt.ca, ca);
	safe_strcpy(sv.mqtt.cert, cert);
	safe_strcpy(sv.mqtt.key, key);
	safe_strcpy(sv.http.sca, sca_https);
	if (0 != (ret = set_service(&sv, true))) {
        LOG(DLOG_ERR, "set_service failed!\n");
        goto exit;
    }

exit:	
	if (0 != ret) {
		switch(ret)
		{
			case 1:
				code = CODE_DWFILE_USB_ERROR;
				safe_strcpy(resp_msg,"no detect usb file.");
				break;	
			case 2:
				code = CODE_DWFILE_HFS_ERROR;
				safe_strcpy(resp_msg,"no hfs file found.");
				break;		
			default:
				code = CODE_ERROR;
				safe_strcpy(resp_msg,"invalid param.");
				break;	
		}
	} else {
		delay_bleserve_restart();
	}
    out = Create_Json_String(&len, 1,
	                        V_OBJ, "state", 2,
                            V_INT, "code",  code,
                            V_STR, "msg",   resp_msg);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;	
}






void formDefineServices(void) {
	websFormDefine(T("get_ble"),                        FormGetBle);
	websFormDefine(T("set_ble"),                        FormSetBle);
    websFormDefine(T("get_ble_filter"),                 FormGetBleFilter);
	websFormDefine(T("set_ble_filter"),                 FormSetBleFilter);
    websFormDefine(T("get_ble_adv"),                    FormGetBleAdv);
	websFormDefine(T("set_ble_adv"),                    FormSetBleAdv);
	websFormDefine(T("get_service"),                    FormGetService);
	//websFormDefine(T("set_service"),                    FormSetService);	
}

