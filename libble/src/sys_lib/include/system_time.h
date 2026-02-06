#ifndef __SYSTEM_TIME_H__
#define __SYSTEM_TIME_H__

#include <stdio.h>
#include <string.h>
#include <string.h>
#include <stdint.h>
#include <time.h>




#define ONE_SEC     1000
#define ONE_MIN     60*ONE_SEC
#define ONE_HOUR    60*ONE_MIN

uint32_t get_sys_time_ms(void);
uint32_t get_sys_time_sec(void);
uint8_t  timepassed_ms(uint32_t timer_ms,uint32_t ms);
uint8_t  timepassed_sec(uint32_t timer_sec,uint32_t sec);


uint64_t get_timestamp();
void set_timestamp(uint64_t timestamp);

uint64_t get_timestamp_to_ms();
void set_timestamp_to_ms(uint64_t timestamp);

void set_timezone(int8_t time_zone);

void get_utc_time(struct tm *current_time);


#endif
