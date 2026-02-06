/************************************************************************
#
#  Copyright (c) 2019-2029  MOKOTECHNOLOGY Co., Ltd.
#  All Rights Reserved
#
#  author: lichuanhe
#  create date: 2019-3-5
# 
# Unless you and MOKOTECHNOLOGY execute a separate written software license 
# agreement governing use of this software, this software is licensed 
# to you under the terms of the GNU General Public License version 2 
# (the "GPL"), with the following added to such license:
# 
#    As a special exception, the copyright holders of this software give 
#    you permission to link this software with independent modules, and 
#    to copy and distribute the resulting executable under terms of your 
#    choice, provided that you also meet, for each linked independent 
#    module, the terms and conditions of the license of that module. 
#    An independent module is a module which is not derived from this
#    software.  The special exception does not apply to any modifications 
#    of the software.  
# 
# Not withstanding the above, under no circumstances may you combine 
# this software in any way with any other MOKOTECHNOLOGY software provided 
# under a license other than the GPL, without MOKOTECHNOLOGY's express prior 
# written consent. 
#
# Revision Table
#
*************************************************************************/


#ifdef __cplusplus
#if __cplusplus
    extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */

/******************************************************************************
 *                               INCLUDES                                     *
 ******************************************************************************/

#include "wifi.h"
#include "system.h"
#include <iwlib.h>


char buffer[65535];
typedef struct {
    int channel;
    const char* frequency;
} WifiChannelInfo;

// 初始化结构体数组
const WifiChannelInfo wifi_channels[] = {
    {0,   "auto"},
    {1,   "2.412 GHz"},
    {2,   "2.417 GHz"},
    {3,   "2.422 GHz"},
    {4,   "2.427 GHz"},
    {5,   "2.432 GHz"},
    {6,   "2.437 GHz"},
    {7,   "2.442 GHz"},
    {8,   "2.447 GHz"},
    {9,   "2.452 GHz"},
    {10,  "2.457 GHz"},
    {11,  "2.462 GHz"},
    {12,  "2.467 GHz"},
    {13,  "2.472 GHz"},
    {36,  "5.180 GHz"},
    {40,  "5.200 GHz"},
    {44,  "5.220 GHz"},
    {48,  "5.240 GHz"},
    {52,  "5.260 GHz"},
    {56,  "5.280 GHz"},
    {60,  "5.300 GHz"},
    {64,  "5.320 GHz"},
    {100, "5.500 GHz"},
    {104, "5.520 GHz"},
    {108, "5.540 GHz"},
    {112, "5.560 GHz"},
    {116, "5.580 GHz"},
    {120, "5.600 GHz"},
    {124, "5.620 GHz"},
    {128, "5.640 GHz"},
    {132, "5.660 GHz"},
    {136, "5.680 GHz"},
    {140, "5.700 GHz"},
    {149, "5.745 GHz"},
    {153, "5.765 GHz"},
    {157, "5.785 GHz"},
    {161, "5.805 GHz"},
    {165, "5.825 GHz"}
};

// 查找函数：传入 channel，返回频率字符串
const char* get_frequency_by_channel(int channel) {
    int n = sizeof(wifi_channels) / sizeof(WifiChannelInfo);
    for (int i = 0; i < n; ++i) {
        if (wifi_channels[i].channel == channel) {
            return wifi_channels[i].frequency;
        }
    }
    return "Unknown";  // 没找到对应频道
}



struct enctype{
        const char *ap;
        const char *sta;
}enc[] = {
    { "none",               "NONE" },
    { "psk-mixed+tkip+ccmp","Personal" },
    { "wpa2-mixed",         "Enterprise" },
    { NULL,NULL },
};

struct enctype_ap{
        const char *ap;
        const char *sta;
}enc_ap[] = {
    { "none",               "NONE" },
    { "psk-mixed+tkip+ccmp","WPA1PSKWPA2PSK/TKIPAES" },
    { NULL,NULL },
};

struct iwinfoenctype{
        const char *ap;
        const char *sta;
}iwinfo_enc[] = {
    { "none",                               "NONE" },
    //{ "wep-shared",                       "WEP" },
    { "WPA PSK (TKIP)",                     "WPAPSK/TKIP" },
    { "WPA PSK (CCMP)",                     "WPAPSK/AES" },
    { "WPA PSK (TKIP, CCMP)",               "WPAPSK/TKIPAES" },
    { "WPA2 PSK (TKIP)",                    "WPA2PSK/TKIP" },
    { "WPA2 PSK (CCMP)",                    "WPA2PSK/AES" },
    { "WPA2 PSK (TKIP, CCMP)",              "WPA2PSK/TKIPAES" },
    { "mixed WPA/WPA2 PSK (TKIP)",          "WPA1PSKWPA2PSK/TKIP" },
    { "mixed WPA/WPA2 PSK (CCMP)",          "WPA1PSKWPA2PSK/AES" },
    { "mixed WPA/WPA2 PSK (TKIP, CCMP)",    "WPA1PSKWPA2PSK/TKIPAES" },
    { NULL,NULL },
};

#define ENTERPRISE_ENCRYPT      "802.1X"


extern const char *match_null;
extern const char *match_gwmac;


void iw_get_channel(char *vap, int *channel)
{
	int skfd, freq;
	struct iwreq wrq;

	*channel = 0;
	if ((skfd = iw_sockets_open()) < 0) {
		perror("socket");
		return;
	}

	memset((char *) &wrq, 0, sizeof(struct iwreq));
	if (iw_get_ext(skfd, vap, SIOCGIWNAME, &wrq) < 0)
		goto exit;

	if(iw_get_ext(skfd, vap, SIOCGIWFREQ, &wrq) >= 0) {
		freq = wrq.u.freq.m;
		if (freq > 1e8)
			freq /= 1e5;
		else if (freq > 1e6)
			freq /= 1e3;
		*channel = freq;
	}

exit:
	iw_sockets_close(skfd);
}

int iw_get_essid(char *iface, char *essid)
{
    int           fd;
    struct iwreq  w;

    if ((!iface) || (!essid)) return 0;
	
    memset(&w, 0, sizeof(struct iwreq));
    fd = socket(AF_INET, SOCK_DGRAM, 0);

    strcpy(w.ifr_ifrn.ifrn_name, iface);
    memset(essid, 0, IW_ESSID_MAX_SIZE);
    w.u.essid.pointer = (caddr_t *) essid;
    w.u.data.length = IW_ESSID_MAX_SIZE;
    w.u.data.flags = 0;

    ioctl(fd, SIOCGIWESSID, &w);
    close(fd);

    return strlen(essid);
}

void iw_get_rate(char *vap, int *rate, bool force)
{
	int skfd;
	static int krate = 0;
	struct iwreq wrq;

	if(!force && krate) {
		*rate = krate;
	    return;
	}
	if ((skfd = iw_sockets_open()) < 0) {
		perror("socket");
		return;
	}

	memset((char *) &wrq, 0, sizeof(struct iwreq));
	if (iw_get_ext(skfd, vap, SIOCGIWRATE, &wrq) >= 0)
	{
		krate = wrq.u.bitrate.value;
		*rate = krate;
	}

	iw_sockets_close(skfd);
}

int iw_get_signal(const char *iface)
{
    FILE *fp = fopen("/proc/net/wireless", "r");
    if (!fp) {
        perror("fopen");
        return -99; // 无效信号
    }

    char line[256];
    int signal = -99;

    // 跳过前两行表头
    fgets(line, sizeof(line), fp);
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp)) {
        char ifname[32];
        float link = 0, level = 0, noise = 0;

        // 注意 sscanf 格式要和你的输出对齐
        if (sscanf(line, " %31[^:]: %*x %f %f %f", ifname, &link, &level, &noise) == 4) {
            if (strcmp(ifname, iface) == 0) {
                signal = (int)level;  // level 就是 dBm
                break;
            }
        }
    }

    fclose(fp);
    return signal;
}


void free_site_list(site_node_t ** head)
{
	site_node_t * p = *head;
	site_node_t * del_node = NULL;
	while ( p ) {
		del_node = p;
		p = p->next;
		del_node->next = NULL;
		free(del_node);
	}
	*head = NULL;
}

char *trans_iwinfo_encryp(const char *value)
{
    int i;
	if(value == NULL)
		goto exit;
    if(strstr(value,ENTERPRISE_ENCRYPT))
        return "Enterprise";
    for(i = 0; iwinfo_enc[i].ap && iwinfo_enc[i].sta; i++)
    {
        if(0 == strcasecmp(iwinfo_enc[i].ap, value))
            return (char *)iwinfo_enc[i].sta;
        if(0 == strcasecmp(iwinfo_enc[i].sta, value))
            return (char *)iwinfo_enc[i].ap;
    }
exit:	
    return NULL;
}

static inline int add_site(site_node_t **head,site_node_t * item)
{
	if ( NULL == item )
		return 0;
	item->next = *head;
	*head = item;
	return 1;
}

int get_site_node(site_node_t **head,char *ifname)
{
	int i, ret = 0;
	int channel = 0;
    char security[32];                                                                                              
	site_node_t * site = NULL;

    FILE *fp = NULL;
    if(access("/var/has_5g", F_OK) == 0)
        fp= popen("iwinfo apcli0 scan", "r");
    else
        fp= popen("iwinfo ra0 scan", "r");
    if (!fp) {
        ret = -1;
        LOG(DLOG_ERR, "Failed to run iwinfo");
        return ret;
    }

    char line[512]={0};
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "Cell", 4) == 0) {
            site = mallocz(sizeof(site_node_t));
            sscanf(line, "Cell %*d - Address: %17s", site->mac);
        } else if (strstr(line, "ESSID")) {
            sscanf(line, " ESSID: \"%63[^\"]\"", site->ssid);
        } else if (strstr(line, "Channel:")) {
            sscanf(line, " Mode: Master  Channel: %d", &channel);
            sprintf(site->channel, "%d/%s", channel, get_frequency_by_channel(channel));
        } else if (strstr(line, "Signal:")) {
            sscanf(line, " Signal: %d dBm", &site->signal);
        } else if (strstr(line, "Encryption:")) {
            memset(security, 0, sizeof(security));
            sscanf(line, " Encryption: %63[^\n]", security);
            safe_strcpy(site->security, trans_iwinfo_encryp(security));
        } else if (line[0] == '\n' && site) {
            if(strlen(site->ssid) > 0)
                add_site(head,site);
            else
                safe_free(site);
        }
        memset(line, 0, sizeof(line));
    }
    pclose(fp);
	return ret;
}



char *trans_encryp(const char *value)
{
    int i;
	if(value == NULL)
		goto exit;
    for(i = 0; enc[i].ap && enc[i].sta; i++)
    {
        if(0 == strcasecmp(enc[i].ap, value))
            return (char *)enc[i].sta;
        if(0 == strcasecmp(enc[i].sta, value))
            return (char *)enc[i].ap;
    }
exit:	
    return NULL;
}

char *trans_encryp_ap(const char *value)
{
    int i;
	if(value == NULL)
		goto exit;
    for(i = 0; enc_ap[i].ap && enc_ap[i].sta; i++)
    {
        if(0 == strcasecmp(enc_ap[i].ap, value))
            return (char *)enc_ap[i].sta;
        if(0 == strcasecmp(enc_ap[i].sta, value))
            return (char *)enc_ap[i].ap;
    }
exit:	
    return NULL;
}

bool is_apencrypt_ap(const char *encrypt)
{
	if(NULL == trans_encryp_ap(encrypt))
		return false;
	return true;
}

bool is_wepkey(const char *key)
{
	int ret = false;
	int i, len = 0;	
	
	if(key == NULL)
		goto exit;
	
	len = strlen(key);
	if((len == 5) || (len == 13)) {
		for(i = 0; i < len; i++)
    		if(!isascii(key[i]))
    		    goto exit;
    } else if((len == 10) || (len == 26)) {
        for(i = 0; i < len; i++)
    		if(!isxdigit(key[i]))
    		    goto exit;
	} else {
	    goto exit;
	}
    ret = true;
exit:
	return ret;
}

int get_wifi(wifi_iface *ra) 
{
	int ret = 0;
	char value[BUF_64] = {0};
	uci_get_value("wireless.default_radio0.disabled", value);
	ra->enable = !atoi(value);
	uci_get_value("wireless.default_radio0.ssid", ra->ssid);
	uci_get_value("wireless.default_radio0.hidden", value);
	ra->hidessid = atoi(value);

	uci_get_value("wireless.default_radio0.encryption", value);

	safe_strcpy(ra->encrypt, trans_encryp_ap(value));

	uci_get_value("wireless.default_radio0.key", ra->password);
	
	return ret;
}

int check_set_wifi(wifi_iface *ra)
{
	int ret = -1;

	if(!ra->enable)
		Err_Goto(ret, 0, exit);
	if(strlen(ra->ssid) < 1 || strlen(ra->ssid) > MAX_SSID_NAME_LEN)
		goto exit;
	
	if(0 == safe_strcasecmp(ra->encrypt, "NONE")) {
	} 
    else 
    {
	    int len = strlen(ra->password);
	    if(len < 8 || len > 63)
			goto exit;
	}
	
    ret = 0;
exit:
	return ret;
}

int set_wifi(wifi_iface *ra)
{
	int ret = -1;
	char value[BUF_64] = {0};
	if(check_set_wifi(ra))
	{
		LOG(DLOG_ERR, "check_set_wifi params error!");
		goto exit;
	}
	uci_set_value("wireless.default_radio0.disabled", ra->enable ? "0" : "1", false);

	if(strcmp(ra->ssid, match_null))
		uci_set_value("wireless.default_radio0.ssid", ra->ssid, false);
	uci_set_value("wireless.default_radio0.hidden", ra->hidessid ? "1" : "0", false);	
	uci_set_value("wireless.default_radio0.encryption", ra->encrypt, false);
	uci_set_value("wireless.default_radio0.key", ra->password, false);
	uci_commit_config("wireless");

    ret = 0;
exit:
	return ret;	
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */
