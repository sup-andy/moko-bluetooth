//#include <stdint.h>
#include <stdio.h>
#include <pthread.h>
#include <sched.h>
#include <termios.h>
#include <sys/prctl.h>

#include "dbg.h"
#include "system.h"
#include "bletools.h"
#include "byte_fifo.h"

//#include "driver/uart.h"
//#include "freertos/FreeRTOS.h"
//#include "freertos/task.h"
#include "system_time.h"
//#include "esp_log.h"
#include "sl_cmd.h"
//#include "driver/gpio.h"
//#include "esp_http_client.h"

//#include "json_msg_deal.h"
//#include "system_ctrl.h"


//static QueueHandle_t sl_uart_queue_handle;
//static sl_ble_dfu_param_t sl_ble_dfu_param;
//static OTA_STATUS sl_ble_dfu_status;
static uint8_t sl_sys_start_flag = 0;


int uart_fd = -1;


/**
  * @brief  串口事件处理任务
  * @param  null
  * @retval null
  */
static uint8_t sl_ble_deal_buf[1024];
char *uart_path = NULL;
char *mac_path = NULL;
char *version_path = NULL;
char *gpio_no = NULL;


static void sl_uart_event_task(void *pvParameters)
{
    prctl(PR_SET_NAME, "sl_ble_uart_recv_deal");

    while(1)
    {
        int32_t recv_len =  read(uart_fd,sl_ble_deal_buf,sizeof(sl_ble_deal_buf));
        if(recv_len)
        {
            sl_cmd_recv(sl_ble_deal_buf,recv_len);
            //sem_post(bt_config.lwbt.uart_rxsem);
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
    iRc = write(uart_fd, (SINT8 *)pBuf, nLen);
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
    char cmd[128] = {0};
    snprintf(cmd, sizeof(cmd), "echo 0 > /sys/class/gpio/%s/value", gpio_no);
    safe_system(cmd, 1);
    usleep(100*1000);
    snprintf(cmd, sizeof(cmd), "echo 1 > /sys/class/gpio/%s/value", gpio_no);
    safe_system(cmd, 1);
    sleep(1);
}







/**
  * @brief  串口初始化
  * @param  null
  * @retval null
  */
static void sl_uart_init()
{
    pthread_t tid_uart_rcv;
    uart_fd = open_uart(uart_path, UART_SPEED, 8, 'N', 1);
    if(0 > uart_fd)
	{
		LOG(DLOG_ERR, "open uart fail..");
		exit(0);
	}

	if (pthread_create(&tid_uart_rcv, NULL, (void *)sl_uart_event_task, NULL) != 0) {
        perror("pthread_create sl_uart_event_task failed");
        return;
    }
}

void sl_ble_deal(void *param)
{
	while(1)
	{
		sl_cmd_recv_deal_process();
		usleep(1000);
	}
}

uint8_t get_ble_mac()
{
    uint8_t ble_mac[6];
    char mac_str[18]={0};
	if(sl_cmd_sys_read_ble_mac_ctl(1000,ble_mac)==ESP_OK)
	{
		//20250630 byysh,防止从模块异常返回全0的MAC
		uint8_t unknow_mac[6] = {0};
		if(memcmp(ble_mac,unknow_mac,6)==0)
			return 0;
	}
	else
	{
		return 0;
	}
    snprintf(mac_str, sizeof(mac_str), "%02X:%02X:%02X:%02X:%02X:%02X", ble_mac[0], ble_mac[1], ble_mac[2], ble_mac[3], ble_mac[4], ble_mac[5]);
    LOG(DLOG_ERR, "ble mac is %s",mac_str);
    w_file(mac_path, "w", mac_str);
	return 1;
}

int get_sl_ble_version()
{
    int ret;
	char version[64] = {0};
    uint8_t i;

	ret = sl_cmd_get_version(version);
    if(ret)
        return 0;
	LOG(DLOG_ERR, "ncp version is %s",version);
	//版本信息带编译日期，我们只要版本，遇到空格直接置0
	for(i=0 ; i<strlen(version) ; i++)
	{
		if(version[i]==' ')
		{
			version[i] = 0;
			break;
		}
	}
    w_file(version_path, "w", version);

	return 1;
}

void sl_ble_init()
{
    pthread_t tid_ble_deal;
	sl_ble_rst();
	sl_cmd_init();
	sl_uart_reg_cb(sl_uart_tx);
	sl_uart_init();
    if (pthread_create(&tid_ble_deal, NULL, (void *)sl_ble_deal, NULL) != 0) {
        perror("pthread_create sl_ble_uart_recv_deal failed");
        return;
    }
}

uint8_t sl_ble_fw_upgrade_from_file(const char *filepath)
{
    FILE *fp = fopen(filepath, "rb");
    if (!fp) {
        printf("fopen failed");
        return 0;
    }

    // 获取文件大小
    fseek(fp, 0, SEEK_END);
    long content_length = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (content_length <= 0) {
        printf("Invalid firmware file size\n");
        fclose(fp);
        return 0;
    }

    printf("Firmware size: %ld bytes\n", content_length);

    // 分配缓冲区
    uint8_t *recv_data = malloc(SL_CMD_MAX_DFU_DATA_LEN);
    if (!recv_data) {
        printf("malloc failed!\n");
        fclose(fp);
        return 0;
    }

    uint32_t recv_len = 0;
    while (recv_len < content_length) {
        size_t to_read = SL_CMD_MAX_DFU_DATA_LEN;
        if ((content_length - recv_len) < SL_CMD_MAX_DFU_DATA_LEN)
            to_read = content_length - recv_len;
    
        size_t len = fread(recv_data, 1, to_read, fp);
        if (len != to_read) {
            if (feof(fp)) {
                printf("Unexpected EOF, file too short\n");
            } else if (ferror(fp)) {
                perror("fread error");
            }
            free(recv_data);
            fclose(fp);
            return 0;
        }
    
        int ret = sl_cmd_sys_dfu((uint32_t)content_length, recv_len, recv_data, (uint32_t)len);
        if (ret) {
            printf("sl_cmd_sys_dfu failed, ret=%d\n", ret);
            free(recv_data);
            fclose(fp);
            return 0;
        }
        recv_len += len;
    }


    free(recv_data);
    fclose(fp);

    // 固件升级完成后复位
    sl_cmd_sys_reset_ctl(1000);
    printf("Firmware upgrade success\n");
    return 1;
}


int main(int argc, char *argv[])
{
    int ret = 0;
    int ret1 = 0;

    // 检查参数
    if (argc < 3) {
        printf("Usage: %s <0|1> <get_ble_info|upgrade>\n", argv[0]);
        return ret;
    }
    int module_id = atoi(argv[1]);  // 把 "0"/"1" 转成数字
    if (module_id == 0) {
        uart_path = UART_DEV_PATH0;
        mac_path = BLE_MAC_PATH0;
        version_path = BLE_VERSION_PATH0;
        gpio_no = "gpio483";
    } else if (module_id == 1) {
        uart_path = UART_DEV_PATH1;
        mac_path = BLE_MAC_PATH1;
        version_path = BLE_VERSION_PATH1;
        gpio_no = "gpio482";
    } else {
        printf("Invalid module id: %s (must be 0 or 1)\n", argv[1]);
        return ret;
    }

    const char *cmd = argv[2];

    // 初始化 BLE（传入串口设备）
    sl_ble_init();

    // 根据参数选择函数
    if (strcmp(cmd, "get_ble_info") == 0) {
        ret = get_sl_ble_version();
        ret1 = get_ble_mac();
        ret = ret && ret1;
    } else if (strcmp(cmd, "upgrade") == 0) {
        printf("ble_dfu\n");
        char fw_path[256] = {0};
        snprintf(fw_path, sizeof(fw_path), "%s/%s", HFS_PATH, BLE_FW_PATH);
        ret = sl_ble_fw_upgrade_from_file(fw_path);
    } else {
        printf("Invalid argument. Use: get_ble_info or upgrade\n");
        return ret;
    }
    return ret;
}



