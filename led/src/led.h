#ifdef __cplusplus
#if __cplusplus
    extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */
#ifndef __LED_H__
#define __LED_H__

#include <shm.h>
#include <common.h>
#include <wifi.h>
#include <iface.h>
#include <system.h>
#include <uci_cmd.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/ioctl.h>

#define LED_CONFIG_FILE "/etc/config/system"
typedef struct{
	time_t ctime;
	int enable;
	int autooff;
	int offstart;
	int offend;
}cfg_led;

typedef enum{
	eth_mask = 0x1,
	wifi_mask = 0x2,
	lte_mask = 0x4
}NET_MASK;
	
typedef enum{
	NOT_LTE = 0,  	//0 --非lte型号
	LTE_OK = 1,   	//1 --lte型号且ok 
	LTE_NO_SIM = 2, //2 --lte型号,模块加载成功未检测sim卡
	LTE_NO_NET = 3, //3 --lte型号,模块加载成功上网不成功
	LTE_ERR = 4     //4 --lte型号,模块加载失败
}LTE_STATUS_T;

#endif /*__LED_H__*/
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */
