#include <curl/curl.h>
#include "ble_conn_dfu_common.h"
#include "system_port.h"
#include "json_msg_deal.h"
#include "ble_conn_common.h"


static const char *TAG = "BLE_CONN_DFU_COMMON";



static struct ble_multi_dfu_ctrl_list_t *ble_multi_dev_ctrl_list_root = NULL;




void ble_conn_multi_dfu_ctrl_list_add(ble_conn_dfu_ctrl_t *dev)
{
	struct ble_multi_dfu_ctrl_list_t *current = ble_multi_dev_ctrl_list_root;
    struct ble_multi_dfu_ctrl_list_t *new_node = NULL;
	

    uint16_t mallo_len = sizeof(struct ble_multi_dfu_ctrl_list_t );
    new_node = (struct ble_multi_dfu_ctrl_list_t*)malloc(mallo_len);
 
    if(new_node==NULL)
    {
        return;
    }
    memset((uint8_t *)new_node,0,sizeof(struct ble_multi_dfu_ctrl_list_t));
	
	memcpy(&new_node->dev,dev,sizeof(ble_conn_dfu_ctrl_t));
	
    if(current == NULL)
    {
        ble_multi_dev_ctrl_list_root = new_node;
    }
    else
    {
        while(current->next!=NULL)
            current = current->next;
        current->next = new_node;
    }
}

void ble_conn_multi_dfu_ctrl_list_del(esp_bd_addr_t mac)
{
	struct ble_multi_dfu_ctrl_list_t *current = ble_multi_dev_ctrl_list_root;
	struct ble_multi_dfu_ctrl_list_t *pre=NULL;
    while(current!=NULL)
    {
        if(memcmp(current->dev.mac,mac,ESP_BD_ADDR_LEN)==0)
        {
        	if(current==ble_multi_dev_ctrl_list_root)
        	{	
        		ble_multi_dev_ctrl_list_root = ble_multi_dev_ctrl_list_root->next;
        	}
			else
			{
				pre->next = current->next;
			}
			safe_free(current);
			return;
        }
       	pre = current;
        current = current->next;
    }
}
struct ble_multi_dfu_ctrl_list_t * ble_conn_multi_dfu_ctrl_list_find(esp_bd_addr_t mac)
{
	struct ble_multi_dfu_ctrl_list_t *current = ble_multi_dev_ctrl_list_root;
    while(current!=NULL)
    {
        if(memcmp(current->dev.mac,mac,ESP_BD_ADDR_LEN)==0)
        {
			return current;
        }
        current = current->next;
    }
	return NULL;
}

void ble_conn_multi_dfu_ctrl_list_set_status(esp_bd_addr_t mac,ble_multi_dfu_status_t status)
{
	struct ble_multi_dfu_ctrl_list_t *current = ble_multi_dev_ctrl_list_root;
    while(current!=NULL)
    {
        if(memcmp(current->dev.mac,mac,ESP_BD_ADDR_LEN)==0)
        {
			current->status = status;
			return;
        }
        current = current->next;
    }
}
void ble_conn_multi_dfu_ctrl_list_free(void)
{
	struct ble_multi_dfu_ctrl_list_t *current = ble_multi_dev_ctrl_list_root;
    while(current!=NULL)
    {
        ble_multi_dev_ctrl_list_root = ble_multi_dev_ctrl_list_root->next;
        safe_free(current);
        current = ble_multi_dev_ctrl_list_root;
    }
}
uint8_t ble_conn_multi_dfu_find_need_ctrl_num(void)
{
	struct ble_multi_dfu_ctrl_list_t *current = ble_multi_dev_ctrl_list_root;
	uint8_t num = 0;
	while(current!=NULL)
    {
		if(current->status == BLE_MULTI_DFU_NO_FOUND)
		{
			num ++;
		}
        current = current->next;
    }
	return num;
}
struct ble_multi_dfu_ctrl_list_t * ble_conn_multi_dfu_find_conn_dev(void *ble_dev)
{
	struct ble_multi_dfu_ctrl_list_t *current = ble_multi_dev_ctrl_list_root;
    while(current!=NULL)
    {
		if(current->status == BLE_MULTI_DFU_NO_FOUND)
		{
			if(gw_around_ble_list_find_mac(current->dev.mac,(struct gw_around_ble_list_t*)ble_dev))
			{
				return current;
			}
		}
        current = current->next;
    }
	return NULL;
}

struct ble_multi_dfu_ctrl_list_t *ble_conn_multi_dfu_ctrl_list_get_root(void)
{
	return ble_multi_dev_ctrl_list_root;
}



void ble_dfu_file_read(uint32_t addr,uint8_t *buf,uint32_t len)
{
    if((addr + len) > MAX_DFU_FILE_SIZE)
        return;

    FILE *fp = fopen(DFU_BEACON_FW_PATH, "rb");
    if(!fp)
    {
        LOG(DLOG_ERR, "fopen failed");
        return;
    }

    // 跳到指定偏移
    if(fseek(fp, addr, SEEK_SET) != 0)
    {
        LOG(DLOG_ERR, "fseek failed");
        fclose(fp);
        return;
    }

    size_t read_len = fread(buf, 1, len, fp);
    if(read_len != len)
    {
        LOG(DLOG_ERR, "ble_dfu_file_read: read %zu bytes, expected %u\n", read_len, len);
    }

    fclose(fp);
}






static bool ble_dfu_flag ;
void set_ble_dfu_flag(bool state)
{
	ble_dfu_flag = state;
}
bool get_ble_dfu_flag(void)
{
	return ble_dfu_flag;
}

static size_t http_fwrite(void *buffer, size_t size, size_t nmemb, void *stream)
{
	return fwrite(buffer, size, nmemb, stream);
}



uint32_t ble_dfu_http_download_task(const char *url, const char *filepath, int timeout)
{
    assert(url);
    assert(filepath);

    uint32_t total_size = 0;
    CURL *curl = NULL;
    long http_code = 0;
    FILE *stream = NULL;

    // 打开文件，"wb" 模式会覆盖原文件
    remove(filepath);
    stream = fopen(filepath, "wb");
    if(!stream)
    {
        LOG(DLOG_ERR, "open %s file failed!", filepath);
        return 0;
    }

    curl = curl_easy_init();
    if(!curl)
    {
        LOG(DLOG_ERR, "curl_easy_init failed!");
        safe_fclose(stream);
        return 0;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, timeout);
    curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, http_fwrite);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, stream);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L); // 支持跳转

    int ret = curl_easy_perform(curl);
    if(ret != CURLE_OK)
    {
        LOG(DLOG_ERR, "curl_easy_perform error=%d (%s)!", ret, curl_easy_strerror(ret));
        goto out;
    }

    ret = curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    if(ret != CURLE_OK)
    {
        LOG(DLOG_ERR, "curl_easy_getinfo error=%d!", ret);
        goto out;
    }

    if(http_code != 200)
    {
        LOG(DLOG_NOTICE, "url(%s) httpcode=%ld!", url, http_code);
        goto out;
    }

    // 获取实际下载文件大小
    double cl;
    ret = curl_easy_getinfo(curl, CURLINFO_SIZE_DOWNLOAD, &cl);
    if((ret == CURLE_OK) && (cl > 0))
    {
        total_size = (uint32_t)cl;
    }

    // 检查文件大小限制
    if(total_size > MAX_DFU_FILE_SIZE)
    {
        LOG(DLOG_ERR, "Downloaded file too large: %u bytes!", total_size);
        remove(filepath);
        total_size = 0;
    }
    else
    {
        LOG(DLOG_INFO, "Download success: %u bytes saved to %s", total_size, filepath);
    }

out:
    curl_easy_cleanup(curl);
    safe_fclose(stream);
    return total_size;
}







void json_report_ble_dfu_status(esp_bd_addr_t mac,ble_dfu_status_t status)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BLE_DFU_STATUS))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"status",status);
	}
	else
		return;
	json_print_send_send_cmn(&root);
}
void json_report_ble_dfu_percent(esp_bd_addr_t mac,uint8_t percent)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BLE_DFU_PRECENT))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"percent",percent);
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

void json_report_ble_multi_dfu_result(ble_multi_dfu_result_t result,struct ble_multi_dfu_ctrl_list_t *list)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BLE_DFU_RESULT))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		cJSON_AddNumberToObject(data,"multi_dfu_result_code",result);
		if(result==MULIT_DFU_COMPLETE)
		{
			cJSON *fail_dev = cJSON_CreateArray();
			cJSON_AddItemToObject(data,"fail_dev",fail_dev);
			struct ble_multi_dfu_ctrl_list_t *current = list;
			while(current!=NULL)
			{
				cJSON *object = cJSON_CreateObject();
				hex_to_string(tempstr,current->dev.mac,6);
				cJSON_AddStringToObject(object,"mac",tempstr);
				cJSON_AddNumberToObject(object,"reason",current->status);
				cJSON_AddItemToArray(fail_dev,object);
				current = current->next;
			}
		}
	}
	else
		return;
	json_print_send_send_cmn(&root);
}



