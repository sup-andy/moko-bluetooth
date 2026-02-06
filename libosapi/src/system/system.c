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

#include "system.h"
#include "wifi.h"
#include "shm.h"
#include <sys/sysinfo.h>
//#include <linux/kernel.h> 
#include <linux/unistd.h>

#ifndef RALINK_GPIO_LED_INFINITY
#define RALINK_GPIO_LED_INFINITY	4000
#endif
#ifndef ralink_gpio_led_info
typedef struct {
	int gpio;			//gpio number (0 ~ 23)
	unsigned int on;		//interval of led on
	unsigned int off;		//interval of led off
	unsigned int blinks;		//number of blinking cycles
	unsigned int rests;		//number of break cycles
	unsigned int times;		//blinking times
} ralink_gpio_led_info;
#endif
#ifndef RALINK_GPIO_LED_SET
#define RALINK_GPIO_LED_SET		0x41
#endif


int open_uart(const char *dev,int nSpeed, int nBits, char nEvent, int nStop)
{
	int fd = -1;
    struct termios newtio, oldtio;

	if (0 > (fd = open(dev, O_RDWR|O_NOCTTY)))
	{
	    LOG(DLOG_ERR, "Can't Open Uart %s", dev);
		goto error;
	}
    if (0 != tcgetattr( fd,&oldtio))
    {
        LOG(DLOG_ERR, "SetupSerial 1");
		goto error;
    }
    bzero( &newtio, sizeof( newtio ) );
    newtio.c_cflag |= CLOCAL | CREAD;
    newtio.c_cflag &= ~CSIZE;

    switch( nBits )
    {
    case 7:
        newtio.c_cflag |= CS7;
        break;
    case 8:
        newtio.c_cflag |= CS8;
        break;
    }

    switch( nEvent )
    {
    case 'O':
        newtio.c_cflag |= PARENB;
        newtio.c_cflag |= PARODD;
        newtio.c_iflag |= (INPCK | ISTRIP);
        break;
    case 'E':
        newtio.c_iflag |= (INPCK | ISTRIP);
        newtio.c_cflag |= PARENB;
        newtio.c_cflag &= ~PARODD;
        break;
    case 'N':
        newtio.c_cflag &= ~PARENB;
        break;
    }
    switch( nSpeed )
    {
    case 2400:
        cfsetispeed(&newtio, B2400);
        cfsetospeed(&newtio, B2400);
        break;
    case 4800:
        cfsetispeed(&newtio, B4800);
        cfsetospeed(&newtio, B4800);
        break;
    case 9600:
        cfsetispeed(&newtio, B9600);
        cfsetospeed(&newtio, B9600);
        break;
    case 57600:
        cfsetispeed(&newtio, B57600);
        cfsetospeed(&newtio, B57600);
        break;
    case 115200:
        cfsetispeed(&newtio, B115200);
        cfsetospeed(&newtio, B115200);
        break;
    case 230400:
        cfsetispeed(&newtio, B230400);
        cfsetospeed(&newtio, B230400);
        break;		
	case 460800:
        cfsetispeed(&newtio, B460800);
        cfsetospeed(&newtio, B460800);
        break;		
    case 921600:
        cfsetispeed(&newtio, B921600);
        cfsetospeed(&newtio, B921600);
        break;		
    default:
        cfsetispeed(&newtio, B9600);
        cfsetospeed(&newtio, B9600);
        break;
    }
    if ( nStop == 1 )
    {
        newtio.c_cflag &= ~CSTOPB;
    }
    else if ( nStop == 2 )
    {
        newtio.c_cflag |= CSTOPB;
    }
    newtio.c_cc[VTIME] = 10;
    newtio.c_cc[VMIN]  = 1;
    tcflush(fd,TCIFLUSH);
    if ( 0 != tcsetattr(fd,TCSANOW,&newtio) )
    {
		LOG(DLOG_ERR, "%s set error!", dev);
        goto error;
    }
    return fd;
error:
	if(fd > 0) safe_close(fd);
	return -1;
}


int write_pid(char *pidpath)
{
	FILE *fp;
	assert(pidpath);
	fp = fopen(pidpath, "w+");
	if (NULL == fp) {
		LOG(DLOG_ERR, "cannot open pid file:%s", pidpath);
		return (-1);
	}
	fprintf(fp, "%d", getpid());
    fclose(fp);
	return 0;
}

void gpio_set_led(int on, int blinks, int sys, int net, int ser)
{
    return;
    int fd;
    ralink_gpio_led_info led;

    led.gpio = 3;

    led.on = on;
    if (led.on > RALINK_GPIO_LED_INFINITY) {
        LOG(DLOG_ERR, "on interval %d out of range (should be 0 ~ %d)\n", led.on, RALINK_GPIO_LED_INFINITY);
        return;
    }
    led.off = blinks;
    if (led.off > RALINK_GPIO_LED_INFINITY) {
        LOG(DLOG_ERR, "off interval %d out of range (should be 0 ~ %d)\n", led.off, RALINK_GPIO_LED_INFINITY);
        return;
    }
    led.blinks = sys;
    if (led.blinks > RALINK_GPIO_LED_INFINITY) {
        LOG(DLOG_ERR, "number of blinking cycles %d out of range (should be 0 ~ %d)\n", led.blinks, RALINK_GPIO_LED_INFINITY);
        return;
    }
    led.rests = net;
    if (led.rests > RALINK_GPIO_LED_INFINITY) {
        LOG(DLOG_ERR, "number of resting cycles %d out of range (should be 0 ~ %d)\n", led.rests, RALINK_GPIO_LED_INFINITY);
        return;
    }
    led.times = ser;
    if (led.times > RALINK_GPIO_LED_INFINITY) {
        LOG(DLOG_ERR, "times of blinking %d out of range (should be 0 ~ %d)\n", led.times, RALINK_GPIO_LED_INFINITY);
        return;
    }

    fd = open(GPIO_DEV, O_RDONLY);
    if (fd < 0) {
		LOG(DLOG_ERR, "%s: %s", GPIO_DEV, strerror(errno));
        return;
    }
    if (ioctl(fd, RALINK_GPIO_LED_SET, &led) < 0) {
		LOG(DLOG_ERR, "ioctl: %s", strerror(errno));
        close(fd);
        return;
    }
    close(fd);
}

int cpuinfo_cb(system_t *sys)
{
	static int _idle = 0;
	static int _total = 0;
	int total=0, user, nice, system, idle=0, iowait, irq, softirq;
	char buf[BUF_256];
	FILE *fp = fopen("/proc/stat", "r");

	if(fp != NULL) {
		if (fgets(buf,sizeof(buf),fp)) {
			sscanf(buf, "%*s %d %d %d %d %d %d %d", &user, &nice, &system, &idle, &iowait, &irq, &softirq);
			total = user+nice+system+idle+iowait+irq+softirq;
		}
		fclose(fp);
	}

	sprintf(buf, "%.0f", (1.0 - (double)(idle-_idle)/(double)(total-_total)) * 100.0);
	_idle = idle;
	_total = total;
	sys->cpu = atoi(buf);
    return sys->cpu;
}

void meminfo_cb(system_t *sys)
{
    sys->mem = get_memratio();
}

int do_system( char *command, int i_debug )
{
	if (command == NULL)
       return 1;
	
	if( i_debug )
        printf("%s\r\n", command);

	return system(command);
}

void my_trim(char *s)
{
	size_t len = strlen(s);
	size_t lws;

	/* trim trailing whitespace */
	while (len && isspace(s[len-1]))
		--len;

	/* trim leading whitespace */
	if (len) {
		lws = strspn(s, " \n\r\t\v");
		if (lws) {
			len -= lws;
			memmove(s, s + lws, len);
		}
	}
	s[len] = '\0';
}

void util_get_cmd_result(const char *cmd,char *result) {
	FILE * fp = NULL;
	char res_buf[64]={0};
	if((fp = popen(cmd, "r")) == NULL) 
	{
		perror("Fail to popen\n");
		return;
	}
	fgets(res_buf, sizeof(res_buf), fp);
	strcpy(result, res_buf);
	pclose(fp);
}

time_t get_modtime(const char *path)
{
	struct stat sta = {0};
	assert(path);
    if (0 != stat(path, &sta))
		goto out;
	return sta.st_mtime;
out:
	return 0;
}

int m_gettimeofday(struct timeval *tv, struct timezone *tz)
{
	int ret = gettimeofday(tv, tz);
	static int minuteswest = 0;
	if(tz){
		time_t tt = time(NULL);
		struct tm tm_time;
		localtime_r(&tt, &tm_time);
		tz->tz_minuteswest = -(tm_time.tm_gmtoff / 60);
		if(minuteswest != tz->tz_minuteswest)
		{
			struct timezone lz = {0};
			const struct timeval *lv = NULL;
			lz.tz_minuteswest = tz->tz_minuteswest;
			if(settimeofday(lv, &lz))
				LOG(DLOG_ERR, "settimeofday error");
			minuteswest = tz->tz_minuteswest;
		}
	}
	return ret;
}

void set_date_time(char *datetime) {
    int i = 0;
	char cmd_buf[128] = {0};
	for(i = 0; datetime && datetime[i] != '\0'; i++)
	{
		if(datetime[i] == '.')
			datetime[i] = '-';
	}
	sprintf(cmd_buf,"date '%s' && date -k", datetime);
	do_system(cmd_buf,1);
}
 
void get_date_time(char *datetime, size_t sd) {
	time_t t;
	struct tm *lt = NULL;
	t = time(NULL);
	lt = localtime(&t);
	strftime(datetime, sd, "%Y-%m-%d %H:%M:%S", lt);
}

void get_date_mtime(char *datetime, size_t sd) {
	time_t t;
	struct tm *lt = NULL;
	struct timeval tv;
	char date_head[BUF_64] = {0};
	gettimeofday(&tv, NULL);
	t = tv.tv_sec;
	lt = gmtime(&t);
	strftime(date_head, BUF_64, "%Y-%m-%dT%H-%M-%S", lt);
	snprintf(datetime, sd, "%s.%03d", date_head, (int)(tv.tv_usec/1000));
}

void str_date_time(char *datetime, size_t sd, time_t t) {
	struct tm *lt = NULL;
	lt = localtime(&t);
	strftime(datetime, sd, "%Y-%m-%d %H:%M:%S", lt);
}

void str_date_mtime(bool local_time, char *datetime, size_t sd, struct timeval *tv) {
	time_t t;
	struct tm tm_time;
	static int minuteswest = 0;
	//struct tm *lt = NULL;
	//static time_t keep_tv_sec = 0;
	char keep_strdate_head[BUF_64] = {0};
	static int keep_minuteswest = 0;
	char keep_strdate_tail[BUF_32] = "Z";	
	if(local_time){
		//use local time
		t = tv->tv_sec;
		localtime_r(&t, &tm_time);
		strftime(keep_strdate_head, sizeof(keep_strdate_head), "%Y-%m-%dT%H:%M:%S", &tm_time);
		//keep_tv_sec = tv->tv_sec;
		minuteswest = -(tm_time.tm_gmtoff / 60);

		if(keep_minuteswest != minuteswest)
		{
			keep_minuteswest = minuteswest;
			if(minuteswest == 0)
				snprintf(keep_strdate_tail, sizeof(keep_strdate_tail), "Z");
			else
				snprintf(keep_strdate_tail, sizeof(keep_strdate_tail), "%c%02d:%02d", minuteswest > 0 ? '-' : '+', abs(minuteswest/60), abs(minuteswest%60));
		}
	} else {
		//use utc time
		t = tv->tv_sec;
		gmtime_r(&t, &tm_time);
		strftime(keep_strdate_head, BUF_64, "%Y-%m-%dT%H:%M:%S", &tm_time);
		///keep_tv_sec = tv->tv_sec;
	} 
	snprintf(datetime, sd, "%s.%03d%s", keep_strdate_head, (int)(tv->tv_usec/1000), keep_strdate_tail);
}

void get_timezone_hour_min(int tz_minuteswest, int8_t *tzhour, uint8_t *tzmin)
{
	static int keep_tz_minuteswest = 0;
	static int8_t keep_tzhour = 0;
	static uint8_t keep_tzmin = 0;
	
	if(keep_tz_minuteswest != tz_minuteswest){
		keep_tz_minuteswest = tz_minuteswest;
		keep_tzhour = (int8_t)(0 - (tz_minuteswest/60));
		keep_tzmin = (uint8_t)(tz_minuteswest%60);
	}
	*tzhour = keep_tzhour;
	*tzmin = keep_tzmin;
}

uint8_t *get_gwmac(void)
{
	static bool fill = false; 
	static uint8_t mac[MAC_HEX_LEN] = {0};
	if(fill == false){
		if(get_mac_addr("eth0", (char *)mac))
			goto exit;
		fill = true;
	}
exit:
	return mac; 
}

int get_sysinfo(sysinfo_t *sysinfo)
{
	int ret = 0;
	int rate = 0;
	time_t tm = time(NULL);
    uint8_t mac[MAC_HEX_LEN] = {0};
    uint8_t mac_5g[MAC_HEX_LEN] = {0};
    char ble0_mac[BUF_64] = {0};
    char ble1_mac[BUF_64] = {0};
    char ble0_ver[BUF_64] = {0};
    char ble1_ver[BUF_64] = {0};
    
	char value[BUF_64] = {0};
    uci_get_value("system.product.modelname", sysinfo->model);
    uci_get_value("bleserve.server.type", sysinfo->access);
    uci_get_value("wireless.default_radio0.ssid", sysinfo->ssid);
	sprintf(sysinfo->macaddr, "%02x:%02x:%02x:%02x:%02x:%02x", PRINT_MAC(get_gwmac()));
    if(access("/sys/class/ieee80211/phy1/macaddress", F_OK) == 0)
	    r_file("/sys/class/ieee80211/phy1/macaddress", sysinfo->macaddr5g);
    r_file(BLE_MAC_PATH0, ble0_mac);
    r_file(BLE_MAC_PATH1, ble1_mac);
    snprintf(sysinfo->blemac, sizeof(sysinfo->blemac), "%s/%s", ble0_mac, ble1_mac);
    r_file(LTE_IMEI_PATH, sysinfo->lte_imei);
    r_file(LTE_ICCID_PATH, sysinfo->lte_iccid);
	r_file("/etc/sysversion", sysinfo->version);
    r_file("/etc/hwversion", sysinfo->hwversion);
	r_file(BLE_VERSION_PATH0, ble0_ver);
    r_file(BLE_VERSION_PATH1, ble1_ver);
    snprintf(sysinfo->bleversion, sizeof(sysinfo->bleversion), "%s/%s", ble0_ver, ble1_ver);
    system_t sys;
    cpuinfo_cb(&sys); 
	meminfo_cb(&sys);
	sprintf(sysinfo->cpuinfo, "%d%%", sys.cpu);
	sprintf(sysinfo->meminfo, "%d kB /126276 kB (%d%%)", (sys.mem * 126276)/100, sys.mem);
	sprintf(sysinfo->uptime,  "%ld", get_system_uptime());
	get_date_time(sysinfo->localtime, sizeof(sysinfo->localtime));
    if (is_mounted("/mnt/mmcblk0p1"))
        sysinfo->sd_status = 1;
    else
        sysinfo->sd_status = 0;
	return ret;
}

int get_memratio()
{
	int memratio = 0;
	struct sysinfo info;
	if (sysinfo(&info))
		goto exit;
	memratio = (double)(info.totalram - info.freeram - info.bufferram)/(info.totalram) * 100;
exit:
	return memratio;
}

int get_memfree(void)
{
	int memfree = 0;
	struct sysinfo info;
	if (sysinfo(&info))
		goto exit;
	memfree = (info.freeram + info.bufferram)/1024;
exit:
	return memfree;
}

int get_syslog(char *path, char *syslog, int size)
{
	FILE *fp = NULL;
	assert(path);
    if(NULL == (fp = fopen(path, "r")))
        goto exit;
	fread(syslog, size-1, 1, fp);
	fclose(fp);
exit:
	return 0;
}


long get_system_uptime(void)
{
    struct timespec ts;
    if (clock_gettime(CLOCK_BOOTTIME, &ts) == -1)
        return -1;
    return ts.tv_sec;  // 秒级
}

int64_t get_system_uptime_ms(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_BOOTTIME, &ts) != 0)
        return -1;

    return (int64_t)ts.tv_sec * 1000 +
           (int64_t)ts.tv_nsec / 1000000;
}


void getuptimeofday(struct timeval *tv)
{
	struct timespec ntime = {0, 0};

	clock_gettime(CLOCK_MONOTONIC, &ntime);
	tv->tv_sec = ntime.tv_sec;
	tv->tv_usec = ntime.tv_nsec/1000;
}

int apply_system_restore(void)
{
    int ret = 0;
    char cmd[64] = {0};

    snprintf(cmd, sizeof(cmd) - 1, "rm -rf /overlay/* 2>/dev/null");
    if (0 != (ret = safe_system(cmd, 1)))
    {
        LOG(DLOG_ERR, "safe_system %s failed with 0x%x", cmd, ret);
        goto out;
    }

    snprintf(cmd, sizeof(cmd) - 1, "sleep 3;reboot");
    if (0 != (ret = safe_system(cmd, 1)))
    {
        LOG(DLOG_ERR, "safe_system %s failed with 0x%x", cmd, ret);
        goto out;
    }
    
out:
    return ret;
}

int apply_ntpd_restart(void)
{
    int ret = 0;
    char cmd[64] = {0};

    snprintf(cmd, sizeof(cmd) - 1, "/etc/init.d/sysntpd restart 2>/dev/null");
    if (0 != (ret = safe_system(cmd, 1)))
    {
        LOG(DLOG_ERR, "safe_system %s failed with 0x%x", cmd, ret);
        goto out;
    }
    
out:
    return ret;
}

int apply_system_upgrade(const char *firmware, int savecfg)
{
    int ret = 0;
    char cmd[BUF_256] = {0};
    
    if (firmware == NULL)
		return -1;
		
	if (access(firmware,R_OK) != 0)
		return -1;
    
    snprintf(cmd, sizeof(cmd) - 1, "rm -rf /tmp/extap/system");
    safe_system(cmd, 1);
	
	if (savecfg)
        snprintf(cmd, sizeof(cmd) - 1, "sysupgrade %s 2>/dev/null", firmware);
	else
        snprintf(cmd, sizeof(cmd) - 1, "sysupgrade -n %s 2>/dev/null", firmware);
	
    if (0 != (ret = safe_system(cmd, 1)))
    {
        LOG(DLOG_ERR, "safe_system %s failed with 0x%x", cmd, ret);
        goto out;
    }
    
out:
    return ret;
}

int apply_system_reboot(void)
{
    int ret = 0;
    char cmd[64] = {0};

    snprintf(cmd, sizeof(cmd) - 1, "reboot 2>/dev/null");
    if (0 != (ret = safe_system(cmd, 1)))
    {
        LOG(DLOG_ERR, "safe_system %s failed with 0x%x", cmd, ret);
        goto out;
    }
    
out:
    return ret;
}

struct time_zone {
    const char *zname;
	const char *tzone;
}TZ[] = {
	{ "Africa/Abidjan", "GMT0" },
	{ "Africa/Accra", "GMT0" },
	{ "Africa/Addis Ababa", "EAT-3" },
	{ "Africa/Algiers", "CET-1" },
	{ "Africa/Asmara", "EAT-3" },
	{ "Africa/Bamako", "GMT0" },
	{ "Africa/Bangui", "WAT-1" },
	{ "Africa/Banjul", "GMT0" },
	{ "Africa/Bissau", "GMT0" },
	{ "Africa/Blantyre", "CAT-2" },
	{ "Africa/Brazzaville", "WAT-1" },
	{ "Africa/Bujumbura", "CAT-2" },
	{ "Africa/Casablanca", "WET0" },
	{ "Africa/Ceuta", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Africa/Conakry", "GMT0" },
	{ "Africa/Dakar", "GMT0" },
	{ "Africa/Dar es Salaam", "EAT-3" },
	{ "Africa/Djibouti", "EAT-3" },
	{ "Africa/Douala", "WAT-1" },
	{ "Africa/El Aaiun", "WET0" },
	{ "Africa/Freetown", "GMT0" },
	{ "Africa/Gaborone", "CAT-2" },
	{ "Africa/Harare", "CAT-2" },
	{ "Africa/Johannesburg", "SAST-2" },
	{ "Africa/Juba", "EAT-3" },
	{ "Africa/Kampala", "EAT-3" },
	{ "Africa/Khartoum", "EAT-3" },
	{ "Africa/Kigali", "CAT-2" },
	{ "Africa/Kinshasa", "WAT-1" },
	{ "Africa/Lagos", "WAT-1" },
	{ "Africa/Libreville", "WAT-1" },
	{ "Africa/Lome", "GMT0" },
	{ "Africa/Luanda", "WAT-1" },
	{ "Africa/Lubumbashi", "CAT-2" },
	{ "Africa/Lusaka", "CAT-2" },
	{ "Africa/Malabo", "WAT-1" },
	{ "Africa/Maputo", "CAT-2" },
	{ "Africa/Maseru", "SAST-2" },
	{ "Africa/Mbabane", "SAST-2" },
	{ "Africa/Mogadishu", "EAT-3" },
	{ "Africa/Monrovia", "GMT0" },
	{ "Africa/Nairobi", "EAT-3" },
	{ "Africa/Ndjamena", "WAT-1" },
	{ "Africa/Niamey", "WAT-1" },
	{ "Africa/Nouakchott", "GMT0" },
	{ "Africa/Ouagadougou", "GMT0" },
	{ "Africa/Porto-Novo", "WAT-1" },
	{ "Africa/Sao Tome", "GMT0" },
	{ "Africa/Tripoli", "EET-2" },
	{ "Africa/Tunis", "CET-1" },
	{ "Africa/Windhoek", "WAT-1WAST,M9.1.0,M4.1.0" },
	{ "America/Adak", "HAST10HADT,M3.2.0,M11.1.0" },
	{ "America/Anchorage", "AKST9AKDT,M3.2.0,M11.1.0" },
	{ "America/Anguilla", "AST4" },
	{ "America/Antigua", "AST4" },
	{ "America/Araguaina", "BRT3" },
	{ "America/Argentina/Buenos Aires", "ART3" },
	{ "America/Argentina/Catamarca", "ART3" },
	{ "America/Argentina/Cordoba", "ART3" },
	{ "America/Argentina/Jujuy", "ART3" },
	{ "America/Argentina/La Rioja", "ART3" },
	{ "America/Argentina/Mendoza", "ART3" },
	{ "America/Argentina/Rio Gallegos", "ART3" },
	{ "America/Argentina/Salta", "ART3" },
	{ "America/Argentina/San Juan", "ART3" },
	{ "America/Argentina/Tucuman", "ART3" },
	{ "America/Argentina/Ushuaia", "ART3" },
	{ "America/Aruba", "AST4" },
	{ "America/Asuncion", "PYT4PYST,M10.1.0/0,M4.2.0/0" },
	{ "America/Atikokan", "EST5" },
	{ "America/Bahia", "BRT3BRST,M10.3.0/0,M2.3.0/0" },
	{ "America/Bahia Banderas", "CST6CDT,M4.1.0,M10.5.0" },
	{ "America/Barbados", "AST4" },
	{ "America/Belem", "BRT3" },
	{ "America/Belize", "CST6" },
	{ "America/Blanc-Sablon", "AST4" },
	{ "America/Boa Vista", "AMT4" },
	{ "America/Bogota", "COT5" },
	{ "America/Boise", "MST7MDT,M3.2.0,M11.1.0" },
	{ "America/Cambridge Bay", "MST7MDT,M3.2.0,M11.1.0" },
	{ "America/Campo Grande", "AMT4AMST,M10.3.0/0,M2.3.0/0" },
	{ "America/Cancun", "CST6CDT,M4.1.0,M10.5.0" },
	{ "America/Caracas", "VET4:30" },
	{ "America/Cayenne", "GFT3" },
	{ "America/Cayman", "EST5" },
	{ "America/Chicago", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/Chihuahua", "MST7MDT,M4.1.0,M10.5.0" },
	{ "America/Costa Rica", "CST6" },
	{ "America/Cuiaba", "AMT4AMST,M10.3.0/0,M2.3.0/0" },
	{ "America/Curacao", "AST4" },
	{ "America/Danmarkshavn", "GMT0" },
	{ "America/Dawson", "PST8PDT,M3.2.0,M11.1.0" },
	{ "America/Dawson Creek", "MST7" },
	{ "America/Denver", "MST7MDT,M3.2.0,M11.1.0" },
	{ "America/Detroit", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Dominica", "AST4" },
	{ "America/Edmonton", "MST7MDT,M3.2.0,M11.1.0" },
	{ "America/Eirunepe", "AMT4" },
	{ "America/El Salvador", "CST6" },
	{ "America/Fortaleza", "BRT3" },
	{ "America/Glace Bay", "AST4ADT,M3.2.0,M11.1.0" },
	{ "America/Goose Bay", "AST4ADT,M3.2.0,M11.1.0" },
	{ "America/Grand Turk", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Grenada", "AST4" },
	{ "America/Guadeloupe", "AST4" },
	{ "America/Guatemala", "CST6" },
	{ "America/Guayaquil", "ECT5" },
	{ "America/Guyana", "GYT4" },
	{ "America/Halifax", "AST4ADT,M3.2.0,M11.1.0" },
	{ "America/Havana", "CST5CDT,M3.2.0/0,M10.5.0/1" },
	{ "America/Hermosillo", "MST7" },
	{ "America/Indiana/Indianapolis", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Indiana/Knox", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/Indiana/Marengo", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Indiana/Petersburg", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Indiana/Tell City", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/Indiana/Vevay", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Indiana/Vincennes", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Indiana/Winamac", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Inuvik", "MST7MDT,M3.2.0,M11.1.0" },
	{ "America/Iqaluit", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Jamaica", "EST5" },
	{ "America/Juneau", "AKST9AKDT,M3.2.0,M11.1.0" },
	{ "America/Kentucky/Louisville", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Kentucky/Monticello", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Kralendijk", "AST4" },
	{ "America/La Paz", "BOT4" },
	{ "America/Lima", "PET5" },
	{ "America/Los Angeles", "PST8PDT,M3.2.0,M11.1.0" },
	{ "America/Lower Princes", "AST4" },
	{ "America/Maceio", "BRT3" },
	{ "America/Managua", "CST6" },
	{ "America/Manaus", "AMT4" },
	{ "America/Marigot", "AST4" },
	{ "America/Martinique", "AST4" },
	{ "America/Matamoros", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/Mazatlan", "MST7MDT,M4.1.0,M10.5.0" },
	{ "America/Menominee", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/Merida", "CST6CDT,M4.1.0,M10.5.0" },
	{ "America/Metlakatla", "MeST8" },
	{ "America/Mexico City", "CST6CDT,M4.1.0,M10.5.0" },
	{ "America/Miquelon", "PMST3PMDT,M3.2.0,M11.1.0" },
	{ "America/Moncton", "AST4ADT,M3.2.0,M11.1.0" },
	{ "America/Monterrey", "CST6CDT,M4.1.0,M10.5.0" },
	{ "America/Montevideo", "UYT3UYST,M10.1.0,M3.2.0" },
	{ "America/Montreal", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Montserrat", "AST4" },
	{ "America/Nassau", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/New York", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Nipigon", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Nome", "AKST9AKDT,M3.2.0,M11.1.0" },
	{ "America/Noronha", "FNT2" },
	{ "America/North Dakota/Beulah", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/North Dakota/Center", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/North Dakota/New Salem", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/Ojinaga", "MST7MDT,M3.2.0,M11.1.0" },
	{ "America/Panama", "EST5" },
	{ "America/Pangnirtung", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Paramaribo", "SRT3" },
	{ "America/Phoenix", "MST7" },
	{ "America/Port of Spain", "AST4" },
	{ "America/Port-au-Prince", "EST5" },
	{ "America/Porto Velho", "AMT4" },
	{ "America/Puerto Rico", "AST4" },
	{ "America/Rainy River", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/Rankin Inlet", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/Recife", "BRT3" },
	{ "America/Regina", "CST6" },
	{ "America/Resolute", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/Rio Branco", "AMT4" },
	{ "America/Santa Isabel", "PST8PDT,M4.1.0,M10.5.0" },
	{ "America/Santarem", "BRT3" },
	{ "America/Santo Domingo", "AST4" },
	{ "America/Sao Paulo", "BRT3BRST,M10.3.0/0,M2.3.0/0" },
	{ "America/Scoresbysund", "EGT1EGST,M3.5.0/0,M10.5.0/1" },
	{ "America/Shiprock", "MST7MDT,M3.2.0,M11.1.0" },
	{ "America/Sitka", "AKST9AKDT,M3.2.0,M11.1.0" },
	{ "America/St Barthelemy", "AST4" },
	{ "America/St Johns", "NST3:30NDT,M3.2.0,M11.1.0" },
	{ "America/St Kitts", "AST4" },
	{ "America/St Lucia", "AST4" },
	{ "America/St Thomas", "AST4" },
	{ "America/St Vincent", "AST4" },
	{ "America/Swift Current", "CST6" },
	{ "America/Tegucigalpa", "CST6" },
	{ "America/Thule", "AST4ADT,M3.2.0,M11.1.0" },
	{ "America/Thunder Bay", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Tijuana", "PST8PDT,M3.2.0,M11.1.0" },
	{ "America/Toronto", "EST5EDT,M3.2.0,M11.1.0" },
	{ "America/Tortola", "AST4" },
	{ "America/Vancouver", "PST8PDT,M3.2.0,M11.1.0" },
	{ "America/Whitehorse", "PST8PDT,M3.2.0,M11.1.0" },
	{ "America/Winnipeg", "CST6CDT,M3.2.0,M11.1.0" },
	{ "America/Yakutat", "AKST9AKDT,M3.2.0,M11.1.0" },
	{ "America/Yellowknife", "MST7MDT,M3.2.0,M11.1.0" },
	{ "Antarctica/Casey", "WST-8" },
	{ "Antarctica/Davis", "DAVT-7" },
	{ "Antarctica/DumontDUrville", "DDUT-10" },
	{ "Antarctica/Macquarie", "MIST-11" },
	{ "Antarctica/Mawson", "MAWT-5" },
	{ "Antarctica/McMurdo", "NZST-12NZDT,M9.5.0,M4.1.0/3" },
	{ "Antarctica/Rothera", "ROTT3" },
	{ "Antarctica/South Pole", "NZST-12NZDT,M9.5.0,M4.1.0/3" },
	{ "Antarctica/Syowa", "SYOT-3" },
	{ "Antarctica/Vostok", "VOST-6" },
	{ "Arctic/Longyearbyen", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Asia/Aden", "AST-3" },
	{ "Asia/Almaty", "ALMT-6" },
	{ "Asia/Anadyr", "ANAT-12" },
	{ "Asia/Aqtau", "AQTT-5" },
	{ "Asia/Aqtobe", "AQTT-5" },
	{ "Asia/Ashgabat", "TMT-5" },
	{ "Asia/Baghdad", "AST-3" },
	{ "Asia/Bahrain", "AST-3" },
	{ "Asia/Baku", "AZT-4AZST,M3.5.0/4,M10.5.0/5" },
	{ "Asia/Bangkok", "ICT-7" },
	{ "Asia/Beirut", "EET-2EEST,M3.5.0/0,M10.5.0/0" },
	{ "Asia/Bishkek", "KGT-6" },
	{ "Asia/Brunei", "BNT-8" },
	{ "Asia/Choibalsan", "CHOT-8" },
	{ "Asia/Chongqing", "CST-8" },
	{ "Asia/Colombo", "IST-5:30" },
	{ "Asia/Damascus", "EET-2EEST,M4.1.5/0,M10.5.5/0" },
	{ "Asia/Dhaka", "BDT-6" },
	{ "Asia/Dili", "TLT-9" },
	{ "Asia/Dubai", "GST-4" },
	{ "Asia/Dushanbe", "TJT-5" },
	{ "Asia/Gaza", "EET-2" },
	{ "Asia/Harbin", "CST-8" },
	{ "Asia/Hebron", "EET-2" },
	{ "Asia/Ho Chi Minh", "ICT-7" },
	{ "Asia/Hong Kong", "HKT-8" },
	{ "Asia/Hovd", "HOVT-7" },
	{ "Asia/Irkutsk", "IRKT-9" },
	{ "Asia/Jakarta", "WIT-7" },
	{ "Asia/Jayapura", "EIT-9" },
	{ "Asia/Kabul", "AFT-4:30" },
	{ "Asia/Kamchatka", "PETT-12" },
	{ "Asia/Karachi", "PKT-5" },
	{ "Asia/Kashgar", "CST-8" },
	{ "Asia/Kathmandu", "NPT-5:45" },
	{ "Asia/Kolkata", "IST-5:30" },
	{ "Asia/Krasnoyarsk", "KRAT-8" },
	{ "Asia/Kuala Lumpur", "MYT-8" },
	{ "Asia/Kuching", "MYT-8" },
	{ "Asia/Kuwait", "AST-3" },
	{ "Asia/Macau", "CST-8" },
	{ "Asia/Magadan", "MAGT-12" },
	{ "Asia/Makassar", "CIT-8" },
	{ "Asia/Manila", "PHT-8" },
	{ "Asia/Muscat", "GST-4" },
	{ "Asia/Nicosia", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Asia/Novokuznetsk", "NOVT-7" },
	{ "Asia/Novosibirsk", "NOVT-7" },
	{ "Asia/Omsk", "OMST-7" },
	{ "Asia/Oral", "ORAT-5" },
	{ "Asia/Phnom Penh", "ICT-7" },
	{ "Asia/Pontianak", "WIT-7" },
	{ "Asia/Pyongyang", "KST-9" },
	{ "Asia/Qatar", "AST-3" },
	{ "Asia/Qyzylorda", "QYZT-6" },
	{ "Asia/Rangoon", "MMT-6:30" },
	{ "Asia/Riyadh", "AST-3" },
	{ "Asia/Sakhalin", "SAKT-11" },
	{ "Asia/Samarkand", "UZT-5" },
	{ "Asia/Seoul", "KST-9" },
	{ "Asia/Shanghai", "CST-8" },
	{ "Asia/Singapore", "SGT-8" },
	{ "Asia/Taipei", "CST-8" },
	{ "Asia/Tashkent", "UZT-5" },
	{ "Asia/Tbilisi", "GET-4" },
	{ "Asia/Thimphu", "BTT-6" },
	{ "Asia/Tokyo", "JST-9" },
	{ "Asia/Ulaanbaatar", "ULAT-8" },
	{ "Asia/Urumqi", "CST-8" },
	{ "Asia/Vientiane", "ICT-7" },
	{ "Asia/Vladivostok", "VLAT-11" },
	{ "Asia/Yakutsk", "YAKT-10" },
	{ "Asia/Yekaterinburg", "YEKT-6" },
	{ "Asia/Yerevan", "AMT-4AMST,M3.5.0,M10.5.0/3" },
	{ "Atlantic/Azores", "AZOT1AZOST,M3.5.0/0,M10.5.0/1" },
	{ "Atlantic/Bermuda", "AST4ADT,M3.2.0,M11.1.0" },
	{ "Atlantic/Canary", "WET0WEST,M3.5.0/1,M10.5.0" },
	{ "Atlantic/Cape Verde", "CVT1" },
	{ "Atlantic/Faroe", "WET0WEST,M3.5.0/1,M10.5.0" },
	{ "Atlantic/Madeira", "WET0WEST,M3.5.0/1,M10.5.0" },
	{ "Atlantic/Reykjavik", "GMT0" },
	{ "Atlantic/South Georgia", "GST2" },
	{ "Atlantic/St Helena", "GMT0" },
	{ "Atlantic/Stanley", "FKT4FKST,M9.1.0,M4.3.0" },
	{ "Australia/Adelaide", "CST-9:30CST,M10.1.0,M4.1.0/3" },
	{ "Australia/Brisbane", "EST-10" },
	{ "Australia/Broken Hill", "CST-9:30CST,M10.1.0,M4.1.0/3" },
	{ "Australia/Currie", "EST-10EST,M10.1.0,M4.1.0/3" },
	{ "Australia/Darwin", "CST-9:30" },
	{ "Australia/Eucla", "CWST-8:45" },
	{ "Australia/Hobart", "EST-10EST,M10.1.0,M4.1.0/3" },
	{ "Australia/Lindeman", "EST-10" },
	{ "Australia/Lord Howe", "LHST-10:30LHST-11,M10.1.0,M4.1.0" },
	{ "Australia/Melbourne", "EST-10EST,M10.1.0,M4.1.0/3" },
	{ "Australia/Perth", "WST-8" },
	{ "Australia/Sydney", "EST-10EST,M10.1.0,M4.1.0/3" },
	{ "Europe/Amsterdam", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Andorra", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Athens", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Belgrade", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Berlin", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Bratislava", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Brussels", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Bucharest", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Budapest", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Chisinau", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Copenhagen", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Dublin", "GMT0IST,M3.5.0/1,M10.5.0" },
	{ "Europe/Gibraltar", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Guernsey", "GMT0BST,M3.5.0/1,M10.5.0" },
	{ "Europe/Helsinki", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Isle of Man", "GMT0BST,M3.5.0/1,M10.5.0" },
	{ "Europe/Istanbul", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Jersey", "GMT0BST,M3.5.0/1,M10.5.0" },
	{ "Europe/Kaliningrad", "FET-3" },
	{ "Europe/Kiev", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Lisbon", "WET0WEST,M3.5.0/1,M10.5.0" },
	{ "Europe/Ljubljana", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/London", "GMT0BST,M3.5.0/1,M10.5.0" },
	{ "Europe/Luxembourg", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Madrid", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Malta", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Mariehamn", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Minsk", "FET-3" },
	{ "Europe/Monaco", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Moscow", "MSK-4" },
	{ "Europe/Oslo", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Paris", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Podgorica", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Prague", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Riga", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Rome", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Samara", "SAMT-4" },
	{ "Europe/San Marino", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Sarajevo", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Simferopol", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Skopje", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Sofia", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Stockholm", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Tallinn", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Tirane", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Uzhgorod", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Vaduz", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Vatican", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Vienna", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Vilnius", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Volgograd", "VOLT-4" },
	{ "Europe/Warsaw", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Zagreb", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Europe/Zaporozhye", "EET-2EEST,M3.5.0/3,M10.5.0/4" },
	{ "Europe/Zurich", "CET-1CEST,M3.5.0,M10.5.0/3" },
	{ "Indian/Antananarivo", "EAT-3" },
	{ "Indian/Chagos", "IOT-6" },
	{ "Indian/Christmas", "CXT-7" },
	{ "Indian/Cocos", "CCT-6:30" },
	{ "Indian/Comoro", "EAT-3" },
	{ "Indian/Kerguelen", "TFT-5" },
	{ "Indian/Mahe", "SCT-4" },
	{ "Indian/Maldives", "MVT-5" },
	{ "Indian/Mauritius", "MUT-4" },
	{ "Indian/Mayotte", "EAT-3" },
	{ "Indian/Reunion", "RET-4" },
	{ "Pacific/Apia", "WST-13" },
	{ "Pacific/Auckland", "NZST-12NZDT,M9.5.0,M4.1.0/3" },
	{ "Pacific/Chatham", "CHAST-12:45CHADT,M9.5.0/2:45,M4.1.0/3:45" },
	{ "Pacific/Chuuk", "CHUT-10" },
	{ "Pacific/Efate", "VUT-11" },
	{ "Pacific/Enderbury", "PHOT-13" },
	{ "Pacific/Fakaofo", "TKT10" },
	{ "Pacific/Fiji", "FJT-12" },
	{ "Pacific/Funafuti", "TVT-12" },
	{ "Pacific/Galapagos", "GALT6" },
	{ "Pacific/Gambier", "GAMT9" },
	{ "Pacific/Guadalcanal", "SBT-11" },
	{ "Pacific/Guam", "ChST-10" },
	{ "Pacific/Honolulu", "HST10" },
	{ "Pacific/Johnston", "HST10" },
	{ "Pacific/Kiritimati", "LINT-14" },
	{ "Pacific/Kosrae", "KOST-11" },
	{ "Pacific/Kwajalein", "MHT-12" },
	{ "Pacific/Majuro", "MHT-12" },
	{ "Pacific/Marquesas", "MART9:30" },
	{ "Pacific/Midway", "SST11" },
	{ "Pacific/Nauru", "NRT-12" },
	{ "Pacific/Niue", "NUT11" },
	{ "Pacific/Norfolk", "NFT-11:30" },
	{ "Pacific/Noumea", "NCT-11" },
	{ "Pacific/Pago Pago", "SST11" },
	{ "Pacific/Palau", "PWT-9" },
	{ "Pacific/Pitcairn", "PST8" },
	{ "Pacific/Pohnpei", "PONT-11" },
	{ "Pacific/Port Moresby", "PGT-10" },
	{ "Pacific/Rarotonga", "CKT10" },
	{ "Pacific/Saipan", "ChST-10" },
	{ "Pacific/Tahiti", "TAHT10" },
	{ "Pacific/Tarawa", "GILT-12" },
	{ "Pacific/Tongatapu", "TOT-13" },
	{ "Pacific/Wake", "WAKT-12" },
	{ "Pacific/Wallis", "WFT-12" },
    { NULL, NULL},
};

char *get_timezone(const char *zonename)
{
    int i;
	if(zonename == NULL)
		goto exit;
    for(i = 0; TZ[i].zname; i++)
    {
        if(0 == strcmp(TZ[i].zname, zonename))
            return (char *)TZ[i].tzone;
    }
exit:
    return NULL;
}

int get_timezone_hour(void) {
    time_t t = time(NULL);
    struct tm lt = {0};
    localtime_r(&t, &lt);

    // timezone 偏移（秒），东区为负，西区为正
    long offset = lt.tm_gmtoff;

    // 转换成小时
    return (int)(offset / 3600);
}

int get_zonename_list(const char *zlist[], size_t zlsize)
{
	int i = 0;
	if(zlist == NULL)
		goto exit;
	for(i = 0; (TZ[i].zname && (i < zlsize)); i++)
	{
		zlist[i] = TZ[i].zname;
	}
exit:	
	return i;
}

int get_ntp(ntpinfo_t *ntp)
{
	int ret = 0;
	get_date_time(ntp->date, sizeof(ntp->date));
	uci_get_value("system.ntp.enabled", ntp->enable);
	uci_get_value("system.ntp.server",  ntp->server);	
	uci_get_value("system.@system[0].zonename", ntp->zonename);
	uci_get_value("system.@system[0].timezone", ntp->timezone);
	//strcat(ntp->zonename, ",");
	//strcat(ntp->zonename, ntp->timezone);
	return ret;	
}


int check_set_ntp(ntpinfo_t *ntp)
{
	int ret = -1;
	char *tzn = NULL, *znn = NULL;

	if(NULL != (tzn = strchr(ntp->zonename, ',')))
		*tzn++ = '\0';
	if(NULL == (znn = get_timezone(ntp->zonename)))
		goto exit;
	safe_strcpy(ntp->timezone, znn);
	if(ntp->enable){
		if(str_yes_null(ntp->server))
			goto exit;
	}
	ret = 0;
exit:
	return ret;
}

int set_ntp(ntpinfo_t *ntp)
{
	int ret = -1;
	char cmd[BUF_64] = {0};
	char *tzn = NULL;

	if(check_set_ntp(ntp))
	{
		LOG(DLOG_ERR, "check_set_ntp params error!");
		goto exit;
	}

	uci_set_value("system.ntp.enabled", ntp->enable, false);
	uci_set_value("system.ntp.server",      "", false);
	uci_set_list_value("system.ntp.server", ntp->server, " ", false);

	uci_set_value("system.@system[0].zonename", ntp->zonename, false);
	uci_set_value("system.@system[0].timezone", ntp->timezone, false);
	snprintf(cmd, sizeof(cmd), "echo %s>/etc/TZ", ntp->timezone);
	safe_system(cmd, 1);
	
    uci_commit_config("system");
	ret = 0;
	
exit:
	return ret;
}


int set_ntp_ac364(ntpinfo_t *ntp)
{
	int ret = -1;
	char cmd[BUF_64] = {0};
	
	if(check_set_ntp(ntp))
	{
		LOG(DLOG_ERR, "check_set_ntp params error!");
		goto exit;
	}
	uci_set_value("system.ntp.enabled", ntp->enable ? "1" : "0", false);
	uci_set_value("system.ntp.server",      "", false);
	uci_set_list_value("system.ntp.server", ntp->server, " ", false);

	uci_set_value("system.@system[0].zonename", ntp->zonename, false);
	uci_set_value("system.@system[0].timezone", ntp->timezone, false);
	snprintf(cmd, sizeof(cmd), "echo %s>/etc/TZ && date -k", ntp->timezone);
	safe_system(cmd, 1);
	
    uci_commit_config("system");
	ret = 0;
	
exit:
	return ret;
}

int sync_time(ntpinfo_t *ntp)
{
	int ret = 0;
	char value[BUF_64] = {0};
	uci_get_value("system.ntp.enabled", value);
	if (str_not_null(ntp->systime) && !atoi(value)) {
		set_date_time(ntp->systime);
		safe_system("/etc/init.d/bleserve restart", 1);
	}	
	return ret;
}

int check_set_reboot(reboot_t *rbt)
{
	int ret = -1;
	if(rbt->autoreboot) {
		if(safe_strcmp(rbt->schedule, "daily") && safe_strcmp(rbt->schedule, "weekly") && safe_strcmp(rbt->schedule, "monthly"))
			goto exit;
		if(rbt->month < 1 || rbt->month > 32)
			goto exit;
		if(rbt->week < 0 || rbt->week > 6)
			goto exit;
		if (string_match(rbt->time, TIME_HM_PATTERN)) {
	        LOG(DLOG_ERR, "invalid time format:%s", rbt->time);
	        goto exit;
	    }		
	}
		
	ret = 0;
exit:
	return ret;
}

int set_reboot(reboot_t *rbt)
{
	int ret = -1;
	char *p = NULL;
	char value[BUF_64] = {0};
	char command[BUF_64] = {0};
	
	if(check_set_reboot(rbt))
	{
		LOG(DLOG_ERR, "check_set_reboot params error!");
		goto exit;
	}
	uci_set_value("system.autorbt.enable", rbt->autoreboot ? "1" : "0", false);
	if(rbt->autoreboot) {
	    if(NULL == (p = strchr(rbt->time,':')))
		{
			LOG(DLOG_ERR, "set_reboot invalid time[%s].", rbt->time);
			goto exit;
	    }
		*p++ = 0; 
		uci_set_value("system.autorbt.hour", rbt->time, false);	
		uci_set_value("system.autorbt.minute", p, false);		
		
		uci_set_value("system.autorbt.schedule", rbt->schedule, false);	
		sprintf(value, "%d", rbt->month);
		uci_set_value("system.autorbt.month", value, false);	
		sprintf(value, "%d", rbt->week);
		uci_set_value("system.autorbt.week", value, false);	
		safe_system("sed -i /reboot/d /etc/crontabs/root", 1);

		if(!safe_strcmp(rbt->schedule, "weekly")) {
			sprintf(command, "echo \"%d %d * * %d /sbin/reboot\" >> /etc/crontabs/root", atoi(p), atoi(rbt->time), rbt->week);
		} else if(!safe_strcmp(rbt->schedule, "monthly")) {
			if(rbt->month < 32)
				sprintf(command, "echo \"%d %d %d * * /sbin/reboot\" >> /etc/crontabs/root", atoi(p), atoi(rbt->time), rbt->month);
			else
				sprintf(command, "echo \"%d %d 28-31 * * /sbin/lastday_reboot\" >> /etc/crontabs/root", atoi(p), atoi(rbt->time));
		} else {
			sprintf(command, "echo \"%d %d * * * /sbin/reboot\" >> /etc/crontabs/root", atoi(p), atoi(rbt->time));
		}
        safe_system(command, 1);		
	}else {
		safe_system("sed -i /reboot/d /etc/crontabs/root", 1);
	}
	safe_system("/etc/init.d/cron restart", 1);
	uci_commit_config("system");
	ret = 0;
exit:	
	return ret;
}

int get_reboot(reboot_t *rbt)
{
	int ret = 0;
	char value[BUF_8] = {0};
	char hour[BUF_8] = {0};
	char minute[BUF_8] = {0};

	uci_get_value("system.autorbt.month", value);
	rbt->month = !atoi(value) ? 1 : atoi(value);
	uci_get_value("system.autorbt.week", value);
	rbt->week = atoi(value);
	uci_get_value("system.autorbt.hour", hour);	
	uci_get_value("system.autorbt.minute", minute);		
	uci_get_value("system.autorbt.enable", value);
	rbt->autoreboot = atoi(value);
	uci_get_value("system.autorbt.schedule", rbt->schedule);
	if(str_yes_null(rbt->schedule))
		sprintf(rbt->schedule, "daily");
	sprintf(rbt->time, "%02d:%02d", atoi(hour), atoi(minute));
	return ret;
}

int get_led(led_t *led)
{
	int ret = 0;
	char value[BUF_8] = {0};
	//uci_get_value("system.sysled.sd", value);
	//led->sd = atoi(value);
	uci_get_value("system.sysled.ble", value);
	led->ble = atoi(value);
	uci_get_value("system.sysled.wifi", value);
	led->wifi = atoi(value);
	uci_get_value("system.sysled.lte", value);
	led->lte = atoi(value);
	uci_get_value("system.sysled.sys", value);
	led->sys = atoi(value);

	return ret;
}

int check_set_led(led_t *led)
{
	int ret = -1;
	//if(led->sd != 0 && led->sd != 1) 
//        goto exit;
	if(led->ble != 0 && led->ble != 1) 
        goto exit;
	if(led->wifi != 0 && led->wifi != 1) 
        goto exit;
	if(led->lte != 0 && led->lte != 1) 
        goto exit;
	if(led->sys != 0 && led->sys != 1) 
        goto exit;

	ret = 0;
exit:
	return ret;
}

int set_led(led_t *led)
{
	int ret = -1;
	if(check_set_led(led))
	{
		LOG(DLOG_ERR, "check_set_led params error!");
		goto exit;
	}
	//uci_set_value("system.sysled.sd", led->sd ? "1" : "0", false);
	uci_set_value("system.sysled.ble", led->ble ? "1" : "0", false);
	uci_set_value("system.sysled.wifi", led->wifi ? "1" : "0", false);
	uci_set_value("system.sysled.lte", led->lte ? "1" : "0", false);
	uci_set_value("system.sysled.sys", led->sys ? "1" : "0", false);

	uci_commit_config("system");
	ret = 0;
exit:	
	return ret;
}

int is_valid_config(char *file_name)
{
	unsigned char buf[32] = {0};
	int num_bytes = 0;
	
	FILE *fp = fopen(file_name, "rb+");
	if (!fp) {
		printf("open file error.\n");
		return -1;
	}
   	num_bytes = fread(buf, 1, 4, fp);
	fclose(fp);
	
	if ((num_bytes == 4) \
		&& (buf[0] == 0x1f 
		&& buf[1] == 0x8B
		&& buf[2] == 0x08
		&& buf[3] == 0x00)) {
		return 0;
	}
	
	return -1;
}

void delay_reboot(void)
{
    safe_system("sleep 1 && reboot &", 1);	
}

void enable_gui(bool value){
	uci_set_value("system.@system[0].disgui", value ? "0" : "1", false);
	uci_commit_config("system");
}

void restart_gui(void){
	safe_system("/etc/init.d/goahead restart", 1);
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */
