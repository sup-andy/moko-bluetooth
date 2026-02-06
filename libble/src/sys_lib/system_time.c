#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdint.h>


// 获取系统时间（毫秒）
uint32_t get_sys_time_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000); // 转换为毫秒
}

// 获取系统时间（秒）
uint32_t get_sys_time_sec(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)ts.tv_sec; // 直接返回秒
}

// 检查是否过去指定毫秒数
uint8_t timepassed_ms(uint32_t timer_ms, uint32_t ms)
{
    uint32_t current_ms = get_sys_time_ms();
    return (current_ms - timer_ms >= ms); // 避免溢出问题，使用无符号比较
}

// 检查是否过去指定秒数
uint8_t timepassed_sec(uint32_t timer_sec, uint32_t sec)
{
    uint32_t current_sec = get_sys_time_sec();
    return (current_sec - timer_sec >= sec);
}

// 获取时间戳（秒）
uint64_t get_timestamp(void)
{
    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    return (uint64_t)tv_now.tv_sec;
}

// 设置时间戳（秒）
void set_timestamp(uint64_t timestamp)
{
    struct timeval tv_time;
    tv_time.tv_sec = (time_t)timestamp;
    tv_time.tv_usec = 0;
    settimeofday(&tv_time, NULL);
}

// 获取时间戳（毫秒）
uint64_t get_timestamp_to_ms(void)
{
    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    return (uint64_t)tv_now.tv_sec * 1000 + tv_now.tv_usec / 1000;
}

// 设置时间戳（毫秒）
void set_timestamp_to_ms(uint64_t timestamp)
{
    struct timeval tv_time;
    tv_time.tv_sec = (time_t)(timestamp / 1000);
    tv_time.tv_usec = (suseconds_t)((timestamp % 1000) * 1000); // 转换为微秒
    settimeofday(&tv_time, NULL);
}

// 设置时区
void set_timezone(int8_t time_zone)
{
    char posix_tz_str[30];
    if (time_zone > 0)
    {
        // POSIX 规定东区用负号
        sprintf(posix_tz_str, "UTC-%02d:%02d", time_zone / 2, (time_zone % 2) ? 30 : 0);
    }
    else if (time_zone == 0)
    {
        sprintf(posix_tz_str, "UTC-00:00");
    }
    else if (time_zone < 0)
    {
        sprintf(posix_tz_str, "UTC+%02d:%02d", -1 * (time_zone / 2), (time_zone % 2) ? 30 : 0);
    }
    setenv("TZ", posix_tz_str, 1); // 1 表示覆盖已有值
    tzset();                      // 更新时区
}

// 获取当前时区时间
void get_utc_time(struct tm *current_time)
{
    time_t timestamp;
    timestamp = time(NULL);
    localtime_r(&timestamp, current_time); // 线程安全版本
    current_time->tm_year += 1900;        // 转换为实际年份
    current_time->tm_mon += 1;            // 转换为 1-12 月份
}
