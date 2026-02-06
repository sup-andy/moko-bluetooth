#ifndef __DUAL_BLE_PROCESS_H__
#define __DUAL_BLE_PROCESS_H__


#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/prctl.h>


#include "scan_combine.h"
#include "scan_dup_filter.h"

struct scan_beacon *hash_find_or_insert(struct scan_data_get *scan_data);
void hash_traverse_and_clear();
void hnd_ble2_msg(void);

#endif


