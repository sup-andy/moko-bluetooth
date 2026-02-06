#include "dbg.h"
#include "dual_ble_process.h"
#include "ble_conn_common.h"
#include "bleserve.h"

extern bleserve_t syscfg;

#define MAX_BEACON_COUNT 800

uint16_t beacon_count = 0;   // 当前节点数量

#define HASH_SIZE 1024   // 桶数量，大于800，避免冲突

#define MAX_RAW_LEN 251


// 哈希表桶
static scan_beacon_t *h_table[HASH_SIZE] = {0};
// 全局互斥锁
static pthread_mutex_t hash_lock = PTHREAD_MUTEX_INITIALIZER;

static inline unsigned int mac_hash(uint8_t mac[BLE_MAC_LEN]) {
    uint32_t h = 0;
    for (int i = 0; i < BLE_MAC_LEN; i++) {
        h = (h * 31) ^ mac[i]; // 简单乘素数哈希
    }
    return h % HASH_SIZE;
}

scan_beacon_t *hash_find_or_insert(struct scan_data_get *scan_data) {

    //需求要求不管过滤上报服务器都可以发起指定设备连接，所以gw_around_ble_dev_add放在这里执行
    //这里限定只有广播包才判断，因为回应包里面的connectable=0
    if(scan_data->adv_len)
    {
        struct gw_around_ble_list_t ble_dev = {0};
        //memset(&ble_dev,0,sizeof(struct gw_around_ble_list_t));
        ble_dev.connectable = scan_data->connectable;
        ble_dev.timer = get_sys_time_ms();
        memcpy(ble_dev.conn_data.mac,scan_data->mac,6);
        ble_dev.conn_data.addr_type = scan_data->addr_type;
        gw_around_ble_dev_add(&ble_dev);
    }

    pthread_mutex_lock(&hash_lock);

    unsigned int idx = mac_hash(scan_data->mac);
    scan_beacon_t *cur = h_table[idx];

    // 查找是否存在
    while (cur) {
        if (memcmp(cur->mac, scan_data->mac, BLE_MAC_LEN) == 0) {
            pthread_mutex_unlock(&hash_lock);
            return cur; // 已存在，直接返回
        }
        cur = cur->next;
    }
    // 容量检查
    if (beacon_count >= MAX_BEACON_COUNT) {
        pthread_mutex_unlock(&hash_lock);
        return NULL; // 超过上限，丢弃
    }

    // 不存在，新建节点
    scan_beacon_t *node = calloc(1, sizeof(scan_beacon_t));
    if (!node) {
        pthread_mutex_unlock(&hash_lock);
        return NULL;
    }

    node->connectable = scan_data->connectable;
    node->timer       = scan_data->timer;
    node->timestamp   = get_timestamp_to_ms();
    node->rssi        = scan_data->rssi;
    memcpy(node->mac, scan_data->mac, BLE_MAC_LEN);
    node->raw_len     = scan_data->raw_len;
    node->adv_len     = scan_data->adv_len;

    if (scan_data->raw_data && scan_data->raw_len > 0) {
        node->raw_data = malloc(scan_data->raw_len);
        if (node->raw_data) {
            memcpy(node->raw_data, scan_data->raw_data, scan_data->raw_len);
        }
    }

    // 插入哈希表头
    node->next = h_table[idx];
    h_table[idx] = node;
    beacon_count++;  // 增加计数

    pthread_mutex_unlock(&hash_lock);
    return node;
}


void hash_traverse_and_clear() {
    pthread_mutex_lock(&hash_lock);
    for (int i = 0; i < HASH_SIZE; i++) {
        scan_beacon_t **pp = &h_table[i];  // 指向桶头指针
        scan_beacon_t *cur;

        while ((cur = *pp) != NULL) {
            if (library_timepassed_ms(cur->timer, SCAN_RSP_TIMEOUT_MS * 2)) {
                // 超时 → 删除节点
                *pp = cur->next;  // 从链表里摘掉
                scan_combine_data_deal(cur);
                beacon_count--;
                free(cur->raw_data);
                free(cur);
            } else {
                // 未超时 → 跳到下一个
                pp = &cur->next;
            }
        }
    }

    pthread_mutex_unlock(&hash_lock);
}

void hnd_ble2_msg(void)
{
    prctl(PR_SET_NAME, "hnd_ble2_msg");
    int sockfd;
    struct sockaddr_un server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    uint8_t buffer[BUF_512];
    int data_count = 0;


    // 创建 UNIX 域 UDP socket
    sockfd = socket(AF_UNIX, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        LOG(DLOG_ERR, "hnd_ble2_msg create socket failed");
        exit(1);
    }
    unlink(BLE2_SOCKET_PATH);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strncpy(server_addr.sun_path, BLE2_SOCKET_PATH, sizeof(server_addr.sun_path) - 1);


    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        LOG(DLOG_ERR, "hnd_ble2_msg bind failed");
        close(sockfd);
        exit(1);
    }
    while (1) {
        ssize_t n = recvfrom(sockfd, buffer, sizeof(buffer), 0,
                             (struct sockaddr *)&client_addr, &addr_len);
        if (n <= 0) {
            continue;
        }
        
        scan_data_get_t data;
        memset(&data, 0, sizeof(data));
        memcpy(&data, buffer,
               sizeof(scan_data_get_t) - sizeof(uint8_t *) - sizeof(struct scan_data_get *));

        if (data.raw_len > 0 && data.raw_len <= MAX_RAW_LEN) 
        {
            data.raw_data = malloc(data.raw_len);
            if (!data.raw_data) {
                LOG(DLOG_ERR, "hnd_ble2_msg malloc raw_data failed\n");
                continue;
            }
            memcpy(data.raw_data,
                   buffer + sizeof(scan_data_get_t) - sizeof(uint8_t *) - sizeof(struct scan_data_get *),
                   data.raw_len);
        } else {
            data.raw_data = NULL;
        }
        hash_find_or_insert(&data);
        if(++data_count % ADV_FIFO_PROCESS_THRESHOLD == 0)
            sem_post(syscfg.lwbt.blescan_process_sem);
        safe_free(data.raw_data);
    }

    close(sockfd);
    unlink(BLE2_SOCKET_PATH);
    return;
}

