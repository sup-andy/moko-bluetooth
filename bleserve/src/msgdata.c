#include "msgdata.h"
#include "bleserve.h"
#include <sys/vfs.h>
#include <sys/mount.h>
#include "ble_data_report_deal.h"
#include "common.h"
#include <stdatomic.h>




extern report_data_t report_data;
extern bleserve_t syscfg;
extern scan_beacon_list_t  scan_root;
extern atomic_int g_power_lost;


#define MAX_UDPBUF_SIZE   1400

#define F_CACHE_BEACON	"cachebeacon"
#define F_PRE_CACHE_BEACON	"cachebeacon-"


#define F_MAX_SIZE	      	1024 * 1024  //K
#define F_MIN_USBFREESIZE 	64 * 1024  //K


#define F_MAX_USBCACHECNT 	1024

uint32_t seqNum = 0;

static uint32_t count;
uint32_t sum = 0;

void get_json_data(void)
{
    scan_beacon_t *current = NULL;

    while (scan_root.head) {
        if (report_data.item_num >= syscfg.serv.maxjson) {
            // 达到最大 JSON 条目数，直接格式化并返回
            scan_data_json_format();
            return;
        }

        current = scan_root.head;

        // 加入 JSON
        scan_data_json_add(current);

        // 从链表中删除节点
        scan_root.head = current->next;
        if (scan_root.tail == current) {
            scan_root.tail = NULL;
        }
        scan_root.count--;

        safe_free(current);
    }

    // 最后格式化 JSON
    scan_data_json_format();
}


void get_hex_data(int usbflush)
{
    st_serv *serv = &syscfg.serv;
    int8_t tzhour = 0;
    uint8_t tzmin = 0;
    int idx = 0, bodylen_idx = 0;
    int datalen = 0, datalen_idx = 0;
    int datanum = 0;
    int headlen = sizeof(uint16_t) + sizeof(uint32_t);
    int bodyheadlen = 3 * (sizeof(uint16_t) + sizeof(uint16_t)) + MAC_HEX_LEN + 2 * sizeof(uint32_t);
    int taillen = sizeof(uint8_t);
    int maxdatalen = (serv->mode == SE_UDP) ? serv->maxhex : MAX_HEXBUF_SIZE;
    struct timeval tv = {0};
    struct timezone tz = {0};
    char adv_name[MAX_ADV_NAME_LEN + 1];

    memset(report_data.data, 0, sizeof(report_data.data));
    serv->postbuff = report_data.data;
    memset(serv->postbuff, 0, MAX_HEXBUF_SIZE);

    // ****************************************************//
    // pad protocol head
    // ****************************************************//
    *(uint16_t *)(serv->postbuff + idx) = htons(0xAAAA);
    idx += sizeof(uint16_t);

    // ****************************************************//
    // pad protocol body length
    // ****************************************************//
    bodylen_idx = idx;
    *(uint32_t *)(serv->postbuff + idx) = 0;
    idx += sizeof(uint32_t);

    // ****************************************************//
    // pad protocol body: gateway mac
    // ****************************************************//
    *(uint16_t *)(serv->postbuff + idx) = htons(TYPE_GATEWAY_MAC);
    idx += sizeof(uint16_t);
    *(uint16_t *)(serv->postbuff + idx) = htons(MAC_HEX_LEN);
    idx += sizeof(uint16_t);
    memcpy(serv->postbuff + idx, serv->macaddr, MAC_HEX_LEN);
    idx += MAC_HEX_LEN;

    // ****************************************************//
    // gateway time
    // ****************************************************//
    *(uint16_t *)(serv->postbuff + idx) = htons(TYPE_GATEWAY_TIME);
    idx += sizeof(uint16_t);
    *(uint16_t *)(serv->postbuff + idx) = htons(sizeof(uint32_t) + sizeof(uint32_t));
    idx += sizeof(uint16_t);
    m_gettimeofday(&tv, &tz);
    *(uint32_t *)(serv->postbuff + idx) = htonl(tv.tv_sec);
    idx += sizeof(uint32_t);
    *(uint16_t *)(serv->postbuff + idx) = htons((int)(tv.tv_usec / 1000));
    idx += sizeof(uint16_t);
    get_timezone_hour_min(tz.tz_minuteswest, &tzhour, &tzmin);
    *(int8_t *)(serv->postbuff + idx) = tzhour;
    idx += sizeof(int8_t);
    *(uint8_t *)(serv->postbuff + idx) = tzmin;
    idx += sizeof(uint8_t);

    // ****************************************************//
    // gateway data type
    // ****************************************************//
    *(uint16_t *)(serv->postbuff + idx) = htons(usbflush ? TYPE_GATEWAY_USB_DATA : TYPE_GATEWAY_DATA);
    idx += sizeof(uint16_t);
    datalen_idx = idx;
    *(uint16_t *)(serv->postbuff + idx) = 0;
    idx += sizeof(uint16_t);

    // ****************************************************//
    // process scan_beacon list
    // ****************************************************//
    scan_beacon_t *current = NULL;

    while (scan_root.head) {
        int mac_namelen = 0;
        int mac_datalen = 0;

        if (get_memint(serv->disser))
            break;

        current = scan_root.head;

        if (serv->rpt.timestamp)
            mac_datalen += (sizeof(uint8_t) + sizeof(uint8_t) + (sizeof(uint32_t) + sizeof(uint32_t)));
        mac_datalen += (sizeof(uint8_t) + sizeof(uint8_t) + MAC_HEX_LEN); // blemac
        mac_datalen += (sizeof(uint8_t) + sizeof(uint8_t) + sizeof(uint8_t)); // rssi
        if (serv->rpt.type)
            mac_datalen += (sizeof(uint8_t) + sizeof(uint8_t) + sizeof(uint16_t));
        mac_datalen += (sizeof(uint8_t) + sizeof(uint8_t) + sizeof(uint16_t)); // scan count
        if (serv->rpt.data) {
            memset(adv_name, 0, sizeof(adv_name));
            prase_adv_name(adv_name, current->raw_data, current->raw_len);
            mac_datalen += (sizeof(uint8_t) + sizeof(uint8_t) + (mac_namelen = strlen(adv_name)));
        }
        if (serv->rpt.data)
            mac_datalen += (sizeof(uint8_t) + sizeof(uint8_t) + current->raw_len);
        if (serv->rpt.connectable)
            mac_datalen += (sizeof(uint8_t) + sizeof(uint8_t) + sizeof(uint8_t));

        if ((headlen + bodyheadlen + datalen + mac_datalen + taillen) > maxdatalen)
            break;

        datalen += mac_datalen;

        // -------- pack BLE data ----------
        if (serv->rpt.timestamp) {
            *(uint8_t *)(serv->postbuff + idx) = TYPE_BLE_TIMESTAMP;
            idx += sizeof(uint8_t);
            *(uint8_t *)(serv->postbuff + idx) = sizeof(uint64_t);
            idx += sizeof(uint8_t);
            *(uint64_t *)(serv->postbuff + idx) = htonl(current->timestamp);
            idx += sizeof(uint64_t);
        }
        *(uint8_t *)(serv->postbuff + idx) = TYPE_BLE_BLEMAC;
        idx += sizeof(uint8_t);
        *(uint8_t *)(serv->postbuff + idx) = MAC_HEX_LEN;
        idx += sizeof(uint8_t);
        memcpy(serv->postbuff + idx, current->mac, MAC_HEX_LEN);
        idx += MAC_HEX_LEN;

        *(uint8_t *)(serv->postbuff + idx) = TYPE_BLE_RSSI;
        idx += sizeof(uint8_t);
        *(uint8_t *)(serv->postbuff + idx) = sizeof(int8_t);
        idx += sizeof(uint8_t);
        *(int8_t *)(serv->postbuff + idx) = current->rssi;
        idx += sizeof(int8_t);

        if (serv->rpt.type) {
            *(uint8_t *)(serv->postbuff + idx) = TYPE_BLE_TYPE;
            idx += sizeof(uint8_t);
            *(uint8_t *)(serv->postbuff + idx) = sizeof(uint16_t);
            idx += sizeof(uint8_t);
            *(uint16_t *)(serv->postbuff + idx) = htons(current->type);
            idx += sizeof(uint16_t);
        }

        *(uint8_t *)(serv->postbuff + idx) = TYPE_BLE_SCAN_COUNT;
        idx += sizeof(uint8_t);
        *(uint8_t *)(serv->postbuff + idx) = sizeof(uint16_t);
        idx += sizeof(uint8_t);
        *(uint16_t *)(serv->postbuff + idx) = htons(current->scan_count);
        idx += sizeof(uint16_t);

        if (serv->rpt.data) {
            *(uint8_t *)(serv->postbuff + idx) = TYPE_BLE_BLENAME;
            idx += sizeof(uint8_t);
            *(uint8_t *)(serv->postbuff + idx) = mac_namelen;
            idx += sizeof(uint8_t);
            memcpy(serv->postbuff + idx, adv_name, mac_namelen);
            idx += mac_namelen;

            *(uint8_t *)(serv->postbuff + idx) = TYPE_BLE_BLEDATA;
            idx += sizeof(uint8_t);
            *(uint8_t *)(serv->postbuff + idx) = current->raw_len;
            idx += sizeof(uint8_t);
            memcpy(serv->postbuff + idx, current->raw_data, current->raw_len);
            idx += current->raw_len;
        }

        if (serv->rpt.connectable) {
            *(uint8_t *)(serv->postbuff + idx) = TYPE_BLE_CONNECTABLE;
            idx += sizeof(uint8_t);
            *(uint8_t *)(serv->postbuff + idx) = sizeof(int8_t);
            idx += sizeof(uint8_t);
            *(uint8_t *)(serv->postbuff + idx) = current->connectable;
            idx += sizeof(uint8_t);
        }

        datanum++;

        // 删除节点并维护链表
        scan_root.head = current->next;
        if (scan_root.tail == current) {
            scan_root.tail = NULL;
        }
        scan_root.count--;
        safe_free(current);
    }

    // ****************************************************//
    // pad protocol tail
    // ****************************************************//
    *(uint8_t *)(serv->postbuff + idx) = 0x55;
    idx += sizeof(uint8_t);

    // adjust gateway data length
    *(uint16_t *)(serv->postbuff + datalen_idx) = ntohs(datalen);
    // adjust protocol body length
    *(uint32_t *)(serv->postbuff + bodylen_idx) = ntohl(idx - headlen - taillen);

    serv->postlen = idx;
}


int send_data_server(st_serv *serv, bool force)
{
	int disser = 0;
	
	if(!force && !serv->enabled)
		return;
	//gpio_set_led(ACTION_LED, ACTION_LED_BLINK, KEEPPRE_BLINK, KEEPPRE_BLINK, SHORT_BLINK);
	disser = serv->send(serv);
	//gpio_set_led(ACTION_LED, ACTION_LED_BLINK, KEEPPRE_BLINK, KEEPPRE_BLINK, STOP_BLINK);
	disser |= get_memint(serv->disnet);
	set_memint(serv->disser, disser);
    serv->lastpost = get_system_uptime_ms();

	return disser;
}

int write_data_tousb(st_serv *serv, char *cachefile, uint32_t usb_safe_free)
{
	int ret = -1;
	int i;
	int count = 0;
    FILE *fp = NULL;
	struct stat st = {0};
	char str_date[BUF_64] = {0};
	char bak_cachefile[BUF_256]  = {0};	
	char fhead[BUF_64] = {0};
	uint32_t file_safe_free = 0;
	uint32_t write_size = 0;
	static int limitc = 0;
	static int limitf = 0;
	if(usb_safe_free < F_MIN_USBFREESIZE)
	{
		CNTLIMIT_LOG(&limitf, 100, DLOG_NOTICE, "USB has no avail mem!!\n");
		goto exit;
	}
	usb_safe_free -= F_MIN_USBFREESIZE;
	if(NULL == (fp = fopen(cachefile, "ab+")))
	{
		CNTLIMIT_LOG(&limitc, 100, DLOG_ERR, "fopen file %s error, %s!!\n", cachefile, strerror(errno));
		goto exit;
	}
	if(stat(cachefile,&st))
		goto exit;
	
	if(st.st_size == 0)
	{
		*(uint32_t *)(fhead) = sizeof(uint32_t);
		if(1 != fwrite(fhead, sizeof(uint32_t), 1, fp))
		{
			LOG(DLOG_ERR, "fwrite error, %s!!\n", strerror(errno));
			goto exit;
		}
		if(fflush(fp))
		{
			LOG(DLOG_ERR, "fflush error, %s!!\n", strerror(errno));
			goto exit;
		}
	}
	if(st.st_size/1024 < F_MAX_SIZE)
		file_safe_free = F_MAX_SIZE - st.st_size/1024;

	file_safe_free = usb_safe_free > file_safe_free ? file_safe_free : usb_safe_free;
	
	LOG(DLOG_INFO, "disserver and detected USB, store beacon data to file(%s avail %uK)", F_CACHE_BEACON, file_safe_free);
	
again:


	while( scan_root.head != NULL)
	{	
        if(serv->rptfmt) 
            get_json_data();
        else
            get_hex_data(true);

		if(serv->postlen > (1024*512)){
			LOG(DLOG_ERR, "error post data len=%d!!\n", serv->postlen);
            /*
            if(serv->rptfmt)
                safe_free(serv->postbuff);
            */

			continue;
		}
		*(uint32_t *)(fhead) = serv->postlen;
		write_size += ((sizeof(uint32_t) + serv->postlen) / 1024);
		if(1 != fwrite(fhead, sizeof(uint32_t), 1, fp))
		{
			LOG(DLOG_ERR, "fwrite error, %s!!\n", strerror(errno));
			goto exit;
		}
		if(1 != fwrite(serv->postbuff, serv->postlen, 1, fp))
		{
			LOG(DLOG_ERR, "fwrite error, %s!!\n", strerror(errno));
			goto exit;	
		}
		if(fflush(fp))
		{
			LOG(DLOG_ERR, "fflush error, %s!!\n", strerror(errno));
			goto exit;
		}
		if(write_size >= file_safe_free)
		{
			LOG(DLOG_NOTICE, "%s exceed file available size %uK, so overwrite data!!\n", F_CACHE_BEACON, file_safe_free);
			safe_fclose(fp);
			get_date_time(str_date, sizeof(str_date));
			for(i = 0; str_date[i]; i++)
			{
				if(str_date[i] == ' ' || str_date[i] == ':')
					str_date[i] = '-';
			}
			sprintf(bak_cachefile, "%s-%s", cachefile, str_date);
			rename(cachefile,bak_cachefile);
			goto exit;
		}
		//if(serv->rptfmt)
			//safe_free(serv->postbuff);
		count++;
	}


	ret = 0;
	LOG(DLOG_ERR, "store data count=%d times", count);
exit:
	//if(serv->rptfmt)
	//	safe_free(serv->postbuff);
	safe_fclose(fp);
	return ret;
}

int read_data_fromusb_and_send(st_serv *serv, char *cachefile)
{
	//send usb data
    int ret = -1;
	int disser = 0;
	int idx = 0;
	int count = 0;
	uint32_t data_len;
	uint32_t seek_len;
    FILE *fp = NULL;
	char fhead[BUF_64] = {0};
	int body_len = MAX_HEXBUF_SIZE;
	char *body = NULL;
	
	if (access(cachefile, 0))
		return 0;
	
    if(NULL == (fp = fopen(cachefile, "rb+")))
	{
		LOG(DLOG_ERR, "fopen file %s errno, so exit!!\n", cachefile);
		goto exit;
	}
	
	if(1 != fread(fhead, sizeof(uint32_t), 1 , fp))
	{	
		LOG(DLOG_ERR, "fread error, %s!!\n", strerror(errno));
		goto exit;
	}
	seek_len = *(uint32_t *)(fhead);
	if(fseek(fp, seek_len, SEEK_SET))
	{
		LOG(DLOG_ERR, "bad fseek, errno=%d reason:%s, and exit!!\n", errno, strerror(errno));
		goto exit;
	}
	if(NULL == (body = mallocz(body_len)))
	{
		LOG(DLOG_ERR, "mallocz error and exit!!\n");
		Err_Goto(ret, 0, exit);
	}

	LOG(DLOG_INFO, "connected server and detected usb, so read beacon data from usb(%s) and send to server",cachefile);
	
	while (!feof(fp))
	{
	    if(1 != fread(fhead, sizeof(uint32_t), 1 , fp))
			break;

		data_len = *(uint32_t *)(fhead);
		if(data_len > body_len)
		{
			body_len = data_len;
			body = realloc(body, body_len);
			if(NULL == body)
			{
				LOG(DLOG_ERR, "realloc (%d bytes) error and rename %s!!\n", body_len, cachefile);
				goto exit;
			}		
		}
		memset(body, 0, body_len);
		if(1 != fread(body, data_len, 1 , fp))
		{	
			LOG(DLOG_ERR, "fread error, %s!!\n", strerror(errno));
			goto exit;
		}
		serv->postbuff = body;
		serv->postlen = data_len;
		disser = send_data_server(serv,false);
		if(disser || (get_memratio() > 80))
		{
			seek_len = ftell(fp);
			if(fseek(fp, 0, SEEK_SET))
			{
				LOG(DLOG_ERR, "bad fseek, errno=%d reason:%s, and exit!!\n", errno, strerror(errno));
				goto exit;
			}
			*(uint32_t *)(fhead) = seek_len;
			if(1 != fwrite(fhead, sizeof(uint32_t), 1, fp))
			{
				LOG(DLOG_ERR, "fwrite error, %s!!\n", strerror(errno));
				goto exit;
			}
			if(fflush(fp))
			{
				LOG(DLOG_ERR, "fflush error, %s!!\n", strerror(errno));
				goto exit;
			}
			sync();
			w_file("/proc/sys/vm/drop_caches", "a+", "1");
			Err_Goto(ret, 1, exit);
		}
		count++;
	}
	LOG(DLOG_ERR, "read data item count=%d .\n", count);

	if(unlink(cachefile))
	{
	    //int err = errno;
		//LOG(DLOG_ERR, "unlink %s error, %s!!\n", cachefile, strerror(err));
		goto exit;
	}
    ret = 0;
exit:	
	safe_free(body);
	safe_fclose(fp);
	if(ret < 0) {
		int i = 0;
		char *p = NULL, *q = NULL;
		char *new_cachefile = NULL;
		//char str_date[BUF_64] = {0};
		char err_cachefile[BUF_256] = {0};
		asprintf(&new_cachefile, "%s", cachefile);
		p = new_cachefile;
		if(NULL != (q = strrchr(p, '/'))) {	
			*q++ = '\0';
			if(0 == safe_strcmp(q, F_CACHE_BEACON)){
				snprintf(err_cachefile, sizeof(err_cachefile), "%s/err_%s", p, F_CACHE_BEACON);
			} else {
				snprintf(err_cachefile, sizeof(err_cachefile), "%s/err_%s", p, q);
			}
		}
		safe_free(new_cachefile);
		rename(cachefile,err_cachefile);
		LOG(DLOG_ERR, "usb error file, %s!!\n", err_cachefile);
	}
    return ret;
}

static bool detect_tfcard_inserted(char *usbpath, int32_t *usb_safe_free)
{
	DIR *dp = NULL;
	struct stat st = {0};
	struct statfs stfs = {0};
	const char *dir = "/mnt/";
	struct dirent *dirp = NULL;
    bool ret = false;

	if (NULL == (dp = opendir(dir)))
		goto exit;

	while((dirp = readdir(dp)) != NULL)
    {
        if(dirp->d_name[0] == '.')
            continue;   
        if(strncmp(dirp->d_name, "mmcblk", 6))
            continue;
		sprintf(usbpath, "%s%s/", dir, dirp->d_name);
		if(stat(usbpath, &st))
			continue;
		if(st.st_size == 0)
			continue;
		if(statfs(usbpath, &stfs))
			continue;
		*usb_safe_free = stfs.f_bsize > 1024 ? (stfs.f_bsize/1024 * stfs.f_bavail) : (stfs.f_bavail/1024 * stfs.f_bsize);
		Err_Goto(ret, true, out);
    }
out:
    closedir(dp);
exit: 
    return ret;
}	

static bool detect_usb_cachebeacon(char *usbpath, char **usbcache, int size)
{
	int idx = 0;
	DIR *dp = NULL;
	struct stat st = {0};
	struct statfs stfs = {0};
	struct dirent *dirp = NULL;
	bool detect_cachebeacon = false;
    bool ret = false;

	assert(usbpath);
	assert(usbcache);
	if(stat(usbpath, &st))
		goto exit;	
	if(st.st_size == 0)
		goto exit;	
	if(statfs(usbpath, &stfs))
		goto exit;		
	if (NULL == (dp = opendir(usbpath)))
		goto exit;

	while((dirp = readdir(dp)) != NULL)
    {
        if(dirp->d_name[0] == '.')
            continue;
		if(!detect_cachebeacon && (0 == strcmp(dirp->d_name, F_CACHE_BEACON)) && (idx < size))
		{
			size--;
			detect_cachebeacon = true;
		}
		if((0 == strncmp(dirp->d_name, F_PRE_CACHE_BEACON, strlen(F_PRE_CACHE_BEACON))) && (idx < size))
			asprintf(&usbcache[idx++], "%s%s", usbpath, dirp->d_name);
    }
	if(detect_cachebeacon)
		asprintf(&usbcache[idx++], "%s%s", usbpath, F_CACHE_BEACON);
	ret = true;
out:
    closedir(dp);
exit: 
    return ret;
}	




int send_serv_data(bleserve_t *bt)
{
    uint32_t usb_safe_free = 0;
	st_serv *serv = &bt->serv;
	st_lwbt *lwbt = &bt->lwbt;	
	bool detect_usb = false;
	char usbpath[BUF_256] = {0};
    int disser = 0;

    if(serv->usbstore && (serv->postintv > 0))
        detect_usb = detect_tfcard_inserted(usbpath, &usb_safe_free);

    while(scan_root.head != NULL)
    {
        if (atomic_load(&g_power_lost))
            return 0;
        if(serv->rptfmt) 
            get_json_data();
        else
            get_hex_data(false);
        disser = send_data_server(serv, false);
        /*
        if(serv->rptfmt)
            safe_free(serv->postbuff);
        */
        if(disser)
        {
            if(!detect_usb)
                scan_beacon_free_all(&scan_root);
            break;
        }
    }

	
	if(disser) {
		if(detect_usb) {
			char usbcache[BUF_256] = {0};
			sprintf(usbcache,"%s%s",usbpath,F_CACHE_BEACON);
			write_data_tousb(serv, usbcache, usb_safe_free);
		}
	} else {
		if(detect_usb && serv->enabled) {
			int idx = 0;
			char *usbcacheary[F_MAX_USBCACHECNT] = {NULL};
			detect_usb = detect_usb_cachebeacon(usbpath, usbcacheary, array_size(usbcacheary));
			for(idx = 0; detect_usb && usbcacheary[idx] && (idx < F_MAX_USBCACHECNT);idx++)
			{
				if(get_memint(serv->disser))
					break;
				if(read_data_fromusb_and_send(serv, usbcacheary[idx]) > 0)
					break;
			}
			for(idx = 0; usbcacheary[idx] && (idx < F_MAX_USBCACHECNT);idx++)
				safe_free(usbcacheary[idx]);
		} else {
		
		}
	}
}

int send_heartbeat(st_serv *serv)
{
	int disser = 0;
	serv->lastonline = get_system_uptime();
    sys_net_type_t nettype;
    int rssi = 10;
    rssi = iw_get_signal("apcli0");

    nettype = get_current_net_type();

    json_report_net_status(nettype, rssi);
	
	return 0;
}



