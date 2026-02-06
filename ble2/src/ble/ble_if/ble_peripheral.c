#include "ble_peripheral.h"
#include "system_port.h"
#include "dbg.h"


#define GATTS_TAG	"GATTS"

#define GATTS_PROFILE_NUM                 2
#define GATTS_PROFILE_INFO_IDX            0
#define GATTS_PROFILE_APP_IDX             1


/* The max length of characteristic value. When the gatt client write or prepare write, 
*  the data length must be less than GATTS_DEMO_CHAR_VAL_LEN_MAX. 
*/
#define GATTS_DEMO_CHAR_VAL_LEN_MAX 500
#define PREPARE_BUF_MAX_SIZE        1024
#define CHAR_DECLARATION_SIZE       (sizeof(uint8_t))

static uint8_t ble_perip_conn_state = 0;

typedef struct {
    uint8_t                 *prepare_buf;
    int                     prepare_len;
} prepare_type_env_t;

static prepare_type_env_t prepare_write_env;
static BLE_PERIP_RECV_DEAL ble_perip_recv_deal=NULL;

static void gatts_profile_event_dev_info_handler(esp_gatts_cb_event_t event, esp_gatt_if_t gatts_if, esp_ble_gatts_cb_param_t *param);
static void gatts_profile_event_handler(esp_gatts_cb_event_t event, esp_gatt_if_t gatts_if, esp_ble_gatts_cb_param_t *param);


struct gatts_profile_inst {
    SL_GATTS_EVENT_CALLBACK gatts_cb;
    uint16_t gatts_if;
    uint16_t app_id;
    uint16_t conn_id;
};
static struct gatts_profile_inst gatts_profile_tab[GATTS_PROFILE_NUM] = 
{
    [GATTS_PROFILE_INFO_IDX] = {
        .gatts_cb = gatts_profile_event_dev_info_handler,
        .gatts_if = ESP_GATT_IF_NONE,       /* Not get the gatt_if, so initial is ESP_GATT_IF_NONE */
    },
    
    [GATTS_PROFILE_APP_IDX] = {
        .gatts_cb = gatts_profile_event_handler,
        .gatts_if = ESP_GATT_IF_NONE,       /* Not get the gatt_if, so initial is ESP_GATT_IF_NONE */
    },
};



/* Service */
static uint16_t gatts_service_uuid= SERVICE_UUID;
static uint16_t char0_uuid = SERVICE_CHAR0_UUID;
static uint16_t char1_uuid = SERVICE_CHAR1_UUID;
static uint16_t char2_uuid = SERVICE_CHAR2_UUID;
static uint16_t char3_uuid = SERVICE_CHAR3_UUID;
static uint16_t primary_service_uuid              = ESP_GATT_UUID_PRI_SERVICE;
static uint16_t character_declaration_uuid_user   = ESP_GATT_UUID_CHAR_DECLARE;
static uint16_t character_client_config_uuid_user = ESP_GATT_UUID_CHAR_CLIENT_CONFIG;
static uint8_t char_prop_write_notify        = ESP_GATT_CHAR_PROP_BIT_WRITE  | ESP_GATT_CHAR_PROP_BIT_NOTIFY;
static uint8_t char_prop_notify              = ESP_GATT_CHAR_PROP_BIT_NOTIFY;
static uint8_t char_prop_read        =  ESP_GATT_CHAR_PROP_BIT_READ;


static uint16_t char_handle_table[HRS_IDX_NB];

//配置用户具有的私有服务、特征
/* Full Database Description - Used to add attributes into the database */
static const esp_gatts_attr_db_t gatt_db[HRS_IDX_NB] =
{
    // Service Declaration
    [IDX_SVC]        =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&primary_service_uuid, ESP_GATT_PERM_READ,
      sizeof(uint16_t), sizeof(gatts_service_uuid), (uint8_t *)&gatts_service_uuid}},



    /* Characteristic Declaration */
    [IDX_CHAR_0]     =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_declaration_uuid_user, ESP_GATT_PERM_READ,
      CHAR_DECLARATION_SIZE, CHAR_DECLARATION_SIZE, (uint8_t *)&char_prop_write_notify}},

    /* Characteristic Value */
    [IDX_CHAR_0_VAL] =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&char0_uuid, ESP_GATT_PERM_READ | ESP_GATT_PERM_WRITE,
      GATTS_DEMO_CHAR_VAL_LEN_MAX, 0, NULL}},

    /* Client Characteristic Configuration Descriptor */
    [IDX_CHAR_0_CFG]  =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_client_config_uuid_user, ESP_GATT_PERM_READ|ESP_GATT_PERM_WRITE,
      sizeof(uint16_t), 0, NULL}},



    /* Characteristic Declaration */
    [IDX_CHAR_1]     =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_declaration_uuid_user, ESP_GATT_PERM_READ,
      CHAR_DECLARATION_SIZE, CHAR_DECLARATION_SIZE, (uint8_t *)&char_prop_notify}},

    /* Characteristic Value */
    [IDX_CHAR_1_VAL] =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&char1_uuid, ESP_GATT_PERM_READ | ESP_GATT_PERM_WRITE,
      GATTS_DEMO_CHAR_VAL_LEN_MAX, 0, NULL}},

    /* Client Characteristic Configuration Descriptor */
    [IDX_CHAR_1_CFG] =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_client_config_uuid_user, ESP_GATT_PERM_READ | ESP_GATT_PERM_WRITE,
      sizeof(uint16_t), 0, NULL}},



    /* Characteristic Declaration */
    [IDX_CHAR_2]     =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_declaration_uuid_user, ESP_GATT_PERM_READ,
      CHAR_DECLARATION_SIZE, CHAR_DECLARATION_SIZE, (uint8_t *)&char_prop_write_notify}},

    /* Characteristic Value */
    [IDX_CHAR_2_VAL] =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&char2_uuid, ESP_GATT_PERM_READ | ESP_GATT_PERM_WRITE,
      GATTS_DEMO_CHAR_VAL_LEN_MAX, 0, NULL}},

    /* Client Characteristic Configuration Descriptor */
    [IDX_CHAR_2_CFG] =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_client_config_uuid_user, ESP_GATT_PERM_READ | 
ESP_GATT_PERM_WRITE,
      sizeof(uint16_t), 0, NULL}},



    /* Characteristic Declaration */
    [IDX_CHAR_3]     =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_declaration_uuid_user, ESP_GATT_PERM_READ,
      CHAR_DECLARATION_SIZE, CHAR_DECLARATION_SIZE, (uint8_t *)&char_prop_write_notify}},

    /* Characteristic Value */
    [IDX_CHAR_3_VAL] =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&char3_uuid, ESP_GATT_PERM_READ | ESP_GATT_PERM_WRITE,
      GATTS_DEMO_CHAR_VAL_LEN_MAX, 0, NULL}},

    /* Client Characteristic Configuration Descriptor */
    [IDX_CHAR_3_CFG] =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_client_config_uuid_user, ESP_GATT_PERM_READ | 
ESP_GATT_PERM_WRITE,
      sizeof(uint16_t), 0, NULL}},
};



static uint16_t GATTS_SERVICE_UUID_DEVICE_INFO    = 0x180A;

static uint16_t GATTS_CHAR_UUID_MODEL        	= 0x2A24;
static uint16_t GATTS_CHAR_UUID_FW_VERSION        = 0x2A26;
static uint16_t GATTS_CHAR_UUID_HW_VERSION        = 0x2A27;
static uint16_t GATTS_CHAR_UUID_SW_VERSION        = 0x2A28;
static uint16_t GATTS_CHAR_UUID_MANU_NAME        = 0x2A29;


static uint16_t character_declaration_uuid_dev_info   = ESP_GATT_UUID_CHAR_DECLARE;
static uint16_t device_info_handle_table[HRS_IDX_NB_INFO];
static dev_info_service_data_t dev_info;

//
/* Full Database Description - Used to add attributes into the database */
static  esp_gatts_attr_db_t gatt_db_device_info[HRS_IDX_NB_INFO] =
{
    // Service Declaration
    [IDX_SVC_INFO]        =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&primary_service_uuid, ESP_GATT_PERM_READ,
      sizeof(uint16_t), sizeof(GATTS_SERVICE_UUID_DEVICE_INFO), (uint8_t *)&GATTS_SERVICE_UUID_DEVICE_INFO}},


	/* Characteristic Declaration */
    [IDX_CHAR_MODEL]     =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_declaration_uuid_dev_info, ESP_GATT_PERM_READ,
      CHAR_DECLARATION_SIZE, CHAR_DECLARATION_SIZE, (uint8_t *)&char_prop_read}},

    /* Characteristic Value */
    [IDX_CHAR_VAL_MODEL] =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&GATTS_CHAR_UUID_MODEL, ESP_GATT_PERM_READ ,
      GATTS_DEMO_CHAR_VAL_LEN_MAX, sizeof(dev_info.model), (uint8_t *)dev_info.model}},



    /* Characteristic Declaration */
    [IDX_CHAR_FW]     =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_declaration_uuid_dev_info, ESP_GATT_PERM_READ,
      CHAR_DECLARATION_SIZE, CHAR_DECLARATION_SIZE, (uint8_t *)&char_prop_read}},

    /* Characteristic Value */
    [IDX_CHAR_VAL_FW] =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&GATTS_CHAR_UUID_FW_VERSION, ESP_GATT_PERM_READ ,
      GATTS_DEMO_CHAR_VAL_LEN_MAX, sizeof(dev_info.fw), (uint8_t *)dev_info.fw}},



    /* Characteristic Declaration */
    [IDX_CHAR_HW]      =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_declaration_uuid_dev_info, ESP_GATT_PERM_READ,
      CHAR_DECLARATION_SIZE, CHAR_DECLARATION_SIZE, (uint8_t *)&char_prop_read}},

    /* Characteristic Value */
    [IDX_CHAR_VAL_HW]  =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&GATTS_CHAR_UUID_HW_VERSION, ESP_GATT_PERM_READ ,
      GATTS_DEMO_CHAR_VAL_LEN_MAX, sizeof(dev_info.hw), (uint8_t *)dev_info.hw}},

	
    /* Characteristic Declaration */
    [IDX_CHAR_SW]      =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_declaration_uuid_dev_info, ESP_GATT_PERM_READ,
      CHAR_DECLARATION_SIZE, CHAR_DECLARATION_SIZE, (uint8_t *)&char_prop_read}},

    /* Characteristic Value */
    [IDX_CHAR_VAL_SW]  =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&GATTS_CHAR_UUID_SW_VERSION, ESP_GATT_PERM_READ ,
      GATTS_DEMO_CHAR_VAL_LEN_MAX, sizeof(dev_info.sw), (uint8_t *)dev_info.sw}},

    /* Characteristic Declaration */
    [IDX_CHAR_MANU_NAME]      =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&character_declaration_uuid_dev_info, ESP_GATT_PERM_READ,
      CHAR_DECLARATION_SIZE, CHAR_DECLARATION_SIZE, (uint8_t *)&char_prop_read}},

    /* Characteristic Value */
    [IDX_CHAR_VAL_MANU_NAME]  =
    {{ESP_GATT_AUTO_RSP}, {ESP_UUID_LEN_16, (uint8_t *)&GATTS_CHAR_UUID_MANU_NAME, ESP_GATT_PERM_READ ,
      GATTS_DEMO_CHAR_VAL_LEN_MAX, sizeof(dev_info.manu_name), (uint8_t *)dev_info.manu_name}},

};
void dev_info_service_data_set(dev_info_service_data_t *data)
{
	dev_info = *data;
	//修改设备信息服务值的长度
	gatt_db_device_info[IDX_CHAR_VAL_MODEL].att_desc.length = strlen(dev_info.model);
	gatt_db_device_info[IDX_CHAR_VAL_FW].att_desc.length = strlen(dev_info.fw);
	gatt_db_device_info[IDX_CHAR_VAL_HW].att_desc.length = strlen(dev_info.hw);
	gatt_db_device_info[IDX_CHAR_VAL_SW].att_desc.length = strlen(dev_info.sw);
	gatt_db_device_info[IDX_CHAR_VAL_MANU_NAME].att_desc.length = strlen(dev_info.manu_name);
}
static void gatts_recv_deal(uint16_t handle,uint8_t *buf,uint16_t len)
{
	uint16_t char_uuid=0;
	if(handle==char_handle_table[IDX_CHAR_0_VAL])
	{
		char_uuid = SERVICE_CHAR0_UUID;
	}
	else if(handle==char_handle_table[IDX_CHAR_1_VAL])
	{
		char_uuid = SERVICE_CHAR1_UUID;
	}
	else if(handle==char_handle_table[IDX_CHAR_2_VAL])
	{
		char_uuid = SERVICE_CHAR2_UUID;
	}
	else if(handle==char_handle_table[IDX_CHAR_3_VAL])
	{
		char_uuid = SERVICE_CHAR3_UUID;
	}
	else
	{
		return ;
	}

	if(ble_perip_recv_deal)
		ble_perip_recv_deal(char_uuid,buf,len);

}

static void gatts_profile_event_dev_info_handler(esp_gatts_cb_event_t event, esp_gatt_if_t gatts_if, esp_ble_gatts_cb_param_t *param)
{

    switch (event) {
        case ESP_GATTS_REG_EVT:{
            esp_err_t create_attr_ret = sl_ble_gatts_create_attr_tab(gatt_db_device_info, gatts_if, HRS_IDX_NB_INFO, GATTS_PROFILE_INFO_IDX);
            if (create_attr_ret){
                LOG(DLOG_ERR,  "create attr table failed, error code = %x", create_attr_ret);
            }
        }
            break;
        case ESP_GATTS_READ_EVT:
            break;
        case ESP_GATTS_WRITE_EVT:
            break;
        case ESP_GATTS_EXEC_WRITE_EVT: 
            // the length of gattc prepare write data must be less than GATTS_DEMO_CHAR_VAL_LEN_MAX. 
            LOG(DLOG_INFO,  "ESP_GATTS_EXEC_WRITE_EVT");
            break;
        case ESP_GATTS_MTU_EVT:
            LOG(DLOG_INFO,  "ESP_GATTS_MTU_EVT, MTU %d", param->mtu.mtu);
            break;
        case ESP_GATTS_CONF_EVT:
            LOG(DLOG_INFO,  "ESP_GATTS_CONF_EVT, status = %d, attr_handle %d", param->conf.status, param->conf.handle);
            break;
        case ESP_GATTS_START_EVT:
            LOG(DLOG_INFO,  "SERVICE_START_EVT, status %d, service_handle %d", param->start.status, param->start.service_handle);
            break;
        case ESP_GATTS_CONNECT_EVT:
            break;
        case ESP_GATTS_DISCONNECT_EVT:
            break;
        case ESP_GATTS_CREAT_ATTR_TAB_EVT:{
            if (param->add_attr_tab.status != ESP_GATT_OK){
                LOG(DLOG_ERR,  "create attribute table failed, error code=0x%x", param->add_attr_tab.status);
            }
            else if (param->add_attr_tab.num_handle != HRS_IDX_NB_INFO){
                LOG(DLOG_ERR,  "create attribute table abnormally, num_handle (%d) \
                        doesn't equal to HRS_IDX_NB(%d)", param->add_attr_tab.num_handle, HRS_IDX_NB_INFO);
            }
            else {
                LOG(DLOG_INFO,  "create attribute table successfully, the number handle = %d,handle=%04x\n",param->add_attr_tab.num_handle,*param->add_attr_tab.handles);
                memcpy(device_info_handle_table, param->add_attr_tab.handles, sizeof(device_info_handle_table));
                sl_ble_gatts_start_service(device_info_handle_table[IDX_SVC_INFO]);
            }
            break;
        }

        case ESP_GATTS_STOP_EVT:
        case ESP_GATTS_OPEN_EVT:
        case ESP_GATTS_CANCEL_OPEN_EVT:
        case ESP_GATTS_CLOSE_EVT:
        case ESP_GATTS_LISTEN_EVT:
        case ESP_GATTS_CONGEST_EVT:
        case ESP_GATTS_UNREG_EVT:
        case ESP_GATTS_DELETE_EVT:
        default:
            break;
    }
}


static void ble_exec_write_event_env(prepare_type_env_t *prepare_write_env, esp_ble_gatts_cb_param_t *param){
    if (param->exec_write.exec_write_flag == ESP_GATT_PREP_WRITE_EXEC && prepare_write_env->prepare_buf){
    }else{
        LOG(DLOG_INFO, "ESP_GATT_PREP_WRITE_CANCEL");
    }
    if (prepare_write_env->prepare_buf) {
        safe_free(prepare_write_env->prepare_buf);
        prepare_write_env->prepare_buf = NULL;
    }
    prepare_write_env->prepare_len = 0;
}
static void ble_prepare_write_event_env(esp_gatt_if_t gatts_if, prepare_type_env_t *prepare_write_env, 
esp_ble_gatts_cb_param_t *param)
{
    LOG(DLOG_INFO,  "prepare write, handle = %d, value len = %d", param->write.handle, param->write.len);
    esp_gatt_status_t status = ESP_GATT_OK;
    if (prepare_write_env->prepare_buf == NULL) {
        prepare_write_env->prepare_buf = (uint8_t *)malloc(PREPARE_BUF_MAX_SIZE * sizeof(uint8_t));
        prepare_write_env->prepare_len = 0;
        if (prepare_write_env->prepare_buf == NULL) {
            LOG(DLOG_ERR,  "%s, Gatt_server prep no mem", __func__);
            status = ESP_GATT_NO_RESOURCES;
        }
    } else {
        if(param->write.offset > PREPARE_BUF_MAX_SIZE) {
            status = ESP_GATT_INVALID_OFFSET;
        } else if ((param->write.offset + param->write.len) > PREPARE_BUF_MAX_SIZE) {
            status = ESP_GATT_INVALID_ATTR_LEN;
        }
    }
    /*send response when param->write.need_rsp is true */
    if (param->write.need_rsp){
        esp_gatt_rsp_t *gatt_rsp = (esp_gatt_rsp_t *)malloc(sizeof(esp_gatt_rsp_t));
        if (gatt_rsp != NULL){
            gatt_rsp->attr_value.len = param->write.len;
            gatt_rsp->attr_value.handle = param->write.handle;
            gatt_rsp->attr_value.offset = param->write.offset;
            gatt_rsp->attr_value.auth_req = ESP_GATT_AUTH_REQ_NONE;
            memcpy(gatt_rsp->attr_value.value, param->write.value, param->write.len);
            esp_err_t response_err = sl_ble_gatts_send_response(gatts_if, param->write.conn_id, param->write.trans_id
, status, gatt_rsp);
            if (response_err != ESP_OK){
               LOG(DLOG_ERR,  "Send response error");
            }
            safe_free(gatt_rsp);
        }else{
            LOG(DLOG_ERR,  "%s, malloc failed", __func__);
        }
    }
    if (status != ESP_GATT_OK){
        return;
    }
    memcpy(prepare_write_env->prepare_buf + param->write.offset,
           param->write.value,
           param->write.len);
    prepare_write_env->prepare_len += param->write.len;

}

static esp_bd_addr_t peripheral_addr;
static void gatts_profile_event_handler(esp_gatts_cb_event_t event, esp_gatt_if_t gatts_if, esp_ble_gatts_cb_param_t *param)
{
    static uint16_t exec_write_handle = 0;

    switch (event) {
        case ESP_GATTS_REG_EVT:
        {

            esp_err_t create_attr_ret = sl_ble_gatts_create_attr_tab(gatt_db, gatts_if, HRS_IDX_NB, GATTS_PROFILE_APP_IDX);
            if (create_attr_ret)
            {
                LOG(DLOG_ERR,  "create attr table failed, error code = %x", create_attr_ret);
            }
        }break;
        case ESP_GATTS_READ_EVT:
            LOG(DLOG_INFO,  "ESP_GATTS_READ_EVT");
            break;
            
        case ESP_GATTS_WRITE_EVT:
            /* send response when param->write.need_rsp is true*/
            if (param->write.need_rsp)
            {
                sl_ble_gatts_send_response(gatts_if, param->write.conn_id, param->write.trans_id, ESP_GATT_OK, NULL);
            }
            exec_write_handle = param->write.handle;
            if(param->write.is_prep==0)
            {
            	gatts_recv_deal(param->write.handle,param->write.value,param->write.len);
            }
            else
            {
                ble_prepare_write_event_env(gatts_if, &prepare_write_env, param);
            }
            break;
        case ESP_GATTS_EXEC_WRITE_EVT: 
         //   read_ble_service_data(&handle,prepare_write_env.prepare_buf,prepare_write_env.prepare_len);
			gatts_recv_deal(exec_write_handle,prepare_write_env.prepare_buf,prepare_write_env.prepare_len);
            // the length of gattc prapare write data must be less than GATTS_DEMO_CHAR_VAL_LEN_MAX. 
            ble_exec_write_event_env(&prepare_write_env, param);
            break;
        case ESP_GATTS_MTU_EVT:
            LOG(DLOG_INFO,  "ESP_GATTS_MTU_EVT, MTU %d", param->mtu.mtu);
            break;
        case ESP_GATTS_CONF_EVT:
 //           LOG(DLOG_INFO, GATTS_TA "ESP_GATTS_CONF_EVT, status = %d", param->conf.status);
            break;
        case ESP_GATTS_START_EVT:
            LOG(DLOG_INFO,  "SERVICE_START_EVT, status %d, service_handle %d", param->start.status, param->start.service_handle);
            break;
        case ESP_GATTS_CONNECT_EVT:
			if(param->connect.link_role)
			{
				memcpy(peripheral_addr,param->connect.remote_bda,sizeof(esp_bd_addr_t));
				gatts_profile_tab[GATTS_PROFILE_APP_IDX].conn_id = param->connect.conn_id;
	         //   memcpy(remote_bda,param->connect.remote_bda,sizeof(remote_bda));
	            ble_perip_conn_state   = 1;
	            esp_ble_conn_update_params_t conn_params = {0};
	            memcpy(conn_params.bda, param->connect.remote_bda, sizeof(esp_bd_addr_t));
	            /* For the IOS system, please reference the apple official documents about the ble connection parameters restrictions. */
	            conn_params.latency = 0;
	            conn_params.max_int = 0x20;    // max_int = 0x20*1.25ms = 40ms
	            conn_params.min_int = 0x10;    // min_int = 0x10*1.25ms = 20ms
	            conn_params.timeout = 400;    // timeout = 400*10ms = 4000ms
	            //start sent the update connection parameters to the peer device.
	            sl_ble_gap_update_conn_param(&conn_params);
			}
            break;

        case ESP_GATTS_DISCONNECT_EVT:
			//C3更新到V5的SDK后 discon无link_role
			if(ble_perip_conn_state && memcmp(param->disconnect.remote_bda,peripheral_addr,sizeof(esp_bd_addr_t))==0)
			{
	            ble_perip_conn_state   = 0;
	            LOG(DLOG_INFO,  "ESP_GATTS_DISCONNECT_EVT, reason = 0x%x", param->disconnect.reason);
	         //   esp_ble_gap_stop_advertising();
	        ///    ble_adv_start();//start adv after close connect
			}
            break;
        case ESP_GATTS_CREAT_ATTR_TAB_EVT:{
            if (param->add_attr_tab.status != ESP_GATT_OK){
                LOG(DLOG_ERR,  "create attribute table failed, error code=0x%x", param->add_attr_tab.status);
            }
            else if (param->add_attr_tab.num_handle != HRS_IDX_NB){
                LOG(DLOG_ERR,  "create attribute table abnormally, num_handle (%d) \
                        doesn't equal to HRS_IDX_NB(%d)", param->add_attr_tab.num_handle, HRS_IDX_NB);
            }
            else {
                LOG(DLOG_INFO,  "create attribute table successfully, the number handle = %d\n",param->add_attr_tab.num_handle);
                memcpy(char_handle_table, param->add_attr_tab.handles, sizeof(char_handle_table));
                sl_ble_gatts_start_service(char_handle_table[IDX_SVC]);
            }
            break;
        }
        case ESP_GATTS_STOP_EVT:
        case ESP_GATTS_OPEN_EVT:
        case ESP_GATTS_CANCEL_OPEN_EVT:
        case ESP_GATTS_CLOSE_EVT:
        case ESP_GATTS_LISTEN_EVT:
        case ESP_GATTS_CONGEST_EVT:
        case ESP_GATTS_UNREG_EVT:
        case ESP_GATTS_DELETE_EVT:
        default:
            break;
    }
}


uint8_t get_ble_perip_conn_state(void)
{
	return ble_perip_conn_state;
}
void ble_perip_reg_recv_deal(BLE_PERIP_RECV_DEAL deal)
{
	ble_perip_recv_deal = deal;
}
void ble_perip_discon(void)
{
	sl_ble_gatts_close(gatts_profile_tab[GATTS_PROFILE_APP_IDX].gatts_if,gatts_profile_tab[GATTS_PROFILE_APP_IDX].conn_id);
}
uint8_t ble_perip_send(uint16_t uuid,uint8_t *buf,uint16_t len)
{
	uint8_t ret = 0;
	if(ble_perip_conn_state==0)
		return ret;
	uint16_t handle = 0;
	uint8_t char_seq= 0;
	uint8_t char_value_seq=0;
	switch(uuid)
	{
		case SERVICE_CHAR0_UUID:
			char_seq = IDX_CHAR_0;
			char_value_seq = IDX_CHAR_0_VAL;
			break;
		case SERVICE_CHAR1_UUID:
			char_seq = IDX_CHAR_1;
			char_value_seq = IDX_CHAR_1_VAL;
			break;
		case SERVICE_CHAR2_UUID:
			char_seq = IDX_CHAR_2;
			char_value_seq = IDX_CHAR_2_VAL;
			break;
		case SERVICE_CHAR3_UUID:
			char_seq = IDX_CHAR_3;
			char_value_seq = IDX_CHAR_3_VAL;
			break;
		default:
			LOG(DLOG_ERR,  "ble_perip_send ,uuid no found");
			return ret;
	}
	//特征无写权限
	if((gatt_db[char_seq].att_desc.value[0] &ESP_GATT_CHAR_PROP_BIT_NOTIFY)==0)
		return ret;
	handle = char_handle_table[char_value_seq];
    esp_err_t err = sl_ble_gatts_send_indicate(  gatts_profile_tab[GATTS_PROFILE_APP_IDX].gatts_if, 
                                        gatts_profile_tab[GATTS_PROFILE_APP_IDX].conn_id, handle,
                                        len, buf, false);
    if(err!=0)
    {
        LOG(DLOG_INFO,  "esp_ble_gatts_send_indicate err=%d handle =%d ",err,handle);	
    }
	ret = 1;
	return ret;
}


static void gatts_event_handler(esp_gatts_cb_event_t event, esp_gatt_if_t gatts_if, esp_ble_gatts_cb_param_t *param)
{
    /* If event is register event, store the gatts_if for each profile */
    if (event == ESP_GATTS_REG_EVT) {
        if (param->reg.status == ESP_GATT_OK) {
            gatts_profile_tab[param->reg.app_id].gatts_if = gatts_if;
			LOG(DLOG_INFO, "gatts_event_handler if=%d",gatts_if);
        } else {
            LOG(DLOG_INFO,  "Reg app failed, app_id %04x, status %d\n",
                    param->reg.app_id,
                    param->reg.status);
            return;
        }
    }

    /* If the gatts_if equal to profile A, call profile A cb handler,
     * so here call each profile's callback */
    do {
        int idx;
        for (idx = 0; idx < GATTS_PROFILE_NUM; idx++) {
            if (gatts_if == ESP_GATT_IF_NONE || /* ESP_GATT_IF_NONE, not specify a certain gatt_if, need to call every profile cb function */
                    gatts_if == gatts_profile_tab[idx].gatts_if) {
                if (gatts_profile_tab[idx].gatts_cb) {
                    gatts_profile_tab[idx].gatts_cb(event, gatts_if, param);
                }
            }
        }
    } while (0);
}

void ble_perip_init(void)
{
	esp_err_t ret;

    sl_gatts_event_reg_cb(gatts_event_handler);
	LOG(DLOG_INFO, "sl_ble_gatts_app_register GATTS_PROFILE_INFO_IDX");
    ret = sl_ble_gatts_app_register(GATTS_PROFILE_INFO_IDX);
    if (ret){
        LOG(DLOG_ERR, "gatts app register error, error code = %x", ret);
        return;
    }
	LOG(DLOG_INFO, "sl_ble_gatts_app_register GATTS_PROFILE_APP_IDX");
	ret = sl_ble_gatts_app_register(GATTS_PROFILE_APP_IDX);
    if (ret){
        LOG(DLOG_ERR, "gatts app register error, error code = %x", ret);
        return;
    }
}
