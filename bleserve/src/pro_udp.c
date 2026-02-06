#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "pro_udp.h"
#include "bleserve.h"

#define UDP_MAX_CONNECT_RETRY 3

#define UDP_RECV_BUF_SIZE 4096
#define UDP_SEND_BUF_SIZE 4096

#define UDP_SOCKET_RECV_TIMEOUT  	10				//ms
#define UDP_SOCKET_SEND_TIMEOUT 	1500			//ms

typedef enum{
	UDP_NONE_TIMEOUT=0,
	UDP_RECV_TIMEOUT=1,
	UDP_SEND_TIMEOUT=2,
}UDP_SKT_TIMEOUT;
	

int udp_post(udp_t *ut, char *argument, int len) {
	return writen(ut->clientfd, argument, len);
}

int init_udp_socket(udp_t *ut)
{
	return 0;
}

int connect_udp_server(udp_t *ut)
{
	if(ut->saddr == NULL)
		ut->saddr = getHostInfo(ut->host, ut->port, PROTO_UDP);
	ut->clientfd = establishConnection(ut->saddr, 0);
	
	if (ut->clientfd == -1) {
		LOG(DLOG_ERR, "Failed to connect to: %s:%s \n", ut->host, ut->port);
		return -1;
	}
	
	return 0;
}

int close_udp_socket(udp_t *ut)
{
	safe_close(ut->clientfd);
}

int load_udpconf(st_serv *serv)
{
	int ret = -1;
	char *p = NULL;
	char value[BUF_64] = {0};
	udp_t *ut = &serv->so.ut;
	
	uci_get_value("bleserve.udp.host",      ut->host);
	uci_get_value("bleserve.udp.port",      ut->port);
	uci_get_value("bleserve.udp.maxdatalen",  value);
	serv->maxhex = atoi(value) ? atoi(value) : 1400;

	ret = 0;
exit:	
	return ret;
}

int udp_send_srmsg(void *arg)
{
	int ret = 0;
	int timeout = 0;
	st_serv *serv = arg;
	udp_t *ut = &serv->so.ut;
	char resp[UDP_RECV_BUF_SIZE] = {0};
	if(ut->clientfd == -1)
	{
		LOG(DLOG_NOTICE, "Initialize UDP!");
		init_udp_socket(ut);
		if(connect_udp_server(ut))	
			goto exit;
	}
	ret = udp_post(ut, serv->postbuff, serv->postlen);
	if(ret < 0)
	{
		LOG(DLOG_ERR, "post error, close socket.\n");
		close_udp_socket(ut);
		goto exit;
	} else if(ret == 0) {
		LOG(DLOG_ERR, "lost server....\n");
		goto exit;
	} else {
		//do nothing;
	}
	return 0;
exit:
	return 1;
}

int init_udp(st_serv *serv)
{
	udp_t *ut = &serv->so.ut;
	int retry = 0;
	
tryagain:
	LOG(DLOG_NOTICE, "Initialize UDP!");
	init_udp_socket(ut);
	for(retry = 0; connect_udp_server(ut); retry++)	
	{
		LOG(DLOG_NOTICE, "[udp://%s:%s] can't be connected, retrytime = %d!", ut->host, ut->port, retry);
		if((retry > UDP_MAX_CONNECT_RETRY) || (access("/etc/bleversion", F_OK)))
			break;
		sleep(2); 
	}
	set_memint(serv->disser, retry > UDP_MAX_CONNECT_RETRY ? 1 : 0);
	serv->send = udp_send_srmsg;

	return 0;
}

int stop_udp(st_serv *serv)
{
	udp_t *ut = &serv->so.ut;	
	close_udp_socket(ut);
	if(ut->saddr != NULL)
		freeaddrinfo(ut->saddr);
}

