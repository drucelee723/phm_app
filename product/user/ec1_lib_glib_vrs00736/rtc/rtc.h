/**
 * @file
 * @brief               Header for RTC library
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         rtc.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef RTC_H
#define RTC_H

#include <limits.h>
#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
#define SEC_PER_MIN             (60UL)                  /**< Number of seconds in a minute. */
#define SEC_PER_HOUR            (60UL * 60UL)           /**< Number of seconds in an hour. */
#define SEC_PER_DAY             (24UL * SEC_PER_HOUR)   /**< Number of seconds in one day. */
#define TD48_YEAR_OFFSET        (1970)                  /**< TIMEDATE48 begins in 1970. */
#define CANOPEN_YEAR_OFFSET     (1984)                  /**< CANopen time begins in 1984. */
#define LEAP_YEAR_SECONDS       (366UL * SEC_PER_DAY)   /**< Number of seconds in a leap year. */
#define NORM_YEAR_SECONDS       (365UL * SEC_PER_DAY)   /**< Number of seconds in a regular year. */

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

/**
 * @brief Real-time structure
 */
typedef struct
{
  U8  Sec;              /**< Seconds, range <0; 59> */
  U8  Min;              /**< Minutes, range <0; 59> */
  U8  Hour;             /**< Hour, range <0; 23> */
  U8  Day;              /**< Day, range <1; 31> */
  U8  Mon;              /**< Month, range: from 1 (January) to 12 (December) */
  U8  DayOfWeek;        /**< Day of week, from 0 (Sunday) to 6 (Saturday) */
  U16 Year;             /**< Year */
} T_DATE_TIME;

/**
 * @brief
 */
typedef struct
{
  U32 msAfterMidnight;  /**< Number of milliseconds since the midnight */
  U16 daysSince1984;    /**< Number of days since 1984-01-01 */
} T_CANOPEN_TIMESTAMP;

/**
 * @brief Enumeration of days in a week
 */
typedef enum
{
  Sunday = 0,
  Monday = 1,
  Tuesday = 2,
  Wednesday = 3,
  Thursday = 4,
  Friday = 5,
  Saturday = 6
} T_DAYS_OF_WEEK;

/**
 * @brief Enumeration of months in a year
 */
typedef enum
{
  January = 1,
  February = 2,
  March = 3,
  April = 4,
  May = 5,
  June = 6,
  July = 7,
  August = 8,
  September = 9,
  October = 10,
  November = 11,
  December = 12
} T_MONTHS;

typedef enum
{
  EN_RTC_IDLE,
  EN_RTC_INIT,
  EN_RTC_GET,
  EN_RTC_SET,
  EN_STF_GET,		//Summer Time Flag
  EN_STF_SET
} EN_RTC_STEP;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------
extern const U16 DAYS_PER_MONTHS[12];   /**< Numbers of days in respective months of a non-leap year. */

extern const U32 N_GLIB_RTC_VERSION;

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------
extern EN_RTC_STEP enRTCStep;
extern Bool   fRTCInitOk;
extern Bool   fSummerTimeFlagSwitched;
extern Bool bSummerTimeCheckEnable;
extern Bool bTimeSetCmd;
extern Bool bRealTimeAbnormal;

extern Bool fRTSummerTimeFlag;
extern T_DATE_TIME RealTimeAct_T;
extern T_DATE_TIME RealTimeSet_T;
extern T_DATE_TIME RealTimeStart_T;
extern U32 RealTimeAct_DW;
extern U32 RealTimeStart_DW;
extern U32 RealTime_TD48;

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
void rtcInit(void);
Bool rtcIsLeapYear(U16 nYear);
U32  rtcDateTimeToTD48(const T_DATE_TIME *pDT);
void rtcTD48ToDateTime(U32 seconds, T_DATE_TIME *pDT);
void rtcDateTimeToCanOpen(const T_DATE_TIME *pDT, T_CANOPEN_TIMESTAMP *pCoTs);
U32  rtcDateTimeToDate32(const T_DATE_TIME *pDT);
U32  rtcDateTimeToTime32(const T_DATE_TIME *pDT);
void rtcCanOpenToDateTime(const T_CANOPEN_TIMESTAMP *pCoTs, T_DATE_TIME *pDT);
Bool rtcSwitchSummerTime(T_DATE_TIME *pDT, Bool *pSummerFlag);
U32  rtcDateTimePack(const T_DATE_TIME *pDT);
void rtcDateTimeUnpack(T_DATE_TIME *pDT, U32 nDateTime);

#endif

