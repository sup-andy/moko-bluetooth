/*
 * cgi.c -- CGI processing (for the GoAhead Web server
 *
 * Copyright (c) GoAhead Software Inc., 1995-2000. All Rights Reserved.
 *
 * See the file "license.txt" for usage and redistribution license requirements
 *
 * $Id: //WIFI_SOC/release/SDK_4_1_0_0/source/user/goahead/src/cgi.c#1 $
 */

/********************************** Description *******************************/
/*
 *	This module implements the /cgi-bin handler. CGI processing differs from
 *	goforms processing in that each CGI request is executed as a separate 
 *	process, rather than within the webserver process. For each CGI request the
 *	environment of the new process must be set to include all the CGI variables
 *	and its standard input and output must be directed to the socket.  This
 *	is done using temporary files.
 */

/*********************************** Includes *********************************/
#include	"wsIntrn.h"
#include	<sys/types.h>
#include	<sys/wait.h>
#include	"uemf.h"
#include 	"webs.h"
#include    <osapi.h>


#define RFC_ERROR "RFC1867 ...."
#define doSystem(fmt ...)	do \
{	\
	char cmd[128] = {0};	\
	snprintf(cmd, sizeof(cmd)-1, fmt);	\
	system(cmd);	\
}while(0)

/************************************ Locals **********************************/
typedef struct {				/* Struct for CGI tasks which have completed */
	webs_t	wp;					/* pointer to session websRec */
	char_t	*stdIn;				/* file desc. for task's temp input fd */
	char_t	*stdOut;			/* file desc. for task's temp output fd */
	char_t	*cgiPath;			/* path to executable process file */
	char_t	**argp;				/* pointer to buf containing argv tokens */
	char_t	**envp;				/* pointer to array of environment strings */
	int		handle;				/* process handle of the task */
	long	fplacemark;			/* seek location for CGI output file */
} cgiRec;
static cgiRec	**cgiList;		/* hAlloc chain list of wp's to be closed */
static int		cgiMax;			/* Size of hAlloc list */

typedef struct{
    	char *name;
    	char *fname;
    	char *value;
}multidata_t;
/************************************* Code ***********************************/
void *memmem(const void *buf, size_t buf_len, const void *byte_line, size_t byte_line_len)
{
    unsigned char *bl = (unsigned char *)byte_line;
    unsigned char *bf = (unsigned char *)buf;
    unsigned char *p  = bf;

    while (byte_line_len <= (buf_len - (p - bf))){
        unsigned int b = *bl & 0xff;
        if ((p = (unsigned char *) memchr(p, b, buf_len - (p - bf))) != NULL){
            if ( (memcmp(p, byte_line, byte_line_len)) == 0)
                return p;
            else
                p++;
        }else{
            break;
        }
    }
    return NULL;
}

#define MEM_SIZE	1024
#define MEM_HALT	512
int findStrInFile(char *filename, int offset, unsigned char *str, int str_len)
{
	int pos = 0, rc;
	FILE *fp;
	unsigned char mem[MEM_SIZE];

	if(str_len > MEM_HALT)
		return -1;
	if(offset <0)
		return -1;

	fp = fopen(filename, "rb");
	if(!fp)
		return -1;

	rewind(fp);
	fseek(fp, offset + pos, SEEK_SET);
	rc = fread(mem, 1, MEM_SIZE, fp);
	while(rc){
		unsigned char *mem_offset;
		mem_offset = (unsigned char*)memmem(mem, rc, str, str_len);
		if(mem_offset){
			fclose(fp);	//found it
			return (mem_offset - mem) + pos + offset;
		}

		if(rc == MEM_SIZE){
			pos += MEM_HALT;	// 8
		}else
			break;

		rewind(fp);
		fseek(fp, offset+pos, SEEK_SET);
		rc = fread(mem, 1, MEM_SIZE, fp);
	}

	fclose(fp);
	return -1;
}

void *getMemInFile(char *filename, int offset, int len)
{
    void *result;
    FILE *fp;
    if( (fp = fopen(filename, "r")) == NULL ){
        return NULL;
    }
	fseek(fp, offset, SEEK_SET);
    result = mallocz( len + 1);
	if(!result)
	{
		fclose(fp);
		return NULL;
	}
    if( fread(result, 1, len, fp) != len){
		fclose(fp);
        free(result);
        return NULL;
    }
	fclose(fp);
    return result;
}

int parse_multidata(char *filename, char *dir, int begin, multidata_t *data)
{
	int item = 0;
    int end = 0;
	int _content = 0;
	int content_ = 0;	
	int boundlen = 0;
    FILE *fp = NULL;
	char * ct = NULL;	
	char *line = NULL;
	char *boundary = NULL;
	char newfile[BUF_128] = {0};	
	char *s = NULL, *token = NULL;
	char *name = NULL, *fname = NULL;

	//------WebKitFormBoundaryA7PF8InJgG6tDpTd
    if((end = findStrInFile(filename, begin, "\r\n", 2)) == -1){
        printf("%s %d", RFC_ERROR, 1);
        Err_Goto(begin, -1, exit);
    }
    boundlen = end - begin;
    boundary = getMemInFile(filename, begin, boundlen);

    // Content-Disposition: form-data; name="fForCToPToS"; filename="hosts"
    begin = end + 2;
    if((end = findStrInFile(filename, begin, "\r\n", 2)) == -1){
        printf("%s %d", RFC_ERROR, 2);
        Err_Goto(begin, -1, exit);
    }
	
    line = getMemInFile(filename, begin, end - begin);
	s = line;
	for(item = 0, token = strsep(&s, ";"); token != NULL; item++, token = strsep(&s, ";")){
		switch(item){
    		case 0:
			    if(strncasecmp(token, "content-disposition: form-data", strlen("content-disposition: form-data"))){
                    printf("%s %d", RFC_ERROR, 3);
                    Err_Goto(begin, -1, exit);
                }
				break;
			case 1:
				if(!(name = strchr(token, '='))  ){
                    printf("We dont find name.\n");
                    Err_Goto(begin, -1, exit);
                }
				data->name = strdup(++name);
				delete_subchar(data->name, '\"');
				break;
			case 2:
				if(!(fname = strchr(token, '='))  ){
                    printf("We dont find filename.\n");
                    Err_Goto(begin, -1, exit);
                }
				data->fname = strdup(++fname);
				delete_subchar(data->fname, '\"');
				break;
		}
	}

	//skip NULL or Content-Type: application/octet-stream
    begin = end;
    if((end = findStrInFile(filename, begin, "\r\n\r\n", 4)) == -1){
        printf("%s %d", RFC_ERROR, 3);
        Err_Goto(begin, -1, exit);
    }

	//Content
    _content = end + 4;
    if( (content_ = findStrInFile(filename, _content, boundary, boundlen)) == -1){
        printf("%s %d", RFC_ERROR, 7);
        Err_Goto(begin, -1, exit);
    }

	content_ -= 2;

    if(data->fname != NULL) {
		if(dir != NULL)
			safe_strcpy(newfile, dir);
		strcat(newfile, data->name);
		fp = fopen(newfile, "w");
    	if (NULL == fp)
    	{
			printf("could not wopen(%s)", data->name);
			Err_Goto(begin, -1, exit);
    	}
        ct = getMemInFile(filename, _content, content_-_content);
		fwrite(ct, 1, content_-_content, fp);	
    }else {
        data->value = getMemInFile(filename, _content, content_-_content);
    }	
	content_ += 2;
	begin = content_;
exit:	
	if(begin < 0)
        remove(filename);	
	safe_free(ct);
	safe_free(line);
	safe_free(boundary);
	safe_fclose(fp);	
	return begin;
}

int remove_file_header (char *filename,char *out_file,char *orig_filename)
{
    int file_begin, file_end;
    int line_begin, line_end;
    char err_msg[64]={0};
    char *boundary; int boundary_len;
	char buff[16]={0};
	char * new_buf = NULL;
	FILE * new_fp = NULL;
	FILE *f;
      line_begin = 0;
      if((line_end = findStrInFile(filename, line_begin, "\r\n", 2)) == -1){
          printf("%s %d", RFC_ERROR, 1);
          return -1;
      }
      boundary_len = line_end - line_begin;
      boundary = getMemInFile(filename, line_begin, boundary_len);
      // sth like this..
      // Content-Disposition: form-data; name="filename"; filename="\\192.168.3.171\tftpboot\a.out"
      //
      char *line, *semicolon, *user_filename;
      line_begin = line_end + 2;
      if((line_end = findStrInFile(filename, line_begin, "\r\n", 2)) == -1){
          printf("%s %d", RFC_ERROR, 2);
          return -1;
      }
      line = getMemInFile(filename, line_begin, line_end - line_begin);
      if(strncasecmp(line, "content-disposition: form-data;", strlen("content-disposition: form-data;"))){
          printf("%s %d", RFC_ERROR, 3);
          return -1;
      }
      semicolon = line + strlen("content-disposition: form-data;") + 1;
      if(! (semicolon = strchr(semicolon, ';'))  ){
          printf("We dont support multi-field upload.\n");
          return -1;
      }
      user_filename = semicolon + 2;
      if( strncasecmp(user_filename, "filename=", strlen("filename="))  ){
          printf("%s %d", RFC_ERROR, 4);
          return -1;
      }
      user_filename += strlen("filename=");
	  int i;
	  
	  memcpy(orig_filename,user_filename + 1,strlen(user_filename) - 1);
	  for (i = 0;i < strlen(orig_filename);i++) {
			if (orig_filename[i] == 0x22)
				orig_filename[i] = 0x0;
	  }

      //until now we dont care about what the true filename is.
      free(line);

	line_begin = line_end;
	if((line_end = findStrInFile(filename, line_begin, "\r\n\r\n", 4)) == -1){
		snprintf(err_msg, sizeof(err_msg)-1, "%s %d", RFC_ERROR, 5);
		return -1;
	}
	file_begin = line_end + 4;

	if( (file_end = findStrInFile(filename, file_begin, boundary, boundary_len)) == -1){
		snprintf(err_msg, sizeof(err_msg)-1, "%s %d", RFC_ERROR, 7);
          return -1;
	}
	if(boundary != NULL)
	{
		free(boundary);
	}
      file_end -= 2;

	f = fopen(filename, "r");
	if (!f)
		return -1;
	new_fp = fopen(out_file,"w");
	if (!new_fp)
	{	
		fclose(f);
		return -1;
	}
	if (NULL != f){
      	new_buf = getMemInFile(filename, file_begin,file_end-file_begin);
		fclose(f);
		//remove(filename);
		fwrite(new_buf, 1, file_end-file_begin, new_fp);
		fclose(new_fp);
		free(new_buf);
	}
	else {
		fclose(new_fp);
	}
}

void get_file_type(char *filename,char *type) {
	int len = strlen(filename);
	char *p = filename + len -1;
	while(p != filename) {
		if (*p == '.') 
			strcpy(type,p+1);
		p--;
	}
}

int back_config(webs_t wp)
{	
	int len = 0;
	char msg[64] = "invalid config.";
	char *out = NULL;
	int code = CODE_ERROR;
	char cmd_buf[64] = {0};
	char line_buf[128] = {0};
	FILE *fp = NULL;
	char orig_filename[128] = {0};
	char ip[32] = {0};
	int restart  = 0;
	
	remove_file_header(wp->cgiStdin, CONFIG_UPLOAD_PATH, orig_filename);
	sprintf(cmd_buf, "sysupgrade -r "CONFIG_UPLOAD_PATH);
	
	if (!is_valid_config(CONFIG_UPLOAD_PATH)) {
		if (!do_system(cmd_buf,1)) {
			code = CODE_OK;
			memset(msg, 0, sizeof(msg));
			strcpy(msg, "OK! Restoring Settings...");
			restart = 1;
		}
	}
	uci_get_value("network.lan.ipaddr", ip);
	
    out = Create_Json_String(&len, 2,
		                        V_OBJ, "state", 2,
                                V_INT, "code",  code,
                                V_STR, "msg",   msg,
                                V_OBJ, "data", 1,
                                V_STR, "ip",    ip);

	websWriteResp(wp, len, out);
	safe_free(out);	
	if (restart == 1)	{
		sleep(1);
		do_system("reboot", 1);
	}	
			
	return 0;
}



int cgi_set_service(webs_t wp)
{	
	int i, len = 0;
	int begin = 0;
	char msg[64] = "invalid config.";
	char *out = NULL;
	char *sca = NULL;	
	char *ca = NULL;
	char *key = NULL;
	char *cert = NULL;
    char *sca_https = NULL;
	char *query = NULL;	
	int code = CODE_ERROR;
	multidata_t data[5] = {0};

	for(i = 0; (begin >= 0) && (i < ARRAY_SIZE(data)); i++)
	{
		begin = parse_multidata(wp->cgiStdin, RESOURCE_DIR, begin, &data[i]);
		if(0 == safe_strcmp(data[i].name, "data"))
			query = data[i].value;
		if(0 == safe_strcmp(data[i].name, NAME_SCA))
		    sca = data[i].fname;		
		if(0 == safe_strcmp(data[i].name, NAME_CA))
		    ca = data[i].fname;
        if(0 == safe_strcmp(data[i].name, NAME_CERT))
		    cert = data[i].fname;
		if(0 == safe_strcmp(data[i].name, NAME_KEY))
	        key = data[i].fname;
        if(0 == safe_strcmp(data[i].name, NAME_SCA_HTTPS))
		    sca_https = data[i].fname;		
	    printf("[%d] name=[%s],fname=[%s],value=[%s].\n", i, data[i].name, data[i].fname,  data[i].value);
	}
	
	FormSetService(wp, NULL, query, sca, ca, cert, key,sca_https);
	remove(wp->cgiStdin);	
	for(i = 0; i < ARRAY_SIZE(data); i++)
	{
		safe_free(data[i].name);
		safe_free(data[i].fname);
		safe_free(data[i].value);
	}	
	
	return 0;
}

int cgi_set_wan(webs_t wp)
{	
	int i, len = 0;
	int begin = 0;
	char msg[64] = "invalid config.";
	char *out = NULL;
	int code = CODE_ERROR;
	char *query=NULL;
	multidata_t data[FCRT_WIFI_MAX+1] = {0};

	for(i = 0; (begin >= 0) && (i < ARRAY_SIZE(data)); i++)
	{
		begin = parse_multidata(wp->cgiStdin, RESOURCE_DIR_WIFI, begin, &data[i]);
		if(0 == safe_strcmp(data[i].name, "data"))
			query = data[i].value;
	    printf("[%d] name=[%s],fname=[%s],value=[%s].\n", i, data[i].name, data[i].fname,  data[i].value);
	}
	
	FormSetWan(wp, NULL, query);
	remove(wp->cgiStdin);	
	for(i = 0; i < ARRAY_SIZE(data); i++)
	{
		safe_free(data[i].name);
		safe_free(data[i].fname);
		safe_free(data[i].value);
	}	
	
	return 0;
}

int cgi_upload_vpnconf(webs_t wp)
{	
	int i, len = 0;
	int begin = 0;
	char msg[64] = "invalid config.";
	char *out = NULL;
	char *conf_file = NULL;	
	char *query = NULL;	
	int code = CODE_ERROR;
	multidata_t data[1] = {0};

	for(i = 0; (begin >= 0) && (i < ARRAY_SIZE(data)); i++)
	{
		begin = parse_multidata(wp->cgiStdin, OPENVPN_DIR, begin, &data[i]);
		if(0 == safe_strcmp(data[i].name, OPENVPN_CONF_FILE))
		    conf_file = data[i].fname;		
	    printf("[%d] name=[%s],fname=[%s],value=[%s].\n", i, data[i].name, data[i].fname,  data[i].value);
	}
	
	FormUploadOpenvpnConf(wp, NULL, query, conf_file);
	remove(wp->cgiStdin);	
	for(i = 0; i < ARRAY_SIZE(data); i++)
	{
		safe_free(data[i].name);
		safe_free(data[i].fname);
		safe_free(data[i].value);
	}	
	
	return 0;
}

int handle_upgrade(webs_t wp) 
{
	int i, len = 0;
	int begin = 0;
	int code = CODE_ERROR;	
	char msg[64] = {0};
	char *out = NULL;
	char cmd_buf[BUF_256] = {0};
	char line_buf[128] = {0};
	char *firmware = NULL;
	int save_cfg = 0;
	char upgrademode[BUF_64] = {0};
	char filename[BUF_256] = {0};
	char url[BUF_256] = {0};
	FILE *fp = NULL;
	int ret = 0;
	char *query;
    multidata_t data[2] = {0};	
	int cmd_res = 0;
	
	LOG(DLOG_NOTICE, "handle upgrade....");

	for(i = 0; (begin >= 0) && (i < ARRAY_SIZE(data)); i++)
	{
		begin = parse_multidata(wp->cgiStdin, "/tmp/", begin, &data[i]);
		if(0 == safe_strcmp(data[i].name, "data"))
			query = data[i].value;
	    printf("[%d] name=[%s],fname=[%s],value=[%s].\n", i, data[i].name, data[i].fname,  data[i].value);
	}
	remove(wp->cgiStdin);
	
	if (0 != (ret = Prase_Json_String(query, 2,
                                V_INT, "savecfg",		&save_cfg,
                                V_STR, "upgrademode",	upgrademode )))
    {
        LOG(DLOG_ERR, "Prase_Json_String failed!\n");
        goto exit;
    }

	//Prepare image
	if(0 == safe_strcasecmp(upgrademode, "wifi"))
    {   
    	firmware = WEB_UPGRADE_FILE_NAME;
    	//Verify image 
    	sprintf(cmd_buf,"/sbin/sysupgrade -T %s", firmware);
    	ret = safe_system_value(cmd_buf, &cmd_res, 1);
    	if (0 == ret && cmd_res == 0) {
    		code = CODE_OK;
    		strcpy(msg, "upgrade ok");
        } else {
    		code = CODE_ERROR;
    		strcpy(msg, "invalid firmware");
	    }
    }
    else if(0 == safe_strcasecmp(upgrademode, "ble"))
    {
        safe_system("/etc/init.d/bleserve stop", 1);
        safe_system("/etc/init.d/ble2 stop", 1);
        snprintf(cmd_buf, sizeof(cmd_buf), "mv %s %s/%s", WEB_UPGRADE_FILE_NAME,HFS_PATH, BLE_FW_PATH);
        safe_system(cmd_buf, 1);
        if (1 != run_bletools("0", "upgrade")) 
        {
            LOG(DLOG_ERR, "upgrade ble1 failed");
            strcpy(msg, "upgrade ble1 failed");
            goto exit;
        }
        if (1 != run_bletools("1", "upgrade")) 
        {
            LOG(DLOG_ERR, "upgrade ble2 failed");
            strcpy(msg, "upgrade ble2 failed");
            goto exit;
        }
        code = CODE_OK;
        strcpy(msg, "upgrade ok");
    }
    else
    {
        code = CODE_ERROR;
        strcpy(msg, "invalid firmware");
    }
exit:
    out = Create_Json_String(&len, 1,
		                        V_OBJ, "state", 2,
                                V_INT, "code",  code,
                                V_STR, "msg",   msg);
	websWriteResp(wp, len, out);
	safe_free(out);

	if (code == CODE_OK) 
    {   
        if(0 == safe_strcasecmp(upgrademode, "wifi"))
    	{
    		memset(cmd_buf, 0, sizeof(cmd_buf));
    		if (save_cfg == 1)
                sprintf(cmd_buf,"/sbin/sysupgrade %s", firmware);
    		else 
                sprintf(cmd_buf, "/sbin/sysupgrade -n %s", firmware);
    		
    		safe_system_value(cmd_buf, &cmd_res, 1);
    		sleep(1); //wait reboot
    	}
        else if(0 == safe_strcasecmp(upgrademode, "ble"))
        {
            safe_system("reboot -d 1", 1);
        }
    }
	for(i = 0; i < ARRAY_SIZE(data); i++)
	{
		safe_free(data[i].name);
		safe_free(data[i].fname);
		safe_free(data[i].value);
	}	
    remove(firmware);
	return 0;
}

/*
 *	Process a form request. Returns 1 always to indicate it handled the URL
 */
int websCgiHandler(webs_t wp, char_t *urlPrefix, char_t *webDir, int arg, 
		char_t *url, char_t *path, char_t* query)
{
	cgiRec		*cgip;
	sym_t		*s;
	char_t		cgiBuf[FNAMESIZE], *stdIn, *stdOut, cwd[FNAMESIZE];
	char_t		*cp, *cgiName, *cgiPath, **argp, **envp, **ep;
	int			n, envpsize, argpsize, pHandle, cid;
	a_assert(websValid(wp));
	a_assert(url && *url);
	a_assert(path && *path == '/');
	websStats.cgiHits++;
/*
 *	Extract the form name and then build the full path name.  The form
 *	name will follow the first '/' in path.
 */
	gstrncpy(cgiBuf, path, TSZ(cgiBuf));
	if ((cgiName = gstrchr(&cgiBuf[1], '/')) == NULL) {
		websError(wp, 200, T("Missing CGI name"));
		return 1;
	}
	cgiName++;
	if ((cp = gstrchr(cgiName, '/')) != NULL) {
		*cp = '\0';
	}
	fmtAlloc(&cgiPath, FNAMESIZE, T("%s/%s/%s"), websGetDefaultDir(),
		CGI_BIN, cgiName);
//#ifndef VXWORKS
#if 0
/*
 *	See if the file exists and is executable.  If not error out.
 *	Don't do this step for VxWorks, since the module may already
 *	be part of the OS image, rather than in the file system.
 */
	{
		gstat_t		sbuf;
		if (gstat(cgiPath, &sbuf) != 0 || (sbuf.st_mode & S_IFREG) == 0) {
			websError(wp, 200, T("CGI process file does not exist"));
			bfree(B_L, cgiPath);
			return 1;
		}
#if (defined (WIN) || defined (CE))
		if (gstrstr(cgiPath, T(".exe")) == NULL &&
			gstrstr(cgiPath, T(".bat")) == NULL) {
#elif (defined (NW))
			if (gstrstr(cgiPath, T(".nlm")) == NULL) {
#else
		if (gaccess(cgiPath, X_OK) != 0) {
#endif /* WIN || CE */
			websError(wp, 200, T("CGI process file is not executable"));
			bfree(B_L, cgiPath);
			return 1;
		}
	}
#endif /* ! VXWORKS */

         
/*
 *	Get the CWD for resetting after launching the child process CGI
 */
	ggetcwd(cwd, FNAMESIZE);
/*
 *	Retrieve the directory of the child process CGI
 */
	if ((cp = gstrrchr(cgiPath, '/')) != NULL) {
		*cp = '\0';
		gchdir(cgiPath);
		*cp = '/';
	}

/*
 *	Build command line arguments.  Only used if there is no non-encoded
 *	= character.  This is indicative of a ISINDEX query.  POST separators
 *	are & and others are +.  argp will point to a balloc'd array of 
 *	pointers.  Each pointer will point to substring within the
 *	query string.  This array of string pointers is how the spawn or 
 *	exec routines expect command line arguments to be passed.  Since 
 *	we don't know ahead of time how many individual items there are in
 *	the query string, the for loop includes logic to grow the array 
 *	size via brealloc.
 */

	argpsize = 10;
	argp = balloc(B_L, argpsize * sizeof(char_t *));
	*argp = cgiPath;

	n = 1;
	if (gstrchr(query, '=') == NULL) {

		websDecodeUrl(query, query, gstrlen(query));
		for (cp = gstrtok(query, T(" ")); cp != NULL; ) {
			*(argp+n) = cp;
			n++;

			if (n >= argpsize) {
				argpsize *= 2;
				argp = brealloc(B_L, argp, argpsize * sizeof(char_t *));

			}
			cp = gstrtok(NULL, T(" "));

		}
	}
	*(argp+n) = NULL;

/*
 *	Add all CGI variables to the environment strings to be passed
 *	to the spawned CGI process.  This includes a few we don't 
 *	already have in the symbol table, plus all those that are in
 *	the cgiVars symbol table.  envp will point to a balloc'd array of 
 *	pointers.  Each pointer will point to a balloc'd string containing
 *	the keyword value pair in the form keyword=value.  Since we don't
 *	know ahead of time how many environment strings there will be the
 *	for loop includes logic to grow the array size via brealloc.
 */

	envpsize = WEBS_SYM_INIT;
	envp = balloc(B_L, envpsize * sizeof(char_t *));
	n = 0;
	fmtAlloc(envp+n, FNAMESIZE, T("%s=%s"),T("PATH_TRANSLATED"), cgiPath);
	n++;
	fmtAlloc(envp+n, FNAMESIZE, T("%s=%s/%s"),T("SCRIPT_NAME"),
		CGI_BIN, cgiName);
	n++;
	fmtAlloc(envp+n, FNAMESIZE, T("%s=%s"),T("REMOTE_USER"), wp->userName);
	n++;
	fmtAlloc(envp+n, FNAMESIZE, T("%s=%s"),T("AUTH_TYPE"), wp->authType);

	n++;
	for (s = symFirst(wp->cgiVars); s != NULL; s = symNext(wp->cgiVars)) {

		if (s->content.valid && s->content.type == string &&
			gstrcmp(s->name.value.string, T("REMOTE_HOST")) != 0 &&
			gstrcmp(s->name.value.string, T("HTTP_AUTHORIZATION")) != 0) {
			fmtAlloc(envp+n, FNAMESIZE, T("%s=%s"), s->name.value.string,
				s->content.value.string);

			n++;
			if (n >= envpsize) {

				envpsize *= 2;
				envp = brealloc(B_L, envp, envpsize * sizeof(char_t *));
			}
		}
	}


	if (wp->flags & WEBS_CGI_UPLOAD){
		// set filename into enviornment variables 
		fmtAlloc(envp+n, FNAMESIZE, T("%s=%s"), T("UPLOAD_FILENAME"), wp->cgiStdin);
		n++;
	}


	*(envp+n) = NULL;
/*
 *	Create temporary file name(s) for the child's stdin and stdout.
 *	For POST data the stdin temp file (and name) should already exist.
 */

	if (wp->cgiStdin == NULL) {
		wp->cgiStdin = websGetCgiCommName(wp);
	} 
	stdIn = wp->cgiStdin;
	stdOut = websGetCgiCommName(wp);
	/*upload*/
	if (wp->flags  & WEBS_CGI_FIRMWARE_UPLOAD) {
		handle_upgrade(wp);
		return 1;
	}
	
	if(wp->flags & WEBS_CGI_CONFIG_UPLOAD) {
		back_config(wp);     
		return 1;
	}

	if(wp->flags & WEBS_CGI_CONFIG_SERVICE) {
		cgi_set_service(wp);     
		return 1;
	}
    if(wp->flags & WEBS_CGI_CONFIG_WAN) {
		cgi_set_wan(wp);     
		return 1;
	}
    if(wp->flags & WEBS_CGI_UPLOAD_OPENVPN) {
		cgi_upload_vpnconf(wp);
		return 1;
	}
	if(wp->flags & WEBS_CGI_UPLOAD_FILE){
		//handle_upload_file(wp);  
		return 1;
	}

/*
 *	Now launch the process.  If not successful, do the cleanup of resources.
 *	If successful, the cleanup will be done after the process completes.
 */
	if ((pHandle = websLaunchCgiProc(cgiPath, argp, envp, stdIn, stdOut)) 
		== -1) {
		websError(wp, 200, T("failed to spawn CGI task"));
		for (ep = envp; *ep != NULL; ep++) {
			bfreeSafe(B_L, *ep);
		}
		bfreeSafe(B_L, cgiPath);
		bfreeSafe(B_L, argp);
		bfreeSafe(B_L, envp);
		bfreeSafe(B_L, stdOut);
	} else {
/*
 *		If the spawn was successful, put this wp on a queue to be
 *		checked for completion.
 */
		cid = hAllocEntry((void***) &cgiList, &cgiMax, sizeof(cgiRec));
		cgip = cgiList[cid];
		cgip->handle = pHandle;
		cgip->stdIn = stdIn;
		cgip->stdOut = stdOut;
		cgip->cgiPath = cgiPath;
		cgip->argp = argp;
		cgip->envp = envp;
		cgip->wp = wp;
		cgip->fplacemark = 0;
		websTimeoutCancel(wp);
	}
/*
 *	Restore the current working directory after spawning child CGI
 */
 	gchdir(cwd);
	return 1;
}



/******************************************************************************/
/*
 *	Any entry in the cgiList need to be checked to see if it has
 */
void websCgiGatherOutput (cgiRec *cgip)
{
	gstat_t	sbuf;
	char_t	cgiBuf[FNAMESIZE];
	if ((gstat(cgip->stdOut, &sbuf) == 0) && 
		(sbuf.st_size > cgip->fplacemark)) {
		int fdout;
		fdout = gopen(cgip->stdOut, O_RDONLY | O_BINARY, 0444 );
/*
 *		Check to see if any data is available in the
 *		output file and send its contents to the socket.
 */
		if (fdout >= 0) {
			webs_t	wp = cgip->wp;
			int		nRead;
/*
 *			Write the HTTP header on our first pass
 */
			if (cgip->fplacemark == 0) {
				websWrite(wp, T("HTTP/1.0 200 OK\r\n"));
			}
			glseek(fdout, cgip->fplacemark, SEEK_SET);
			while ((nRead = gread(fdout, cgiBuf, FNAMESIZE)) > 0) {
				websWriteBlock(wp, cgiBuf, nRead);
				cgip->fplacemark += nRead;
			}
			gclose(fdout);
		}
	}
}


/******************************************************************************/
/*
 *	Any entry in the cgiList need to be checked to see if it has
 *	completed, and if so, process its output and clean up.
 */
void websCgiCleanup()
{
	cgiRec	*cgip;
	webs_t	wp;
	char_t	**ep;
	int		cid, nTries;
	for (cid = 0; cid < cgiMax; cid++) {
		if ((cgip = cgiList[cid]) != NULL) {
			int exit_status;
			wp = cgip->wp;
			websCgiGatherOutput (cgip);
			if ( websCheckCgiProc(cgip->handle, &exit_status) == 0) {
/*
 *				We get here if the CGI process has terminated.  Clean up.
 */
				nTries = 0;
/*				
 *				Make sure we didn't miss something during a task switch.
 *				Maximum wait is 100 times 10 msecs (1 second).
 */
				while ((cgip->fplacemark == 0) && (nTries < 100)) {
					websCgiGatherOutput(cgip);
/*					
 *					There are some cases when we detect app exit 
 *					before the file is ready. 
 */
					if (cgip->fplacemark == 0) {
#ifdef WIN
						Sleep(10);
#endif /* WIN*/
					}
					nTries++;
				}
				if (cgip->fplacemark == 0) {
					websError(wp, 200, T("CGI generated no output"));
				} else {
					websDone(wp, 200);
				}
/*
 *				Remove the temporary re-direction files
 */
				gunlink(cgip->stdIn);
				gunlink(cgip->stdOut);
/*
 *				Free all the memory buffers pointed to by cgip.
 *				The stdin file name (wp->cgiStdin) gets freed as
 *				part of websFree().
 */
				cgiMax = hFree((void***) &cgiList, cid);
				for (ep = cgip->envp; ep != NULL && *ep != NULL; ep++) {
					bfreeSafe(B_L, *ep);
				}
				bfreeSafe(B_L, cgip->cgiPath);
				bfreeSafe(B_L, cgip->argp);
				bfreeSafe(B_L, cgip->envp);
				bfreeSafe(B_L, cgip->stdOut);
				bfreeSafe(B_L, cgip);

				if(wp->has_firmware_upload_clean){
					if (WIFEXITED(exit_status) && WEXITSTATUS(exit_status) != 0)
						return;
					sync();
					doSystem("sleep 3 && reboot &");
				}
			}
		}
	}
}
/******************************************************************************/

