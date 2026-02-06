#include "bleserve.h"
#include <signal.h>
#include <time.h>
#include <sys/time.h>
#include <sys/prctl.h>




bleserve_t syscfg = {0};


int load_bleconf(bleserve_t *bt)
{
	st_lwbt *lwbt = &bt->lwbt;
	char value[BUF_64] = {0};
    char tmp_str[BUF_64] = {0};
    char tmp_value[BUF_2048] = {0};
	lwbt_config *config = &lwbt->config;

	uci_get_value("bleserve.blescan.phytype",   value);
	config->phytype = atoi(value);	
	uci_get_value("bleserve.blescan.activescan",   value);
	config->activescan = atoi(value);

	return 0;
}






static int load_config(bleserve_t *bt)
{
	int ret = 0;
	char value[BUF_32] = {0};
	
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
    sem_unlink("/uart_sem2");
    sem_unlink("/blescan_process_sem2");
    if(SEM_FAILED == (lwbt->uart_rxsem = sem_open("/uart_sem2", O_CREAT, 0644, 0)))
	{
		LOG(DLOG_ERR, "Open semaphore failed. Name: %s, Reason: %s", "/uart_sem2", strerror(errno));
		Err_Goto(ret, -1, exit);
	}
    if(SEM_FAILED == (lwbt->blescan_process_sem = sem_open("/blescan_process_sem2", O_CREAT, 0644, 0)))
	{
		LOG(DLOG_ERR, "Open semaphore failed. Name: %s, Reason: %s", "/blescan_process_sem2", strerror(errno));
		Err_Goto(ret, -1, exit);
	}
    
    lwbt->ble_socket_fd = socket(AF_UNIX, SOCK_DGRAM, 0);
    if (lwbt->ble_socket_fd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&lwbt->server_addr, 0, sizeof(lwbt->server_addr));
    lwbt->server_addr.sun_family = AF_UNIX;
    strncpy(lwbt->server_addr.sun_path, BLE2_SOCKET_PATH, sizeof(lwbt->server_addr.sun_path) - 1);
    
    syscfg.running_flag = 1;
        

    ble_init();
    ble_scan_reg_cb(ble_scan_data_fifo_in);
	scan_combine_init(scan_combine_data_deal);
    ble_scan_switch_process();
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
    if(lwbt->blescan_process_sem)
    {
        sem_close(lwbt->blescan_process_sem);
        lwbt->blescan_process_sem = NULL;
    }
    safe_close(lwbt->uart_fd);
    safe_close(lwbt->ble_socket_fd);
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


void send_data2bleserve(void)
{
	st_lwbt *lwbt = &syscfg.lwbt;
   
	prctl(PR_SET_NAME, "send_data2bleserve");
	while(syscfg.running_flag)
	{
		sem_wait(lwbt->blescan_process_sem);
        scan_combine_process();
        scan_data_fifo_out();
    }
	
}


int start_service(bleserve_t *bt)
{
	int i, ret = -1;
	
    if (pthread_create(&bt->tid_send_ble2, NULL, (void *)send_data2bleserve, NULL) != 0) {
        perror("pthread_create sl_ble_uart_recv_deal failed");
        return;
    }

    
	ret = 0;
exit:
	return ret;
}




int loop_service(bleserve_t *bt)
{
	int i = 0;
	int ret = -1;
	st_lwbt *lwbt = &bt->lwbt;
    pthread_join(bt->tid_uart_rcv, NULL);
    pthread_join(bt->tid_ble_deal, NULL);
    pthread_join(bt->tid_send_ble2, NULL);

	ret = 0;
exit:
	return ret;
}

int wait_firstboot_ntp(bleserve_t *bt)
{
#define WAIT_NTP_TIMES  20
	int i = 0;
	st_lwbt *lwbt = &bt->lwbt;	
	
	if(lwbt->synctick)
		goto exit;


	for(i = 0; i < WAIT_NTP_TIMES; i++){
		if(0 == access("/var/run/ntpd.done", F_OK)){
			lwbt->synctick = 1;
			LOG(DLOG_NOTICE, "Wait ntpd sync done, wait times=%d...\n", i);
			break;
		}else{
			LOG(DLOG_INFO, "wait ntpd sync, wait times=%d...\n", i);
			sleep(1);
		}
	}
	if(i == WAIT_NTP_TIMES){
		LOG(DLOG_NOTICE, "ntpd retry %d times and unsync time...\n", i);
	}
exit:	
	return 0;
}

int wait_get_blemac(  )
{
#define WAIT_WAN_TIMES  5

	int i = 0;
	for(i = 0; i < WAIT_WAN_TIMES; i++){
		if(0 == access(BLE_MAC_PATH1, F_OK) && 0 == access(BLE_VERSION_PATH1, F_OK)){
 			LOG(DLOG_NOTICE, "bletools get ble1 info successed..\n");
			break;
		}else{
			LOG(DLOG_INFO, "wait bletools get ble1 mac, wait times=%d...\n", i);
            safe_system("/usr/bin/bletools 1 get_ble_info", 1);
			sleep(1);
		}
	}
	return 0;
}

int main(int argc, char *argv[])
{
	int ret = 0;
	char ipaddr[BUF_256] = {0};
	char value[BUF_32] = {0};
	LOG(DLOG_NOTICE, "%s start...\n", argv[0]); 
	sprintf(value, "%d", getpid());
	w_file("/var/run/bleserve.pid", "w", value); 

	while(get_ip_addr("br-lan", ipaddr))
	{
		LOG(DLOG_INFO, "network has not completed...\n");
		sleep(2);
	}
    if(0 != (ret = wait_get_blemac()))
	{
		LOG(DLOG_ERR, "wait_get_blemac error\n");
		goto exit;
	}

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

    
	if(0 != (ret = start_service(&syscfg)))
	{
		LOG(DLOG_ERR, "start_service error\n");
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

