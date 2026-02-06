/************************************************************************
#
#  Copyright (c) 2019-2029  MOKOTECHNOLOGY Co., Ltd.
#  All Rights Reserved
#
#  author: lichuanhe
#  create date: 2019-3-5
# 
# Unless you and MOKOTECHNOLOGY execute a separate written software license 
# agreement governing use of this software, this software is licensed 
# to you under the terms of the GNU General Public License version 2 
# (the "GPL"), with the following added to such license:
# 
#    As a special exception, the copyright holders of this software give 
#    you permission to link this software with independent modules, and 
#    to copy and distribute the resulting executable under terms of your 
#    choice, provided that you also meet, for each linked independent 
#    module, the terms and conditions of the license of that module. 
#    An independent module is a module which is not derived from this
#    software.  The special exception does not apply to any modifications 
#    of the software.  
# 
# Not withstanding the above, under no circumstances may you combine 
# this software in any way with any other MOKOTECHNOLOGY software provided 
# under a license other than the GPL, without MOKOTECHNOLOGY's express prior 
# written consent. 
#
# Revision Table
#
*************************************************************************/

#ifdef __cplusplus
#if __cplusplus
    extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */

/******************************************************************************
 *                               INCLUDES                                     *
 ******************************************************************************/

#include "common.h"
#include <curl/curl.h>
#include <limits.h>

/******************************************************************************
 *                           PRIVATE VARIATES                                *
 ******************************************************************************/
#define SYSTEM_TIME_OUT     120

/******************************************************************************
 *                           PRIVATE FUNCTIONS                                *
 ******************************************************************************/

void *mallocz(size_t size) 
{
    void *ptr;
    ptr = malloc(size);
	if (ptr != NULL) 
        memset(ptr, 0, size);
    return ptr;
}

void *reallocz(void *ptr, size_t size) 
{
    ptr = realloc(ptr, size);
	if (ptr != NULL) 
        memset(ptr, 0, size);
    return ptr;
}


struct u_string* u_strnew(int cap) 
{
    struct u_string* s;

    assert(cap >= 0);

    s = mallocz(cap + sizeof(struct u_string));
    s->cap = cap;
    return s;
}

struct u_string* u_strdup_raw(char *r) 
{
        struct u_string *d;

        d = u_strnew(strlen(r));
        memcpy(d->str, r, d->cap);
        d->len = d->cap;
        return d;
}

void u_strfree(struct u_string *s) 
{
	u_string *p = s;
	s = NULL;
	safe_free(p);
}

struct u_string* u_strdup(struct u_string *s) 
{
    struct u_string *d;

    d = u_strnew(s->len);
    memcpy(d->str, s->str, s->len);
    d->len = s->len;
    return d;
}

BOOL check_ip(const char *pcip);
unsigned long convert_ip_from_str(const char *pcIp);

static char basis_64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";   
   
#define CHAR64(c)  (((c) < 0 || (c) > 127) ? -1 : index_64[(c)])   
      
static signed char index_64[128] = {       
        -1,-1,-1,-1, -1,-1,-1,-1, -1,-1,-1,-1, -1,-1,-1,-1,    
        -1,-1,-1,-1, -1,-1,-1,-1, -1,-1,-1,-1, -1,-1,-1,-1,    
        -1,-1,-1,-1, -1,-1,-1,-1, -1,-1,-1,62, -1,-1,-1,63,    
        52,53,54,55, 56,57,58,59, 60,61,-1,-1, -1,-1,-1,-1,    
        -1, 0, 1, 2,  3, 4, 5, 6,  7, 8, 9,10, 11,12,13,14,    
        15,16,17,18, 19,20,21,22, 23,24,25,-1, -1,-1,-1,-1,    
        -1,26,27,28, 29,30,31,32, 33,34,35,36, 37,38,39,40,    
        41,42,43,44, 45,46,47,48, 49,50,51,-1, -1,-1,-1,-1     
}; 
      
char *base64_encode(const unsigned char *value, int vlen) 
{   
    unsigned char oval = 0;       
    char *result = (char *)malloc((vlen * 4) / 3 + 5);    
    char *out = result;  
    
    while (vlen >= 3) 
    {     
        *out++ = basis_64[value[0] >> 2];    
        *out++ = basis_64[((value[0] << 4) & 0x30) | (value[1] >> 4)];     
        *out++ = basis_64[((value[1] << 2) & 0x3C) | (value[2] >> 6)];     
        *out++ = basis_64[value[2] & 0x3F];    
        value += 3;    
        vlen -= 3;     
    }   
    
    if (vlen > 0) 
    {     
        *out++ = basis_64[value[0] >> 2];    
        oval = (value[0] << 4) & 0x30 ;      
        if (vlen > 1) oval |= value[1] >> 4;      
        *out++ = basis_64[oval];       
        *out++ = (vlen < 2) ? '=' : basis_64[(value[1] << 2) & 0x3C];     
        *out++ = '=';      
    }      
    *out = '\0';  
    
    return result;     
}      
   
unsigned char *base64_decode(const char *value, int *rlen)     
{          
    int c1, c2, c3, c4;                
    int vlen = strlen(value);      
    unsigned char *result = (unsigned char *)malloc((vlen * 3) / 4 + 1);    
    unsigned char *out = result;       
       
    *rlen = 0;   
       
    while (1) 
    {    
        if (value[0] == 0) 
        {   
            *out = '\0' ;    
            return result;     
        } 
        
        c1 = value[0];     
        if (CHAR64(c1) == -1) 
            goto base64_decode_error; 
            
        c2 = value[1];    
        if (CHAR64(c2) == -1) 
            goto base64_decode_error; 
            
        c3 = value[2];    
        if ((c3 != '=') && (CHAR64(c3) == -1)) 
            goto base64_decode_error; 
            
        c4 = value[3];    
        if ((c4 != '=') && (CHAR64(c4) == -1)) 
            goto base64_decode_error; 
            
        value += 4;       
        *out++ = (CHAR64(c1) << 2) | (CHAR64(c2) >> 4);       
        *rlen += 1;       
        if (c3 != '=') 
        {      
            *out++ = ((CHAR64(c2) << 4) & 0xf0) | (CHAR64(c3) >> 2);       
            *rlen += 1;    
            if (c4 != '=') 
            {       
                *out++ = ((CHAR64(c3) << 6) & 0xc0) | CHAR64(c4);    
                *rlen += 1;    
            }   
        }     
    } 
    
base64_decode_error:       
    *result = 0;       
    *rlen = 0;  
    
    return result;     
}   

int get_ip_addr(char *if_name, char *buf)
{
    int s;
    char *pStr = NULL;
    struct ifreq stIfr;

    if (NULL == if_name)
    {
        LOG(DLOG_ERR, "invalid interface name");
        return -1;
    }

    if ((s = socket(PF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("Socket");
        LOG(DLOG_ERR, "create socket failed");
        return -1;
    }

    strcpy(stIfr.ifr_name, if_name);
    if (ioctl(s, SIOCGIFADDR, &stIfr) < 0)
    {
        perror("ioctl");
        //LOG(DLOG_WARN, "ioctl failed");
        close(s);
        return -1;
    }
    pStr = (char*)inet_ntoa(((struct sockaddr_in*)(&stIfr.ifr_addr))->sin_addr);  
    strcpy(buf, pStr);

    close(s);

    return SUCCESS;
}

int get_mac_addr(char *if_name, char *buf)
{
    int s;
    struct ifreq stIfr;
    unsigned char *ptr;

    if (NULL == if_name)
    {
        LOG(DLOG_ERR, "invalid interface name");
        return -1;
    }
    
    if (strcmp(if_name, "lo") == 0)
    {
        LOG(DLOG_ERR, "invalid interface name lo");
        return -1;
    }
   
    if ((s = socket(PF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("Socket");
        LOG(DLOG_ERR, "creat socket failed");
        return -1;
    }
  
    strcpy(stIfr.ifr_name, if_name);
    if (ioctl(s, SIOCGIFHWADDR, &stIfr) != 0)
    {
        perror("ioctl");
        LOG(DLOG_ERR, "ioctl failed");
        close(s);
        return -1;
    }
    
    ptr = (unsigned char *)&stIfr.ifr_ifru.ifru_hwaddr.sa_data[0];
	memcpy(buf, ptr, 6);
  
    close(s);
  
    return SUCCESS;
}

int get_netmask(char *if_name, char *buf)
{
	struct ifreq ifr;
	int skfd = 0;

    if (NULL == if_name)
    {
        LOG(DLOG_ERR, "invalid interface name");
        return -1;
    }
    
	if ((skfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) 
	{
		LOG(DLOG_ERR, "creat socket failed");
        return -1;
	}

	strcpy(ifr.ifr_name, if_name);
	if (ioctl(skfd, SIOCGIFNETMASK, &ifr) < 0) 
	{
		perror("ioctl");
        LOG(DLOG_ERR, "ioctl failed");
        close(skfd);
        return -1;
	}
	
	strcpy(buf, inet_ntoa(((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr));
	close(skfd);
	
	return SUCCESS;
}


int get_wan_gateway(char *buf)
{
    char tmp[1024] = {0};
    FILE *stream;
    char *line = NULL;

    if (NULL == (stream = popen("route", "r")))
    {
        LOG(DLOG_ERR, "popen route -n  failed");
        return -1;
    }

    if (0 == (fread(tmp, sizeof(char), sizeof(tmp), stream)))
    {
        LOG(DLOG_ERR, "fread  failed");
        SAFE_PCLOSE(stream);
        return -1;
    }
    SAFE_PCLOSE(stream);

    /* default route gateway */
    line = strtok(tmp, "\n");
    while (NULL != line)
    {
        if (NULL != strstr(line, "default"))
        {
            strncpy(buf, &line[16], 16);
            buf[15] = '\0';
            return SUCCESS;
        }

        line = strtok(NULL, "\n");
    }

    return -1;
}

int safe_system(char *command, int print_flag)
{
	int pid = 0, status = 0;
    long start, current;    
  	pid_t  pid_ret=0;
    struct sysinfo info;

    if (!command)
    {
        LOG(DLOG_ERR, "invalid command");
        return -1;
    }

	pid = fork();
  	if (pid == -1)
  	{
		LOG(DLOG_ERR, "fork failed");
        return -1;
	}

  	if (pid == 0)
  	{
        char *argv[4];
    	argv[0] = "sh";
    	argv[1] = "-c";
    	argv[2] = command;
    	argv[3] = 0;
    	
    	if (print_flag)
    	{
	        LOG(DLOG_ERR, "system: %s\r", command);
        }
        
    	execv("/bin/sh", argv);
    	exit(127);
	}
    sysinfo(&info);
  	start = info.uptime;
  	/* wait for child process return */
  	do
  	{
        pid_ret = waitpid(pid, &status, WNOHANG);
        if (pid_ret < 0)
        {
            if (errno != EINTR)
            {
                LOG(DLOG_ERR, "exce %s error, pid_ret %d, status %d pid %d(father pid %d)", 
                    command, pid_ret, status, pid, getpid());
                return -1;
            }
        }
        else if (pid_ret == 0)
        {
            // do nothing!
        }
        else
        {
            return SUCCESS;
        }
        sysinfo(&info);
		current = info.uptime;
        if (SYSTEM_TIME_OUT <= (current - start))
        {
            LOG(DLOG_INFO, "system:ERROR! exce %s  timeout[%ld more than %d], pid_ret %d, status %d pid %d(father pid %d).\r", 
                command, (current - start), SYSTEM_TIME_OUT, pid_ret, status, pid, getpid());
            break;
        }
	} while (1);

	return -1;
}

int safe_system_pid(char *command, int print_flag, int *cpid)
{
	int pid = 0, status = 0;
    long start, current;    
  	pid_t  pid_ret=0;
    struct sysinfo info;
    *cpid = 0;
    if (!command)
    {
        LOG(DLOG_ERR, "invalid command");
        return -1;
    }

	pid = fork();
  	if (pid == -1)
  	{
		LOG(DLOG_ERR, "fork failed");
        return -1;
	}

  	if (pid == 0)
  	{
        char *argv[4];
    	argv[0] = "sh";
    	argv[1] = "-c";
    	argv[2] = command;
    	argv[3] = 0;
    	
    	if (print_flag)
    	{
	        LOG(DLOG_INFO, "system: %s\r", command);
        }
        
    	execv("/bin/sh", argv);
    	exit(127);
	}
	*cpid = pid;
    sysinfo(&info);
  	start = info.uptime;
  	/* wait for child process return */
  	do
  	{
        pid_ret = waitpid(pid, &status, WNOHANG);
        if (pid_ret < 0)
        {
            if (errno != EINTR)
            {
                LOG(DLOG_ERR, "exce %s error, pid_ret %d, status %d pid %d(father pid %d)", 
                    command, pid_ret, status, pid, getpid());
                return -1;
            }
        }
        else if (pid_ret == 0)
        {
            // do nothing!
        }
        else
        {
            return SUCCESS;
        }
        sysinfo(&info);
		current = info.uptime;
        if (SYSTEM_TIME_OUT <= (current - start))
        {
            LOG(DLOG_INFO, "system:ERROR! exce %s  timeout[%ld more than %d], pid_ret %d, status %d pid %d(father pid %d).\r", 
                command, (current - start), SYSTEM_TIME_OUT, pid_ret, status, pid, getpid());
            break;
        }
	} while (1);

	return -1;
}


int safe_system_value(char *command, int *value, int print_flag)
{
	int pid = 0, status = 0;
    long start, current;    
  	pid_t  pid_ret=0;
    struct sysinfo info;
	
    if (!command || !value)
    {
        LOG(DLOG_ERR, "invalid command or value");
        return -1;
    }
    *value = -1;
	pid = fork();
  	if (pid == -1)
  	{
		LOG(DLOG_ERR, "fork failed");
        return -1;
	}

  	if (pid == 0)
  	{
        char *argv[4];
    	argv[0] = "sh";
    	argv[1] = "-c";
    	argv[2] = command;
    	argv[3] = 0;
    	
    	if (print_flag)
    	{
	        LOG(DLOG_INFO, "system: %s\r", command);
        }
        
    	execv("/bin/sh", argv);
    	exit(127);
	}

    sysinfo(&info);
  	start = info.uptime;
  	/* wait for child process return */
  	do
  	{
        pid_ret = waitpid(pid, &status, WNOHANG);
        if (pid_ret < 0)
        {
            if (errno != EINTR)
            {
                LOG(DLOG_ERR, "exce %s error, pid_ret %d, status %d pid %d(father pid %d)", 
                    command, pid_ret, status, pid, getpid());
                return -1;
            }
        }
        else if (pid_ret == 0)
        {
            // do nothing!
        }
        else
        {
		    if(WIFEXITED(status))
                *value = WEXITSTATUS(status);
            return SUCCESS;
        }

        sysinfo(&info);
		current = info.uptime;
        if (SYSTEM_TIME_OUT <= (current - start))
        {
            LOG(DLOG_INFO, "system:ERROR! exce %s  timeout[%ld more than %d], pid_ret %d, status %d pid %d(father pid %d).\r", 
                command, (current - start), SYSTEM_TIME_OUT, pid_ret, status, pid, getpid());
            break;
        }
	} while (1);

	return -1;
}

int get_cmd_value(char *cmd, char *value, unsigned int size)
{
    char szCmd[MAX_CMD_LEN] = {0};
    FILE *fp = NULL;

    if (!cmd)
    {
        LOG(DLOG_ERR, "invalid command");
        return -1;
    }

    if (MAX_CMD_LEN < strlen(cmd))
    {
        LOG(DLOG_ERR, "invalid command, too long %d", strlen(cmd));
        return -1;
    }
    
    snprintf(szCmd, sizeof(szCmd) - 1, "%s", cmd);
    fp = popen(szCmd, "r");
    if (!fp)
    {
    	LOG(DLOG_ERR, "popen failed");
        return -1;
    }

	fgets(value, size, fp);
	if (value[strlen(value)-1] == 0x0a)
		value[strlen(value)-1] = '\0';
    pclose(fp);
    
    return SUCCESS;
}

void delete_substr(char *str, char *substr)
{
    int i = 0;
    char *temp_str = str;
    char const *temp_substr = substr;
    int sub_len = strlen(substr);
    
    while (1)
    {
        if (*temp_str == *temp_substr)
        {
            temp_substr++;
            if (*temp_substr == '\0')
            {
                break;
            }
        }
        else
        {
            temp_substr = substr;
        }
        
        if (*temp_str == '\0')
        {
            return;
        }
        temp_str++;
    }
    
    char *preDel = temp_str - (sub_len - 1);
    while (*(preDel + (i+sub_len)) != '\0')
    {
        *(preDel + i) = *(preDel + (i+sub_len));
        i++;
    }
    *(preDel + i) = '\0';
}

void delete_subchar(char *str, char c)
{
    int i = 0;
    int j = 0;

    for (i = 0, j = 0; str[i] != '\0'; i++)
    {
        if (str[i] != c)
        {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}

int split_string(char *str, char *substr[], const char delimit, const int max_count, int *real_count)
{
	int count = 0;

	if (str == NULL || substr == NULL)
    {
        LOG(DLOG_ERR, "invalid command");
        return -1;
    }

	if (0 < max_count)
		substr[0] = str;

	count = 1;
	while (*str)
	{

		while (*str != delimit && *str != '\0')
			str++;

		if (*str == delimit)
		{
			*str++ = '\0';
			if (count < max_count)
				substr[count] = str;
			count++;
		}
	}

    *real_count = count;
	return SUCCESS;
}

int string_match(const char *pszString, const char *pszPattern)
{
    int status;
    regex_t re;

    if (NULL == pszString || NULL == pszPattern)
    {
        LOG(DLOG_ERR, "invalid command");
        return -1;
    }

    if (0 != regcomp(&re, pszPattern, REG_EXTENDED|REG_NOSUB))
    {
    	LOG(DLOG_ERR, "regcomp failed");
        return -1;
    }

    status = regexec(&re, pszString, (size_t)0, NULL, 0);
    regfree(&re);

    if (status != 0)
    {
    	//LOG(DLOG_ERR, "regexec failed");
        return -1;
    }

    return SUCCESS; /* match */
}

BOOL check_ip(const char *pcip)
{
	struct in_addr addr;

	if (string_match(pcip, IPV4_PATTERN))
	{
		/* modified for IPV6*/
		if (NULL != strstr(pcip, ":"))
		{
			struct addrinfo req, *ai = NULL;
			int s = 1;

			memset (&req, '\0', sizeof(struct addrinfo));
			req.ai_family = AF_INET6;
			s = getaddrinfo(pcip, NULL, &req, &ai);			
			if (s) 
			{
				if(ai) 
				    freeaddrinfo(ai);
				fprintf(stderr, "getaddrinfo: %s: %d\n", pcip, s);
				return FALSE;
			}

			freeaddrinfo(ai);
			return TRUE;
		}
		else
		{
			return FALSE;
		}
		
	}
        
	if (!inet_aton(pcip, &addr))
		return FALSE;

	return TRUE;
}

unsigned long convert_ip_from_str(const char *pcIp)
{
    unsigned long ip[4];
    unsigned long retIp;
    int ret;
    unsigned char pos[] = {24, 16, 8, 0};

    ret = sscanf(pcIp, "%lu.%lu.%lu.%lu",
           &ip[0], &ip[1], &ip[2], &ip[3]);
    if (ret == 0 || ret < 4)
    {
    		return 0;
    }
    retIp = (ip[0] << pos[0]) | (ip[1] << pos[1]) | (ip[2] << pos[2]) | (ip[3] << pos[3]);

    return retIp;
}

int check_host_ip(const char *pszValue)
{
    unsigned long ulIp = 0;

    if (NULL == pszValue || 0 == strlen(pszValue))
    {
        LOG(DLOG_ERR, "invalid host");
        return -1;
    }

    if (!check_ip(pszValue))
    {
        LOG(DLOG_ERR, "invalid ip:%s", pszValue);
        return -1;
    }

    if (NULL == strstr(pszValue, ":"))
    {
        ulIp = convert_ip_from_str(pszValue);
        /*
          IP range:1.*.*.*   -  127.*.*.*,
                   128.*.*.* -  224.*.*.*
        */
        if ((ulIp > 0x01000000 && ulIp < 0x7f000000)
            || (ulIp > 0x80000000 && ulIp < 0xe0000000))
        {
            /* should not be *.*.*.0 or *.*.*.255 */
            if (0 != (ulIp&0x000000ff) && 0xff != (ulIp&0x000000ff))
                return SUCCESS;
            else
            {
                LOG(DLOG_ERR, "invalid ip:%s", pszValue);
                return -1;
            }
        }
        else
        {
            LOG(DLOG_ERR, "invalid ip:%s", pszValue);
            return -1;
        }
    }
    else
    {
        //for ipv6
        return SUCCESS;
    }
}

int check_host_domain(const char *pszValue)
{
    if (NULL == pszValue)
    {
       LOG(DLOG_ERR, "invalid domain");
        return -1;
    }

    if (!string_match(pszValue, DOMAIN_PATTERN) || strlen(pszValue) > MAX_DOMAIN_LEN)
    {
        LOG(DLOG_ERR, "invalid domain:%s", pszValue);
        return -1;
    }

    return SUCCESS;
}

int check_host_ip_or_domain(const char *pszValue)
{
    int bIsIP = -1;

    if (NULL == pszValue)
    {
        LOG(DLOG_ERR, "invalid host");
        return -1;
    }

    if (!string_match(pszValue, IPV4_PATTERN) && !string_match(pszValue, IPV6_PATTERN))
        bIsIP = FALSE;
    else
        bIsIP = TRUE;

    return bIsIP;   
}

int daemon_init(int iNoChdir, int iNoClose)
{
    pid_t pid;

    pid = fork();
    if (pid > 0)
    {
        /* father exit */
        exit(0);
    }
    /* create process fail */
    else if (pid < 0)
    {
        LOG(DLOG_ERR, "fork failed, pid:%d!", pid);
        return -1;
    }

    /* Creates a new session. 
       使子进程独立:摆脱原会话限制，摆脱原进程组控制，摆脱控制终端的控制
     */
    if (setsid() < 0)
    {
        LOG(DLOG_ERR, "setsid failed!");
        return -1;
    }

    pid = fork();
    if (pid > 0)
    {
        /* father exit */
        exit(0);
    }
    else if (pid < 0)
    {
        LOG(DLOG_ERR, "fork failed, pid:%d!", pid);
        return -1;
    }

    /* Change the working directory as root directory */
    if (!iNoChdir)
    {
        chdir("/");
    }

    /* redirect the standard in/out/err to /dev/console, and close others*/
    if (!iNoClose)
    {
        int fd;

        fd = open("/dev/console", O_RDWR, 0);
        if (fd != -1)
        {
            dup2(fd, STDIN_FILENO);
            dup2(fd, STDOUT_FILENO);
            dup2(fd, STDERR_FILENO);

            if (fd > 2)
            {
                close(fd);
            }
        }
    }
    else if (iNoClose == 2)
    {
        int fd;

        fd = open("/dev/null", O_RDWR, 0);
        if (fd != -1)
        {
            dup2(fd, STDIN_FILENO);
            dup2(fd, STDOUT_FILENO);
            dup2(fd, STDERR_FILENO);

            if (fd > 2)
            {
                close(fd);
            }
        }
    }

    /* Change the file mode mask, give all rights */
    umask(0);

    return SUCCESS;
}

void time_to_string(time_t stWhen, SINT8 *pBuffer, UINT32 nSize)
{
    struct tm stWhenTm;

    localtime_r(&stWhen, &stWhenTm);
    snprintf(pBuffer, nSize - 1, "%04d/%02d/%02d %02d:%02d:%02d",
        1900 + stWhenTm.tm_year,
        1 + stWhenTm.tm_mon,
        stWhenTm.tm_mday,
        stWhenTm.tm_hour,
        stWhenTm.tm_min,
        stWhenTm.tm_sec);
}

void cmdline_to_argcv(char *cmd, int *argc, char *argv[])
{
    int count = 0;
    char *head;
    char *end;

    head = cmd;
    do
    {
        if (count >= *argc)
        {
            break;
        }

        /* 去除首部多余的空格与制表符 */
        for (; (*head == ' ' || *head == '\t'); head++)
        {
        }

        if (*head == '\0')
        {
            break;
        }

        if ((NULL != (end = strchr(head, ' ')))
            || (NULL != (end = strchr(head, '\t')))
           )
        {
            *end = '\0';
            argv[count++] = head;
            head = end + 1;
        }
        else
        {
            argv[count++] = head;
            break;
        }
    } while (1);

    argv[count] = NULL;
    *argc = count;
}

void bc_execvp(const char *fmt, ...)
{
    va_list args;
    char cmd[512] = {0};
    char *argv[128] = {0};
    int argc = sizeof(argv) / sizeof(argv[0]);

	va_start(args, fmt);
    vsnprintf(cmd, sizeof(cmd) - 1, fmt, args);
	va_end(args);

    cmdline_to_argcv(cmd, &argc, argv);

    execvp(argv[0], argv);
}

void sig_handler(int sig)
{
    int bakup = errno;

    switch (sig)
    {
        case SIGALRM:
        case SIGTERM:
            system("killall -9 wget");
            break;
        default:
            break;
    }

    errno = bakup;
}

int download_file(char *cmd, int time_out)
{
    pid_t pid;
    int status;
    unsigned long msec = (unsigned long)time_out * 1000;
    struct sigaction nsa;
    struct sigaction osa;
    struct itimerval nitv;
    struct itimerval oitv;

    if (NULL == cmd)
    {
        LOG(DLOG_ERR, "cmd point to null");
        return -1;
    }

    pid = vfork();

    if (-1 == pid) /* 异常情况 */
    {
        return -1;
    }

    if (pid == 0) /* 子进程 */
    {
        bc_execvp(cmd);
    }

    if (0 != msec)
    {
    	nsa.sa_handler = sig_handler;
    	sigemptyset(&nsa.sa_mask);
    	nsa.sa_flags = 0;
    	sigaction(SIGALRM, &nsa, &osa);

    	nitv.it_value.tv_sec = msec / 1000;
    	nitv.it_value.tv_usec = (msec % 1000) * 1000;
    	nitv.it_interval.tv_sec = 0;
        nitv.it_interval.tv_usec = 0;
    	setitimer(ITIMER_REAL, &nitv, &oitv);
    }

    /* 父进程等待子进程返回 */
    do
    {
        if (waitpid(pid, &status, 0) == -1)
        {
            if (EINTR != errno)
            {
                status = -1;
                break;
            }
        }
        else
        {
            break;
        }
    } while (1);

    /*-------- 根据子进程退出状态进行相应处理 --------*/
    if (0 != msec)
    {
        /* 恢复旧的SIGALRM的处理 */
    	sigaction(SIGALRM, &osa, NULL);
        setitimer(ITIMER_REAL, &oitv, NULL);
    }

    if (status != 0)
    {
       return -1;
    }

    return SUCCESS;
}

int cmd_read(const char *command, const char *ifname, const char *pszPrefix, const char *itemname, const char *seperator, char *value, size_t size)
{
	int ret = 0;
	FILE *fp = NULL;
	char cmd[128];
	char valuetemp[64]={0};
	char buff[256];
	char *pos = NULL;

	snprintf(cmd, sizeof(cmd) - 1, "%s %s 2>/dev/null", command, ifname);
	fp = popen(cmd, "r");
	if (!fp) 
	{
		LOG(DLOG_ERR, "popen failed");
		return -1;
	}
	
	ret = -1;		/* default not found */
	while (!feof(fp)) 
	{
		if (!fgets(buff, sizeof(buff), fp)) 
		{
			break;
		}
		
        if (pszPrefix) 
        {/*to continue the followint strstr() marked 2, it must meet the condition in this embrace*/
            char *tp = strstr(buff, pszPrefix);
            if(!tp) continue;
        }
        
		pos = strstr(buff, itemname);   // 2 
		if (!pos) 
		{
			continue;
		}
		
		ret = 0;
		if (value && size) 
		{
			pos += strlen(itemname);
			pos = strtok(pos, seperator);
			if (strlen(pos) < size) 
			{	
                for (; ;)//去掉字符串开始的空格
                {
                    if (*pos == ' ')
                        pos++;
                    else	
                        break;
                }
				if (*pos == '\0')
				{
					break;//字符串为空,直接返回  
				}	
				strcpy(valuetemp, pos);//dest 和src不能重叠
				strcpy(value, valuetemp);
				pos = value;
				while (*pos != ' ' && *pos != '\0')//去掉字符串后面的部分,加上结束符
				{
					pos++;
				}
				*pos = '\0';
				break;
			} 
			else 
			{
			
				LOG(DLOG_ERR, "err: buffer size too small!");
				ret = -1;
				break;
			}
		}
		break;
	}
	
	while (!feof(fp)) 
	{
		if (!fgets(buff, sizeof(buff), fp)) 
		{
			break;
		}
	}
	SAFE_PCLOSE(fp);
	
	return ret;
}

int str_cmp_no_case(const char *p1, const char *p2)
{
    if (p1 == NULL || p2 == NULL)
    {
        LOG(DLOG_ERR, "NULL pointer");
        return -1;
    }
    
    while (*p1)
    {
        char c1 = *p1;
        char c2 = *p2;

        if (c1 >= 'A' && c1 <= 'Z')
        {
            c1 += 'a' - 'A';
        }

        if (c2 >= 'A' && c2 <= 'Z')
        {
            c2 += 'a' - 'A';
        }

        if (c1 != c2)
        {
            return c1 - c2;
        }

        p1++;
        p2++;
    }

    return *p1 - *p2;
}

int mac_str_to_hex(char *str, unsigned char *mac)
{
    int i = 0;
    char *s, *e;

    if (NULL == str || NULL == mac)
    {
        return -1;
    }

    s = (char *)str;
    for (i = 0; i < 6; i++)
    {
        mac[i] = s ? strtoul(s, &e, 16) : 0;
        if (s)
            s = (*e) ? e + 1 : e;
    }

    return 0;
}

char *str2lwr(char *s)
{
    char *str;
    
    str = s;
    while (*str != '\0')
    {
        if (*str >= 'A' && *str <= 'Z') 
        {
            *str += 'a'-'A';
        }
        str++;
    }
    
    return s;
}

int check_mac_format(char *pstr)
{
	int i;

	if (NULL == pstr)
	    return -1;

	if (strlen(pstr) > 17)
	{
		return -1;
	}
	
	for (i = 0; i < 17; i++)
	{
		if (i == 2 || i == 5 || i == 8 || i == 11 || i == 14)
		{
			if (!strncmp(&pstr[i], ":", 1))
				continue;
			else
			{
				LOG(DLOG_ERR, "%dth Characters is not ':'\n", i);
				return -1;
			}
		}
		if ((pstr[i] >= 'a' && pstr[i] <= 'f') || (pstr[i] >= 'A' && pstr[i] <= 'F') || (pstr[i] >= '0' && pstr[i] <= '9'))
			continue;
		else
		{
			LOG(DLOG_ERR, "Characters shuold be hex\n");
			return -1;
		}
	}

	return 0;
}

int common_del_string_line_break(char *str)
{
    char *tmp = str;

    while (*str != '\0')
    {
        if ((*str != '\n') && (*str != '\r'))
        {
            *tmp++ = *str;
        }
        ++str;
    }
    *tmp = '\0';

    return 0;
}

int safe_strcpy(char *dst, char *src)
{
	if((dst == NULL) || (src == NULL))
		return -1;
	
	strcpy(dst,src);
	return 0;
}

int safe_strcmp(char *cp1, char *cp2)
{
	if((cp1 == NULL) || (cp2 == NULL))
		return -1;
	
	return strcmp(cp1, cp2);
}

int safe_strncmp(char *cp1, char *cp2, size_t sz)
{
	if((cp1 == NULL) || (cp2 == NULL))
		return -1;
	
	return strncmp(cp1, cp2, sz);
}

int safe_strcasecmp(char *cp1, char *cp2)
{
	if((cp1 == NULL) || (cp2 == NULL))
		return -1;
	
	return strcasecmp(cp1, cp2);
}

int safe_strtol(const char *ptr, int base, long *value)
{
	int ret = -1;
	char *start = NULL;
	char *endptr = NULL;
	
	assert(ptr);
	assert(value);
	*value = strtol(ptr, &endptr, base);

	if (errno == ERANGE && (*value == LONG_MAX || *value == LONG_MIN)) {
		//printf("strtol error=%d\n", errno);	
		Err_Goto(ret, -1, out);
	}
	
	if (endptr == ptr) {
		//printf("No digits were found\n");
		Err_Goto(ret, 1, out);
	}
	
	if (*endptr != '\0') {
		//printf("Further characters after number: %s\n", endptr);
		Err_Goto(ret, 2, out);
	}

	if (errno != 0 && *value == 0) {
		for(start = (char *)ptr; start < endptr; start++)
		{
			if(*start != '0')
				break;
		}
		if(start != endptr) {
			//printf("strtol error=%d\n", errno);
			Err_Goto(ret, -1, out);
		}
	}

	ret = 0;
	
out:
	return ret;
}

char *safe_strrpl(char *s, const char *s1, const char *s2)
{
    char *ptr = NULL;
	assert(s);
	assert(s1);
	assert(s2);
	if(str_yes_null(s2))
		return s;
    while(NULL != (ptr = strstr(s, s1)))
    {
        memmove(ptr + strlen(s2) , ptr + strlen(s1), strlen(ptr) - strlen(s1) + 1);
        memcpy(ptr, &s2[0], strlen(s2));
    }
    return s;
}

int r_file(const char *file, char *value)
{
	FILE *fp = NULL;
	char *mapping = NULL;

	if((NULL == file) || (NULL == value))
		return -1;
	
	if(NULL == (fp = fopen(file, "r")))
	{
		//LOG(DLOG_ERR, "open '%s' file failed\n", file);
		return -1;
	}
	
	while (fgets(value, BUF_128, fp) != NULL)
	{
		if(mapping == NULL)
			goto retr;
		if (strstr(value, mapping) != NULL)
            goto retr;
	}
	fclose(fp);
	return -1;
	
retr:
	fclose(fp);
	common_del_string_line_break(value);
	if(!value[0]) return -1;
    return 0;
}

int getdns(const char *file, char *value)
{
	FILE *fp = NULL;
    char buffer[BUF_32];

	if((NULL == file) || (NULL == value))
		return -1;
	
	if(NULL == (fp = fopen(file, "r")))
	{
		//LOG(DLOG_ERR, "open '%s' file failed\n", file);
		return -1;
	}
	
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // 蹇界暐闈瀗ameserver鐨勮
        if (strncmp(buffer, "nameserver ", 11) == 0) {
            strcat(value, buffer + 11);
            break;
        }
    }

	fclose(fp);
    common_del_string_line_break(value);
    return 0;
}


int r_file_all(const char *file, char *value, size_t size)
{
	int idx = 0;
	int ret = -1;
	FILE *fp = NULL;

	if((NULL == file) || (NULL == value))
		return -1;
	
	if(NULL == (fp = fopen(file, "r")))
	{
		LOG(DLOG_ERR, "open '%s' file failed\n", file);
		return -1;
	}
	
	while(!feof(fp))
	{
		value[idx++] = fgetc(fp);
		if(idx > size)
		{
			Err_Goto(ret, -1, retr);
		}
	}
	ret = 0;
	
retr:
	fclose(fp);
    return ret;
}

uint32_t read_file(const char *filename, unsigned char *buffer, size_t max_size) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        return 0;
    }
    uint32_t bytes_read = fread(buffer, 1, max_size, file);
    fclose(file);
    return bytes_read;
}

int r_file_b(const char *file, long offset, int whence, size_t length, char *value)
{
    int ret = -1;
    FILE *fp = NULL;
    if((file == NULL) || (value == NULL))
    {
        LOG(DLOG_ERR, "Invaild params:file=NULL || value=NULL.\n");
        goto out;
    }
    if((SEEK_SET != whence) && (SEEK_CUR != whence) && (SEEK_END != whence))
    {
        LOG(DLOG_ERR, "Invaild params: whence=%d.\n",whence);
        goto out;
    }
    if(NULL == (fp = fopen(file, "rb")))
    {
        LOG(DLOG_ERR, "open '%s' file failed\n", file);
        goto out;
    }
    if(0 != fseek(fp, offset, whence))
    {
        LOG(DLOG_ERR, "fseek %s file with offset=%ld, whence=%d error!\n", file, offset, whence);
        goto fpout;
    }
    if( length != fread(value, 1, length, fp))
    {
        LOG(DLOG_ERR, "fread %s file with error!\n",file);
        goto fpout;
    }
	
fpout:
    fclose(fp);
out:
    ret = 0;
    return ret;
}

int w_file(const char *file, char *mode, char *value)
{
	int ret = -1;
    FILE *fp = NULL;
	
	if((NULL == file) || (NULL == value))
		goto retr;
		
	if(NULL == (fp = fopen(file, mode ? mode : "w+")))
		goto retr;
	
    fwrite(value, strlen(value), 1, fp);
    fclose(fp);
	ret = 0;
	
retr:
	return ret;
}


int w_file_b(const char *file, char *mode, uint8_t *data, uint32_t len)
{
	int ret = -1;
    FILE *fp = NULL;

	if(NULL == (fp = fopen(file, mode ? mode : "ab+")))
	{
		LOG(DLOG_ERR, "fopen file %s error, %s!!\n", file, strerror(errno));
		goto exit;
	}

	if(1 != fwrite(data, len, 1, fp))
	{
		LOG(DLOG_ERR, "fwrite error, %s!!\n", strerror(errno));
		goto exit;	
	}
	if(fflush(fp))
	{
		LOG(DLOG_ERR, "fflush error, %s!!\n", strerror(errno));
		goto exit;
	}

	ret = 0;
exit:	
	safe_fclose(fp);
	return ret;
}

int move(const char *src, const char *dst, int mod)
{
	int ret = -1;
	int status = -1;
	struct stat fst = {0};
	char cmd[BUF_512] = {0};
	
	if((src == NULL) || (dst == NULL))
		goto out;
	if(stat(src, &fst))
	{
		LOG(DLOG_ERR, "get %s stat failed!", src);
		goto out;
	}
	
	if(S_ISREG(fst.st_mode) || S_ISDIR(fst.st_mode))
	{
    	if(mod && chmod(src, mod))
    	{
    		LOG(DLOG_ERR, "chmod error with errno=%d.\n",errno);
    		goto out;
    	}
	}else{
	    LOG(DLOG_ERR, "unsupport file type to mv!");
		goto out;
	}
		
	snprintf(cmd, BUF_512, "mv %s %s", src, dst);
    if (safe_system_value(cmd, &status, 1))
    {
        LOG(DLOG_ERR, "---command:%s failed---\n", cmd);
        goto out;	
    }
    if(status)
	{
        LOG(DLOG_ERR, "---command:%s failed---\n", cmd);
		goto out;	
	}
	
	ret = 0;
out:
	return ret;
}

int copy_file(const char *src, const char *dst)
{
	int ret = -1;
	int fsrc,fdst;
	int rsize,wsize;
	struct stat src_st = {0};
	char *ptr = NULL;
	char buff[BUF_256] = {0};

	if((src == NULL) || (dst == NULL))
		goto out;
	if(stat(src, &src_st))
	{
		LOG(DLOG_ERR, "get %s stat failed!", src);
		goto out;
	}
	if(!S_ISREG(src_st.st_mode))
	{
	    LOG(DLOG_ERR, "only support file type to cp!");
		goto out;	
	}
	if(!access(dst, F_OK))
		remove(dst); 

	fsrc = open(src,O_RDONLY);
	fdst = open(dst,O_WRONLY|O_CREAT,0644);
	if((fsrc < 0) || (fdst < 0))
	{
	    LOG(DLOG_ERR, "open %s or %s file failed!", src, dst);
		goto out;	
	}		
	while((rsize = read(fsrc,buff,sizeof(buff)))>0)
	{
		ptr = buff;
		while(rsize)
		{
			wsize = write(fdst,ptr,rsize);
			rsize = rsize-wsize;
			ptr+= wsize;
		}
	}
	close(fsrc);
	close(fdst);
	ret = 0;
out:
	return ret;
}

int copy(const char *src, const char *dst, int mod)
{
	int ret = -1;
	int status = -1;
	struct stat fst = {0};
	char cmd[BUF_512] = {0};
	
	if((src == NULL) || (dst == NULL))
		goto out;
	if(stat(src, &fst))
	{
		LOG(DLOG_ERR, "get %s stat failed!", src);
		goto out;
	}
	
	if(S_ISREG(fst.st_mode) || S_ISDIR(fst.st_mode))
	{
    	if(mod && chmod(src, mod))
    	{
    		LOG(DLOG_ERR, "chmod error with errno=%d.\n",errno);
    		goto out;
    	}
		if(S_ISDIR(fst.st_mode)){
			snprintf(cmd, BUF_512, "cp -rf %s %s", src, dst);
		    if (safe_system_value(cmd, &status, 1))
		    {
		        LOG(DLOG_ERR, "---command:%s failed---\n", cmd);
		        goto out;	
		    }
		    if(status)
			{
		        LOG(DLOG_ERR, "---command:%s failed---\n", cmd);
				goto out;	
			}
			ret = 0;
		}else{
			ret = copy_file(src, dst);
		}
	}else{
	    LOG(DLOG_ERR, "unsupport file type to mv!");
		goto out;
	}
out:
	return ret;
}

static size_t wget_fwrite(void *buffer, size_t size, size_t nmemb, void *stream)
{
	return fwrite(buffer, size, nmemb, stream);
}

int wget(const char *url, const char *dir, const char *file, int timeout)
{
	int ret = -1;
	CURL *curl = NULL;
	long retcode = 0;
	FILE *stream = NULL;
	char wfile[BUF_512] = {0};
	
	assert(url);
	assert(dir);
	assert(file);

	snprintf(wfile, sizeof(wfile), "%s/%s", dir, file);
	remove(wfile);
	if(NULL == (stream = fopen(wfile, "wb")))
	{
		LOG(DLOG_ERR, "open %s file failed!", wfile);
		goto out;
	}
	if(NULL == (curl = curl_easy_init()))
	{
		LOG(DLOG_ERR, "curl_easy_init failed!");
		goto out;
	}

	curl_easy_setopt(curl, CURLOPT_URL, url);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, timeout);
	curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, false);
	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, false);
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, wget_fwrite);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, stream);
	ret = curl_easy_perform(curl);
	if(ret != 0)
	{
		LOG(DLOG_ERR, "curl_easy_perform error=%d!", ret);
		goto out;
	}
	ret = curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &retcode);
	if(ret != 0)
	{
		LOG(DLOG_ERR, "curl_easy_getinfo CURLINFO_RESPONSE_CODE error=%d!", ret);
		goto out;
	}
	if(retcode != 200)
	{
		LOG(DLOG_NOTICE, "url(%s) httpcode=%d!", url, retcode);
		Err_Goto(ret, -1, out);
	}
    
out:
	curl_easy_cleanup(curl);
	safe_fclose(stream);
	return ret;	
}

int wput(const char *url, const char *file, int timeout)
{
	int ret = -1;
	CURL *curl = NULL;
	long retcode = 0;
	struct curl_httppost *post = NULL;
	struct curl_httppost *last = NULL;
	struct curl_slist* hlist = NULL;
	
	assert(url);
	assert(file);
	
	if(access(file, F_OK))
	{
		LOG(DLOG_ERR, "no %s file!", file);
		goto out;
	}
	if(NULL == (curl = curl_easy_init()))
	{
		LOG(DLOG_ERR, "curl_easy_init failed!");
		goto out;
	}

	curl_easy_setopt(curl, CURLOPT_URL, url);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, timeout);
	curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, false);
	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, false);	
	hlist = curl_slist_append(hlist, "Expect:");
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, hlist);
	curl_formadd(&post, &last, CURLFORM_COPYNAME, "file", CURLFORM_FILE, file, CURLFORM_END);
	curl_formadd(&post, &last, CURLFORM_CONTENTTYPE, "application/octet-stream", CURLFORM_END);	
	curl_formadd(&post, &last, CURLFORM_COPYNAME, "submit", CURLFORM_COPYCONTENTS, "upload", CURLFORM_END);
	curl_easy_setopt(curl, CURLOPT_HTTPPOST, post);
	ret = curl_easy_perform(curl);
	curl_easy_cleanup(curl);
	curl_formfree(post);
	curl_slist_free_all(hlist);
	if(ret != 0)
	{
		LOG(DLOG_ERR, "curl_easy_perform error=%d!", ret);
		goto out;
	}
	ret = curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &retcode);
	if(ret != 0)
	{
		LOG(DLOG_ERR, "curl_easy_getinfo CURLINFO_RESPONSE_CODE error=%d!", ret);
		goto out;
	}
	if(retcode != 200)
	{
		LOG(DLOG_NOTICE, "url(%s) httpcode=%d!", url, retcode);
		Err_Goto(ret, -1, out);
	}
	
out:
	return ret;	
}

char *str_strsep(char **stringp,  const char *delim, size_t delimsize, bool withtail)
{
    char *p, *tail;
    if (((tail = *stringp) == NULL) || (delim == NULL))
        return NULL;
    p = strstr(tail, delim);
    if(p){
        memset(p, 0, delimsize);
        p+= delimsize;
        if(*p == 0)
            *stringp = NULL;
        else
            *stringp = p;
    } else {
        if(withtail)
			*stringp = NULL;
        else
            return NULL;
    }
    return tail;
}

char *str_strsep_prem(char **stringp,  const char *delim, size_t delimsize, bool withtail, FUNC_PREM prem)
{
    char *p, *tail;
	if (prem && prem())
		return NULL;
    if (((tail = *stringp) == NULL) || (delim == NULL))
        return NULL;
    p = strstr(tail, delim);
    if(p){
        memset(p, 0, delimsize);
        p+= delimsize;
        if(*p == 0)
            *stringp = NULL;
        else
            *stringp = p;
    } else {
        if(withtail)
			*stringp = NULL;
        else
            return NULL;
    }
    return tail;
}

char *str_strsep_ignsep(char **stringp, const char *dm, size_t dmsize, const char *igndm, size_t igndmsize, bool withtail)
{
    char *p, *q, *tail;
    if (((tail = *stringp) == NULL) || (dm == NULL) || (igndm == NULL))
        return NULL;
    p = strstr(tail, dm);
	q = strstr(tail, igndm);
	
    if((p != NULL) && (q == NULL))
    {
		//case dm, nocase igndm
		memset(p, 0, dmsize);
        p+= dmsize;
        if(*p == 0)
            *stringp = NULL;
        else
            *stringp = p;
    }else if((p == NULL) && (q != NULL)){
        //nocase dm, case igndm
		memset(q, 0, igndmsize);
		q += igndmsize;
		*stringp = q;
		tail = str_strsep_ignsep(stringp, dm, dmsize, igndm, igndmsize, withtail);
	}else if((p != NULL) && (q != NULL)){
        //case dm, case igndm
        if(p >= q)
        {
			memset(q, 0, igndmsize);
			q += igndmsize;
			*stringp = q;
			tail = str_strsep_ignsep(stringp, dm, dmsize, igndm, igndmsize, withtail);
        }else{
        	memset(p, 0, dmsize);
            p+= dmsize;
            if(*p == 0)
                *stringp = NULL;
            else
                *stringp = p;
        }
	}else{
	    //nocase dm, nocase igndm
	    if(withtail)
			*stringp = NULL;
        else
            return NULL;
	}

    return tail;
}

char *strlower(char *string)
{
	char	*s;
//strlwr
	assert(string);

	if (string == NULL) {
		return NULL;
	}

	s = string;
	while (*s) {
		if (isupper(*s)) {
			*s = (char) tolower(*s);
		}
		s++;
	}
	*s = '\0';
	return string;
}

char *strupper(char *string)
{
	char	*s;
//strupr
	assert(string);
	if (string == NULL) {
		return NULL;
	}

	s = string;
	while (*s) {
		if (islower(*s)) {
			*s = (char) toupper(*s);
		}
		s++;
	}
	*s = '\0';
	return string;
}

long memtol(const char *nptr, int base, int len)
{
    const char *p = nptr;
    unsigned long ret;
    int i, ch;

    base = base ? base : 16;
    if((base != 10 && base != 16 && base != 8) || (len > 8))
        return 0;  
         
    for (i = 0, ret = 0; i < len; p++, i++)
    {    
		ch = *p;
        if (isdigit(ch))
            ch -= '0';
        else if (isalpha(ch)) 
            ch -= isupper(ch) ? 'A' - 10 : 'a' - 10;
        else
            break;
       
        if (ch >= base)
            break;

        ret *= base;
        ret += ch; 
    }

    return ret;
}

long long memtoll(const char *nptr, int base, int len)
{
    const char *p = nptr;
    unsigned long long ret;
    int i, ch;

    base = base ? base : 16;
    if((base != 10 && base != 16 && base != 8) || (len > 16))
        return 0;  
         
    for (i = 0, ret = 0; i < len; p++, i++)
    {   
		ch = *p;
        if (isdigit(ch))
            ch -= '0';
        else if (isalpha(ch)) 
            ch -= isupper(ch) ? 'A' - 10 : 'a' - 10;
        else
            break;
       
        if (ch >= base)
            break;

        ret *= base;
        ret += ch; 
    }

    return ret;
}

char *memtostr(const char *mem, char *str, int len)
{
    int i,j;
    char ch;
    const char *p = mem;

    for(i = 0, j = 0; i < len; p++, i++)
    {
        ch = *p;
        if (isdigit(ch))
            ch -= '0';
        else if (isxdigit(ch))
            ch -= isupper(ch) ? 'A' - 10 : 'a' - 10;
        else
            break;
        str[j] += ch;
        if(i%2)
            str[++j] = 0;
        else
            str[j] = str[j] << 4;
    }
    return str;
}

int hextostr(char *str, const uint8_t* hex, int len)
{
	uint8_t ch;
	int i = 0, j = 0, k = 0;
	for(i = 0; i < len; i++)
	{    
		for(k = 0, ch = hex[i]>>4; k < 2; k++, ch = 0x0f & hex[i])
		{
			if(ch < 0xA)
				str[j++] = ch+'0';
			else
				str[j++] = ch - 0xA +'A';
		}
	}
	str[j++] = '\0';
	return 0;
}

uint8_t *strtohex(uint8_t *hex, const char *str, int len)
{
    int i,j;
    char ch;
    const char *p = str;

    for(i = 0, j = 0; i < len; p++, i++)
    {
        ch = *p;
        if (isdigit(ch))
            ch -= '0';
        else if (isxdigit(ch))
            ch -= isupper(ch) ? 'A' - 10 : 'a' - 10;
        else
            break;

        hex[j] += ch;
        if(i%2)
            hex[++j] = 0;
        else
            hex[j] = hex[j] << 4;
    }

    return hex;
}

int usb_file(char *opath, const char *file)
{
	DIR *dp = NULL;
	struct stat st = {0};
	const char *dir = "/mnt/";
	char path[BUF_256] = {0};
	struct dirent *dirp = NULL;
    bool ret = false;
	
	assert(file);
	assert(path);
	if (NULL == (dp = opendir(dir)))
	{
		printf("open dir %s failed!", dir);
		goto out;
	}
	
	while((dirp = readdir(dp)) != NULL)
    {
        if(dirp->d_name[0] == '.')
            continue;   
        if(strncmp(dirp->d_name, "sd", 2))
            continue;
		sprintf(path, "%s%s", dir, dirp->d_name);
		if(stat(path, &st))
			continue;
		if(S_ISDIR(st.st_mode))
		{
	        DIR *subdp = NULL;
		    struct dirent *subdirp = NULL;
			if(NULL == (subdp = opendir(path)))
                continue;
            while((subdirp = readdir(subdp)) != NULL)
            {
                if(subdirp->d_name[0] == '.')
                    continue;
				if(!strcmp(subdirp->d_name, file))
				{
					sprintf(opath, "%s%s/%s", dir, dirp->d_name, subdirp->d_name);
					ret = true;
				    break;
				}
            }
			closedir(subdp);
		}
    }
    closedir(dp);
out: 
    return ret;
}

short htonshort(unsigned char high, unsigned char low) {
    return (short)((high << 8) | low);
}
void htonbyte(uint16_t value, uint8_t *buffer) {
    buffer[0] = (value >> 8) & 0xFF; // High byte
    buffer[1] = value & 0xFF;        // Low byte
}

uint32_t bytesTo4Long(uint8_t* array, int offset) {
    uint32_t nData = (array[offset] & 0xFF);        // Extracts the first byte.
    nData = nData << 8;                         // Shifts left to make space for the next byte.
    nData += (array[offset + 1] & 0xFF);        // Adds the second byte.
    nData = nData << 8;                         // Shifts again for the next byte.
    nData += (array[offset + 2] & 0xFF);        // Adds the third byte.
    nData = nData << 8;                         // Shifts for the final byte.
    nData += (array[offset + 3] & 0xFF);        // Adds the fourth byte.

    return nData;
}


uint16_t bytesTo2Int(uint8_t* array, int offset) {
    uint16_t nData = (array[offset] & 0xFF);   // Extract the first byte.
    nData = nData << 8;                   // Shift left by 8 bits.
    nData += (array[offset + 1] & 0xFF);  // Add the second byte.

    return nData;
}

int run_bletools(const char *arg1, const char *arg2)
{
    pid_t pid;
    int status;

    pid = fork();
    if (pid < 0) {
        LOG(DLOG_ERR, "run_bletools fork failed!");
        return -1;
    } else if (pid == 0) {
        execlp("bletools", "bletools", arg1, arg2, (char *)NULL);
        LOG(DLOG_ERR, "run_bletools execlp failed!");
        exit(127);
    } else {
        // 鐖惰繘绋嬬瓑寰呭瓙杩涚▼缁撴潫
        if (waitpid(pid, &status, 0) == -1) {
            LOG(DLOG_ERR, "run_bletools waitpid failed!");
            return -1;
        }

        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);  // 杩斿洖瀛愯繘绋嬮��鍑虹爜
        } else {
            LOG(DLOG_ERR, "run_bletools Child process did not exit normally");
            return -1;
        }
    }
}

int is_mounted(const char *mountpoint)
{
    struct stat st_root, st_mp;

    stat("/", &st_root);
    if (stat(mountpoint, &st_mp) != 0)
        return 0;

    return st_root.st_dev != st_mp.st_dev;
}

uint64_t mac_to_u64(const uint8_t mac[6])
{
    return  ((uint64_t)mac[0] << 40) |
            ((uint64_t)mac[1] << 32) |
            ((uint64_t)mac[2] << 24) |
            ((uint64_t)mac[3] << 16) |
            ((uint64_t)mac[4] << 8)  |
            ((uint64_t)mac[5]);
}


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

