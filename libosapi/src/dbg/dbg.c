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

#include "dbg.h"



#define DEC_PATTERN "^[0-9]{1,3}$"
#define HEX_PATTERN "^0[xX][0-9a-fA-F]{1,2}$"

/******************************************************************************
 *                           PRIVATE VARIATES                                *
 ******************************************************************************/
dbginfo info = {0};
/******************************************************************************
 *                           PRIVATE FUNCTIONS                                *
 ******************************************************************************/

#define LOG_BUF_SIZE 4096

typedef struct {
    char buf[LOG_BUF_SIZE];
    size_t len;
    pthread_mutex_t lock;
    time_t last_flush;
} log_buffer_t;

static log_buffer_t g_logbuf = {
    .len = 0,
    .lock = PTHREAD_MUTEX_INITIALIZER,
    .last_flush = 0
};


void buffered_write(const char *data, size_t len)
{
    time_t now;
    FILE *fp = NULL;

    pthread_mutex_lock(&g_logbuf.lock);

    /* 如果单条日志比 buffer 还大，直接写文件 */
    if (len >= LOG_BUF_SIZE) {
        fp = fopen(F_DEBUG, "a");
        if (fp) {
            fwrite(data, 1, len, fp);
            fclose(fp);
        }
        pthread_mutex_unlock(&g_logbuf.lock);
        return;
    }

    /* buffer 不够，先 flush */
    if (g_logbuf.len + len > LOG_BUF_SIZE) {
        fp = fopen(F_DEBUG, "a");
        if (fp) {
            fwrite(g_logbuf.buf, 1, g_logbuf.len, fp);
            fclose(fp);
        }
        g_logbuf.len = 0;
        g_logbuf.last_flush = time(NULL);
    }

    /* 追加到 buffer */
    memcpy(g_logbuf.buf + g_logbuf.len, data, len);
    g_logbuf.len += len;

    now = time(NULL);

    /* 时间到，flush */
    if (now - g_logbuf.last_flush >= 2) {
        fp = fopen(F_DEBUG, "a");
        if (fp) {
            fwrite(g_logbuf.buf, 1, g_logbuf.len, fp);
            fclose(fp);
        }
        g_logbuf.len = 0;
        g_logbuf.last_flush = now;
    }

    pthread_mutex_unlock(&g_logbuf.lock);
}


static const char *s(unsigned char dbg_level)
{
	int idx = 0;
	const char *strlog[] = {"ERROR", "NOTICE", "WARN", "INFO", "TRACE", "DEBUG", "ALL", "OFF"};
	switch(dbg_level)
	{
		case DLOG_ERR:   idx = 0; break;
		case DLOG_NOTICE:idx = 1; break;
		case DLOG_WARN:  idx = 2; break;
		case DLOG_INFO:  idx = 3; break;
		case DLOG_TRACE: idx = 4; break;
		case DLOG_DEBUG: idx = 5; break;
		case DLOG_ALL:   idx = 6; break;
		case DLOG_OFF:   idx = 7; break;
	}
	return strlog[idx];
}

static int trans_level(char *sarg, UINT8 *lvl)
{
	int ret = -1;
	int i = 0, cnt = 0;
	char *x[8]= {0};
	char str[BUF_128] = {0};
	unsigned long v = DLOG_OFF;	
	
	if((lvl == NULL) || (sarg == NULL))
		goto out;
	
	strcpy(str,sarg);
    split_string(str, x, '-', sizeof(x)/sizeof(x[0]), &cnt);
	for(i = 0; i < cnt; i++)
	{
		if(!strcasecmp(x[i], s(DLOG_ERR))){
		    v |= DLOG_ERR;
		}else if(!strcasecmp(x[i], s(DLOG_NOTICE))){
	        v |= DLOG_NOTICE;
		}else if(!strcasecmp(x[i], s(DLOG_WARN))){
			v |= DLOG_WARN;
		}else if(!strcasecmp(x[i], s(DLOG_INFO))){
			v |= DLOG_INFO;
	    }else if(!strcasecmp(x[i], s(DLOG_TRACE))){
			v |= DLOG_TRACE;
		}else if(!strcasecmp(x[i], s(DLOG_DEBUG))){
	        v |= DLOG_DEBUG;
		}else if(!strcasecmp(x[i], s(DLOG_ALL))){
		    v = DLOG_ALL;
			break;
		}else if(!strcasecmp(x[i], s(DLOG_OFF))){
	        v = DLOG_OFF;
		    break;
		}else if(!string_match(x[i], HEX_PATTERN)){
		    v = strtoul(x[i], NULL, 16);
			break;
		}else if(!string_match(x[i], DEC_PATTERN)){
			v = strtoul(x[i], NULL, 10);
			break;
		}else{
		    goto out;
		}
	}
	if(v > 0xff) goto out;
	*lvl = (UINT8)v;
	ret = 0;
out:
	return ret;
}

static time_t get_ctime(u_string *cpath)
{
	struct stat sta = {0};
	if (cpath == NULL)
		goto out;
    if (0 != stat(cpath->str, &sta))
		goto out;
	return sta.st_mtime;
out:
	return 0;
}

static unsigned char get_level(u_string *cpath)
{
	char *p;
	unsigned char level = 0;
	char value[BUF_128] = {0};
	if (cpath == NULL)
	    goto out;
	if(r_file(cpath->str, value))
		goto out;
	if(NULL != (p = strchr(value, ' ')))
		*p = '\0';
	trans_level(value, &level);
	return level;
out:
	return 0;
}

static u_string * get_scn(u_string *cpath, u_string *pname)
{
	char *p;
	u_string *scn = NULL;
	char value[BUF_128] = {0};
	if (!cpath || !pname)
	    goto out;
	if(r_file(cpath->str, value))
		goto out;
	if((p = strchr(value, ' '))) {
		scn = u_strdup_raw((++p));
	} else {
	    sprintf(value, "/var/log/%s",pname->str);
	    scn = u_strdup_raw(value);
	}
out:
	return scn;
}

static u_string *get_pname(void)
{
	u_string *p = NULL;
	char path[BUF_128] = {0};
	char value[BUF_128] = {0};

    snprintf(path, sizeof(path), "/proc/%d/comm", getpid());
    if(r_file(path, value))
		goto out;
	
	p = u_strdup_raw(value);
out:
    return p;
}

static u_string *get_cpath(u_string *pname)
{
	u_string *p = NULL;
	char cpath[BUF_128] = {0};
    snprintf(cpath, sizeof(cpath), "/tmp/.%s", pname->str);
	p = u_strdup_raw(cpath);
    return p;
}


static void reload_info(void)
{
	time_t ctime;
	if (info.pname == NULL)
		info.pname = get_pname();
	if (info.path == NULL)
		info.path = get_cpath(info.pname);

	ctime = get_ctime(info.path);
	if(info.time == ctime)
		goto out;
	
	info.time = ctime;
	info.level = get_level(info.path);

	u_strfree(info.scn);
	info.scn = get_scn(info.path, info.pname);
out:
    return;
}

static void reload_info_periodic(void)
{
    static time_t last_reload = 0;
    time_t now = time(NULL);

    if(now - last_reload < 5) // 每 5 秒更新一次
        return;

    last_reload = now;
    reload_info();
}

static void _debug_sfp(const char *filename, int line, UINT8 level, const char *format, va_list vlist)
{
	FILE *sfp = NULL;
	time_t tm = time(NULL);
	
    if(NULL == (sfp = fopen(F_DEBUG, "a+")))
		goto out;
	if(flock(fileno(sfp), LOCK_EX) < 0)
		goto out;
	
    fprintf(sfp, "[%s][%.24s][%u](%s:%d): ", s(level), ctime(&tm), getpid(), filename, line);
    vfprintf(sfp, format, vlist);
    fputc('\n', sfp);
    fflush(sfp);
	flock(fileno(sfp), LOCK_UN);
out:	
	SAFE_FCLOSE(sfp);
	return;
}

static void _debug_scn(const char *filename, int line, UINT8 level, const char *format, va_list vlist)
{
	FILE *scn = NULL;
	time_t tm = time(NULL);

	if(info.scn == NULL)
		goto out;
    if((NULL == (scn = fopen(info.scn->str, "a+"))))
		goto out;
	if(flock(fileno(scn), LOCK_EX) < 0)
		goto out;

    if(level != DLOG_TRACE) 
		fprintf(scn, "[%s][%.24s][%u](%s:%d): ", s(level), ctime(&tm), getpid(), filename, line);
	
	vfprintf(scn, format, vlist);

	if(level != DLOG_TRACE)   
		fputc('\n', scn);
	
    fflush(scn);
	flock(fileno(scn), LOCK_UN);
out:	
	SAFE_FCLOSE(scn);
	return;
}

static void _debug_rst(void)
{
	struct stat st;
	if(!stat(F_DEBUG,&st) && (st.st_size >= F_DEBUG_SIZE))
	{
		rename(F_DEBUG,F_DEBUG_BAK);
	}
	if(!info.scn || info.scn->len < 5 || !strncmp(info.scn->str, "/dev", 4))
		return;
	if(!stat(info.scn->str,&st) && (st.st_size >= F_DEBUG_SIZE))
	{
		unlink(info.scn->str);
	}
}

static void _debug_rst_periodic(void)
{
    static time_t last_check = 0;
    time_t now = time(NULL);

    if(now - last_check < 5) // 每 5 秒检查一次
        return;

    last_check = now;

    struct stat st;
    if(!stat(F_DEBUG,&st) && (st.st_size >= F_DEBUG_SIZE))
    {
        rename(F_DEBUG,F_DEBUG_BAK);
    }
    if(!info.scn || info.scn->len < 5 || !strncmp(info.scn->str, "/dev", 4))
        return;
    if(!stat(info.scn->str,&st) && (st.st_size >= F_DEBUG_SIZE))
    {
        unlink(info.scn->str);
    }
}
/*
void _debug(const char *filename, int line, unsigned char level, const char *format, ...)
{
	va_list vlist;
	reload_info_periodic();

	if((level == DLOG_ERR) || (level == DLOG_NOTICE) || (info.level & level))
	{
	    _debug_rst();
		
		if((level == DLOG_ERR) || (level == DLOG_NOTICE))
		{	
		    va_start(vlist, format);
		    _debug_sfp(filename, line, level, format, vlist);
		    va_end(vlist);
	    }
	    if(info.level & level){
			va_start(vlist, format);
			_debug_scn(filename, line, level, format, vlist);
		    va_end(vlist);
		}
	}
	return;
}
*/
static const char *level_str(unsigned char level)
{
    switch (level) {
        case DLOG_ERR:    return "ERROR";
        case DLOG_NOTICE: return "NOTICE";
        case DLOG_INFO:   return "INFO";
        case DLOG_DEBUG:  return "DEBUG";
        default:          return "UNKNOWN";
    }
}

void _debug(const char *filename, int line, unsigned char level, const char *format, ...)
{
    va_list vlist;
    reload_info_periodic();

    if ((level == DLOG_ERR) || (info.level & level))
    {
        _debug_rst();

        char msg[512];
        va_start(vlist, format);
        int n = vsnprintf(msg, sizeof(msg), format, vlist);
        va_end(vlist);

        if (n < 0) return;

        // 构建完整日志行
        char final[600];
        time_t t = time(NULL);
        struct tm tm_info;
        localtime_r(&t, &tm_info);

        char tbuf[64];
        strftime(tbuf, sizeof(tbuf), "%a %b %d %H:%M:%S %Y", &tm_info);

        int fn = snprintf(final, sizeof(final),
                          "[%s][%s](%s:%d): %s\n",
                          level_str(level),
                          tbuf,
                          filename,
                          line,
                          msg);

        if (fn > 0) {
            buffered_write(final, strlen(final));
        }
    }
}

void _cntlimit_debug(const char *filename, int line, int *count, int limit,
                     unsigned char level, const char *format, ...)
{
    va_list vlist;
    reload_info();

    if ((level == DLOG_ERR) || (level == DLOG_NOTICE) || (info.level & level) || (limit > 0))
    {
        _debug_rst();

        if (*count == 0) {
            char msg[512];
            va_start(vlist, format);
            int n = vsnprintf(msg, sizeof(msg), format, vlist);
            va_end(vlist);

            if (n >= 0) {
                char final[600];
                time_t t = time(NULL);
                struct tm tm_info;
                localtime_r(&t, &tm_info);

                char tbuf[64];
                strftime(tbuf, sizeof(tbuf), "%a %b %d %H:%M:%S %Y", &tm_info);

                int fn = snprintf(final, sizeof(final),
                                  "[%s][%s](%s:%d): %s\n",
                                  level_str(level),
                                  tbuf,
                                  filename,
                                  line,
                                  msg);

                if (fn > 0) {
                    buffered_write(final, strlen(final));
                }
            }
        }

        *count = (*count + 1) >= limit ? 0 : (*count + 1);
    }
}


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

