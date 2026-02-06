#include "ble_conn_gb.h"
#include "json_msg_deal.h"
#include "ble_conn_common.h"
#include "sys_lib.h"
#include "ble_init.h"



static const char *TAG="ble_conn_gb";


static json_msg_result_t json_write_ble_gb_conn(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_GB;
	ble_ctrl.ctrl_type.gb = BLE_GB_CONN_CTRL_CONN;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}
static json_msg_result_t json_write_ble_gb_get_service(cJSON *object)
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
	ble_ctrl.type = BLE_CONN_GB;
	ble_ctrl.ctrl_type.gb = BLE_GB_CONN_CTRL_GET_SERVICE;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_gb_set_notify(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	uint8_t service_uuid[ESP_UUID_LEN_128] = {0};
	uint16_t service_uuid_len = 0;
	result = cjson_hex_legal_judgment(object,"service_uuid",ESP_UUID_LEN_16,ESP_UUID_LEN_128,service_uuid,&service_uuid_len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	if(service_uuid_len!=ESP_UUID_LEN_16 && service_uuid_len!=ESP_UUID_LEN_128)
	{
		return JSON_MSG_DATA_LEN_ERROR;
	}
	uint8_t char_uuid[ESP_UUID_LEN_128] = {0};
	uint16_t char_uuid_len = 0;
	result = cjson_hex_legal_judgment(object,"char_uuid",ESP_UUID_LEN_16,ESP_UUID_LEN_128,char_uuid,&char_uuid_len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	if(char_uuid_len!=ESP_UUID_LEN_16 && char_uuid_len!=ESP_UUID_LEN_128)
	{
		return JSON_MSG_DATA_LEN_ERROR;
	}

	int notify_switch = 0;
	result = cjson_number_legal_judgment(object,"switch_value",&notify_switch,0,1);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_GB;
	ble_ctrl.ctrl_type.gb = BLE_GB_CONN_CTRL_SET_NOTIFY;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	memcpy_reserve(ble_ctrl.uuid.service_uuid.uuid.uuid128,service_uuid,service_uuid_len);
	ble_ctrl.uuid.service_uuid.len = service_uuid_len;
	memcpy_reserve(ble_ctrl.uuid.char_uuid.uuid.uuid128,char_uuid,char_uuid_len);
	ble_ctrl.uuid.char_uuid.len = char_uuid_len;
	ble_ctrl.buf = (uint8_t *)&notify_switch;
	ble_ctrl.len = 1;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_gb_read(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	uint8_t service_uuid[ESP_UUID_LEN_128] = {0};
	uint16_t service_uuid_len = 0;
	result = cjson_hex_legal_judgment(object,"service_uuid",ESP_UUID_LEN_16,ESP_UUID_LEN_128,service_uuid,&service_uuid_len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	if(service_uuid_len!=ESP_UUID_LEN_16 && service_uuid_len!=ESP_UUID_LEN_128)
	{
		return JSON_MSG_DATA_LEN_ERROR;
	}
	uint8_t char_uuid[ESP_UUID_LEN_128] = {0};
	uint16_t char_uuid_len = 0;
	result = cjson_hex_legal_judgment(object,"char_uuid",ESP_UUID_LEN_16,ESP_UUID_LEN_128,char_uuid,&char_uuid_len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	if(char_uuid_len!=ESP_UUID_LEN_16 && char_uuid_len!=ESP_UUID_LEN_128)
	{
		return JSON_MSG_DATA_LEN_ERROR;
	}

	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_GB;
	ble_ctrl.ctrl_type.gb = BLE_GB_CONN_CTRL_READ;
	memcpy_reserve(ble_ctrl.uuid.service_uuid.uuid.uuid128,service_uuid,service_uuid_len);
	ble_ctrl.uuid.service_uuid.len = service_uuid_len;
	memcpy_reserve(ble_ctrl.uuid.char_uuid.uuid.uuid128,char_uuid,char_uuid_len);
	ble_ctrl.uuid.char_uuid.len = char_uuid_len;
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

static json_msg_result_t json_write_ble_gb_write(cJSON *object)
{
	json_msg_result_t result = JSON_MSG_SUCCESS;
	uint8_t mac[ESP_BD_ADDR_LEN];
	uint16_t len;
	result = cjson_hex_legal_judgment(object,"mac",ESP_BD_ADDR_LEN,ESP_BD_ADDR_LEN,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	uint8_t service_uuid[ESP_UUID_LEN_128] = {0};
	uint16_t service_uuid_len = 0;
	result = cjson_hex_legal_judgment(object,"service_uuid",ESP_UUID_LEN_16,ESP_UUID_LEN_128,service_uuid,&service_uuid_len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	if(service_uuid_len!=ESP_UUID_LEN_16 && service_uuid_len!=ESP_UUID_LEN_128)
	{
		return JSON_MSG_DATA_LEN_ERROR;
	}
	uint8_t char_uuid[ESP_UUID_LEN_128] = {0};
	uint16_t char_uuid_len = 0;
	result = cjson_hex_legal_judgment(object,"char_uuid",ESP_UUID_LEN_16,ESP_UUID_LEN_128,char_uuid,&char_uuid_len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}
	if(char_uuid_len!=ESP_UUID_LEN_16 && char_uuid_len!=ESP_UUID_LEN_128)
	{
		return JSON_MSG_DATA_LEN_ERROR;
	}



	uint8_t payload[MAX_BLE_WRITE_DATA_LEN] = {0};
	result = cjson_hex_legal_judgment(object,"payload",1,MAX_BLE_WRITE_DATA_LEN,payload,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		return result;
	}


	struct ble_conn_ctrl_list_t ble_ctrl;
	memset(&ble_ctrl,0,sizeof(struct ble_conn_ctrl_list_t));
	ble_ctrl.type = BLE_CONN_GB;
	ble_ctrl.ctrl_type.gb = BLE_GB_CONN_CTRL_WRITE;
	memcpy_reserve(ble_ctrl.uuid.service_uuid.uuid.uuid128,service_uuid,service_uuid_len);
	ble_ctrl.uuid.service_uuid.len = service_uuid_len;
	memcpy_reserve(ble_ctrl.uuid.char_uuid.uuid.uuid128,char_uuid,char_uuid_len);
	ble_ctrl.uuid.char_uuid.len = char_uuid_len;
	
	memcpy(ble_ctrl.mac,mac,ESP_BD_ADDR_LEN);
	ble_ctrl.buf = payload;
	ble_ctrl.len = len;
	ble_conn_ctrl_list_add(&ble_ctrl);
	return result;
}

void ble_conn_gb_json_msg_deal(uint16_t msg_id,cJSON *object)
{
	json_msg_result_t error_code;
	if(JSON_MSG_CMD_WRITE(msg_id)==0)
		return;
	uint16_t cmd = msg_id - JSON_WRITE_CMD;
	switch(cmd)
	{
		case JSON_CMD_GB_CONN:
			error_code = json_write_ble_gb_conn(object);
			break;
		case JSON_CMD_GB_GET_SERVICE:
			error_code = json_write_ble_gb_get_service(object);
			break;
		case JSON_CMD_GB_SWITCH_NOTIFY:
			error_code = json_write_ble_gb_set_notify(object);
			break;
		case JSON_CMD_GB_READ_CHAR:
			error_code = json_write_ble_gb_read(object);
			break;
		case JSON_CMD_GB_WRITE_CHAR:
			error_code = json_write_ble_gb_write(object);
			break;
		default:
			return;
	}
	json_msg_write_resp(msg_id,error_code);
}
static void json_report_gb_conn_result(ble_dev_conn_result_t result,esp_bd_addr_t mac,ble_dev_info_t * ble_dev)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_GB_CONN_RESULT))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);
		cJSON_AddStringToObject(data,"result_msg",ble_conn_result_msg[result]);

		if(result==BLE_CONN_SUCCESS && ble_dev!=NULL)
		{
			cJSON_AddNumberToObject(data,"mtu",ble_dev->mtu);
			cJSON *service = cJSON_CreateArray();
			cJSON_AddItemToObject(data,"service_array",service);
			for(uint8_t i=0 ; i<ble_dev->service_num ; i++)
			{
				cJSON *service_json = cJSON_CreateObject();
				if(ble_dev->service_p[i].service_info.uuid.len == ESP_UUID_LEN_16)
				{
					hex_reserve_to_string(tempstr,(uint8_t *)&ble_dev->service_p[i].service_info.uuid.uuid.uuid16,ESP_UUID_LEN_16);
				}
				else
					hex_reserve_to_string(tempstr,ble_dev->service_p[i].service_info.uuid.uuid.uuid128,ESP_UUID_LEN_128);
				cJSON_AddStringToObject(service_json,"service_uuid",tempstr);
				cJSON_AddNumberToObject(service_json,"type",ble_dev->service_p[i].service_info.is_primary ? 0:1 );
				cJSON *service_char = cJSON_CreateArray();
				cJSON_AddItemToObject(service_json,"char_array",service_char);
				for(uint8_t j=0 ; j<ble_dev->service_p[i].char_num ; j++)
				{
					cJSON *char_json = cJSON_CreateObject();
					if(ble_dev->service_p[i].char_p[j].char_info.uuid.len== ESP_UUID_LEN_16)
					{
						hex_reserve_to_string(tempstr,(uint8_t *)&ble_dev->service_p[i].char_p[j].char_info.uuid.uuid.uuid16,ESP_UUID_LEN_16);
					}
					else
					{
						hex_reserve_to_string(tempstr,ble_dev->service_p[i].char_p[j].char_info.uuid.uuid.uuid128,ESP_UUID_LEN_128);
					}
					cJSON_AddStringToObject(char_json,"char_uuid",tempstr);
					cJSON_AddNumberToObject(char_json,"properties",ble_dev->service_p[i].char_p[j].char_info.properties);
					if(ble_dev->service_p[i].char_p[j].char_info.properties&ESP_GATT_CHAR_PROP_BIT_NOTIFY)
					{
						cJSON_AddNumberToObject(char_json,"notify_status",ble_dev->service_p[i].char_p[j].notify_state);
					}
					else
					{
						cJSON_AddNumberToObject(char_json,"notify_status",-1);
					}
					cJSON_AddItemToArray(service_char,char_json);
				}
				cJSON_AddItemToArray(service,service_json);
			}
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}





static void json_report_gb_get_service_result(ble_gb_cmd_result_t result,esp_bd_addr_t mac,ble_dev_info_t * ble_dev)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_GB_SERVICE))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);

		if(result==BLE_GB_CMD_SUCCESS && ble_dev!=NULL)
		{
			cJSON_AddNumberToObject(data,"mtu",ble_dev->mtu);
			cJSON *service = cJSON_CreateArray();
			cJSON_AddItemToObject(data,"service_array",service);
			for(uint8_t i=0 ; i<ble_dev->service_num ; i++)
			{
				cJSON *service_json = cJSON_CreateObject();
				if(ble_dev->service_p[i].service_info.uuid.len == ESP_UUID_LEN_16)
				{
					hex_reserve_to_string(tempstr,(uint8_t *)&ble_dev->service_p[i].service_info.uuid.uuid.uuid16,ESP_UUID_LEN_16);
				}
				else
					hex_reserve_to_string(tempstr,ble_dev->service_p[i].service_info.uuid.uuid.uuid128,ESP_UUID_LEN_128);
				cJSON_AddStringToObject(service_json,"service_uuid",tempstr);
				cJSON_AddNumberToObject(service_json,"type",ble_dev->service_p[i].service_info.is_primary ? 0:1 );
				cJSON *service_char = cJSON_CreateArray();
				cJSON_AddItemToObject(service_json,"char_array",service_char);
				for(uint8_t j=0 ; j<ble_dev->service_p[i].char_num ; j++)
				{
					cJSON *char_json = cJSON_CreateObject();
					if(ble_dev->service_p[i].char_p[j].char_info.uuid.len== ESP_UUID_LEN_16)
					{
						hex_reserve_to_string(tempstr,(uint8_t *)&ble_dev->service_p[i].char_p[j].char_info.uuid.uuid.uuid16,ESP_UUID_LEN_16);
					}
					else
					{
						hex_reserve_to_string(tempstr,ble_dev->service_p[i].char_p[j].char_info.uuid.uuid.uuid128,ESP_UUID_LEN_128);
					}
					cJSON_AddStringToObject(char_json,"char_uuid",tempstr);
					cJSON_AddNumberToObject(char_json,"properties",ble_dev->service_p[i].char_p[j].char_info.properties);
					if(ble_dev->service_p[i].char_p[j].char_info.properties&ESP_GATT_CHAR_PROP_BIT_NOTIFY)
					{
						cJSON_AddNumberToObject(char_json,"notify_status",ble_dev->service_p[i].char_p[j].notify_state);
					}
					else
					{
						cJSON_AddNumberToObject(char_json,"notify_status",-1);
					}
					cJSON_AddItemToArray(service_char,char_json);
				}
				cJSON_AddItemToArray(service,service_json);
			}
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}


static void json_report_gb_set_notify_result(ble_gb_cmd_result_t result,esp_bd_addr_t mac,ble_dev_uuid_t *uuid)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_GB_SWITCH_NOTIFY_RESULT))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);
		if(uuid->service_uuid.len == ESP_UUID_LEN_16)
		{
			hex_reserve_to_string(tempstr,(uint8_t *)&uuid->service_uuid.uuid.uuid16,ESP_UUID_LEN_16);
		}
		else
			hex_reserve_to_string(tempstr,uuid->service_uuid.uuid.uuid128,ESP_UUID_LEN_128);
		cJSON_AddStringToObject(data,"service_uuid",tempstr);
		if(uuid->char_uuid.len == ESP_UUID_LEN_16)
		{
			hex_reserve_to_string(tempstr,(uint8_t *)&uuid->char_uuid.uuid.uuid16,ESP_UUID_LEN_16);
		}
		else
			hex_reserve_to_string(tempstr,uuid->char_uuid.uuid.uuid128,ESP_UUID_LEN_128);
		cJSON_AddStringToObject(data,"char_uuid",tempstr);
	}
	else
		return;
	json_print_send_send_cmn(&root);
}


static void json_report_gb_read_result(ble_gb_cmd_result_t result,esp_bd_addr_t mac,ble_dev_uuid_t *uuid,uint8_t *buf,uint16_t len)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_GB_READ_CHAR_RESULT))
	{
		char tempstr[500]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);
		if(uuid->service_uuid.len == ESP_UUID_LEN_16)
		{
			hex_reserve_to_string(tempstr,(uint8_t *)&uuid->service_uuid.uuid.uuid16,ESP_UUID_LEN_16);
		}
		else
			hex_reserve_to_string(tempstr,uuid->service_uuid.uuid.uuid128,ESP_UUID_LEN_128);
		cJSON_AddStringToObject(data,"service_uuid",tempstr);
		if(uuid->char_uuid.len == ESP_UUID_LEN_16)
		{
			hex_reserve_to_string(tempstr,(uint8_t *)&uuid->char_uuid.uuid.uuid16,ESP_UUID_LEN_16);
		}
		else
			hex_reserve_to_string(tempstr,uuid->char_uuid.uuid.uuid128,ESP_UUID_LEN_128);
		cJSON_AddStringToObject(data,"char_uuid",tempstr);
		if(result == BLE_GB_CMD_SUCCESS)
		{
			hex_to_string(tempstr,buf,len);
			cJSON_AddStringToObject(data,"payload",tempstr);
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

static void json_report_gb_write_result(ble_gb_cmd_result_t result,esp_bd_addr_t mac,ble_dev_uuid_t *uuid,uint8_t *error_code)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_GB_WRITE_CHAR_RESULT))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"result_code",result);
		if(error_code)
		{
			cJSON_AddNumberToObject(data,"error_code", *error_code);
		}
		if(uuid->service_uuid.len == ESP_UUID_LEN_16)
		{
			hex_reserve_to_string(tempstr,(uint8_t *)&uuid->service_uuid.uuid.uuid16,ESP_UUID_LEN_16);
		}
		else
			hex_reserve_to_string(tempstr,uuid->service_uuid.uuid.uuid128,ESP_UUID_LEN_128);
		cJSON_AddStringToObject(data,"service_uuid",tempstr);
		if(uuid->char_uuid.len == ESP_UUID_LEN_16)
		{
			hex_reserve_to_string(tempstr,(uint8_t *)&uuid->char_uuid.uuid.uuid16,ESP_UUID_LEN_16);
		}
		else
			hex_reserve_to_string(tempstr,uuid->char_uuid.uuid.uuid128,ESP_UUID_LEN_128);
		cJSON_AddStringToObject(data,"char_uuid",tempstr);
	}
	else
		return;
	json_print_send_send_cmn(&root);
}


void json_report_gb_notify(esp_bd_addr_t mac,ble_dev_uuid_t *uuid,uint8_t *buf,uint16_t len)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_GB_NOTIFY))
	{
		char tempstr[500]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		if(uuid->service_uuid.len == ESP_UUID_LEN_16)
		{
			hex_reserve_to_string(tempstr,(uint8_t *)&uuid->service_uuid.uuid.uuid16,ESP_UUID_LEN_16);
		}
		else
			hex_reserve_to_string(tempstr,uuid->service_uuid.uuid.uuid128,ESP_UUID_LEN_128);
		cJSON_AddStringToObject(data,"service_uuid",tempstr);
		if(uuid->char_uuid.len == ESP_UUID_LEN_16)
		{
			hex_reserve_to_string(tempstr,(uint8_t *)&uuid->char_uuid.uuid.uuid16,ESP_UUID_LEN_16);
		}
		else
			hex_reserve_to_string(tempstr,uuid->char_uuid.uuid.uuid128,ESP_UUID_LEN_128);
		cJSON_AddStringToObject(data,"char_uuid",tempstr);
		hex_to_string(tempstr,buf,len);
		cJSON_AddStringToObject(data,"payload",tempstr);
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

void ble_conn_gb_comm_cb(ble_central_call_event_t event,ble_central_event_param_t * param)
{

	switch(event)
	{
		case BLE_CENTRAL_EVENT_CONN:
			break;
		case BLE_CENTRAL_EVENT_DISCON:
			{
				struct ble_conn_dev_list_t * dev =  ble_conn_dev_list_find_mac(param->discon.mac);
				//已有连接断开处理，这里均是异常断开连接，因为主动断开连接时，设备均已被删除
				if(dev)
				{
					if(dev->type == BLE_CONN_GB)
					{
						LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON gb err disc");
						json_report_ble_conn_discon(dev->mac,BLE_DISC_REASON_UNKNOW);

						//删除蓝牙连接设备列表中的设备
						ble_conn_dev_list_del_mac(dev->mac);

						//if ctrl no complete but discon, conn ctrl not del,so need del
						struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run(param->discon.mac,BLE_CONN_GB);
						if(ctrl)
						{
							ble_conn_ctrl_list_del_head();
						}
					}
					else
						return;
				}
				else
				{
					struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->discon.mac,BLE_CONN_GB);
					if(ctrl==NULL || (ctrl && ctrl->ctrl_type.gb!=BLE_GB_CONN_CTRL_CONN))
						return;
					LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_DISCON deal ctrl");
					//连接失败处理,主动断开连接不会进入这里

					json_report_gb_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
				}
			}
			break;
		case BLE_CENTRAL_EVENT_SRVC_DIS_CMPL:

			break;
		case BLE_CENTRAL_EVENT_MTU_UPDATE:
			{	//以MTU配置完成认为链接成功
				struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->mtu.mac,BLE_CONN_GB);
				if(ctrl==NULL || (ctrl  &&  ctrl->ctrl_type.gb!=BLE_GB_CONN_CTRL_CONN))
					return;
				LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_MTU_UPDATE");
				ble_conn_dev_list_add(ctrl->type,ctrl->mac);
				ble_dev_info_t *ble_info = ble_central_get_dev_info(ctrl->mac);
				json_report_gb_conn_result(BLE_CONN_SUCCESS,ctrl->mac,ble_info);
				ble_conn_ctrl_list_del_head();
			}
			break;
		case BLE_CENTRAL_EVENT_READ:
			{	
				struct ble_conn_dev_list_t * ble_conn =  ble_conn_dev_list_find_mac(param->read.mac);
				if(ble_conn==NULL  || (ble_conn && ble_conn->type !=BLE_CONN_GB))
					return;
				struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->read.mac,BLE_CONN_GB);
				if(ctrl==NULL || (ctrl  &&  ctrl->ctrl_type.gb!=BLE_GB_CONN_CTRL_READ))
					return;
				LOG(DLOG_INFO,"BLE_CENTRAL_EVENT_READ");
				//存在eddystone 设备没解锁前不能读取
				if(param->read.status != ESP_GATT_OK)
				{
					json_report_gb_read_result(BLE_GB_CMD_CHAR_NOT_SUPPORT,param->read.mac,&param->read.uuid,NULL,0);
				}
				else
				{
					json_report_gb_read_result(BLE_GB_CMD_SUCCESS,param->read.mac,&param->read.uuid,param->read.data,param->read.len);
				}
				ble_conn_ctrl_list_del_head();
			}
			break;
		case BLE_CENTRAL_EVENT_WRITE:
			{
				struct ble_conn_dev_list_t * ble_conn =  ble_conn_dev_list_find_mac(param->write.mac);
				if(ble_conn==NULL  || (ble_conn && ble_conn->type !=BLE_CONN_GB))
					return;
				struct ble_conn_ctrl_list_t* ctrl = ble_conn_ctrl_list_head_judge_mac_type_and_run( param->write.mac,BLE_CONN_GB);
				if(ctrl==NULL || (ctrl  &&  ctrl->ctrl_type.gb!=BLE_GB_CONN_CTRL_WRITE))
					return;
				if(param->write.write_result != ESP_GATT_OK)
				{
					json_report_gb_write_result(BLE_GB_CMD_WRITE_ERROR,param->write.mac,&param->write.uuid, &param->write.write_result);
				}
				else
				{
					json_report_gb_write_result(BLE_GB_CMD_SUCCESS,param->write.mac,&param->write.uuid, NULL);
				}
				ble_conn_ctrl_list_del_head();
			}
			break;
		case BLE_CENTRAL_EVENT_NOTIFY:
			{
				struct ble_conn_dev_list_t * ble_conn =  ble_conn_dev_list_find_mac(param->notify.mac);
				if(ble_conn==NULL  || (ble_conn && ble_conn->type !=BLE_CONN_GB))
					return;
				json_report_gb_notify(param->notify.mac,&param->notify.uuid,param->notify.data,param->notify.len);
			}
			break;
	}
}


void ble_conn_gb_ctrl_deal(void)
{
	struct ble_conn_ctrl_list_t *ctrl = ble_conn_ctrl_list_get_root();
	if(ctrl!=NULL  && ctrl->type==BLE_CONN_GB)
	{
	}
	else
		return;

	switch(ctrl->ctrl_type.gb)
	{
		case BLE_GB_CONN_CTRL_CONN:
		/*	if(get_ble_scan_state()==0)
			{
				json_report_gb_conn_result(BLE_CONN_FALSE_BLE_CLOSE,ctrl->mac,NULL,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}*/
			if(ble_conn_dev_list_find_mac(ctrl->mac))
			{

				json_report_gb_conn_result(BLE_CONN_FALSE_DEV_CONNECTED,ctrl->mac,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CONNECTED);
				break;
			}
			if(ble_conn_dev_list_num()>=MAX_BLE_CENTRAL_CONN_NUM)
			{
				json_report_gb_conn_result(BLE_CONN_FALSE_GW_MAX_CONN,ctrl->mac,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_GW_MAX_CONN);
				break;
			}
			
			struct gw_around_ble_list_t ble_dev;
			if(gw_around_ble_list_find_mac(ctrl->mac,&ble_dev))
			{
				//设备不支持链接
				if(ble_dev.connectable==0)
				{
					json_report_gb_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,ctrl->mac,NULL);
					ble_conn_ctrl_list_del_head();
					LOG(DLOG_INFO,"ble conn error=%d",BLE_CONN_FALSE_DEV_CANNOT_CONN);
				}
				else 
				{
					//防止上一次连接还没有断开完成，出现应用端认为无连接，但是驱动层认为还是有连接的情况
					if(ble_central_connect(ble_dev.conn_data))
					{

						ctrl->is_connecting = 1;
					}
					else
					{
						json_report_gb_conn_result(BLE_CONN_FALSE_CONN_FAIL,ctrl->mac,NULL);
						ble_conn_ctrl_list_del_head();

					}
				}
				break;
			}
			break;
		case BLE_GB_CONN_CTRL_GET_SERVICE:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_GB)
					{
						ble_dev_info_t *ble_info = ble_central_get_dev_info(ctrl->mac);
						json_report_gb_get_service_result(BLE_GB_CMD_SUCCESS,ctrl->mac,ble_info);
					}
					else
					{
						json_report_gb_get_service_result(BLE_GB_CMD_NO_SUPPORT,ctrl->mac,NULL);
					}
				}
				else
				{
					json_report_gb_get_service_result(BLE_GB_CMD_DEV_NOT_CONNECT,ctrl->mac,NULL);
				}
				ble_conn_ctrl_list_del_head();
			}
			break;
		case BLE_GB_CONN_CTRL_SET_NOTIFY:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_GB)
					{
						ble_dev_info_t *ble_info = ble_central_get_dev_info(ctrl->mac);
						if(ble_info)
						{
							ble_gb_cmd_result_t result;
							esp_gatt_char_prop_t prop = ble_central_get_char_prop(ctrl->mac,ctrl->uuid);
							if(prop&ESP_GATT_CHAR_PROP_BIT_NOTIFY  && (ctrl->buf[0]==BLE_UUID_OPEN_NOTIFY || ctrl->buf[0]==BLE_UUID_CLOSE_NOTIFY))
							{							 
								result = BLE_GB_CMD_SUCCESS;
								ble_central_set_notify_state(ctrl->mac,ctrl->uuid,ctrl->buf[0]);
							}
							else if(prop&ESP_GATT_CHAR_PROP_BIT_INDICATE && (ctrl->buf[0]==BLE_UUID_OPEN_INDICATE || ctrl->buf[0]==BLE_UUID_CLOSE_NOTIFY))
							{
								result = BLE_GB_CMD_SUCCESS;
								ble_central_set_notify_state(ctrl->mac,ctrl->uuid,ctrl->buf[0]);
							}
							else
							{
								result = BLE_GB_CMD_CHAR_NOT_SUPPORT;
							}
							json_report_gb_set_notify_result(result,ctrl->mac,&ctrl->uuid);
						}
					}
					else
					{
						json_report_gb_set_notify_result(BLE_GB_CMD_NO_SUPPORT,ctrl->mac,&ctrl->uuid);
					}
					
				}
				else
				{
					json_report_gb_set_notify_result(BLE_GB_CMD_DEV_NOT_CONNECT,ctrl->mac,&ctrl->uuid);
				}
				ble_conn_ctrl_list_del_head();
			}
			break;
		case BLE_GB_CONN_CTRL_READ:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_GB)
					{
						ble_dev_info_t *ble_info = ble_central_get_dev_info(ctrl->mac);
						if(ble_info)
						{
							esp_gatt_char_prop_t prop = ble_central_get_char_prop(ctrl->mac,ctrl->uuid);
							if(prop&ESP_GATT_CHAR_PROP_BIT_READ)
							{
								ble_central_read_char(ctrl->mac,ctrl->uuid);
							}
							else
							{
								json_report_gb_read_result(BLE_GB_CMD_CHAR_NOT_SUPPORT,ctrl->mac,&ctrl->uuid,NULL,0);
								ble_conn_ctrl_list_del_head();
							}
						}	
					}
					else
					{
						json_report_gb_read_result(BLE_GB_CMD_NO_SUPPORT,ctrl->mac,&ctrl->uuid,NULL,0);
						ble_conn_ctrl_list_del_head();
					}	
				}
				else
				{
					json_report_gb_read_result(BLE_GB_CMD_DEV_NOT_CONNECT,ctrl->mac,&ctrl->uuid,NULL,0);
					ble_conn_ctrl_list_del_head();
				}	
			}
			break;
		case BLE_GB_CONN_CTRL_WRITE:
			{
				struct ble_conn_dev_list_t *ble_dev = ble_conn_dev_list_find_mac(ctrl->mac);
				if(ble_dev)
				{
					if(ble_dev->type == BLE_CONN_GB)
					{
						ble_dev_info_t *ble_info = ble_central_get_dev_info(ctrl->mac);
						if(ble_info)
						{
							esp_gatt_char_prop_t prop = ble_central_get_char_prop(ctrl->mac,ctrl->uuid);
							if(prop&ESP_GATT_CHAR_PROP_BIT_WRITE_NR || prop&ESP_GATT_CHAR_PROP_BIT_WRITE)
							{
								if(ctrl->len>(ble_info->mtu-BLE_CMD_DATA_HEAD_LEN))
								{
									json_report_gb_write_result(BLE_GB_CMD_WRITE_MTU_LIMIT,ctrl->mac,&ctrl->uuid,NULL);
									ble_conn_ctrl_list_del_head();
								}
								else
								{
									ble_central_write_char(ctrl->mac,ctrl->uuid,ctrl->buf,ctrl->len);
								}
							}
							else
							{
								json_report_gb_write_result(BLE_GB_CMD_CHAR_NOT_SUPPORT,ctrl->mac,&ctrl->uuid,NULL);
								ble_conn_ctrl_list_del_head();
							}
						}
						
					}
					else
					{
						json_report_gb_write_result(BLE_GB_CMD_NO_SUPPORT,ctrl->mac,&ctrl->uuid,NULL);
						ble_conn_ctrl_list_del_head();
					}
				}
				else
				{
					json_report_gb_write_result(BLE_GB_CMD_DEV_NOT_CONNECT,ctrl->mac,&ctrl->uuid,NULL);
					ble_conn_ctrl_list_del_head();
				}		
			}
			break;
	}
}







void ble_conn_gb_wait_scan_conn_deal(void)
{
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_get_root();
	if(current==NULL)
		return;
	//设备类型不对，命令类型不对，设备正在连接都直接退出
	if(current->type!=BLE_CONN_GB || current->ctrl_type.gb!= BLE_GB_CONN_CTRL_CONN || current->is_connecting)
		return ;


	//未连接，且等待扫描超时
	if(timepassed_ms(current->timer,BLE_CONN_WAIT_SCAN_TIMEOUT))
	{
		json_report_gb_conn_result(BLE_CONN_FALSE_DEV_NOT_FOUND,current->mac,NULL);
		ble_conn_ctrl_list_del_head();
		return;
	}
			//设备被扫描到，发起连接
	struct gw_around_ble_list_t ble_dev;
	if(gw_around_ble_list_find_mac(current->mac,&ble_dev) )
	{
		if(ble_dev.connectable==0)
		{
			json_report_gb_conn_result(BLE_CONN_FALSE_DEV_CANNOT_CONN,current->mac,NULL);
			ble_conn_ctrl_list_del_head();
			return;
		}
		else
		{
			//防止上一次连接还没有断开完成，出现应用端认为无连接，但是驱动层认为还是有连接的情况
			if(ble_central_connect(ble_dev.conn_data))
			{
				LOG(DLOG_INFO,"ble connecting");
				current->is_connecting = 1;
			}
			else
			{
				json_report_gb_conn_result(BLE_CONN_FALSE_CONN_FAIL,current->mac,NULL);
				ble_conn_ctrl_list_del_head();
				LOG(DLOG_ERR,"ble_central_connect ret=0");
			}
			
		}
	}
}


