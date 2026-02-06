/*
 * shan.zheng@wdk-networks.com 
 *
 */
#include <unistd.h>	
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <linux/reboot.h>

#include "upload_msg.h"

#define REFRESH_TIMEOUT		"80000"		/* Modiy by zengxianzhu at 20110301 60000 = 60 secs*/

#define DEFAULT_LAN_IP "192.168.3.1"

void javascriptUpdate(int success)
{
	// const char *lan_ip = nvram_get("lan_ipaddr");   del by tianfengyang 2015-9-22
	const char *lan_ip = "192.168.3.1";
	printf("<script language=\"JavaScript\" type=\"text/javascript\">\n");
	if(success)
	{
		if (!strcmp(lan_ip, ""))
		{
			printf(" \
				function refresh_all(){	\n\
				  window.top.document.location.href = \"http://%s\";\n \
				} \n \
				  self.setTimeout(\"refresh_all()\", %s);\n\
				", DEFAULT_LAN_IP, REFRESH_TIMEOUT);
		}
		else
		{
			printf(" \
				function refresh_all(){	\n\
				  window.top.document.location.href = \"http://%s\";\n \
				} \n \
				  self.setTimeout(\"refresh_all()\", %s);\n\
				", lan_ip, REFRESH_TIMEOUT);
		}
	}
	else
	{
		printf("function update(){ \nparent.menu.setUnderFirmwareUpload(0);\n}");
	}
	printf("</script>\n");
}
void javascriptUpdate2(int success)
{
	printf("<script language=\"JavaScript\" type=\"text/javascript\">\n");
	if(success){
		printf(" \
self.setTimeout(\"(document.location.href ='index.html')\", %s);\n\
",REFRESH_TIMEOUT);
	}
	printf("</script>\n");
}

inline void webFoot(void)
{
    printf("</body></html>\n");
}

void webwrite(int success, char *err_msg)
{
	printf("HTTP/1.0 200 OK\n");
	printf("Server: GoAhead-Webs\r\n");
	printf("Pragma: no-cache\n");
	printf("Cache-control: no-cache\n");
	printf("Content-Type: text/html\n");
	printf("\n");
	printf("<html>\n");
printf("<head>\n\
<title><#WDKWEB#></title>\n\
<meta http-equiv=\"Content-Type\" content=\"application/html; charset=utf-8\">\n\
<style type=\"text/css\">\n\
body {color: #000; font-family: arial, sans-serif; font-size:14px;font-weight:bold;width:800px; margin:0 auto; text-align:center; }\n\
.mc{text-align:left; margin-top:10px; padding-left:10px;}\n\
.title{ font-family: arial, sans-serif; font-size: 13pt; font-weight: bold }\n\
.border1 {height:26px;width:600px;margin:100px auto 20px auto;border:1px solid #F5BB6B;background-color:#fff; text-align:left;}\n\
#prg_bar{height:26px;width:2px;background-color:#F18B1D;position:absolute;z-index:2;}\n\
#per{font-size:14px;font-weight:bold;color:#000;position:absolute;z-index:3;line-height:26px;left:50%%;}\n\
.subtitle { color: #800000; font-family: arial, sans-serif; font-size: 11pt }\n\
.label { color: #F5BB6B; font-family: arial, sans-serif; font-size: 7pt }\n\
</style>\n\
</head>\n");
if (success)
	printf("<body onload=\"ponclik(0);percent();\">\n\
<div>\n\
<div class=\"border1\">\n\
<div id=\"prg_bar\"></div>\n\
<span id=\"per\"></span></div>\n\
<script language=\"javascript\" type=\"text/javascript\">\
var c = 0;\n\
function ponclik(i){\n\
var div=document.getElementById(\"prg_bar\");\n\
if(i==0)\n\
{div.style.width=1+'px';}\n\
div.style.width=parseInt(div.style.width )+1+'px';\n\
var t=setTimeout('ponclik(1)',93);\n\
if(parseInt(div.style.width) >600)\n\
{clearTimeout(t);} \n\
}\n\
function percent(){\n\
window.top.document.getElementById(\"loading\").style.display=\"none\";\n\
document.getElementById(\"per\").innerHTML=c+'%%';\n\
c=c+1;\n\
var t = setTimeout(\"percent()\",560);\n\
if(c>100)\n\
{clearTimeout(t);}\n\
}\n\
</script>\n");
else {
	printf("<body>\n\
		<div id=\"apply_info\">\n");
	printf("<div class=\"subtitle mc\">\n");
	printf("<#Uploadfirmwareintroduct1_failed#></div>\n");
	printf("<!--\n  %s  \n//-->\n", err_msg);
}

printf("<form method=\"get\">\n");
printf("<#Uploadsettingintroduct2#>\n");
printf("</form>\n<br>\n\
</div>\n\
");
}



