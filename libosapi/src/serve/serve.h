/************************************************************************
#
#  Copyright (c) 2019-2029  MOKOTECHNOLOGY Co., Ltd.
#  All Rights Reserved
#
#  author: lichuanhe
#  create date: 2020-8-7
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
# Version     | Name             |Date           |Description
# ------------|------------------|---------------|-------------------
#  1.0.0      |lichuanhe         |2020-8-7       |Trial Version
#
*************************************************************************/


#ifndef __SERVE_H__
#define __SERVE_H__

/******************************************************************************
 *                               INCLUDES                                     *
 ******************************************************************************/

#include <unistd.h>  
#include <stdio.h> 
#include <stdlib.h>
#include <string.h>  
#include "common.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */

/******************************************************************************
 *                                 MACRO                                      *
 ******************************************************************************/

#define WEB_DIR "/etc_ro/web/"
#define RESOURCE_DIR WEB_DIR"res/" 

#define RESOURCE_DIR_WIFI "/etc_ro/wifi_res/"

#define OPENVPN_DIR            "/etc/openvpn/"
#define OPENVPN_CONF_FILE      "client.conf"



#define WIFI1_NAME_CA     "wifi1_ca.pem"
#define WIFI1_NAME_CERT   "wifi1_client.crt"
#define WIFI1_NAME_KEY    "wifi1_client.key"
#define WIFI2_NAME_CA     "wifi2_ca.pem"
#define WIFI2_NAME_CERT   "wifi2_client.crt"
#define WIFI2_NAME_KEY    "wifi2_client.key"


#define FILE_WIFI1_NAME_CA     RESOURCE_DIR_WIFI WIFI1_NAME_CA
#define FILE_WIFI1_NAME_CERT   RESOURCE_DIR_WIFI WIFI1_NAME_CERT
#define FILE_WIFI1_NAME_KEY    RESOURCE_DIR_WIFI WIFI1_NAME_KEY
#define FILE_WIFI2_NAME_CA     RESOURCE_DIR_WIFI WIFI2_NAME_CA
#define FILE_WIFI2_NAME_CERT   RESOURCE_DIR_WIFI WIFI2_NAME_CERT
#define FILE_WIFI2_NAME_KEY    RESOURCE_DIR_WIFI WIFI2_NAME_KEY



#define NAME_SCA     "sca"
#define NAME_CA     "ca"
#define NAME_CERT   "cert"
#define NAME_KEY    "key"

#define NAME_SCA_HTTPS     "sca_https"


#define FILE_SCA            RESOURCE_DIR NAME_SCA
#define FILE_CA             RESOURCE_DIR NAME_CA
#define FILE_CERT           RESOURCE_DIR NAME_CERT
#define FILE_KEY            RESOURCE_DIR NAME_KEY
#define FILE_SCA_HTTPS      RESOURCE_DIR NAME_SCA_HTTPS

#define MAX_UCI		16

typedef struct {
	char proto[BUF_32];
	char url[BUF_256];
	char inter_host[BUF_256];	
	char inter_port[BUF_32];
	char contimeout[BUF_64];
	char maxdata[BUF_64];
}tcp_st;

typedef struct {
	char proto[BUF_32];
	char url[BUF_256];
	char inter_host[BUF_256];	
	char inter_port[BUF_32];
	char maxdatalen[BUF_64];
}udp_st;

typedef struct {
	char proto[BUF_256];
	char username[BUF_256];
	char password[BUF_256];
	char url[BUF_256];
	char certtype[BUF_64];
    char certurl[BUF_256];
    char sca[BUF_128];
	char inter_url[BUF_256];
	char contimeout[BUF_64];
	char maxmisrsp[BUF_64];
	char maxmisrspcnt[BUF_64];
	char maxdata[BUF_64];
}http_st;

typedef struct{
	char proto[BUF_32];
	char inter_host[BUF_256];	
	char inter_port[BUF_32];	

	char certtype[BUF_64];	

	char clientid[BUF_256];
	char clean_session[BUF_8];
    char keepalive[BUF_16];	
    char version[BUF_8];
	char qos[BUF_8];
	char username[BUF_256 - 1];
	char password[BUF_256 - 1];
	char heartbeat[BUF_64];
	char contimeout[BUF_64];
	char maxdata[BUF_64];
	int lastwillset;
	char lastwillqos[BUF_8];
	//int lastwillretain;
	char lastwillTop[BUF_256];
	char lastwillpayload[BUF_256];

	char scanpubtopic[BUF_256];
    char scanpubqos[BUF_8];
	char rpcPubTop[BUF_256];
	char rpcSubTop[BUF_256];
	char communPubTop[BUF_256];
	char communSubTop[BUF_256];
    char rpcQos[BUF_8];

    char certurl[BUF_256];
	char sca[BUF_128];	
	char ca[BUF_128];
	char cert[BUF_128]; 
	char key[BUF_128];
}mqtt_st;

typedef struct{
	char timeval[BUF_64];
	char timeunit[BUF_8];
}time_cell_t;

typedef struct{
	char accessmode[BUF_16];
    //char upformat[BUF_64];
	//time_cell_t upintv;
	//time_cell_t onlineintv;
	http_st http;
	mqtt_st mqtt;
}service_t;


typedef struct{
	char upintv[BUF_64];
    char upformat[BUF_64];
	char onlineintv[BUF_64];
    char maxdata[BUF_64];

	char Uptime[BUF_8];
	char Uptype[BUF_8];
 	char Upadvdata[BUF_8];
	char Upconnectable[BUF_8];
    char Upscancount[BUF_8];
	char usbstore[BUF_8];
    

	char phytype[BUF_64];
	char activescan[BUF_8];
}ble_t;

typedef struct 
{
    char enable[BUF_16];//0:不保留beacon 1 保留beacon.
    char min_major[BUF_16];
    char max_major[BUF_16];
    char min_minor[BUF_16];
    char max_minor[BUF_16];
    char uuid[BUF_256];
}ibeacon_filter_t;

typedef struct 
{
    char    enable[BUF_16]; //0:不保留beacon 1 保留beacon.
    char    raw[BUF_256];
}unknown_filter_t;

typedef struct 
{
    char enable[BUF_16]; //0:不保留beacon 1 保留beacon.
    char namesp[BUF_256];
    char instance[BUF_256];
}eddystone_uid_filter_t;

typedef struct
{
    char enable[BUF_16];
    char url[BUF_256];
}eddystone_url_filter_t;

typedef struct
{
    char enable[BUF_16]; //0:不保留beacon 1 保留beacon.
    char version[BUF_16];  //0:0x00 / 1:0x01 /2:all 
}eddystone_tlm_filter_t;

typedef struct 
{
    char enable[BUF_16];
}bxp_acc_filter_t;


typedef struct 
{
    char enable[BUF_16];
}bxp_th_filter_t;

typedef struct 
{
    char enable[BUF_16];
    char single_press[BUF_16];
    char double_press[BUF_16];
    char long_press[BUF_16];
    char abnormal_inactivity[BUF_16];
}bxp_button_filter_t;

typedef struct 
{
    char enable[BUF_16];
    char id[BUF_256];
}bxp_tag_filter_t;

typedef struct 
{
    char enable[BUF_16];
	char min_major[BUF_16];
	char max_major[BUF_16];
	char min_minor[BUF_16];
	char max_minor[BUF_16];
	char uuid[BUF_256];
}bxp_ibeacon_filter_t;


typedef struct 
{
    char enable[BUF_16];
}bxp_deviceinfo_filter_t;

typedef struct 
{
    char    enable[BUF_16];
    char    delay_response_status[BUF_16];
    char    door_status[BUF_16];
    char    sensor_sensitivity[BUF_16];
    char    sensor_detection_status[BUF_16];
    char    min_major[BUF_16];
    char    max_major[BUF_16];
    char    min_minor[BUF_16];
    char    max_minor[BUF_16];
}mk_pir_filter_t;


typedef struct 
{
    char enable[BUF_16];
	char mfg_code[BUF_256];
}mk_tof_filter_t;

typedef struct 
{
    char enable[BUF_16];
	char mf_id[BUF_256];
    char adv_type[BUF_16];
}mk_nano_filter_t;


typedef struct{
	char fltrssi[BUF_64];
	char fltmac[BUF_256];
	char fltname[BUF_256];
	char fltrule[BUF_64];
	char fltdup[BUF_64];
    unknown_filter_t          unknown;
    ibeacon_filter_t          ibeacon;
    eddystone_uid_filter_t    eddystone_uid;
    eddystone_url_filter_t    eddystone_url;
    eddystone_tlm_filter_t    eddystone_tlm;
    bxp_acc_filter_t          bxp_acc;
    bxp_th_filter_t           bxp_th;
    bxp_button_filter_t       bxp_button;
    bxp_tag_filter_t          bxp_tag;
    bxp_ibeacon_filter_t      bxp_ibeacon;
    bxp_deviceinfo_filter_t   bxp_deviceinfo;
    mk_pir_filter_t           mk_pir;
	mk_tof_filter_t			  mk_tof;
    mk_nano_filter_t          mk_nano;
}ble_filter_t;

typedef struct{
	char enable[BUF_8];
	char uuid[BUF_64];
	char minor[BUF_16];
	char major[BUF_16];
	char rssi[BUF_8];
    char adv_interval[BUF_8];
    char tx_power_seq[BUF_8];
}ble_adv_t;


int get_ble(ble_t *ble);
int set_ble(ble_t *ble);
int get_service(service_t *sv);
int set_service(service_t *sv, bool need_prev);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* __BEACON_H__ */


