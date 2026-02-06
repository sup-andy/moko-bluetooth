#ifdef __cplusplus
#if __cplusplus
    extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */
#include "product.h"
//#include "ralink_gpio.h"

void print_red(const char *format, ...) {
	va_list vlist;
    printf("\n\033[31m");
	va_start(vlist, format);
	vprintf(format, vlist);
	va_end(vlist);		
	printf("\033[0m\n");		
}

void print_red_line(const char *format, ...) {
	va_list vlist;
	printf("\n\033[31;4m");
	va_start(vlist, format);
	vprintf(format, vlist);
	va_end(vlist);		
	printf("\033[0m\n");		
}

void print_blue(const char *format, ...) {
	va_list vlist;
	printf("\n\033[34m");
	va_start(vlist, format);
	vprintf(format, vlist);
	va_end(vlist);		
	printf("\033[0m\n");
}

void print_sucess(void) {
        printf("\n\033[01;32m"
                        "########     ###     ######   ######\n"
                        "##     ##   ## ##   ##    ## ##    ##\n"
                        "##     ##  ##   ##  ##       ##\n"
                        "########  ##     ##  ######   ######\n"
                        "##        #########       ##       ##\n"
                        "##        ##     ## ##    ## ##    ##\n"
                        "##        ##     ##  ######   ######\n"
                "\033[0m\n");
}

void print_fail(void) {
        printf("\n\033[31;5m"
                        "#######    ###    ####  ##\n"               
                        "##        ## ##    ##   ##\n"               
                        "##       ##   ##   ##   ##\n"               
                        "######  ##     ##  ##   ##\n"               
                        "##      #########  ##   ##\n"               
                        "##      ##     ##  ##   ##\n"               
                        "##      ##     ## ####  ########\n" 
              "\033[0m\n");
}


bool wifi_test(void)
{
	int ret = false;
	char mac[MAC_HEX_LEN] = {0};
	if(0 == get_mac_addr("ra0", mac))
		ret = true;
	return ret;
}

bool eth_test(void)
{
/*
	int ret = false;
	char ipaddr[MAX_IP_LEN] = {0};
	if(0 == get_ip_addr("eth0.1", ipaddr))
		ret = true;
*/
	return true;
}

bool sim_test(void)
{
    int sys_ret = system("lsusb | grep -q \"2c7c:0901\"");
    if (sys_ret != 0) {
        return true;
    }
	int ret = false;
    system("/usr/sbin/getlteinfo");
    system("echo -e \"AT+QRFTESTMODE=1\\r\\n\" > /dev/ttyUSB0");
    system("echo -e \"AT+QRFTEST=\\\"LTE BAND5\\\",20407,\\\"on\\\",0,2,0\\r\\n\" > /dev/ttyUSB0");
	if(access(LTE_IMEI_PATH, F_OK) == 0)
		ret = true;
	return ret;
}

int wifi_apcli0_rssi_test(void)
{
    FILE *fp;
    char buffer[128];
    int ret = false;

    // 要执行的命令
    const char *cmd = "iwinfo apcli0 info | grep 'Signal' | awk '{print $2}'";
    // 通过 popen 执行命令并读取结果
    fp = popen(cmd, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return false;
    }

    // 读取命令输出内容（一般只有一行）
    if(fgets(buffer, sizeof(buffer), fp) != NULL) {
        if(NULL != strstr(buffer, "unknown"))
        {
            if(access("/tmp/has_5g", F_OK) == 0)
                print_red("Failed to get wifi 5g signal strength\n");
            else
                print_red("Failed to get wifi 2.4g signal strength\n");
        }
        else
        {
            print_blue("#############WIFI Signal RESULT#################\n");
            if(access("/tmp/has_5g", F_OK) == 0)
                printf("wifi 5g Signal strength: %s", buffer);
            else
                printf("wifi 2.4g Signal strength: %s", buffer);
            print_blue("#############WIFI Signal RESULT#################\n");
            ret = true;
        }
    } 
    else
    {
        if(access("/tmp/has_5g", F_OK) == 0)
            print_red("Failed to get wifi 5g signal strength\n");
        else
            print_red("Failed to get wifi 2.4g signal strength\n");
    }

    // 关闭 pipe
    pclose(fp);
    return ret;
}

int wifi_ra0_rssi_test(void)
{
    FILE *fp;
    char buffer[128];
    int ret = false;
    if(access("/tmp/has_5g", F_OK) != 0)
        return true;
    
    // 要执行的命令
    const char *cmd = "iwinfo ra0 info | grep 'Signal' | awk '{print $2}'";
    // 通过 popen 执行命令并读取结果
    fp = popen(cmd, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return false;
    }

    // 读取命令输出内容（一般只有一行）
    if(fgets(buffer, sizeof(buffer), fp) != NULL) {
        if(NULL != strstr(buffer, "unknown"))
        {
            print_red("Failed to get 2.4g wifi signal strength\n");
        }
        else
        {
            print_blue("#############WIFI Signal RESULT#################\n");
            printf("2.4g wifi Signal strength: %s", buffer);
            print_blue("#############WIFI Signal RESULT#################\n");
            ret = true;
        }
    } 
    else
    {
        printf("Failed to get 2.4g wifi signal strength\n");
    }

    // 关闭 pipe
    pclose(fp);
    return ret;
}


bool tf_test(void)
{
	DIR *dp = NULL;
	struct stat st = {0};
	const char *dir = "/mnt/";
	char path[BUF_128] = {0};
	struct dirent *dirp = NULL;
    bool ret = false;

	if (NULL == (dp = opendir(dir)))
	{
		printf("open dir %s failed!", dir);
		goto out;
	}
	
	while((dirp = readdir(dp)) != NULL)
    {
        if(dirp->d_name[0] == '.')
            continue;   
        if(strncmp(dirp->d_name, "mmc", 3))
            continue;
		sprintf(path, "%s%s", dir, dirp->d_name);
		if(stat(path, &st))
			continue;
		if(S_ISDIR(st.st_mode))
		{
	        DIR *subdp = NULL;
		    struct dirent *subdirp = NULL;
			if(NULL == (subdp = opendir(path)))
                continue;
            while((subdirp = readdir(subdp)) != NULL)
            {
                if(subdirp->d_name[0] == '.')
                    continue;
				if(!strcasecmp(subdirp->d_name, USB_TFILE))
				{
					ret = true;
				    break;
				}
            }
			closedir(subdp);
		}
    }
    closedir(dp);
out: 
    return ret;
}	

bool btn_test(void)
{
	int ret = false;
	if(access("/tmp/.button", F_OK) == 0)
		ret = true;
	return ret;
}


bool led_test(void)
{
	while(true)
	{
		//memset(value, 0, sizeof(value));
		if(access(BTN_TFILE,R_OK) == 0)
		{
			safe_system("echo -en '\\xFF\\x00\\x00\\xFF\\x00\\x00\\xFF\\x00\\x00' > /dev/ws2812", 1);
            sleep(1);
            safe_system("echo -en '\\x00\\x00\\x00\\x00\\x00\\x00\\x00\\x00\\x00' > /dev/ws2812", 1);
            sleep(1);
            safe_system("echo -en '\\x00\\xFF\\x00\\x00\\xFF\\x00\\x00\\xFF\\x00' > /dev/ws2812", 1);
            sleep(1);
            safe_system("echo -en '\\x00\\x00\\x00\\x00\\x00\\x00\\x00\\x00\\x00' > /dev/ws2812", 1);
            sleep(1);
            safe_system("echo -en '\\x00\\x00\\xFF\\x00\\x00\\xFF\\x00\\x00\\xFF' > /dev/ws2812", 1);
            sleep(1);
            safe_system("echo -en '\\x00\\x00\\x00\\x00\\x00\\x00\\x00\\x00\\x00' > /dev/ws2812", 1);
            sleep(1);
			remove(BTN_TFILE);
            return true;
		}
        sleep(1);
	}
	return true;
}

void stop_services(void)
{
    system("/etc/init.d/mwan3 stop 2>/dev/null");
	system("/etc/init.d/bleserve stop 2>/dev/null");
    system("/etc/init.d/ble2 stop 2>/dev/null");
    system("/etc/init.d/quectel-CM stop 2>/dev/null");
    system("killall -9 setled_wifi.sh 2>/dev/null");
    system("killall -9 setled_lte.sh 2>/dev/null");
    system("killall -9 setled_ble.sh 2>/dev/null");
    unlink("/tmp/.button");
    
    system("echo 1 > /sys/class/leds/wifi/brightness");
    system("echo 1 > /sys/class/leds/lte/brightness");
    system("echo 1 > /sys/class/leds/ble/brightness");
    
}
int main(int argc, char *argv[])
{
    int i;
	int iRet = ALL_OK;
	char resbuf[256] = "";
    print_blue("....Product Version V1.0.1_20251223....\n");
	
	stop_services();
	if(!wifi_test())
		iRet |= WIFI_ERR;	
	if(!eth_test())
		iRet |= ETH_ERR;
	if(!sim_test())
		iRet |= SIM_ERR;
    if(!wifi_ra0_rssi_test())
		iRet |= WIFI_24G_RSSI_ERR;
    if(!wifi_apcli0_rssi_test())
		iRet |= WIFI_5G_RSSI_ERR;
	if(!tf_test())
		iRet |= TF_ERR;

	if(iRet == ALL_OK) {
	    print_sucess();
		strcat(resbuf, "Pass");
	} else {
		print_fail();
		strcat(resbuf, "Fail");
		if(iRet & WIFI_ERR)
	    {
	    	print_red("################WIFI FAILED################\n");	
			strcat(resbuf, " WIFI");
		}
		if(iRet & ETH_ERR)
	    {
	    	print_red("################ETH FAILED################\n");
			strcat(resbuf, " ETH");
		}
		if(iRet & SIM_ERR)
		{
			print_red("################SIM FAILED################\n");
			strcat(resbuf, " SIM");
		}
		if(iRet & TF_ERR)
		{
			print_red("################TF FAILED################\n");
			strcat(resbuf, " TF CARD");
		}
        if(iRet & WIFI_24G_RSSI_ERR)
		{
			print_red("################WIFI RSSI TEST FAILED################\n");
			strcat(resbuf, "2.4G WIFI_RSSI ");
		}
        if(iRet & WIFI_5G_RSSI_ERR)
		{
			print_red("################WIFI RSSI TEST FAILED################\n");
			strcat(resbuf, "5G WIFI_RSSI ");
		}
        if(iRet & BTN_ERR)
		{
			print_red("################BTN TEST FAILED################\n");
			strcat(resbuf, "BTN");
		}
	}
	printf("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	printf("%s\n", resbuf);
	printf("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	print_blue("#############请继续测试按键#############\n");
    if(iRet == ALL_OK) {
        for(i = 0; i <= 10; i++)
        {
    	    if(btn_test())
            {   
    		    print_blue("################BTN TEST PASSED################\n");
                return iRet;
            }
            usleep(500*1000);
        }
    }
    print_red("################BTN TEST FAILED################\n");
	return iRet;
}
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */
