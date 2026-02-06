
#ifndef __BLESERVE_H__
#define __BLESERVE_H__
#include <osapi.h>
#include <curl/curl.h>
#include <sys/socket.h>
#include <sys/un.h>

//#include "http.h"
//#include "mqtt.h"
//#include "pro_udp.h"
//#include "pro_tcp.h"
#include "sl_ble_user.h"
//#include "unknown.h"

#include "ble_user.h"



#define MAX_HEXBUF_SIZE   (1024*300)
#define MSG_MAX_JSON  1024


#define RBUF_MAX_SIZE  4096
#define SCAN_TIME_INV 15
#define seq_after(a,b) (((int16_t)(b)-(int16_t)(a))<0)
#define seq_before(a,b) (((int16_t)(a)-(int16_t)(b))<0)

typedef enum{
	SE_HTTP = 1,
	SE_MQTT = 2,
	SE_TCP = 3,
	SE_UDP = 4,
}SE_PROTO;

typedef enum{
	NILL_FIFO = 0,
	RAW_FIFO = 1,
	BEACON_FIFO = 2,
}CUST_FIFO;
	
typedef enum{
	FLT_NONE = 0,
	FLT_MAC_NAME_RAW = 1,
	FLT_MAC__NAME__RAW = 2,
	FLT_MAC_NAME__RAW = 3,
	FLT_MAC_RAW__NAME = 4,
}FILTER_RULES;


typedef enum{
	CFG_FLT_MAC = 0x4,
	CFG_FLT_NAME = 0x2,
	CFG_FLT_RAW = 0x1,
}CFG_FILTER;

typedef enum{
	RPT_HEX = 0,
	RPT_JSON = 1,
	//RPT_JSON_LTM = 2,	
	//RPT_JSON_PRE = 3,
}RPT_FORMAT;

typedef int (*send_srmsg)(void *arg);
typedef int (*send_srcommsg)(void *arg);

typedef enum{
	WAIT_NONE =0,
	WAIT_DOING =1,
	WAIT_DONE =2,
}WAIT_STS;

typedef struct{
	int waiting;
	char macaddr[MAC_HEX_LEN];
	uint8_t mactype;
}wait_mac_t;

typedef struct{
	ble_phy_filter_t phytype;
	esp_ble_scan_type_t activescan;
}lwbt_config;

typedef struct{
	int enabled;
	int synctick;
	lwbt_config config;
    int uart_fd;
    int ble_socket_fd;
    struct sockaddr_un server_addr;
    sem_t  *uart_rxsem;
    sem_t  *blescan_process_sem;
}st_lwbt;


typedef struct{
    int running_flag;
	pthread_t tid_uart_rcv;
    pthread_t tid_ble_deal;
    pthread_t tid_send_ble2;
	st_lwbt lwbt;
}bleserve_t;

#endif

 

 
