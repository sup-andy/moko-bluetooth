#include "json_msg_deal.h"
#include "system_port.h"
#include "ble_conn_comm.h"
#include "json_common.h"
#include "json_dev_param_protocol.h"

#include "bleserve.h"



static JSON_SEND_FUNC json_send_func=NULL;
extern bleserve_t syscfg;

static const char *TAG = "JSON_MSG";

uint8_t json_send(uint8_t *buf,uint16_t len)
{
	if(json_send_func)
	{
		return json_send_func(buf,len);
	}
	return 0;
}	

void json_send_init(JSON_SEND_FUNC func)
{
	json_send_func = func;
}

static uint8_t json_recv_legal_judgment(cJSON *root,cJSON **outdata,int *msg_id)
{
	if(root==NULL)
	{
		LOG(DLOG_ERR,"json_recv_legal_judgment root=NULL\r\n");
		return 0;
	}
	if(cjson_number_legal_judgment(root,"msg_id",msg_id,1000,3000))
	{
		LOG(DLOG_ERR,"json_recv_legal_judgment msgid error \r\n");
		return 0;
	}


	cJSON *device_info_json = cJSON_GetObjectItem(root, "device_info");
	if(device_info_json==NULL)
	{
		LOG(DLOG_ERR,"json_recv_legal_judgment no device_info\r\n");
		return 0;
	}
	//校验MAC地址是否匹配
	uint8_t mac[6];
	uint16_t len;
	json_msg_result_t result = cjson_hex_legal_judgment(device_info_json,"mac",6,6,mac,&len);
	if(result!=JSON_MSG_SUCCESS)
	{
		LOG(DLOG_ERR,"json_recv_legal_judgment write mac format error\r\n");
		return 0;
	}
	if(memcmp(mac,syscfg.serv.macaddr,6)!=0)
	{
		LOG(DLOG_ERR,"json_recv_legal_judgment write mac error\r\n");
		return 0;
	}

	*outdata = cJSON_GetObjectItem(root, "data");
	if(JSON_MSG_CMD_WRITE(*msg_id) && (*outdata==NULL))
	{
		LOG(DLOG_ERR,"json_recv_legal_judgment write no data\r\n");
		return 0;
	}

	return 1;
}
uint8_t json_msg_add_head(cJSON **head,uint16_t msg_id)
{
	cJSON *device_info;
	*head = cJSON_CreateObject();
	if(*head)
	{
		cJSON_AddNumberToObject(*head,"msg_id",msg_id);
		cJSON_AddItemToObject(*head, "device_info", device_info = cJSON_CreateObject());

		char mac_str[13] = {0};
		hex_to_string(mac_str,syscfg.serv.macaddr,6);
		cJSON_AddStringToObject(device_info,"mac",mac_str);
	}
	else
		return 0;

	return 1;
}

void json_print_send_send_rpc(cJSON **root)
{
    st_serv *serv = &syscfg.serv;
	if(root && *root)
	{
		serv->postbuff_rpc = cJSON_PrintUnformatted(*root);
		if(serv->postbuff_rpc)
		{
            serv->postlen_rpc = strlen(serv->postbuff_rpc);
			syscfg.serv.send_rpc(serv);
			safe_free(serv->postbuff_rpc);
		}
		cJSON_Delete(*root);
	}
}

void json_print_send_send_cmn(cJSON **root)
{
    st_serv *serv = &syscfg.serv;
	if(root && *root)
	{
		serv->postbuff_cmn = cJSON_PrintUnformatted(*root);
		if(serv->postbuff_cmn)
		{
            serv->postlen_cmn = strlen(serv->postbuff_cmn);
			syscfg.serv.send_cmn(serv);
			safe_free(serv->postbuff_cmn);
		}
		cJSON_Delete(*root);
	}
}

void json_print_send_scanpub(cJSON **root)
{
    st_serv *serv = &syscfg.serv;
	if(root && *root)
	{
		serv->postbuff = cJSON_PrintUnformatted(*root);
		if(serv->postbuff)
		{
            serv->postlen = strlen(serv->postbuff);
			syscfg.serv.send(serv);
			safe_free(serv->postbuff);
		}
		cJSON_Delete(*root);
	}
}
void json_msg_write_resp(uint16_t msgid,json_msg_result_t result_code)
{
	cJSON *root=NULL;
	if( json_msg_add_head(&root,msgid))
	{
		cJSON_AddNumberToObject(root,"result_code",result_code);

		result_code = (result_code>=UNKNOWN_ERROR)?UNKNOWN_ERROR:result_code;
		cJSON_AddStringToObject(root,"result_msg",get_error_code_string(result_code));
	}
	else
		return;
    uint16_t cmd = msgid - JSON_WRITE_CMD;
    if(cmd < JSON_CMD_BXP_B_D_CONN)
	    json_print_send_send_rpc(&root);
    else
        json_print_send_send_cmn(&root);
}


void json_msg_deal(uint8_t *buf,uint16_t len)
{
	int32_t msg_id;
	cJSON *msg_data_json =NULL;
	buf[len] = 0;
	cJSON *root = cJSON_Parse((char*)buf);
	LOG(DLOG_INFO,"json_msg_deal:%s",(char*)buf);
	if(json_recv_legal_judgment(root,&msg_data_json,&msg_id)==0)
		goto msg_deal_complete;
//	LOG(DLOG_INFO,"json_msg_deal id=%d",msg_id);
	json_dev_param_deal(msg_id, msg_data_json);
	ble_conn_comm_json_msg_deal(msg_id, msg_data_json);
	ble_conn_gb_json_msg_deal(msg_id, msg_data_json);
	ble_conn_bxp_b_d_json_msg_deal(msg_id,msg_data_json);
	ble_conn_bxp_b_cr_json_msg_deal(msg_id,msg_data_json);
	ble_conn_bxp_c_json_msg_deal(msg_id,msg_data_json);
	ble_conn_bxp_d_json_msg_deal(msg_id,msg_data_json);
	ble_conn_bxp_tag_json_msg_deal(msg_id,msg_data_json);
	ble_conn_bxp_s_json_msg_deal(msg_id,msg_data_json);
	ble_conn_mk_pir_json_msg_deal(msg_id,msg_data_json);
	ble_conn_mk_tof_json_msg_deal(msg_id,msg_data_json);

msg_deal_complete:

	if(NULL != root)
	{
		cJSON_Delete(root); 
		root = NULL;
	}
}

void json_msg_deal_rpc(uint8_t *buf,uint16_t len)
{
	int32_t msg_id;
	cJSON *msg_data_json =NULL;
	buf[len] = 0;
	cJSON *root = cJSON_Parse((char*)buf);
	LOG(DLOG_INFO,"json_msg_deal:%s",(char*)buf);
	if(json_recv_legal_judgment(root,&msg_data_json,&msg_id)==0)
		goto msg_deal_complete;
//	LOG(DLOG_INFO,"json_msg_deal id=%d",msg_id);
	json_dev_param_deal(msg_id, msg_data_json);

msg_deal_complete:

	if(NULL != root)
	{
		cJSON_Delete(root); 
		root = NULL;
	}
}

void json_msg_deal_cmn(uint8_t *buf,uint16_t len)
{
	int32_t msg_id;
	cJSON *msg_data_json =NULL;
	buf[len] = 0;
	cJSON *root = cJSON_Parse((char*)buf);
	LOG(DLOG_INFO,"json_msg_deal:%s",(char*)buf);
	if(json_recv_legal_judgment(root,&msg_data_json,&msg_id)==0)
		goto msg_deal_complete;
//	LOG(DLOG_INFO,"json_msg_deal id=%d",msg_id);
	ble_conn_comm_json_msg_deal(msg_id, msg_data_json);
	ble_conn_gb_json_msg_deal(msg_id, msg_data_json);
	ble_conn_bxp_b_d_json_msg_deal(msg_id,msg_data_json);
	ble_conn_bxp_b_cr_json_msg_deal(msg_id,msg_data_json);
	ble_conn_bxp_c_json_msg_deal(msg_id,msg_data_json);
	ble_conn_bxp_d_json_msg_deal(msg_id,msg_data_json);
	ble_conn_bxp_tag_json_msg_deal(msg_id,msg_data_json);
	ble_conn_bxp_s_json_msg_deal(msg_id,msg_data_json);
	ble_conn_mk_pir_json_msg_deal(msg_id,msg_data_json);
	ble_conn_mk_tof_json_msg_deal(msg_id,msg_data_json);

msg_deal_complete:

	if(NULL != root)
	{
		cJSON_Delete(root); 
		root = NULL;
	}
}


