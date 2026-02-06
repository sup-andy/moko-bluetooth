#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "pro_tcp.h"
#include "bleserve.h"

#define TCP_MAX_CONNECT_RETRY 3

#define TCP_RECV_BUF_SIZE 4096
#define TCP_SEND_BUF_SIZE 65536

#define TCP_SOCKET_RECV_TIMEOUT  	10				//ms
#define TCP_SOCKET_SEND_TIMEOUT 	1500			//ms

typedef enum{
	TCP_NONE_TIMEOUT=0,
	TCP_RECV_TIMEOUT=1,
	TCP_SEND_TIMEOUT=2,
}TCP_SKT_TIMEOUT;
	

int tcp_post(tcp_t *tt, char *argument, int len, char *resp, size_t size, int *timeout) {
	int ret = 0;
	if((ret = common_write(tt->ssl, tt->clientfd, argument, len, 0, TCP_SOCKET_SEND_TIMEOUT)) <= 0)
	{
		*timeout = !ret ? TCP_SEND_TIMEOUT : TCP_NONE_TIMEOUT;
		goto exit;	
	}
	if((ret = common_read(tt->ssl, tt->clientfd, resp, size, 1, TCP_SOCKET_RECV_TIMEOUT)) <= 0)
	{
		*timeout = !ret ? TCP_RECV_TIMEOUT : TCP_NONE_TIMEOUT;
		goto exit;
	}
exit:
	return ret;
}

int init_tcp_socket(tcp_t *tt)
{
	if(tt->tcps)
	{
		tt->ctx = SSL_CTX_new(tt->method);
		tt->ssl = SSL_new(tt->ctx);	
	}

	return 0;
}

int connect_tcp_server(tcp_t *tt)
{
	if(tt->saddr == NULL)
		tt->saddr = getHostInfo(tt->host, tt->port, PROTO_TCP);
	tt->clientfd = establishConnection(tt->saddr, tt->contimeout);
	
	if (tt->clientfd == -1) {
		LOG(DLOG_ERR, "Failed to connect to: %s:%s \n", tt->host, tt->port);
		return -1;
	}
	
	make_skt_nonblock(tt->clientfd);
	
	if(tt->tcps)
	{	
		SSL_set_fd(tt->ssl, tt->clientfd);
		SSL_connect(tt->ssl);
		ShowCerts(tt->ssl);
		SSL_get_cipher(tt->ssl);
	}

	return 0;
}

int close_tcp_socket(tcp_t *tt)
{
	if(tt->tcps)
	{
		SSL_shutdown(tt->ssl);		
		SSL_CTX_free(tt->ctx);
		SSL_free(tt->ssl);
	}
	safe_close(tt->clientfd);
}

int load_tcpconf(st_serv *serv)
{
	int ret = -1;
	char *p = NULL;
	char value[BUF_64] = {0};
	tcp_t *tt = &serv->so.tt;
	
	uci_get_value("bleserve.tcp.host",      tt->host);
	uci_get_value("bleserve.tcp.port",      tt->port);
	uci_get_value("bleserve.tcp.contimeout",      value);
	tt->contimeout = atoi(value);
	uci_get_value("bleserve.tcp.maxdata",  value);
	serv->maxjson = atoi(value) ? atoi(value) : 128;

	ret = 0;
exit:	
	return ret;
}

int tcp_send_srmsg(void *arg)
{
	int ret = 0;
	int timeout = 0;
	st_serv *serv = arg;
	tcp_t *tt = &serv->so.tt;
	char resp[TCP_RECV_BUF_SIZE] = {0};
	if(tt->clientfd == -1)
	{
		LOG(DLOG_NOTICE, "Initialize TCP!");
		init_tcp_socket(tt);
		if(connect_tcp_server(tt))	
			goto exit;
	}
	ret = tcp_post(tt, serv->postbuff, serv->postlen, resp, TCP_RECV_BUF_SIZE, &timeout);
	if(ret < 0)
	{
		LOG(DLOG_ERR, "post error, close socket.\n");
		close_tcp_socket(tt);
		goto exit;
	} else if(ret == 0) {
		//no req data write or rsp read timeout
		if(timeout == TCP_SEND_TIMEOUT)
		{
			LOG(DLOG_ERR, "lost server....\n");
			goto exit;
		}
	} else {
		//do nothing;
	}
	return 0;
exit:
	return 1;
}

int init_tcp(st_serv *serv)
{
	tcp_t *tt = &serv->so.tt;
	int retry = 0;
	if(tt->tcps)
	{
		#if(SSLEAY_VERSION_NUMBER < 0x1010007fL)
			OPENSSL_add_all_algorithms_conf();
			SSL_library_init();
			tt->method = (SSL_METHOD *)TLSv1_2_client_method();
		#else
			tt->method = (SSL_METHOD *)TLS_client_method();
		#endif
	}
	
tryagain:

	LOG(DLOG_NOTICE, "Initialize TCP!");
	init_tcp_socket(tt);
	for(retry = 0; connect_tcp_server(tt); retry++)	
	{
		LOG(DLOG_NOTICE, "[tcp%s://%s:%s] can't be connected, retrytime = %d!", tt->tcps ? "s" : "",  tt->host, tt->port, retry);
		if((retry > TCP_MAX_CONNECT_RETRY) || (access("/etc/bleversion", F_OK)))
			break;
		sleep(2); 
	}
	set_memint(serv->disser, retry > TCP_MAX_CONNECT_RETRY ? 1 : 0);
	serv->send = tcp_send_srmsg;

	return 0;
}

int stop_tcp(st_serv *serv)
{
	tcp_t *tt = &serv->so.tt;	
	close_tcp_socket(tt);
	if(tt->saddr != NULL)
		freeaddrinfo(tt->saddr);
}

