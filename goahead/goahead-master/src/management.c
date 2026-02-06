#include "wsIntrn.h"
#include "webs.h"
#include "websSSL.h"
#include "management.h"

extern long g_access_time;
extern bool g_login;

static void FormLogin(webs_t wp, char_t *path, char_t *query)
{
	int len = 0;
	int code = CODE_ERROR;	
	char *out = NULL;
    char lte[BUF_8] = {0};
    char wifi5g[BUF_8] = {0};
	char req_username[BUF_128] = {0};
	char req_password[BUF_128] = {0};
	char sys_password[BUF_128] = {0};

	if (0 != get_option_value("system", "loginset", "http_pass", sys_password, sizeof(sys_password)))
	{
		LOG(DLOG_ERR, "get_option_value failed!\n");
		goto exit;
	}
	
	if (0 != Prase_Json_String(query, 2,
                                    V_STR, "username", req_username,
                                    V_STR, "password", req_password))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	
	if (0 != safe_strcmp(req_username, "Admin"))
	{
		code = CODE_LGUSR_ERROR;
		g_login = false;
		g_access_time = 0;
	}else if (0 != safe_strcmp(req_password, sys_password)){
	    code = CODE_LGPWD_ERROR;
		g_login = false;
		g_access_time = 0;
	}else{
		code = CODE_OK;
		g_login = true;
		g_access_time = get_system_uptime();
	}
	char value[BUF_64] = {0};
    uci_get_value("system.product.modelname", value);
exit:
    out = Create_Json_String(&len, 2,
		                        V_OBJ, "state",         2,
                                V_INT, "code",          code,
                                V_STR, "msg",           code == CODE_OK ? "ok" : "username or password error",
                                V_OBJ, "data",          2,
                                V_IMS, "activetime",    LOGIN_TIMEOUT,
                                V_STR, "modelname",     value);
	websWriteResp(wp, len, out);
	safe_free(out);	
	return;
}

void FormLogout(webs_t wp, char_t *path, char_t *query)
{
	int len = 0;
	char *out = NULL;

	g_login = false;
    out = Create_Json_String(&len, 1,
		                        V_OBJ, "state", 2,
                                V_INT, "code",  CODE_OK,
                                V_STR, "msg",   "login out");

	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}

static void FormSetUser(webs_t wp, char_t *path, char_t *query)
{
	int len = 0;
	int code = CODE_ERROR;	
	char *out = NULL;
	char sys_username[BUF_128] = {0};
	char sys_password[BUF_128] = {0};
	char old_password[BUF_128] = {0};
	char new_password[BUF_128] = {0};
	
	if (0 != get_option_value("system", "loginset", "http_pass", sys_password, sizeof(sys_password)))
	{
		LOG(DLOG_ERR, "get_option_value failed!\n");
		goto exit;
	}	
	if (0 != Prase_Json_String(query, 3,
		                            V_STR, "username",  sys_username,
                                    V_STR, "oldpasswd", old_password,
                                    V_STR, "password",  new_password))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	if((0 == safe_strcmp(sys_username, "Admin")) && \
	   (0 == safe_strcmp(sys_password, old_password)) && \
	   (str_not_null(new_password)))
	{
        if(0 != set_option_value("system", "loginset", "http_pass", new_password))
        {
            LOG(DLOG_ERR, "set_option_value failed!");
            goto exit;
        }
        code = CODE_OK;
	}else{
		code = CODE_SETPWD_ERROR;
	}
		
exit:	
    out = Create_Json_String(&len, 1,
	                        V_OBJ, "state", 2,
                            V_INT, "code",  code,
                            V_STR, "msg",   code == CODE_OK ? "ok" : "set password failed");

	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}


void formDefineLogin(void)
{
	websFormDefine(T("login"),          FormLogin);
	websFormDefine(T("logout"),         FormLogout);
	websFormDefine(T("set_user"),       FormSetUser);
}


