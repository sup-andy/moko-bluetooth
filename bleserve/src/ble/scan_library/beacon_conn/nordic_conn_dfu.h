#ifndef __NORDIC__CONN__DFU__H__
#define __NORDIC__CONN__DFU__H__

#include "system_port.h"


//参考nordic资料 ：https://docs.nordicsemi.com/bundle/sdk_nrf5_v11.0.0/page/bledfu_transport_1.html

static const uint8_t ble_dfu_service_uuid[] = {0x23,0xD1,0xBC,0xEA,0x5F,0x78,0x23,0x15,0xDE,0xEF,0x12,0x12,0x30,0x15,0x00,0x00}; 
static const uint8_t ble_dfu_ctrl_uuid[] = {0x23,0xD1,0xBC,0xEA,0x5F,0x78,0x23,0x15,0xDE,0xEF,0x12,0x12,0x31,0x15,0x00,0x00}; 
static const uint8_t ble_dfu_packet_uuid[] = {0x23,0xD1,0xBC,0xEA,0x5F,0x78,0x23,0x15,0xDE,0xEF,0x12,0x12,0x32,0x15,0x00,0x00}; 
static const uint8_t ble_dfu_ver_uuid[] = {0x23,0xD1,0xBC,0xEA,0x5F,0x78,0x23,0x15,0xDE,0xEF,0x12,0x12,0x34,0x15,0x00,0x00}; 


//DFU 相关
#define NORDIC_DFU_CMD_TIMEOUT				10000 //MS
typedef enum 
{
	OP_CODE_START_DFU          = 1,                                             /**< Value of the Op code field for 'Start DFU' command.*/
    OP_CODE_RECEIVE_INIT       = 2,                                             /**< Value of the Op code field for 'Initialize DFU parameters' command.*/
    OP_CODE_RECEIVE_FW         = 3,                                             /**< Value of the Op code field for 'Receive firmware image' command.*/
    OP_CODE_VALIDATE           = 4,                                             /**< Value of the Op code field for 'Validate firmware' command.*/
    OP_CODE_ACTIVATE_N_RESET   = 5,                                             /**< Value of the Op code field for 'Activate & Reset' command.*/
    OP_CODE_SYS_RESET          = 6,                                             /**< Value of the Op code field for 'Reset System' command.*/
    OP_CODE_IMAGE_SIZE_REQ     = 7,                                             /**< Value of the Op code field for 'Report received image size' command.*/
    OP_CODE_PKT_RCPT_NOTIF_REQ = 8,                                             /**< Value of the Op code field for 'Request packet receipt notification.*/
    OP_CODE_RESPONSE           = 16,                                            /**< Value of the Op code field for 'Response.*/
    OP_CODE_PKT_RCPT_NOTIF     = 17												/**< Value of the Op code field for 'Packets Receipt Notification'.*/
}nordic_dfu_op_code_t;

typedef enum 
{
	DFU_IMAGE_NO = 0,
	DFU_IMAGE_SOFTDEVICE = 0X01,
	DFU_IMAGE_BOOTLOADER = 0X02,
	DFU_IMAGE_SOFTDEVICE_BOOT = 0X03,
	DFU_IMAGE_APP = 0X04,
	//其余的不用管
}nordic_dfu_image_type_t;

typedef enum 
{
	DFU_INIT_PARAM_RECEIVE = 0,
	DFU_INIT_PARAM_COMPLETE = 1,
}nordic_dfu_init_param_t;
typedef enum 
{
	DFU_RESPOND_SUCCESS = 1,
	DFU_RESPOND_INVALID_STATE = 2,	
	DFU_RESPOND_NOT_SUPPORT = 3,	
	DFU_RESPOND_DATA_SIZE_EXCEED = 4,	
	DFU_RESPOND_CRC_ERROR = 5,	
	DFU_RESPOND_OP_FAIL = 6,	
}nordic_dfu_respond_t;
	
#define NORDIC_DFU_INIT_DATA_SIZE	14
#define MAX_NORDIC_DFU_MTU			244



#endif
