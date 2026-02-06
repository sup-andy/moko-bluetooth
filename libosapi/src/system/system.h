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
# Version     | Name             |Date           |Description
# ------------|------------------|---------------|-------------------
#  1.0.1      |lichuanhe         |2019-3-5       |Trial Version
#
*************************************************************************/


#ifndef __SYSTEM_H__
#define __SYSTEM_H__

/******************************************************************************
 *                               INCLUDES                                     *
 ******************************************************************************/

#include <unistd.h>  
#include <stdio.h> 
#include <stdlib.h>
#include <string.h>  
#include <syslog.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <dirent.h> 
#include <termios.h>

#include "common.h"
#include "uci_cmd.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */

#define GPIO_DEV        "/dev/gpio"

#define UART_DEV_PATH0      "/dev/ttyCH343USB0"
#define UART_DEV_PATH1      "/dev/ttyCH343USB1"
#define UART_SPEED          921600

#define BLE_MAC_PATH0       "/var/state/ble0_mac"
#define BLE_MAC_PATH1       "/var/state/ble1_mac"
#define BLE_VERSION_PATH0   "/var/state/ble0_version"
#define BLE_VERSION_PATH1   "/var/state/ble1_version"

#define LTE_IMEI_PATH      "/tmp/lte/imsi"
#define LTE_ICCID_PATH      "/tmp/lte/iccid"
#define LTE_CSQ_PATH      "/tmp/lte/csq"


#define DISSERVER       "/tmp/state/server_lost"


#define HFS_PATH "/tmp/hfs"
#define BLE_FW_PATH "ble_fw"


typedef enum{
	DISABLE_LED = 0,		
	ENABLE_LED = 1,
	ACTION_LED = 2,	
}LED_SWITCH_TYPE;

#define LED_PARAM_NULL	0

typedef enum{
	ACTION_LED_COLOR = 0,
	ACTION_LED_BLINK = 1,
	ACTION_LED_BLOCK_BLINK = 2,
}LED_ACTION_TYPE;

typedef enum{
	LED_COLOR_KEEP = 0,
	LED_COLOR_RED = 1,
	LED_COLOR_YELLOW = 2,
	LED_COLOR_BLUE = 3,
	LED_COLOR_GREEN = 4,
	LED_COLOR_PURPLE = 5,
	INTER_LED_COLOR_NOBLINK = 0x80,
	LED_COLOR_NOBLINK_RED = INTER_LED_COLOR_NOBLINK | LED_COLOR_RED,
	LED_COLOR_NOBLINK_YELLOW = INTER_LED_COLOR_NOBLINK | LED_COLOR_YELLOW,
	LED_COLOR_NOBLINK_BLUE = INTER_LED_COLOR_NOBLINK | LED_COLOR_BLUE,
	LED_COLOR_NOBLINK_GREEN = INTER_LED_COLOR_NOBLINK | LED_COLOR_GREEN,
	LED_COLOR_NOBLINK_PURPLE = INTER_LED_COLOR_NOBLINK | LED_COLOR_PURPLE,
}LED_COLOR_TYPE;

typedef enum{
	STOP_BLINK = 0,
	SHORT_BLINK = 1,
	LONG_BLINK = 2,
	STABLE_BLINK = 3,
	KEEPPRE_BLINK = 4,
	INTER_STOP_BLINK_ALWAYS = 5,
	INTER_RECOVER_BLINK = 6,	
}LED_BLINK_TYPE;

typedef struct 
{
	char model [BUF_32];
    char access [BUF_32];
	char ssid[BUF_64];
	char macaddr[MAC_STR_LEN];
    char macaddr5g[MAC_STR_LEN];
    char blemac [BUF_64];
	char lte_imei [BUF_64];
	char lte_iccid [BUF_64];
    int sd_status;
    char version [BUF_64];
    char hwversion [BUF_64];
	char bleversion [BUF_64];
	char localtime [BUF_64];	
	char uptime [BUF_64];
	int cputemp;
	char cpuinfo [BUF_16];
	char meminfo [BUF_64];
}sysinfo_t;

typedef struct
{
	int cpu;
    int mem;
}system_t;

typedef struct{
    char enable[BUF_8];
	char server[1024];
	char zonename[BUF_64];
	char timezone[BUF_64];
	char date[BUF_32];
	char time[BUF_32];
	char systime[BUF_32];
}ntpinfo_t;


typedef struct{
	int     autoreboot;
	char    schedule[BUF_32];
	int		month;
	int    	week;
	char    time[BUF_8];
}reboot_t;

typedef struct{
	int    ble;
	int    wifi;
	int    lte;
    int    sys;
}led_t;

/******************************************************************************
 *                                 MACRO                                      *
 ******************************************************************************/

/******************************************************************************
 *                               FUNCTION                                     *
 ******************************************************************************/
/*******************************************************************************
 * Function:
 *    long get_system_uptime(void)
 * Description:
 *    get system uptime
 * Parameters:
 *    void      
 * Returns:
 *    the uptime.
 *******************************************************************************/
long get_system_uptime(void);
void getuptimeofday(struct timeval *tv);

/*******************************************************************************
 * Function:
 *    apply_system_restore(void)
 * Description:
 *    Set system restore
 * Parameters:
 *    void
 * Returns:
 *    0,success;others,err.
 *******************************************************************************/
int apply_system_restore(void);
		
/*******************************************************************************
 * Function:
 *    int apply_ntpd_restart(void)
 * Description:
 *    Set Clocksync
 * Parameters:
 *    void
 * Returns:
 *    0,success;others,err.
 *******************************************************************************/
int apply_ntpd_restart(void);

/*******************************************************************************
 * Function:
 *    int apply_system_upgrade(const char *firmware, int savecfg)
 * Description:
 *    Upgrade system 
 * Parameters:
 *    firmware      (IN)firmware info
 *    savecfg       (IN)save config 
 * Returns:
 *    0,success;others,err.
 *******************************************************************************/
int apply_system_upgrade(const char *firmware, int savecfg);

/*******************************************************************************
 * Function:
 *    int apply_system_reboot(void)
 * Description:
 *    Reboot system 
 * Parameters:
 *    void      
 * Returns:
 *    0,success;others,err.
 *******************************************************************************/
int apply_system_reboot(void);
int open_uart(const char *dev,int nSpeed, int nBits, char nEvent, int nStop);
int write_pid(char *pidpath);
void gpio_set_led(int on, int blinks, int sys, int net, int ser);
time_t get_modtime(const char *path);


char *get_timezone(const char *zonename);
int get_zonename_list(const char *zlist[], size_t zlsize);

int get_ntp(ntpinfo_t *ntp);

int set_ntp(ntpinfo_t *ntp);

int sync_time(ntpinfo_t *ntp);

int get_memratio(void);

uint8_t *get_gwmac(void);

int is_valid_config(char *file_name);
void delay_reboot(void);
int m_gettimeofday(struct timeval *tv, struct timezone *tz);
void str_date_time(char *datetime, size_t sd, time_t t);
void str_date_mtime(bool local_time, char *datetime, size_t sd, struct timeval *tv);
void get_timezone_hour_min(int tz_minuteswest, int8_t *tzhour, uint8_t *tzmin);
void enable_gui(bool value);
void restart_gui(void);
int cpuinfo_cb(system_t *sys);
void meminfo_cb(system_t *sys);
int get_memfree(void);





#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* __SYSTEM_H__ */
