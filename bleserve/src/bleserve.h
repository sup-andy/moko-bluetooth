
#ifndef __BLESERVE_H__
#define __BLESERVE_H__
#include <osapi.h>
#include <curl/curl.h>

#include "http.h"
#include "mqtt.h"
#include "pro_udp.h"
#include "pro_tcp.h"
#include "scan_dup_filter.h"
#include "sl_ble_user.h"
#include "ble_conn_comm.h"
#include "unknown.h"

#include "ble_user.h"
#include "dual_ble_process.h"


#include "msgdata.h"

#define MAX_HEXBUF_SIZE   (1024*300)
#define MSG_MAX_JSON  1024


typedef enum{
	SE_HTTP = 1,
	SE_MQTT = 2,
	SE_TCP = 3,
	SE_UDP = 4,
}SE_PROTO;


typedef enum{
	RPT_HEX = 0,
	RPT_JSON_RAW = 1,
	RPT_JSON_PARSE = 2,
	//RPT_JSON_LTM = 2,	
	//RPT_JSON_PRE = 3,
}RPT_FORMAT;

typedef int (*send_srmsg)(void *arg);
typedef int (*send_srcommsg)(void *arg);



typedef struct{
	struct at_cmd{
		//int scanintv;
		//int scanwindow;
		int phytype;
		int activescan;
	}at;
    scan_filter_rule_t 	ble_filter_rule;
    dup_rule_t 			ble_dup_rule;
    ble_ibeacon_adv_t   ble_adv;
    uint8_t ble_beacon_comm_timeout;
}lwbt_config;

typedef struct{
	int enabled;
	int synctick;
	lwbt_config config;
    int uart_fd;
    sem_t  *uart_rxsem;
    sem_t  *blescan_process_sem;
}st_lwbt;


typedef struct {
    pthread_t tid_power_losss_monitor;
	pthread_t tid_send_serv_idata;
    pthread_t tid_hnd_ble_conn;
    pthread_t tid_hnd_ble2_scan_data;
	
	pthread_t mosqid;
		
	int cachetime;
	SE_PROTO mode;
	union {
		http_t	ht;
		mqtt_t	mt;
		tcp_t	tt;
		udp_t	ut;
	}so;
	int enabled;
	int postintv;
	int onlineintv;
	beacon_type_t accept;
	struct rptopt{
		int timestamp;
		int type;
		int data;
		int connectable;
		int scan_count;
	}rpt;
	RPT_FORMAT rptfmt;
	//int cptrssi;
	int maxhex;
	int maxjson;	
	int usbstore;
	char macaddr[MAC_HEX_LEN];
	int *disser;
	int *disnet;
	int *netsts;
	int knetsts;
	send_srmsg send;	
	send_srcommsg send_rpc;
	send_srcommsg send_cmn;
	long lastpost;
	//long lastpostok;
	long lastonline;
	int postlen;
	char *postbuff;
    char *postbuff_rpc;
    int postlen_rpc;
    char *postbuff_cmn;
    int postlen_cmn;

	int upgradestate;
}st_serv;

typedef struct{
	int enable;	
    int running_flag;
	pthread_t tid_uart_rcv;
    pthread_t tid_ble_deal;
	st_lwbt lwbt;
	st_serv serv;
    int8_t timezone;
}bleserve_t;

#endif

 

 
