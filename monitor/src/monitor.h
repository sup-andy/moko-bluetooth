
#ifndef __MONITOR_H__
#define __MONITOR_H__
#include <osapi.h>

#define FAILOVER_CONFIG  "/etc/config/failover"
#define WIRELESS_CONFIG  "/etc/config/wireless"
#define NETWORK_CONFIG 	 "/etc/config/network"

#define FAILOVER_STATUS_CONFIG  "/etc/config/failover_status"

#define NETWORK_STARTTIME 25

#define HTTP_GET_HEADER         					\
		"GET / HTTP/1.1\r\n"					\
		"Host: %s:%s\r\n"						\
		"Accept: */*\r\n"						\
		"Accept-Encoding: deflate\r\n"			\
		"\r\n"
		
#define HTTP_DT_WTIMEOUT 1000
#define HTTP_DT_RTIMEOUT 2000
#define HTTP_CON_TIMEOUT 3000


typedef enum{
	NOT_CONNECTED = 0,
	CONNECTED = 1,
	DIS_CONNECTED = 2,	
}STS_CONNECTED;

typedef enum{
	ND_PROTO_HTTP = 0,
	ND_PROTO_HTTPS,
	ND_PROTO_ICMP,
}NETDETECT_PROTO;

typedef struct{
	bool enable;
	int proto;
	char host[BUF_256];
	char port[BUF_16];	
	int  nckretry;
	int  nckintv;
	int  nckcyc;
	
	time_t tm_cfg;
	int clientfd;
	SSL *ssl;
	SSL_CTX *ctx;
	SSL_METHOD *method;		
	struct addrinfo *saddr;
	
	int  failcnt;
	int *disnet;
	int *disser;

	int applyidx;
	sta_iface  sta[MAX_NETCHECK_LIST];
	time_t tm_statuscfg;
	time_t tm_wirelesscfg;
	time_t tm_networkcfg;
	int sta_status[MAX_NETCHECK_LIST];
}failover_et;

#endif
