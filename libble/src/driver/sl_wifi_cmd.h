#ifndef __SL__WIFI__CMD__H__
#define __SL__WIFI__CMD__H__

#include <stdio.h>
#include <stdint.h>
#include "esp_struct.h"
#include "sl_esp_wifi_types.h"





/*
SL_FUNC_SYS + flag: minor func
*/
typedef enum {

	SL_WIFI_SET_PROMISCUOUS	= 0,
	SL_WIFI_GET_PROMISCUOUS,
	SL_WIFI_SET_CHANNEL,
	SL_WIFI_GET_CHANNEL,
} sl_wifi_list_t;
typedef enum {
	SL_WIFI_SNIFFER_EVENT,  //wifi_sniffer_event_data_t
} sl_wifi_event_list_t;

typedef void (*SL_WIFI_EVENT_CALLBACK)(sl_wifi_event_list_t /*cmd*/, uint8_t * /*buf */,uint16_t /*len*/);


typedef struct 
{
	uint8_t mac[6];
	uint8_t channel;
	int8_t	rssi;
	uint8_t ssid_len;
	char	ssid[];
}wifi_sniffer_event_data_t;

esp_err_t sl_wifi_set_promiscuous(bool en);
esp_err_t sl_wifi_get_promiscuous(bool *en);
esp_err_t sl_wifi_set_channel(uint8_t primary,wifi_second_chan_t second);
esp_err_t sl_wifi_get_channel(uint8_t *primary,wifi_second_chan_t *second);







void sl_wifi_event_reg_cb(SL_WIFI_EVENT_CALLBACK sys_cb);
uint8_t sl_cmd_wifi_event(sl_wifi_event_list_t cmd, uint8_t *buf, uint16_t len);
void sl_cmd_wifi_prase(sl_wifi_list_t cmd, uint8_t *buf, uint16_t len);

#endif
