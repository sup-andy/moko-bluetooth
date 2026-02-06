#include "bleserve.h"
#include <signal.h>
#include <time.h>
#include <sys/time.h>
#include <sys/prctl.h>
#include <stdatomic.h>



atomic_int g_power_lost = 0;

bleserve_t syscfg = {0};
extern scan_beacon_list_t  *scan_root;


int load_bleconf(bleserve_t *bt)
{
	st_lwbt *lwbt = &bt->lwbt;
	st_serv *serv = &bt->serv;	
	char value[BUF_64] = {0};
    char tmp_str[BUF_64] = {0};
    char tmp_value[BUF_2048] = {0};
	lwbt_config *config = &lwbt->config;
    bt->timezone =get_timezone_hour();

	uci_get_value("system.ntp.enabled", value);
	lwbt->synctick = !atoi(value);
	
	uci_get_value("bleserve.blescan.enable", value);
	bt->enable = atoi(value);
	
	uci_get_value("bleserve.blescan.fltrssi",    value);
	if(str_not_null(value))
		config->ble_filter_rule.rssi = atoi(value);
	else 
		config->ble_filter_rule.rssi = -127;


    uci_get_value("bleserve.blescan.fltdup",   value);
    if(0 == safe_strcasecmp(value, "none"))
        config->ble_dup_rule = DUP_FILTER_RULE_NONE;
    else if(0 == safe_strcasecmp(value, "mac"))
        config->ble_dup_rule = DUP_FILTER_RULE_MAC;
    else if(0 == safe_strcasecmp(value, "mac&type"))
        config->ble_dup_rule = DUP_FILTER_RULE_MAC_TYPE;
    else if(0 == safe_strcasecmp(value, "mac&raw"))
        config->ble_dup_rule = DUP_FILTER_RULE_MAC_RAW;
    else
        config->ble_dup_rule = DUP_FILTER_RULE_NONE;

	uci_get_value("bleserve.blescan.fltrule", 	value);
    if(0 == safe_strcasecmp(value, "none"))
        config->ble_filter_rule.relationship = RELATIONSHIP_NONE;
	else if(0 == safe_strcasecmp(value, "mac"))
		config->ble_filter_rule.relationship = RELATIONSHIP_MAC;
	else if(0 == safe_strcasecmp(value, "name"))
		config->ble_filter_rule.relationship = RELATIONSHIP_NAME;
	else if(0 == safe_strcasecmp(value, "raw"))
		config->ble_filter_rule.relationship = RELATIONSHIP_RAW;
	else if(0 == safe_strcasecmp(value, "name&raw"))
		config->ble_filter_rule.relationship = RELATIONSHIP_NAME_AND_RAW;
	else if(0 == safe_strcasecmp(value, "all"))
		config->ble_filter_rule.relationship = RELATIONSHIP_ALL;
    else if(0 == safe_strcasecmp(value, "name|raw"))
        config->ble_filter_rule.relationship = RELATIONSHIP_NAME_OR_RAW;
    else if(0 == safe_strcasecmp(value, "mac&name"))
        config->ble_filter_rule.relationship = RELATIONSHIP_NAME_AND_MAC;
	else
		config->ble_filter_rule.relationship = RELATIONSHIP_NONE;
    
	uci_get_value("bleserve.blescan.fltmac", config->ble_filter_rule.mac.mac);
	uci_get_value("bleserve.blescan.fltname", config->ble_filter_rule.name.name);

    uci_get_value("bleserve.blescan.fltiBeacon_enable", value);
    config->ble_filter_rule.raw.ibeacon.enable = atoi(value);
    
    uci_get_value("bleserve.blescan.fltEddystone_UID_enable", value);
    config->ble_filter_rule.raw.eddystone_uid.enable = atoi(value);

    uci_get_value("bleserve.blescan.fltEddystone_URL_enable", value);
    config->ble_filter_rule.raw.eddystone_url.enable = atoi(value);

    uci_get_value("bleserve.blescan.fltEddystone_TLM_enable", value);
    config->ble_filter_rule.raw.eddystone_tlm.enable = atoi(value);

    uci_get_value("bleserve.blescan.fltbxp_deviceinfo_enable", value);
    config->ble_filter_rule.raw.bxp_deviceinfo.enable = atoi(value);

    uci_get_value("bleserve.blescan.fltbxp_acc_enable", value);
    config->ble_filter_rule.raw.bxp_acc.enable = atoi(value);

    uci_get_value("bleserve.blescan.fltbxp_th_enable", value);
    config->ble_filter_rule.raw.bxp_th.enable = atoi(value);

    uci_get_value("bleserve.blescan.fltbxp_button_enable", value);
    config->ble_filter_rule.raw.bxp_button.enable = atoi(value);

    uci_get_value("bleserve.blescan.fltbxp_tag_enable", value);
    config->ble_filter_rule.raw.bxp_tag.enable = atoi(value);

    uci_get_value("bleserve.blescan.fltmk_pir_enable", value);
    config->ble_filter_rule.raw.mk_pir.enable = atoi(value);

    uci_get_value("bleserve.blescan.fltmk_tof_enable", value);
    config->ble_filter_rule.raw.mk_tof.enable = atoi(value);
    uci_get_value("bleserve.blescan.fltmk_tof_mfg_code", config->ble_filter_rule.raw.mk_tof.mfg_code);

    uci_get_value("bleserve.blescan.fltmk_nano_enable", value);
    config->ble_filter_rule.raw.mk_nano.enable = atoi(value);
	uci_get_value("bleserve.blescan.fltunknown_enable", value);
    config->ble_filter_rule.raw.unknown.enable = atoi(value);

    
    uci_get_value("bleserve.blescan.fltiBeacon_min_majon", value);
    config->ble_filter_rule.raw.ibeacon.min_major = atoi(value);
    uci_get_value("bleserve.blescan.fltiBeacon_max_major", value);
    config->ble_filter_rule.raw.ibeacon.max_major = atoi(value);
    uci_get_value("bleserve.blescan.fltiBeacon_min_minor", value);
    config->ble_filter_rule.raw.ibeacon.min_minor = atoi(value);
    uci_get_value("bleserve.blescan.fltiBeacon_max_minor", value);
    config->ble_filter_rule.raw.ibeacon.max_minor = atoi(value);
    uci_get_value("bleserve.blescan.fltiBeacon_uuid", config->ble_filter_rule.raw.ibeacon.uuid);

    uci_get_value("bleserve.blescan.fltEddystone_UID_namespace", config->ble_filter_rule.raw.eddystone_uid.namespace);
    uci_get_value("bleserve.blescan.fltEddystone_UID_instance", config->ble_filter_rule.raw.eddystone_uid.instance);

    uci_get_value("bleserve.blescan.fltEddystone_URL_url", config->ble_filter_rule.raw.eddystone_url.url);


    uci_get_value("bleserve.blescan.fltEddystone_TLM_version", value);
    config->ble_filter_rule.raw.eddystone_tlm.version = atoi(value);
    
    uci_get_value("bleserve.blescan.fltbxp_button_single_press", value);
    config->ble_filter_rule.raw.bxp_button.single_press = atoi(value);
    uci_get_value("bleserve.blescan.fltbxp_button_double_press", value);
    config->ble_filter_rule.raw.bxp_button.double_press = atoi(value);
    uci_get_value("bleserve.blescan.fltbxp_button_long_press", value);
    config->ble_filter_rule.raw.bxp_button.long_press = atoi(value);
    uci_get_value("bleserve.blescan.fltbxp_abnormal_inactivity", value);
    config->ble_filter_rule.raw.bxp_button.abnormal_inactivity = atoi(value);

    uci_get_value("bleserve.blescan.fltbxp_tag_id", config->ble_filter_rule.raw.bxp_tag.id);

    uci_get_value("bleserve.blescan.fltmk_pir_delay_response_status", value);
    config->ble_filter_rule.raw.mk_pir.delay_response_status = atoi(value);
    uci_get_value("bleserve.blescan.fltmk_pir_door_status", value);
    config->ble_filter_rule.raw.mk_pir.door_status = atoi(value);
    uci_get_value("bleserve.blescan.fltmk_pir_sensor_sensitivity", value);
    config->ble_filter_rule.raw.mk_pir.sensor_sensitivity = atoi(value);
    uci_get_value("bleserve.blescan.fltmk_pir_sensor_detection_status", value);
    config->ble_filter_rule.raw.mk_pir.sensor_detection_status = atoi(value);
    uci_get_value("bleserve.blescan.fltmk_pir_min_major", value);
    config->ble_filter_rule.raw.mk_pir.min_major = atoi(value);
    uci_get_value("bleserve.blescan.fltmk_pir_max_major", value);
    config->ble_filter_rule.raw.mk_pir.max_major = atoi(value);
    uci_get_value("bleserve.blescan.fltmk_pir_min_minor", value);
    config->ble_filter_rule.raw.mk_pir.min_minor = atoi(value);
    uci_get_value("bleserve.blescan.fltmk_pir_max_minor", value);
    config->ble_filter_rule.raw.mk_pir.max_minor = atoi(value);


    uci_get_value("bleserve.blescan.fltmk_nano_mf_id", config->ble_filter_rule.raw.mk_nano.mf_id);
    
    uci_get_value("bleserve.blescan.fltmk_nano_adv_type", value);
    config->ble_filter_rule.raw.mk_nano.adv_type = atoi(value);

	uci_get_value("bleserve.blescan.fltunknown_raw", config->ble_filter_rule.raw.unknown.rule.data);

    
	uci_get_value("bleserve.blescan.fltdup",   value);
	if(0 == safe_strcasecmp(value, "none")) 
		config->ble_dup_rule = DUP_FILTER_RULE_NONE;
	else if(0 == safe_strcasecmp(value, "mac"))
		config->ble_dup_rule = DUP_FILTER_RULE_MAC;
	else if(0 == safe_strcasecmp(value, "mac&type"))
		config->ble_dup_rule = DUP_FILTER_RULE_MAC_TYPE;
	else if(0 == safe_strcasecmp(value, "mac&raw"))
		config->ble_dup_rule = DUP_FILTER_RULE_MAC_RAW;		
	else
		config->ble_dup_rule = DUP_FILTER_RULE_NONE;

	uci_get_value("bleserve.blescan.phytype",   value);
	config->at.phytype = atoi(value);	
	uci_get_value("bleserve.blescan.activescan",   value);
	config->at.activescan = atoi(value);

    uci_get_value("bleserve.bleadv.enable",   value);
    config->ble_adv.enable = atoi(value);
    uci_get_value("bleserve.bleadv.uuid",   value);
	strtohex(config->ble_adv.uuid, value, strlen(value));
    uci_get_value("bleserve.bleadv.minor",   value);
    config->ble_adv.minor = atoi(value);
    uci_get_value("bleserve.bleadv.major",   value);
    config->ble_adv.major = atoi(value);
    uci_get_value("bleserve.bleadv.rssi",   value);
    config->ble_adv.rssi_1m = atoi(value);
    uci_get_value("bleserve.bleadv.adv_interval",   value);
    config->ble_adv.adv_interval = atoi(value);
    uci_get_value("bleserve.bleadv.tx_power_seq",   value);
    config->ble_adv.tx_power_seq = atoi(value);

    uci_get_value("bleserve.blecomm.comm_timeout",   value);

    config->ble_beacon_comm_timeout = atoi(value);

	return 0;
}


static int load_servconf(bleserve_t *bt)
{
	int ret = 0;
	int enable = 0;
	char value[BUF_64] = {0};
	st_serv *serv = &bt->serv;

	uci_get_value("bleserve.server.upformat",	value);
	if(0 == safe_strcasecmp(value, "json_raw") )
		serv->rptfmt = RPT_JSON_RAW;
	else if(0 == safe_strcasecmp(value, "json_parse") )
        serv->rptfmt = RPT_JSON_PARSE;
    else
		serv->rptfmt = RPT_HEX;
	uci_get_value("bleserve.server.Uptime", 	value);
	enable |= (serv->rpt.timestamp = atoi(value));
	uci_get_value("bleserve.server.Uptype", 	value);
	enable |= (serv->rpt.type = atoi(value));
	uci_get_value("bleserve.server.Upadvdata",	value);
	enable |= (serv->rpt.data = atoi(value));
	uci_get_value("bleserve.server.Upconnectable",	value);
	enable |= (serv->rpt.connectable = atoi(value));
    uci_get_value("bleserve.server.Upscancount",	value);
	enable |= (serv->rpt.scan_count = atoi(value));
	//bt->enable = !!enable;
	
	uci_get_value("bleserve.server.upintv", 	value);
	serv->postintv = atoi(value);
	uci_get_value("bleserve.server.upunit", 	value);
	if(0 == safe_strcasecmp(value, "s"))
		serv->postintv = serv->postintv;
	else if(0 == safe_strcasecmp(value, "min"))
		serv->postintv = serv->postintv * 60;
	else if(0 == safe_strcasecmp(value, "h"))
		serv->postintv = serv->postintv * 3600;

	uci_get_value("bleserve.server.onlineintv", 	value);
	serv->onlineintv = atoi(value);
	uci_get_value("bleserve.server.onlineunit", 	value);
	if(0 == safe_strcasecmp(value, "s"))
		serv->onlineintv = serv->onlineintv;
	else if(0 == safe_strcasecmp(value, "min"))
		serv->onlineintv = serv->onlineintv * 60;
	else if(0 == safe_strcasecmp(value, "h"))
		serv->onlineintv = serv->onlineintv * 3600;
	
	if((serv->onlineintv != 0) && (serv->onlineintv < serv->postintv))
		serv->onlineintv = serv->postintv + 5;
	
	
	uci_get_value("bleserve.server.usbstore",	value);
	serv->usbstore = atoi(value);

	uci_get_value("bleserve.server.type", value);
	if(0 == safe_strcasecmp(value, "HTTP"))
	{
		serv->mode = SE_HTTP;
		load_httpconf(serv);
	}
	else if(0 == safe_strcasecmp(value, "MQTT"))
	{
		serv->mode = SE_MQTT;
		load_mqttconf(serv);
	} 
    /*
	else if(0 == safe_strcasecmp(value, "TCP"))
	{
		serv->mode = SE_TCP;
		load_tcpconf(serv);
	}
	else if(0 == safe_strcasecmp(value, "UDP"))
	{
		serv->mode = SE_UDP;
		load_udpconf(serv);
		serv->rptfmt = RPT_HEX;
	}
	*/
	else
	{	
		LOG(DLOG_ERR, "not support service proto(%s)!!!", value);
		ret = -1;
	}
	return ret;

}



static int load_config(bleserve_t *bt)
{
	int ret = 0;
	char value[BUF_32] = {0};
	
	if(0 != (ret = load_bleconf(bt)))
		Err_Goto(ret, -1, exit);
	if(0 != (ret = load_servconf(bt)))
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
    sem_unlink("/uart_sem0");
    sem_unlink("/blescan_process_sem0");
    if(SEM_FAILED == (lwbt->uart_rxsem = sem_open("/uart_sem0", O_CREAT, 0644, 0)))
	{
		LOG(DLOG_ERR, "Open semaphore failed. Name: %s, Reason: %s", "/uart_sem0", strerror(errno));
		Err_Goto(ret, -1, exit);
	}
    if(SEM_FAILED == (lwbt->blescan_process_sem = sem_open("/blescan_process_sem0", O_CREAT, 0644, 0)))
	{
		LOG(DLOG_ERR, "Open semaphore failed. Name: %s, Reason: %s", "/blescan_process_sem0", strerror(errno));
		Err_Goto(ret, -1, exit);
	}
    syscfg.running_flag = 1;
    //syscfg.ble_beacon_comm_timeout = DEFAULT_BLE_BEACON_COMM_TIMEOUT;

    ble_init();
    ble_gatt_init();
    ble_scan_reg_cb(ble_scan_data_fifo_in);
	scan_combine_init(hash_find_or_insert);
    ble_conn_comm_init();
    ble_ibeacon_adv(lwbt->config.ble_adv);

exit:	
    return ret;
}

int init_serv(st_serv *serv, int enable)
{
	int ret = 0;
	
    curl_global_init(CURL_GLOBAL_ALL);
    signal(SIGPIPE, SIG_IGN);
	serv->disser = new_memint(0x4321);
	set_memint(serv->disser, 1);
	
	serv->disnet = new_memint(0x4323);
	serv->netsts = new_memint(0x4324);
	serv->knetsts = get_memint(serv->netsts);
	
	serv->enabled = 1;
	switch(serv->mode)
	{
		case SE_HTTP:
			ret = init_http(serv);
			break;
		case SE_MQTT:
			ret = init_mqtt(serv);
			break;
        /*
		case SE_TCP:
			ret = init_tcp(serv);
			break;
		case SE_UDP:
			ret = init_udp(serv);
			break;	
        */
		default: 
			ret = -1;
			LOG(DLOG_ERR, "not support service proto!!!");
			break;
	}
	memcpy(serv->macaddr, get_gwmac(), sizeof(serv->macaddr));

exit:
	return ret;
}


int init_service(bleserve_t *bt)
{
	int ret = 0;
	int enable = bt->enable;
	st_serv *serv = &bt->serv;
	st_lwbt *lwbt = &bt->lwbt;	
	
	if(0 != (ret = init_lwbt(lwbt)))
	{
		LOG(DLOG_ERR, "init_lwbt error!");
		Err_Goto(ret, -1, exit);
	}
	
	if(0 != (ret = init_serv(serv, enable)))
	{
		LOG(DLOG_ERR, "init_serv error!");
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
}

int stop_serv(st_serv *serv)
{
	int ret = 0;

	put_memint(serv->disser);
	switch(serv->mode)
	{
		case SE_HTTP:
		    ret = stop_http(serv);
			break;
		case SE_MQTT:
		    ret = stop_mqtt(serv);
			break;	
		case SE_TCP:
		    ret = stop_tcp(serv);
			break;		
	    default: 
			ret = -1;
		    LOG(DLOG_ERR, "not support service proto!!!");
			break;
	}
	
exit:
    curl_global_cleanup();
	return ret;
}

int stop_service(bleserve_t *bt)
{
	int ret = 0;
	st_serv *serv = &bt->serv;
	st_lwbt *lwbt = &bt->lwbt;
	
	if(0 != (ret = stop_lwbt(lwbt)))
		Err_Goto(ret, -1, exit);
	if(0 != (ret = stop_serv(serv)))
		Err_Goto(ret, -1, exit);	
exit:
    return ret;
}


void detect_network_status(st_serv *serv, long sysup_time){
    static long lastchk = 0;
	if((sysup_time - lastchk) >= 5){
		lastchk = sysup_time;
		if(serv->knetsts != get_memint(serv->netsts))
		{
			LOG(DLOG_INFO, "Net autoswitch, detect network changed[%04X:%04X], restart program.....", serv->knetsts, get_memint(serv->netsts));
			exit(0);
		}
	}
}

void *power_loss_monitor(void *arg)
{
    int fd;
    char buf[8];

    fd = open(GPIO_POWER_DET_PATH, O_RDONLY);
    if (fd < 0) {
        perror("open gpio value");
        return NULL;
    }
    while (atomic_load(&g_power_lost) == 0) {
        lseek(fd, 0, SEEK_SET);
        int n = read(fd, buf, sizeof(buf));
        if (n > 0) {
            if (buf[0] == '0') {
                atomic_store(&g_power_lost, 1);
                sem_post(syscfg.lwbt.blescan_process_sem);
                printf("%s", buf);
                break;
            }
        } else {
            perror("read gpio value");
        }

        usleep(20000);  // 20ms
    }

    close(fd);
    return NULL;
}

void send_serv_idata(void *args)
{
	long ntime;
	long sysup_time = 0;
    int disser = 0;
	bleserve_t *bt =args;
	st_serv *serv = &bt->serv;
	st_lwbt *lwbt = &bt->lwbt;
    struct timespec ts = {0};
   
	prctl(PR_SET_NAME, "send_serv_idata");
	send_heartbeat(serv);
	serv->lastpost  = get_system_uptime_ms();

	while(syscfg.running_flag)
	{
        ts.tv_sec = time(NULL) + 1;
        sem_timedwait(lwbt->blescan_process_sem, &ts);
        if (atomic_load(&g_power_lost))
        {
            json_report_power_loss();
            atomic_store(&g_power_lost, 0);
            return;                       // 如果断电直接结束
        }

		sysup_time = get_system_uptime_ms();
		detect_network_status(serv, sysup_time);

        hash_traverse_and_clear();
        scan_combine_process();
        scan_data_fifo_out();

        if(serv->postintv == 0)
        {
            if((sysup_time - serv->lastpost >= 500))
    		{
    		    send_serv_data(bt);
    		}
        }
        else
        {
    		if((sysup_time - serv->lastpost >= (serv->postintv)*1000))
    		{
    		    send_serv_data(bt);
    		}
        }
		if((serv->onlineintv == 0)) 
			continue;
		
		ntime = get_system_uptime();
		if(ntime - serv->lastonline >= serv->onlineintv)
		{
			LOG(DLOG_INFO, "send msg(%s)..\n", "heartbeart");
			send_heartbeat(serv);
		}
	}
	
}




int start_service(bleserve_t *bt)
{
	int i, ret = -1;
	st_lwbt *lwbt = &bt->lwbt;
	st_serv *serv = &bt->serv;
	
	if(bt->enable == 0)
		loop_forever();

	if (0 != (ret = pthread_create(&serv->tid_power_losss_monitor, NULL, (void *)power_loss_monitor, NULL)))
	{ 
		LOG(DLOG_ERR, "Create power_loss_monitor thread failed: %s", strerror(ret));
		goto exit;
	}

	if (0 != (ret = pthread_create(&serv->tid_send_serv_idata, NULL, (void *)send_serv_idata, bt)))
	{ 
		LOG(DLOG_ERR, "Create send_serv_idata thread failed: %s", strerror(ret));
		goto exit;
	}

	if (0 != (ret = pthread_create(&serv->tid_hnd_ble2_scan_data, NULL, (void *)hnd_ble2_msg, bt)))
	{ 
		LOG(DLOG_ERR, "Create send_serv_idata thread failed: %s", strerror(ret));
		goto exit;
	}

    if (0 != (ret = pthread_create(&serv->tid_hnd_ble_conn, NULL, (void *)ble_conn_comm_deal, bt)))
	{ 
		LOG(DLOG_ERR, "Create hdn_scmn_smsg thread failed: %s", strerror(ret));
		goto exit;
	}

	ret = 0;
exit:
	return ret;
}


int sleep_service(bleserve_t *bt, int sec){
	int ret = -1;
	st_serv *serv = &bt->serv;
	struct timespec ts;
	if(serv->mosqid) {
		clock_gettime(CLOCK_REALTIME, &ts);
		ts.tv_sec += sec;
		if(!pthread_timedjoin_np(serv->mosqid, NULL, &ts)){
			LOG(DLOG_ERR, "Serv sub thread exit!");
			goto exit;
		}
	}else{
		sleep(sec);
	}
	return 0;
exit:
	return ret;
}

int loop_service(bleserve_t *bt)
{
#define LOOP_SLEEP_TIME 2
	int i = 0;
	int ret = -1;
	st_lwbt *lwbt = &bt->lwbt;
	st_serv *serv = &bt->serv;
	while(true){
		if(sleep_service(bt, LOOP_SLEEP_TIME))
			exit(1);

	}
    pthread_join(bt->tid_uart_rcv, NULL);
    pthread_join(bt->tid_ble_deal, NULL);
	pthread_join(serv->tid_send_serv_idata, NULL);
    pthread_join(serv->tid_hnd_ble2_scan_data, NULL);
    pthread_join(serv->tid_hnd_ble_conn, NULL);

	ret = 0;
exit:
	return ret;
}

int wait_firstboot_ntp(bleserve_t *bt)
{
#define WAIT_WAN_TIMES  3
#define WAIT_NTP_TIMES  20
#define WAIT_SYS_UPTIME  40
	int i = 0;
	st_serv *serv = &bt->serv;
	st_lwbt *lwbt = &bt->lwbt;	
	
	if(lwbt->synctick)
		goto exit;

	if(get_system_uptime() > WAIT_SYS_UPTIME)
		goto exit;

	for(i = 0; i < WAIT_WAN_TIMES; i++){
		if(get_memint(serv->disnet)){
			LOG(DLOG_INFO, "wait net, wait times=%d...\n", i);
			sleep(1);
		}else{
			LOG(DLOG_NOTICE, "wait net ok, wait times=%d...\n", i);
			break;
		}
	}
	if(i == WAIT_WAN_TIMES){
		LOG(DLOG_NOTICE, "wait net failed, do not wait ntp rightnow...\n", i);
		goto exit;
	}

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
		if(0 == access(BLE_MAC_PATH0, F_OK) && 0 == access(BLE_VERSION_PATH0, F_OK)){
 			LOG(DLOG_NOTICE, "bletools get ble0 info successed..\n");
			break;
		}else{
			LOG(DLOG_INFO, "wait bletools get0 ble mac, wait times=%d...\n", i);
            safe_system("/usr/bin/bletools 0 get_ble_info", 1);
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
    unlink(DISSERVER);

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

	if(0 != (ret = wait_firstboot_ntp(&syscfg)))
	{
		LOG(DLOG_ERR, "wait_firstboot_ntp error\n");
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

