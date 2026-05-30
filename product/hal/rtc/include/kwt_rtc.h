/**
 * @file kwt_rtc.h
 * @author liuguangyu@inovance.com
 * @brief RTC clock header
 * @version 0.1
 * @date 2022-12-28
 */

#ifndef __KWT_RTC_H__
#define __KWT_RTC_H__

#include "comm_def.h"
typedef struct
{
    UINT_X sec;     /* Seconds.    [0-60] */
    UINT_X min;     /* Minutes.    [0-59] */
    UINT_X hour;    /* Hours.	   [0-23] */
    UINT_X mday;    /* Day.		   [1-31] */
    UINT_X mon;     /* Month.	   [0-11] */
    UINT_X year;    /* Year	       -1900  */
} KWT_SYS_TIME;

/**
 * @brief Set rtc clock from system time
 * @param [in] sysTime      time struct for user input
 * @return 0 if success, -1 if failed
 */
INT_X KWT_RTC_SysToRtc(KWT_SYS_TIME *sysTime);

/**
 * @brief Get system time from rtc clock
 * @param [in] sysTime      time struct for user output
 * @return 0 if success, -1 if failed
 */
INT_X KWT_RTC_RtcToSys(KWT_SYS_TIME *sysTime);

/**
 * @brief Rtc clock init
 * @return 0 if success, -1 if failed 
 */
INT_X KWT_RTC_Init();

/**
 * @brief Rtc clock deinit
 * @return none
 */
VOID_X KWT_RTC_DeInit();

#endif /* __KWT_RTC_H__ */