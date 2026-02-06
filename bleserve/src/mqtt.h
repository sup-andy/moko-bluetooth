
#ifndef __MQTT_H__
#define __MQTT_H__


#include <osapi.h>    
#include <mosquitto.h>


#define F_DEFCA         "/rom/etc_ro/web/res/defca"
#define F_SCA           "/etc_ro/web/res/sca"
#define F_CA            "/etc_ro/web/res/ca"
#define F_CERT          "/etc_ro/web/res/cert"
#define F_KEY           "/etc_ro/web/res/key"
#define F_SCA_HTTPS     "/etc_ro/web/res/sca_https"


typedef struct{
    int version;
	bool ssl;
	char type[BUF_64];	
	struct mosquitto *mosq;	
	int qos;	
	int keepalive;
	int contimeout;
	char host[BUF_256];
	int port;
	int noconnection;
	int disconnect;
	char clientid[BUF_256];
    bool clean_session;
	char username[BUF_256];
	char password[BUF_256];
	char scanpubtopic[BUF_256];
    int scanpubqos;
	char rpcPubTop[BUF_256];
	char rpcSubTop[BUF_256];
    int rpcPubQos;
	char communPubTop[BUF_256];	
	char communSubTop[BUF_256];
    int communPubQos;
    char sca[BUF_256];
    char ca[BUF_256];
    char cert[BUF_256];
    char key[BUF_256];
	char socks5_host[BUF_256];
	int socks5_port;	
	char socks5_username[BUF_256];
	char socks5_password[BUF_256];
	int willqos;
	int willretain;
	char willTop[BUF_256];
	char willPayload[BUF_256];
}mqtt_t;

#endif

 

 
