#ifndef __SCAN_DUP_DEAL_H__
#define __SCAN_DUP_DEAL_H__

#include "beacon_common.h"
#include "scan_filter_lib.h"
#include "system_port.h"



void scan_dup_filter(scan_beacon_list_t *root,scan_beacon_t *new_beacon,dup_rule_t dup_rule);


/**@brief 缓存链表中beacon的数量.
 *
 * @param[in] root:       beacon缓存链表.
 */
uint16_t scan_beacon_num(scan_beacon_list_t *root);

/**@brief 释放所有的缓存beacon.
 *
 * @param[in] root:       beacon缓存链表.
 */
void scan_beacon_free_all(scan_beacon_list_t *root);

/**@brief 释放缓存beacon链表的头结点.
 *
 * @param[in] root:       beacon缓存链表.
 */
void scan_beacon_free_head(scan_beacon_list_t *root);


/**@brief beacon缓存链表的添加新数据.
 *
 * @param[in] root:       beacon缓存链表.
 * @param[in] new_beacon:       新beacon数据.
 * @param[in] old_beacon:       旧beacon数据.
 */
void scan_beacon_list_add(scan_beacon_list_t *root,scan_beacon_t *new_beacon,scan_beacon_t *old_beacon);






#endif


