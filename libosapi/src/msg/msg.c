#include "msg.h"
#include "system.h"
#include <sys/un.h>
#include <netinet/tcp.h>
#include <openssl/ssl.h>
#include <netdb.h>
#include <sys/socket.h>

/******************************************************************************
 *                         PRIVATE FUNCTIONS                                  *
 ******************************************************************************/
/*******************************************************************************
 * Function:
 *    static SINT32 WaitDataAvailable(SINT32 iFd, UINT32 nTimeOut)
 * Description:
 *    Wait for available data until timeout
 * Parameters:
 *    iFd      (IN) socket file descriptor 
 *    nTimeOut (IN) Time for timeout
 * Returns:
 *    >0:success; 0 timeout; others,error
 *******************************************************************************/
static SINT32 WaitDataAvailable(SINT32 iFd, UINT32 nTimeOut);


/******************************************************************************
 *                               FUNCTIONS                                    *
 ******************************************************************************/

/*******************************************************************************
 * Function:
 *    static SINT32 WaitDataAvailable(SINT32 iFd, UINT32 nTimeOut)
 * Description:
 *    Wait for available data until timeout
 * Parameters:
 *    iFd      (IN) socket file descriptor 
 *    nTimeOut (IN) Time for timeout
 * Returns:
 *    >0:success; 0 timeout; others,error
 *******************************************************************************/
static SINT32 WaitDataAvailable(SINT32 iFd, UINT32 nTimeOut)
{
    struct timeval stTv;
    fd_set fsReadFds;
    SINT32 iRc;

    FD_ZERO(&fsReadFds);
    FD_SET(iFd, &fsReadFds);

    stTv.tv_sec = nTimeOut / MSECS_IN_SEC;
    stTv.tv_usec = (nTimeOut % MSECS_IN_SEC) * USECS_IN_MSEC;

    iRc = select(iFd + 1, &fsReadFds, NULL, NULL, &stTv);
    if ((iRc > 0) && (FD_ISSET(iFd, &fsReadFds)))
    {
        return 1;
    }
    else if(iRc == 0)
    {
        return 0;
    }
	else 
	{
		return -1;
	}
}

/*******************************************************************************
 * Function:
 *    SINT32 InetServerInit(SINT32 iDomain, SINT32 iPort, SINT32 iType, SINT32 iBackLog, SINT32 *iSkFd)
 * Description:
 *    This function creates and initializes a TCP or UDP listening socket
 *    for an application.
 * Parameters:
 *    iDomain  (IN) Specifies whether it is a client-side socket or 
 *                  server-side socket.
 *    iPort    (IN) The application TCP or UDP port.
 *    iType    (IN) The socket type, either SOCK_STREAM or SOCK_DGRAM.
 *    iBackLog (IN) Number of connections to queue. 
 *    iFd      (OUT)The socket file descriptor. 
 * Returns:
 *    0,success;others,err
 *******************************************************************************/
SINT32 InetServerInit(SINT32 iDomain, SINT32 iPort, SINT32 iType, SINT32 iBackLog, SINT32 *iSkFd) 
{
    SINT32 iFd;
    SINT32 iOptVal;

    /* Create a TCP or UDP based socket */
    if ((iFd = socket(iDomain, iType, 0)) < 0)
    {
        LOG(DLOG_ERR, "socket errno=%d port=%d reason:%s\n", errno, iPort, strerror(errno));
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }

    /* Set socket options */
    iOptVal = 1;
    if (setsockopt(iFd, SOL_SOCKET, SO_REUSEADDR, &iOptVal, sizeof(iOptVal)) < 0)
    {
        LOG(DLOG_ERR, "setsockopt errno=%d port=%d fd=%d reason:%s\n", 
            errno, iPort, iFd, strerror(errno));
        close(iFd);
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }

    /* Set up the local address */
    if (iDomain == AF_INET)
    {
        struct sockaddr_in stServerAddr;

        if (iType == SOCK_DGRAM)
        {
            /* set option for getting the to ip address. */
            if (setsockopt(iFd, IPPROTO_IP, IP_PKTINFO, &iOptVal, sizeof(iOptVal)) < 0)
            {
                LOG(DLOG_ERR, "setsockopt errno=%d port=%d fd=%d reason:%s\n", 
                    errno, iPort, iFd, strerror(errno));
                close(iFd);
                *iSkFd = MSG_INVALID_FD;
                return -1;
            }
        }

        memset(&stServerAddr, 0, sizeof(stServerAddr));
        stServerAddr.sin_family = AF_INET;
        stServerAddr.sin_port   = htons(iPort);
        stServerAddr.sin_addr.s_addr  = htonl(INADDR_ANY);

        /* Bind socket to local address */
        if (bind(iFd, (struct sockaddr *)&stServerAddr, sizeof(stServerAddr)) < 0)
        {
            LOG(DLOG_ERR, "bind errno=%d port=%d fd=%d reason:%s\n", 
                errno, iPort, iFd, strerror(errno));
            close(iFd);
            *iSkFd = MSG_INVALID_FD;
            return -1;
        }
    }
    else
    {
        struct sockaddr_in6 stServerAddr;

        if (iType == SOCK_DGRAM)
        {
            /* set option for getting the to ip address. */
#ifdef IPV6_RECVPKTINFO
            if (setsockopt(iFd, IPPROTO_IPV6, IPV6_RECVPKTINFO, &iOptVal, sizeof(iOptVal)) < 0)
#else
            if (setsockopt(iFd, IPPROTO_IPV6, IPV6_PKTINFO, &iOptVal, sizeof(iOptVal)) < 0)
#endif
            {
                LOG(DLOG_ERR, "setsockopt errno=%d port=%d fd=%d reason:%s\n", 
                    errno, iPort, iFd, strerror(errno));
                close(iFd);
                *iSkFd = MSG_INVALID_FD;
                return -1;
            }
        }

        memset(&stServerAddr, 0, sizeof(stServerAddr));
        stServerAddr.sin6_family = AF_INET6;
        stServerAddr.sin6_port   = htons(iPort);
        stServerAddr.sin6_addr   = in6addr_any;

        /* Bind socket to local address */
        if (bind(iFd, (struct sockaddr *)&stServerAddr, sizeof(stServerAddr)) < 0)
        {
            LOG(DLOG_ERR, "bind errno=%d port=%d fd=%d reason:%s\n", 
                errno, iPort, iFd, strerror(errno));
            close(iFd);
            *iSkFd = MSG_INVALID_FD;
            return -1;
        }
    }

    if (iType == SOCK_STREAM)
    {
        /* Enable connection to SOCK_STREAM socket */
        if (listen(iFd, iBackLog) < 0)
        {
            LOG(DLOG_ERR, "listen errno=%d port=%d fd=%d reason:%s\n", 
                errno, iPort, iFd, strerror(errno));
            close(iFd);
            *iSkFd = MSG_INVALID_FD;
            return -1;
        }
    }

    *iSkFd = iFd;
    
    return SUCCESS;
}

/*******************************************************************************
 * Function:
 *    void InetServerDeinit(SINT32 iFd)
 * Description:
 *    This function deinit the socket created for internet server
 * Parameters:
 *    iFd    (IN) The socket file descriptor 
 * Returns:
 *    void
 *******************************************************************************/
void InetServerDeinit(SINT32 iFd)
{
   if (MSG_INVALID_FD != iFd)
   {
      close(iFd);
   }
}

/*******************************************************************************
 * Function:
 *    SINT32 DomainServerInit(const SINT8 *pName, SINT32 *iSkFd)
 * Description:
 *    This function creates a socket, binds server with path and listen
 * Parameters:
 *    pName   (IN) Name of process used as a server 
 *    iSkFd   (OUT)The socket file descriptor
 * Returns:
 *    0,success;others,err
 *******************************************************************************/
SINT32 DomainServerInit(const SINT8 *pName, SINT32 *iSkFd)
{
    struct sockaddr_un stServerAddr;
    SINT32 iFd, iRc;
    SINT8 szTmp[128] = {0};

    if (NULL == pName)
    {
        LOG(DLOG_ERR, "APP's name is null!\n");
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }
    
    if (strlen(pName) + strlen(APP_MESSAGE_PATH) - 1 > sizeof(stServerAddr.sun_path))
    {
        LOG(DLOG_ERR, "Socket path is too long to init!\n");
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }

    snprintf(szTmp, sizeof(szTmp) - 1, APP_MESSAGE_PATH"%s", pName);
    unlink(szTmp);
	if(access(APP_MESSAGE_PATH, F_OK))
		mkdir(APP_MESSAGE_PATH, S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);

    if ((iFd = socket(AF_LOCAL, SOCK_STREAM, 0)) < 0)
    {
        LOG(DLOG_ERR, "Could not create socket\n");
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }
    
    /*
    * Bind my server address and listen.
    */
    memset(&stServerAddr, 0, sizeof(stServerAddr));
    stServerAddr.sun_family = AF_LOCAL;
    snprintf(stServerAddr.sun_path, sizeof(stServerAddr.sun_path), APP_MESSAGE_PATH"%s", pName);
    
    iRc = bind(iFd, (struct sockaddr *) &stServerAddr, sizeof(stServerAddr));
    if (iRc != 0)
    {
        LOG(DLOG_ERR, "bind to %s failed, rc=%d errno=%d reason:%s\n", 
            stServerAddr.sun_path, iRc, errno, strerror(errno));
        close(iFd);
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }

    iRc = listen(iFd, APP_MESSAGE_BACKLOG);
    if (iRc != 0)
    {
        LOG(DLOG_ERR, "listen to %s failed, rc=%d errno=%d reason:%s\n", 
            stServerAddr.sun_path, iRc, errno, strerror(errno));
        close(iFd);
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }

    *iSkFd = iFd;
    LOG(DLOG_INFO, "%s msg socket opened and ready (fd=%d)\n", 
        stServerAddr.sun_path, iFd);

	chmod(szTmp, 0777);

    return SUCCESS;
}

/*******************************************************************************
 * Function:
 *    void DomainServerDeinit(SINT32 iFd)
 * Description:
 *    This function deinit the socket created for domain(local) server
 * Parameters:
 *    iFd    (IN) The socket file descriptor 
 * Returns:
 *    void
 *******************************************************************************/
void DomainServerDeinit(SINT32 iFd)
{
   if (MSG_INVALID_FD != iFd)
   {
      SAFE_CLOSE(iFd);
   }
}

/*******************************************************************************
 * Function:
 *    SINT32 DomainClientInit(const SINT8 *pServerName)
 * Description:
 *    This function creates a socket, connects to server
 * Parameters:
 *    pServerName   (IN) Name of server process 
 *    iSkFd         (OUT)The socket file descriptor 
 * Returns:
 *    0,success;others,err
 *******************************************************************************/
SINT32 DomainClientInit(const SINT8 *pServerName, SINT32 *iSkFd)
{
    SINT32 iFd, iRc;
    struct sockaddr_un stServerAddr;

    if (NULL == pServerName)
    {
        LOG(DLOG_ERR, "Server APP's name is null!\n");
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }

    if (strlen(pServerName) + strlen(APP_MESSAGE_PATH) - 1 > sizeof(stServerAddr.sun_path))
    {
        LOG(DLOG_ERR, "Socket path is too long to init!\n");
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }

    /*
    * Create a unix domain socket.
    */
    iFd = socket(AF_LOCAL, SOCK_STREAM, 0);
    if (iFd < 0)
    {
        LOG(DLOG_ERR, "Could not create socket\n");
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }

    /*
    * Set close-on-exec, even though all apps should close their
    * fd's before fork and exec.
    */
    if ((iRc = fcntl(iFd, F_SETFD, FD_CLOEXEC)) != 0)
    {
        LOG(DLOG_ERR, "set close-on-exec failed, rc=%d errno=%d reason:%s\n", 
            iRc, errno, strerror(errno));
        close(iFd);
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }

    /*
    * Connect to server.
    */
    memset(&stServerAddr, 0, sizeof(stServerAddr));
    stServerAddr.sun_family = AF_LOCAL;
    snprintf(stServerAddr.sun_path, sizeof(stServerAddr.sun_path), APP_MESSAGE_PATH"%s", pServerName);

    iRc = connect(iFd, (struct sockaddr *) &stServerAddr, sizeof(stServerAddr));
    if (iRc != 0)
    {
        LOG(DLOG_ERR, "connect to "APP_MESSAGE_PATH"%s failed, rc=%d errno=%d reason:%s\n", 
            pServerName, iRc, errno, strerror(errno));
        close(iFd);
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }
    else
    {
        //MSG_LOG(MSG_LOG_FLAG, MSG_LOG_INFO, "commFd=%d connected to "APP_MESSAGE_PATH"%s", 
            //iFd, pServerName);
    }
    
    *iSkFd = iFd;
    return SUCCESS;
}

/*******************************************************************************
 * Function:
 *    void DomainClientDeinit(SINT32 iFd)
 * Description:
 *    This function deinit the socket created for domain(local) client
 * Parameters:
 *    iFd    (IN) The socket file descriptor 
 * Returns:
 *    void
 *******************************************************************************/
void DomainClientDeinit(SINT32 iFd)
{
   if (MSG_INVALID_FD != iFd)
   {
      close(iFd);
   }
}

/*******************************************************************************
 * Function:
 *    SINT32 IM_ServerAcceptClient(SINT32 iListenFd, SINT32 *iSkFd)
 * Description:
 *    Before server recieve or send message,server should accept a client
 * Parameters:
 *    iFd    (IN) The listening socket file descriptor 
 *    iSkFd  (OUT)The accept socket file descriptor 
 * Returns:
 *    0,success;others,err
 *******************************************************************************/
SINT32 ServerAcceptClient(SINT32 iListenFd, SINT32 *iSkFd)
{
    struct sockaddr_un stClientAddr;
    UINT32 nSockAddrSize;
    SINT32 iAcceptFd;

    nSockAddrSize = sizeof(stClientAddr);
    if ((iAcceptFd = accept(iListenFd, (struct sockaddr *)&stClientAddr, &nSockAddrSize)) < 0)
    {
        LOG(DLOG_ERR, "accept IPC connection failed. errno=%d reason:%s\n", 
            errno, strerror(errno));
        *iSkFd = MSG_INVALID_FD;
        return -1;
    }

    *iSkFd = iAcceptFd;
    return SUCCESS;
}

/*******************************************************************************
 * Function:
 *    SINT32 MsgSend(SINT32 iFd, const SINT8 *pBuf, UINT32 nLen)
 * Description:
 *    Use this function,client send message to server,
 *    or server send response message to client
 * Parameters:
 *    iFd    (IN) The socket file descriptor used to send message
 *    pBuf   (IN) Message for sending 
 *    nLen   (IN) Message length
 * Returns:
 *    The sending result
 *    0:success;others,error
 *******************************************************************************/
SINT32 MsgSend(SINT32 iFd, const SINT8 *pBuf, UINT32 nLen)
{
    SINT32 iRc;
    SINT32 enRet = 0;

    if (NULL == pBuf)
    {
        LOG(DLOG_ERR, "Send buffer is null!\n");
        return -1;
    }
    iRc = write(iFd, (SINT8 *)pBuf, nLen);
    if (iRc < 0)
    {
        if (errno == EPIPE)
        {
            /*
             * This could happen when tries to write to an app that
             * has exited.  Don't print out a scary error message.
             * Just return an error code and let upper layer app handle it.
             */
            LOG(DLOG_ERR, "got EPIPE, dest app is dead, errno:%d reason:%s\n", 
                errno, strerror(errno));
            return -1;
        }
        else if(errno == EAGAIN)
    	{
    	    LOG(DLOG_INFO, "write failed, errno = EAGAIN, need write again");
    		enRet = -1;
    	}
		else
        {
            LOG(DLOG_ERR, "write failed, errno=%d reason:%s\n", 
                errno, strerror(errno));
            enRet = -1;
        }
    }
    else if (iRc != (SINT32)nLen)
    {
        LOG(DLOG_ERR, "unexpected rc %d, expected %u\n", 
            iRc, nLen);
        enRet = -1;
    }
    
    return enRet;
}

/*******************************************************************************
 * Function:
 *    SINT32 MsgReceive(SINT32 iFd, SINT8 *pBuf, UINT32 nLen, UINT32 pnTimeOut, UINT32 *rLen)
 * Description:
 *    Use this function,server recieve message from client,
 *    or client recieve response message from server
 * Parameters:
 *    iFd         (IN)  The socket file descriptor used to recieve message
 *    pBuf        (OUT) The recieve message buf 
 *    nLen        (IN)  The recieve message buf size
 *    pnTimeOut   (IN)  Timeout for recieving
 *    rLen        (OUT) The recieve message len
 * Returns:
 *    1 success; 0 timeout; -1,recieve error
 *******************************************************************************/
SINT32 MsgReceive(SINT32 iFd, SINT8 *pBuf, UINT32 nLen, UINT32 pnTimeOut, UINT32 *rLen)
{
    SINT32 iRc;

    if ((pBuf == NULL) || (rLen == NULL))
    {
        LOG(DLOG_ERR, "buf is NULL!\n");
        return -1;
    }
	
    *rLen = 0;
    if (pnTimeOut > 0)
    {
		iRc = WaitDataAvailable(iFd, pnTimeOut);
		if(iRc == 0)
			return 0;
		else if(iRc < 0)
			return -1;
    }

    iRc = read(iFd, pBuf, nLen);
    if((iRc == -1) && (errno == 131))  /* new 2.6.21 kernel seems to give us this before rc==0 */
    {
        /* broken connection */
		LOG(DLOG_ERR, "bad read, rc=%d errno=%d reason:%s\n", iRc, errno, strerror(errno));
        return -1;
    }
    else if (iRc < 0)
    {
        LOG(DLOG_ERR, "bad read, rc=%d errno=%d reason:%s\n", iRc, errno, strerror(errno));
        return -1;
    }
    *rLen = iRc;
    return 1;
}

 /*******************************************************************************
 * Function:
 *    void MsgPrintf(const void *pBuf, SINT8 *pszDscrptn, UINT32 nLen, SINT32 iFlag)
 * Description:
 *    printf message recieved or for sending
 * Parameters:
 *    pBuf        (IN)  Message buf
 *    pszDscrptn  (IN)  Message description 
 *    nLen        (IN)  Message length
 *    iFlag       (IN)  Message flag:1,RX;2:TX;other,unkown
 * Returns:
 *    void
 *******************************************************************************/
 void MsgPrintf(const void *pBuf, SINT8 *pszDscrptn, UINT32 nLen, SINT32 iFlag)
 {
	 const UINT32 nLineWidth = 16;
	 SINT32 i = 0, j = 0;
	 SINT32 iTail = 0;
	 const UINT8 *pucBuf = NULL;
	 SINT8 szFlagStr[8] = {0};
	 SINT8 szTimeDscrptn[32] = {0};
 
	 if (nLen == 0 || NULL == pBuf)
	 {
		 LOG(DLOG_ERR, "message is null or length(%d) is 0\n", nLen);
		 return;
	 }
 
	 if ((iFlag & ~NO_CHAR_MASK) == RX_MSG)
	 {
		 snprintf(szFlagStr, sizeof(szFlagStr) - 1, "%s", "Rx");
	 }
	 else if ((iFlag & ~NO_CHAR_MASK) == TX_MSG)
	 {
		 snprintf(szFlagStr, sizeof(szFlagStr) - 1, "%s", "Tx");
	 }
	 else
	 {
		 snprintf(szFlagStr, sizeof(szFlagStr) - 1, "%s", "Debug");
	 }
	 
	 time_to_string(time(NULL), szTimeDscrptn, sizeof(szTimeDscrptn));
	 LOG(DLOG_TRACE, "[%s] %s %s[len:%d] msg:\n", szTimeDscrptn, szFlagStr, pszDscrptn, nLen);
	 if(iFlag & NO_CHAR_MASK)
	 	LOG(DLOG_TRACE, "-------------------------------------------------\n");
	 else
	 	LOG(DLOG_TRACE, "------------------------------------------------------------------\n");
 
	 pucBuf = pBuf;
 
	 for (; i < nLen; i++)
	 {
		 if ((i > 0) && (i % nLineWidth == 0))
		 {
			 j = i - nLineWidth;
			 LOG(DLOG_TRACE, "; ");
			 for (; j < i; j++)
			 {
				 if ((pucBuf[j] < 0x21) || (pucBuf[j] > 0x7E)) {
					 if(!(iFlag & NO_CHAR_MASK)) LOG(DLOG_TRACE, "%c", '.');
				 } else {
					 if(!(iFlag & NO_CHAR_MASK)) LOG(DLOG_TRACE, "%c", pucBuf[j]);
				 }
			 }
			 LOG(DLOG_TRACE, "\r\n");
		 }
		 LOG(DLOG_TRACE, "%02X ", pucBuf[i]);
	 }
 
	 iTail = nLen % nLineWidth == 0 ? nLen - nLineWidth : (nLen / nLineWidth) * nLineWidth;
	 if (iTail != nLen - nLineWidth)
	 {
		 for (i = 0; i < 48 - (nLen - iTail) * 3; i++)
		 {
			 if(!(iFlag & NO_CHAR_MASK)) LOG(DLOG_TRACE, "%c", ' ');
		 }
	 }
 
	 LOG(DLOG_TRACE, "; ");
 
	 for (i = iTail; i < nLen; i++)
	 {
		 if ((pucBuf[j] < 0x21) || (pucBuf[j] > 0x7E)) {
			 if(!(iFlag & NO_CHAR_MASK)) LOG(DLOG_TRACE, "%c", '.');
		 } else {
			 if(!(iFlag & NO_CHAR_MASK)) LOG(DLOG_TRACE, "%c", pucBuf[i]);
		 }
	 }
 
	 LOG(DLOG_TRACE, "\r\n");
	if(iFlag & NO_CHAR_MASK)
		LOG(DLOG_TRACE, "-------------------------------------------------\n\n");
	else
	 LOG(DLOG_TRACE, "------------------------------------------------------------------\n\n");
 }


 int create_listen(int port)
 {
	 int fd = -1;
	 int one = 1;
	 struct sockaddr_in addrServer;
 
	 fd = socket(AF_INET, SOCK_STREAM, 0);
	 if (fd <= 0)
	 {
		 LOG(DLOG_ERR, "failed to craete socket, port=%d\n", port);
		 return fd;
	 }
 
	 if (0 != setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, (char*)&one, sizeof(int)))
	 {
		 LOG(DLOG_ERR, "setsockopt SO_REUSEADDR failed, fd=%d, port=%d\n", fd, port);
		 SAFE_CLOSE(fd);
		 return -1;
	 }
 
	 one = 1;
	 if (0 != setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one)))
	 {
		 LOG(DLOG_ERR, "setsockopt TCP_NODELAY failed, fd=%d, port=%d\n", fd, port);
		 SAFE_CLOSE(fd);
		 return -1;
	 }
	 
	 addrServer.sin_family = AF_INET;
	 addrServer.sin_addr.s_addr = INADDR_ANY;
	 addrServer.sin_port = htons(port);
	 if (0 != bind(fd, (struct sockaddr*)&addrServer, sizeof(struct sockaddr_in)))
	 {
		 LOG(DLOG_ERR, "failed to bind, fd=%d, port=%d\n", fd, port);
		 SAFE_CLOSE(fd);
		 return -1;
	 }
 
	 if (0 != listen(fd, 5))
	 {
		 LOG(DLOG_ERR, "listen failed, fd=%d, port=%d\n", fd, port);
		 SAFE_CLOSE(fd);
		 return -1;
	 }
 
	 return fd;
 }
 
 int make_skt_nonblock(int skt)
 {
	 int flags = fcntl(skt, F_GETFL, 0);
	 int ret = fcntl(skt, F_SETFL, flags|O_NONBLOCK);
	 if (ret >= 0)
	 {
		 return 0;
	 }
	 else
	 {
		 return ret;
	 }
 }


 // Get host information (used to establishConnection)
 struct addrinfo *getHostInfo(char *host, char *port, sock_proto proto) {
	 int r;
	 struct addrinfo hints, *getaddrinfo_res;
	 // Setup hints
	 memset(&hints, 0, sizeof(hints));
	 if(proto == PROTO_TCP) {
		 hints.ai_family = AF_UNSPEC; // AF_INET
		 hints.ai_socktype = SOCK_STREAM;
		 hints.ai_protocol = IPPROTO_TCP;
	 } else {
		 hints.ai_family = AF_UNSPEC;  // AF_INET
		 hints.ai_socktype = SOCK_DGRAM;
		 hints.ai_protocol = IPPROTO_UDP;	 	
	 }
	 if ((r = getaddrinfo(host, port, &hints, &getaddrinfo_res)) != 0) {
		 LOG(DLOG_ERR, "[getHostInfo:getaddrinfo] %s", gai_strerror(r));
		 return NULL;
	 }
 
	 return getaddrinfo_res;
 }
 
 // Establish connection with host
 int establishConnection(struct addrinfo *info, int timeout) {
	 if (info == NULL) return MSG_INVALID_FD;
	 int clientfd;
	 struct timeval timeo = {0, 0};
	 
	 for (; info != NULL; info = info->ai_next) {
		 if ((clientfd = socket(info->ai_family,
								info->ai_socktype,
								info->ai_protocol)) < 0) {
			 //error("[establishConnection:socket]");
			 continue;
		 }
 		 if(timeout)
		 {
		 	timeo.tv_sec = timeout; timeo.tv_usec = 0;
		 	setsockopt(clientfd, SOL_SOCKET, SO_SNDTIMEO, &timeo, sizeof(timeo));
 		 }
		 if (connect(clientfd, info->ai_addr, info->ai_addrlen) < 0) {
			if (errno == EINPROGRESS) 
				LOG(DLOG_NOTICE, "connect: timeout(%d)s", timeout);
			 close(clientfd);
			 //error("[establishConnection:connect]");
			 continue;
		 }
  		 if(timeout)
		 {
		 	timeo.tv_sec = 0; timeo.tv_usec = 0;
		 	setsockopt(clientfd, SOL_SOCKET, SO_SNDTIMEO, &timeo, sizeof(timeo));
 		 }
		 //freeaddrinfo(info);
		 return clientfd;
	 }
 
	 //freeaddrinfo(info);
	 return MSG_INVALID_FD;
 }
  
 //Show certificate
 void ShowCerts(SSL *ssl) {
	 X509 *cert;
	 char *line;
 
	 cert = SSL_get_peer_certificate(ssl); /* get the server's certificate */
	 if (cert != NULL) {
		 printf("Server certificates:\n");
		 line = X509_NAME_oneline(X509_get_subject_name(cert), 0, 0);
		 printf("Subject: %s\n", line);
		 free(line);	   /* free the malloc'ed string */
		 line = X509_NAME_oneline(X509_get_issuer_name(cert), 0, 0);
		 printf("Issuer: %s\n", line);
		 free(line);	   /* free the malloc'ed string */
		 X509_free(cert);	  /* free the malloc'ed certificate copy */
	 } else
		 printf("Info: No client certificates configured.\n");
 }
 
 int ssl_readn(SSL *ssl, char *buf, size_t size, int timeout) {
	 int ret = -1;
	 int sret = 0;
	 int rlen = 0;
	 long rtime = get_system_uptime();
again:	 
	 rlen = SSL_read(ssl, buf, size);
	 if (rlen <= 0) {
	 	sret = SSL_get_error(ssl, rlen);
	 	if((SSL_ERROR_WANT_READ == sret) || (SSL_ERROR_WANT_WRITE == sret))
	 	{
			if(timeout && (get_system_uptime() - rtime > timeout))
			{
				LOG(DLOG_ERR, "ssl read timeout: %ds.\n", timeout);
				Err_Goto(ret, -1, exit);	
			}
			goto again;
	 	}
		if(SSL_ERROR_ZERO_RETURN == sret) {
			LOG(DLOG_ERR, " ssl read error, server closed.\n");
			Err_Goto(ret, -2, exit);	
		}
		LOG(DLOG_ERR, "ssl read error(%s), return %d.\n", strerror(errno), sret);
	 } else {
		 ret = rlen;
	 }
exit:	 
	 return ret;
 }
 
 int readn(int fd, char *buf, size_t size) {
	 int ret = -1;
	 int rlen = read(fd, buf, size);
	 if (rlen < 0) {
		 if(EINTR == errno)
			 Err_Goto(ret, 0, exit);
		 if(EAGAIN == errno)
			 Err_Goto(ret, 0, exit);
		 if(EWOULDBLOCK == errno)
			 Err_Goto(ret, 0, exit);
		 LOG(DLOG_ERR, "read error, return %s.\n", strerror(errno));
	 } else if (rlen == 0) {
		 LOG(DLOG_ERR, "read error, server closed.\n");
		 ret = -2;
	 } else {
	   ret = rlen;		 
	 }
	 
 exit:	 
	 return ret;
 }
 
 int ssl_writen(SSL *ssl, char *buf, size_t count, int timeout) {
	 int ret = -1;
	 int sret = 0;
	 int wlen = 0;
	 long wtime = get_system_uptime();
again:	 
	 wlen = SSL_write(ssl, buf, count);
	 if (wlen <= 0) {
	 	sret = SSL_get_error(ssl, wlen);
	 	if((SSL_ERROR_WANT_READ == sret) || (SSL_ERROR_WANT_WRITE == sret))
		{
			if(timeout && (get_system_uptime() - wtime > timeout))
			{
				LOG(DLOG_ERR, "ssl write timeout: %ds.\n", timeout);
				Err_Goto(ret, -1, exit);	
			}
			goto again;
	 	}
		if(SSL_ERROR_ZERO_RETURN == sret) {
			LOG(DLOG_ERR, "ssl write error, server closed.\n");
			Err_Goto(ret, -2, exit);
		}
		if((SSL_ERROR_SYSCALL == sret) && (errno == EPIPE)){
			LOG(DLOG_ERR, "ssl write error, server closed, broken pipe.\n");
			Err_Goto(ret, -3, exit);
		}
		 LOG(DLOG_ERR, "ssl write error(%s), return %d.\n", strerror(errno), sret);
	 } else {
		 ret = wlen;
	 }
exit:
	 return ret;
 }
 
 int writen(int fd, const void *buf, size_t count) {
	 int ret = -1;
	 int wlen = write(fd, buf, count);;
	 if(wlen < 0)
	 {
		 if(EINTR == errno)
			 Err_Goto(ret, 0, exit);
		 if(EAGAIN == errno)
			 Err_Goto(ret, 0, exit);
		 if(EWOULDBLOCK == errno)
			 Err_Goto(ret, 0, exit);
		 if(EPIPE == errno) {
			 LOG(DLOG_ERR, "write error, server closed, broken pipe.\n");
			 Err_Goto(ret, -3, exit);
		 }
		 LOG(DLOG_ERR, "write error, return %s.\n", strerror(errno));
	 } else if(wlen == 0) {
		 LOG(DLOG_ERR, "write error, server closed.\n");
		 ret = -2;
	 } else {
		 ret = wlen;
	 }
		 
 exit:	 
	 return ret; 
 }
 
 
 static int wait_data(int clientfd, int txrx, uint32_t timeout)
 {
	 struct timeval stTv;
	 fd_set fds;
	 int iRc;
 
	 if(timeout == 0)
		 return 1;
	 
	 FD_ZERO(&fds);
	 FD_SET(clientfd, &fds);
 
	 stTv.tv_sec = timeout / 1000;
	 stTv.tv_usec = (timeout % 1000) * 1000;
 
	 if(txrx == WAIT_RX)
		 iRc = select(clientfd + 1, &fds, NULL, NULL, &stTv);
	 else
		 iRc = select(clientfd + 1, NULL, &fds, NULL, &stTv);
	 
	 if ((iRc > 0) && (FD_ISSET(clientfd, &fds)))
	 {
		 return 1;
	 }
	 else if(iRc == 0)
	 {
		 return 0;
	 }
	 else 
	 {
		 return -1;
	 }
 }
 
 int common_read(SSL *ssl, int fd, char *buf, size_t size, int once, uint32_t timeout)
 {
	 int idx = 0;
	 int ret = -1;
	 int flags = fcntl(fd, F_GETFL, 0);
	 int nonblock = flags & O_NONBLOCK;
	 int retry = 0;
	 static int limit = -1;  
	 static int limitcnt = 1;

     while(idx < size) 
     {
	 	 if(timeout > 0)
		 {
			 ret = wait_data(fd, WAIT_RX, timeout);
			 if(ret < 0) {
				 LOG(DLOG_ERR,	"common_read error: %s.\n", strerror(errno));
				 Err_Goto(ret, -1, exit);
			 }
			 else if(ret == 0){
			 	if(!once && (retry++ < MAX_SKT_READ_RETRY_TIME))
			 		continue;	
				 if(limit == -1)
				 {
					 limit = 0;
					 if(timeout)
					 {
						 limit = 1000/timeout;
						 limit = limit ? limit : 1;
					 }
				 }
				 CNTLIMIT_LOG(&limitcnt, limit, DLOG_NOTICE, "common_read timeout: %d ms...(%d times)...\n", timeout * (retry + 1), limit);
				 Err_Goto(ret, 0, exit); 
			 }	 
		 }
		 if(ssl) {
			 ret = ssl_readn(ssl, buf + idx, size - idx, timeout > 0 ? (timeout/1000 + 1) : 0);
		 } else if(fd > 0) {
			 ret = readn(fd, buf + idx, size - idx);
		 }
		 idx += ret;
		 if(nonblock) {
		 	if(ret < 0) {
				LOG(DLOG_WARN, "%sread error return %d, errno=%d.", ssl ? "ssl ": "", ret, errno);
				goto exit;
		 	}
		 }else {
		 	if(ret <= 0) {
				LOG(DLOG_WARN, "%sread error return %d, errno=%d.", ssl ? "ssl ": "", ret, errno);
				goto exit;
		 	}
		 }
		 if(once) break;		 
     }

	 ret = idx;
 exit:	 
	 return ret;
 }
 
 int common_write(SSL *ssl, int fd, char *buf, size_t count, int once, uint32_t timeout)
 {
 	 int idx = 0;
	 int ret = -1;
	 int flags = fcntl(fd, F_GETFL, 0);
	 int nonblock = flags & O_NONBLOCK;
	 int retry = 0;

	 while(idx < count)
	 {
		 if(timeout > 0)
		 {
			 ret = wait_data(fd, WAIT_TX, timeout);
			 if(ret < 0) {
				 LOG(DLOG_ERR,	"common_write error: %s.\n", strerror(errno));
				 Err_Goto(ret, -1, exit);
			 }
			 else if(ret == 0){
			 	 if(!once && (retry++ < MAX_SKT_WRITE_RETRY_TIME))
				 	continue;
				 LOG(DLOG_NOTICE,  "common_write timeout: %d ms.\n", timeout * (retry + 1));
				 Err_Goto(ret, 0, exit); 
			 }
		 }	 
		 if(ssl) {
			 ret = ssl_writen(ssl, buf + idx, count - idx, timeout > 0 ? (timeout/1000 + 1) : 0);
		 } else if(fd > 0) {
			 ret = writen(fd, buf + idx, count - idx);
		 }
		 if(!nonblock && (ret != (count - idx))) 
			LOG(DLOG_WARN, "%swrite error, unexpect %d[%d].\n", ssl ? "ssl ": "", (count - idx), ret);
		 idx += ret;
		 if(nonblock) {
		 	if(ret < 0) {
				LOG(DLOG_WARN, "%swrite error return %d, errno=%d.", ssl ? "ssl ": "", ret, errno);
				goto exit;
		 	}
		 }else {
		 	if(ret <= 0) {
				LOG(DLOG_WARN, "%swrite error return %d, errno=%d.", ssl ? "ssl ": "", ret, errno);
				goto exit;
		 	}
		 }
		 if(once) break;
	 }
	 
	 ret = idx;
 exit:	 
	 return ret;
 }
 

