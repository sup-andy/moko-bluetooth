#include "bleserve.h"
#include <signal.h>
#include <time.h>
#include <sys/time.h>
#include <sys/prctl.h>


#define MAC_FILTER_FILE  "/tmp/mac_filter"

#define UART_SEM0  "/uart_sem10"
#define UART_SEM1  "/uart_sem11"

#define BLESCAN_PROCESS_SEM0 "blescan_process_sem10"
#define BLESCAN_PROCESS_SEM1 "blescan_process_sem11"

#define BLE_ADV_UUID "12340000000000000000000000001234"


int run_time;
char *uart_path = NULL;
char mac_str[BUF_64] = {0};
char mac_filter_str[BUF_128] = {0};
char *gpio_no = NULL;

char *uart_sem = NULL;
char *blescan_process_sem = NULL;


bleserve_t syscfg = {0};


int load_bleconf(bleserve_t *bt)
{
	st_lwbt *lwbt = &bt->lwbt;
	char value[BUF_64] = {0};
    char tmp_str[BUF_64] = {0};
    char tmp_value[BUF_2048] = {0};
	lwbt_config *config = &lwbt->config;
    ble_ibeacon_adv_t *adv = &lwbt->ble_adv;
    

	uci_get_value("bleserve.blescan.phytype",   value);
	config->phytype = atoi(value);	
	uci_get_value("bleserve.blescan.activescan",   value);
	config->activescan = atoi(value);


	strtohex(adv->uuid, BLE_ADV_UUID, strlen(BLE_ADV_UUID));
    adv->minor = 10;
    adv->major = 20;
    adv->rssi_1m = -59;
    adv->adv_interval = 1;
    adv->tx_power_seq = 9;
    
	return 0;
}






static int load_config(bleserve_t *bt)
{
	int ret = 0;
	char value[BUF_32] = {0};
	if(access(MAC_FILTER_FILE, R_OK) == 0)
    {   
        r_file(MAC_FILTER_FILE, mac_filter_str);
    }
    else
    {
        printf("Please provide the MAC filtering rules\n");
        Err_Goto(ret, -1, exit);
    }
	if(0 != (ret = load_bleconf(bt)))
		Err_Goto(ret, -1, exit);
#if 0	
	if(0 != (ret = load_custconf(bt)))
		Err_Goto(ret, -1, exit);
#endif	
exit:
	return ret;
	
}

int init_lwbt(st_lwbt *lwbt)
{
    int ret = 0;
    sem_unlink(uart_sem);
    sem_unlink(blescan_process_sem);
    if(SEM_FAILED == (lwbt->uart_rxsem = sem_open(uart_sem, O_CREAT, 0644, 0)))
	{
		LOG(DLOG_ERR, "Open semaphore failed. Name: %s, Reason: %s", uart_sem, strerror(errno));
		Err_Goto(ret, -1, exit);
	}
    syscfg.running_flag = 1;
        
    ble_init();
    ble_scan_reg_cb(ble_scan_data_fifo_in);
    ble_scan_switch_process();
    ble_ibeacon_adv(lwbt->ble_adv);
exit:	
    return ret;
}



int init_service(bleserve_t *bt)
{
	int ret = 0;
	st_lwbt *lwbt = &bt->lwbt;	
	
	if(0 != (ret = init_lwbt(lwbt)))
	{
		LOG(DLOG_ERR, "init_lwbt error!");
		Err_Goto(ret, -1, exit);
	}
	

exit:	
	return ret;
}

int stop_lwbt(st_lwbt *lwbt) 
{
    if(lwbt->uart_rxsem)
    {
        sem_close(lwbt->uart_rxsem);
        lwbt->uart_rxsem = NULL;
    }
    safe_close(lwbt->uart_fd);
}


int stop_service(bleserve_t *bt)
{
	int ret = 0;
	st_lwbt *lwbt = &bt->lwbt;
	
	if(0 != (ret = stop_lwbt(lwbt)))
		Err_Goto(ret, -1, exit);
exit:
    return ret;
}




int loop_service(bleserve_t *bt)
{
	int i = 0;
    uint8_t ble_mac[6];
    int ret = get_ble_mac(ble_mac);
    if (ret == 0)
    {
        printf("get ble mac failed\n");
        return 1;
    }
    snprintf(mac_str, sizeof(mac_str), "%02X:%02X:%02X:%02X:%02X:%02X", ble_mac[0], ble_mac[1], ble_mac[2], ble_mac[3], ble_mac[4], ble_mac[5]);
    while (i  < run_time)
    {
        sleep(1);
        i++;
    }
	return 0;
}

int main(int argc, char *argv[])
{
	int ret = 0;
	char ipaddr[BUF_256] = {0};
	char value[BUF_32] = {0};
	LOG(DLOG_NOTICE, "%s start...\n", argv[0]); 
    // 检查参数
    if (argc < 3) {
        printf("Usage: %s <0|1> %s <seconds>\n", argv[0]);
        return ret;
    }
    int module_id = atoi(argv[1]);  // 把 "0"/"1" 转成数字
    if (module_id == 0) {
        uart_path = UART_DEV_PATH0;
        gpio_no = "gpio482";
        uart_sem = UART_SEM0;
        blescan_process_sem = BLESCAN_PROCESS_SEM0;
    } else if (module_id == 1) {
        uart_path = UART_DEV_PATH1;
        gpio_no = "gpio483";
        uart_sem = UART_SEM1;
        blescan_process_sem = BLESCAN_PROCESS_SEM1;
    } else {
        printf("Invalid module id: %s (must be 0 or 1)\n", argv[1]);
        return ret;
    }
    run_time = atoi(argv[2]);  // 把 "0"/"1" 转成数字

	if(0 != (ret = load_config(&syscfg)))
	{
		LOG(DLOG_ERR, "load_config error\n");
		goto exit;
	}
	
	if(0 != (ret = init_service(&syscfg)))
	{
		LOG(DLOG_ERR, "init_service error\n");
		goto exit;
	}
	if(0 != (ret = loop_service(&syscfg)))
	{
		LOG(DLOG_ERR, "loop_service error\n");
		goto exit;
	}
	
    if(0 != (ret = stop_service(&syscfg)))
	{
		LOG(DLOG_ERR, "stop_service error\n");
		goto exit;
	}
	
exit:
	return ret;
}

