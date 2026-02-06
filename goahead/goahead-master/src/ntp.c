#include "webs.h"
#include "ntp.h"

static void FormGetNtp(webs_t wp, char_t *path, char_t *query)
{
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
    ntpinfo_t ntp = {0};
	
	if (0 != (ret = get_ntp(&ntp))) {
        LOG(DLOG_ERR, "get_ntp failed!\n");
        goto exit;
    }
exit:
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg,"invalid param.");
	}
	
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",     2,
                        V_INT, "code",      code,
                        V_STR, "msg",       "success",
                        V_OBJ, "data",      4,
                        V_STR, "localtime", ntp.date,
                        V_STR, "timezone",  ntp.zonename,
                        V_SMI, "ntpenable", ntp.enable,
                        V_LSTR,"ntpserver", ntp.server, " ");
	
	websWriteResp(wp, len, out);
	safe_free(out);
	return ;
}

static void FormSetNtp(webs_t wp, char_t *path, char_t *query)
{
	int     i, len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	char    server[16][BUF_64] = {0};
    ntpinfo_t ntp = {0};
	
	if (0 != Prase_Json_String(query, 3,
                                    V_STR,  "timezone",  ntp.zonename,
                                    V_IMS,  "ntpenable", ntp.enable,
                                    V_LARY, "ntpserver", 16,
                                    V_STR,  ARRAY_SIZE(server[0]),        server))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }

	for(i = 0; i < 16; i++)
	{
		if(server[i][0] == '\0')
			break;
		else if(i != 0)
			strcat(ntp.server, " ");
	    strcat(ntp.server, server[i]);
	}

	if (0 != (ret = set_ntp(&ntp))) {
        LOG(DLOG_ERR, "set_ntp failed!\n");
        goto exit;
    }
exit:
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg,"invalid param.");
	}		
    out = Create_Json_String(&len, 1,
		                        V_OBJ, "state", 2,
                                V_INT, "code",  code,
                                V_STR, "msg",   "sucess");
	websWriteResp(wp, len, out);
	safe_free(out);
    if(0 == ret)
        safe_system("/etc/init.d/sysntpd restart;/etc/init.d/bleserve restart", 1);
	return ;
}

static void FormSyncTime(webs_t wp, char_t *path, char_t *query)
{
	int     i, len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	char    server[8][BUF_32];
    ntpinfo_t ntp = {0};
	
	if (0 != Prase_Json_String(query, 1,
                                    V_STR, "time",  ntp.systime))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	if (0 != (ret = sync_time(&ntp))) {
        LOG(DLOG_ERR, "sync_time failed!\n");
        goto exit;
    }
		
exit:
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg,"invalid param.");
	}	
    out = Create_Json_String(&len, 1,
		                        V_OBJ, "state", 2,
                                V_INT, "code",  code,
                                V_STR, "msg",   "sucess");
	websWriteResp(wp, len, out);
	safe_free(out);
	return ;
}

void formDefineNTP(void)
{
	websFormDefine(T("get_time"),       FormGetNtp);	
	websFormDefine(T("set_time"),       FormSetNtp);
    websFormDefine(T("sync_time"),      FormSyncTime);
}
