#include "ble_user.h"
#include "system_port.h"
#include "bleserve.h"





extern bleserve_t syscfg;
extern char mac_str[BUF_64];
extern char mac_filter_str[BUF_128];

void ble_scan_set_scan_param(bleserve_t syscfg);

/*mac过滤*/
static uint8_t filter_mac_func(uint8_t *mac,char *mac_filter )
{
    
    bool filter = false;
    char MacStrData[BUF_16] = {0};
    
    /*name过滤开关打开,但没有过滤内容,直接默认成功*/
	if( strlen(mac_filter) == 0 )
		return true;

    hex_to_string(MacStrData, mac, 6);
    if( 0 == string_match(MacStrData, mac_filter))
        filter = true;
    return filter;

}

void ble_scan_data_fifo_in(ble_scan_data_t *new_data)
{
    int ret;
    uint8_t *mac;
    char bmac[128] = {0};
	if(new_data==NULL)
		return;
    if(strlen(mac_str )== 0)
		return;
    ret = filter_mac_func(new_data->conn_data.mac, mac_filter_str);
    if(ret)
    {
        mac = new_data->conn_data.mac;
        snprintf(bmac, sizeof(bmac), "%02x%02x%02x%02x%02x%02x", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
        printf("ble[%s]:beacon[%s] rssi %d\n" , mac_str, bmac, new_data->rssi);
    }

}


void  ble_scan_switch_process(void)
{
    ble_scan_set_phy(syscfg.lwbt.config.phytype);
    ble_scan_set_scanmode(syscfg.lwbt.config.activescan);
    ble_scan_set_start();
}


