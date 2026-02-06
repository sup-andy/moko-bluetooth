#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <openssl/ssl.h>
#include <netdb.h>
#include <sys/socket.h>

#include "http.h"
#include "bleserve.h"

#define HTTP_MAX_CONNECT_RETRY 3

#define HTTP_RECV_BUF_SIZE 4096
#define HTTP_SEND_BUF_SIZE 65536

#define HTTP_SOCKET_RECV_TIMEOUT  	100				//ms
#define HTTP_SOCKET_SEND_TIMEOUT 	1500			//ms

typedef enum{
	HTTP_NONE_TIMEOUT=0,
	HTTP_RECV_TIMEOUT=1,
	HTTP_SEND_TIMEOUT=2,
}HTTP_SKT_TIMEOUT;

#define CONTENT_TYPE_JSON  "application/json"
#define CONTENT_TYPE_HEX   "application/octet-stream"


#define GET_HEADER         					\
	"GET %s HTTP/1.1\r\n"  					\
    "Host: %s:%s\r\n"          				\
    "Accept: */*\r\n"          				\
    "Accept-Encoding: deflate\r\n"   		\
	"\r\n" 

#define GET_HEADER_BASIC         			\
	"GET %s HTTP/1.1\r\n"  					\
    "Host: %s:%s\r\n"          				\
    "Authorization: Basic %s\r\n"			\
    "Accept: */*\r\n"          				\
    "Accept-Encoding: deflate\r\n"    		\
    "\r\n" 

#define POST_HEADER         				\
	"POST %s HTTP/1.1\r\n"  				\
    "Host: %s:%s\r\n"          				\
    "Accept: application/json\r\n"          \
    "Accept-Encoding: deflate\r\n"    		\
    "Content-Type: %s\r\n"    \
    "Content-Length: %d\r\n"          		\
    "\r\n"
    
    
#define POST_HEADER_BASIC         			\
	"POST %s HTTP/1.1\r\n"					\
	"Host: %s:%s\r\n"		  				\
	"Authorization: Basic %s\r\n"			\
	"Accept: application/json\r\n"			\
	"Accept-Encoding: deflate\r\n"    		\
	"Content-Type: %s\r\n"	\
	"Content-Length: %d\r\n"		        \
	"\r\n"	   
    

// Send GET request
int GET_REQ(http_t *ht, uint32_t timeout, char *path, char *port, char *host) {
	char req[HTTP_SEND_BUF_SIZE] = {0};
    sprintf(req, GET_HEADER, path, host, port);
	return common_write(ht->ssl, ht->clientfd, req, strlen(req), 0, timeout);
}

// Send POST request
int POST_REQ(http_t *ht, uint32_t timeout, char *path, char *host, char *port, char *authbasic, char *argument, int len) {
	int ret = 0;
	int postlen = 0;
	int headlen = 0;
	char req[HTTP_SEND_BUF_SIZE] = {0};
    if(authbasic == NULL)
    	sprintf(req, POST_HEADER, path, host, port, ht->rptfmt ? CONTENT_TYPE_JSON : CONTENT_TYPE_HEX, len);
	else
		sprintf(req, POST_HEADER_BASIC, path, host, port, authbasic, ht->rptfmt ? CONTENT_TYPE_JSON : CONTENT_TYPE_HEX, len);

	headlen = strlen(req);
	if((ret = common_write(ht->ssl, ht->clientfd, req, headlen, 0, timeout)) <= 0)
		goto exit;
	postlen += headlen;
	if((ret = common_write(ht->ssl, ht->clientfd, argument, len, 0, timeout)) <= 0)
		goto exit;
	postlen += headlen;
exit:	
	if(ret > 0)
		ret = postlen;
	else if((ret == 0) && (len == 0))
		ret = postlen;
    return ret;
}


// Send PUT request
int PUT_REQ(http_t *ht, uint32_t timeout, char *path, char *host, char *port, char *content) {
    char req[HTTP_SEND_BUF_SIZE] = {0};
    sprintf(req, "PUT %s HTTP/1.1\r\nHost: %s:%s\r\n\r\n %s", path, host, content);
    return common_write(ht->ssl, ht->clientfd, req, strlen(req), 0, timeout);
}

// Recv COM response
int COM_RSP(http_t *ht, uint32_t timeout, char *resp, size_t size) {
    return common_read(ht->ssl, ht->clientfd, resp, size, 1, timeout);
}

int http_get(http_t *ht, char *path, char *resp, size_t size, int *timeout) {
	int ret = 0;
	if((ret = GET_REQ(ht, HTTP_SOCKET_SEND_TIMEOUT, path, ht->host, ht->port)) <= 0)
	{
		*timeout = !ret ? HTTP_SEND_TIMEOUT : HTTP_NONE_TIMEOUT;
		goto exit;
	}
	if((ret = COM_RSP(ht, HTTP_SOCKET_RECV_TIMEOUT, resp, size)) <= 0)
	{
		*timeout = !ret ? HTTP_RECV_TIMEOUT : HTTP_NONE_TIMEOUT;
		goto exit;
	}
exit:
	return ret;
}

int http_post(http_t *ht, char *path, char *argument, int len, char *resp, size_t size, int *timeout) {
	int ret = 0;
	if((ret = POST_REQ(ht, HTTP_SOCKET_SEND_TIMEOUT, path, ht->host, ht->port, ht->authbasic, argument, len)) <= 0)
	{
		*timeout = !ret ? HTTP_SEND_TIMEOUT : HTTP_NONE_TIMEOUT;
		goto exit;
	}
	if((ret = COM_RSP(ht, HTTP_SOCKET_RECV_TIMEOUT, resp, size)) <= 0) {
		*timeout = !ret ? HTTP_RECV_TIMEOUT : HTTP_NONE_TIMEOUT;
		goto exit;
	}
exit:
	return ret;
}

int parse_response(char *response) {
	int code = 0;
	char *p = NULL, *q = NULL;
	char str_code[BUF_32] = {0};
	
	if(memcmp(response, "HTTP/1.1", 8))
		Err_Goto(code, 0, exit);
	if(NULL == (p = strchr(response, ' ')))
		goto exit;
	
	p++;
	if(NULL == (q = strchr(p, ' ')))
		goto exit;	
	
	memcpy(str_code, p, q-p);
	code = atoi(str_code);
	
exit:		
	return code;
}
#if 0
int init_http_socket(http_t *ht)
{
	if(ht->https)
	{
		ht->ctx = SSL_CTX_new(ht->method);
		ht->ssl = SSL_new(ht->ctx);	
	}
	ht->mis_rspcnt = 0;
	return 0;
}
#endif
int init_http_socket(http_t *ht)
{
    if (ht->https)
    {
        ht->ctx = SSL_CTX_new(ht->method);
        if (!ht->ctx) {
            return -1;
        }

        /* 加载指定的 CA 文件 */
        if(0 == safe_strcasecmp(ht->type, "CA_CERT"))
        {
            if (SSL_CTX_load_verify_locations(ht->ctx, FILE_SCA_HTTPS, NULL) != 1) {
                LOG(DLOG_ERR, "Failed to load CA file: %s\n", FILE_SCA_HTTPS);
            }

            /* 启用服务器证书验证 */
            SSL_CTX_set_verify(ht->ctx, SSL_VERIFY_PEER, NULL);
            SSL_CTX_set_verify_depth(ht->ctx, 4);
        }

        ht->ssl = SSL_new(ht->ctx);
        if (!ht->ssl) {
            SSL_CTX_free(ht->ctx);
            ht->ctx = NULL;
            return -1;
        }
    }

    ht->mis_rspcnt = 0;
    return 0;
}

int connect_http_server(http_t *ht)
{
	if(ht->saddr == NULL)
		ht->saddr = getHostInfo(ht->host, ht->port, PROTO_TCP);
	ht->clientfd = establishConnection(ht->saddr, ht->contimeout);
	
	if (ht->clientfd == -1) {
		LOG(DLOG_ERR, "Failed to connect to: %s:%s \n", ht->host, ht->port);
		return -1;
	}
	
	make_skt_nonblock(ht->clientfd);
	
	if(ht->https)
	{	
		SSL_set_fd(ht->ssl, ht->clientfd);
		SSL_connect(ht->ssl);
		ShowCerts(ht->ssl);
		SSL_get_cipher(ht->ssl);
	}

	return 0;
}

int close_http_socket(http_t *ht)
{
	if(ht->https)
	{
		SSL_shutdown(ht->ssl);		
		SSL_CTX_free(ht->ctx);
		SSL_free(ht->ssl);
	}
	safe_close(ht->clientfd);
}

int load_httpconf(st_serv *serv)
{
	int ret = -1;
	char *p = NULL;
	http_t *ht = &serv->so.ht;
	char value[BUF_256] = {0};

	ht->rptfmt = serv->rptfmt;
	uci_get_value("bleserve.http.url",      value);
	if(0 == safe_strncmp(value, "http://", 7))
		ht->https = 0;
	else if(0 == safe_strncmp(value, "https://", 8))
		ht->https = 1;
	else {
		LOG(DLOG_ERR, "Invalid Url[%s]", value);
		goto exit;
	}
	
	ht->path[0] = '/';
	sscanf(value, "%*[^/]//%*[^/]/%[^\n]", &ht->path[1]);
	sscanf(value, "%*[^/]//%[^/]/", ht->host);
	if(NULL == (p = strchr(ht->host, ':')))
	{
		if(ht->https)
			strcpy(ht->port, "443");
		else
			strcpy(ht->port, "80");
	}
	else
	{
		*p++ = '\0';
		strcpy(ht->port, p);
	}
	uci_get_value("bleserve.http.username", ht->username);
	uci_get_value("bleserve.http.password", ht->password);
	uci_get_value("bleserve.http.certtype", ht->type);
	//uci_get_value("bleserve.http.sca", ht->sca);
	uci_get_value("bleserve.http.contimeout",      value);
	ht->contimeout = atoi(value);
	uci_get_value("bleserve.server.maxdata",  value);
	serv->maxjson = atoi(value) ? atoi(value) : 128;
	uci_get_value("bleserve.http.maxmisrsp",  value);
	ht->max_mis_rspcnt = atoi(value);
	ret = 0;
exit:	
	return ret;
}

int http_send_srmsg(void *arg)
{
	int ret = 0;
	int timeout = 0;
	static int limitcnt = 0;
	st_serv *serv = arg;
	http_t *ht = &serv->so.ht;
	char resp[HTTP_RECV_BUF_SIZE] = {0};
	
	if(ht->clientfd == -1)
	{
		if(ht->https)
			LOG(DLOG_NOTICE, "Initialize HTTPS!");
		else
			LOG(DLOG_NOTICE, "Initialize HTTP!");
		init_http_socket(ht);
		if(connect_http_server(ht))	
		{
			close_http_socket(ht);
            w_file(DISSERVER, "w", "1");
			Err_Goto(ret, 1, exit);
		}
	}
	w_file(DISSERVER, "w", "0");
	ret = http_post(ht, ht->path, serv->postbuff, serv->postlen, resp, HTTP_RECV_BUF_SIZE, &timeout);	
	if(ret < 0)
	{
		LOG(DLOG_ERR, "post error, close socket.\n");
		close_http_socket(ht);
		Err_Goto(ret, (ret == -1) ? 1 : 0, exit);
	} else if(ret == 0) {
		//no req data write or rsp read timeout
		if(timeout == HTTP_SEND_TIMEOUT) {
			LOG(DLOG_ERR, "lost server....\n");
			close_http_socket(ht);
			Err_Goto(ret, 1, exit);
		} else if(timeout == HTTP_RECV_TIMEOUT) {
			ht->mis_rspcnt++;
			if((ht->max_mis_rspcnt > 0) && (ht->mis_rspcnt >= ht->max_mis_rspcnt))
			{
				LOG(DLOG_ERR, "exceed max miss httprsp count(%d), close socket.\n", ht->max_mis_rspcnt);
				close_http_socket(ht);
				Err_Goto(ret, 0, exit);			
			}
		}
	} else {
		ret = parse_response(resp);
		if((200 != ret) && (0 != ret))
			CNTLIMIT_LOG(&limitcnt, 100, DLOG_ERR, "post response err code = %d. req=%s.", ret, resp);
	}
	ret = 0;
exit:	
	return ret;
}

int init_http(st_serv *serv)
{
    int retry = 0;
    http_t *ht = &serv->so.ht;
    char t_value[BUF_8] = {0};

    if (ht->https) {
    #if (SSLEAY_VERSION_NUMBER < 0x1010007fL)
        OPENSSL_add_all_algorithms_conf();
        SSL_library_init();
        ht->method = (SSL_METHOD *)TLSv1_2_client_method();
    #else
        ht->method = (SSL_METHOD *)TLS_client_method();
    #endif
    }

tryagain:

    LOG(DLOG_NOTICE, "Initialize HTTP%s!", ht->https ? "S" : "");
    init_http_socket(ht);

    // === [1] 尝试连接，失败则重试 ===
    for (retry = 0; connect_http_server(ht); retry++) {
        LOG(DLOG_NOTICE, "[http%s://%s:%s] can't be connected (retry %d)!",
            ht->https ? "s" : "", ht->host, ht->port, retry);

        if (retry > HTTP_MAX_CONNECT_RETRY || access(BLE_VERSION_PATH0, F_OK))
            break;

        sleep(2);
    }

    // === [2] 如果连接失败多次，clientfd 仍可能为 -1，这里必须判断 ===
    if (ht->clientfd < 0) {
        LOG(DLOG_ERR, "HTTP connection failed after %d retries, aborting init.", retry);
        set_memint(serv->disser, 1); // 标记连接失败
        w_file(DISSERVER, "w", "1");
        return -1; // 直接返回
    }

    // === [3] 用户认证逻辑 ===
    if (str_not_null(ht->username) || str_not_null(ht->password)) {
        int ret = 0;
        int timeout = 0;
        char loginpath[BUF_256] = {0};
        char content[BUF_256] = {0};
        char authbasic[BUF_512] = {0};
        char resp[HTTP_RECV_BUF_SIZE] = {0};

        safe_strcpy(loginpath, ht->path);

        // 生成 base64 认证字符串
        if (ht->authbasic == NULL) {
            sprintf(authbasic, "%s:%s", ht->username, ht->password);
            ht->authbasic = base64_encode(authbasic, strlen(authbasic));
        }

        // 再次确认 fd 有效
        if (ht->clientfd >= 0 && retry <= HTTP_MAX_CONNECT_RETRY) {
            ret = http_post(ht, loginpath, content, strlen(content), resp, HTTP_RECV_BUF_SIZE, &timeout);

            if (ret < 0) {
                LOG(DLOG_ERR, "POST error, closing socket and retrying...");
                close_http_socket(ht);
                goto tryagain;
            } else if (ret == 0) {
                LOG(DLOG_WARN, "HTTP POST timeout, no data sent/received.");
            } else {
                w_file(DISSERVER, "w", "0");
                int code = parse_response(resp);
                if (code != 200 && code != 0)
                    LOG(DLOG_ERR, "HTTP POST response error code = %d", code);
            }
        } else {
            LOG(DLOG_ERR, "Invalid clientfd (%d), skip POST.", ht->clientfd);
        }
    }

    // === [4] 设置状态与回调 ===
    set_memint(serv->disser, retry > HTTP_MAX_CONNECT_RETRY ? 1 : 0);
    if(retry)
        snprintf(t_value, sizeof(t_value), "%d", 1);
    else
        snprintf(t_value, sizeof(t_value), "%d", 0);
    w_file(DISSERVER, "w", t_value);
    serv->send = http_send_srmsg;

    return 0;
}


int stop_http(st_serv *serv)
{
	http_t *ht = &serv->so.ht;	
	close_http_socket(ht);
	if(ht->saddr != NULL)
		freeaddrinfo(ht->saddr);
	safe_free(ht->authbasic);
}

