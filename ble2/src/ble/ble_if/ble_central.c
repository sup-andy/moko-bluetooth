#include "ble_central.h"
#include "ble_init.h"
#include "system_port.h"


#define GATTC_TAG 	"GATTC"

#define PROFILE_NUM     	1
#define PROFILE_A_APP_ID 	0

#define INVALID_HANDLE		0

typedef enum
{
	BLE_NOTIFY_CALL = 0,
	BLE_READ_CALL
}ble_recv_call_t;

static ble_conn_status_t ble_central_conn_state = BLE_CENTRAL_DISCONNECT;

static BLE_CENTRAL_CALL ble_central_call = NULL;
static ble_central_event_param_t ble_central_event_param;
static pthread_mutex_t  ble_dev_list_lock;



static struct ble_dev_list_t *ble_dev_list_root=NULL;

static void ble_central_dev_free(ble_dev_info_t *ble_dev);
static void gattc_profile_a_event_handler(esp_gattc_cb_event_t event, esp_gatt_if_t gattc_if, esp_ble_gattc_cb_param_t *param);



static void ble_dev_list_add(esp_gatt_if_t gattc_if,uint16_t conn_id,esp_bd_addr_t mac)
{
    pthread_mutex_lock(&ble_dev_list_lock);
	struct ble_dev_list_t *current = ble_dev_list_root;
    struct ble_dev_list_t *new_node = NULL;
	
    uint16_t mallo_len = sizeof(struct ble_dev_list_t );
    new_node = (struct ble_dev_list_t*)malloc(mallo_len);  
    if(new_node==NULL)
    {
        pthread_mutex_unlock(&ble_dev_list_lock);
        return;
    }
    memset((uint8_t *)new_node,0,sizeof(struct ble_dev_list_t));
	new_node->ble_dev.gattc_if = gattc_if;
	new_node->ble_dev.conn_id = conn_id;
	memcpy(new_node->ble_dev.mac,mac,6);
    if(current == NULL)
    {
        ble_dev_list_root = new_node;
    }
    else
    {
        while(current->next!=NULL)
            current = current->next;
        current->next = new_node;
    }
	pthread_mutex_unlock(&ble_dev_list_lock);
}

uint8_t ble_dev_list_num()
{
    uint16_t len = 0;
	pthread_mutex_lock(&ble_dev_list_lock);
    struct ble_dev_list_t *current = ble_dev_list_root;
    while(current!=NULL)
    {
        len ++;
        current = current->next;
    }
	pthread_mutex_unlock(&ble_dev_list_lock);
    return len;
}
static void ble_dev_list_del_node(esp_bd_addr_t mac)
{
	pthread_mutex_lock(&ble_dev_list_lock);
    struct ble_dev_list_t *current = ble_dev_list_root;
	struct ble_dev_list_t *pre=NULL;
    while(current!=NULL)
    {
        if(memcmp(current->ble_dev.mac,mac,ESP_BD_ADDR_LEN)==0)
        {
        	if(current==ble_dev_list_root)
        	{	
        		ble_dev_list_root = ble_dev_list_root->next;
        	}
			else
			{
				pre->next = current->next;
			}
			//20230714 by ysh，这里只做资源的释放
		//	sl_esp_ble_gattc_close(current->ble_dev.gattc_if,current->ble_dev.conn_id);
			ble_central_dev_free(&current->ble_dev);
			safe_free(current);
			pthread_mutex_unlock(&ble_dev_list_lock);
			return;
        }
       	pre = current;
        current = current->next;
    }
	pthread_mutex_unlock(&ble_dev_list_lock);
}

static void ble_dev_list_free()
{
	pthread_mutex_lock(&ble_dev_list_lock);
    struct ble_dev_list_t *current = ble_dev_list_root;
    while(current!=NULL)
    {
    //    ble_dev_list_root = ble_dev_list_root->next;
		//20251009 by ysh,为了避免扫描对连接断开的影响，先关闭扫描
		ble_central_conn_state = BLE_CENTRAL_DISCONNECTING;
		ble_scan_stop();
		usleep(50 * 1000);   // 50 ms
		//20230714 by ysh,这里只做连接的断开，资源释放由中断进行
		sl_esp_ble_gattc_close(current->ble_dev.gattc_if,current->ble_dev.conn_id);
	//	ble_central_dev_free(&current->ble_dev);
    //    safe_free(current);
    //    current = ble_dev_list_root;
    	current = current->next;
    }
	pthread_mutex_unlock(&ble_dev_list_lock);
}

static struct ble_dev_list_t *ble_dev_list_find_by_mac(esp_bd_addr_t mac)
{
	pthread_mutex_lock(&ble_dev_list_lock);
	struct ble_dev_list_t *current = ble_dev_list_root;
	while(current!=NULL)
    {
        if(memcmp(current->ble_dev.mac,mac,ESP_BD_ADDR_LEN)==0)
        {
        	pthread_mutex_unlock(&ble_dev_list_lock);
			return current;
        }
        current = current->next;
    }
	pthread_mutex_unlock(&ble_dev_list_lock);
	return NULL;
}
static struct ble_dev_list_t *ble_dev_list_find_by_conn_id(uint16_t conn_id)
{	pthread_mutex_lock(&ble_dev_list_lock);
	struct ble_dev_list_t *current = ble_dev_list_root;
	while(current!=NULL)
    {
        if(current->ble_dev.conn_id == conn_id)
        {
			pthread_mutex_unlock(&ble_dev_list_lock);
			return current;
        }
        current = current->next;
    }
	pthread_mutex_unlock(&ble_dev_list_lock);
	return NULL;
}

uint8_t get_ble_central_conn_num(void)
{
	return ble_dev_list_num();
}


struct gattc_profile_inst {
    SL_GATTC_EVENT_CALLBACK gattc_cb;
    uint16_t gattc_if;
};
/* One gatt-based profile one app_id and one gattc_if, this array will store the gattc_if returned by ESP_GATTS_REG_EVT */
static struct gattc_profile_inst gl_profile_tab[PROFILE_NUM] = {
    [PROFILE_A_APP_ID] = {
        .gattc_cb = gattc_profile_a_event_handler,
        .gattc_if = ESP_GATT_IF_NONE,       /* Not get the gatt_if, so initial is ESP_GATT_IF_NONE */
    },
};

const esp_ble_gap_conn_params_t phy_1m_conn_params = {
    .scan_interval = 0x40,
    .scan_window = 0x40,
    .interval_min = 0X10,
    .interval_max = 0X10,
    .latency = 0,
    .supervision_timeout = 600,
    .min_ce_len  = 0,
    .max_ce_len = 0,
};
const esp_ble_gap_conn_params_t phy_2m_conn_params = {
    .scan_interval = 0x40,
    .scan_window = 0x40,
    .interval_min = 0X10,
    .interval_max = 0X10,
    .latency = 0,
    .supervision_timeout = 600,
    .min_ce_len  = 0,
    .max_ce_len = 0,
};
const esp_ble_gap_conn_params_t phy_coded_conn_params = {
    .scan_interval = 0x40,
    .scan_window = 0x40,
    .interval_min = 0X10, // 306-> 362Kbps
    .interval_max = 0X10,
    .latency = 0,
    .supervision_timeout = 600,
    .min_ce_len  = 0,
    .max_ce_len = 0,
};

uint8_t ble_central_connect(ble_conn_data_t conn)
{
	//上一次连接还没完成
	if(ble_central_conn_state==BLE_CENTRAL_CONNECTING)
		return 0;
	if(ble_dev_list_num()>=MAX_BLE_CENTRAL_CONN_NUM)
		return 0;
	ble_scan_stop();
	LOG(DLOG_INFO,  "ble_central_connect mac=%02x%02x%02x%02x%02x%02x",conn.mac[0],conn.mac[1],conn.mac[2],conn.mac[3],conn.mac[4],conn.mac[5]);
	sl_ble_gap_ext_conn_params_set(conn.mac,ESP_BLE_GAP_PHY_1M_PREF_MASK|ESP_BLE_GAP_PHY_2M_PREF_MASK|ESP_BLE_GAP_PHY_CODED_PREF_MASK,
								&phy_1m_conn_params,&phy_2m_conn_params,&phy_coded_conn_params);
	esp_err_t ret = sl_esp_ble_gattc_open(gl_profile_tab[PROFILE_A_APP_ID].gattc_if, conn.mac, conn.addr_type, true);
	if(ret!=0)
	{
		LOG(DLOG_ERR, "ble_central_connect,error code = %x", ret);
		return 0;
	}
	LOG(DLOG_ERR, "ble_central_connect");
	ble_central_conn_state = BLE_CENTRAL_CONNECTING;
	return 1;	
}
ble_conn_status_t get_ble_central_conn_state(void)
{
	return ble_central_conn_state;
}

void ble_central_discon_mac(esp_bd_addr_t mac)
{
	struct ble_dev_list_t *current = ble_dev_list_find_by_mac(mac);
	if(current==NULL)
		return ;
	//20251009 by ysh,为了避免扫描对连接断开的影响，先关闭扫描
	ble_central_conn_state = BLE_CENTRAL_DISCONNECTING;
	ble_scan_stop();
	usleep(50 * 1000);   // 50 ms
	//20230714  by ysh,这里只做连接的断开，资源的释放由断开连接中断执行
	sl_esp_ble_gattc_close(current->ble_dev.gattc_if,current->ble_dev.conn_id);
//	ble_dev_list_del_node(mac);
}
void ble_central_discon_all()
{
	ble_dev_list_free();
}

static void ble_central_dev_set_mtu(ble_dev_info_t *ble_dev,uint16_t mtu)
{
	if(ble_dev==NULL)
		return;
	ble_dev->mtu = mtu;
}
static uint8_t ble_central_get_all_service(ble_dev_info_t *ble_dev)
{
	if(ble_dev==NULL)
		return 0;
	uint16_t service_num;
	esp_gatt_status_t status;
	status = sl_esp_ble_gattc_get_attr_count(ble_dev->gattc_if, ble_dev->conn_id,ESP_GATT_DB_PRIMARY_SERVICE,1,65535,0,&service_num);
	if(status!=ESP_GATT_OK)
	{
		LOG(DLOG_ERR, "ble_dev_find_all_service,esp_ble_gattc_get_attr_count, error code = %x", status);
		return 0;
	}
	ble_dev->service_num = service_num;
	if(service_num)
	{
		ble_dev->service_p = (ble_service_info_t*)malloc(sizeof(ble_service_info_t)*service_num);
		esp_gattc_service_elem_t *service_tmp = (esp_gattc_service_elem_t *)malloc(sizeof(esp_gattc_service_elem_t)*service_num);
		if(ble_dev->service_p==NULL || service_tmp==NULL)
		{
			if(ble_dev->service_p)
				safe_free(ble_dev->service_p);
			if(service_tmp)
				safe_free(service_tmp);
			ble_dev->service_num = 0;
			return 0;
		}
		memset(ble_dev->service_p,0,sizeof(ble_service_info_t)*service_num);
		status = sl_esp_ble_gattc_get_service(ble_dev->gattc_if, ble_dev->conn_id,NULL,service_tmp,&service_num,0);
		if(status!=ESP_GATT_OK)
		{
			safe_free(service_tmp);
			safe_free(ble_dev->service_p);
			ble_dev->service_num = 0;
			LOG(DLOG_ERR,  "ble_dev_find_all_service,esp_ble_gattc_get_service, error code = %x", status);
			return 0;
		}
		for(uint8_t i=0 ; i<service_num ; i++)
		{
			ble_dev->service_p[i].service_info = service_tmp[i];
		}
		safe_free(service_tmp);
	}
	return 1;
}
static uint8_t ble_central_service_get_all_char(ble_dev_info_t *ble_dev)
{
	if(ble_dev==NULL)
		return 0;
//	LOG(DLOG_INFO, "ble_central_service_get_all_char,service_num=%d",ble_dev->service_num);
    uint8_t service_seq;
	for(service_seq=0 ; service_seq<ble_dev->service_num ; service_seq++)
	{
		uint16_t char_num;
		esp_gatt_status_t status;
		status = sl_esp_ble_gattc_get_attr_count(ble_dev->gattc_if, 
											ble_dev->conn_id,
											ESP_GATT_DB_CHARACTERISTIC,
											ble_dev->service_p[service_seq].service_info.start_handle,
											ble_dev->service_p[service_seq].service_info.end_handle,
											INVALID_HANDLE,
											&char_num);
		if(status!=ESP_GATT_OK)
		{
			LOG(DLOG_ERR, "ble_dev_service_find_all_char,esp_ble_gattc_get_attr_count, error code = %x", status);
			return 0;
		}
		ble_dev->service_p[service_seq].char_num = char_num;
		
		if(char_num==0)
			continue;
		ble_dev->service_p[service_seq].char_p = (ble_char_info_t *)malloc(sizeof(ble_char_info_t)*char_num);
		esp_gattc_char_elem_t *char_tmp = (esp_gattc_char_elem_t*)malloc(sizeof(esp_gattc_char_elem_t)*char_num);
		if(ble_dev->service_p[service_seq].char_p==NULL || char_tmp==NULL)
		{
			if(ble_dev->service_p[service_seq].char_p)
				safe_free(ble_dev->service_p[service_seq].char_p);
			if(char_tmp)
				safe_free(char_tmp);
			ble_dev->service_p[service_seq].char_num =0;
			return 0;
		}
		memset(ble_dev->service_p[service_seq].char_p,0,sizeof(ble_char_info_t)*char_num);
		status = sl_esp_ble_gattc_get_all_char(ble_dev->gattc_if, 
											ble_dev->conn_id,
											ble_dev->service_p[service_seq].service_info.start_handle,
											ble_dev->service_p[service_seq].service_info.end_handle,
											char_tmp,
											&char_num,
											0);
		if(status!=ESP_GATT_OK)
		{
			safe_free(char_tmp);
			//释放之前所有服务下分配的特征缓存空间
			uint8_t i;
			for(i=0 ; i<(service_seq+1) ; i++)
			{
				//可能存在服务下没有特征的情况
				if(ble_dev->service_p[i].char_p)
					safe_free(ble_dev->service_p[i].char_p);
				ble_dev->service_p[i].char_num =0;
			}
			LOG(DLOG_ERR, "ble_dev_service_find_all_char,esp_ble_gattc_get_all_char, error code = %x", status);
			return 0;
		}
        uint8_t i;
		for(i=0 ; i<char_num ; i++)
		{
			ble_dev->service_p[service_seq].char_p[i].char_info = char_tmp[i];
		}
		safe_free(char_tmp);
		
	}
	return 1;
}

static uint8_t ble_central_char_get_all_descr(ble_dev_info_t *ble_dev)
{
	if(ble_dev==NULL)
		return 0;
	uint8_t ret = 0;
    uint8_t service_seq;
    uint8_t char_seq;
	for(service_seq=0 ; service_seq<ble_dev->service_num ; service_seq++)
	{
		for(uint8_t char_seq=0 ; char_seq<ble_dev->service_p[service_seq].char_num ; char_seq++)
		{
			uint16_t descr_num;
			esp_gatt_status_t status;
			status = sl_esp_ble_gattc_get_attr_count(ble_dev->gattc_if, 
												ble_dev->conn_id,
												ESP_GATT_DB_DESCRIPTOR,
												ble_dev->service_p[service_seq].service_info.start_handle,
												ble_dev->service_p[service_seq].service_info.end_handle,
												ble_dev->service_p[service_seq].char_p[char_seq].char_info.char_handle,
												&descr_num);
			if(status!=ESP_GATT_OK)
			{
				LOG(DLOG_ERR, "ble_dev_char_find_all_descr,esp_ble_gattc_get_attr_count, error code = %x", status);
				ret = 0;
				goto result;
			}
			ble_dev->service_p[service_seq].char_p[char_seq].char_descr_num = descr_num;
			if(descr_num==0)
				continue;
			ble_dev->service_p[service_seq].char_p[char_seq].descr_p = (esp_gattc_descr_elem_t*)malloc(sizeof(esp_gattc_descr_elem_t)*descr_num);
			if(ble_dev->service_p[service_seq].char_p[char_seq].descr_p==NULL)
			{
                LOG(DLOG_ERR, "malloc descr_p failed, totalsize = %d,descr_num=%d", sizeof(esp_gattc_descr_elem_t)*descr_num,descr_num);
				ret = 0;
				goto result;
			//	return 0;
			}
			status = sl_esp_ble_gattc_get_all_descr(ble_dev->gattc_if, 
											ble_dev->conn_id,
											ble_dev->service_p[service_seq].char_p[char_seq].char_info.char_handle,
											ble_dev->service_p[service_seq].char_p[char_seq].descr_p,
											&descr_num,
											0);
			if(status!=ESP_GATT_OK)
			{
				//safe_free(ble_dev->service_p[service_seq].char_p[char_seq].descr_p);
				LOG(DLOG_ERR, "ble_dev_char_find_all_descr,esp_ble_gattc_get_all_descr, error code = %x", status);
				ret = 0;
				goto result;
			//	return 0;
			}

		}
	}
	ret = 1;
result:
	//将所有服务特征下的描述符缓存释放
	if(ret == 0)
	{
		for(uint8_t service_seq=0 ; service_seq<ble_dev->service_num ; service_seq++)
		{
			for(uint8_t char_seq=0 ; char_seq<ble_dev->service_p[service_seq].char_num ; char_seq++)
			{
				if(ble_dev->service_p[service_seq].char_p[char_seq].char_descr_num && ble_dev->service_p[service_seq].char_p[char_seq].descr_p)
					safe_free(ble_dev->service_p[service_seq].char_p[char_seq].descr_p);
				ble_dev->service_p[service_seq].char_p[char_seq].char_descr_num = 0;
			}
		}
	}
	return ret;
}
static void ble_central_dev_free(ble_dev_info_t *ble_dev)
{
	if(ble_dev==NULL)
		return;
	//释放特征下的描述符缓存
	uint8_t service_seq;
    uint8_t char_seq;
	for(service_seq=0 ; service_seq<ble_dev->service_num ; service_seq++)
	{
		for(char_seq=0 ; char_seq<ble_dev->service_p[service_seq].char_num ; char_seq++)
		{
			if(ble_dev->service_p[service_seq].char_p[char_seq].char_descr_num && ble_dev->service_p[service_seq].char_p[char_seq].descr_p)
				safe_free(ble_dev->service_p[service_seq].char_p[char_seq].descr_p);
		}
	}
	//释放服务下特征缓存
	for(service_seq=0 ; service_seq<ble_dev->service_num ; service_seq++)
	{
		if(ble_dev->service_p[service_seq].char_num && ble_dev->service_p[service_seq].char_p)
			safe_free(ble_dev->service_p[service_seq].char_p);

	}
	//释放服务缓存
	if(ble_dev->service_num &&ble_dev->service_p)
	{	
		safe_free(ble_dev->service_p);
	}
}
void ble_central_dev_printf(ble_dev_info_t *ble_dev)
{
	if(ble_dev==NULL)
		return;
    uint8_t service_seq;
    uint8_t char_seq;
    uint8_t descr_seq;
	LOG(DLOG_INFO, "---------------------ble_dev---------------------");
	LOG(DLOG_INFO, "gattc_if=%d",ble_dev->gattc_if);
	LOG(DLOG_INFO, "conn_id=%d",ble_dev->conn_id);
	LOG(DLOG_INFO, "mac=%02x%02x%02x%02x%02x%02x",ble_dev->mac[0],ble_dev->mac[1],ble_dev->mac[2],ble_dev->mac[3],ble_dev->mac[4],ble_dev->mac[5]);
	for(service_seq=0 ; service_seq<ble_dev->service_num ; service_seq++)
	{
		
		LOG(DLOG_INFO, "*SERVICE uuid=");
		for(char_seq=0 ; char_seq<ble_dev->service_p[service_seq].char_num ; char_seq++)
		{
			LOG(DLOG_INFO, "**CHAR uuid=");
			LOG(DLOG_INFO,  ble_dev->service_p[service_seq].char_p[char_seq].char_info.uuid.uuid.uuid128 , ble_dev->service_p[service_seq].char_p[char_seq].char_info.uuid.len);
			LOG(DLOG_INFO, "**CHAR handle=%04x,properties=%02x",ble_dev->service_p[service_seq].char_p[char_seq].char_info.char_handle,ble_dev->service_p[service_seq].char_p[char_seq].char_info.properties);
			for(descr_seq=0 ; descr_seq<ble_dev->service_p[service_seq].char_p[char_seq].char_descr_num ; descr_seq++)
			{
				LOG(DLOG_INFO, "***DESCR handle=%04x,uuid=%04x",ble_dev->service_p[service_seq].char_p[char_seq].descr_p[descr_seq].handle,ble_dev->service_p[service_seq].char_p[char_seq].descr_p[descr_seq].uuid.uuid.uuid16);
			}
		}
	}
	LOG(DLOG_INFO, "---------------------ble_dev---------------------");
}

static uint8_t ble_central_compare_uuid(esp_bt_uuid_t uuid1,esp_bt_uuid_t uuid2)
{
	if(uuid1.len == uuid2.len)
	{
		if(memcmp(uuid1.uuid.uuid128,uuid2.uuid.uuid128,uuid1.len)==0)
			return 1;
	}
	return 0;
}

static ble_char_info_t * ble_central_find_char_by_uuid(ble_dev_info_t *ble_dev,ble_dev_uuid_t uuid)
{
	if(ble_dev==NULL)
		return NULL;
    uint8_t service_seq;
    uint8_t char_seq;
	for(service_seq=0 ; service_seq<ble_dev->service_num ; service_seq++)
	{
		if(ble_central_compare_uuid(ble_dev->service_p[service_seq].service_info.uuid,uuid.service_uuid))
		{
			for(char_seq=0 ; char_seq<ble_dev->service_p[service_seq].char_num ; char_seq++)
			{
				if(ble_central_compare_uuid(ble_dev->service_p[service_seq].char_p[char_seq].char_info.uuid,uuid.char_uuid))
				{
					return (ble_dev->service_p[service_seq].char_p+char_seq);
				}
			}
		}
	}
	return NULL;
}
static ble_char_info_t * ble_central_find_char_by_handle(ble_dev_info_t *ble_dev,uint16_t char_handle)
{
	if(ble_dev==NULL)
		return NULL;
    uint8_t service_seq;
    uint8_t char_seq;
	for(service_seq=0 ; service_seq<ble_dev->service_num ; service_seq++)
	{
		if(ble_dev->service_p[service_seq].service_info.start_handle<=char_handle && ble_dev->service_p[service_seq].service_info.end_handle>=char_handle)
		{
			for(char_seq=0 ; char_seq<ble_dev->service_p[service_seq].char_num ; char_seq++)
			{
				if(ble_dev->service_p[service_seq].char_p[char_seq].char_info.char_handle==char_handle)
				{
					return (ble_dev->service_p[service_seq].char_p+char_seq);
				}
			}
		}
	}
	return NULL;
}

static uint8_t ble_central_reg_notify(ble_dev_info_t *ble_dev,ble_dev_uuid_t uuid)
{
	ble_char_info_t *dev_char = ble_central_find_char_by_uuid(ble_dev,uuid);
	if(dev_char==NULL)
		return 0;	
	if((dev_char->char_info.properties & ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0 && (dev_char->char_info.properties & ESP_GATT_CHAR_PROP_BIT_INDICATE)==0)
		return 0;
	esp_gatt_status_t ret_status = sl_esp_ble_gattc_register_for_notify(ble_dev->gattc_if,ble_dev->mac,dev_char->char_info.char_handle);
	if(ret_status!=ESP_GATT_OK)
	{
		LOG(DLOG_ERR,  "ble_central_reg_notify, error code = %x", ret_status);
		return 0;
	}
	return 1;
}

static uint8_t ble_central_write_notify(ble_dev_info_t *ble_dev,ble_dev_uuid_t uuid,ble_uuid_notify_op_t state)
{
	ble_char_info_t *dev_char = ble_central_find_char_by_uuid(ble_dev,uuid);
	
	if(dev_char==NULL)
	{
		LOG(DLOG_ERR,"ble_central_write_notify no dev_char");
		return 0;
	}
	if((dev_char->char_info.properties &ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0 && (dev_char->char_info.properties & ESP_GATT_CHAR_PROP_BIT_INDICATE)==0)
	{
		LOG(DLOG_ERR, "ble_central_write_notify no notify enable");
		return 0;
	}
	esp_bt_uuid_t notify_descr_uuid = {
    .len = ESP_UUID_LEN_16,
    .uuid = {.uuid16 = ESP_GATT_UUID_CHAR_CLIENT_CONFIG,},};
	
	uint8_t descr_seq = 0;
	uint8_t uuid_found_flag = 0;
	for(;descr_seq<dev_char->char_descr_num ; descr_seq++)
	{
		if(ble_central_compare_uuid(notify_descr_uuid,dev_char->descr_p[descr_seq].uuid))
		{
			uuid_found_flag = 1;
			break;
		}
	}
	uint16_t write_value = state;
	if(uuid_found_flag)
	{
		esp_gatt_status_t ret_status= sl_esp_ble_gattc_write_char_descr( ble_dev->gattc_if,
				                                                     ble_dev->conn_id,
				                                                     dev_char->descr_p[descr_seq].handle,
				                                                     sizeof(write_value),
				                                                     (uint8_t *)&write_value,
				                                                     ESP_GATT_WRITE_TYPE_RSP,
				                                                     ESP_GATT_AUTH_REQ_NONE);
		if(ret_status!=ESP_GATT_OK)
		{
			LOG(DLOG_ERR,  "ble_adv_wtite_notify_state, error code = %x", ret_status);
			return 0;
		}
	}
	if(write_value)
	{
		dev_char->notify_state |= write_value;
	}
	else
	{
		dev_char->notify_state = write_value;
	}
	return 1;
}
uint8_t ble_central_check_uuid(esp_bd_addr_t mac,ble_dev_uuid_t uuid,esp_gatt_char_prop_t prop)
{
	struct ble_dev_list_t *current = ble_dev_list_find_by_mac(mac);
	if(current==NULL)
		return 0;
	ble_char_info_t *dev_char = ble_central_find_char_by_uuid(&current->ble_dev,uuid);
	if(dev_char==NULL)
		return 0;
	if((dev_char->char_info.properties&prop)!=prop)
		return 0;
	return 1;
}

uint8_t ble_central_set_notify_state(esp_bd_addr_t mac,ble_dev_uuid_t uuid,ble_uuid_notify_op_t state)
{
	struct ble_dev_list_t *current = ble_dev_list_find_by_mac(mac);
	if(current==NULL)
		return 0;
	if(ble_central_reg_notify(&current->ble_dev,uuid)==0)
		return 0;
	if(ble_central_write_notify(&current->ble_dev,uuid,state)==0)
		return 0;
	return 1;
}

uint8_t ble_central_write_char(esp_bd_addr_t mac,ble_dev_uuid_t uuid,uint8_t *buf,uint8_t len)
{
	struct ble_dev_list_t *current = ble_dev_list_find_by_mac(mac);
	if(current==NULL)
		return 0;
	ble_char_info_t *dev_char = ble_central_find_char_by_uuid(&current->ble_dev,uuid);
	if(dev_char==NULL)
		return 0;
	if(dev_char->write_flag)
	{
		LOG(DLOG_ERR,  "ble_central_write_char, last write no complete");
		return 0;
	}
	if((dev_char->char_info.properties&ESP_GATT_CHAR_PROP_BIT_WRITE_NR) || (dev_char->char_info.properties&ESP_GATT_CHAR_PROP_BIT_WRITE))
	{
		
		esp_err_t ret_status = sl_esp_ble_gattc_write_char( current->ble_dev.gattc_if,
                                  					current->ble_dev.conn_id,
					                                dev_char->char_info.char_handle,
					                                len,
					                                buf,
					                                (dev_char->char_info.properties&ESP_GATT_CHAR_PROP_BIT_WRITE) ? ESP_GATT_WRITE_TYPE_RSP:ESP_GATT_WRITE_TYPE_NO_RSP,
		/*ESP_GATT_WRITE_TYPE_RSP,*/
					                                ESP_GATT_AUTH_REQ_NONE);
		
		if(ret_status!=ESP_GATT_OK)
		{
			LOG(DLOG_ERR,  "ble_central_write_char, error code = %x", ret_status);
			return 0;
		}
		//write 需要应答，WN不需要
		dev_char->write_flag = (dev_char->char_info.properties&ESP_GATT_CHAR_PROP_BIT_WRITE) ? 1:0;
	//	dev_char->write_flag = 1;
		return 1;
	}
	return 0;
}
static void ble_central_write_char_complete(ble_dev_info_t *ble_dev,uint16_t handle)
{
	if(ble_dev==NULL)
		return;
	ble_char_info_t *dev_char = ble_central_find_char_by_handle(ble_dev,handle);
	if(dev_char==NULL)
		return ;
	dev_char->write_flag = 0;
}
uint8_t ble_central_read_char(esp_bd_addr_t mac,ble_dev_uuid_t uuid)
{
	struct ble_dev_list_t *current = ble_dev_list_find_by_mac(mac);
	if(current==NULL)
		return 0;
	ble_char_info_t *dev_char = ble_central_find_char_by_uuid(&current->ble_dev,uuid);
	if(dev_char==NULL)
	{
		LOG(DLOG_ERR,  "ble_central_read_char, uuid not found");
		return 0;
	}
	if((dev_char->char_info.properties &ESP_GATT_CHAR_PROP_BIT_READ)==0)
	{
		LOG(DLOG_ERR,  "ble_central_read_char, prop error");
		return 0;
	}
	esp_err_t ret_status = sl_esp_ble_gattc_read_char(current->ble_dev.gattc_if,current->ble_dev.conn_id,dev_char->char_info.char_handle,ESP_GATT_AUTH_REQ_NONE);
	if(ret_status!=ESP_GATT_OK)
	{
		LOG(DLOG_ERR,  "ble_central_read_char, error code = %x", ret_status);
		return 0;
	}
	return 1;
}
esp_gatt_char_prop_t ble_central_get_char_prop(esp_bd_addr_t mac,ble_dev_uuid_t uuid)
{
	struct ble_dev_list_t *current = ble_dev_list_find_by_mac(mac);
	if(current==NULL)
		return 0;
	ble_char_info_t *dev_char = ble_central_find_char_by_uuid(&current->ble_dev,uuid);
	if(dev_char==NULL)
		return 0;
	return dev_char->char_info.properties;
	
}

static uint8_t ble_central_get_ctrl_by_handle(ble_dev_info_t *ble_dev,ble_dev_uuid_t *ctrl,uint16_t handle)
{
	if(ble_dev==NULL)
		return 0;
    uint8_t service_seq;
    uint8_t char_seq;
	for(service_seq=0 ; service_seq<ble_dev->service_num ; service_seq++)
	{
		if(ble_dev->service_p[service_seq].service_info.start_handle<=handle && ble_dev->service_p[service_seq].service_info.end_handle>=handle)
		{
			for(char_seq=0 ; char_seq<ble_dev->service_p[service_seq].char_num ; char_seq++)
			{
				if(ble_dev->service_p[service_seq].char_p[char_seq].char_info.char_handle==handle)
				{
					ctrl->service_uuid = ble_dev->service_p[service_seq].service_info.uuid;
					ctrl->char_uuid = ble_dev->service_p[service_seq].char_p[char_seq].char_info.uuid;
					return 1;
				}
			}
		}
	}
	return 0;

}
void ble_central_reg_call(BLE_CENTRAL_CALL call)
{
	ble_central_call = call;
}

ble_dev_info_t * ble_central_get_dev_info(esp_bd_addr_t mac)
{
	struct ble_dev_list_t *current = ble_dev_list_find_by_mac(mac);
	if(current==NULL)
		return NULL;
	return &current->ble_dev;
}


static void gattc_profile_a_event_handler(esp_gattc_cb_event_t event, esp_gatt_if_t gattc_if, esp_ble_gattc_cb_param_t *param)
{
    esp_ble_gattc_cb_param_t *p_data = (esp_ble_gattc_cb_param_t *)param;

    switch (event) {
    case ESP_GATTC_REG_EVT:
        LOG(DLOG_INFO,  "REG_EVT,gattif=%d",gattc_if);
        break;
    case ESP_GATTC_CONNECT_EVT:
		if(param->connect.link_role==0)
		{
	        LOG(DLOG_INFO,  "ESP_GATTC_CONNECT_EVT conn_id %d, if %d", p_data->connect.conn_id, gattc_if);
			LOG(DLOG_INFO,  "REMOTE BDA:");

		 	esp_err_t mtu_ret = sl_ble_gattc_send_mtu_req (gattc_if, p_data->connect.conn_id);
	        if (mtu_ret){
	           LOG(DLOG_ERR,  "config MTU error, error code = %x", mtu_ret);
	        }
			ble_dev_list_add( gattc_if,  p_data->connect.conn_id,  p_data->connect.remote_bda);
			if(ble_central_call)
			{
				memset(&ble_central_event_param,0,sizeof(ble_central_event_param));
				memcpy(ble_central_event_param.conn.mac,p_data->connect.remote_bda,6);
				ble_central_call(BLE_CENTRAL_EVENT_CONN,&ble_central_event_param);
			}
		}
        break;
   
    case ESP_GATTC_OPEN_EVT:
        if (param->open.status != ESP_GATT_OK){
            LOG(DLOG_ERR,  "open failed, status %d", p_data->open.status);
			//20251011  byysh,由于C3升级到V5sdk,导致disconnect事件无法判断是master与slave，所以
			//在disconnect事件通过devlist判断，那正常连接失败通过openfail传递给应用
			ble_central_conn_state = BLE_CENTRAL_DISCONNECT;
			if(ble_central_call)
			{
				memset(&ble_central_event_param,0,sizeof(ble_central_event_param));
				memcpy(ble_central_event_param.discon.mac,p_data->open.remote_bda,6);
				//这里设置失败原因与disconnect事件原因一样
				ble_central_event_param.discon.reason =  ESP_GATT_CONN_CONN_CANCEL;
				ble_central_call(BLE_CENTRAL_EVENT_DISCON,&ble_central_event_param);
			}
            break;
        }
        LOG(DLOG_INFO,  "open success");
        break;
		
    case ESP_GATTC_DIS_SRVC_CMPL_EVT:
        if (param->dis_srvc_cmpl.status != ESP_GATT_OK){
            LOG(DLOG_ERR,  "discover service failed, status %d", param->dis_srvc_cmpl.status);
            break;
        }
        {

			struct ble_dev_list_t *current= ble_dev_list_find_by_conn_id(param->dis_srvc_cmpl.conn_id);
			if(current==NULL)
				break;
			#define BLE_CENTRAL_GET_PROFILE_NUM		3
			//20250214 by ysh,这里增加重试次数，避免获取服务特征失败导致后续ble_central_dev_printf崩溃
			uint8_t num = 0;
			while(ble_central_get_all_service(&current->ble_dev)!=1 && num<BLE_CENTRAL_GET_PROFILE_NUM)
			{
				num++;
			}
			if(num==BLE_CENTRAL_GET_PROFILE_NUM)
			{
				ble_central_discon_mac(current->ble_dev.mac);
				ble_central_conn_state  = BLE_CENTRAL_DISCONNECT;
				return ;
			}
			num = 0;
			while(ble_central_service_get_all_char(&current->ble_dev)!=1 && num<BLE_CENTRAL_GET_PROFILE_NUM)
			{
				num++;
			}
			if(num==BLE_CENTRAL_GET_PROFILE_NUM)
			{
				ble_central_discon_mac(current->ble_dev.mac);
				ble_central_conn_state  = BLE_CENTRAL_DISCONNECT;
				return ;
			}
			num = 0;
			while(ble_central_char_get_all_descr(&current->ble_dev)!=1 && num<BLE_CENTRAL_GET_PROFILE_NUM)
			{
				num++;
			}
			if(num==BLE_CENTRAL_GET_PROFILE_NUM)
			{
				ble_central_discon_mac(current->ble_dev.mac);
				ble_central_conn_state  = BLE_CENTRAL_DISCONNECT;
				return ;
			}
			
			
		//	ble_central_get_all_service(&current->ble_dev);
		//	ble_central_service_get_all_char(&current->ble_dev);
		//	ble_central_char_get_all_descr(&current->ble_dev);
		//	ble_central_dev_printf(&current->ble_dev);
			if(ble_central_call)
			{
				memset(&ble_central_event_param,0,sizeof(ble_central_event_param));
				memcpy(ble_central_event_param.srvc_dis.mac,current->ble_dev.mac,6);
				ble_central_call(BLE_CENTRAL_EVENT_SRVC_DIS_CMPL,&ble_central_event_param);
			}
            esp_err_t mtu_ret = sl_ble_gattc_send_mtu_req (gattc_if, p_data->dis_srvc_cmpl.conn_id);
	        if (mtu_ret){
	           LOG(DLOG_ERR,  "config MTU error, error code = %x", mtu_ret);
	        }
		//	ble_central_conn_state = BLE_CENTRAL_CONNECTED;
        }
        break;
    case ESP_GATTC_CFG_MTU_EVT:
        if (param->cfg_mtu.status != ESP_GATT_OK){
            LOG(DLOG_ERR, "config mtu failed, error status = %x", param->cfg_mtu.status);
        }
        LOG(DLOG_INFO,  "ESP_GATTC_CFG_MTU_EVT, Status %d, MTU %d, conn_id %d", param->cfg_mtu.status, param->cfg_mtu.mtu, param->cfg_mtu.conn_id);
        {
       	 	ble_central_conn_state = BLE_CENTRAL_CONNECTED;
        	struct ble_dev_list_t *current= ble_dev_list_find_by_conn_id(param->cfg_mtu.conn_id);
			if(current==NULL)
				break;
			ble_central_dev_set_mtu(&current->ble_dev,param->cfg_mtu.mtu);
			if(ble_central_call)
			{
				memset(&ble_central_event_param,0,sizeof(ble_central_event_param));
				memcpy(ble_central_event_param.mtu.mac,current->ble_dev.mac,6);
				ble_central_event_param.mtu.mtu = param->cfg_mtu.mtu;
				ble_central_call(BLE_CENTRAL_EVENT_MTU_UPDATE,&ble_central_event_param);
			}
        }
		
        break;
    case ESP_GATTC_SEARCH_RES_EVT: {
        LOG(DLOG_INFO,  "SEARCH RES: conn_id = %x is primary service %d", p_data->search_res.conn_id, p_data->search_res.is_primary);
        LOG(DLOG_INFO,  "start handle %d end handle %d current handle value %d", p_data->search_res.start_handle, p_data->search_res.end_handle, p_data->search_res.srvc_id.inst_id);
        break;
    }
    case ESP_GATTC_SEARCH_CMPL_EVT:
        if (p_data->search_cmpl.status != ESP_GATT_OK){
            LOG(DLOG_ERR,  "search service failed, error status = %x", p_data->search_cmpl.status);
            break;
        }
        if(p_data->search_cmpl.searched_service_source == ESP_GATT_SERVICE_FROM_REMOTE_DEVICE) {
            LOG(DLOG_INFO,  "Get service information from remote device");
        } else if (p_data->search_cmpl.searched_service_source == ESP_GATT_SERVICE_FROM_NVS_FLASH) {
            LOG(DLOG_INFO,  "Get service information from flash");
        } else {
            LOG(DLOG_INFO,  "unknown service source");
        }
        LOG(DLOG_INFO,  "ESP_GATTC_SEARCH_CMPL_EVT");
         break;
    case ESP_GATTC_REG_FOR_NOTIFY_EVT: 
        LOG(DLOG_INFO,  "ESP_GATTC_REG_FOR_NOTIFY_EVT,handle =%04x", p_data->reg_for_notify.handle);
        if(p_data->reg_for_notify.status != ESP_GATT_OK){
            LOG(DLOG_ERR,  "REG FOR NOTIFY failed: error status = %d", p_data->reg_for_notify.status);
        }
        break;
    case ESP_GATTC_NOTIFY_EVT:
        if (p_data->notify.is_notify){
         //   LOG(DLOG_INFO,  "ESP_GATTC_NOTIFY_EVT, receive notify value:");
        }else{
         //   LOG(DLOG_INFO,  "ESP_GATTC_NOTIFY_EVT, receive indicate value:");
        }
        {
        	struct ble_dev_list_t *current= ble_dev_list_find_by_mac(param->notify.remote_bda);
			if(current==NULL)
				break;
			
			if(ble_central_call)
			{
				memset(&ble_central_event_param,0,sizeof(ble_central_event_param));
				memcpy(ble_central_event_param.notify.mac,current->ble_dev.mac,6);
				ble_central_get_ctrl_by_handle(&current->ble_dev,&ble_central_event_param.notify.uuid,p_data->notify.handle);
				ble_central_event_param.notify.data = p_data->notify.value;
				ble_central_event_param.notify.len = p_data->notify.value_len;
				ble_central_call(BLE_CENTRAL_EVENT_NOTIFY,&ble_central_event_param);
			}
        }
        break;
    case ESP_GATTC_WRITE_DESCR_EVT:
        if (p_data->write.status != ESP_GATT_OK){
            LOG(DLOG_ERR,  "write descr failed, error status = %x", p_data->write.status);
            break;
        }
        LOG(DLOG_INFO,  "write descr success ,handle=%04x ",p_data->write.handle);
        break;
    case ESP_GATTC_SRVC_CHG_EVT: {
        esp_bd_addr_t bda;
        memcpy(bda, p_data->srvc_chg.remote_bda, sizeof(esp_bd_addr_t));
        LOG(DLOG_INFO,  "ESP_GATTC_SRVC_CHG_EVT, bd_addr:");
        break;
    }
    case ESP_GATTC_WRITE_CHAR_EVT:
        if (p_data->write.status != ESP_GATT_OK){
            LOG(DLOG_ERR,  "write char failed, error status = %#x", p_data->write.status);
            // break;
        }
      //  LOG(DLOG_INFO,  "write char success ,handle=%04x",p_data->write.handle);
        {
        	struct ble_dev_list_t *current= ble_dev_list_find_by_conn_id(param->write.conn_id);
			if(current==NULL)
				break;
			ble_central_write_char_complete(&current->ble_dev,p_data->write.handle);
			if(ble_central_call)
			{
				memset(&ble_central_event_param,0,sizeof(ble_central_event_param));
				memcpy(ble_central_event_param.write.mac,current->ble_dev.mac,6);
				ble_central_get_ctrl_by_handle(&current->ble_dev,&ble_central_event_param.write.uuid,p_data->write.handle);
				ble_central_event_param.write.write_result = p_data->write.status;
				ble_central_call(BLE_CENTRAL_EVENT_WRITE,&ble_central_event_param);
			}
        }
        break;
    case ESP_GATTC_DISCONNECT_EVT:
		if(ble_dev_list_find_by_mac(p_data->disconnect.remote_bda))
		{
	        LOG(DLOG_INFO,  "ESP_GATTC_DISCONNECT_EVT, reason = %#x", p_data->disconnect.reason);
			ble_central_conn_state = BLE_CENTRAL_DISCONNECT;
			//20230714 by ysh,这里做连接资源的释放，否则ESP_GATTC_WRITE_CHAR_EVT事件前其他线程断开连接释放资源而后
			//触发ESP_GATTC_WRITE_CHAR_EVT出现资源已被释放出现的调用连接资源导致程序崩溃
			ble_dev_list_del_node(p_data->disconnect.remote_bda);
			if(ble_central_call)
			{
				memset(&ble_central_event_param,0,sizeof(ble_central_event_param));
				memcpy(ble_central_event_param.discon.mac,p_data->disconnect.remote_bda,6);
				ble_central_event_param.discon.reason = p_data->disconnect.reason;
				ble_central_call(BLE_CENTRAL_EVENT_DISCON,&ble_central_event_param);
			}
		}
        break;
	case ESP_GATTC_READ_CHAR_EVT:
		if (p_data->read.status != ESP_GATT_OK){
            LOG(DLOG_ERR,  "read char failed, error status = %x", p_data->read.status);
         //   break;
        }
		{
			struct ble_dev_list_t *current= ble_dev_list_find_by_conn_id(param->read.conn_id);
			if(current==NULL)
				break;
			if(ble_central_call)
			{
				memset(&ble_central_event_param,0,sizeof(ble_central_event_param));
				//eddystone 设备存在特征有读权限但是没有验证导致读取失败返回 无读取权限的情况，所以这里要返回读取状态
				ble_central_event_param.read.status = p_data->read.status;
				memcpy(ble_central_event_param.read.mac,current->ble_dev.mac,6);
				ble_central_get_ctrl_by_handle(&current->ble_dev,&ble_central_event_param.read.uuid,p_data->read.handle);
				ble_central_event_param.read.data = p_data->read.value;
				ble_central_event_param.read.len = p_data->read.value_len;
				ble_central_call(BLE_CENTRAL_EVENT_READ,&ble_central_event_param);
			}
		}
		
		break;
    default:
        break;
    }
}



static void esp_gattc_cb(esp_gattc_cb_event_t event, esp_gatt_if_t gattc_if, esp_ble_gattc_cb_param_t *param)
{
    /* If event is register event, store the gattc_if for each profile */
    if (event == ESP_GATTC_REG_EVT) {
        if (param->reg.status == ESP_GATT_OK) {
            gl_profile_tab[param->reg.app_id].gattc_if = gattc_if;
			LOG(DLOG_INFO, "esp_gattc_cb if=%d",gattc_if);
        } else {
            LOG(DLOG_INFO,  "reg app failed, app_id %04x, status %d",
                    param->reg.app_id,
                    param->reg.status);
            return;
        }
    }

    /* If the gattc_if equal to profile A, call profile A cb handler,
     * so here call each profile's callback */
    do {
        int idx;
        for (idx = 0; idx < PROFILE_NUM; idx++) {
            if (gattc_if == ESP_GATT_IF_NONE || /* ESP_GATT_IF_NONE, not specify a certain gatt_if, need to call every profile cb function */
                    gattc_if == gl_profile_tab[idx].gattc_if) {
                if (gl_profile_tab[idx].gattc_cb) {
                    gl_profile_tab[idx].gattc_cb(event, gattc_if, param);
                }
            }
        }
    } while (0);
}

void ble_central_init(void)
{
	esp_err_t  ret;
    pthread_mutex_init(&ble_dev_list_lock,NULL);
    //register the callback function to the gattc module
    sl_gattc_event_reg_cb(esp_gattc_cb);

    ret = sl_esp_ble_gattc_app_register(PROFILE_A_APP_ID);
    if (ret){
        LOG(DLOG_ERR,  "%s gattc app register failed, error code = %x\n", __func__, ret);
    }

}






