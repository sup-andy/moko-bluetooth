#include <stdio.h>
#include "webs.h"
#include <string.h>
#include "ntp.h"
#include <osapi.h>

#define WEB_DIR_DAFAULT "/etc_ro/web"
#define D_DOWNLOAD  "/download"
#define F_SYSLOG    D_DOWNLOAD"/syslog"
#define F_CONFIG    D_DOWNLOAD"/backup-config.tar.gz"

static void FormSysReset(webs_t wp, char_t *path, char_t *query)
{
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;

	safe_system("firstboot -y", 1);
    out = Create_Json_String(&len, 1,
                        V_OBJ, "state", 2,
                        V_INT, "code",  CODE_OK,
                        V_STR, "msg",   "success");	 
	websWriteResp(wp, len, out);
	safe_free(out);
	
	safe_system("sleep 3;reboot", 1);
	return;
}

static void FormSysReboot(webs_t wp, char_t *path, char_t *query)
{
	int len = 0;
	int code = CODE_ERROR;
	char *out = NULL;
	
    out = Create_Json_String(&len, 1,
                        V_OBJ, "state", 2,
                        V_INT, "code",  CODE_OK,
                        V_STR, "msg",   "success");	 
	websWriteResp(wp, len, out);
	safe_free(out);
	sleep(1);
	safe_system("killall -SIGUSR1 bleserve && reboot", 1);	
	return;	
}

static void FormGetLed(webs_t wp, char_t *path, char_t *query)
{
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	led_t   led = {0};
	
	if (0 != (ret = get_led(&led))) {
        LOG(DLOG_ERR, "get_led failed!\n");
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
//                        V_INT, "sd",  	    led.sd,
		                V_INT, "ble",  	    led.ble,
		                V_INT, "wifi",      led.wifi,
		                V_INT, "lte",  	    led.lte,
                        V_INT, "sys",  	    led.sys);

	websWriteResp(wp, len, out);
	safe_free(out);
	return ;
}

static void FormSetLed(webs_t wp, char_t *path, char_t *query)
{
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	led_t   led={0};
	
	if (0 != Prase_Json_String(query, 4,
//                        V_INT, "sd",  	    &led.sd,
		                V_INT, "ble",  	    &led.ble,
		                V_INT, "wifi",      &led.wifi,
		                V_INT, "lte",  	    &led.lte,
                        V_INT, "sys",  	    &led.sys))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	if (0 != (ret = set_led(&led))) {
        LOG(DLOG_ERR, "set_led failed!\n");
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

static void FormGetBack(webs_t wp, char_t *path, char_t *query)
{
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	char   back_enable[BUF_8]={0};
	
    uci_get_value("system.@system[0].backconf_enable", back_enable);


exit:	
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",     2,
                        V_INT, "code",      code,
                        V_STR, "msg",       "success",
                        V_OBJ, "data",      1,
		                V_SMI, "enable",  	    back_enable);

	websWriteResp(wp, len, out);
	safe_free(out);
	return ;
}

static void FormSetBack(webs_t wp, char_t *path, char_t *query)
{
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	char   back_enable[BUF_8]={0};
	
	if (0 != Prase_Json_String(query, 1,
		                V_IMS, "enable",  	    back_enable))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
    uci_set_value("system.@system[0].backconf_enable", back_enable, false);
    uci_commit_config("system");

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

static void FormGetReboot(webs_t wp, char_t *path, char_t *query)
{
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	reboot_t rbt= {0};
	
	if (0 != (ret = get_reboot(&rbt))) {
        LOG(DLOG_ERR, "get_reboot failed!\n");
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
                        V_OBJ, "data",      5,
                        V_INT, "auto",      rbt.autoreboot,
                        V_STR, "timedwm",   rbt.schedule,
                        V_INT, "setmonth",  rbt.month,
                        V_INT, "setweek",   rbt.week,
                        V_STR, "time",      rbt.time);
	
	websWriteResp(wp, len, out);
	safe_free(out);
	return ;
}

static void FormSetReboot(webs_t wp, char_t *path, char_t *query)
{
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	reboot_t rbt= {0};
	
	if (0 != Prase_Json_String(query, 5,
                                    V_INT, "auto",  	&rbt.autoreboot,
                        			V_STR, "timedwm",   rbt.schedule,
                       	 			V_INT, "setmonth",  &rbt.month,
                        			V_INT, "setweek",   &rbt.week,
                        			V_STR, "time",      rbt.time))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	if (0 != (ret = set_reboot(&rbt))) {
        LOG(DLOG_ERR, "set_reboot failed!\n");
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

static void FormGetSyslog(webs_t wp,char_t *path,char_t *query)
{
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char cmd[BUF_128] = {0};
    char file[BUF_128] = {0};
	
	if (access(WEB_DIR_DAFAULT D_DOWNLOAD, 0) != 0)
	    mkdir(WEB_DIR_DAFAULT D_DOWNLOAD, S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);
	if (access(WEB_DIR_DAFAULT F_SYSLOG, 0) != 0)
	    symlink(CONFIG_SYSLOG_PATH, WEB_DIR_DAFAULT F_SYSLOG);
	
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state", 2,
                        V_INT, "code",  CODE_OK,
                        V_STR, "msg",   "success",
                        V_OBJ, "data",  1,
                        V_STR, "url",   F_SYSLOG);
	
	websWriteResp(wp, len, out);
	safe_free(out);
	return;	
}

static void FormShowSyslog(webs_t wp,char_t *path,char_t *query)
{
	int ret = 0;
	int len = 0;
	time_t tm = time(NULL);
	int logall = 0;
	int code = CODE_OK;
	char *out = NULL;
	char date[BUF_32] = {0};
	char resp_msg[64] = "ok";
	char *showsyslog = NULL;

	if(0 == access(CONFIG_BLELOG_PATH, F_OK))
		logall = 1;
	showsyslog = mallocz(64 * 1024);
	if (0 > (ret = get_syslog(CONFIG_SYSLOG_PATH, showsyslog, 64 *1024))) {
		LOG(DLOG_ERR, "get_syslog failed!\n");
		goto exit;
	}

exit:
	if(ret < 0) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg, "invalid param");
	} else {
		code = CODE_OK;
	}
	sprintf(date, "%.24s", ctime(&tm));
	out = Create_Json_String(&len, 2,
					V_OBJ, "state", 		2,
					V_INT, "code",			code,
					V_STR, "msg",			resp_msg,
					V_OBJ, "data",			3,
					V_STR, "localtime",		date,
					V_STR, "loglevel",		logall ? "all" : "err",
					V_STR, "showlog",		showsyslog);
	websWriteResp(wp, len, out);
	safe_free(out);
	safe_free(showsyslog);
	return;
}

static void FormSetSyslogLevel(webs_t wp, char_t *path, char_t *query)
{
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	char 	loglevel[BUF_64] = {0};
	
	if (0 != Prase_Json_String(query, 1,
                                    V_STR, "loglevel",  loglevel))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	if(0 == safe_strcasecmp(loglevel, "all"))
    {   
		w_file(CONFIG_BLELOG_PATH, "w", "all /var/log/syslog");
        w_file(CONFIG_BLE2LOG_PATH, "w", "all /var/log/syslog");
    }
	else
    {   
		remove(CONFIG_BLELOG_PATH);
        remove(CONFIG_BLE2LOG_PATH);
    }
exit:		
    out = Create_Json_String(&len, 1,
		                        V_OBJ, "state", 2,
                                V_INT, "code",  code,
                                V_STR, "msg",   "sucess");
	websWriteResp(wp, len, out);
	safe_free(out);
	return ;
}

static void FormResetSyslog(webs_t wp,char_t *path,char_t *query)
{
	int ret = 0;
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";

	//remove(CONFIG_SYSLOG_PATH);
	w_file(CONFIG_SYSLOG_PATH, "w", "");
	out = Create_Json_String(&len, 1,
					V_OBJ, "state", 		2,
					V_INT, "code",			code,
					V_STR, "msg",			resp_msg);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}


static void FormGetConfig(webs_t wp,char_t *path,char_t *query)
{
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char date[BUF_32] = {0};
	char cmd[BUF_128] = {0};
	char file_url[BUF_64] = {0};	
	char file_name[BUF_128] = {0};

	if (access(WEB_DIR_DAFAULT D_DOWNLOAD, 0) != 0)
	    mkdir(WEB_DIR_DAFAULT D_DOWNLOAD, S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);

	unlink(CONFIG_UPLOAD_PATH);
    safe_system("/sbin/sysupgrade -b "CONFIG_UPLOAD_PATH, 1);
	if (access(WEB_DIR_DAFAULT F_CONFIG, 0) != 0)	
	    symlink(CONFIG_UPLOAD_PATH, WEB_DIR_DAFAULT F_CONFIG);

    out = Create_Json_String(&len, 2,
                        V_OBJ, "state", 2,
                        V_INT, "code",  CODE_OK,
                        V_STR, "msg",   "success",
                        V_OBJ, "data",  1,
                        V_STR, "url", F_CONFIG);
	
	websWriteResp(wp, len, out);
	safe_free(out);
	return;	
}


static void FormGetSystem(webs_t wp, char_t *path, char_t *query)
{
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	ntpinfo_t ntp = {0};
	reboot_t rbt= {0};
	led_t    led = {0};
	char     enable[BUF_8] = {0};

	if (0 != (ret = get_ntp(&ntp))) {
        LOG(DLOG_ERR, "get_ntp failed!\n");
        goto exit;
    }
	
	if (0 != (ret = get_reboot(&rbt))) {
        LOG(DLOG_ERR, "get_reboot failed!\n");
        goto exit;
    }

	if (0 != (ret = get_led(&led))) {
        LOG(DLOG_ERR, "get_reboot failed!\n");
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
                        V_OBJ, "data",      3,
                        V_OBJ, "reboot",    5,
                        V_INT, "auto",      rbt.autoreboot,
                        V_STR, "timedwm",   rbt.schedule,
                        V_INT, "setmonth",  rbt.month,
                        V_INT, "setweek",   rbt.week,
                        V_STR, "time",      rbt.time, 
                        V_OBJ, "time",      4,
                        V_STR, "localtime", ntp.date,
                        V_STR, "timezone",  ntp.zonename,
                        V_INT, "ntpenable", ntp.enable,
                        V_LSTR,"ntpserver", ntp.server, " ",
                        V_OBJ, "led",    	4,
//                        V_INT, "sd",  	    led.sd,
		                V_INT, "ble",  	    led.ble,
		                V_INT, "wifi",  	led.wifi,
		                V_INT, "lte",  	    led.lte,
                        V_INT, "sys",  	    led.sys);
	
	websWriteResp(wp, len, out);
	safe_free(out);
	return ;
}


static void FormEcho(webs_t wp, char_t *path, char_t *query)
{
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	reboot_t rbt= {0};

	LOG(DLOG_DEBUG, "query=%s", query);
    out = Create_Json_String(&len, 1,
		                        V_OBJ, "state", 2,
                                V_INT, "code",  code,
                                V_STR, "msg",   "sucess");
	websWriteResp(wp, len, out);
	safe_free(out);
	return ;
}


void FormSetUCI(webs_t wp, char_t *path, char_t *query)
{	
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
	char    shell[BUF_512] = {0};
	char 	cust_uci[MAX_UCI][BUF_256] = {0};


	if(!get_custom_enable())
		Err_Goto(ret, -1, exit);
	
	if (0 != (ret = Prase_Json_String(query, 2,
        	                    V_STR, "shell",         shell,
        	                    V_LARY,"uci_set", 		MAX_UCI,
                                V_STR, ARRAY_SIZE(cust_uci[0]),        cust_uci)))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }

	{
		int i = 0;
		char *key = NULL;
		char *value = NULL;
		for(i = 0; (i < MAX_UCI) && str_not_null(cust_uci[i]); i++)
		{
			value = strchr(cust_uci[i], '=');
			if(value == NULL) continue;
			key = cust_uci[i];
			*(value++) = '\0';
			uci_set_value(key, value, true);
		}
		if(str_not_null(shell))
			safe_system(shell, 1);
	}

exit:	
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg, "invalid param.");
	}
    out = Create_Json_String(&len, 1,
	                        V_OBJ, "state", 2,
                            V_INT, "code",  code,
                            V_STR, "msg",   resp_msg);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;	
}

static void FormGetUCI(webs_t wp, char_t *path, char_t *query)
{
	int arr = 0;
	int ret = 0;
	int i, len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";
    char *key = NULL;
	char *uci[MAX_UCI] = {0};
	char cust_uci[MAX_UCI][BUF_256] = {0};
	
	if(!get_custom_enable() || str_yes_null(query))
		Err_Goto(ret, -1, exit);
	
	key = strtok(query, "&");
	while(key)
	{
		if(key)
		{ 
			safe_strcpy(cust_uci[arr], key);
			uci[arr] = cust_uci[arr];
			arr++;
		}
		if(arr == MAX_UCI) break; 
		key = strtok(NULL, "&");
	}

	
	{
		int i = 0;
		char value[BUF_256] = {0};
		for(i = 0; (i < MAX_UCI) && str_not_null(cust_uci[i]); i++)
		{
			uci_get_value(cust_uci[i], value);
			strcat(cust_uci[i], "=");
			strcat(cust_uci[i], value);
		}
	}

exit:	
	if (0 != ret) {
		code = CODE_ERROR;
		safe_strcpy(resp_msg, "invalid param.");
	}
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",         2,
                        V_INT, "code",          code,
                        V_STR, "msg",           resp_msg,
                        V_OBJ, "data",          1,
	                    V_LARY,"uci_get",   	arr,
                        V_STR, NULL,       		uci);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}

static void FormDisGUI(webs_t wp, char_t *path, char_t *query)
{
	int len = 0;
	int code = CODE_ERROR;
	char *out = NULL;
	
	enable_gui(false);

    out = Create_Json_String(&len, 1,
                        V_OBJ, "state", 2,
                        V_INT, "code",  CODE_OK,
                        V_STR, "msg",   "success");	 
	websWriteResp(wp, len, out);
	safe_free(out);	
	restart_gui();
	return;	
}
static void FormGetDiagnosis(webs_t wp, char_t *path, char_t *query)
{
	int ret = 0;
	int len = 0;
	int code = CODE_OK;
	char *out = NULL;
	char resp_msg[64] = "ok";
    char showdiagnosis[2048] = {0};
	
	if (0 > (ret = get_diagnosis(showdiagnosis, sizeof(showdiagnosis)))) {
        LOG(DLOG_ERR, "get_ping failed!\n");
        goto exit;
    }
	
exit:
	if(0 > ret) {
		code = CODE_ERROR;
	    safe_strcpy(resp_msg, "invalid param");
	} else if(0 < ret) {    
	    code = CODE_OK;
	} else {
	    code = CODE_FIN;
	}
    out = Create_Json_String(&len, 2,
                        V_OBJ, "state",         2,
                        V_INT, "code",          code,
                        V_STR, "msg",           resp_msg,
                        V_OBJ, "data",          1,
                        V_STR, "showdiagnosis",      showdiagnosis);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;
}

static void FormSetDiagnosis(webs_t wp, char_t *path, char_t *query)
{	
	int     len = 0;
	int     ret = 0;	
	int     code = CODE_OK;	
	char  	resp_msg[64] = "ok";
	char    *out = NULL;
    char    diagnosistype[16] = {0};
    int     ping_num = 0;
    int     ping_interval = 0;
	char    hostip[128] = {0};

    char    cmd[BUF_256] = {0};
	if (0 != (ret = Prase_Json_String(query, 4,
                                        V_STR, "diagnosis_type",       diagnosistype,
                                        V_INT, "ping_num",             &ping_num,
                                        V_INT, "ping_interval",        &ping_interval,
                                        V_STR, "hostIp",               hostip)))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }
	if(0 == safe_strcasecmp(diagnosistype,"nslookup"))
	{
        snprintf(cmd, sizeof(cmd) - 1, "nslookup %s > %s 2>&1 &", hostip, F_SHOWDIAGNOSIS);
    }
	else if(0 == safe_strcasecmp(diagnosistype,"ping"))
    {
        snprintf(cmd, sizeof(cmd), "ping");
        
        if (ping_num > 0) {
            snprintf(cmd + strlen(cmd), sizeof(cmd) - strlen(cmd), " -c %d", ping_num);
        }
        else{
            snprintf(cmd + strlen(cmd), sizeof(cmd) - strlen(cmd), " -c %d", 4);
        }
            
        
        if (ping_interval > 0) {
            snprintf(cmd + strlen(cmd), sizeof(cmd) - strlen(cmd), " -i %d", ping_interval);
        }
        snprintf(cmd + strlen(cmd), sizeof(cmd) - strlen(cmd), " %s > %s 2>&1 &", hostip, F_SHOWDIAGNOSIS);
    }
    else if(0 == safe_strcasecmp(diagnosistype,"traceroute"))
    {
        snprintf(cmd, sizeof(cmd) - 1, "traceroute %s > %s 2>&1 &", hostip, F_SHOWDIAGNOSIS);
    }
    else
    {
        ret = 0;
        LOG(DLOG_ERR, "invalid diagnosistype=%s!\n", diagnosistype);
        goto exit;
    }
        
    if (0 != (ret = set_diagnosis(cmd))) {
        LOG(DLOG_ERR, "set_ping failed!\n");
        goto exit;
    }
exit:
	if(0 != ret)
	{
		code = CODE_ERROR;
        LOG(DLOG_ERR, "invalid param!\n");
	    safe_strcpy(resp_msg, "invalid param");
	}	
    out = Create_Json_String(&len, 1,
	                        V_OBJ, "state", 2,
                            V_INT, "code",  code,
                            V_STR, "msg",   resp_msg);
	websWriteResp(wp, len, out);
	safe_free(out);
	return;	
}


void formDefineSystem(void)
{
	websFormDefine(T("get_system"),     FormGetSystem);	
	websFormDefine(T("sys_reset"),      FormSysReset);
	websFormDefine(T("sys_reboot"),     FormSysReboot);
	websFormDefine(T("get_led"),        FormGetLed);	
	websFormDefine(T("set_led"),        FormSetLed);
    websFormDefine(T("get_back"),       FormGetBack);	
	websFormDefine(T("set_back"),       FormSetBack);	
	websFormDefine(T("get_reboot"),     FormGetReboot);	
	websFormDefine(T("set_reboot"),     FormSetReboot);
	websFormDefine(T("get_syslog"),     FormGetSyslog);
	websFormDefine(T("show_syslog"),    FormShowSyslog);
	websFormDefine(T("set_sysloglevel"),FormSetSyslogLevel);
	websFormDefine(T("reset_syslog"),   FormResetSyslog);
	websFormDefine(T("get_sysconf"),    FormGetConfig);	
	websFormDefine(T("set_uci"),     	FormSetUCI);
	websFormDefine(T("get_uci"),     	FormGetUCI);
	websFormDefine(T("disable_gui"),    FormDisGUI);
    websFormDefine(T("get_diagnosis"),  FormGetDiagnosis);
	websFormDefine(T("set_diagnosis"),  FormSetDiagnosis);
}
