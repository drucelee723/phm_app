/**
 * @file
 * @brief               Real Time Clock (RTC) library
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         rtc.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------

#include <string.h>                             // memset()
#include <limits.h>

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#include "../glib_global.h"
#include "rtc.h"

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

#if (CHAR_BIT == 8)
#define DATE_TIME_BASE_TYPE U8
#elif (CHAR_BIT == 16)
#define DATE_TIME_BASE_TYPE U16
#else
#error Unsupported byte size
#endif

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------


const U16 DAYS_PER_MONTHS[12] =
{
  31u, 28u, 31u, 30u, 31u, 30u,
  31u, 31u, 30u, 31u, 30u, 31u
};

const U32 N_GLIB_RTC_VERSION = Q_GLIB_GLOBAL_VERSION;

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

/**
 * @brief Cumulative number of seconds for respecitve months.
 */
static const U32 CUMULATIVE_SECONDS[] =
{
  0u * SEC_PER_DAY,
  31u * SEC_PER_DAY,
  59u * SEC_PER_DAY,
  90u * SEC_PER_DAY,
  120u * SEC_PER_DAY,
  151u * SEC_PER_DAY,
  181u * SEC_PER_DAY,
  212u * SEC_PER_DAY,
  243u * SEC_PER_DAY,
  273u * SEC_PER_DAY,
  304u * SEC_PER_DAY,
  334u * SEC_PER_DAY
};

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

static Bool switchToWinterTime(T_DATE_TIME *pDT, Bool *pSummerFlag);
static Bool switchToSummerTime(T_DATE_TIME *pDT, Bool *pSummerFlag);

EN_RTC_STEP enRTCStep;
Bool fRTCInitOk;
Bool fSummerTimeFlagSwitched;
Bool bSummerTimeCheckEnable;
Bool bTimeSetCmd;
Bool bRealTimeAbnormal;

Bool fRTSummerTimeFlag;
T_DATE_TIME RealTimeAct_T;
T_DATE_TIME RealTimeSet_T;
T_DATE_TIME RealTimeStart_T;
U32 RealTimeAct_DW;
U32 RealTimeStart_DW;
U32 RealTime_TD48;

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------
void rtcInit(void)
{
  fRTCInitOk              = False;
  bTimeSetCmd             = False;
  enRTCStep               = EN_RTC_INIT;
  fSummerTimeFlagSwitched = False;
  bSummerTimeCheckEnable  = False;
  bRealTimeAbnormal       = 0;
  
  (void) memset(&RealTimeAct_T,   0, sizeof(RealTimeAct_T));
  (void) memset(&RealTimeSet_T,   0, sizeof(RealTimeSet_T));
  (void) memset(&RealTimeStart_T, 0, sizeof(RealTimeStart_T));
  
  RealTimeAct_DW   = 0;
  RealTimeStart_DW = 0;

}
/**
 * @brief Switches to and from Daylight Saving Time (DST)
 */
Bool rtcSwitchSummerTime(T_DATE_TIME *pDT, Bool *pSummerFlag)
{
  Bool nRetVal;

  if (*pSummerFlag == True)
  {
    nRetVal = switchToWinterTime(pDT, pSummerFlag);
  }
  else
  {
    nRetVal = switchToSummerTime(pDT, pSummerFlag);
  }

  return nRetVal;
}

/**
 * @31	30	29	28	27	26	25	|24	23	22	21	|20	19	18	17	16	|15	14	13	12	11	|10	09	08	07	06	05	|04	03	02	01	00
 * @Year = (25-31)bit+1980;              Month = (21-24)bit;    Day = (16-20bit)+1;        Hours =(11-15)bit;        Minute =( 5-10)bit;       Second = (0-4)bit<<1;
 * @brief Packs date and time to a single 32-bit wide value.
 * @param pDT Pointer to structure T_DATE_TIME which contains date and time information.
 * @return Packed date and time.
 */
U32 rtcDateTimePack(const T_DATE_TIME *pDT)
{
  T_DATE_TIME tDT;
  U16 nTemp1, nTemp2;

  tDT = *pDT;

  if (tDT.Year < 1980u)
  {
    tDT.Year = 1980u;
  }

  if (tDT.Mon < 1u)
  {
    tDT.Mon  = 1u;
  }

  if (tDT.Day < 1u)
  {
    tDT.Day  = 1u;
  }

  nTemp1 = (U16)((U16) tDT.Hour << (6u + 5u)) |
           (U16)((U16) tDT.Min << 5u) |
           ((U16) tDT.Sec >> 1u);
  nTemp2 = (U16)(((U16) tDT.Year - 1980u) << (4u + 5u)) |
           (U16)(((U16) tDT.Mon - 1u) << 5u) |
           ((U16) tDT.Day - 1u);

  return (U32)((U32) nTemp2 << 16u) | nTemp1;
}

/**
 * @brief Unpacks date and time from a single 32-bit wide value.
 * @param[out] pDT       Pointer to structure T_DATE_TIME which contains date and time information.
 * @param[in]  nDateTime Date and time information packed into single 32bit value.
 */
void rtcDateTimeUnpack(T_DATE_TIME *pDT, U32 nDateTime)
{
  U16 nTemp1, nTemp2;

  nTemp1 = (U16)(nDateTime & U16_MAX);
  nTemp2 = (U16)(nDateTime >> 16u);

  pDT->Year = (nTemp2 >> (4u + 5u)) + 1980u;
#if (CHAR_BIT == 8)
  pDT->Mon = (U8)((nTemp2 >> 5u) & 0x0Fu) + 1u;
  pDT->Day = (U8) (nTemp2 & 0x1Fu) + 1u;

  pDT->Hour = (U8)(nTemp1 >> (6u + 5u));
  pDT->Min  = (U8)(nTemp1 >> 5u) & 0x3Fu;
  pDT->Sec  = (U8)(nTemp1 & 0x1Fu) << 1u;
#elif (CHAR_BIT == 16)
  pDT->Mon =  ((nTemp2 >> 5u) & 0x0Fu) + 1u;
  pDT->Day =   (nTemp2 & 0x1Fu) + 1u;

  pDT->Hour = (nTemp1 >> (6u + 5u));
  pDT->Min  = (nTemp1 >> 5u) & 0x3Fu;
  pDT->Sec  = (nTemp1 & 0x1Fu) << 1u;
#else
#error Unsupported byte size!
#endif
}

/**
 * @brief Returns True when the year is leap.
 * @param[in] nYear Year
 * @return True when the Year is leap.
 */
Bool rtcIsLeapYear(U16 nYear)
{
  Bool returnValue = False;

  // The year is leap when
  if (((nYear % 4u) == 0u) && (((nYear % 100u) != 0u) || ((nYear % 400u) == 0u)))
  {
    returnValue = True;
  }

  return returnValue;
}

/**
 * @brief Converts date and time to CANopen format.
 * @param[in]  pDT   Pointer to structure T_DATE_TIME which contains date and time information.
 * @param[out] pCoTs Pointer to structure containing time/date in the CANopen format.
 */
void rtcDateTimeToCanOpen(const T_DATE_TIME *pDT, T_CANOPEN_TIMESTAMP *pCoTs)
{
  U16 stepper;

  pCoTs->daysSince1984 = 0;

  // years since CANOPEN_YEAR_OFFSET:
  for (stepper = CANOPEN_YEAR_OFFSET; stepper < pDT->Year; stepper++)
  {
    if (rtcIsLeapYear(stepper) == True)
    {
      pCoTs->daysSince1984 += 366u;
    }
    else
    {
      pCoTs->daysSince1984 += 365u;
    }
  }

  // months since the beginning of the year:
  for (stepper = (U16) January; stepper < pDT->Mon; stepper++)
  {
    pCoTs->daysSince1984 += DAYS_PER_MONTHS[stepper - 1u];
  }

  if (stepper >= (U16) March)
  {
    if (rtcIsLeapYear(pDT->Year) == True)
    {
      pCoTs->daysSince1984++;
    }
  }

  // days in the current month:
  pCoTs->daysSince1984 += (U16) pDT->Day - 1u;

  // milliseconds since the midnight:
  pCoTs->msAfterMidnight = (((pDT->Hour * SEC_PER_HOUR) + (pDT->Min * SEC_PER_MIN)) + pDT->Sec) * 1000u;
}

/**
 * @brief Converts date and time from CANopen format.
 * @param[in]  pCoTs Pointer to structure containing time/date in the CANopen format.
 * @param[out] pDT   Pointer to structure T_DATE_TIME which contains date and time information.
 */
void rtcCanOpenToDateTime(const T_CANOPEN_TIMESTAMP *pCoTs, T_DATE_TIME *pDT)
{
  Bool cont;
  U16 month;
  U32 remainingSeconds;
  T_CANOPEN_TIMESTAMP CoTs;

  CoTs = *pCoTs;

  // calculate year:
  cont = True;
  pDT->Year = 1984u;

  while (cont == True)
  {
    U16 thisYearDays;

    if (rtcIsLeapYear(pDT->Year) == True)
    {
      thisYearDays = 366u;
    }
    else
    {
      thisYearDays = 365u;
    }

    if (CoTs.daysSince1984 >= thisYearDays)
    {
      pDT->Year++;
      CoTs.daysSince1984 -= thisYearDays;
    }
    else
    {
      cont = False;
    }
  }

  // calculate month:
  cont = True;
  pDT->Mon = (DATE_TIME_BASE_TYPE) January;

  for (month = (U16) January; (month <= (U16) December) && (cont == True); month++)
  {
    U16 thisMonthDays = DAYS_PER_MONTHS[month - 1u];

    if ((rtcIsLeapYear(pDT->Year) == True) && (month == (U16) February))
    {
      thisMonthDays++;
    }

    if (CoTs.daysSince1984 >= thisMonthDays)
    {
      pDT->Mon++;
      CoTs.daysSince1984 -= thisMonthDays;
    }
    else
    {
      cont = False;
    }
  }

  // days:
  pDT->Day = (DATE_TIME_BASE_TYPE)(CoTs.daysSince1984 + 1u);

  remainingSeconds = CoTs.msAfterMidnight / 1000u;      // converts milliseconds to seconds
  // hours:
  pDT->Hour = (DATE_TIME_BASE_TYPE)(remainingSeconds / SEC_PER_HOUR);
  remainingSeconds -= pDT->Hour * SEC_PER_HOUR;
  // minutes:
  pDT->Min = (DATE_TIME_BASE_TYPE)(remainingSeconds / SEC_PER_MIN);
  remainingSeconds -= pDT->Min * SEC_PER_MIN;
  // seconds:
  pDT->Sec = (DATE_TIME_BASE_TYPE)(remainingSeconds);
}

/**
 * @brief Converts date and time to TIMEDATE48 (TD48) format
 *        Note: the TIMEDATE48 format is composed of a 32-bit number of seconds since 1970 and
 *        16-bit fraction of a second. This function deals only with the seconds.
 * @param[out] pDT Pointer to structure T_DATE_TIME which contains date and time information.
 * @return Time in TIMEDATE48 format.
 */
U32 rtcDateTimeToTD48(const T_DATE_TIME *pDT)
{
  U16 year;
  U32 seconds = 0;

  // adding seconds for previous years since 1970:
  for (year = TD48_YEAR_OFFSET; year < pDT->Year; year++)
  {
    if (rtcIsLeapYear(year) == True)
    {
      seconds += LEAP_YEAR_SECONDS;
    }
    else
    {
      seconds += NORM_YEAR_SECONDS;
    }
  }

  // adding seconds for remaining months:
  seconds += CUMULATIVE_SECONDS[pDT->Mon - 1u];
  // adding seconds for remaining days:
  seconds += SEC_PER_DAY * ((U32) pDT->Day - 1u);
  // adding seconds for remaining hours:
  seconds += SEC_PER_HOUR * (pDT->Hour);
  // adding seconds for remaining minutes:
  seconds += SEC_PER_MIN * (pDT->Min);
  // adding remaining seconds:
  seconds += pDT->Sec;

  // adding seconds for 29th day of February in a leap year
  if (pDT->Mon > (DATE_TIME_BASE_TYPE) February)
  {
    if (rtcIsLeapYear(pDT->Year) == True)
    {
      seconds += SEC_PER_DAY;
    }
  }

  return seconds;
}

/**
 * @brief Converts time in TD48 format to T_DATE_TIME structure.
 * @param[in]  seconds Time in TD48 format.
 * @param[out] pDT     Pointer to T_DATE_TIME structure.
 */
void rtcTD48ToDateTime(U32 seconds, T_DATE_TIME *pDT)
{
  U32 secondsTemp;
  U16 ii;
  Bool isLeap;

  // 1970-01-01 was on Thursday:
  pDT->DayOfWeek = (DATE_TIME_BASE_TYPE)(((seconds / SEC_PER_DAY) + (DATE_TIME_BASE_TYPE) Thursday) % 7u);

  // count years since 1970:
  pDT->Year = TD48_YEAR_OFFSET;
  isLeap = False;               // the year 1970 was not leap

  while (((seconds >= NORM_YEAR_SECONDS) && (isLeap == False)) ||
         ((seconds >= LEAP_YEAR_SECONDS) && (isLeap == True)))
  {
    if (isLeap == True)
    {
      seconds -= LEAP_YEAR_SECONDS;
    }
    else
    {
      seconds -= NORM_YEAR_SECONDS;
    }

    pDT->Year++;
    isLeap = rtcIsLeapYear(pDT->Year);
  }

  // count months:
  pDT->Mon = (DATE_TIME_BASE_TYPE) January;
  ii = (U16) January - 1u;/*lint !e778 */
  secondsTemp = DAYS_PER_MONTHS[(U16) January - 1u] * (U32) SEC_PER_DAY;        /*lint !e778 number of seconds in January*/

  while (seconds >= secondsTemp)
  {
    pDT->Mon++;
    seconds -= secondsTemp;
    ii++;

    if ((isLeap == True) && (pDT->Mon == (DATE_TIME_BASE_TYPE) February))
    {
      secondsTemp = (DAYS_PER_MONTHS[(U16) February - 1u] + 1uL) * (U32) SEC_PER_DAY;
    }
    else
    {
      secondsTemp =  DAYS_PER_MONTHS[ii] * SEC_PER_DAY;
    }
  }

  // day in an established month:
  pDT->Day = (DATE_TIME_BASE_TYPE)((seconds / SEC_PER_DAY) + 1u);
  seconds = seconds % SEC_PER_DAY;
  // hours:
  pDT->Hour = (DATE_TIME_BASE_TYPE)(seconds / SEC_PER_HOUR);
  seconds = seconds % SEC_PER_HOUR;
  // minutes and seconds:
  pDT->Min = (DATE_TIME_BASE_TYPE)(seconds / SEC_PER_MIN);
  pDT->Sec = (DATE_TIME_BASE_TYPE)(seconds % SEC_PER_MIN);
}

/**
 * @brief Converts T_DATE_TIME structure to 32-bit representation of date
 *        as expected by the CARMEN RTOS.
 *      bit 31: 9   Year from 1980 (0..127)
 *      bit  8: 5   Month          (1...12)
 *      bit  4: 0   Day in month   (1...31)
 */
U32 rtcDateTimeToDate32(const T_DATE_TIME *pDT)
{
  return ((U32)((U32) pDT->Year - 1980u) << 9u) + \
         (U32)((U32) pDT->Mon << 5u) + \
         ((U32) pDT->Day);
}

/**
 * @brief Converts T_DATE_TIME structure to 32-bit representation of time
 *        as expected by the CARMEN RTOS.
 *      bit 16:12   Hour           (0..23)
 *      bit 11:6    Minute         (0..59)
 *      bit 5:0     Second         (0..59)
 */
U32 rtcDateTimeToTime32(const T_DATE_TIME *pDT)
{
  return ((U32)((U32) pDT->Hour << 12u) + \
          (U32)((U32) pDT->Min << 6u) + \
          ((U32) pDT->Sec));
}


//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Checks, whether it is necessery to switch from summer to winter time.
 * @return True when the time has been shifted.
 */
static Bool switchToWinterTime(T_DATE_TIME *pDT, Bool *pSummerFlag)
{
  Bool nRetVal = False;

  if (pDT->Mon == (DATE_TIME_BASE_TYPE) October)
  {
    // if the last Sunday in October is right now:
    if ((pDT->Day > 24u) && (pDT->DayOfWeek == (DATE_TIME_BASE_TYPE) Sunday))
    {
      if (pDT->Hour >= 3u)
      {
        *pSummerFlag = False;
      }
    }
    // if the last Sunday in October is over:
    else if ((pDT->Day + (DATE_TIME_BASE_TYPE)((DATE_TIME_BASE_TYPE) Saturday - pDT->DayOfWeek)) >= 31u)
    {
      *pSummerFlag = False;
    }
    else
    { /* do nothing */ }
  }
  else if ((pDT->Mon > (DATE_TIME_BASE_TYPE) October) || (pDT->Mon < (DATE_TIME_BASE_TYPE) March))
  {
    *pSummerFlag = False;
  }
  else if (pDT->Mon == (DATE_TIME_BASE_TYPE) March)
  {
    // if the last Sunday in March hasn't been reached yet:
    if ((pDT->Day + (DATE_TIME_BASE_TYPE)((DATE_TIME_BASE_TYPE) Saturday - pDT->DayOfWeek)) < 31u)
    {
      *pSummerFlag = False;
    }
    // if the last Sunday in March is right now:
    else if (pDT->DayOfWeek == (DATE_TIME_BASE_TYPE) Sunday)
    {
      if (pDT->Hour < 2u)
      {
        *pSummerFlag = False;
      }
    }
    else
    { /* do nothing */ }
  }
  else
  { /* do nothing */ }

  // time shift:
  if (*pSummerFlag == False)
  {
    pDT->Hour--;
    nRetVal = True;
  }

  return nRetVal;
}

/**
 * @brief Checks, whether it is necessery to switch from winter to summer time.
 * @return True when the time has been shifted.
 */
static Bool switchToSummerTime(T_DATE_TIME *pDT, Bool *pSummerFlag)
{
  Bool nRetVal = False;

  if (pDT->Mon == (DATE_TIME_BASE_TYPE) March)
  {
    // if the last Sunday in March is right now:
    if ((pDT->Day > 24u) && (pDT->DayOfWeek == (DATE_TIME_BASE_TYPE) Sunday))
    {
      if (pDT->Hour >= 2u)
      {
        *pSummerFlag = True;
      }
    }
    // if the last Sunday in March is over:
    else if ((pDT->Day + (DATE_TIME_BASE_TYPE)((DATE_TIME_BASE_TYPE) Saturday - pDT->DayOfWeek)) >= 31u)
    {
      *pSummerFlag = True;
    }
    else
    { /* do nothing */ }
  }
  else if ((pDT->Mon > (DATE_TIME_BASE_TYPE) March) && (pDT->Mon < (DATE_TIME_BASE_TYPE) October))
  {
    *pSummerFlag = True;
  }
  else if (pDT->Mon == (DATE_TIME_BASE_TYPE) October)
  {
    // if the last Sunday in October hasn't been reached yet:
    if ((pDT->Day + (DATE_TIME_BASE_TYPE)((DATE_TIME_BASE_TYPE) Saturday - pDT->DayOfWeek)) < 31u)
    {
      *pSummerFlag = True;
    }
    // if the last Sunday in October is right now:
    else if (pDT->DayOfWeek == (DATE_TIME_BASE_TYPE) Sunday)
    {
      if (pDT->Hour < 2u)
      {
        *pSummerFlag = True;
      }
    }
    else
    { /* do nothing */ }
  }
  else
  { /* do nothing */ }

  // time shift:
  if (*pSummerFlag == True)
  {
    pDT->Hour++;
    nRetVal = True;
  }

  return nRetVal;
}

