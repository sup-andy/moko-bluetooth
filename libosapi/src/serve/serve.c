/************************************************************************
#
#  Copyright (c) 2019-2029  MOKOTECHNOLOGY Co., Ltd.
#  All Rights Reserved
#
#  author: lichuanhe
#  create date: 2020-8-7
# 
# Unless you and MOKOTECHNOLOGY execute a separate written software license 
# agreement governing use of this software, this software is licensed 
# to you under the terms of the GNU General Public License version 2 
# (the "GPL"), with the following added to such license:
# 
#    As a special exception, the copyright holders of this software give 
#    you permission to link this software with independent modules, and 
#    to copy and distribute the resulting executable under terms of your 
#    choice, provided that you also meet, for each linked independent 
#    module, the terms and conditions of the license of that module. 
#    An independent module is a module which is not derived from this
#    software.  The special exception does not apply to any modifications 
#    of the software.  
# 
# Not withstanding the above, under no circumstances may you combine 
# this software in any way with any other MOKOTECHNOLOGY software provided 
# under a license other than the GPL, without MOKOTECHNOLOGY's express prior 
# written consent. 
#
# Revision Table
#
*************************************************************************/


#ifdef __cplusplus
#if __cplusplus
    extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */

/******************************************************************************
 *                               INCLUDES                                     *
 ******************************************************************************/

#include "serve.h"
#include "uci_cmd.h"
#include "system.h"

const char *match_null="${NULL}";
const char *match_gwmac="${gatewayMAC}";

int get_custom_enable(void)
{
	static int enable = -1;
	char value[64] = {0};
	if(enable < 0)
	{
		uci_get_value("bleserve.custom.enable", value);
		enable = atoi(value);
	}
	return enable;
}

int get_ble(ble_t *ble)
{
	int ret = 0;
    
    uci_get_value("bleserve.server.upintv", 	ble->upintv);
    uci_get_value("bleserve.server.upformat", 	ble->upformat);
    uci_get_value("bleserve.server.maxdata", 	ble->maxdata);

	uci_get_value("bleserve.server.Uptime", 	ble->Uptime);
	uci_get_value("bleserve.server.Uptype",     ble->Uptype);
	uci_get_value("bleserve.server.Upconnectable", 	ble->Upconnectable);
    if(str_yes_null(ble->Upconnectable))
		sprintf(ble->Upconnectable, "0");
	uci_get_value("bleserve.server.Upadvdata", 	ble->Upadvdata);
    uci_get_value("bleserve.server.Upscancount", 	ble->Upscancount);


	uci_get_value("bleserve.server.usbstore", 	ble->usbstore);

    uci_get_value("bleserve.server.onlineintv", 	ble->onlineintv);

	uci_get_value("bleserve.blescan.phytype", 	ble->phytype);
	uci_get_value("bleserve.blescan.activescan",ble->activescan);
	return ret;
}

int check_set_ble(ble_t *ble)
{
	int ret = -1;
	int digit = 0;
	int digit2 = 0;


	if(str_not_null(ble->upintv) && safe_strtol(ble->upintv, 0, (long *)&digit))
		goto exit;	
    if((digit < 0) || (digit > 86400))
    {
        LOG(DLOG_ERR, "invalid upintv[%s]", ble->upintv);
        goto exit;
    }

	if(safe_strcmp(ble->upformat, "json_parse") && safe_strcmp(ble->upformat, "json_raw") 
        && safe_strcmp(ble->upformat, "hex"))
		goto exit;

	if(str_not_null(ble->maxdata) && safe_strtol(ble->maxdata, 0, (long *)&digit))
		goto exit;	

	if(str_not_null(ble->Uptime) && safe_strtol(ble->Uptime, 0, (long *)&digit))
		goto exit;	
	if(str_not_null(ble->Uptype) && safe_strtol(ble->Uptype, 0, (long *)&digit))
		goto exit;	
	if(str_not_null(ble->Upadvdata) && safe_strtol(ble->Upadvdata, 0, (long *)&digit))
		goto exit;	
	if(str_not_null(ble->Upconnectable) &&  safe_strtol(ble->Upconnectable, 0, (long *)&digit))
		goto exit;
    if(str_not_null(ble->Upscancount) &&  safe_strtol(ble->Upscancount, 0, (long *)&digit))
		goto exit;
	if(safe_strtol(ble->usbstore, 0, (long *)&digit))
		goto exit;	
    
	if(str_not_null(ble->onlineintv) && safe_strtol(ble->onlineintv, 0, (long *)&digit))
		goto exit;	
    if((digit < 0) || (digit > 86400))
    {
        LOG(DLOG_ERR, "invalid onlineintv[%s]", ble->onlineintv);
        goto exit;
    }
	if(safe_strtol(ble->activescan, 0, (long *)&digit))
		goto exit;	
    if(safe_strtol(ble->phytype, 0, (long *)&digit))
		goto exit;	
	ret = 0;
exit:
	return ret;
}

int set_ble(ble_t *ble)
{
	int ret = -1;
	
	if(check_set_ble(ble))
	{
		LOG(DLOG_ERR, "check_set_ble params error!");
		goto exit;
	}
    uci_set_value("bleserve.server.upintv",     ble->upintv, false);
    uci_set_value("bleserve.server.upformat",   ble->upformat, false);
    uci_set_value("bleserve.server.maxdata",   ble->maxdata, false);

	uci_set_value("bleserve.server.Uptime", 	ble->Uptime, false);
	uci_set_value("bleserve.server.Uptype",     ble->Uptype, false);
	uci_set_value("bleserve.server.Upconnectable", ble->Upconnectable, false);
	uci_set_value("bleserve.server.Upadvdata", 	ble->Upadvdata, false);
	uci_set_value("bleserve.server.Upscancount", 	ble->Upscancount, false);
	uci_set_value("bleserve.server.usbstore", 	ble->usbstore, false);	
    uci_set_value("bleserve.server.onlineintv",     ble->onlineintv, false);


	uci_set_value("bleserve.blescan.phytype", 	ble->phytype, false);
	uci_set_value("bleserve.blescan.activescan",ble->activescan, true);

	ret = 0;
    uci_commit_config("bleserve");
exit:	
	return ret;	
}

int get_ble_filter(ble_filter_t *filter)
{
	int ret = 0;
    char value[64] = {0};
    
	uci_get_value("bleserve.blescan.fltrssi",	filter->fltrssi);
	uci_get_value("bleserve.blescan.fltmac", 	filter->fltmac);
	uci_get_value("bleserve.blescan.fltname", 	filter->fltname);
	uci_get_value("bleserve.blescan.fltrule",	filter->fltrule);
	if(str_yes_null(filter->fltrule))
		sprintf(filter->fltrule, "mac&name&raw");	
	uci_get_value("bleserve.blescan.fltdup", 	filter->fltdup);
	if(str_yes_null(filter->fltdup))
		sprintf(filter->fltdup, "none");
    

    uci_get_value("bleserve.blescan.fltiBeacon_enable", filter->ibeacon.enable);
    uci_get_value("bleserve.blescan.fltiBeacon_uuid", filter->ibeacon.uuid);
    uci_get_value("bleserve.blescan.fltiBeacon_min_majon", filter->ibeacon.min_major);
    uci_get_value("bleserve.blescan.fltiBeacon_max_major", filter->ibeacon.max_major);
    uci_get_value("bleserve.blescan.fltiBeacon_min_minor", filter->ibeacon.min_minor);
    uci_get_value("bleserve.blescan.fltiBeacon_max_minor", filter->ibeacon.max_minor);
    
    uci_get_value("bleserve.blescan.fltEddystone_UID_enable", filter->eddystone_uid.enable);
    uci_get_value("bleserve.blescan.fltEddystone_UID_namespace", filter->eddystone_uid.namesp);
    uci_get_value("bleserve.blescan.fltEddystone_UID_instance", filter->eddystone_uid.instance);

    uci_get_value("bleserve.blescan.fltEddystone_TLM_enable", filter->eddystone_tlm.enable);
    uci_get_value("bleserve.blescan.fltEddystone_TLM_version", filter->eddystone_tlm.version);

    uci_get_value("bleserve.blescan.fltEddystone_URL_enable", filter->eddystone_url.enable);
    uci_get_value("bleserve.blescan.fltEddystone_URL_url", filter->eddystone_url.url);

    uci_get_value("bleserve.blescan.fltbxp_button_enable", filter->bxp_button.enable);
    uci_get_value("bleserve.blescan.fltbxp_button_single_press", filter->bxp_button.single_press);
    uci_get_value("bleserve.blescan.fltbxp_button_double_press", filter->bxp_button.double_press);
    uci_get_value("bleserve.blescan.fltbxp_button_long_press", filter->bxp_button.long_press);
    uci_get_value("bleserve.blescan.fltbxp_abnormal_inactivity", filter->bxp_button.abnormal_inactivity);


    uci_get_value("bleserve.blescan.fltbxp_tag_enable", filter->bxp_tag.enable);
    uci_get_value("bleserve.blescan.fltbxp_tag_id", filter->bxp_tag.id);


    uci_get_value("bleserve.blescan.fltmk_pir_enable", filter->mk_pir.enable);
    uci_get_value("bleserve.blescan.fltmk_pir_delay_response_status", filter->mk_pir.delay_response_status);
    uci_get_value("bleserve.blescan.fltmk_pir_door_status", filter->mk_pir.door_status);
    uci_get_value("bleserve.blescan.fltmk_pir_sensor_sensitivity", filter->mk_pir.sensor_sensitivity);
    uci_get_value("bleserve.blescan.fltmk_pir_sensor_detection_status", filter->mk_pir.sensor_detection_status);
    uci_get_value("bleserve.blescan.fltmk_pir_min_major", filter->mk_pir.min_major);
    uci_get_value("bleserve.blescan.fltmk_pir_max_major", filter->mk_pir.max_major);
    uci_get_value("bleserve.blescan.fltmk_pir_min_minor", filter->mk_pir.min_minor);
    uci_get_value("bleserve.blescan.fltmk_pir_max_minor", filter->mk_pir.max_minor);


    uci_get_value("bleserve.blescan.fltmk_tof_enable", filter->mk_tof.enable);
    uci_get_value("bleserve.blescan.fltmk_tof_mfg_code", filter->mk_tof.mfg_code);

    uci_get_value("bleserve.blescan.fltmk_nano_enable", filter->mk_nano.enable);
    uci_get_value("bleserve.blescan.fltmk_nano_mf_id", filter->mk_nano.mf_id);
    
    uci_get_value("bleserve.blescan.fltmk_nano_adv_type", filter->mk_nano.adv_type);


    uci_get_value("bleserve.blescan.fltbxp_deviceinfo_enable", filter->bxp_deviceinfo.enable);

    uci_get_value("bleserve.blescan.fltbxp_acc_enable", filter->bxp_acc.enable);

    uci_get_value("bleserve.blescan.fltbxp_th_enable", filter->bxp_th.enable);

    uci_get_value("bleserve.blescan.fltunknown_enable", filter->unknown.enable);
    uci_get_value("bleserve.blescan.fltunknown_raw", filter->unknown.raw);

	return ret;
}

int check_set_ble_filter(ble_filter_t *filter)
{
	int ret = -1;
	int digit = 0;
	int digit2 = 0;
	if(str_not_null(filter->fltrssi))
	{
		if(safe_strtol(filter->fltrssi, 0, (long *)&digit))
			goto exit;
		if((digit < -127) || (digit > 0))
			goto exit;
	}
	if(str_not_null(filter->fltrule))
	{
		if(safe_strcmp(filter->fltrule, "none") && safe_strcmp(filter->fltrule, "mac") && \
            safe_strcmp(filter->fltrule, "name") && safe_strcmp(filter->fltrule, "raw") && \
            safe_strcmp(filter->fltrule, "name&raw") && safe_strcmp(filter->fltrule, "all") && \
			safe_strcmp(filter->fltrule, "name|raw") && safe_strcmp(filter->fltrule, "mac&name"))
			goto exit;
	}
    if(str_not_null(filter->fltrule))
	{
    	if(safe_strcmp(filter->fltdup, "none") && safe_strcmp(filter->fltdup, "mac") && \
    		safe_strcmp(filter->fltdup, "mac&type") && safe_strcmp(filter->fltdup, "mac&raw"))
    		goto exit;
    }
    
	if(str_not_null(filter->fltrssi))
	{
		if(safe_strtol(filter->fltrssi, 0, (long *)&digit))
			goto exit;
		if((digit < -127) || (digit > 0))
			goto exit;
	}
	
	if(str_not_null(filter->ibeacon.enable) && safe_strtol(filter->ibeacon.enable, 0, (long *)&digit))
		goto exit;
    if(safe_strtol(filter->ibeacon.min_major, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 65535))
        goto exit;
    if(safe_strtol(filter->ibeacon.max_major, 0, (long *)&digit2))
        goto exit;
    if((digit2 < 0) || (digit2 > 65535))
        goto exit;
    if(digit >= digit2)
        goto exit;

    if(safe_strtol(filter->ibeacon.min_minor, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 65535))
        goto exit;
    if(safe_strtol(filter->ibeacon.max_minor, 0, (long *)&digit2))
        goto exit;
    if((digit2 < 0) || (digit2 > 65535))
        goto exit;
    if(digit >= digit2)
        goto exit;

	if(str_not_null(filter->eddystone_uid.enable) && safe_strtol(filter->eddystone_uid.enable, 0, (long *)&digit))
		goto exit;

	if(str_not_null(filter->eddystone_tlm.enable) && safe_strtol(filter->eddystone_tlm.enable, 0, (long *)&digit))
		goto exit;
	if(str_not_null(filter->eddystone_tlm.version) && safe_strtol(filter->eddystone_tlm.version, 0, (long *)&digit))
		goto exit;
    if((digit < 0) || (digit > 3))
        goto exit;

	if(str_not_null(filter->eddystone_url.enable) && safe_strtol(filter->eddystone_url.enable, 0, (long *)&digit))
		goto exit;

	if(str_not_null(filter->bxp_button.enable) && safe_strtol(filter->bxp_button.enable, 0, (long *)&digit))
		goto exit;
	if(str_not_null(filter->bxp_button.single_press) && safe_strtol(filter->bxp_button.single_press, 0, (long *)&digit))
		goto exit;
    if(str_not_null(filter->bxp_button.double_press) && safe_strtol(filter->bxp_button.double_press, 0, (long *)&digit))
		goto exit;
    if(str_not_null(filter->bxp_button.long_press) && safe_strtol(filter->bxp_button.long_press, 0, (long *)&digit))
		goto exit;
    if(str_not_null(filter->bxp_button.abnormal_inactivity) && safe_strtol(filter->bxp_button.abnormal_inactivity, 0, (long *)&digit))
		goto exit;


	if(str_not_null(filter->bxp_tag.enable) && safe_strtol(filter->bxp_tag.enable, 0, (long *)&digit))
		goto exit;

	if(str_not_null(filter->mk_pir.enable) && safe_strtol(filter->mk_pir.enable, 0, (long *)&digit))
		goto exit;
    if(safe_strtol(filter->mk_pir.delay_response_status, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 3))
        goto exit;

    if(safe_strtol(filter->mk_pir.door_status, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 2))
        goto exit;

    if(safe_strtol(filter->mk_pir.sensor_sensitivity, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 3))
        goto exit;

    if(safe_strtol(filter->mk_pir.sensor_detection_status, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 2))
        goto exit;

    
    if(safe_strtol(filter->mk_pir.min_major, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 65535))
        goto exit;
    if(safe_strtol(filter->mk_pir.max_major, 0, (long *)&digit2))
        goto exit;
    if((digit2 < 0) || (digit2 > 65535))
        goto exit;
    if(digit >= digit2)
        goto exit;

    if(safe_strtol(filter->mk_pir.min_minor, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 65535))
        goto exit;
    if(safe_strtol(filter->mk_pir.max_minor, 0, (long *)&digit2))
        goto exit;
    if((digit2 < 0) || (digit2 > 65535))
        goto exit;
    if(digit >= digit2)
        goto exit;
    if(safe_strtol(filter->mk_tof.enable, 0, (long *)&digit))
        goto exit;
    if(safe_strtol(filter->mk_nano.enable, 0, (long *)&digit))
        goto exit;
    if(safe_strtol(filter->mk_nano.adv_type, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 2))
        goto exit;
    if(safe_strtol(filter->bxp_deviceinfo.enable, 0, (long *)&digit))
        goto exit;
    if(safe_strtol(filter->bxp_acc.enable, 0, (long *)&digit))
        goto exit;
    if(safe_strtol(filter->bxp_th.enable, 0, (long *)&digit))
        goto exit;
    if(safe_strtol(filter->unknown.enable, 0, (long *)&digit))
        goto exit;

	ret = 0;
exit:
	return ret;
}


int set_ble_filter(ble_filter_t *filter)
{
	int ret = -1;
	
	if(check_set_ble_filter(filter))
	{
		LOG(DLOG_ERR, "check_set_ble_filter params error!");
		goto exit;
	}

	uci_set_value("bleserve.blescan.fltrssi",	filter->fltrssi, false);
	uci_set_value("bleserve.blescan.fltmac", 	filter->fltmac, false);
	uci_set_value("bleserve.blescan.fltname", 	filter->fltname, false);
	uci_set_value("bleserve.blescan.fltrule",	filter->fltrule, false);

	uci_set_value("bleserve.blescan.fltdup", 	filter->fltdup, false);

    uci_set_value("bleserve.blescan.fltiBeacon_enable", filter->ibeacon.enable, false);
    uci_set_value("bleserve.blescan.fltiBeacon_uuid", filter->ibeacon.uuid, false);
    uci_set_value("bleserve.blescan.fltiBeacon_min_majon", filter->ibeacon.min_major, false);
    uci_set_value("bleserve.blescan.fltiBeacon_max_major", filter->ibeacon.max_major, false);
    uci_set_value("bleserve.blescan.fltiBeacon_min_minor", filter->ibeacon.min_minor, false);
    uci_set_value("bleserve.blescan.fltiBeacon_max_minor", filter->ibeacon.max_minor, false);
    
    uci_set_value("bleserve.blescan.fltEddystone_UID_enable", filter->eddystone_uid.enable, false);
    uci_set_value("bleserve.blescan.fltEddystone_UID_namespace", filter->eddystone_uid.namesp, false);
    uci_set_value("bleserve.blescan.fltEddystone_UID_instance", filter->eddystone_uid.instance, false);

    uci_set_value("bleserve.blescan.fltEddystone_TLM_enable", filter->eddystone_tlm.enable, false);
    uci_set_value("bleserve.blescan.fltEddystone_TLM_version", filter->eddystone_tlm.version, false);

    uci_set_value("bleserve.blescan.fltEddystone_URL_enable", filter->eddystone_url.enable, false);
    uci_set_value("bleserve.blescan.fltEddystone_URL_url", filter->eddystone_url.url, false);

    uci_set_value("bleserve.blescan.fltbxp_button_enable", filter->bxp_button.enable, false);
    uci_set_value("bleserve.blescan.fltbxp_button_single_press", filter->bxp_button.single_press, false);
    uci_set_value("bleserve.blescan.fltbxp_button_double_press", filter->bxp_button.double_press, false);
    uci_set_value("bleserve.blescan.fltbxp_button_long_press", filter->bxp_button.long_press, false);
    uci_set_value("bleserve.blescan.fltbxp_abnormal_inactivity", filter->bxp_button.abnormal_inactivity, false);


    uci_set_value("bleserve.blescan.fltbxp_tag_enable", filter->bxp_tag.enable, false);
    uci_set_value("bleserve.blescan.fltbxp_tag_id", filter->bxp_tag.id, false);


    uci_set_value("bleserve.blescan.fltmk_pir_enable", filter->mk_pir.enable, false);
    uci_set_value("bleserve.blescan.fltmk_pir_delay_response_status", filter->mk_pir.delay_response_status, false);
    uci_set_value("bleserve.blescan.fltmk_pir_door_status", filter->mk_pir.door_status, false);
    uci_set_value("bleserve.blescan.fltmk_pir_sensor_sensitivity", filter->mk_pir.sensor_sensitivity, false);
    uci_set_value("bleserve.blescan.fltmk_pir_sensor_detection_status", filter->mk_pir.sensor_detection_status, false);
    uci_set_value("bleserve.blescan.fltmk_pir_min_major", filter->mk_pir.min_major, false);
    uci_set_value("bleserve.blescan.fltmk_pir_max_major", filter->mk_pir.max_major, false);
    uci_set_value("bleserve.blescan.fltmk_pir_min_minor", filter->mk_pir.min_minor, false);
    uci_set_value("bleserve.blescan.fltmk_pir_max_minor", filter->mk_pir.max_minor, false);


    uci_set_value("bleserve.blescan.fltmk_tof_enable", filter->mk_tof.enable, false);
    uci_set_value("bleserve.blescan.fltmk_tof_mfg_code", filter->mk_tof.mfg_code, false);

    uci_set_value("bleserve.blescan.fltmk_nano_enable", filter->mk_nano.enable, false);
    uci_set_value("bleserve.blescan.fltmk_nano_mf_id", filter->mk_nano.mf_id, false);
    
    uci_set_value("bleserve.blescan.fltmk_nano_adv_type", filter->mk_nano.adv_type, false);


    uci_set_value("bleserve.blescan.fltbxp_deviceinfo_enable", filter->bxp_deviceinfo.enable, false);

    uci_set_value("bleserve.blescan.fltbxp_acc_enable", filter->bxp_acc.enable, false);

    uci_set_value("bleserve.blescan.fltbxp_th_enable", filter->bxp_th.enable, false);

    uci_set_value("bleserve.blescan.fltunknown_enable", filter->unknown.enable, false);

    uci_set_value("bleserve.blescan.fltunknown_raw", filter->unknown.raw, false);


	ret = 0;
    uci_commit_config("bleserve");
exit:	
	return ret;	
}

int get_ble_adv(ble_adv_t *adv)
{
	int ret = 0;
    
	uci_get_value("bleserve.bleadv.enable", adv->enable);
	uci_get_value("bleserve.bleadv.uuid", adv->uuid);
	uci_get_value("bleserve.bleadv.minor", adv->minor);
	uci_get_value("bleserve.bleadv.major", adv->major);
	uci_get_value("bleserve.bleadv.rssi",  adv->rssi);
	uci_get_value("bleserve.bleadv.adv_interval", adv->adv_interval);
	uci_get_value("bleserve.bleadv.tx_power_seq", adv->tx_power_seq);

	return ret;
}
int check_set_ble_adv(ble_adv_t *adv)
{
	int ret = -1;
	int digit = 0;
	int digit2 = 0;
	if(str_not_null(adv->enable) && safe_strtol(adv->enable, 0, (long *)&digit))
		goto exit;


    if(str_not_null(adv->uuid))
	{
    	if(strlen(adv->uuid) != 32)
    		goto exit;
    }
    
    if(safe_strtol(adv->major, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 65535))
        goto exit;
    if(safe_strtol(adv->minor, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 65535))
        goto exit;

    if(safe_strtol(adv->rssi, 0, (long *)&digit))
        goto exit;
    if((digit < -100) || (digit > 0))
        goto exit;
    if(safe_strtol(adv->adv_interval, 0, (long *)&digit))
        goto exit;
    if((digit < 0) || (digit > 100))
        goto exit;
	if(str_not_null(adv->tx_power_seq) && safe_strtol(adv->tx_power_seq, 0, (long *)&digit))
		goto exit;


	ret = 0;
exit:
	return ret;
}


int set_ble_adv(ble_adv_t *adv)
{
	int ret = -1;
	
	if(check_set_ble_adv(adv))
	{
		LOG(DLOG_ERR, "check_set_ble_adv params error!");
		goto exit;
	}

    
	uci_set_value("bleserve.bleadv.enable", adv->enable, false);
	uci_set_value("bleserve.bleadv.uuid", adv->uuid, false);
	uci_set_value("bleserve.bleadv.minor", adv->minor, false);
	uci_set_value("bleserve.bleadv.major", adv->major, false);
	uci_set_value("bleserve.bleadv.rssi",  adv->rssi, false);
	uci_set_value("bleserve.bleadv.adv_interval", adv->adv_interval, false);
	uci_set_value("bleserve.bleadv.tx_power_seq", adv->tx_power_seq, false);

	ret = 0;
    uci_commit_config("bleserve");
exit:	
	return ret;	
}

int get_service(service_t *sv)
{
	int ret = 0;
	char *p = NULL;
	http_st *http = &sv->http;
	mqtt_st *mqtt = &sv->mqtt;
	char value[BUF_256] = {0};
	
	uci_get_value("bleserve.server.type", sv->accessmode);
	//uci_get_value("bleserve.server.upintv", sv->upintv.timeval);
	//uci_get_value("bleserve.server.upunit", sv->upintv.timeunit);
	//uci_get_value("bleserve.server.onlineintv", sv->onlineintv.timeval);
	//uci_get_value("bleserve.server.onlineunit", sv->onlineintv.timeunit);
	//if(str_yes_null(sv->onlineintv.timeunit))
	//	sprintf(sv->onlineintv.timeunit,"s");
	
	uci_get_value("bleserve.mqtt.type", mqtt->proto);
	uci_get_value("bleserve.mqtt.host", mqtt->inter_host);
	uci_get_value("bleserve.mqtt.port", mqtt->inter_port);

    uci_get_value("bleserve.mqtt.version", mqtt->version);
	uci_get_value("bleserve.mqtt.username", mqtt->username);
	uci_get_value("bleserve.mqtt.password", mqtt->password);	

	uci_get_value("bleserve.mqtt.certtype", mqtt->certtype);
	if(str_yes_null(mqtt->certtype))
		strcpy(mqtt->certtype, "SE_SIGN");
	
	uci_get_value("bleserve.mqtt.clientid", mqtt->clientid);
	uci_get_value("bleserve.mqtt.cleansession", mqtt->clean_session);
    uci_get_value("bleserve.mqtt.keepalive", mqtt->keepalive);
	uci_get_value("bleserve.mqtt.qos",  mqtt->qos);

  	uci_get_value("bleserve.mqtt.scanpubtopic", mqtt->scanpubtopic);
    uci_get_value("bleserve.mqtt.scanpubqos", mqtt->scanpubqos);
	uci_get_value("bleserve.mqtt.rpcPubTop", mqtt->rpcPubTop);
	uci_get_value("bleserve.mqtt.rpcSubTop", mqtt->rpcSubTop);
	uci_get_value("bleserve.mqtt.communPubTop", mqtt->communPubTop);
	uci_get_value("bleserve.mqtt.communSubTop", mqtt->communSubTop);
    uci_get_value("bleserve.mqtt.rpcQos", mqtt->rpcQos);
	
	uci_get_value("bleserve.mqtt.keepalive",mqtt->keepalive);
    uci_get_value("bleserve.mqtt.contimeout", mqtt->contimeout);
	uci_get_value("bleserve.server.maxdata",	mqtt->maxdata);
	
	uci_get_value("bleserve.mqtt.sca",  mqtt->sca);		
	uci_get_value("bleserve.mqtt.ca",   mqtt->ca);	
	uci_get_value("bleserve.mqtt.cert", mqtt->cert);	
	uci_get_value("bleserve.mqtt.key",  mqtt->key);
	
	uci_get_value("bleserve.mqtt.lastwillset", value);
	mqtt->lastwillset = atoi(value);
	uci_get_value("bleserve.mqtt.lastwillqos", mqtt->lastwillqos);
	if(str_yes_null(mqtt->lastwillqos))
		safe_strcpy(mqtt->lastwillqos, "1");

	uci_get_value("bleserve.mqtt.lastwillTop", mqtt->lastwillTop);
	uci_get_value("bleserve.mqtt.lastwillpayload", mqtt->lastwillpayload);

	uci_get_value("bleserve.http.url",      http->inter_url);
	if(NULL != (p = strchr(http->inter_url, ':'))) {
		*p++='\0';
		*p++='\0';
		*p++='\0';
		snprintf(http->proto,sizeof(http->proto),"%s", http->inter_url);
		snprintf(http->url,sizeof(http->url),"%s", p);
	} else {
		snprintf(http->proto,sizeof(http->proto), "%s","http");
	}

	uci_get_value("bleserve.http.username", http->username);
	uci_get_value("bleserve.http.password", http->password);
	uci_get_value("bleserve.http.contimeout", http->contimeout);
	
	uci_get_value("bleserve.http.certtype", http->certtype);
    if(str_yes_null(http->certtype))
		strcpy(http->certtype, "CA_SIGN");
	uci_get_value("bleserve.http.sca",  http->sca);
	uci_get_value("bleserve.http.maxmisrsp",  http->maxmisrsp);
	if(atoi(http->maxmisrsp)){
		safe_strcpy(http->maxmisrspcnt, http->maxmisrsp);
		sprintf(http->maxmisrsp, "1");
	}else{
		sprintf(http->maxmisrspcnt, "3");
		sprintf(http->maxmisrsp, "0");
	}
	uci_get_value("bleserve.server.maxdata",	http->maxdata);

	return ret;
}
int prev_set_service(service_t *sv)
{
	int ret = -1;
	char *p = NULL;
	char *port = NULL;
	mqtt_st *mqtt = &sv->mqtt;
	http_st *http = &sv->http;

	if(0 == safe_strcasecmp(sv->accessmode, "MQTT")) {
	} else if(0 == safe_strcasecmp(sv->accessmode, "HTTP")) {
		snprintf(http->inter_url, sizeof(http->inter_url), "%s://%s", http->proto, http->url);
	} else{
		goto exit;
	}
	ret = 0;
exit:
	return ret;
}

static int time_cell_to_sec(time_cell_t *tm){
	int digit = 0;
	assert(tm);
	if(safe_strtol(tm->timeval, 0, (long *)&digit))
		goto exit;
	if((digit < 0) || (digit > 65535))
		goto exit;
	if(0 == safe_strcmp(tm->timeunit, "s")){
	}else if(0 == safe_strcmp(tm->timeunit, "min")){
		digit *=60;
	}else if(0 == safe_strcmp(tm->timeunit, "h")){
		digit *=3600;
	}else{
		goto exit;
	}
	return digit;
exit:
	return -1;
}

int check_set_service(service_t *sv)
{
	int ret = -1;
	int digit = 0;
	int digitx = 0;
	int digity = 0;
	http_st *http = &sv->http;
	mqtt_st *mqtt = &sv->mqtt;	
	

	if(0 == safe_strcasecmp(sv->accessmode, "MQTT")) {
		if(string_match(mqtt->inter_host, DOMAIN_PATTERN) && !check_ip(mqtt->inter_host))
		{
			LOG(DLOG_ERR, "invalid mqtt host/ip");
			goto exit;
		}
		if(str_not_null(mqtt->inter_port)) {
			if(safe_strtol(mqtt->inter_port, 0, (long *)&digit))
				goto exit;
			if((digit < 1) || (digit > 65535))
			{
				LOG(DLOG_ERR, "invalid mqtt port");
				goto exit;
			}
		}
        if(0 != safe_strcasecmp(mqtt->proto, "ssl") && 0 != safe_strcasecmp(mqtt->proto, "tcp"))
        {
            LOG(DLOG_ERR, "invalid mqtt proto");
            goto exit;
        }
		if(0 == safe_strcasecmp(mqtt->proto, "ssl")) {
            if(str_yes_null(mqtt->certurl))
            {
    			if(0 == safe_strcasecmp(mqtt->certtype, "CA_CERT")) {
    				if( access(FILE_SCA, F_OK) )
    				{
    					LOG(DLOG_ERR, "non mqtt cert file");
    					Err_Goto(ret, 3, exit);
    				}
    			} else if(0 == safe_strcasecmp(mqtt->certtype, "CA_SIGN")) {
    			} else if(0 == safe_strcasecmp(mqtt->certtype, "SE_SIGN")) {
    				if( access(FILE_CA, F_OK) || \
        			    access(FILE_CERT, F_OK) || \
        			    access(FILE_KEY, F_OK) )
    					if( access(FILE_SCA, F_OK) )
    					{
    						LOG(DLOG_ERR, "non mqtt cert file");
    						Err_Goto(ret, 3, exit);
    					}
    			} else {
    					LOG(DLOG_ERR, "invalid mqtt cert type[%s]",mqtt->certtype);
    			        goto exit;
    			}
            }
            else
            {
                if(string_match(mqtt->certurl, HTTP_URL_PATTERN))
				{
					LOG(DLOG_ERR, "invalid mqtt cert url");
					goto exit;
				} 
				if(0 == safe_strcasecmp(mqtt->certtype, "CA_CERT")) {
					if(str_yes_null(mqtt->sca))
					{
						LOG(DLOG_ERR, "non mqtt cert filename");
						goto exit;
					}
				} else if(0 == safe_strcasecmp(mqtt->certtype, "CA_SIGN")) {
				} else if(0 == safe_strcasecmp(mqtt->certtype, "SE_SIGN")) {
					if(str_yes_null(mqtt->ca) || str_yes_null(mqtt->cert) || str_yes_null(mqtt->key))
					{
						LOG(DLOG_ERR, "non mqtt cert filename");
						goto exit;
					}
				} else {
					LOG(DLOG_ERR, "invalid mqtt cert type[%s]",mqtt->certtype);
			        goto exit;
				}
            }
		} 
	}else if(0 == safe_strcasecmp(sv->accessmode, "HTTP")) {
		if(string_match(http->inter_url, HTTP_URL_PATTERN))
		{
			LOG(DLOG_ERR, "invalid http url[%s]", http->inter_url);
			goto exit;   
		}
        if(0 == safe_strcasecmp(http->proto, "https")) {
			if(0 == safe_strcasecmp(http->certtype, "CA_CERT")) {
				if( access(FILE_SCA_HTTPS, F_OK) )
				{
					LOG(DLOG_ERR, "non mqtt cert file");
					Err_Goto(ret, 3, exit);
				}
			} 
		}
	}
    else{
		LOG(DLOG_ERR, "invalid access mode[%s]", sv->accessmode);
        goto exit;
	}
	
	ret = 0;
exit:
	return ret;
}

int set_service(service_t *sv, bool need_prev)
{
	int ret = -1;
	http_st *http = &sv->http;
	mqtt_st *mqtt = &sv->mqtt;	
	char mac[MAC_STR_LEN] = {0};

	if(need_prev)
	{	
		if(0 != (ret = prev_set_service(sv)))
		{
			LOG(DLOG_ERR, "prev_set_service params error!");
			goto exit;
		}
	}
	if(0 != (ret = check_set_service(sv)))
	{
		LOG(DLOG_ERR, "check_set_service params error!");
		goto exit;
	}
	if(0 == safe_strcasecmp(sv->accessmode, "MQTT")){
    	if(0 == safe_strcasecmp(mqtt->proto, "ssl"))
    	{
            uci_set_value("bleserve.mqtt.certtype", mqtt->certtype, false);
    	    if(str_yes_null(mqtt->certurl))
            {
    			if(0 == safe_strcasecmp(mqtt->certtype, "SE_SIGN"))
    			{
        			if((access(FILE_CA, F_OK) == 0) \
        			&& (access(FILE_CERT, F_OK) == 0) \
        			&& (access(FILE_KEY, F_OK) == 0)){
    					if(str_not_null(mqtt->ca))
    						uci_set_value("bleserve.mqtt.ca",   mqtt->ca, false);
    					if(str_not_null(mqtt->cert))
    						uci_set_value("bleserve.mqtt.cert", mqtt->cert, false);
    					if(str_not_null(mqtt->key))
    						uci_set_value("bleserve.mqtt.key",  mqtt->key, false);
        			}else{
        			    remove(FILE_CA);
        				remove(FILE_CERT);
        				remove(FILE_KEY);
        				goto exit;
        			}
    			} else if(0 == safe_strcasecmp(mqtt->certtype, "CA_CERT")) {
    				if(access(FILE_SCA, F_OK) == 0)
    				{
    					printf("sca=%s.\n", mqtt->sca);
    					if(str_not_null(mqtt->sca))
        					uci_set_value("bleserve.mqtt.sca",   mqtt->sca, false);
    				}
    			}
            }
            else
            {
				char hfs_url[BUF_512] = {0};
				if(access("/tmp/hfs", F_OK) == 0)
					system("rm -rf /tmp/hfs/*");
				else
					mkdir("/tmp/hfs", S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);
				if(0 == safe_strcasecmp(mqtt->certtype, "SE_SIGN"))
				{
					snprintf(hfs_url, BUF_512, "%s/%s", mqtt->certurl, mqtt->ca);
					if (0 != wget(hfs_url, "/tmp/hfs", mqtt->ca, 3)) {
						Err_Goto(ret, 2, exit);
					}
					snprintf(hfs_url, BUF_512, "%s/%s", mqtt->certurl, mqtt->cert);
					if (0 != wget(hfs_url, "/tmp/hfs", mqtt->cert, 3)) {
						Err_Goto(ret, 2, exit);
					}
					snprintf(hfs_url, BUF_512, "%s/%s", mqtt->certurl, mqtt->key);
					if (0 != wget(hfs_url, "/tmp/hfs", mqtt->key, 3)) {
						Err_Goto(ret, 2, exit);
					}
					snprintf(hfs_url, BUF_512, "/tmp/hfs/%s", mqtt->ca);
					move(hfs_url, FILE_CA, 0);
					snprintf(hfs_url, BUF_512, "/tmp/hfs/%s", mqtt->cert);
					move(hfs_url, FILE_CERT, 0);
					snprintf(hfs_url, BUF_512, "/tmp/hfs/%s", mqtt->key);
					move(hfs_url, FILE_KEY, 0);
					uci_set_value("bleserve.mqtt.ca",   mqtt->ca, false);
					uci_set_value("bleserve.mqtt.cert", mqtt->cert, false);
					uci_set_value("bleserve.mqtt.key",  mqtt->key, false);
				}else if(0 == safe_strcasecmp(mqtt->certtype, "CA_CERT")) {
					snprintf(hfs_url, BUF_512, "%s/%s", mqtt->certurl, mqtt->sca);
					if (0 != wget(hfs_url, "/tmp/hfs", mqtt->sca, 3)) {
						Err_Goto(ret, 2, exit);
					}
					snprintf(hfs_url, BUF_512, "/tmp/hfs/%s", mqtt->sca);
					move(hfs_url, FILE_SCA, 0);
                    uci_del_value("bleserve.mqtt.ca", false);
					uci_del_value("bleserve.mqtt.cert", false);
					uci_del_value("bleserve.mqtt.key", false);
					uci_set_value("bleserve.mqtt.sca",   mqtt->sca, false);
				}
    		}
    	}

        //uci_set_value("bleserve.mqtt.version", mqtt->version, false);
    	uci_set_value("bleserve.mqtt.type", mqtt->proto, false);
    	uci_set_value("bleserve.mqtt.host", mqtt->inter_host, false);
    	uci_set_value("bleserve.mqtt.port", mqtt->inter_port, false);
    	uci_set_value("bleserve.mqtt.username", mqtt->username, false);
    	uci_set_value("bleserve.mqtt.password", mqtt->password, false);
			
    	//uci_set_value("bleserve.mqtt.qos",  mqtt->qos, false);

		sprintf(mac, "%02x%02x%02x%02x%02x%02x", PRINT_MAC(get_gwmac()));
		if(strcmp(mqtt->clientid, match_null))
			uci_set_value("bleserve.mqtt.clientid", safe_strrpl(mqtt->clientid,  match_gwmac, mac), false);
		if(strcmp(mqtt->scanpubtopic, match_null))
    		uci_set_value("bleserve.mqtt.scanpubtopic", safe_strrpl(mqtt->scanpubtopic, match_gwmac, mac), false);
		if(strcmp(mqtt->rpcPubTop, match_null))
    		uci_set_value("bleserve.mqtt.rpcPubTop", safe_strrpl(mqtt->rpcPubTop, match_gwmac, mac), false);
		if(strcmp(mqtt->rpcSubTop, match_null))
    		uci_set_value("bleserve.mqtt.rpcSubTop", safe_strrpl(mqtt->rpcSubTop, match_gwmac, mac), false);
		if(strcmp(mqtt->communPubTop, match_null))
    		uci_set_value("bleserve.mqtt.communPubTop", safe_strrpl(mqtt->communPubTop, match_gwmac, mac), false);
		if(strcmp(mqtt->communSubTop, match_null))
    		uci_set_value("bleserve.mqtt.communSubTop", safe_strrpl(mqtt->communSubTop, match_gwmac, mac), false);

        uci_set_value("bleserve.mqtt.scanpubqos",mqtt->scanpubqos, false);
        uci_set_value("bleserve.mqtt.rpcQos",mqtt->rpcQos, false);
        
    	uci_set_value("bleserve.mqtt.keepalive", mqtt->keepalive, false);
	    uci_set_value("bleserve.mqtt.cleansession",mqtt->clean_session, false);
		//if(safe_strcmp(sv->upformat, "hex"))
		//	uci_set_value("bleserve.mqtt.maxdata", mqtt->maxdata, false);

		uci_set_value("bleserve.mqtt.lastwillset",mqtt->lastwillset ? "1" : "0", false);
	    uci_set_value("bleserve.mqtt.lastwillqos", mqtt->lastwillqos, false);
		uci_set_value("bleserve.mqtt.lastwillTop", mqtt->lastwillTop, false);
		uci_set_value("bleserve.mqtt.lastwillpayload", mqtt->lastwillpayload, false);
	}
    else if (0 == safe_strcasecmp(sv->accessmode, "HTTP")) { 
		uci_set_value("bleserve.http.url",      http->inter_url, false);
    	uci_set_value("bleserve.http.username", http->username, false);
    	uci_set_value("bleserve.http.password", http->password, false);
		uci_set_value("bleserve.http.contimeout", http->contimeout, false);
        if(0 == safe_strcasecmp(http->proto, "https"))
    	{
            uci_set_value("bleserve.http.certtype", http->certtype, false);
             if(0 == safe_strcasecmp(http->certtype, "CA_CERT")) {
                uci_set_value("bleserve.http.certtype", http->certtype, false);
				if(access(FILE_SCA_HTTPS, F_OK) == 0)
				{
					printf("sca=%s.\n", http->sca);
					if(str_not_null(http->sca))
    					uci_set_value("bleserve.http.sca",   http->sca, false);
				}
			}
    	}
	}else {
	    goto exit;
    }
	uci_set_value("bleserve.server.type", sv->accessmode, false);		
    /*
	uci_set_value("bleserve.server.upformat", sv->upformat, false);
	uci_set_value("bleserve.server.upintv", sv->upintv.timeval, false);
	uci_set_value("bleserve.server.upunit", sv->upintv.timeunit, false);
	
	if(safe_strcmp(sv->upformat, "json_pre")){
		uci_set_value("bleserve.server.onlineintv", sv->onlineintv.timeval, false);
		uci_set_value("bleserve.server.onlineunit", sv->onlineintv.timeunit, false);
	}
	*/
    uci_commit_config("bleserve");
	
	ret = 0;
exit:	
	return ret;	
}
#if 0
int set_service_rpc(service_t *sv, bool need_prev)
{
	int ret = -1;
	http_st *http = &sv->http;
	mqtt_st *mqtt = &sv->mqtt;	
	char mac[MAC_STR_LEN] = {0};

	if(need_prev)
	{	
		if(0 != (ret = prev_set_service(sv)))
		{
			LOG(DLOG_ERR, "prev_set_service params error!");
			goto exit;
		}
	}
	if(0 != (ret = check_set_service(sv)))
	{
		LOG(DLOG_ERR, "check_set_service params error!");
		goto exit;
	}
	if(0 == safe_strcasecmp(sv->accessmode, "MQTT")){
    	if(0 == safe_strcasecmp(mqtt->proto, "ssl"))
        {
            uci_set_value("bleserve.mqtt.certtype", mqtt->certtype, false);
            if(str_not_null(mqtt->sca))
                uci_set_value("bleserve.mqtt.sca", mqtt->sca, false);
            if(str_not_null(mqtt->ca))
                uci_set_value("bleserve.mqtt.ca", mqtt->ca, false);
            if(str_not_null(mqtt->cert))
                uci_set_value("bleserve.mqtt.cert", mqtt->cert, false);
            if(str_not_null(mqtt->key))
                uci_set_value("bleserve.mqtt.key", mqtt->key, false);

        }   

        uci_set_value("bleserve.mqtt.version", mqtt->version, false);
    	uci_set_value("bleserve.mqtt.type", mqtt->proto, false);
    	uci_set_value("bleserve.mqtt.host", mqtt->inter_host, false);
    	uci_set_value("bleserve.mqtt.port", mqtt->inter_port, false);
    	uci_set_value("bleserve.mqtt.username", mqtt->username, false);
    	uci_set_value("bleserve.mqtt.password", mqtt->password, false);

	
    	uci_set_value("bleserve.mqtt.qos",  mqtt->qos, false);

		sprintf(mac, "%02x%02x%02x%02x%02x%02x", PRINT_MAC(get_gwmac()));
		if(strcmp(mqtt->clientid, match_null))
			uci_set_value("bleserve.mqtt.clientid", safe_strrpl(mqtt->clientid,  match_gwmac, mac), false);
		if(strcmp(mqtt->scanpubtopic, match_null))
    		uci_set_value("bleserve.mqtt.scanpubtopic", safe_strrpl(mqtt->scanpubtopic, match_gwmac, mac), false);
		if(strcmp(mqtt->rpcPubTop, match_null))
    		uci_set_value("bleserve.mqtt.rpcPubTop", safe_strrpl(mqtt->rpcPubTop, match_gwmac, mac), false);
		if(strcmp(mqtt->rpcSubTop, match_null))
    		uci_set_value("bleserve.mqtt.rpcSubTop", safe_strrpl(mqtt->rpcSubTop, match_gwmac, mac), false);
		if(strcmp(mqtt->communPubTop, match_null))
    		uci_set_value("bleserve.mqtt.communPubTop", safe_strrpl(mqtt->communPubTop, match_gwmac, mac), false);
		if(strcmp(mqtt->communSubTop, match_null))
    		uci_set_value("bleserve.mqtt.communSubTop", safe_strrpl(mqtt->communSubTop, match_gwmac, mac), false);

    	uci_set_value("bleserve.mqtt.scanpubqos",  mqtt->scanpubqos, false);
        uci_set_value("bleserve.mqtt.rpcQos",  mqtt->rpcQos, false);

        
    	uci_set_value("bleserve.mqtt.keepalive",mqtt->keepalive, false);
	    uci_set_value("bleserve.mqtt.contimeout", mqtt->contimeout, false);
		if(safe_strcmp(sv->upformat, "hex"))
			uci_set_value("bleserve.mqtt.maxdata", mqtt->maxdata, false);

		uci_set_value("bleserve.mqtt.lastwillset",mqtt->lastwillset ? "1" : "0", false);
	    uci_set_value("bleserve.mqtt.lastwillqos", mqtt->lastwillqos, false);
		uci_set_value("bleserve.mqtt.lastwillTop", mqtt->lastwillTop, false);
		uci_set_value("bleserve.mqtt.lastwillpayload", mqtt->lastwillpayload, false);
	}
    else if (0 == safe_strcasecmp(sv->accessmode, "HTTP")) { 
		uci_set_value("bleserve.http.url",      http->inter_url, false);
    	uci_set_value("bleserve.http.username", http->username, false);
    	uci_set_value("bleserve.http.password", http->password, false);
		uci_set_value("bleserve.http.contimeout", http->contimeout, false);
		if(safe_strcmp(sv->upformat, "hex"))
			uci_set_value("bleserve.http.maxdata", http->maxdata, false);
		if(atoi(http->maxmisrsp)){
			uci_set_value("bleserve.http.maxmisrsp",  http->maxmisrspcnt, false);
		}else{
			uci_set_value("bleserve.http.maxmisrsp",  "", false);
		}
	}else {
	    goto exit;
    }
	uci_set_value("bleserve.server.type", sv->accessmode, false);		
	uci_set_value("bleserve.server.upformat", sv->upformat, false);
	uci_set_value("bleserve.server.upintv", sv->upintv.timeval, false);
	uci_set_value("bleserve.server.upunit", sv->upintv.timeunit, false);
	
	if(safe_strcmp(sv->upformat, "json_pre")){
		uci_set_value("bleserve.server.onlineintv", sv->onlineintv.timeval, false);
		uci_set_value("bleserve.server.onlineunit", sv->onlineintv.timeunit, false);
	}
    uci_commit_config("bleserve");
	
	ret = 0;
exit:	
	return ret;	
}
#endif
void delay_bleserve_restart(void)
{
    safe_system("sleep 1 && /etc/init.d/bleserve restart &", 1);
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */



