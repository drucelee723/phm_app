/**
 * @file kwt_rtc.c
 * @author liuguangyu@inovance.com
 * @brief RTC clock functions
 * @version 0.1
 * @date 2022-12-27 
 */

#include <stdio.h>
#include <stdbool.h>
#include <getopt.h>
#include <string.h>
#include <libgen.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <time.h>
#include <sys/mman.h>
#include <pthread.h>
#include <sched.h>
#include <limits.h>
#include <linux/rtc.h>

#include "kwt_base.h"
#include "kwt_log.h"
#include "comm_error_code.h"
#include "comm_def.h"
#include "kwt_rtc.h"

#define TAG "kwt_rtc"

#define RTC_DEV "/dev/rtc0"

#define RTC_RD_TIME     _IOR('p', 0x09, struct rtc_time) /* Read RTC time   */
#define RTC_SET_TIME    _IOW('p', 0x0a, struct rtc_time) /* Set RTC time    */

typedef struct {
    BOOL_X bUsed;
    INT_X fdRtc;
    KWT_SYS_TIME params;
} KWT_RTC_ATTR_ST;

KWT_RTC_ATTR_ST g_rtcAttr = {
    .bUsed = KWT_FALSE,
    .fdRtc = -1,
    .params = {
        .sec   = 01,
        .min   = 01,
        .hour  = 01,
        .mday  = 01,
        .mon   = 01,
        .year  = 2022,
    },
};

static INT_X rtc_get(struct rtc_time *rtc_rd)
{
    INT_X res;

    if (rtc_rd == NULL) {
        fprintf(stderr, "%s[%d]: null ptr, exit !\n", __func__, __LINE__);
        return KWT_SYS_NULL_PTR;
    }

    memset(rtc_rd, 0, sizeof(struct rtc_time));
    
    res = ioctl(g_rtcAttr.fdRtc, RTC_RD_TIME, rtc_rd);
    if (res < 0) {
        fprintf(stderr, "Failed to get rtc time from %s\n", RTC_DEV);
        return res;
    }

    rtc_rd->tm_isdst = -1;

    return KWT_OK;
}

static INT_X rtc_set(struct rtc_time *rtc_wr)
{

    INT_X res;

    if (rtc_wr == NULL) {
        fprintf(stderr, "%s[%d]: null ptr, exit !\n", __func__, __LINE__);
        return KWT_SYS_NULL_PTR;
    }

    res = ioctl(g_rtcAttr.fdRtc, RTC_SET_TIME, rtc_wr);
    if (res < 0) {
        fprintf(stderr, "Failed to set rtc time from %s\n", RTC_DEV);
        return res;
    }

    return KWT_OK;
}

/**
 * @brief Set rtc clock from system time
 * @param [in] sysTime      time struct for user input
 * @return 0 if success, -1 if failed
 */
INT_X KWT_RTC_SysToRtc(KWT_SYS_TIME *sysTime)
{
    INT_X ret;
    struct rtc_time rt;
    //sysTime = &g_rtcAttr.params;

    if (sysTime == NULL) {
        fprintf(stderr, "%s[%d]: null ptr, exit !\n", __func__, __LINE__);
        return KWT_SYS_NULL_PTR;
    }

    rt.tm_year = sysTime->year;
    rt.tm_mon  = sysTime->mon;
    rt.tm_mday = sysTime->mday;
    rt.tm_hour = sysTime->hour;
    rt.tm_min  = sysTime->min;
    rt.tm_sec  = sysTime->sec;

    ret = rtc_set(&rt);
    if (ret != KWT_OK) {
        fprintf(stderr, "%s[%d]: error !\n", __func__, __LINE__);
        return KWT_ERR;
    }

    return KWT_OK;
}

/**
 * @brief Get system time from rtc clock
 * @param [in] sysTime      time struct for user output
 * @return 0 if success, -1 if failed
 */
INT_X KWT_RTC_RtcToSys(KWT_SYS_TIME *sysTime)
{
    INT_X ret;
    struct rtc_time rt;

    if (sysTime == NULL) {
        fprintf(stderr, "%s[%d]: null ptr, exit !\n", __func__, __LINE__);
        return KWT_SYS_NULL_PTR;
    }

    ret = rtc_get(&rt);
    if (ret != KWT_OK) {
        fprintf(stderr, "%s[%d]: error !\n", __func__, __LINE__);
        return KWT_ERR;
    }

    sysTime->year = rt.tm_year + 1900;
    sysTime->mon  = rt.tm_mon + 1;
    sysTime->mday = rt.tm_mday;
    sysTime->hour = rt.tm_hour;
    sysTime->min  = rt.tm_min;
    sysTime->sec  = rt.tm_sec;

    fprintf(stdout, "Current RTC date/time is %d-%d-%d, %02d:%02d:%02d\n", 
        sysTime->mday, sysTime->mon + 1, sysTime->year + 1900,
        sysTime->hour, sysTime->min, sysTime->sec);

    return KWT_OK;
}

/**
 * @brief Rtc clock init
 * @return 0 if success, -1 if failed 
 */
INT_X KWT_RTC_Init()
{
    INT_X ret = -1;

    if (g_rtcAttr.bUsed)
    {
        printf("%s has been initialized, exit !\n", __func__);
        return KWT_ERR;
    }

    g_rtcAttr.fdRtc = open(RTC_DEV, O_RDWR);
    if (g_rtcAttr.fdRtc < 0) {
        fprintf(stderr, "Failed to open %s\n", RTC_DEV);
        return KWT_ERR;
    }

    g_rtcAttr.bUsed = 1;

    return KWT_OK;
}

/**
 * @brief Rtc clock deinit
 * @return none
 */
VOID_X KWT_RTC_DeInit()
{
    close(g_rtcAttr.fdRtc);
    g_rtcAttr.bUsed = 0;
}