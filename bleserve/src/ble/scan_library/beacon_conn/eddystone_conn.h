#ifndef __EDDYSTONE__CONN__H__
#define __EDDYSTONE__CONN__H__
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>


const static uint8_t eddystone_service_uuid[] = {0x95,0xe2,0xed,0xeb,0x1b,0xa0,0x39,0x8a,0xdf,0x4b,0xd3,0x8e,0x00,0x75,0xc8,0xa3};

#define EDDYSTONE_ADV_ACTIVE_SLOT				0X7502
#define EDDYSTONE_ADV_INTERVAL_UUID16			0X7503
#define EDDYSTONE_TX_POWER_UUID16				0X7504
#define EDDYSTONE_LOCK_READ_UUID16				0X7506
#define EDDYSTONE_LOCK_VALUE_UUID16				0X7507

#endif

