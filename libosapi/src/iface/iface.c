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

#include <osapi.h>
#include "iface.h"
#include "json_api.h"
#include "system.h"
//#include "ra_ioctl.h"
#include "shm.h"

/******************************************************************************
 *                         PRIVATE VARIATES                                   *
 ******************************************************************************/

/******************************************************************************
 *                         PRIVATE FUNCTIONS                                  *
 ******************************************************************************/

/******************************************************************************
 *                               FUNCTIONS                                    *
 ******************************************************************************/

int port_link(const char *interface) {
    char path[256];
    FILE *file;
    int status;

    snprintf(path, sizeof(path), "/sys/class/net/%s/carrier", interface);

    // 打开文件并读取状态
    file = fopen(path, "r");
    if (file == NULL) {
        perror("Error opening carrier file");
        return -1;
    }

    // 读取 carrier 文件中的值
    if (fscanf(file, "%d", &status) != 1) {
        perror("Error reading carrier status");
        fclose(file);
        return -1;
    }

    fclose(file);

    return status;  // 返回 1 (连接) 或 0 (未连接)
}

static int set_addr(char *if_name, char *ip, int flag)
{
    struct ifreq ifr;
    struct sockaddr_in sin;
    int sockfd;

    if (!check_ip(ip))
    {
        LOG(DLOG_ERR, "ip was invalid!\n");
        return FALSE;
    }

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1)
    {
        LOG(DLOG_ERR,  "Open socket failed\n");
		perror(if_name);
        return FALSE;
    }

    snprintf(ifr.ifr_name, (sizeof(ifr.ifr_name) - 1), "%s", if_name);

    /* Read interface flags */
    if (ioctl(sockfd, SIOCGIFFLAGS, &ifr) < 0) 
    {
        LOG(DLOG_ERR, "ifdown: shutdown ");
        perror(ifr.ifr_name);
		close(sockfd);
        return FALSE;
    }

    memset(&sin, 0, sizeof(struct sockaddr));
    sin.sin_family = AF_INET;
    inet_aton(ip, &sin.sin_addr);
    memcpy(&ifr.ifr_addr, &sin, sizeof(struct sockaddr));
    if (ioctl(sockfd, flag, &ifr) < 0)
    {
        LOG(DLOG_ERR, "Cannot set IP address. ");
        perror(ifr.ifr_name);
		close(sockfd);
        return FALSE;
    }
    
	close(sockfd);
    return TRUE;
}

int set_netmask(char *if_name, char *ip)
{
    return set_addr(if_name, ip, SIOCSIFNETMASK);
}

int set_ip_addr(char *if_name, char *ip)
{
    return set_addr(if_name, ip, SIOCSIFADDR);
}

#ifdef GET_DHCPSERVER
/*******************************************************************************
 * Function:
 *    char *get_ip_start(char *ip, char *mask, int start)
 * Description:
 *    Get start ip
 * Parameters:
 *    ip        (IN) "192.168.1.1"
 *    mask      (IN) "255.255.255.0"
 *    start     (IN) 100
 * Returns:
 *    start_ip  "192.168.1.100"
 *******************************************************************************/
static char *get_ip_start(char *ip, char *mask, int start)
{
	struct in_addr i, m, s;
	
	if((ip == NULL) || (mask == NULL) || (start <= 0))
		goto out;
	if((inet_aton(ip, &i) == 0) || (inet_aton(mask, &m) == 0))
	{
		LOG(DLOG_ERR, "invalid ipaddr start(%s) mask(%s).", ip, mask);
		goto out;
	}
    s.s_addr = htonl(ntohl(i.s_addr & m.s_addr) | start);
	return inet_ntoa(s);
out: 
	return NULL;
}

/*******************************************************************************
 * Function:
 *    char *get_ip_end(char *ip_start, int limit)
 * Description:
 *    Get end ip
 * Parameters:
 *    ip_start  (IN) "192.168.1.100"
 *    limit     (IN) 3
 * Returns:
 *    ip_end  "192.168.1.102"
 *******************************************************************************/
static char *get_ip_end(char *ip_start, int limit)
{
	struct in_addr s, e;
	
	if((ip_start == NULL) || (limit <= 0))
		goto out;
	if(inet_aton(ip_start, &s) == 0)
	{
		LOG(DLOG_ERR, "invalid ipaddr start(%s).", ip_start);
	    goto out;
	}
    e.s_addr = htonl(ntohl(s.s_addr) + limit - 1);
	return inet_ntoa(e);
out: 
	return NULL;
}
#endif

static char *string_mask(int mask)
{
    int bit, size; 
    unsigned int netmask = 0; 
    struct in_addr s;

    size = sizeof(s.s_addr) * 8;
    if((mask < 0) || (mask > size))
            goto out; 
    
    for(bit = size - 1; bit >= 0; bit--)
            netmask |= (((mask--) > 0 ? 1 : 0) << bit); 
    s.s_addr = htonl(netmask);

    return inet_ntoa(s);
out:
    return NULL;
}

/*******************************************************************************
 * Function:
 *    int get_ip_limit(char *ip_start, char *ip_end)
 * Description:
 *    Get limit ip
 * Parameters:
 *    ip_start  (IN) "192.168.1.100"
 *    ip_end    (IN) "192.168.1.102"
 * Returns:
 *    ip_limit  3
 *******************************************************************************/
static int get_ip_limit(char *ip_start, char *ip_end)
{
	int limit = 0;
	struct in_addr s, e;
	
	if((ip_start == NULL) || (ip_end == NULL))
		goto out;
	if((inet_aton(ip_start, &s) == 0) || (inet_aton(ip_end, &e) == 0))
	{
		LOG(DLOG_ERR, "invalid ipaddr start(%s) end(%s).", ip_start, ip_end);
		goto out;
	}
	limit = ntohl(e.s_addr) - ntohl(s.s_addr) + 1;
	
out:
	return limit;
}

/*******************************************************************************
 * Function:
 *    int get_ip_substart(char *ip, char *mask)
 * Description:
 *    Get start ip
 * Parameters:
 *    ip_start  (IN) "192.168.1.100"
 *    mask      (IN) "255.255.255.0"
 * Returns:
 *    ip_substart  100
 *******************************************************************************/
static int get_ip_substart(char *ip, char *mask)
{
	struct in_addr s, m;
	
	if((ip == NULL) || (mask == NULL))
		goto out;
	if((inet_aton(ip, &s) == 0) || (inet_aton(mask, &m) == 0))
	{
		LOG(DLOG_ERR, "invalid ipaddr ip(%s) mask(%s).", ip, mask);
		goto out;
	}
	return ntohl((s.s_addr & (~m.s_addr))) & 0xFF;
out: 
	return 1;
}

/*******************************************************************************
 * Function:
 *    char *get_ip_netmin(char *ip, char *mask)
 * Description:
 *    Get  net max ip
 * Parameters:
 *    ip        (IN) "192.168.1.1"
 *    mask      (IN) "255.255.255.0"
 * Returns:
 *    netmin_ip  "192.168.1.1"
 *******************************************************************************/
static char *get_ip_netmin(char *ip, char *mask)
{
    struct in_addr i, m, s;

    if((inet_aton(ip, &i) == 0) || (inet_aton(mask, &m) == 0))
    {
		LOG(DLOG_ERR, "invalid ipaddr start(%s) mask(%s).", ip, mask);	
        goto out;
    }
    s.s_addr = htonl(ntohl(i.s_addr & m.s_addr) + 1);
    return inet_ntoa(s);

out:
    return NULL;
}

/*******************************************************************************
 * Function:
 *    char *get_ip_netmax(char *ip, char *mask)
 * Description:
 *    Get  net max ip
 * Parameters:
 *    ip        (IN) "192.168.1.1"
 *    mask      (IN) "255.255.255.0"
 * Returns:
 *    netmax_ip  "192.168.1.254"
 *******************************************************************************/
static char *get_ip_netmax(char *ip, char *mask)
{
    struct in_addr i, m, s;

    if((inet_aton(ip, &i) == 0) || (inet_aton(mask, &m) == 0))
    {
		LOG(DLOG_ERR, "invalid ipaddr start(%s) mask(%s).", ip, mask);	
        goto out;
    }
    s.s_addr = htonl((ntohl(i.s_addr & m.s_addr) | ~ntohl(m.s_addr)) - 1);
    return inet_ntoa(s);

out:
    return NULL;
}

int set_wan_gateway(char *ip)
{
    int sockFd;
    struct sockaddr_in sockaddr;
    struct rtentry rt;

    if (!check_ip(ip))
    {
        LOG(DLOG_ERR, "gateway was invalid!\n");
        return FALSE;
    }

    sockFd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockFd < 0)
    {
        LOG(DLOG_ERR, "Socket create error.\n");
        return FALSE;
    }

    memset(&rt, 0, sizeof(struct rtentry));
    memset(&sockaddr, 0, sizeof(struct sockaddr_in));
    sockaddr.sin_family = AF_INET;
    sockaddr.sin_port = 0;
    if (inet_aton((const char *)ip, &sockaddr.sin_addr) < 0)
    {
        LOG(DLOG_ERR, "inet_aton error\n" );
        close(sockFd);
        return FALSE;
    }

    memcpy(&rt.rt_gateway, &sockaddr, sizeof(struct sockaddr_in));
    ((struct sockaddr_in *)&rt.rt_dst)->sin_family = AF_INET;
    ((struct sockaddr_in *)&rt.rt_genmask)->sin_family = AF_INET;
    rt.rt_flags = RTF_GATEWAY;
    if (ioctl(sockFd, SIOCADDRT, &rt) < 0)
    {
        LOG(DLOG_ERR, "ioctl(SIOCADDRT) error in set_default_route\n");
        close(sockFd);
        return FALSE;
    }
    
    close(sockFd);
    return TRUE;
}




int get_wan(network_wan_t *net) 
{
	int i;
	int ret = -1;
	char *p = NULL;
    FILE *fp = NULL;
    int mask = 0;
	char value[64] = {0};
    char buffer[1024] = {0};
    char model_name[64] = {0};

    r_file(CURRENT_WAN_FILE, net->current_wan);
    uci_get_value("mwan3.wan.track_ip", net->check_url);

    uci_get_value("system.product.modelname", model_name);

    //get eth
    uci_get_value("network.wan.disabled", net->wan_eth.disable);
    r_file(ETH_STATUS_FILE, net->wan_eth.link);
    uci_get_value("network.wan.proto", net->wan_eth.proto);
    uci_get_value("network.wan.metric", net->wan_eth.metric);

    if (0 == safe_strcmp(net->wan_eth.proto, "dhcp"))
    {
        if((fp = popen("ubus -S call network.interface.wan status","r")) != NULL)
        {
            if (fread(buffer, sizeof(char), sizeof(buffer), fp) > 0)
            {
                if (0 != (ret = Prase_Json_String(buffer, 3,
                                V_ARY, "ipv4-address",  1,
                                V_OBJ, NULL,            2,
                                V_STR, "address",       net->wan_eth.statics.ipaddr,
                                V_INT, "mask",          &mask,
                                V_ARY, "dns-server",    2,
                                V_STR, NULL,            net->wan_eth.statics.dns1,
                                V_STR, NULL,            net->wan_eth.statics.dns2,
                                V_ARY, "route",         1,
                                V_OBJ, NULL,            1,
                                V_STR, "nexthop",       net->wan_eth.statics.gateway)))
                {
                    LOG(DLOG_ERR, "Prase_Json_String failed!\n");
                    goto exit;
                }
                if(mask)
                    safe_strcpy(net->wan_eth.statics.netmask, string_mask(mask));   
                }
            SAFE_PCLOSE(fp);

        }
        else
        {
            LOG(DLOG_ERR, "ubus call wan status error");
            goto exit;
        }

    }
    else if (0 ==  safe_strcmp(net->wan_eth.proto, "static"))
    {
        char *p = NULL;
        uci_get_value("network.wan.ipaddr", net->wan_eth.statics.ipaddr);
        uci_get_value("network.wan.netmask",net->wan_eth.statics.netmask);
        uci_get_value("network.wan.gateway",net->wan_eth.statics.gateway);
        uci_get_value("network.wan.dns",    value);
        if(NULL != (p = strchr(value, ' ')))
        {
            *p++ = '\0';
            safe_strcpy(net->wan_eth.statics.dns2, p);
        }
        safe_strcpy(net->wan_eth.statics.dns1, value);  
    }
    else
    {
        sprintf(net->wan_eth.proto, "N/A");
        LOG(DLOG_ERR, "Not Support wan proto(%s)!", net->wan_eth.proto);
        goto exit;
    }

    //get eth end
    mask = 0;
    uci_get_value("network.wwan.disabled", net->wan_wifi.disable);
    r_file(WIFI_STATUS_FILE, net->wan_wifi.link);
    uci_get_value("network.wwan.metric", net->wan_wifi.metric);
    
    uci_get_value("wififailover.rule.interval", net->wan_wifi.reconnect_intverval);
    uci_get_value("wififailover.rule.enable", net->wan_wifi.failover_enable);
    
    uci_get_value("wififailover.wifi0.proto", net->wan_wifi.ra[0].proto);
    if (0 == safe_strcmp(net->wan_wifi.ra[0].proto, "dhcp"))
    {
        if((fp = popen("ubus -S call network.interface.wwan status","r")) != NULL)
        {
            if (fread(buffer, sizeof(char), sizeof(buffer), fp) > 0)
            {
                if (0 != (ret = Prase_Json_String(buffer, 3,
                                V_ARY, "ipv4-address",  1,
                                V_OBJ, NULL,            2,
                                V_STR, "address",       net->wan_wifi.ra[0].statics.ipaddr,
                                V_INT, "mask",          &mask,
                                V_ARY, "dns-server",    2,
                                V_STR, NULL,            net->wan_wifi.ra[0].statics.dns1,
                                V_STR, NULL,            net->wan_wifi.ra[0].statics.dns2,
                                V_ARY, "route",         1,
                                V_OBJ, NULL,            1,
                                V_STR, "nexthop",       net->wan_wifi.ra[0].statics.gateway)))
                {
                    LOG(DLOG_ERR, "Prase_Json_String failed!\n");
                    goto exit;
                }
                if(mask)
                    safe_strcpy(net->wan_wifi.ra[0].statics.netmask, string_mask(mask));   
                }
            SAFE_PCLOSE(fp);

        }
        else
        {
            LOG(DLOG_ERR, "ubus call wwan status error");
            goto exit;
        }

    }
    else if (0 ==  safe_strcmp(net->wan_wifi.ra[0].proto, "static"))
    {
        char *p = NULL;
        uci_get_value("wififailover.wifi0.ipaddr", net->wan_wifi.ra[0].statics.ipaddr);
        uci_get_value("wififailover.wifi0.netmask",net->wan_wifi.ra[0].statics.netmask);
        uci_get_value("wififailover.wifi0.gateway",net->wan_wifi.ra[0].statics.gateway);
        uci_get_value("wififailover.wifi0.dns",    value);
        if(NULL != (p = strchr(value, ' ')))
        {
            *p++ = '\0';
            safe_strcpy(net->wan_wifi.ra[0].statics.dns2, p);
        }
        safe_strcpy(net->wan_wifi.ra[0].statics.dns1, value);  
    }
    else
    {
        sprintf(net->wan_wifi.ra[0].proto, "N/A");
        LOG(DLOG_ERR, "Not Support wan proto(%s)!", net->wan_wifi.ra[0].proto);
        goto exit;
    }
    
    uci_get_value("wififailover.wifi0.ssid", net->wan_wifi.ra[0].rpssid);
    uci_get_value("wififailover.wifi0.bssid", net->wan_wifi.ra[0].rpbssid);
    uci_get_value("wififailover.wifi0.encryption", net->wan_wifi.ra[0].encrypt);
    safe_strcpy(net->wan_wifi.ra[0].rpencrypt, trans_encryp(net->wan_wifi.ra[0].encrypt));
    uci_get_value("wififailover.wifi0.eap_type", net->wan_wifi.ra[0].eap_type);
    uci_get_value("wififailover.wifi0.ca_cert_name", net->wan_wifi.ra[0].eap_ca_cert);
    uci_get_value("wififailover.wifi0.client_cert_name", net->wan_wifi.ra[0].eap_client_cert);
    uci_get_value("wififailover.wifi0.priv_key_name", net->wan_wifi.ra[0].eap_priv_key);
    uci_get_value("wififailover.wifi0.identity", net->wan_wifi.ra[0].eap_identity);
    uci_get_value("wififailover.wifi0.password", net->wan_wifi.ra[0].eap_pwd);
    uci_get_value("wififailover.wifi0.key", net->wan_wifi.ra[0].rppassword);


    uci_get_value("wififailover.wifi1.proto", net->wan_wifi.ra[1].proto);
    if (0 == safe_strcmp(net->wan_wifi.ra[1].proto, "dhcp"))
    {
    }
    else if (0 ==  safe_strcmp(net->wan_wifi.ra[1].proto, "static"))
    {
        char *p = NULL;
        uci_get_value("wififailover.wifi1.ipaddr", net->wan_wifi.ra[1].statics.ipaddr);
        uci_get_value("wififailover.wifi1.netmask",net->wan_wifi.ra[1].statics.netmask);
        uci_get_value("wififailover.wifi1.gateway",net->wan_wifi.ra[1].statics.gateway);
        uci_get_value("wififailover.wifi1.dns",    value);
        if(NULL != (p = strchr(value, ' ')))
        {
            *p++ = '\0';
            safe_strcpy(net->wan_wifi.ra[1].statics.dns2, p);
        }
        safe_strcpy(net->wan_wifi.ra[1].statics.dns1, value);  
    }
    else
    {
        sprintf(net->wan_wifi.ra[1].proto, "N/A");
        LOG(DLOG_ERR, "Not Support wan proto(%s)!", net->wan_wifi.ra[1].proto);
        goto exit;
    }

    uci_get_value("wififailover.wifi1.ssid", net->wan_wifi.ra[1].rpssid);
    uci_get_value("wififailover.wifi1.bssid", net->wan_wifi.ra[1].rpbssid);
    uci_get_value("wififailover.wifi1.encryption", net->wan_wifi.ra[1].encrypt);
    safe_strcpy(net->wan_wifi.ra[1].rpencrypt, trans_encryp(net->wan_wifi.ra[1].encrypt));
    uci_get_value("wififailover.wifi1.eap_type", net->wan_wifi.ra[1].eap_type);
    uci_get_value("wififailover.wifi1.ca_cert_name", net->wan_wifi.ra[1].eap_ca_cert);
    uci_get_value("wififailover.wifi1.client_cert_name", net->wan_wifi.ra[1].eap_client_cert);
    uci_get_value("wififailover.wifi1.priv_key_name", net->wan_wifi.ra[1].eap_priv_key);
    uci_get_value("wififailover.wifi1.identity", net->wan_wifi.ra[1].eap_identity);
    uci_get_value("wififailover.wifi1.password", net->wan_wifi.ra[1].eap_pwd);
    uci_get_value("wififailover.wifi1.key", net->wan_wifi.ra[1].rppassword);

    mask = 0;
    if (strstr(model_name, MODEL_NAME_MKGW8L) != NULL) {
        uci_get_value("network.lte.disabled",net->wan_lte.disable);
        r_file(LTE_STATUS_FILE, net->wan_lte.link);
        uci_get_value("network.lte.metric",net->wan_lte.metric);
        uci_get_value("network.lte.apn",net->wan_lte.apn);
        uci_get_value("network.lte.pin",net->wan_lte.pin);
        uci_get_value("network.lte.uname",net->wan_lte.uname);
        uci_get_value("network.lte.pwd",net->wan_lte.pwd);
        if (0 == safe_strcmp(net->wan_lte.disable, "0"))
        {
                if((fp = popen("ubus -S call network.interface.lte status","r")) != NULL)
                {
                    if (fread(buffer, sizeof(char), sizeof(buffer), fp) > 0)
                    {
                        if (0 != (ret = Prase_Json_String(buffer, 3,
                                        V_ARY, "ipv4-address",  1,
                                        V_OBJ, NULL,            2,
                                        V_STR, "address",       net->wan_lte.statics.ipaddr,
                                        V_INT, "mask",          &mask,
                                        V_ARY, "dns-server",    2,
                                        V_STR, NULL,            net->wan_lte.statics.dns1,
                                        V_STR, NULL,            net->wan_lte.statics.dns2,
                                        V_ARY, "route",         1,
                                        V_OBJ, NULL,            1,
                                        V_STR, "nexthop",       net->wan_lte.statics.gateway)))
                        {
                            LOG(DLOG_ERR, "Prase_Json_String failed!\n");
                            goto exit;
                        }
                        if(mask)
                            safe_strcpy(net->wan_lte.statics.netmask, string_mask(mask));   
                        }
                    SAFE_PCLOSE(fp);
        
                }
                else
                {
                    LOG(DLOG_ERR, "ubus call lte status error");
                    goto exit;
                }
        
            }

      }
	ret = 0;
exit:	
	SAFE_PCLOSE(fp);
	return ret;	
}

int check_set_wan(network_wan_t *net)
{
	int ret = -1;
    char buf[128];
    strncpy(buf, net->check_url, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    char *token;
    char *saveptr = NULL;
    int count = 0;
    int valid = 1;

    token = strtok_r(buf, " ", &saveptr);
    while (token)
    {
        count++;
        if (count > 3 || !check_ip(token))
        {
            valid = 0;
            break;
        }
        token = strtok_r(NULL, " ", &saveptr);
    }

    if (count == 0 || !valid)
        goto exit;


	if(0 == safe_strcmp(net->wan_eth.metric, net->wan_wifi.metric) ||
        0 == safe_strcmp(net->wan_eth.metric, net->wan_lte.metric) ||
        0 == safe_strcmp(net->wan_wifi.metric, net->wan_lte.metric)
        )
        goto exit;


    /*Check ETH Connect Type*/
    if (0 == safe_strcasecmp(net->wan_eth.proto, "static")) {
    		if(!check_ip(net->wan_eth.statics.ipaddr) || \
    		!check_ip(net->wan_eth.statics.netmask) || \
    		!check_ip(net->wan_eth.statics.gateway) || \
    		!check_ip(net->wan_eth.statics.dns1) || \
    		(str_not_null(net->wan_eth.statics.dns2) && \
    		!check_ip(net->wan_eth.statics.dns2)))
    		goto exit;
    } 	

	/*Check WIFI Connect Type*/
    if (0 == safe_strcasecmp(net->wan_wifi.ra[0].proto, "static")) {
			if(!check_ip(net->wan_wifi.ra[0].statics.ipaddr) || \
				!check_ip(net->wan_wifi.ra[0].statics.netmask) || \
				!check_ip(net->wan_wifi.ra[0].statics.gateway) || \
				!check_ip(net->wan_wifi.ra[0].statics.dns1) || \
				(str_not_null(net->wan_wifi.ra[0].statics.dns2) && \
				!check_ip(net->wan_wifi.ra[0].statics.dns2)))
				goto exit;
		} 
    if(str_not_null(net->wan_wifi.ra[0].certurl) && (0 == safe_strcasecmp(net->wan_wifi.ra[0].rpencrypt, "Enterprise")))
    {
		char hfs_url[BUF_512] = {0};
		if(access("/tmp/hfs", F_OK) == 0)
			system("rm -rf /tmp/hfs/*");
		else
			mkdir("/tmp/hfs", S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);
		if(str_not_null(net->wan_wifi.ra[0].eap_ca_cert))
		{
			snprintf(hfs_url, BUF_512, "%s/%s", net->wan_wifi.ra[0].certurl, net->wan_wifi.ra[0].eap_ca_cert);
			if (0 != wget(hfs_url, "/tmp/hfs", net->wan_wifi.ra[0].eap_ca_cert, 3)) {
				Err_Goto(ret, 2, exit);
			}
        }
        if(str_not_null(net->wan_wifi.ra[0].eap_client_cert))
        {
			snprintf(hfs_url, BUF_512, "%s/%s", net->wan_wifi.ra[0].certurl, net->wan_wifi.ra[0].eap_client_cert);
			if (0 != wget(hfs_url, "/tmp/hfs", net->wan_wifi.ra[0].eap_client_cert, 3)) {
				Err_Goto(ret, 2, exit);
			}
        }
        if(str_not_null(net->wan_wifi.ra[0].eap_priv_key))
        {
			snprintf(hfs_url, BUF_512, "%s/%s", net->wan_wifi.ra[0].certurl, net->wan_wifi.ra[0].eap_priv_key);
			if (0 != wget(hfs_url, "/tmp/hfs", net->wan_wifi.ra[0].eap_priv_key, 3)) {
				Err_Goto(ret, 2, exit);
			}
        }
        if(str_not_null(net->wan_wifi.ra[0].eap_ca_cert))
        {
    		snprintf(hfs_url, BUF_512, "/tmp/hfs/%s", net->wan_wifi.ra[0].eap_ca_cert);
    		move(hfs_url, FILE_WIFI1_NAME_CA, 0);
        }
        if(str_not_null(net->wan_wifi.ra[0].eap_client_cert))
        {
    		snprintf(hfs_url, BUF_512, "/tmp/hfs/%s", net->wan_wifi.ra[0].eap_client_cert);
    		move(hfs_url, FILE_WIFI1_NAME_CERT, 0);
        }
        if(str_not_null(net->wan_wifi.ra[0].eap_priv_key))
        {
    		snprintf(hfs_url, BUF_512, "/tmp/hfs/%s", net->wan_wifi.ra[0].eap_priv_key);
    		move(hfs_url, FILE_WIFI1_NAME_KEY, 0);
        }
    } 

    if (0 == safe_strcasecmp(net->wan_wifi.ra[1].proto, "static")) {
		if(!check_ip(net->wan_wifi.ra[1].statics.ipaddr) || \
			!check_ip(net->wan_wifi.ra[1].statics.netmask) || \
			!check_ip(net->wan_wifi.ra[1].statics.gateway) || \
			!check_ip(net->wan_wifi.ra[1].statics.dns1) || \
			(str_not_null(net->wan_wifi.ra[1].statics.dns2) && \
			!check_ip(net->wan_wifi.ra[1].statics.dns2)))
			goto exit;
	} 
    if(str_not_null(net->wan_wifi.ra[1].certurl) && (0 == safe_strcasecmp(net->wan_wifi.ra[1].rpencrypt, "Enterprise")))
    {
		char hfs_url[BUF_512] = {0};
		if(access("/tmp/hfs", F_OK) == 0)
			system("rm -rf /tmp/hfs/*");
		else
			mkdir("/tmp/hfs", S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);
		if(str_not_null(net->wan_wifi.ra[1].eap_ca_cert))
		{
			snprintf(hfs_url, BUF_512, "%s/%s", net->wan_wifi.ra[1].certurl, net->wan_wifi.ra[1].eap_ca_cert);
			if (0 != wget(hfs_url, "/tmp/hfs", net->wan_wifi.ra[1].eap_ca_cert, 3)) {
				Err_Goto(ret, 2, exit);
			}
        }
        if(str_not_null(net->wan_wifi.ra[1].eap_client_cert))
        {
			snprintf(hfs_url, BUF_512, "%s/%s", net->wan_wifi.ra[1].certurl, net->wan_wifi.ra[1].eap_client_cert);
			if (0 != wget(hfs_url, "/tmp/hfs", net->wan_wifi.ra[1].eap_client_cert, 3)) {
				Err_Goto(ret, 2, exit);
			}
        }
        if(str_not_null(net->wan_wifi.ra[1].eap_priv_key))
        {
			snprintf(hfs_url, BUF_512, "%s/%s", net->wan_wifi.ra[1].certurl, net->wan_wifi.ra[1].eap_priv_key);
			if (0 != wget(hfs_url, "/tmp/hfs", net->wan_wifi.ra[1].eap_priv_key, 3)) {
				Err_Goto(ret, 2, exit);
			}
        }
        if(str_not_null(net->wan_wifi.ra[1].eap_ca_cert))
        {
    		snprintf(hfs_url, BUF_512, "/tmp/hfs/%s", net->wan_wifi.ra[1].eap_ca_cert);
    		move(hfs_url, FILE_WIFI2_NAME_CA, 0);
        }
        if(str_not_null(net->wan_wifi.ra[1].eap_client_cert))
        {
    		snprintf(hfs_url, BUF_512, "/tmp/hfs/%s", net->wan_wifi.ra[1].eap_client_cert);
    		move(hfs_url, FILE_WIFI2_NAME_CERT, 0);
        }
        if(str_not_null(net->wan_wifi.ra[1].eap_priv_key))
        {
    		snprintf(hfs_url, BUF_512, "/tmp/hfs/%s", net->wan_wifi.ra[1].eap_priv_key);
    		move(hfs_url, FILE_WIFI2_NAME_KEY, 0);
        }
    }	
    ret = 0;
exit:
	return ret;
}

int set_wan(network_wan_t *net) 
{
	char *p = NULL;
	int len, ret = -1;
	char value[BUF_64] = {0};
    char model_name[64] = {0};
    uci_get_value("system.product.modelname", model_name);
    
	if(check_set_wan(net))
	{
		LOG(DLOG_ERR, "check_set_wan params error!");
		goto exit;
	}
    uci_get_value("system.product.modelname", model_name);

//set mwan3 track_ip
    uci_set_list_value("mwan3.wan.track_ip", net->check_url, " ", false);
    uci_set_list_value("mwan3.wwan.track_ip", net->check_url, " ", false);
    uci_set_list_value("mwan3.lte.track_ip", net->check_url, " ", false);
//set eth
    uci_set_value("network.wan.disabled", net->wan_eth.disable, false);
    uci_set_value("network.wan.metric", net->wan_eth.metric, false);
    uci_set_value("mwan3.wan_m3_w1.metric", net->wan_eth.metric, false);
    uci_set_value("network.wan.proto", net->wan_eth.proto, false);
    /*Connect Type*/
    if (0 == safe_strcasecmp(net->wan_eth.proto, "dhcp"))
    {
      uci_del_value("network.wan.ipaddr", false);
      uci_del_value("network.wan.netmask", false);
      uci_del_value("network.wan.gateway", false);
      uci_del_value("network.wan.dns", false);
    }
    else if (0 == safe_strcasecmp(net->wan_eth.proto, "static"))
    {
      char value[BUF_64] = {0};
      uci_set_value("network.wan.ipaddr", net->wan_eth.statics.ipaddr, false);
      uci_set_value("network.wan.netmask", net->wan_eth.statics.netmask, false);
      uci_set_value("network.wan.gateway", net->wan_eth.statics.gateway, false);
      sprintf(value, "%s %s", net->wan_eth.statics.dns1, net->wan_eth.statics.dns2);
      uci_set_value("network.wan.dns", value, false);
    }
    else
    {
      LOG(DLOG_ERR, "Not Support wan proto(%s)!", net->wan_eth.proto);
      goto exit;
    }


//set eth

//set wifi
    uci_set_value("network.wwan.disabled", net->wan_wifi.disable, false);
    uci_set_value("network.wwan.metric", net->wan_wifi.metric, false);
    uci_set_value("mwan3.wwan_m2_w1.metric", net->wan_wifi.metric, false);
    uci_set_value("network.wwan.proto", net->wan_wifi.ra[0].proto, false);
    /*Connect Type*/
    if (0 == safe_strcasecmp(net->wan_wifi.ra[0].proto, "dhcp"))
    {
      uci_del_value("network.wwan.ipaddr", false);
      uci_del_value("network.wwan.netmask", false);
      uci_del_value("network.wwan.gateway", false);
      uci_del_value("network.wwan.dns", false);
    }
    else if (0 == safe_strcasecmp(net->wan_wifi.ra[0].proto, "static"))
    {
      char value[BUF_64] = {0};
      uci_set_value("network.wwan.ipaddr", net->wan_wifi.ra[0].statics.ipaddr, false);
      uci_set_value("network.wwan.netmask", net->wan_wifi.ra[0].statics.netmask, false);
      uci_set_value("network.wwan.gateway", net->wan_wifi.ra[0].statics.gateway, false);
      sprintf(value, "%s %s", net->wan_wifi.ra[0].statics.dns1, net->wan_wifi.ra[0].statics.dns2);
      uci_set_value("network.wwan.dns", value, false);
    }
    else
    {
      LOG(DLOG_ERR, "Not Support wwan proto(%s)!", net->wan_wifi.ra[0].proto);
      goto exit;          
    }

    uci_set_value("wireless.wifinet1.ssid", net->wan_wifi.ra[0].rpssid, false);
    uci_set_value("wireless.wifinet1.bssid", net->wan_wifi.ra[0].rpbssid, false);
    uci_set_value("wireless.wifinet1.disabled", net->wan_wifi.disable, false);
    safe_strcpy(net->wan_wifi.ra[0].encrypt, trans_encryp(net->wan_wifi.ra[0].rpencrypt));
    uci_set_value("wireless.wifinet1.encryption", net->wan_wifi.ra[0].encrypt, false);
    if(0 != safe_strcasecmp(net->wan_wifi.ra[0].rpencrypt, "Enterprise"))
    {
        uci_set_value("wireless.wifinet1.key",  net->wan_wifi.ra[0].rppassword, false);
        uci_set_value("wireless.wifinet1.auth",  "", false);
        uci_set_value("wireless.wifinet1.eap_type", "", false);
        uci_set_value("wireless.wifinet1.ca_cert_name", "", false);
        uci_set_value("wireless.wifinet1.ca_cert", "", false);
        uci_set_value("wireless.wifinet1.client_cert", "", false);
        uci_set_value("wireless.wifinet1.client_cert_name", "", false);
        uci_set_value("wireless.wifinet1.priv_key", "", false);
        uci_set_value("wireless.wifinet1.priv_key_name", "", false);
        uci_set_value("wireless.wifinet1.identity", "", false);
        uci_set_value("wireless.wifinet1.password", "", false);
    }
    else
    {
        uci_set_value("wireless.wifinet1.key", "", false);
        uci_set_value("wireless.wifinet1.eap_type",  net->wan_wifi.ra[0].eap_type, false);
        
        uci_set_value("wireless.wifinet1.ca_cert_name",  net->wan_wifi.ra[0].eap_ca_cert, false);
        if(str_not_null(net->wan_wifi.ra[0].eap_ca_cert))
            uci_set_value("wireless.wifinet1.ca_cert", FILE_WIFI1_NAME_CA, false);
        else
            uci_set_value("wireless.wifinet1.ca_cert", "", false);
        
        if (0 == safe_strcasecmp(net->wan_wifi.ra[0].eap_type, "ttls") || 0 == safe_strcasecmp(net->wan_wifi.ra[0].eap_type, "peap"))
        {
            uci_set_value("wireless.wifinet1.auth",  "EAP-MSCHAPV2", false);
            uci_set_value("wireless.wifinet1.client_cert", "", false);
            uci_set_value("wireless.wifinet1.client_cert_name", "", false);
            uci_set_value("wireless.wifinet1.priv_key", "", false);
            uci_set_value("wireless.wifinet1.priv_key_name", "", false);
            
        }
        else
        {
            uci_set_value("wireless.wifinet1.auth",  "", false);
            uci_set_value("wireless.wifinet1.client_cert_name",  net->wan_wifi.ra[0].eap_client_cert, false);
            if(str_not_null(net->wan_wifi.ra[0].eap_client_cert))
                uci_set_value("wireless.wifinet1.client_cert", FILE_WIFI1_NAME_CERT, false);
            else
                uci_set_value("wireless.wifinet1.client_cert", "", false);

            uci_set_value("wireless.wifinet1.priv_key_name",  net->wan_wifi.ra[0].eap_priv_key, false);
            if(str_not_null(net->wan_wifi.ra[0].eap_priv_key))
                uci_set_value("wireless.wifinet1.priv_key", FILE_WIFI1_NAME_KEY, false);
            else
                uci_set_value("wireless.wifinet1.priv_key", "", false);
        }
        uci_set_value("wireless.wifinet1.identity",  net->wan_wifi.ra[0].eap_identity, false);
        uci_set_value("wireless.wifinet1.password",  net->wan_wifi.ra[0].eap_pwd, false);
        if (0 != safe_strcasecmp(net->wan_wifi.ra[0].eap_type, "tls"))
            uci_set_value("wireless.wifinet1.auth",  "EAP-MSCHAPV2", false);
        else
            uci_set_value("wireless.wifinet1.auth",  "", false);
    }

    uci_set_value("wififailover.rule.enable", net->wan_wifi.failover_enable, false);
    uci_set_value("wififailover.rule.interval", net->wan_wifi.reconnect_intverval,false);
    //uci_set_value("wififailover.rule.url", net->check_url, false);

    uci_set_value("wififailover.wifi0.proto", net->wan_wifi.ra[0].proto, false);
    if (0 == safe_strcasecmp(net->wan_wifi.ra[0].proto, "dhcp"))
    {
      uci_del_value("wififailover.wifi0.ipaddr", false);
      uci_del_value("wififailover.wifi0.netmask", false);
      uci_del_value("wififailover.wifi0.gateway", false);
      uci_del_value("wififailover.wifi0.dns", false);
    }
    else if (0 == safe_strcasecmp(net->wan_wifi.ra[0].proto, "static"))
    {
      char value[BUF_64] = {0};
      uci_set_value("wififailover.wifi0.ipaddr", net->wan_wifi.ra[0].statics.ipaddr, false);
      uci_set_value("wififailover.wifi0.netmask", net->wan_wifi.ra[0].statics.netmask, false);
      uci_set_value("wififailover.wifi0.gateway", net->wan_wifi.ra[0].statics.gateway, false);
      sprintf(value, "%s %s", net->wan_wifi.ra[0].statics.dns1, net->wan_wifi.ra[0].statics.dns2);
      uci_set_value("wififailover.wifi0.dns", value, false);
    }
    else
    {
      LOG(DLOG_ERR, "Not Support wwan proto(%s)!", net->wan_wifi.ra[0].proto);
      goto exit;          
    }

    uci_set_value("wififailover.wifi0.ssid", net->wan_wifi.ra[0].rpssid, false);
    uci_set_value("wififailover.wifi0.bssid", net->wan_wifi.ra[0].rpbssid, false);
    safe_strcpy(net->wan_wifi.ra[0].encrypt, trans_encryp(net->wan_wifi.ra[0].rpencrypt));
    uci_set_value("wififailover.wifi0.encryption", net->wan_wifi.ra[0].encrypt, false);
    if(0 != safe_strcasecmp(net->wan_wifi.ra[0].rpencrypt, "Enterprise"))
    {
        uci_set_value("wififailover.wifi0.key",  net->wan_wifi.ra[0].rppassword, false);
        uci_set_value("wififailover.wifi0.auth",  "", false);
        uci_set_value("wififailover.wifi0.eap_type", "", false);
        uci_set_value("wififailover.wifi0.ca_cert_name", "", false);
        uci_set_value("wififailover.wifi0.ca_cert", "", false);
        uci_set_value("wififailover.wifi0.client_cert", "", false);
        uci_set_value("wififailover.wifi0.client_cert_name", "", false);
        uci_set_value("wififailover.wifi0.priv_key", "", false);
        uci_set_value("wififailover.wifi0.priv_key_name", "", false);
        uci_set_value("wififailover.wifi0.identity", "", false);
        uci_set_value("wififailover.wifi0.password", "", false);
    }
    else
    {
        uci_set_value("wififailover.wifi0.key", "", false);
        uci_set_value("wififailover.wifi0.eap_type",  net->wan_wifi.ra[0].eap_type, false);
        
        uci_set_value("wififailover.wifi0.ca_cert_name",  net->wan_wifi.ra[0].eap_ca_cert, false);
        if(str_not_null(net->wan_wifi.ra[0].eap_ca_cert))
            uci_set_value("wififailover.wifi0.ca_cert", FILE_WIFI1_NAME_CA, false);
        else
            uci_set_value("wififailover.wifi0.ca_cert", "", false);
        
        if (0 == safe_strcasecmp(net->wan_wifi.ra[0].eap_type, "ttls") || 0 == safe_strcasecmp(net->wan_wifi.ra[0].eap_type, "peap"))
        {
            uci_set_value("wififailover.wifi0.auth",  "EAP-MSCHAPV2", false);
            uci_set_value("wififailover.wifi0.client_cert", "", false);
            uci_set_value("wififailover.wifi0.client_cert_name", "", false);
            uci_set_value("wififailover.wifi0.priv_key", "", false);
            uci_set_value("wififailover.wifi0.priv_key_name", "", false);
            
        }
        else
        {
            uci_set_value("wififailover.wifi0.auth",  "", false);
            uci_set_value("wififailover.wifi0.client_cert_name",  net->wan_wifi.ra[0].eap_client_cert, false);
            if(str_not_null(net->wan_wifi.ra[0].eap_client_cert))
                uci_set_value("wififailover.wifi0.client_cert", FILE_WIFI1_NAME_CERT, false);
            else
                uci_set_value("wififailover.wifi0.client_cert", "", false);

            uci_set_value("wififailover.wifi0.priv_key_name",  net->wan_wifi.ra[0].eap_priv_key, false);
            if(str_not_null(net->wan_wifi.ra[0].eap_priv_key))
                uci_set_value("wififailover.wifi0.priv_key", FILE_WIFI1_NAME_KEY, false);
            else
                uci_set_value("wififailover.wifi0.priv_key", "", false);
        }
        uci_set_value("wififailover.wifi0.identity",  net->wan_wifi.ra[0].eap_identity, false);
        uci_set_value("wififailover.wifi0.password",  net->wan_wifi.ra[0].eap_pwd, false);
        if (0 != safe_strcasecmp(net->wan_wifi.ra[0].eap_type, "tls"))
            uci_set_value("wififailover.wifi0.auth",  "EAP-MSCHAPV2", false);
        else
            uci_set_value("wififailover.wifi0.auth",  "", false);
    }

    uci_set_value("wififailover.wifi1.proto", net->wan_wifi.ra[1].proto, false);
    if (0 == safe_strcasecmp(net->wan_wifi.ra[1].proto, "dhcp"))
    {
      uci_del_value("wififailover.wifi1.ipaddr", false);
      uci_del_value("wififailover.wifi1.netmask", false);
      uci_del_value("wififailover.wifi1.gateway", false);
      uci_del_value("wififailover.wifi1.dns", false);
    }
    else if (0 == safe_strcasecmp(net->wan_wifi.ra[1].proto, "static"))
    {
      char value[BUF_64] = {0};
      uci_set_value("wififailover.wifi1.ipaddr", net->wan_wifi.ra[1].statics.ipaddr, false);
      uci_set_value("wififailover.wifi1.netmask", net->wan_wifi.ra[1].statics.netmask, false);
      uci_set_value("wififailover.wifi1.gateway", net->wan_wifi.ra[1].statics.gateway, false);
      sprintf(value, "%s %s", net->wan_wifi.ra[1].statics.dns1, net->wan_wifi.ra[1].statics.dns2);
      uci_set_value("wififailover.wifi1.dns", value, false);
    }
    else
    {
      LOG(DLOG_ERR, "Not Support wwan proto(%s)!", net->wan_wifi.ra[1].proto);
      goto exit;          
    }

    uci_set_value("wififailover.wifi1.ssid", net->wan_wifi.ra[1].rpssid, false);
    uci_set_value("wififailover.wifi1.bssid", net->wan_wifi.ra[1].rpbssid, false);
    safe_strcpy(net->wan_wifi.ra[1].encrypt, trans_encryp(net->wan_wifi.ra[1].rpencrypt));
    uci_set_value("wififailover.wifi1.encryption", net->wan_wifi.ra[1].encrypt, false);
    if(0 != safe_strcasecmp(net->wan_wifi.ra[1].rpencrypt, "Enterprise"))
    {
        uci_set_value("wififailover.wifi1.key",  net->wan_wifi.ra[1].rppassword, false);
        uci_set_value("wififailover.wifi1.auth",  "", false);
        uci_set_value("wififailover.wifi1.eap_type", "", false);
        uci_set_value("wififailover.wifi1.ca_cert_name", "", false);
        uci_set_value("wififailover.wifi1.ca_cert", "", false);
        uci_set_value("wififailover.wifi1.client_cert", "", false);
        uci_set_value("wififailover.wifi1.client_cert_name", "", false);
        uci_set_value("wififailover.wifi1.priv_key", "", false);
        uci_set_value("wififailover.wifi1.priv_key_name", "", false);
        uci_set_value("wififailover.wifi1.identity", "", false);
        uci_set_value("wififailover.wifi1.password", "", false);
    }
    else
    {
        uci_set_value("wififailover.wifi1.key", "", false);
        uci_set_value("wififailover.wifi1.eap_type",  net->wan_wifi.ra[1].eap_type, false);
        
        uci_set_value("wififailover.wifi1.ca_cert_name",  net->wan_wifi.ra[1].eap_ca_cert, false);
        if(str_not_null(net->wan_wifi.ra[1].eap_ca_cert))
            uci_set_value("wififailover.wifi1.ca_cert", FILE_WIFI2_NAME_CA, false);
        else
            uci_set_value("wififailover.wifi1.ca_cert", "", false);
        
        if (0 == safe_strcasecmp(net->wan_wifi.ra[1].eap_type, "ttls") || 0 == safe_strcasecmp(net->wan_wifi.ra[1].eap_type, "peap"))
        {
            uci_set_value("wififailover.wifi1.auth",  "EAP-MSCHAPV2", false);
            uci_set_value("wififailover.wifi1.client_cert", "", false);
            uci_set_value("wififailover.wifi1.client_cert_name", "", false);
            uci_set_value("wififailover.wifi1.priv_key", "", false);
            uci_set_value("wififailover.wifi1.priv_key_name", "", false);
            
        }
        else
        {
            uci_set_value("wififailover.wifi1.auth",  "", false);
            uci_set_value("wififailover.wifi1.client_cert_name",  net->wan_wifi.ra[1].eap_client_cert, false);
            if(str_not_null(net->wan_wifi.ra[1].eap_client_cert))
                uci_set_value("wififailover.wifi1.client_cert", FILE_WIFI2_NAME_CERT, false);
            else
                uci_set_value("wififailover.wifi1.client_cert", "", false);

            uci_set_value("wififailover.wifi1.priv_key_name",  net->wan_wifi.ra[1].eap_priv_key, false);
            if(str_not_null(net->wan_wifi.ra[1].eap_priv_key))
                uci_set_value("wififailover.wifi1.priv_key", FILE_WIFI2_NAME_KEY, false);
            else
                uci_set_value("wififailover.wifi1.priv_key", "", false);
        }
        uci_set_value("wififailover.wifi1.identity",  net->wan_wifi.ra[1].eap_identity, false);
        uci_set_value("wififailover.wifi1.password",  net->wan_wifi.ra[1].eap_pwd, false);
        if (0 != safe_strcasecmp(net->wan_wifi.ra[1].eap_type, "tls"))
            uci_set_value("wififailover.wifi1.auth",  "EAP-MSCHAPV2", false);
        else
            uci_set_value("wififailover.wifi1.auth",  "", false);
    }

    //set wifi

    //set lte
    if(strstr(model_name, MODEL_NAME_MKGW8L) != NULL)
    {
        uci_set_value("network.lte.disabled",net->wan_lte.disable, false);
        uci_set_value("network.lte.metric",net->wan_lte.metric, false);
        uci_set_value("mwan3.lte_m1_w1.metric",net->wan_lte.metric, false);
        uci_set_value("network.lte.apn",net->wan_lte.apn, false);
        uci_set_value("network.lte.pin",net->wan_lte.pin, false);
        uci_set_value("network.lte.uname",net->wan_lte.uname, false);
        uci_set_value("network.lte.pwd",net->wan_lte.pwd, false);
    }

    //set lte
    uci_commit_config("mwan3");
    uci_commit_config("wireless");
    uci_commit_config("wififailover");
    uci_commit_config("network");


	ret = 0;
exit:		
	return ret;
}


int get_lan(network_lan_t *net) 
{
	int ret = 0;
	char value[BUF_8] = {0};

	uci_get_value("network.lan.ipaddr", net->lan.statics.ipaddr);
	uci_get_value("network.lan.netmask",net->lan.statics.netmask);
	uci_get_value("dhcp.lan.ignore", value);
	net->dhcps.enable = !atoi(value);

	return ret;	
}

int check_set_lan(network_lan_t *net)
{
	int ret = -1;
	if(!check_ip(net->lan.statics.ipaddr) || \
	    !check_ip(net->lan.statics.netmask))
		goto exit;
    ret = 0;
exit:
	return ret;
}

int set_lan(network_lan_t *net) 
{
	int ret = -1;
	char value[BUF_64] = {0};
	
	if(check_set_lan(net))
	{
		LOG(DLOG_ERR, "check_set_lan params error!");
		goto exit;
	}
	
    uci_set_value("network.lan.ipaddr", net->lan.statics.ipaddr, false);
	uci_set_value("network.lan.netmask",net->lan.statics.netmask, false);
	strcpy(value, net->dhcps.enable ? "0" : "1");
	uci_set_value("dhcp.lan.ignore", value, false);
	get_ip_netmax(net->lan.statics.ipaddr, net->lan.statics.netmask);
	{
		char ip_min[BUF_64] = {0};
		char ip_max[BUF_64] = {0};
		safe_strcpy(ip_min, get_ip_netmin(net->lan.statics.ipaddr, net->lan.statics.netmask));
		safe_strcpy(ip_max, get_ip_netmax(net->lan.statics.ipaddr, net->lan.statics.netmask));
		
		sprintf(net->dhcps.start, "%d", get_ip_substart(ip_min, net->lan.statics.netmask));
		uci_set_value("dhcp.lan.start", net->dhcps.start, false);
		sprintf(net->dhcps.limit, "%d", get_ip_limit(ip_min, ip_max));
	    uci_set_value("dhcp.lan.limit", net->dhcps.limit, false);

    }
    uci_commit_config("dhcp");
	uci_commit_config("network");	

    ret = 0;
exit:
	return ret;
}

int set_lan_wifi(network_lan_t *net, wifi_iface *ra) 
{
    int ret = -1;
	char value[BUF_64] = {0};
	
	if(check_set_lan(net))
	{
		LOG(DLOG_ERR, "check_set_lan params error!");
		goto exit;
	}
    if(check_set_wifi(ra))
	{
		LOG(DLOG_ERR, "check_set_wifi params error!");
		goto exit;
	}

    uci_set_value("network.lan.ipaddr", net->lan.statics.ipaddr, false);
	uci_set_value("network.lan.netmask",net->lan.statics.netmask, false);
	strcpy(value, net->dhcps.enable ? "0" : "1");
	uci_set_value("dhcp.lan.ignore", value, false);
	get_ip_netmax(net->lan.statics.ipaddr, net->lan.statics.netmask);
	{
		char ip_min[BUF_64] = {0};
		char ip_max[BUF_64] = {0};
		safe_strcpy(ip_min, get_ip_netmin(net->lan.statics.ipaddr, net->lan.statics.netmask));
		safe_strcpy(ip_max, get_ip_netmax(net->lan.statics.ipaddr, net->lan.statics.netmask));
		
		sprintf(net->dhcps.start, "%d", get_ip_substart(ip_min, net->lan.statics.netmask));
		uci_set_value("dhcp.lan.start", net->dhcps.start, false);
		sprintf(net->dhcps.limit, "%d", get_ip_limit(ip_min, ip_max));
	    uci_set_value("dhcp.lan.limit", net->dhcps.limit, false);

    }
    uci_commit_config("dhcp");
	uci_commit_config("network");	

	uci_set_value("wireless.default_radio0.disabled", ra->enable ? "0" : "1", false);

	uci_set_value("wireless.default_radio0.ssid", ra->ssid, false);
	uci_set_value("wireless.default_radio0.hidden", ra->hidessid ? "1" : "0", false);	
	uci_set_value("wireless.default_radio0.encryption", ra->encrypt, false);
	uci_set_value("wireless.default_radio0.key", ra->password, false);
	uci_commit_config("wireless");


    ret = 0;
exit:
    return ret;

}
int get_openvpn(network_openvpn_t *vpn) 
{
	int ret = 0;
	char value[BUF_8] = {0};

	uci_get_value("openvpn.openvpn.enable", vpn->enable);
	uci_get_value("openvpn.openvpn.conf",vpn->conf_file);
    if(SUCCESS == get_ip_addr("tun0", vpn->ipaddr))
        vpn->status = 1;

	return ret;	
}


extern const char *channels[];
int get_netinfo(netinfo_t *netinfo)
{
	int ret = 0;
	int channel = 0;
	char value[BUF_64] = {0};
	int netpri = 0;
	//static int *mem_netsts = NULL;
	//static int *mem_lterssi = NULL;
	static char lte_imsi[BUF_32] = {0};
	static char lte_iccid[BUF_32] = {0};
    char lte_rssi[BUF_32] = {0};
    char tmp[BUF_128] = {0};
    char command[BUF_256] = {0};
    char curr_wan[BUF_32] = {0};

	get_ip_addr("br-lan", netinfo->lanip);

	uci_get_value("network.globals.netpri", value);
	netpri = !!atoi(value);

	if(netpri){
        r_file("/tmp/wan_mode", curr_wan);
		if(0 == safe_strcmp(curr_wan, "ETH")){
			sprintf(netinfo->wanmode, "Ethernet");
			uci_get_value("network.wan.ifname", value);
			get_ip_addr(value, netinfo->wanip);
            sprintf(command, "ip route | grep \"default.*eth0.1\" | awk -F ' ' '{print $3}'");
            get_cmd_value(command, netinfo->gateway, sizeof(netinfo->gateway));
		}else if(0 == safe_strcmp(curr_wan, "WIFI")){
			sprintf(netinfo->wanmode, "WLAN");
			uci_get_value("network.wan1.ifname", value);
			get_ip_addr(value, netinfo->wanip);
            sprintf(command, "ip route | grep \"default.*apcli0\" | awk -F ' ' '{print $3}'");
            get_cmd_value(command, netinfo->gateway, sizeof(netinfo->gateway));
		}else if(0 == safe_strcmp(curr_wan, "LTE")){
			sprintf(netinfo->wanmode, "LTE");
			uci_get_value("network.wan2.ifname", value);
			get_ip_addr(value, netinfo->wanip);
            sprintf(command, "ip route | grep \"default.*usb0\" | awk -F ' ' '{print $3}'");
            get_cmd_value(command, netinfo->gateway, sizeof(netinfo->gateway));
		}else{
			safe_strcpy(netinfo->wanip, "N/A");	
		}
		if(str_yes_null(netinfo->wanip))
			safe_strcpy(netinfo->wanip, "N/A");		
	} else {
		uci_get_value("network.wan.defaultroute", value);
		if(0 == safe_strncmp(value, "0", 1)){
			sprintf(netinfo->wanmode, "LTE");
			get_ip_addr("usb0", netinfo->wanip);
            sprintf(command, "ip route | grep \"default.*usb0\" | awk -F ' ' '{print $3}'");
            get_cmd_value(command, netinfo->gateway, sizeof(netinfo->gateway));
		}else{
			uci_get_value("network.wan.ifname", value);
			if(0 == safe_strncmp(value, "eth", 3)){
				sprintf(netinfo->wanmode, "Ethernet");
			}else if(0 == safe_strncmp(value, "apcli", 5)){
				sprintf(netinfo->wanmode, "WLAN");
			}else{
				sprintf(netinfo->wanmode, "N/A");
			}
			get_ip_addr(value, netinfo->wanip);
            sprintf(command, "ip route | grep \"default.*%s\" | awk -F ' ' '{print $3}'", value);
            get_cmd_value(command, netinfo->gateway, sizeof(netinfo->gateway));
		}
		if(str_yes_null(netinfo->wanip))
			safe_strcpy(netinfo->wanip, "N/A");	
	}
	if(0 == safe_strcmp(netinfo->wanmode, "LTE"))
	{
	#if 0
		if(mem_lterssi == NULL)
			mem_lterssi = new_memint(0x4421);
		netinfo->lte_rssi = get_memint(mem_lterssi);
    #endif
        r_file("/tmp/lte/rssi", lte_rssi);
        netinfo->lte_rssi = atoi(lte_rssi);
        //uci_get_value("network.wan2.ifname", netinfo->lte_apn);
		if(str_yes_null(lte_imsi))
			r_file("/tmp/lte/imsi", lte_imsi);
		if(str_yes_null(lte_iccid)){
			r_file("/tmp/lte/iccid", lte_iccid);
		}
		if(isdigit(lte_imsi[0])){
			safe_strcpy(netinfo->lte_imsi, lte_imsi);
		}else{
			memset(lte_imsi, 0, sizeof(lte_imsi));
			unlink("/tmp/lte/imsi");
		}
		if(isdigit(lte_iccid[8])){
			safe_strcpy(netinfo->lte_iccid, &lte_iccid[8]);
		}else{
			memset(lte_iccid, 0, sizeof(lte_iccid));
			unlink("/tmp/lte/iccid");
		}
	}
    memset(value, 0, sizeof(value));
    getdns("/tmp/resolv.conf.auto", value);
    memcpy(netinfo->dns, value, sizeof(netinfo->dns));
	sprintf(netinfo->wifimode, "802.11b/g/n");
	iw_get_channel("ra0", &channel);
	sprintf(netinfo->channel,  "%d/%s", channel, get_frequency_by_channel(channel));
	return ret;
}

void network_restart(void)
{
    system("/etc/init.d/dnsmasq restart");
    system("/etc/init.d/quectel-CM restart");
    system("/etc/init.d/network restart");
    system("/etc/init.d/bleserve restart");
    system("/etc/init.d/sysled restart");
}

void delay_network_restart(void)
{
    safe_system("(sleep 1; \
    /etc/init.d/dnsmasq restart; \
    /etc/init.d/quectel-CM restart; \
    /etc/init.d/network restart; \
    /etc/init.d/bleserve restart) &", 1);
}


void wireless_restart(void)
{
    safe_system("/sbin/wifi && /etc/init.d/bleserve restart", 1);
}

sys_net_type_t get_current_net_type(void)
{
    char current_wan[64] = {0};
    sys_net_type_t net_type = NET_TYPE_ETH;
    
    r_file(CURRENT_WAN_FILE, current_wan);
    if(0 == str_cmp_no_case("wan", current_wan))
        net_type = NET_TYPE_ETH;
    else if(0 == str_cmp_no_case("wwan", current_wan))
        net_type = NET_TYPE_WIFI;
    else if(0 == str_cmp_no_case("lte", current_wan))
        net_type = NET_TYPE_LTE;
    
    return net_type;
}
int diagnosis_pid = 0;
bool diagnosis_fin = true;
int get_diagnosis(char *showdiagnosis, int size) 
{
    FILE *fp = NULL;
    char procpath[64];

    if (diagnosis_pid <= 0)
        return -1;

    // 已结束也不是错误，只表示无内容
    if (diagnosis_fin)
        goto read_file;

    snprintf(procpath, sizeof(procpath), "/proc/%d", diagnosis_pid);

    // 若子进程结束，标记为结束，但不要 -1
    if (access(procpath, R_OK) != 0)
        diagnosis_fin = true;

read_file:
    fp = fopen(F_SHOWDIAGNOSIS, "r");
    if (!fp) {
        showdiagnosis[0] = 0;
        return diagnosis_fin ? 0 : 1;
    }

    fread(showdiagnosis, 1, size - 1, fp);
    showdiagnosis[size - 1] = 0;
    fclose(fp);

    return diagnosis_fin ? 0 : 1;
}


int set_diagnosis(char *cmd) 
{
    int ret = -1;
    if (!diagnosis_fin) {
        // 上一次诊断还没结束
        return -2;   // busy
    }
    remove(F_SHOWDIAGNOSIS);
    if(safe_system_pid(cmd, 0, &diagnosis_pid))
        goto exit;
    diagnosis_fin = false;
    //diagnosis_pid++;
    ret = 0;
exit:
    return ret;
}


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

