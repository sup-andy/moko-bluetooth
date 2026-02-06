#include "scan_dup_filter.h"

#define SCAN_DUP_TAG	"SCAN_DUP"


void scan_beacon_list_add(scan_beacon_list_t *list, scan_beacon_t *new_beacon, scan_beacon_t *old_beacon)
{
    if (!list || !new_beacon) return;

    scan_beacon_t *new_node = (scan_beacon_t*)malloc(sizeof(scan_beacon_t) + new_beacon->raw_len);
    if (!new_node) return;

    memset(new_node, 0, sizeof(scan_beacon_t));
    new_node->raw_data = (uint8_t *)new_node + sizeof(scan_beacon_t);
    new_node->type = new_beacon->type;
    new_node->timestamp = new_beacon->timestamp;
    new_node->connectable = new_beacon->connectable;
    new_node->scan_count = old_beacon ? old_beacon->scan_count + 1 : 1;
    new_node->rssi = new_beacon->rssi;
    new_node->adv_len = new_beacon->adv_len;
    new_node->raw_len = new_beacon->raw_len;
    memcpy(new_node->mac, new_beacon->mac, BLE_MAC_LEN);
    new_node->mac_key = mac_to_u64(new_beacon->mac);
    memcpy(new_node->raw_data, new_beacon->raw_data, new_beacon->raw_len);
    new_node->next = NULL;

    if (!list->head) {
        list->head = list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }

    list->count++;
}



uint16_t scan_beacon_num(scan_beacon_list_t *root)
{

    return root->count;
}

void scan_beacon_free_all(scan_beacon_list_t *list)
{
    if (!list) return;

    scan_beacon_t *current = list->head;
    while (current) {
        scan_beacon_t *tmp = current;
        current = current->next;
        safe_free(tmp);
    }

    list->head = list->tail = NULL;
    list->count = 0;
}

void scan_beacon_free_head(scan_beacon_list_t *list)
{
    if (!list || !list->head) return;

    scan_beacon_t *tmp = list->head;
    list->head = tmp->next;
    if (list->tail == tmp) list->tail = NULL;  // 如果只有一个节点
    safe_free(tmp);
    if (list->count > 0) list->count--;
}






/*不重复过滤.*/
static void scan_dup_no_filter(scan_beacon_list_t *root,scan_beacon_t *new_beacon)
{
    scan_beacon_list_add(root,new_beacon, NULL);
}


/*重复MAC过滤*/
static void scan_dup_mac_filter(scan_beacon_list_t *list, scan_beacon_t *new_beacon)
{
    scan_beacon_t *prev = NULL;
    scan_beacon_t *cur = list->head;
    uint64_t mac_key = mac_to_u64(new_beacon->mac);

    while (cur) {
        if (cur->mac_key == mac_key) {
            // 从链表中删除
            if (prev) 
                prev->next = cur->next;
            else 
                list->head = cur->next;

            if (list->tail == cur) 
                list->tail = prev;  // 更新尾指针

            list->count--;

            scan_beacon_list_add(list, new_beacon, cur);
            safe_free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }

    // 没有重复，直接插入尾部
    scan_beacon_list_add(list, new_beacon, NULL);
}



static void scan_dup_mac_type_filter(scan_beacon_list_t *list, scan_beacon_t *new_beacon)
{
    if (!list || !new_beacon) return;

    scan_beacon_t *prev = NULL;
    scan_beacon_t *cur = list->head;

    while (cur) {
        if (memcmp(cur->mac, new_beacon->mac, BLE_MAC_LEN) == 0 &&
            cur->type == new_beacon->type)
        {
            // 从链表中删除旧节点
            if (prev) 
                prev->next = cur->next;
            else 
                list->head = cur->next;

            if (list->tail == cur) list->tail = prev;  // 更新尾指针

            list->count--;

            // 尾插新节点
            scan_beacon_list_add(list, new_beacon, cur);

            safe_free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }

    // 没找到重复节点，直接尾插
    scan_beacon_list_add(list, new_beacon, NULL);
}

static void scan_dup_mac_raw_filter(scan_beacon_list_t *list, scan_beacon_t *new_beacon)
{
    if (!list || !new_beacon) return;

    scan_beacon_t *prev = NULL;
    scan_beacon_t *cur = list->head;

    while (cur) {
        if (memcmp(cur->mac, new_beacon->mac, BLE_MAC_LEN) == 0 &&
            cur->raw_len == new_beacon->raw_len &&
            memcmp(cur->raw_data, new_beacon->raw_data, new_beacon->raw_len) == 0)
        {
            // 删除旧节点
            if (prev) 
                prev->next = cur->next;
            else 
                list->head = cur->next;

            if (list->tail == cur) list->tail = prev;  // 更新尾指针

            list->count--;

            // 尾插新节点
            scan_beacon_list_add(list, new_beacon, cur);

            safe_free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }

    // 没找到重复节点，直接尾插
    scan_beacon_list_add(list, new_beacon, NULL);
}



void scan_dup_filter(scan_beacon_list_t *root,scan_beacon_t *new_beacon,dup_rule_t dup_rule)
{
    switch(dup_rule)
    {
        case DUP_FILTER_RULE_NONE:
            scan_dup_no_filter(root,new_beacon);
            break;
        case DUP_FILTER_RULE_MAC:
            scan_dup_mac_filter(root,new_beacon);
            break;
        case DUP_FILTER_RULE_MAC_TYPE:
            scan_dup_mac_type_filter(root,new_beacon);
            break;
        case DUP_FILTER_RULE_MAC_RAW:
            scan_dup_mac_raw_filter(root,new_beacon);
            break;
        default:
            break;
    }
    
}




