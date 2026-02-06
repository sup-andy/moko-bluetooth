//#include <stdint.h>
#include <stdio.h>
#include <pthread.h>
#include <sched.h>
#include <termios.h>
#include <sys/prctl.h>

#include "dbg.h"
#include "system.h"
#include "sl_ble_user.h"
#include "byte_fifo.h"

//#include "driver/uart.h"
#include "system_time.h"
#include "sl_cmd.h"
#include "bleserve.h"

//#include "driver/gpio.h"

//#include "json_msg_deal.h"


//static QueueHandle_t sl_uart_queue_handle;
//static sl_ble_dfu_param_t sl_ble_dfu_param;
//static OTA_STATUS sl_ble_dfu_status;
static uint8_t sl_sys_start_flag = 0;

extern bleserve_t syscfg;



/**
  * @brief  串口事件处理任务
  * @param  null
  * @retval null
  */
static uint8_t sl_ble_deal_buf[1024];

static void sl_ble_uart_recv_deal(void *pvParameters)
{
    prctl(PR_SET_NAME, "sl_ble_uart_recv_deal");

    while(syscfg.running_flag)
    {
        int32_t recv_len = read(syscfg.lwbt.uart_fd ,sl_ble_deal_buf, sizeof(sl_ble_deal_buf));
        if(recv_len > 0)
        {
            sl_cmd_recv(sl_ble_deal_buf, recv_len);
            if (syscfg.lwbt.uart_rxsem)
                sem_post(syscfg.lwbt.uart_rxsem);
        }
        else if (recv_len == 0)
        {
            break;
        }
        else
        {
            if (errno == EINTR)
                continue; 
            else
                break;
        }
    }

}

/**
  * @brief  串口事件处理任务
  * @param  null
  * @retval null
  */

static int sl_uart_tx(uint8_t *pBuf,uint16_t nLen)
{
    SINT32 iRc;
    SINT32 enRet = 0;

    if (NULL == pBuf)
    {
        LOG(DLOG_ERR, "Send buffer is null!\n");
        return -1;
    }
    iRc = write(syscfg.lwbt.uart_fd, (SINT8 *)pBuf, nLen);
    if (iRc < 0)
    {
        if (errno == EPIPE)
        {
            /*
             * This could happen when tries to write to an app that
             * has exited.  Don't print out a scary error message.
             * Just return an error code and let upper layer app handle it.
             */
            LOG(DLOG_ERR, "got EPIPE, dest app is dead, errno:%d reason:%s\n", 
                errno, strerror(errno));
            return -1;
        }
        else if(errno == EAGAIN)
    	{
    	    LOG(DLOG_INFO, "write failed, errno = EAGAIN, need write again");
    		enRet = -1;
    	}
		else
        {
            LOG(DLOG_ERR, "write failed, errno=%d reason:%s\n", 
                errno, strerror(errno));
            enRet = -1;
        }
    }
    else if (iRc != (uint16_t)nLen)
    {
        LOG(DLOG_ERR, "unexpected rc %d, expected %u\n", 
            iRc, nLen);
        enRet = -1;
    }
    
    return enRet;
}


static void sl_ble_rst()
{
    safe_system("echo 0 > /sys/class/gpio/gpio483/value", 1);
    usleep(100*1000);
    safe_system("echo 1 > /sys/class/gpio/gpio483/value", 1);
    sleep(1);
}




/**
  * @brief  串口初始化
  * @param  null
  * @retval null
  */
static void sl_uart_init()
{
    syscfg.lwbt.uart_fd = open_uart(UART_DEV_PATH0, UART_SPEED, 8, 'N', 1);
    if(0 > syscfg.lwbt.uart_fd)
	{
		LOG(DLOG_ERR, "open uart fail..");
		exit(1);
	}

	if (pthread_create(&syscfg.tid_uart_rcv, NULL, (void *)sl_ble_uart_recv_deal, NULL) != 0) {
        perror("pthread_create sl_uart_event_task failed");
        return;
    }
}

void sl_ble_deal(void *param)
{
    
    prctl(PR_SET_NAME, "sl_ble_deal");
	while(syscfg.running_flag)
	{
	    sem_wait(syscfg.lwbt.uart_rxsem);
		sl_cmd_recv_deal_process();
	}
}

void sl_sys_event_deal(sl_sys_event_list_t cmd, uint8_t* buf, uint16_t len)
{
	switch(cmd)
	{
		case SL_SYS_EVENT_START:
			if(sl_sys_start_flag==0)
			{
				sl_sys_start_flag = 1;
			}
			else
			{
				LOG(DLOG_ERR, "sl ble restart ,reset sys");
				safe_system("reboot", 1);
			}
			break;
	}
}

void sl_ble_init()
{
	sl_ble_rst();
	sl_cmd_init();
	sl_uart_reg_cb(sl_uart_tx);
	sl_uart_init();
    sl_sys_event_reg_cb(sl_sys_event_deal);
    if (pthread_create(&syscfg.tid_ble_deal, NULL, (void *)sl_ble_deal, NULL) != 0) {
        perror("pthread_create sl_ble_deal failed");
        return;
    }
}



