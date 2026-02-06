#include <sys/prctl.h>
#include "ble_conn_comm.h"
#include "system_port.h"

#include "json_msg_deal.h"

#include "bleserve.h"
extern bleserve_t syscfg;





static json_msg_result_t json_write_ble_discon(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_ALL;
	ble_ctrl.ctrl_type.all = BLE_ALL_DEV_DISCON;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static void json_read_gw_ble_conn(void)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_READ_CMD+JSON_CMD_BLE_INQUIRE_BEACON_CONN))
	{
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		cJSON *ble_conn_list = cJSON_CreateArray();
		cJSON_AddItemToObject(data,"ble_conn_list",ble_conn_list);
		struct ble_conn_dev_list_t * ble_dev = ble_conn_dev_list_get_root();
		while(ble_dev!=NULL)
		{
			char mac_str[13] = {0};
			hex_to_string(mac_str,ble_dev->mac,6);
			cJSON *array_json = cJSON_CreateObject();
			cJSON_AddStringToObject(array_json,"mac",mac_str);
			cJSON_AddNumberToObject(array_json,"type",ble_dev->type);
			cJSON_AddItemToArray(ble_conn_list,array_json);
			ble_dev = ble_dev->next;
		}
	}
	else 
		return;
	json_print_send_send_cmn(&root);

}
static json_msg_result_t json_write_ble_conn_timeout(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;

	int timeout = 0;
	result = cjson_number_legal_judgment(object,"timeout",&timeout,MIN_BLE_CONN_COMM_TIMEOUT,MAX_BLE_CONN_COMM_TIMEOUT);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	syscfg.lwbt.config.ble_beacon_comm_timeout = timeout;
    
    char buf[16];
    snprintf(buf, sizeof(buf), "%d", timeout);
	uci_set_value("bleserve.blecomm.comm_timeout", buf, true);

	return result;
}
static void json_read_ble_conn_timeout(void)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_READ_CMD+JSON_CMD_BLE_CONN_TIMEOUT))
	{
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		cJSON_AddNumberToObject(data,"timeout",syscfg.lwbt.config.ble_beacon_comm_timeout);	
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static uint8_t ble_multi_dev_common_judge(ble_conn_dfu_ctrl_t *dev,uint8_t dev_num)
{
    uint8_t i;
    uint8_t j;
	for(i=0 ; i<(dev_num-1) ; i++)
	{
		for(j=(i+1) ; j<dev_num ; j++)
		{
			if(memcmp(dev[i].mac,dev[j].mac,6)==0)
				return 0;
		}
	}
	return 1;
}

static json_msg_result_t json_write_ble_dfu(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];

	int beacon_type;
	result = cjson_number_legal_judgment(object,"beacon_type",&beacon_type,BLE_CONN_BXP_B_D,BLE_CONN_MK_TOF);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	char firmware_url[MAX_BLE_DFU_URL_LEN+1] = {0};
	result = cjson_string_legal_judgment(object,"firmware_url",firmware_url,1,MAX_BLE_DFU_URL_LEN);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	char init_data_url[MAX_BLE_DFU_URL_LEN+1] = {0};
	//nordic固件存在init 文件
	if(beacon_type==BLE_CONN_BXP_B_D || beacon_type==BLE_CONN_BXP_B_CR ||beacon_type==BLE_CONN_BXP_D 
		||beacon_type==BLE_CONN_BXP_C || beacon_type==BLE_CONN_MK_PIR || beacon_type==BLE_CONN_MK_TOF)
	{
		result = cjson_string_legal_judgment(object,"init_data_url",init_data_url,1,MAX_BLE_DFU_URL_LEN);
		if(result!=JSON_MSG_SUCCESS)
		{
			return result;
		}
	}
	uint8_t array_num=0;
	

	result = cjson_array_legal_judgment(object,"ble_dev",&array_num);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	if(array_num>MAX_BLE_CONN_MULTI_DEV_CTRL_NUM || array_num==0)
		return JSON_MSG_VALUE_RANGE_ERROR;
	ble_conn_dfu_ctrl_t *dfu_dev_list = (ble_conn_dfu_ctrl_t*)malloc(array_num*sizeof(ble_conn_dfu_ctrl_t));
	if(dfu_dev_list==NULL)
		return UNKNOWN_ERROR;
	memset(dfu_dev_list,0,array_num*sizeof(ble_conn_dfu_ctrl_t));
	cJSON *ble_dev = cJSON_GetObjectItem(object,"ble_dev");

	for(uint8_t i=0 ; i<array_num ; i++)
	{
		cJSON *array_json = cJSON_GetArrayItem(ble_dev,i);
		uint16_t mac_len = 0;
		if(NULL == array_json ) 
		{
			safe_free(dfu_dev_list);
			return JSON_MSG_LACK_OBJECT_ERROR;
		}
		result = cjson_hex_legal_judgment(array_json,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,dfu_dev_list[i].mac,&mac_len);
		if(result!=JSON_MSG_SUCCESS)
		{	
			safe_free(dfu_dev_list);
			return result;
		}
		if(beacon_type==BLE_CONN_MK_PIR || beacon_type==BLE_CONN_MK_TOF)
		{
			result = cjson_string_legal_judgment(array_json,"passwd",dfu_dev_list[i].passwd,8,8);
			if(result!=JSON_MSG_SUCCESS)
			{
				safe_free(dfu_dev_list);
				return result;
			}
		}
		else
		{
			result = cjson_string_legal_judgment(array_json,"passwd",dfu_dev_list[i].passwd,0,16);
			if(result!=JSON_MSG_SUCCESS)
			{
				safe_free(dfu_dev_list);
				return result;
			}
		}
	}
	if(ble_multi_dev_common_judge(dfu_dev_list,array_num)==0)
	{
		safe_free(dfu_dev_list);
		return JSON_MSG_VALUE_RANGE_ERROR;
	}


	
	
	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_ALL;
	ble_ctrl.ctrl_type.all = BLE_ALL_DEV_DFU;
	ble_ctrl.multi_type = beacon_type;
	ble_ctrl.dfu_firmware_url = firmware_url;
	if(strlen(init_data_url))
		ble_ctrl.dfu_init_data_url = init_data_url;
	ble_ctrl.buf = (uint8_t *)dfu_dev_list;
	ble_ctrl.len = array_num*sizeof(ble_conn_dfu_ctrl_t);
	ble_conn_ctrl_list_add(&ble_ctrl);
	safe_free(dfu_dev_list);
	return result;
}


void ble_conn_comm_json_msg_deal(uint16_t msg_id,cJSON *object)
{
	
	uint16_t cmd;

	if(JSON_MSG_CMD_READ(msg_id))
	{
		cmd = msg_id - JSON_READ_CMD;
		switch(cmd)
		{
			case JSON_CMD_BLE_INQUIRE_BEACON_CONN:
				json_read_gw_ble_conn();
				break;
			case JSON_CMD_BLE_CONN_TIMEOUT:
				json_read_ble_conn_timeout();
				break;
			default:
				return;
		}
	}
	else if(JSON_MSG_CMD_WRITE(msg_id))
	{
		json_msg_result_t error_code;
		cmd = msg_id - JSON_WRITE_CMD;
		switch(cmd)
		{
			case JSON_CMD_BLE_DISCON_BEACON:
				error_code = json_write_ble_discon(object);
				break;
			case JSON_CMD_BLE_BEACON_DFU:
				error_code = json_write_ble_dfu(object);
				break;
			case JSON_CMD_BLE_CONN_TIMEOUT:
				error_code = json_write_ble_conn_timeout(object);
				break;
			default:
				return;
		}
		json_msg_write_resp(msg_id,error_code);
	}
}





static void ble_central_conn_comm_call(ble_central_call_event_t event,ble_central_event_param_t * param)
{
	ble_conn_gb_comm_cb(event,param);
	ble_conn_bxp_b_d_comm_cb(event,param);
	ble_conn_bxp_b_cr_comm_cb(event,param);
	ble_conn_bxp_c_comm_cb(event,param);
	ble_conn_bxp_d_comm_cb(event,param);
	ble_conn_bxp_tag_comm_cb(event,param);
	ble_conn_bxp_s_comm_cb(event,param);
	ble_conn_mk_pir_comm_cb(event,param);
	ble_conn_mk_tof_comm_cb(event,param);
}


static void ble_conn_all_ctrl_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	
	if(ctrl==NULL || ctrl->type!=BLE_CONN_ALL)
		return;

	switch(ctrl->ctrl_type.all)
	{
		case BLE_ALL_DEV_DISCON:
			{
				struct ble_conn_dev_list_t * ble_dev =  ble_conn_dev_list_find_mac( ctrl->mac);
				if(ble_dev)
				{
				//直接删除设备所有命令，设备已经删除了，后续不在处理了
					ble_conn_ctrl_list_del_head();
				//要先删除控制命令在删除设备，否则出现已连接的设备触发断开中断，导致先进入中断处理了
				//再在执行清除设备ctrl
					ble_conn_dev_list_del_mac(ble_dev->mac);
				}
				else
				{
					ble_conn_ctrl_list_del_head();
				}
			}
			break;
		case BLE_ALL_DEV_DFU:
			
			break;
	}
}
static void ble_conn_wait_scan_conn_deal(void)
{
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
	if(current==NULL || current->ctrl_is_run==0)
		return ;
	switch(current->type)
	{
		case BLE_CONN_GB:
			ble_conn_gb_wait_scan_conn_deal();
			break;
		case BLE_CONN_BXP_B_D:
			ble_conn_bxp_b_d_wait_scan_conn_deal();
			break;
		case BLE_CONN_BXP_B_CR:
			ble_conn_bxp_b_cr_wait_scan_conn_deal();
			break;
		case BLE_CONN_BXP_C:
			ble_conn_bxp_c_wait_scan_conn_deal();
			break;
		case BLE_CONN_BXP_D:
			ble_conn_bxp_d_wait_scan_conn_deal();
			break;
		case BLE_CONN_BXP_T:
			ble_conn_bxp_tag_wait_scan_conn_deal();
			break;
		case BLE_CONN_BXP_S:
			ble_conn_bxp_s_wait_scan_conn_deal();
			break;
		case BLE_CONN_MK_PIR:
			ble_conn_mk_pir_wait_scan_conn_deal();
			break;
		case BLE_CONN_MK_TOF:
			ble_conn_mk_tof_wait_scan_conn_deal();
			break;
		default:
			break;
	}
}
static void ble_conn_multi_dfu(void)
{
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
	if(current==NULL)
		return;
	
	if(current->type!=BLE_CONN_ALL || current->ctrl_type.all!=BLE_ALL_DEV_DFU || current->ctrl_is_run==0)
		return ;

	
	switch(current->multi_type)
	{
		case BLE_CONN_BXP_B_D:
			ble_conn_bxp_b_d_dfu();
			break;
		case BLE_CONN_BXP_B_CR:
			ble_conn_bxp_b_cr_dfu();
			break;
		case BLE_CONN_BXP_C:
			ble_conn_bxp_c_dfu();
			break;
		case BLE_CONN_BXP_D:
			ble_conn_bxp_d_dfu();
			break;
		case BLE_CONN_BXP_T:
			ble_conn_bxp_tag_dfu();
			break;
		case BLE_CONN_BXP_S:
			ble_conn_bxp_s_dfu();
			break;
		case BLE_CONN_MK_PIR:
			ble_conn_mk_pir_dfu();
			break;
		case BLE_CONN_MK_TOF:
			ble_conn_mk_tof_dfu();
			break;
		default:
			break;
	}
	
}

static void  ble_conn_ctrl_exe(void)
{
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();

	//命令一条一条的执行，执行完上一条命令后在执行下一条命令
	if(current!=NULL && current->ctrl_is_run==0)
	{
		current->ctrl_is_run = 1;
		current->timer = get_sys_time_ms(); //开始执行时刷新定时器
	}
	else
	{
		return;
	}
	LOG(DLOG_INFO, "ble_conn_ctrl_exe","type=%d",current->type);

	//执行命令
	switch(current->type)
	{
		case BLE_CONN_GB:
			ble_conn_gb_ctrl_deal();
			break;
		case BLE_CONN_ALL:
			ble_conn_all_ctrl_deal();
			break;
		case BLE_CONN_BXP_B_D:
			ble_conn_bxp_b_d_ctrl_deal();
			break;
		case BLE_CONN_BXP_B_CR:
			ble_conn_bxp_b_cr_ctrl_deal();
			break;
		case BLE_CONN_BXP_C:
			ble_conn_bxp_c_ctrl_deal();
			break;
		case BLE_CONN_BXP_D:
			ble_conn_bxp_d_ctrl_deal();
			break;
		case BLE_CONN_BXP_T:
			ble_conn_bxp_tag_ctrl_deal();
			break;
		case BLE_CONN_BXP_S:
			ble_conn_bxp_s_ctrl_deal();
			break;
		case BLE_CONN_MK_PIR:
			ble_conn_mk_pir_ctrl_deal();
			break;
		case BLE_CONN_MK_TOF:
			ble_conn_mk_tof_ctrl_deal();
			break;
	}
}
static void ble_conn_comm_close_deal(void)
{
	ble_conn_ctrl_list_free();
	ble_conn_dev_list_free();
}

static void ble_conn_comm_process(void)
{
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
	if(current==NULL || current->ctrl_is_run==0)
		return;
	switch(current->type)
	{
		case BLE_CONN_GB:
			break;
		case BLE_CONN_ALL:
			break;
		case BLE_CONN_BXP_B_D:
			ble_conn_bxp_b_d_comm_deal();
			break;
		case BLE_CONN_BXP_B_CR:
			ble_conn_bxp_b_cr_comm_deal();
			break;
		case BLE_CONN_BXP_C:
			ble_conn_bxp_c_comm_deal();
			break;
		case BLE_CONN_BXP_D:
			ble_conn_bxp_d_comm_deal();
			break;
		case BLE_CONN_BXP_T:
			ble_conn_bxp_tag_comm_deal();
			break;
		case BLE_CONN_BXP_S:
			ble_conn_bxp_s_comm_deal();
			break;
		case BLE_CONN_MK_PIR:
			ble_conn_mk_pir_comm_deal();
			break;
		case BLE_CONN_MK_TOF:
			ble_conn_mk_tof_comm_deal();
			break;
	}
}

//设备连接命令超时处理
static void ble_conn_dev_cmd_timeout_deal(void)
{
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
	if(current && current->ctrl_is_run)
	{
		switch(current->type)
		{
			case BLE_CONN_GB:
				break;
			case BLE_CONN_ALL:
				break;
			case BLE_CONN_BXP_B_D:
				ble_conn_bxp_b_d_cmd_timeout_deal();
				break;
			case BLE_CONN_BXP_B_CR:
				ble_conn_bxp_b_cr_cmd_timeout_deal();
				break;
			case BLE_CONN_BXP_C:
				ble_conn_bxp_c_cmd_timeout_deal();
				break;
			case BLE_CONN_BXP_D:
				ble_conn_bxp_d_cmd_timeout_deal();
				break;
			case BLE_CONN_BXP_T:
				ble_conn_bxp_tag_cmd_timeout_deal();
				break;
			case BLE_CONN_BXP_S:
				ble_conn_bxp_s_cmd_timeout_deal();
				break;
			case BLE_CONN_MK_PIR:
				ble_conn_mk_pir_cmd_timeout_deal();
				break;
			case BLE_CONN_MK_TOF:
				ble_conn_mk_tof_cmd_timeout_deal();
				break;
		}
	}
}

//设备连接通讯超时处理
static void ble_conn_comm_timeout_deal(void)
{
	if(syscfg.lwbt.config.ble_beacon_comm_timeout==0)
		return ;
	struct ble_conn_dev_list_t *dev = ble_conn_dev_list_get_root();
	if(dev && dev->type!= BLE_CONN_GB && timepassed_ms(dev->conn_timeout_timer,syscfg.lwbt.config.ble_beacon_comm_timeout*60*1000))
	{
		json_report_ble_conn_discon(dev->mac,BLE_DISC_REASON_TIMEOUT);
		//避免删除已连接设备时，有正在执行的指令，导致后续指令无法执行
		struct ble_conn_ctrl_list_t *conn_ctrl = ble_conn_ctrl_list_head_judge_mac_and_run(dev->mac);
		if(conn_ctrl)
		{
			ble_conn_ctrl_list_del_head();
		}
		ble_conn_dev_list_del_mac(dev->mac);
	}
}
//20251009 by ysh,由于下行连接中可能得回复或者通知失败导致异常
static void ble_conn_fault_deal(void)
{
	static uint8_t state = 0;
	static uint32_t timer;

	//连接断开连接异常（central有连接，但是app无连接），这里先只考虑单链接的问题
	switch(state)
	{
		case 0:
			if(get_ble_central_conn_num())
			{
				state = 1;
				timer = get_sys_time_ms();
			}
			break;
		case 1:
			if(get_ble_central_conn_num()==0)
			{
				state = 0;
				break;
			}
			{
				struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
				//应用无连接，但是底层有连接。这里在加上get_ble_central_conn_num的判断是防止上面判断get_ble_central_conn_num==0执行完后
				//出现线程切换，蓝牙断开应用连接以及底层连接如果这里不做判断就重复删除了
				if(ble_conn_dev_list_get_root()==NULL && get_ble_central_conn_num())
				{
					//无ctrl
					if(current==NULL)
					{
						ble_central_discon_all();
						//ESP_LOGE(TAG,"ble_conn_fault_deal low conn but app no conn no ctrl");
					}
					//这里仅仅表示不是DFU命令且为不为连接指令
					else if(current->type!=BLE_CONN_ALL && current->ctrl_type.gb!=0 && current->ctrl_is_run)
					{
						ble_central_discon_all();
						//ESP_LOGE(TAG,"ble_conn_fault_deal low conn but app no conn and no connctrl");
					}
				}


				if(current && current->ctrl_is_run)
				{
					//dfu时，设备超时10分钟还未完成升级
					if(current->type==BLE_CONN_ALL && current->ctrl_type.all==BLE_ALL_DEV_DFU && timepassed_ms(timer,10*60*1000))
					{
						ble_conn_ctrl_list_del_head();
						ble_conn_dev_list_free();
						//清除一下 siliconlabs升级的参数，避免影响后续连接
						clear_active_disconnect_flag();
						//ESP_LOGE(TAG,"ble_conn_fault_deal dfu dev timepass");
					} 
				}
			}
			break;
	}


	

	//指令异常没有执行完成
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
	if(current && current->ctrl_is_run)
	{
		if(current->type!=BLE_CONN_ALL)
		{
			//单指令给90S(waitscan+conn+comm)时间处理	
			if(timepassed_ms(current->timer,90000))
			{
				//ESP_LOGE(TAG,"ble_conn_fault_deal general ctrl error");
				//指令执行异常是因为连接后通讯的问题，所以需要删除设备，再删除ctrl
				ble_conn_dev_list_del_mac(current->mac);
				ble_conn_ctrl_list_del_head();
			}
		}	
	}

}

void ble_conn_comm_init()
{
    ble_conn_comm_init_mutex();
    ble_central_reg_call(ble_central_conn_comm_call);
}

void ble_conn_comm_deal(void)
{
    
	prctl(PR_SET_NAME, "ble_conn_comm_deal");
    while(1)
    {
        ble_scan_switch_process();
        ble_conn_ctrl_exe();
        ble_conn_wait_scan_conn_deal();
        ble_conn_dev_cmd_timeout_deal();
        ble_conn_comm_process();
        ble_conn_comm_timeout_deal();
        ble_conn_multi_dfu();
    	gw_around_ble_dev_deal();
		ble_conn_fault_deal();
        sleep_ms(5);
    }
}



