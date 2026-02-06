
#include <signal.h>
#include <time.h>
#include <sys/time.h>

#include "mqtt.h"
#include "bleserve.h"

#define MQTT_MAX_CONNECT_RETRY 3


static void mqtt_message_v5_callback(struct mosquitto *mosq, void *userdata, const struct mosquitto_message *message, const mosquitto_property *props)
{
	st_serv *serv = userdata;
	mqtt_t *mt = &serv->so.mt;
	if(0 == message->payloadlen)
	{
		LOG(DLOG_INFO, "Topic(%s) msg: null.", message->topic);
		goto exit;
	}
    
    LOG(DLOG_NOTICE, "Topic(%s) mid(%d) msg:%s.", message->topic, message->mid, message->payload);
	if(0 == safe_strcmp(message->topic, mt->rpcSubTop))
	{
        json_msg_deal_rpc(message->payload, message->payloadlen);

	} else if(0 == safe_strcmp(message->topic, mt->communSubTop)) {
        json_msg_deal_cmn(message->payload, message->payloadlen);

	} else {
		LOG(DLOG_ERR, "Unknown topic: %s.", message->topic);
	}

exit:
	return;

}

static void mqtt_message_callback(struct mosquitto *mosq, void *userdata, const struct mosquitto_message *message)
{
	st_serv *serv = userdata;
	mqtt_t *mt = &serv->so.mt;
	if(0 == message->payloadlen)
	{
		LOG(DLOG_INFO, "Topic(%s) msg: null.", message->topic);
		goto exit;
	}
    
    LOG(DLOG_NOTICE, "Topic(%s) mid(%d) msg:%s.", message->topic, message->mid, message->payload);
	if(0 == safe_strcmp(message->topic, mt->rpcSubTop))
	{
        json_msg_deal_rpc(message->payload, message->payloadlen);

	} else if(0 == safe_strcmp(message->topic, mt->communSubTop)) {
        json_msg_deal_cmn(message->payload, message->payloadlen);

	} else {
		LOG(DLOG_ERR, "Unknown topic: %s.", message->topic);
	}

exit:
	return;

}


static void mqtt_connect_v5_callback(struct mosquitto *mosq, void *userdata, int result, int flags, const mosquitto_property *properties)
{
	st_serv *serv = userdata;
	mqtt_t *mt = &serv->so.mt;
    char t_value[8] = {0};
	if(!result)
	{
		/* Subscribe to broker information topics on successful connect. */
		LOG(DLOG_NOTICE, "Mqtt Connected!");
		if(str_not_null(mt->rpcSubTop))
			//mosquitto_subscribe(mosq, NULL, mt->rpcSubTop, mt->qos);
            mosquitto_subscribe_v5(mosq, NULL, mt->rpcSubTop, mt->qos, 0, NULL);
		if(str_not_null(mt->communSubTop))
			//mosquitto_subscribe(mosq, NULL, mt->communSubTop, mt->qos);
            mosquitto_subscribe_v5(mosq, NULL, mt->communSubTop, mt->qos, 0, NULL);
		mt->disconnect = 0;
	}
	else
	{
		LOG(DLOG_ERR, "This time Connect failed,ERR(%d):%s", result, mosquitto_connack_string(result));
		mt->disconnect = 1;
	}
	set_memint(serv->disser, result);
    snprintf(t_value, sizeof(t_value), "%d", result);
    w_file(DISSERVER, "w", t_value);
}

static void mqtt_connect_callback(struct mosquitto *mosq, void *userdata, int result)
{
	st_serv *serv = userdata;
	mqtt_t *mt = &serv->so.mt;
    char t_value[8] = {0};
	if(!result)
	{
		/* Subscribe to broker information topics on successful connect. */
		LOG(DLOG_NOTICE, "Mqtt Connected!");
		if(str_not_null(mt->rpcSubTop))
			mosquitto_subscribe(mosq, NULL, mt->rpcSubTop, mt->qos);
		if(str_not_null(mt->communSubTop))
			mosquitto_subscribe(mosq, NULL, mt->communSubTop, mt->qos);
		mt->disconnect = 0;
	}
	else
	{
		LOG(DLOG_ERR, "This time Connect failed,ERR(%d):%s", result, mosquitto_connack_string(result));
		mt->disconnect = 1;
	}
	set_memint(serv->disser, result);
    snprintf(t_value, sizeof(t_value), "%d", result);
    w_file(DISSERVER, "w", t_value);
}


static void mqtt_disconnect_v5_callback(struct mosquitto *mosq, void *userdata, int result, const mosquitto_property *props)
{
	st_serv *serv = userdata;
	mqtt_t *mt = &serv->so.mt;
    char t_value[8] = {0};
	set_memint(serv->disser, result);
	mt->disconnect = 1;
    snprintf(t_value, sizeof(t_value), "%d", result);
    w_file(DISSERVER, "w", t_value);
	LOG(DLOG_NOTICE, "Warning Disconnect Server,ERR(%d):%s", result, mosquitto_strerror(result));
}

static void mqtt_disconnect_callback(struct mosquitto *mosq, void *userdata, int result)
{
	st_serv *serv = userdata;
	mqtt_t *mt = &serv->so.mt;
    
    char t_value[8] = {0};
	set_memint(serv->disser, result);
	mt->disconnect = 1;
    snprintf(t_value, sizeof(t_value), "%d", result);
    w_file(DISSERVER, "w", t_value);
	LOG(DLOG_NOTICE, "Warning Disconnect Server,ERR(%d):%s", result, mosquitto_strerror(result));
}

static void mqtt_subscribe_v5_callback(struct mosquitto *mosq, void *userdata, int mid, int qos_count, const int *granted_qos, const mosquitto_property *props)
{
	int i;
	LOG(DLOG_NOTICE, "Subscribed (mid: %d): %d", mid, granted_qos[0]);
	for(i=1; i < qos_count; i++)
	{
		LOG(DLOG_NOTICE, ", %d", granted_qos[i]);
	}
	LOG(DLOG_NOTICE, "\n");
}

static void mqtt_subscribe_callback(struct mosquitto *mosq, void *userdata, int mid, int qos_count, const int *granted_qos)
{
	int i;
	LOG(DLOG_NOTICE, "Subscribed (mid: %d): %d", mid, granted_qos[0]);
	for(i=1; i < qos_count; i++)
	{
		LOG(DLOG_NOTICE, ", %d", granted_qos[i]);
	}
	LOG(DLOG_NOTICE, "\n");
}

static void mqtt_log_callback(struct mosquitto *mosq, void *userdata, int level, const char *str)
{
	st_serv *serv = userdata;
	if(serv->postintv > 0)
		LOG(DLOG_DEBUG, "MQTT LOG:%s", str);
}

int load_mqttconf(st_serv *serv)
{
	mqtt_t *mt = &serv->so.mt;
	char value[BUF_256] = {0};

    uci_get_value("bleserve.mqtt.version", value);
    mt->version = atoi(value);

	uci_get_value("bleserve.mqtt.type", value);
	if(0 == safe_strcasecmp(value, "ssl"))
		mt->ssl = 1;
	uci_get_value("bleserve.mqtt.certtype", mt->type);		
    uci_get_value("bleserve.mqtt.ssca", mt->sca);
    uci_get_value("bleserve.mqtt.ca", mt->ca);		
    uci_get_value("bleserve.mqtt.cert", mt->cert);		
    uci_get_value("bleserve.mqtt.key", mt->key);		
	uci_get_value("bleserve.mqtt.host", mt->host);
	uci_get_value("bleserve.mqtt.port", value);
	mt->port = atoi(value);
	if(0 == mt->port)
	{
		if(mt->ssl)
			mt->port = 8883;
		else
			mt->port = 1883;
	}
	uci_get_value("bleserve.mqtt.clientid", mt->clientid);
    uci_get_value("bleserve.mqtt.cleansession", value);
    mt->clean_session = atoi(value);
    uci_get_value("bleserve.mqtt.keepalive", value);
    mt->keepalive = atoi(value);
    if(10 > mt->keepalive)
        mt->keepalive = 10;
	uci_get_value("bleserve.mqtt.qos",  value);
	mt->qos = atoi(value);	
	uci_get_value("bleserve.mqtt.username", mt->username);
	uci_get_value("bleserve.mqtt.password", mt->password);	
	uci_get_value("bleserve.mqtt.contimeout", value);
	mt->contimeout = atoi(value);
	
	uci_get_value("bleserve.mqtt.scanpubtopic", mt->scanpubtopic);
    uci_get_value("bleserve.mqtt.scanpubqos", value);
    mt->scanpubqos = atoi(value);
	uci_get_value("bleserve.mqtt.rpcPubTop", mt->rpcPubTop);
	uci_get_value("bleserve.mqtt.rpcSubTop", mt->rpcSubTop);
    uci_get_value("bleserve.mqtt.rpcQos", value);
    mt->rpcPubQos = atoi(value);
    mt->communPubQos = atoi(value);
	uci_get_value("bleserve.mqtt.communPubTop", mt->communPubTop);
	uci_get_value("bleserve.mqtt.communSubTop", mt->communSubTop);
    //uci_get_value("bleserve.mqtt.communPubQos", value);
	uci_get_value("bleserve.mqtt.proxyhost", mt->socks5_host);
	uci_get_value("bleserve.mqtt.proxyport", value);
	mt->socks5_port = atoi(value);
	uci_get_value("bleserve.mqtt.proxyusername", mt->socks5_username);
	uci_get_value("bleserve.mqtt.proxypassword", mt->socks5_password);
	uci_get_value("bleserve.server.maxdata",  value);
	serv->maxjson = atoi(value) ? atoi(value) : 128;
	
	uci_get_value("bleserve.mqtt.lastwillset", value);
	if(atoi(value)){
		uci_get_value("bleserve.mqtt.lastwillqos", value);
		mt->willqos = atoi(value);
		uci_get_value("bleserve.mqtt.lastwillretain", value);
		mt->willretain = atoi(value);
		uci_get_value("bleserve.mqtt.lastwillTop", mt->willTop);
		uci_get_value("bleserve.mqtt.lastwillpayload", mt->willPayload);
	}
}

int mqtt_send_srmsg(void *arg)
{
	int ret = 0;
	st_serv *serv = arg;
	mqtt_t *mt = &serv->so.mt;	
	if(mt->noconnection)
	{
		mt->noconnection = mosquitto_connect(mt->mosq, mt->host, mt->port, mt->keepalive);
		LOG(DLOG_ERR, "Try connect %s:%d, result=%d..", mt->host, mt->port, !mt->noconnection);	
		return 1;	
	}	
	if(str_not_null(mt->scanpubtopic))
        if(mt->version == MQTT_PROTOCOL_V5)
		    ret = mosquitto_publish_v5(mt->mosq, NULL, mt->scanpubtopic, serv->postlen, serv->postbuff, mt->scanpubqos, 0, NULL);
        else
            ret = mosquitto_publish(mt->mosq, NULL, mt->scanpubtopic, serv->postlen, serv->postbuff, mt->scanpubqos, 0);
	return (ret || mt->disconnect);
}

int mqtt_send_rpc_srmsg(void *arg)
{
	int ret = 0;
	st_serv *serv = arg;
	mqtt_t *mt = &serv->so.mt;	
	if(mt->noconnection)
	{
		mt->noconnection = mosquitto_connect(mt->mosq, mt->host, mt->port, mt->keepalive);
		LOG(DLOG_ERR, "Try connect %s:%d, result=%d..", mt->host, mt->port, !mt->noconnection);	
		return 1;	
	}	
	if(str_not_null(mt->rpcPubTop))
        if(mt->version == MQTT_PROTOCOL_V5)
		    ret = mosquitto_publish_v5(mt->mosq, NULL, mt->rpcPubTop, serv->postlen_rpc, serv->postbuff_rpc, mt->rpcPubQos, 0, NULL);
        else
           ret = mosquitto_publish(mt->mosq, NULL, mt->rpcPubTop, serv->postlen_rpc, serv->postbuff_rpc, mt->rpcPubQos, 0);
	return (ret || mt->disconnect);
}

int mqtt_send_cmn_srmsg(void *arg)
{
	int ret = 0;
	st_serv *serv = arg;
	mqtt_t *mt = &serv->so.mt;	
	if(mt->noconnection)
	{
		mt->noconnection = mosquitto_connect(mt->mosq, mt->host, mt->port, mt->keepalive);
		LOG(DLOG_ERR, "Try connect %s:%d, result=%d..", mt->host, mt->port, !mt->noconnection);	
		return 1;	
	}	
	if(str_not_null(mt->communPubTop))
        if(mt->version == MQTT_PROTOCOL_V5)
		    ret = mosquitto_publish_v5(mt->mosq, NULL, mt->communPubTop, serv->postlen_cmn, serv->postbuff_cmn, mt->rpcPubQos, 0, NULL);
        else
            ret = mosquitto_publish(mt->mosq, NULL, mt->communPubTop, serv->postlen_cmn, serv->postbuff_cmn, mt->rpcPubQos, 0);
	return (ret || mt->disconnect);
}

int init_mqtt(st_serv *serv)
{
	int retry = 0;
	mqtt_t *mt = &serv->so.mt;
	char *clientid = NULL;
	const char *username = NULL;
	const char *password = NULL;
	const char *socks5_username = NULL;
	const char *socks5_password = NULL;	
	mosquitto_lib_init(); 
	if(str_not_null(mt->clientid))
		clientid = mt->clientid;
	while(NULL == (mt->mosq = mosquitto_new(clientid,mt->clean_session,NULL)))
	{
		LOG(DLOG_ERR, "create client failed..");
		exit(1);
	}
    if(mt->version == MQTT_PROTOCOL_V5)
        mosquitto_int_option(mt->mosq, MOSQ_OPT_PROTOCOL_VERSION, MQTT_PROTOCOL_V5);
    else if(mt->version == MQTT_PROTOCOL_V311)
        mosquitto_int_option(mt->mosq, MOSQ_OPT_PROTOCOL_VERSION, MQTT_PROTOCOL_V311);
    else
        mosquitto_int_option(mt->mosq, MOSQ_OPT_PROTOCOL_VERSION, MQTT_PROTOCOL_V31);
	if(mt->ssl)
	{
		if(0 == safe_strcasecmp(mt->type, "CA_SIGN")) {
            mosquitto_tls_opts_set(mt->mosq, 0, "tlsv1.2", NULL);
            mosquitto_tls_insecure_set(mt->mosq, true);
            mosquitto_tls_set(mt->mosq, F_DEFCA, NULL, NULL, NULL, NULL);
		} else if(0 == safe_strcasecmp(mt->type, "CA_CERT")) {
            mosquitto_tls_opts_set(mt->mosq, 1, "tlsv1.2", NULL);
            mosquitto_tls_insecure_set(mt->mosq, true);
            mosquitto_tls_set(mt->mosq, F_SCA, NULL, NULL, NULL, NULL);
		} else if(0 == safe_strcasecmp(mt->type, "SE_SIGN")) {
            mosquitto_tls_opts_set(mt->mosq, 1, "tlsv1.2", NULL);
            mosquitto_tls_insecure_set(mt->mosq, true);
            mosquitto_tls_set(mt->mosq, F_CA, NULL, F_CERT, F_KEY, NULL);
		}

	}

	if(str_not_null(mt->username))
		username = mt->username;
	if(str_not_null(mt->password))
		password = mt->password;
	if(username)
		mosquitto_username_pw_set(mt->mosq, username, password);

	mosquitto_user_data_set(mt->mosq, serv);
	//mosquitto_con_timeout_set(mt->mosq, mt->contimeout);
	mosquitto_log_callback_set(mt->mosq, mqtt_log_callback);
    if(mt->version == MQTT_PROTOCOL_V5)
    {
        mosquitto_connect_v5_callback_set(mt->mosq, mqtt_connect_v5_callback);
        mosquitto_disconnect_v5_callback_set(mt->mosq, mqtt_disconnect_v5_callback);
        mosquitto_message_v5_callback_set(mt->mosq, mqtt_message_v5_callback);
        mosquitto_subscribe_v5_callback_set(mt->mosq, mqtt_subscribe_v5_callback);
    }
    else
    {
        mosquitto_connect_callback_set(mt->mosq, mqtt_connect_callback);
    	mosquitto_disconnect_callback_set(mt->mosq, mqtt_disconnect_callback);	
    	mosquitto_message_callback_set(mt->mosq, mqtt_message_callback);
    	mosquitto_subscribe_callback_set(mt->mosq, mqtt_subscribe_callback);
    }

	if(str_not_null(mt->socks5_username))
		socks5_username = mt->socks5_username;
	if(str_not_null(mt->socks5_password))
		socks5_password = mt->socks5_password;	
	if(str_not_null(mt->socks5_host))
		mosquitto_socks5_set(mt->mosq, mt->socks5_host, mt->socks5_port, socks5_username, socks5_password);

	if(str_not_null(mt->willTop) && str_not_null(mt->willPayload))
		mosquitto_will_set(mt->mosq, mt->willTop, strlen(mt->willPayload), mt->willPayload, mt->willqos, mt->willretain);
	
	for(retry = 0; (0 != (mt->noconnection = mosquitto_connect(mt->mosq, mt->host, mt->port, mt->keepalive))); retry++)
	{
		LOG(DLOG_ERR, "Unable to connect %s:%d..", mt->host, mt->port);	
		if((retry > MQTT_MAX_CONNECT_RETRY) || (access(BLE_VERSION_PATH0, F_OK)))
			break;
		sleep(2);
	}
   
	while(0 != mosquitto_loop_start(mt->mosq))
	{
		LOG(DLOG_ERR, "mosquitto loop error\n");
		sleep(2);
	}
	if(!mt->noconnection)
		set_memint(serv->disser, 0);

	serv->mosqid = mosquitto_get_threadid(mt->mosq);
	serv->send = mqtt_send_srmsg;
	serv->send_rpc = mqtt_send_rpc_srmsg;
	serv->send_cmn = mqtt_send_cmn_srmsg;

    return 0;
}

int stop_mqtt(st_serv *serv)
{
	mqtt_t *mt = &serv->so.mt;
	mosquitto_destroy(mt->mosq);
	mosquitto_lib_cleanup();
}
