
#ifndef __HTTP_H__
#define __HTTP_H__


    
#include <osapi.h>
#include <openssl/ssl.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/err.h>
#include <openssl/dh.h>

typedef struct{
	bool https;
	int rptfmt;
	int clientfd;
	SSL *ssl;
	SSL_CTX *ctx;
	SSL_METHOD *method;	
	struct addrinfo *saddr;
	char path[BUF_256];	
	char host[BUF_256];
	char port[BUF_16];
	char username[BUF_256];
	char password[BUF_256];
	char *authbasic;
    char type[BUF_64];
	char sca[BUF_128];	
	int contimeout;
	int mis_rspcnt;
	int max_mis_rspcnt;
}http_t;

#endif

 

 
