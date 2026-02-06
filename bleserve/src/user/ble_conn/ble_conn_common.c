#include "ble_conn_common.h"
#include "system_port.h"
#include "json_msg_deal.h"


static const char *TAG = "ble_conn_common";


static gw_list_root_t gw_around_list_root = {0};
static uint16_t gw_around_list_root_no = 0;

static struct ble_conn_dev_list_t *ble_conn_dev_list_root=NULL;
static struct ble_conn_ctrl_list_t *ble_conn_ctrl_list_root=NULL;




static pthread_mutex_t ble_conn_dev_lock;     //BLE dev控制锁
static pthread_mutex_t ble_conn_ctrl_lock;     //BLE控制锁
static pthread_mutex_t gw_around_dev_lock;     //BLE控制锁


void ble_uuid128_change_uuid16_offset(const uint8_t *uuid128_in,uint8_t* uuid128_out,uint16_t uuid16)
{
	if(uuid128_in==NULL || uuid128_out==NULL)
		return;
	uint8_t *uuid16_offset = uuid128_out + 12;
	memcpy(uuid128_out,uuid128_in,16);
	*((uint16_t*)uuid16_offset) = uuid16;
} 
uint16_t get_ble_uuid128_uuid16_offset(const uint8_t *uuid128_in)
{
	if(uuid128_in==NULL)
		return 0;
	uint16_t uuid16 = *((uint16_t*)(uuid128_in+12));
	return uuid16;
}

static void gw_around_ble_list_add(struct gw_around_ble_list_t *ble_dev)
{
    if (ble_dev == NULL) {
        return;
    }

    // 创建新节点
    struct gw_around_ble_list_t *new_node = (struct gw_around_ble_list_t *)malloc(sizeof(struct gw_around_ble_list_t));
    if (!new_node) {
        return;
    }

    memset(new_node, 0, sizeof(struct gw_around_ble_list_t));

    new_node->connectable = ble_dev->connectable;
    new_node->conn_data   = ble_dev->conn_data;
    new_node->mac_key = mac_to_u64(new_node->conn_data.mac);
    new_node->timer       = get_sys_time_ms();
    new_node->next        = NULL;

    gw_list_root_t *root = &gw_around_list_root;

    // 尾插：O(1)
    if (root->tail) {
        root->tail->next = new_node;
    } else {
        // 链表为空 => head = tail = new_node
        root->head = new_node;
    }

    root->tail = new_node;
    root->count++;
}

#if 0
static uint16_t gw_around_ble_list_num(void)
{
    uint16_t len = 0;
    struct gw_around_ble_list_t *current = gw_around_list_root;
    while(current!=NULL)
    {
        len ++;
        current = current->next;
    }
    return len;
}
#endif
static uint16_t gw_around_ble_list_num(void)
{
    return gw_around_list_root_no;
}


static void gw_around_ble_list_del_head(void)
{
    gw_list_root_t *root = &gw_around_list_root;

    if (!root->head) {
        return;
    }

    struct gw_around_ble_list_t *node = root->head;
    root->head = node->next;

    if (root->head == NULL) {
        // 删除的是最后一个节点
        root->tail = NULL;
    }

    safe_free(node);
    root->count--;
}


uint8_t gw_around_ble_list_find_mac(esp_bd_addr_t mac, struct gw_around_ble_list_t *ble_dev)
{
    pthread_mutex_lock(&gw_around_dev_lock);

    struct gw_around_ble_list_t *current = gw_around_list_root.head;

    while (current) {
        if (memcmp(current->conn_data.mac, mac, sizeof(esp_bd_addr_t)) == 0) {
            *ble_dev = *current;
            pthread_mutex_unlock(&gw_around_dev_lock);
            return 1;
        }
        current = current->next;
    }

    pthread_mutex_unlock(&gw_around_dev_lock);
    return 0;
}

void gw_around_ble_list_free(void)
{
    pthread_mutex_lock(&gw_around_dev_lock);

    gw_list_root_t *root = &gw_around_list_root;
    struct gw_around_ble_list_t *current = root->head;

    while (current) {
        struct gw_around_ble_list_t *next = current->next;
        safe_free(current);
        current = next;
    }

    root->head = NULL;
    root->tail = NULL;
    root->count = 0;

    pthread_mutex_unlock(&gw_around_dev_lock);
}

void gw_around_ble_dev_add(struct gw_around_ble_list_t *ble_dev)
{
    if (!ble_dev)
        return;

    uint64_t mac_key = mac_to_u64(ble_dev->conn_data.mac);

    pthread_mutex_lock(&gw_around_dev_lock);

    gw_list_root_t *root = &gw_around_list_root;
    struct gw_around_ble_list_t *cur = root->head;

    // 查找是否存在同 MAC
    while (cur) {
        if (cur->mac_key == mac_key) {

            /*
             * 直接原地更新
             * 不改变链表结构，不 malloc/free
             */
            cur->connectable = ble_dev->connectable;
            cur->conn_data   = ble_dev->conn_data;
            cur->timer       = get_sys_time_ms();
            // mac_key 不需要更新（相同）

            pthread_mutex_unlock(&gw_around_dev_lock);
            return;
        }

        cur = cur->next;
    }

    // 不存在，且链表满，删除头节点
    if (root->count >= MAX_GW_AROUND_BLE_DEV_NUM) {
        gw_around_ble_list_del_head();
    }

    // 新节点尾插
    gw_around_ble_list_add(ble_dev);

    pthread_mutex_unlock(&gw_around_dev_lock);
}


void gw_around_ble_dev_deal(void)
{
    pthread_mutex_lock(&gw_around_dev_lock);

    gw_list_root_t *root = &gw_around_list_root;

    if (root->head &&
        timepassed_ms(root->head->timer, GW_AROUND_BLE_DEV_TIMEOUT)) {
        gw_around_ble_list_del_head();
    }

    if (root->count > MAX_GW_AROUND_BLE_DEV_NUM) {
        gw_around_ble_list_del_head();
    }

    pthread_mutex_unlock(&gw_around_dev_lock);
}

void gw_around_dev_printf(void)
{
    pthread_mutex_lock(&gw_around_dev_lock);

    struct gw_around_ble_list_t *cur = gw_around_list_root.head;

    while (cur) {
        printf("gw mac=%02x%02x%02x%02x%02x%02x\n",
               cur->conn_data.mac[0],
               cur->conn_data.mac[1],
               cur->conn_data.mac[2],
               cur->conn_data.mac[3],
               cur->conn_data.mac[4],
               cur->conn_data.mac[5]);
        cur = cur->next;
    }

    pthread_mutex_unlock(&gw_around_dev_lock);
}




void ble_conn_dev_list_add(ble_conn_type_t type,esp_bd_addr_t mac)
{
	pthread_mutex_lock(&ble_conn_dev_lock);
	struct ble_conn_dev_list_t *current = ble_conn_dev_list_root;
    struct ble_conn_dev_list_t *new_node = NULL;
	

    uint16_t mallo_len = sizeof(struct ble_conn_dev_list_t );
    new_node = (struct ble_conn_dev_list_t*)malloc(mallo_len);
 
    if(new_node==NULL)
    {
    	pthread_mutex_unlock(&ble_conn_dev_lock);
        return;
    }
    memset((uint8_t *)new_node,0,sizeof(struct ble_conn_dev_list_t));
	
	new_node->type = type;
	memcpy(new_node->mac,mac,6);
	new_node->conn_timeout_timer = get_sys_time_ms();
    if(current == NULL)
    {
        ble_conn_dev_list_root = new_node;
    }
    else
    {
        while(current->next!=NULL)
            current = current->next;
        current->next = new_node;
    }
	pthread_mutex_unlock(&ble_conn_dev_lock);
}
uint8_t ble_conn_dev_list_num(void)
{
    uint16_t len = 0;
	pthread_mutex_lock(&ble_conn_dev_lock);
    struct ble_conn_dev_list_t *current = ble_conn_dev_list_root;
    while(current!=NULL)
    {
        len ++;
        current = current->next;
    }
	pthread_mutex_unlock(&ble_conn_dev_lock);
    return len;
}
void ble_conn_dev_list_free(void)
{
	pthread_mutex_lock(&ble_conn_dev_lock);
    struct ble_conn_dev_list_t *current = ble_conn_dev_list_root;
    while(current!=NULL)
    {
        ble_conn_dev_list_root = ble_conn_dev_list_root->next;
        safe_free(current);
        current = ble_conn_dev_list_root;
    }
	pthread_mutex_unlock(&ble_conn_dev_lock);
	ble_central_discon_all();
}
struct ble_conn_dev_list_t *  ble_conn_dev_list_find_mac(esp_bd_addr_t mac)
{
	pthread_mutex_lock(&ble_conn_dev_lock);
    struct ble_conn_dev_list_t *current = ble_conn_dev_list_root;
    while(current!=NULL)
    {
   		if(memcmp(current->mac,mac,6)==0)
   		{
   			pthread_mutex_unlock(&ble_conn_dev_lock);
   			return current;
   		}
      	current = current->next;
    }
	pthread_mutex_unlock(&ble_conn_dev_lock);
	return NULL;
}
struct ble_conn_dev_list_t *  ble_conn_dev_list_find_mac_and_type(esp_bd_addr_t mac,ble_conn_type_t type)
{
	pthread_mutex_lock(&ble_conn_dev_lock);
    struct ble_conn_dev_list_t *current = ble_conn_dev_list_root;
    while(current!=NULL)
    {
   		if(memcmp(current->mac,mac,6)==0 && current->type==type)
   		{
   		pthread_mutex_unlock(&ble_conn_dev_lock);
   			return current;
   		}
      	current = current->next;
    }
	pthread_mutex_unlock(&ble_conn_dev_lock);
	return NULL;
}

void ble_conn_dev_list_del_mac(esp_bd_addr_t mac)
{
	pthread_mutex_lock(&ble_conn_dev_lock);
    struct ble_conn_dev_list_t *current = ble_conn_dev_list_root;
	struct ble_conn_dev_list_t *pre=NULL;
    while(current!=NULL)
    {
        if(memcmp(current->mac,mac,ESP_BD_ADDR_LEN)==0)
        {
        	if(current==ble_conn_dev_list_root)
        	{	
        		ble_conn_dev_list_root = ble_conn_dev_list_root->next;
        	}
			else
			{
				pre->next = current->next;
			}
			ble_central_discon_mac(mac);
			safe_free(current);
			pthread_mutex_unlock(&ble_conn_dev_lock);
			return;
        }
       	pre = current;
        current = current->next;
    }
	pthread_mutex_unlock(&ble_conn_dev_lock);
}


struct ble_conn_dev_list_t *ble_conn_dev_list_get_root(void)
{
	pthread_mutex_lock(&ble_conn_dev_lock);
	struct ble_conn_dev_list_t *current = ble_conn_dev_list_root;
	pthread_mutex_unlock(&ble_conn_dev_lock);
	return current;
}












void ble_conn_ctrl_list_add(struct ble_conn_ctrl_list_t *ctrl)
{
	if(ctrl==NULL)
		return;
	pthread_mutex_lock(&ble_conn_ctrl_lock);
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_root;
    struct ble_conn_ctrl_list_t *new_node = NULL;
	
    uint16_t mallo_len = sizeof(struct ble_conn_ctrl_list_t ) +ctrl->len ;
    new_node = (struct ble_conn_ctrl_list_t*)malloc(mallo_len);
    if(new_node==NULL)
    {
    	pthread_mutex_unlock(&ble_conn_ctrl_lock);
        return;
    }
    memset((uint8_t *)new_node,0,mallo_len);
	if(ctrl->dfu_firmware_url && strlen(ctrl->dfu_firmware_url))
	{
		new_node->dfu_firmware_url = malloc(strlen(ctrl->dfu_firmware_url)+1);
		if(new_node->dfu_firmware_url==NULL)
		{
			safe_free(new_node);
			pthread_mutex_unlock(&ble_conn_ctrl_lock);
       		return;
		}
		memset(new_node->dfu_firmware_url,0,strlen(ctrl->dfu_firmware_url)+1);
		strcpy(new_node->dfu_firmware_url,ctrl->dfu_firmware_url);
	}
	if(ctrl->dfu_init_data_url && strlen(ctrl->dfu_init_data_url))
	{
		new_node->dfu_init_data_url = malloc(strlen(ctrl->dfu_init_data_url)+1);
		if(new_node->dfu_init_data_url==NULL)
		{
			safe_free(new_node->dfu_firmware_url);
			safe_free(new_node);
			pthread_mutex_unlock(&ble_conn_ctrl_lock);
       		return;
		}
		memset(new_node->dfu_init_data_url,0,strlen(ctrl->dfu_init_data_url)+1);
		strcpy(new_node->dfu_init_data_url,ctrl->dfu_init_data_url);
	}
	
	new_node->type = ctrl->type;
	memcpy(new_node->mac,ctrl->mac,6);
	new_node->ctrl_type = ctrl->ctrl_type;
	new_node->multi_type = ctrl->multi_type;
	new_node->timer = get_sys_time_ms();
	new_node->uuid = ctrl->uuid;
	new_node->len = ctrl->len;
	if(ctrl->len)
	{
		new_node->buf = (uint8_t *)new_node+sizeof(struct ble_conn_ctrl_list_t );
		memcpy(new_node->buf,ctrl->buf,ctrl->len);
	}
    if(current == NULL)
    {
        ble_conn_ctrl_list_root = new_node;
    }
    else
    {
        while(current->next!=NULL)
            current = current->next;
        current->next = new_node;
    }
	pthread_mutex_unlock(&ble_conn_ctrl_lock);
}

struct ble_conn_ctrl_list_t* ble_conn_ctrl_list_head_judge_mac_and_run(esp_bd_addr_t mac)
{
	pthread_mutex_lock(&ble_conn_ctrl_lock);
    struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_root;
	if(current!=NULL && memcmp(current->mac,mac,6)==0 && current->ctrl_is_run)
	{
    	pthread_mutex_unlock(&ble_conn_ctrl_lock);
		return current;
	}
	pthread_mutex_unlock(&ble_conn_ctrl_lock);
	return NULL;
}

struct ble_conn_ctrl_list_t* ble_conn_ctrl_list_head_judge_mac_type_and_run(esp_bd_addr_t mac,ble_conn_type_t type)
{
	pthread_mutex_lock(&ble_conn_ctrl_lock);
    struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_root;
	if(current!=NULL &&memcmp(current->mac,mac,6)==0 && current->ctrl_is_run && current->type==type)
    {
    	pthread_mutex_unlock(&ble_conn_ctrl_lock);
    	return current;
    }
	pthread_mutex_unlock(&ble_conn_ctrl_lock);
	return NULL;
}


struct ble_conn_ctrl_list_t* ble_conn_ctrl_list_head_judge_dfu(void)
{
	pthread_mutex_lock(&ble_conn_ctrl_lock);
    struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_root;
    if(current!=NULL)
    {
        if(current->type==BLE_CONN_ALL && current->ctrl_type.all ==BLE_ALL_DEV_DFU )
        {
        	pthread_mutex_unlock(&ble_conn_ctrl_lock);
        	return current;
        }
    }
	pthread_mutex_unlock(&ble_conn_ctrl_lock);
	return NULL;
}



void ble_conn_ctrl_list_free(void)
{
	pthread_mutex_lock(&ble_conn_ctrl_lock);
    struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_root;
    while(current!=NULL)
    {
        ble_conn_ctrl_list_root = ble_conn_ctrl_list_root->next;
		safe_free(current->dfu_firmware_url);
		safe_free(current->dfu_init_data_url);
        safe_free(current);
        current = ble_conn_ctrl_list_root;
    }
	pthread_mutex_unlock(&ble_conn_ctrl_lock);
}
void ble_conn_ctrl_list_del_head(void)
{
	pthread_mutex_lock(&ble_conn_ctrl_lock);
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_root;
	if(current)
	{
		ble_conn_ctrl_list_root = ble_conn_ctrl_list_root->next;
		safe_free(current->dfu_firmware_url);
		safe_free(current->dfu_init_data_url);
		safe_free(current);
	}
	pthread_mutex_unlock(&ble_conn_ctrl_lock);
}

struct ble_conn_ctrl_list_t *ble_conn_ctrl_list_get_root(void)
{
	pthread_mutex_lock(&ble_conn_ctrl_lock);
	struct ble_conn_ctrl_list_t *current = ble_conn_ctrl_list_root;
	pthread_mutex_unlock(&ble_conn_ctrl_lock);
	return current;
}










void json_report_ble_conn_discon(esp_bd_addr_t mac,ble_dev_disc_reason_t reason)
{
	cJSON *root = NULL;
	cJSON *data = NULL;
	if( json_msg_add_head(&root,JSON_REPORT_CMD+JSON_CMD_BLE_DISCON_REASON))
	{
		char tempstr[60]={0};
		cJSON_AddItemToObject(root, "data", data = cJSON_CreateObject());
		hex_to_string(tempstr,mac,6);
		cJSON_AddStringToObject(data,"mac",tempstr);
		cJSON_AddNumberToObject(data,"reason",reason);
	}
	else
		return;
	json_print_send_send_cmn(&root);
}

void ble_conn_comm_init_mutex()
{
    pthread_mutex_init(&ble_conn_ctrl_lock,NULL);
    pthread_mutex_init(&ble_conn_dev_lock,NULL);
    pthread_mutex_init(&gw_around_dev_lock,NULL);
}



