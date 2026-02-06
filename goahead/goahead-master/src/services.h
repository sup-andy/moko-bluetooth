#ifndef __SERVICES_H__
#define __SERVICES_H__
#include <osapi.h>

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */

#if 0
typedef struct {
	char proto[BUF_32];
	char url[BUF_256];
	char inter_host[BUF_256];	
	char inter_port[BUF_32];
}tcp_st;

typedef struct {
	char proto[BUF_32];
	char url[BUF_256];
	char inter_host[BUF_256];	
	char inter_port[BUF_32];
}udp_st;

typedef struct {
	char proto[BUF_32];
    char username[BUF_256];
	char password[BUF_256];
	char url[BUF_256];
	char inter_url[BUF_256];
}http_st;

typedef struct{
	char proto[BUF_32];
	char url[BUF_256];
	char inter_host[BUF_256];	
	char inter_port[BUF_32];	
	char proxyproto[BUF_32];
	char proxyurl[BUF_256];
	char inter_proxyhost[BUF_256];	
	char inter_proxyport[BUF_32];
    char inter_proxyusername[BUF_256];
	char inter_proxypassword[BUF_256];

	char certtype[BUF_64];	
	char certfrom[BUF_64];	
	char certurl[BUF_256];
	char cacertFile[BUF_128];
	char caFile[BUF_128];
	char clientcertFile[BUF_128];
	char clientkeyFile[BUF_128];

	char clientid[BUF_256];
	char qos[BUF_8];
    char username[BUF_256];
	char password[BUF_256];
	char heartbeat[BUF_64];
	char contimeout[BUF_64];

	char scanpubtopic[BUF_256];
	char rpcPubTop[BUF_256];
	char rpcSubTop[BUF_256];
	char communPubTop[BUF_256];
	char communSubTop[BUF_256];

	char sca[BUF_128];	
	char ca[BUF_128];
	char cert[BUF_128];	
	char key[BUF_128];		
}mqtt_st;

typedef struct{
    char accessmode[BUF_16];
	http_st http;
	mqtt_st mqtt;
	tcp_st 	tcp;
	udp_st	udp;
	char    uci[MAX_UCI][BUF_256];
	char    shell[BUF_512];
}service_t;

typedef struct{
	char fltrssi[BUF_64];
	char fltrule[BUF_64];
	char fltmac[BUF_256];
	char fltname[BUF_256];
	char fltraw[BUF_256];
	char fltdup[BUF_64];	
	char RawData[BUF_8];
	char iBeacon[BUF_8];
    char MkiBeacon[BUF_8];
    char MkiBeacon_3Axis[BUF_8];
    char BeaconXPro_HT[BUF_8];
    char BeaconXPro_3Axis[BUF_8];
    char Eddystone_TLM[BUF_8];
    char Eddystone_UID[BUF_8];
    char Eddystone_URL[BUF_8];

	char upformat[BUF_64];
	char Uptime[BUF_8];
	char Uptype[BUF_8];
	char Upmac[BUF_8];
	char Uprssi[BUF_8];
	char Upadvtype[BUF_8];
	char Upadvdata[BUF_8];
	char upintv[BUF_64];
	char upunit[BUF_8];
	char usbstore[BUF_8];

	char scanintv[BUF_64];
	char scanwindow[BUF_64];
	char phytype[BUF_64];
	char activescan[BUF_8];
}ble_t;
#endif

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif
