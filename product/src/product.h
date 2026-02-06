#ifdef __cplusplus
#if __cplusplus
    extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */
#ifndef __PRODUCT_H__
#define __PRODUCT_H__

#include <msg.h>
#include <common.h>
#include <system.h>
#include <uci_cmd.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/ioctl.h>
//#include <linux/autoconf.h>


#define GPIO_DEV        "/dev/gpio"
#define TEST_TIME       3
#define ETH_TESTIP      "192.168.100.1"
#define USB_TFILE       "moko.txt"
#define BLE_MASTER      "AT\r\n"
#define BTN_TFILE       "/tmp/.btntest"
#define WAN_IFACE     "eth0.1"
#define WAN_IPADDR     "192.168.100.10"
#define WAN_NETMASK     "255.255.255.0"
typedef struct cData {
    uint16_t seq; 
    uint8_t  data[0];
} S_CDATA;

typedef enum {
	ALL_OK = 0,
	WIFI_ERR = 0x1,
	ETH_ERR = 0x2,
	SIM_ERR = 0x4,
	BTN_ERR = 0x8,
	TF_ERR = 0x10,	
	LED_ERR = 0x20,
	WIFI_24G_RSSI_ERR = 0x40,
	WIFI_5G_RSSI_ERR = 0x80,
}T_RET;
#endif /*__PRODUCT_H__*/
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */
