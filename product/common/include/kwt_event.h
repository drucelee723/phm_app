/**
 * @file kwt_event.h
 * @author liuguangyu@inovance.com
 * @brief events header
 * @version 0.1
 * @date 2022-09-06
 * 
 */

#ifndef __KWT_EVENT_H__
#define __KWT_EVENT_H__

#include "comm_def.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"
{
#endif
#endif /* __cplusplus */


/**
 * system time structure
 */
typedef struct
{
    int sec;  /**< second，range：0~59 */
    int min;  /**< minute，range：0~59 */
    int hour; /**< hour，range：0~23 */
    int mday; /**< day of month，range：1~31 */
    int mon;  /**< month，range：1~12 */
    int year; /**< year，range：>1900 */
} KWT_EVENT_SYS_TIME;

typedef enum{
    KWT_EVENT_NOTIFI_CONTENT_xxx = 0,
    KWT_EVENT_NOTIFI_CONTENT_MAX,
} KWT_EVENT_NOTIFI_CONTENT_EN;

typedef enum
{
    KWT_EVENT_TYPE_xxx = 0,
    KWT_EVENT_TYPE_INVALID,
} KWT_ClOUD_STORAGE_EVENT_TYPE_E;

typedef void *(pAlarmEventReportCB)(CHAR_X *snap_buffer, UINT_X snap_size, KWT_EVENT_NOTIFI_CONTENT_EN type);
typedef void *(pStartAlarmEventRecordCB)(void);
typedef void *(pStopAlarmEventRecordCB)(void);
/* event state */
typedef UINT_X (*pGetStatusAlarmEventRecordCB)(void);
typedef UINT_X (*pAddStorageEventCB)(CHAR_X *snap_buffer, UINT_X snap_size, KWT_ClOUD_STORAGE_EVENT_TYPE_E type, UINT_X durathon);
typedef UINT_X (*pDeletStorageEventCB)(UINT_X cloudId);
typedef UINT_X (*pGetStorageStatusCB)(UINT_X cloudId);

typedef struct
{
    pAlarmEventReportCB   *pEvntReportFuncCB;     /* event report callback */
    pStartAlarmEventRecordCB   *pStartEventRecordFuncCB;  /* event start callback*/
    pStopAlarmEventRecordCB    *pStopEventRecordFuncCB;  /* event stop callback */
    /* event state */
    pGetStatusAlarmEventRecordCB        pGetRecordstatus;
    /* event sotre */
    UINT_X  Id;
    pAddStorageEventCB   pAddEvent;
    pDeletStorageEventCB pDeleteEvent;
    pGetStorageStatusCB  pGetEventStatus;
}KWT_EVENT_ATTR_ST;

int KWT_Event_GetAlarmCbk(KWT_EVENT_ATTR_ST *pEventCbk);

 /**
 * @description: Reboot device
 * @return success：0, faled：-1
 */
INT_X KWT_Event_Reboot();

 /**
 * @description: Get board system time
 * @param: [out] pSysTime:system time structure
 * @return success：0，failed：-1
 */
INT_X KWT_Event_GetSysTime(KWT_EVENT_SYS_TIME *pSysTime);

/**
 * @description: Set board system time
 * @param: [out] pSysTime:system time structure
 * @return success：0，failed：-1
 */
INT_X KWT_Event_SetSysTime(KWT_EVENT_SYS_TIME *pSysTime);

/* Check if report according to alarm interval */
BOOL_X KWT_Event_IsAlarmByInterval(UINT_X lastTime);

/**
 * @description: Detect event
 * @param [in] ts time, unit: s
 * @return 0 success，-1 failed
 */
INT_X KWT_Event_Record(UINT_X ts);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __KWT_EVENT_H__ */
