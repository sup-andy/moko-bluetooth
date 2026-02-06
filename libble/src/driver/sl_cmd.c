#include <stdio.h>
#include <stdlib.h>

//#include "sl_ble_user.h"
#include "sl_sys_cmd.h"
#include "sl_ble_gap_cmd.h"
#include "sl_ble_gatts_cmd.h"
#include "sl_ble_gattc_cmd.h"
#include "byte_fifo.h"
#include "dbg.h"
#include "sl_cmd.h"
#include "system_time.h"

//#include "freertos/FreeRTOS.h"
//#include "freertos/task.h"
//#include "freertos/semphr.h"
#include "sl_wifi_cmd.h"



static STU_BYTE_QUEUE sl_rx_queue;
static uint8_t sl_rx_buf[SL_CMD_BUF_SIZE + 1];
static uint8_t sl_rx_deal_buf[SL_CMD_MAX_LEN];

static STU_BYTE_QUEUE sl_event_queue;
static uint8_t sl_event_buf[SL_CMD_EVENT_BUF_SIZE + 1];
static uint8_t sl_event_deal_buf[SL_CMD_MAX_LEN];

static uint8_t sl_cmd_rsp_buf[SL_CMD_MAX_LEN];

static STU_BYTE_QUEUE sl_rsp_queue;
static uint8_t sl_rsp_buf[SL_CMD_BUF_SIZE+1];
static uint8_t sl_rsp_deal_buf[SL_CMD_MAX_LEN];

static pthread_mutex_t  sl_cmd_tx_lock;
static pthread_mutex_t  sl_rsp_deal_lock;
//static SemaphoreHandle_t sl_event_sem=NULL;

SL_UART_TX_CALLBACK sl_uart_tx_cb = NULL;


uint32_t sl_gap_event_num = 0;

/**
  * @brief  解析一帧串口数据，对命令的flag: major func进行分类解析
  * @param  buff 一帧数据
  * @param  len 数据长度
  * @retval null
  */
static void sl_cmd_prase_event(uint8_t *buf, uint16_t len)
{
	sl_cmd_head_t *cmd = (sl_cmd_head_t *)buf;
	if(*((uint16_t*)(buf+SL_CMD_HEAD_LEN+cmd->len))!=Sl_CMD_END)
		return;
    switch (cmd->major_func) 
    {
        case SL_FUNC_SYS_EVENT:
            //LOG(DLOG_INFO,"SL_FUNC_SYS_EVENT, minor func = %d \n", cmd->minor_func);
            sl_cmd_sys_event(cmd->minor_func, buf + SL_CMD_HEAD_LEN, len - SL_CMD_MIN_LEN);
            break;
        case SL_FUNC_BLE_GAP_EVENT:
			sl_gap_event_num ++;
        //    LOG(DLOG_ERR,"SL_FUNC_BLE_GAP_EVENT, minor func = %d \n", cmd->minor_func);
            sl_cmd_ble_gap_event(cmd->minor_func, buf + SL_CMD_HEAD_LEN, len - SL_CMD_MIN_LEN);
            break;

        case SL_FUNC_BLE_GATTS_EVENT:
        //    LOG(DLOG_INFO,"SL_FUNC_BLE_GATTS_EVENT, minor func = %d \n", cmd->minor_func);
            sl_cmd_ble_gatts_event(cmd->minor_func, buf + SL_CMD_HEAD_LEN, len - SL_CMD_MIN_LEN);
            break;

        case SL_FUNC_BLE_GATTC_EVENT:
        //    LOG(DLOG_INFO,"SL_FUNC_BLE_GATTC_EVENT, minor func = %d \n", cmd->minor_func);
            sl_cmd_ble_gattc_event(cmd->minor_func, buf + SL_CMD_HEAD_LEN, len - SL_CMD_MIN_LEN);
            break;
        case SL_FUNC_WIFI_EVENT:
            sl_cmd_wifi_event(cmd->minor_func, buf + SL_CMD_HEAD_LEN, len - SL_CMD_MIN_LEN);
            break;
    }
}

static void sl_cmd_prase_rsp(uint8_t *buf, uint16_t len)
{
	sl_cmd_head_t *cmd = (sl_cmd_head_t *)buf;
	if(*((uint16_t*)(buf+SL_CMD_HEAD_LEN+cmd->len))!=Sl_CMD_END)
		return;
    switch (cmd->major_func) 
	{
        case SL_FUNC_SYS:
            LOG(DLOG_INFO,"SL_FUNC_SYS, minor func = %d \n", cmd->minor_func);
            sl_cmd_sys_prase(cmd->minor_func, buf + SL_CMD_HEAD_LEN, len - SL_CMD_MIN_LEN);
            break;

        case SL_FUNC_BLE_GAP_CTRL:
            LOG(DLOG_INFO,"SL_FUNC_BLE_GAP_CTRL, minor func = %d \n", cmd->minor_func);
            sl_cmd_ble_gap_prase(cmd->minor_func, buf + SL_CMD_HEAD_LEN, len - SL_CMD_MIN_LEN);
            break;
       
        case SL_FUNC_BLE_GATTS_CTRL:
            LOG(DLOG_INFO,"SL_FUNC_BLE_GATTS_CTRL, minor func = %d \n", cmd->minor_func);
            sl_cmd_ble_gatts_prase(cmd->minor_func, buf + SL_CMD_HEAD_LEN, len - SL_CMD_MIN_LEN);
            break;

        case SL_FUNC_BLE_GATTC_CTRL:
            LOG(DLOG_INFO,"SL_FUNC_BLE_GATTC_CTRL, minor func = %d \n", cmd->minor_func);
            sl_cmd_ble_gattc_prase(cmd->minor_func, buf + SL_CMD_HEAD_LEN, len - SL_CMD_MIN_LEN);
            break;
        case SL_FUNC_WIFI_CTRL:
			LOG(DLOG_INFO,"SL_FUNC_WIFI_CTRL, minor func = %d \n", cmd->minor_func);
            sl_cmd_wifi_prase(cmd->minor_func, buf + SL_CMD_HEAD_LEN, len - SL_CMD_MIN_LEN);
            break;
    }
}


static uint8_t find_rsp(uint8_t *buf,uint16_t buflen,uint8_t *findbuf,uint16_t findlen,uint16_t *find_offset)
{
	uint16_t start = 0;
	uint16_t remain = buflen;
	if(buf==NULL || findbuf==NULL || find_offset == NULL || findlen==0)
		return 0;
	while(remain>= findlen)
	{
		if(memcmp(buf+start,findbuf,findlen)==0)
		{
			*find_offset = start;
			return 1;
		}
		else
		{
			start ++;
			remain--;
		}
	}
	return 0;
}

void sl_rsp_list_find_deal(uint8_t maojr_func,uint8_t minor_func)
{
	pthread_mutex_lock(&sl_rsp_deal_lock);
	uint16_t queue_len = 0;
	sl_cmd_head_t cmd;
	uint16_t find_offset=0;
	cmd.head = SL_CMD_HEAD;
	cmd.major_func = maojr_func;
	cmd.minor_func = minor_func;
	
	if ((queue_len = queue_data_len(&sl_rsp_queue)) >= SL_CMD_MIN_LEN) 
	{
        queue_buf_refetch(&sl_rsp_queue, sl_rsp_deal_buf, queue_len);
		
		//find head and func.
		if(find_rsp(sl_rsp_deal_buf,queue_len,(uint8_t *)&cmd,4,&find_offset))
		{
			if((queue_len-find_offset)>=SL_CMD_MIN_LEN)
			{
				cmd = *((sl_cmd_head_t*)(sl_rsp_deal_buf+find_offset));
				if((queue_len-find_offset)>=(SL_CMD_MIN_LEN+cmd.len))
				{
					sl_cmd_prase_rsp(sl_rsp_deal_buf+find_offset, SL_CMD_MIN_LEN+cmd.len);
					queue_buf_read(&sl_rsp_queue, sl_rsp_deal_buf,find_offset+SL_CMD_MIN_LEN+cmd.len);
					queue_buf_write(&sl_rsp_queue,sl_rsp_deal_buf,find_offset);
					if(find_offset)
					{
						LOG(DLOG_INFO,"sl_rsp_list_find_deal offset=%d",find_offset);
					}
				//	queue_flush(&sl_rsp_queue);
				}
			}
		}
	}
	pthread_mutex_unlock(&sl_rsp_deal_lock);

}



uint32_t sl_uart_rx_error;

/**
  * @brief  将串口收到的数据存放到队列
  * @param  buf 串口收到的数据
  * @param  len 数据字节数
  * @retval null
  */
void sl_cmd_recv(uint8_t *buf, uint16_t len)
{

	sl_cmd_head_t *cmd = NULL;
    if ((NULL == buf) || (0 == len)) {
        return;
    }

#if 0
    /* 调试打印串口收到的数据 */
    LOG(DLOG_INFO,"uart rx(%d bytes): ", len);
    uint16_t i;
    for (i = 0; i < len; i++) {
        LOG(DLOG_ERR,"%02x ", buf[i]);
    }
   LOG(DLOG_ERR,"\n\n");
#endif

	uint8_t have_event = 0;
    queue_buf_write(&sl_rx_queue, buf, len);
	
    while (queue_data_len(&sl_rx_queue) >= SL_CMD_MIN_LEN) {
        queue_buf_refetch(&sl_rx_queue, sl_rx_deal_buf, SL_CMD_MIN_LEN);

		cmd = (sl_cmd_head_t *)sl_rx_deal_buf;
		if(cmd->head!=SL_CMD_HEAD)
		{
            queue_buf_read(&sl_rx_queue, sl_rx_deal_buf, 1);
       		sl_uart_rx_error +=1;
       		//LOG(DLOG_ERR,"cmd->head!=SL_CMD_HEAD,buf=%02x",sl_rx_deal_buf[0]);
            continue;
		}
		if(cmd->major_func>SL_FUNC_WIFI_EVENT)
		{
			queue_buf_read(&sl_rx_queue, sl_rx_deal_buf, sizeof(cmd->head)+sizeof(cmd->major_func));
			sl_uart_rx_error +=sizeof(cmd->head)+sizeof(cmd->major_func);
			//LOG(DLOG_ERR,"func error ,buf=%02x",sl_rx_deal_buf[0]);
            continue;
		}

        uint16_t need_len = cmd->len + SL_CMD_MIN_LEN;
     //   LOG(DLOG_INFO,"need_len %d \n", need_len);

        /* 判断长度是否溢出 */
        if (need_len > SL_CMD_MAX_LEN) {
            //LOG(DLOG_ERR,"need_len(%d bytes) > sl_cmd_deal_buf(%d bytes)", need_len, SL_CMD_MAX_LEN);
            queue_buf_read(&sl_rx_queue, sl_rx_deal_buf, 1);
			sl_uart_rx_error +=1;
            continue;
        }

        if (queue_data_len(&sl_rx_queue) >= need_len) {
			queue_buf_refetch(&sl_rx_queue, sl_rx_deal_buf, need_len);
		if(*((uint16_t *)(sl_rx_deal_buf+need_len-sizeof(sl_cmd_end_t)))!=Sl_CMD_END)
		{
			queue_buf_read(&sl_rx_queue, sl_rx_deal_buf, 2);
			sl_uart_rx_error += 2;
    		LOG(DLOG_ERR,"cmd->end error");
			continue;
		}
		queue_buf_read(&sl_rx_queue, sl_rx_deal_buf, need_len);
        if ((SL_FUNC_SYS_EVENT == cmd->major_func) || (SL_FUNC_BLE_GAP_EVENT == cmd->major_func) 
            || (SL_FUNC_BLE_GATTS_EVENT == cmd->major_func) || (SL_FUNC_BLE_GATTC_EVENT == cmd->major_func)
            || (SL_FUNC_WIFI_EVENT == cmd->major_func)) 
           {
                queue_buf_write(&sl_event_queue, sl_rx_deal_buf, need_len);
				if(have_event==0)
				{
					have_event = 1;
				//	xSemaphoreGive(sl_event_sem);
				}
            } else {
				//可能存在同时写rsp_queue的情况
    			pthread_mutex_lock(&sl_rsp_deal_lock);
				queue_buf_write(&sl_rsp_queue, sl_rx_deal_buf, need_len);
				pthread_mutex_unlock(&sl_rsp_deal_lock);
            }
        } else
            break;
    }
}


/**
  * @brief  注册处理串口收到的数据的回调函数
  * @param  tx_cb 串口发送函数
  * @retval 0 成功； 1 错误
  */
uint8_t sl_uart_reg_cb(SL_UART_TX_CALLBACK tx_cb)
{
    if (NULL == tx_cb) {
        return 1;
    }

    sl_uart_tx_cb = tx_cb;

    return 0;
}


/**
  * @brief  发送命令数据
  * @param  major_func
  * @param  minor_func
  * @param  buff
  * @param  len
  * @retval null
  */
void sl_cmd_tx(uint8_t major_func, uint8_t minor_func, uint8_t *buf, uint16_t len)
{
    pthread_mutex_lock(&sl_cmd_tx_lock);
	sl_cmd_head_t *cmd = (sl_cmd_head_t *)sl_cmd_rsp_buf;
	cmd->head = SL_CMD_HEAD;
	cmd->major_func = major_func;
	cmd->minor_func = minor_func;
	cmd->len = len;
		

    if (len)
    {
        memcpy(sl_cmd_rsp_buf + SL_CMD_HEAD_LEN, buf, len);
    }
	*((uint16_t *)(sl_cmd_rsp_buf+SL_CMD_HEAD_LEN+len)) = Sl_CMD_END;
	
    if (sl_uart_tx_cb) {
        #if 0
        uint16_t i = 0;
        /* 调试打印串口发送的数据 */
        LOG(DLOG_ERR,"uart tx: ");
        for (i = 0; i < len; i++) {
            LOG(DLOG_ERR,"%02x ", buf[i]);
        }
        #endif
        sl_uart_tx_cb(sl_cmd_rsp_buf, len + SL_CMD_MIN_LEN);
    }
	pthread_mutex_unlock(&sl_cmd_tx_lock);
}


/**
  * @brief  任务：处理串口接收的数据，需要1ms调度一次，可以创建一个线程来运行此函数
  * @param  null
  * @retval null
  */
void sl_cmd_recv_deal_process(void)
{
//	pthread_mutex_lock(sl_event_sem,portMAX_DELAY);
	sl_cmd_head_t *cmd=NULL;
    while (queue_data_len(&sl_event_queue) >= SL_CMD_MIN_LEN) {
        queue_buf_refetch(&sl_event_queue, sl_event_deal_buf, SL_CMD_MIN_LEN);

		cmd = (sl_cmd_head_t *)sl_event_deal_buf;
        if (cmd->head != SL_CMD_HEAD) {
            queue_buf_read(&sl_event_queue, sl_event_deal_buf, 1);
			sl_uart_rx_error += 1;
            continue;
        }

     	uint16_t need_len = cmd->len + SL_CMD_MIN_LEN;
      //  LOG(DLOG_INFO,"need_len %d \n", need_len);

        /* 判断长度是否溢出 */
        if (need_len > SL_CMD_MAX_LEN) {
            LOG(DLOG_ERR,"need_len(%d bytes) > sl_cmd_deal_buf(%d bytes)", need_len, SL_CMD_MAX_LEN);
            queue_buf_read(&sl_event_queue, sl_event_deal_buf, 1);
			sl_uart_rx_error += 1;
            continue;
        }

        if (queue_data_len(&sl_event_queue) >= need_len) {
            queue_buf_read(&sl_event_queue, sl_event_deal_buf, need_len);
            /* 开始解析一帧数据 */
            sl_cmd_prase_event(sl_event_deal_buf, need_len);
        } else
            break;
    }

}


/**
  * @brief  串口从机初始化
  * @param  null
  * @retval null
  */
void sl_cmd_init(void)
{
    LOG(DLOG_INFO,"sl_cmd_init \n");
    pthread_mutex_init(&sl_cmd_tx_lock,NULL);
    pthread_mutex_init(&sl_rsp_deal_lock,NULL);
    queue_byte_init(&sl_rx_queue, sl_rx_buf, SL_CMD_BUF_SIZE+1);
    queue_byte_init(&sl_event_queue, sl_event_buf, SL_CMD_EVENT_BUF_SIZE+1);
	queue_byte_init(&sl_rsp_queue, sl_rsp_buf, SL_CMD_BUF_SIZE+1);
}

