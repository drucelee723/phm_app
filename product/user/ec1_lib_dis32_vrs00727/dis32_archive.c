/**
 * @file
 * @brief               DIS32 archive
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_archive.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @authors             jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 *
 * @updated             10.5.11-11.9.13
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------
#include <string.h>
#include <limits.h>

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------

#include "ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "ec1_lib_glib_vrs00736/rtc/rtc.h"
#include "dis32_archive.h"
#if defined(Q_DIS_NVMEM_ENABLED)
#include "dis32_archive_nvm.h"
#else
#if defined(DIS32_FAT)
#include "dis32_archive_fat.h"
#endif
#include "dis32_archive_ram.h"
#endif

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

#define DWORD_FLAG     (4)              /**< size of 32-bit variable on most processors */
#define WORD_FLAG      (2)              /**< size of 16-bit variable on most processors */
#define BYTE_FLAG      (1)              /**< size of 8-bit variable on most processors */

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------
//Set additional conditions:
#if !defined(M_DIS_ADD_CONDITIONS)
#define M_DIS_ADD_CONDITIONS /*&& fRTCInitOk*/
#endif

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------
/*lint --e{528} not in the RAM*/

Q_DIS_VAR_INIT
Q_DIS_DIAG_INIT

/**
 * @brief Space (number of items) of an archive of events.
 */
const I16 nDISArchEventNum   = Q_DIS_N_EVENTS;
/**
 * @brief Size of one record of an archive of events.
 */
const U16 nDISArchEventSize  = sizeof(T_DIS_EVENTS_ARCHIVE);  //no use

/**
 * @brief Space (number of items) of an archive of samples.
 */
const I16 nDISArchSampleNum   = Q_DIS_N_SAMPLES + 1u;
/**
 * @brief Size of one record of an archive of samples.
 */
const U32 nDISArchSampleSize  = sizeof(T_DIS_SAMPLES_ARCHIVE);  // no use
/**
 * @brief Space (number of items) of an archive of values.
 */
const I16 nDISArchVarListNum  = Q_DIS_N_VARLIST;
/**
 * @brief Size of one record of an archive of values.
 */
const U16 nDISArchVarListSize = sizeof(T_DIS_VARLIST_ARCHIVE);
/**
 * @brief Number of items in one record of an archive of values.
 */
const I16 nDISVarListItemNum     = Q_DIS_N_VAR;
/**
 * @brief Number of variables in a diagnostic record.
 */
const I16 nDISDiagItemNum    = SIZEOF_ARRAY(nDISDiagInit);

volatile U16  fErrFlag;       /**< Fatal error status word */
volatile U16  fErrQuit;       /**< Fatal error clear status word */
volatile U16  nErrorNum;        /**< Number of error. */
volatile U16  nErrorTestNum;    /**< Number of error. */
volatile U16  nWarningNum;      /**< Number of warning. */
volatile U16  nInfomationNum;         /**< Number of informational event. */
volatile U16  nErrF1;         /**< Error flag 1 */
volatile U16  nErrF2;         /**< Error flag 2 */
volatile U16  nErrF3;         /**< Error flag 3 */
volatile U16  nErrF4;         /**< Error flag 4 */
volatile U16  nErrF5;         /**< Error flag 5 */
volatile U16  nErrF6;         /**< Error flag 6 */
volatile U16  nWarF1;         /**< Warning flag 1 */
volatile U16  nWarF2;         /**< Warning flag 2 */
volatile U16  nWarF3;         /**< Warning flag 3 */
volatile U16  nWarF4;         /**< Warning flag 4 */
volatile U16  nWarF5;         /**< Warning flag 5 */
volatile U16  nWarF6;         /**< Warning flag 6 */
volatile U16  nInfF1;         /**< Information flag 1 */
volatile U16  nInfF2;         /**< Information flag 1 */

U16 nDISOptions;            /**< Configuration of DIS32 */
// bit 0: enables saving of samples for all events without exception
// bit 1: enables saving of varlist for all events without exception
U16 nNewEventRise2th;
U16 nEventNotSaved1;
U16 nEventNotSaved2;
//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

       U16 nDisSampleCopyInProgress; ///< Internal flag: samples are being copied from sampling buffer to an archive
static U16 nDisJustStarted;    ///< Internal flag for detection of events that exist from the start of control unit

// Auxiliary variables:
static U16 fDISPomFlags;    /**< Internal flags of DIS32 */
// bit 0: Temporarily locks the archive
// bit 1: Current event has an attachment of type "variables"
static U16 fDISPomFlags2rd;

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------
static T_DIS_VAR_INIT nDISVar[Q_DIS_N_VAR];

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------
/*lint --e{528} not in the RAM*/
static void dis32CopySamples(void);

static T_DIS_VARLIST_ARCHIVE*  dis32SaveValuesDirect(T_DIS_VARLIST_ARCHIVE *pValArchive);
static void dis32SaveMemFlagsDirect(void);
#if (defined FAT && defined EVENT_FAT)
extern void event_prev_errflag_save(U16 eveIdx);
#endif

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Check if there is event need to be saved.
 * @param[out] Bool   If no event need to save, is True.
 */
Bool dis32AllEventSaved(void)
{
  Bool bRet = True;

  if (nInfF1 != nInfF1Mem || nInfF2 != nInfF2Mem)
  {
    if ((nInfF1 | nInfF1Mem) != nInfF1Mem || (nInfF2 | nInfF2Mem) != nInfF2Mem)
    {
      bRet = False;
    }
  }

  if (nWarF1 != nWarF1Mem || nWarF2 != nWarF2Mem || nWarF3 != nWarF3Mem ||
      nWarF4 != nWarF4Mem || nWarF5 != nWarF5Mem || nWarF6 != nWarF6Mem)
  {
    if ((nWarF1 | nWarF1Mem) != nWarF1Mem || (nWarF2 | nWarF2Mem) != nWarF2Mem || (nWarF3 | nWarF3Mem) != nWarF3Mem ||
        (nWarF4 | nWarF4Mem) != nWarF4Mem || (nWarF5 | nWarF5Mem) != nWarF5Mem || (nWarF6 | nWarF6Mem) != nWarF6Mem)
    {
      bRet = False;
    }
  }

  if (nErrF1 != nErrF1Mem || nErrF2 != nErrF2Mem || nErrF3 != nErrF3Mem ||
      nErrF4 != nErrF4Mem || nErrF5 != nErrF5Mem || nErrF6 != nErrF6Mem)
  {
    if ((nErrF1 | nErrF1Mem) != nErrF1Mem || (nErrF2 | nErrF2Mem) != nErrF2Mem || (nErrF3 | nErrF3Mem) != nErrF3Mem ||
        (nErrF4 | nErrF4Mem) != nErrF4Mem || (nErrF5 | nErrF5Mem) != nErrF5Mem || (nErrF6 | nErrF6Mem) != nErrF6Mem)
    {
      bRet = False;
    }
  }

  return bRet;
}

/**
 * @brief Starts saving of events
 * @param[in] nHours Operating time of control unit in hours.
 */
void dis32EventServiceStart(U16 nHours)
{
  U16 nEventType = 0;
  U16 nEventNum = 0;
  U16 nEventAttachement = 0;

  if (dis32EventsSaveEnabled()
/*      && (nDisSampleCopyInProgress == 0)*/
      && ((fDISPomFlags & Q_ARCHIVE_LOCKED) == 0)
      M_DIS_ADD_CONDITIONS)
  {
    // Begining/end of a remark (lowest priority):
    if (nInfF1 != nInfF1Mem || nInfF2 != nInfF2Mem)
    {
      nEventType = 121;//InfF Disappear

      if (nInfomationNum)
      {
        nEventNum = nInfomationNum & U8_MAX;
      }

      // if a new remarkable event occured:
      if ((nInfF1 | nInfF1Mem) != nInfF1Mem || (nInfF2 | nInfF2Mem) != nInfF2Mem)
      {
        nEventType = 21;//InfF Arise
        nEventAttachement = 1; //need save attachment
      }
    }

    // Begining/end of a warning (medium priority):
    if (nWarF1 != nWarF1Mem || nWarF2 != nWarF2Mem || nWarF3 != nWarF3Mem ||
        nWarF4 != nWarF4Mem || nWarF5 != nWarF5Mem || nWarF6 != nWarF6Mem)
    {
      if (nEventType == 0 || nEventType > 100) //No new Info arise Or Info disappear
      {
        nEventType = 111;  //WarF disappear
      }

      if (nWarningNum)
      {
        nEventNum = nWarningNum & U8_MAX;
      }

      // if a new warning emerged:
      if ((nWarF1 | nWarF1Mem) != nWarF1Mem || (nWarF2 | nWarF2Mem) != nWarF2Mem || (nWarF3 | nWarF3Mem) != nWarF3Mem ||
          (nWarF4 | nWarF4Mem) != nWarF4Mem || (nWarF5 | nWarF5Mem) != nWarF5Mem || (nWarF6 | nWarF6Mem) != nWarF6Mem)
      {
        nEventType = 11;//WarF Arise
        nEventAttachement = 1; //need save attachment
      }
    }

    // Begining/end of an error (highest priority):
    if (nErrF1 != nErrF1Mem || nErrF2 != nErrF2Mem || nErrF3 != nErrF3Mem ||
        nErrF4 != nErrF4Mem || nErrF5 != nErrF5Mem || nErrF6 != nErrF6Mem)
    {
      if (nEventType == 0 || nEventType > 100) //No new WarF arise Or WarF disappear
      {
        if (nDisJustStarted == 1)
        {
          nEventType = 102;
        }
        else
        {
          nEventType = 101;
        }
      }

      if (nErrorNum)
      {
        nEventNum = nErrorNum & U8_MAX;
      }

      if ((nErrF1 | nErrF1Mem) != nErrF1Mem || (nErrF2 | nErrF2Mem) != nErrF2Mem || (nErrF3 | nErrF3Mem) != nErrF3Mem ||
          (nErrF4 | nErrF4Mem) != nErrF4Mem || (nErrF5 | nErrF5Mem) != nErrF5Mem || (nErrF6 | nErrF6Mem) != nErrF6Mem)
      {
        if (nDisJustStarted == 1)
        {
          nEventType = 1;
        }
        else
        {
          nEventType = 2;
        }

        nEventAttachement = 1;
      }
    }

    if (nEventType)
    {
      // Test attachement masks:
      if (nEventAttachement)
      {
        nEventAttachement = 0;

        if (nDISOptions & Q_SAMPLES_ANYTIME ||
            Q_DIS_SAMPLES_ERRF1 & (nErrF1 & (nErrF1 ^ nErrF1Mem)) ||
            Q_DIS_SAMPLES_ERRF2 & (nErrF2 & (nErrF2 ^ nErrF2Mem)) ||
            Q_DIS_SAMPLES_ERRF3 & (nErrF3 & (nErrF3 ^ nErrF3Mem)) ||
            Q_DIS_SAMPLES_ERRF4 & (nErrF4 & (nErrF4 ^ nErrF4Mem)) ||
            Q_DIS_SAMPLES_ERRF5 & (nErrF5 & (nErrF5 ^ nErrF5Mem)) ||
            Q_DIS_SAMPLES_ERRF6 & (nErrF6 & (nErrF6 ^ nErrF6Mem)) ||
            Q_DIS_SAMPLES_WARF1 & (nWarF1 & (nWarF1 ^ nWarF1Mem)) ||
            Q_DIS_SAMPLES_WARF2 & (nWarF2 & (nWarF2 ^ nWarF2Mem)) ||
            Q_DIS_SAMPLES_WARF3 & (nWarF3 & (nWarF3 ^ nWarF3Mem)) ||
            Q_DIS_SAMPLES_WARF4 & (nWarF4 & (nWarF4 ^ nWarF4Mem)) ||
            Q_DIS_SAMPLES_WARF5 & (nWarF5 & (nWarF5 ^ nWarF5Mem)) ||
            Q_DIS_SAMPLES_WARF6 & (nWarF6 & (nWarF6 ^ nWarF6Mem)) ||
            Q_DIS_SAMPLES_INFF1 & (nInfF1 & (nInfF1 ^ nInfF1Mem)) ||
            Q_DIS_SAMPLES_INFF2 & (nInfF2 & (nInfF2 ^ nInfF2Mem)))
        {
          nEventAttachement |= Q_ATTACH_SAMPLES;
        }

        if (nDISOptions & Q_VARLIST_ANYTIME ||
            Q_DIS_VARIABLES_ERRF1 & (nErrF1 & (nErrF1 ^ nErrF1Mem)) ||
            Q_DIS_VARIABLES_ERRF2 & (nErrF2 & (nErrF2 ^ nErrF2Mem)) ||
            Q_DIS_VARIABLES_ERRF3 & (nErrF3 & (nErrF3 ^ nErrF3Mem)) ||
            Q_DIS_VARIABLES_ERRF4 & (nErrF4 & (nErrF4 ^ nErrF4Mem)) ||
            Q_DIS_VARIABLES_ERRF5 & (nErrF5 & (nErrF5 ^ nErrF5Mem)) ||
            Q_DIS_VARIABLES_ERRF6 & (nErrF6 & (nErrF6 ^ nErrF6Mem)) ||
            Q_DIS_VARIABLES_WARF1 & (nWarF1 & (nWarF1 ^ nWarF1Mem)) ||
            Q_DIS_VARIABLES_WARF2 & (nWarF2 & (nWarF2 ^ nWarF2Mem)) ||
            Q_DIS_VARIABLES_WARF3 & (nWarF3 & (nWarF3 ^ nWarF3Mem)) ||
            Q_DIS_VARIABLES_WARF4 & (nWarF4 & (nWarF4 ^ nWarF4Mem)) ||
            Q_DIS_VARIABLES_WARF5 & (nWarF5 & (nWarF5 ^ nWarF5Mem)) ||
            Q_DIS_VARIABLES_WARF6 & (nWarF6 & (nWarF6 ^ nWarF6Mem)) ||
            Q_DIS_VARIABLES_INFF1 & (nInfF1 & (nInfF1 ^ nInfF1Mem)) ||
            Q_DIS_VARIABLES_INFF2 & (nInfF2 & (nInfF2 ^ nInfF2Mem)))
        {
          nEventAttachement |= Q_ATTACH_VARIABLES;
        }
      }

      // Generate event:
      if (nDisSampleCopyInProgress == 1)
      {
        nNewEventRise2th++;
        //event arised in overlap not have samples.
        nEventAttachement &= ~Q_ATTACH_SAMPLES;
      }
      
      dis32SaveEvent(nEventType - 1, nEventNum, nEventAttachement, nHours);
    }

    nDisJustStarted = 0;
  }
}

/**
 * @brief Accomplishes saving of events.
 */
void dis32EventServiceFinish(void)
{
  if (nDisSampleCopyInProgress != 0)
  {
    // Attachment type of graph
    dis32CopySamples();
    
    // Re-start saving graph
    nDISSampleStop = 0;
    nDisSampleCopyInProgress = 0;      
  }
}

/**
 * @brief Reinitalizes archives - clears all archives.
 */
void dis32ArchiveMemFlagsClear(void)
{
  nErrF1Mem = nErrF2Mem = nErrF3Mem = nErrF4Mem = nErrF5Mem = nErrF6Mem = 0;
  nWarF1Mem = nWarF2Mem = nWarF3Mem = nWarF4Mem = nWarF5Mem = nWarF6Mem = 0;
  nInfF1Mem = nInfF2Mem = 0;
}

void dis32ArchiveClear(void)
{
  U16 nI;

  fDISPomFlags |= Q_ARCHIVE_LOCKED;

  dis32ResetEventPtr();
  dis32ResetSamplePtr();
  dis32ResetValuesPtr();
  
  dis32SetArchiveClear();

  memset( nDISArchEvent, 0, sizeof(nDISArchEvent));
// update new buffer to pointer for sampling
  memset(nDISArchSample[0].aBuff,  0, sizeof(nDISArchSample[0].aBuff));

  dis32SamplingFastReinit();

  for (nI = 0; nI < SIZEOF_ARRAY(nDISArchSample); nI++)
  {
    nDISArchSample[nI].tDisSampling = DIS_Sampling;
#ifdef CPUTYPE_ARM_R4_WORKAROUND_DEVICE_B064
    memcpy(&(nDISArchSample[nI].tDisSamplingInfo), &DIS_SamplingHead, sizeof(DIS_SamplingHead));
#else
    nDISArchSample[nI].tDisSamplingInfo = DIS_SamplingHead;
#endif
  }

  DIS_SamlingBuffStart = (U32)(nDISArchSample[0].aBuff);
  // At the beginning of device, the current buffer should be clear once.
  memset((U8 *)nDISArchSample[0].aBuff, 0, sizeof(nDISArchSample[0].aBuff));


  dis32ArchiveMemFlagsClear();

#ifdef Q_DIS_SD_ENABLED
  dis32NvmemClear();
#endif
  fDISPomFlags &= ~Q_ARCHIVE_LOCKED;
}


/**
 * @brief Initializes internal variables - call this function when control unit is started.
 */
void dis32ArchiveInit(void)
{
  printf("%s[%d]\n", __func__, __LINE__);
  U16 nI;
#ifdef Q_DIS_SD_ENABLED
  nNvmemInitOk = 0;
#endif
  nDISEventNewIndex      = 0;
  nDISEventIndex         = 0;
  nDISEventTotalIndex    = 0;
  
  nDISSampleIndex        = 0;
  nDISSampleNewIndex     = 0;
  nDISSampleTotalIndex   = 0;
  
  nDISVarListNewIndex    = 0;
  nDISVarListIndex       = 0;
  nDISVarListTotalIndex  = 0;
    
  memset( nDISArchEvent, 0, sizeof(nDISArchEvent));

  dis32SamplingFastReinit();

  for (nI = 0; nI < SIZEOF_ARRAY(nDISArchSample); nI++)
  {
    nDISArchSample[nI].tDisSampling = DIS_Sampling;
    memcpy(&(nDISArchSample[nI].tDisSamplingInfo), &DIS_SamplingHead, sizeof(DIS_SamplingHead));
  }

  DIS_SamlingBuffStart = (U32)(nDISArchSample[0].aBuff);
  // At the beginning of device, the current buffer should be clear once.
  memset((U8 *)nDISArchSample[0].aBuff, 0, sizeof(nDISArchSample[0].aBuff));

  // Internal variables init:
  nDisSampleCopyInProgress = 0;
  nDisJustStarted = 1;

  nDISOptions  = 0;
  fDISPomFlags = 0;
  fDISPomFlags2rd = 0;
  nNewEventRise2th = 0;
  nEventNotSaved1 = 0;
  nEventNotSaved2 = 0;
  
  // Events flags init:
  nErrorTestNum = 0;
  nErrorNum = nWarningNum = nInfomationNum = 0;
  fErrQuit = 0;
  fErrFlag = 0;
  nErrF1 = nErrF2 = nErrF3 = nErrF4 = nErrF5 = nErrF6 = 0;
  nWarF1 = nWarF2 = nWarF3 = nWarF4 = nWarF5 = nWarF6 = 0;
  nInfF1 = nInfF2 = 0;
  
  nErrF1Mem = nErrF2Mem = nErrF3Mem = nErrF4Mem = nErrF5Mem = nErrF6Mem = 0;
  nWarF1Mem = nWarF2Mem = nWarF3Mem = nWarF4Mem = nWarF5Mem = nWarF6Mem = 0;
  nInfF1Mem = nInfF2Mem = 0;
  
  dis32SetInit();

  for (nI = 0; nI < SIZEOF_ARRAY(aDISVarInit); nI++)
  {
    if ((aDISVarInit[nI].nAddress == 0) || (aDISVarInit[nI].nSize == 0))
    {
      nDISVar[nI].nAddress = 0;
      nDISVar[nI].nSize    = 0;
    }
    else
    {
      nDISVar[nI].nAddress = aDISVarInit[nI].nAddress;
      nDISVar[nI].nSize    = aDISVarInit[nI].nSize;
    }
  }
}


/**
 * @brief Saves an event to the archive of events
 * @param[in] nEvent   Number of event.
 * @param[in] nIdent   Identification of event.
 * @param[in] nOptions Flag - informs whether to save samples and/or values.
 * @param[in] nHours   Operating time of control unit in hours.
 */
void dis32SaveEvent(U16 nEvent, U16 nIdent, U16 nOptions, U16 nHours)
{
  T_DIS_EVENTS_ARCHIVE  *pEventArchive;
  T_DIS_VARLIST_ARCHIVE *pValArchive;

  pEventArchive = dis32GetEventPtr(nDISEventIndex);
  
  if((pEventArchive->bEveAttr & Q_DIS32_EVENT_FLAG1) != 0)
  {
    nEventNotSaved1++;
  }
  
  if((pEventArchive->bEveAttr & Q_DIS32_EVENT_FLAG2) != 0)
  {
    nEventNotSaved2++;
  }

  //Actual event record:
  pEventArchive->nNumber = ((nEvent & U8_MAX) << 8) | (nIdent & U8_MAX);

  pEventArchive->nErr1[0] = nErrF1;
  pEventArchive->nErr1[1] = nErrF2;
  pEventArchive->nErr1[2] = nErrF3;
  pEventArchive->nErr1[3] = nErrF4;
  pEventArchive->nErr2[0] = nErrF5;
  pEventArchive->nErr2[1] = nErrF6;

  pEventArchive->nWar1[0] = nWarF1;
  pEventArchive->nWar1[1] = nWarF2;
  pEventArchive->nWar1[2] = nWarF3;
  pEventArchive->nWar2[0] = nWarF4;
  pEventArchive->nWar3[0] = nWarF5;
  pEventArchive->nWar3[1] = nWarF6;

  pEventArchive->nInf1[0] = nInfF1;
  pEventArchive->nInf2[0] = nInfF2;

  pEventArchive->nHours = nHours;

  pEventArchive->pSamples = 0;
  pEventArchive->pVarList = 0;

//  pEventArchive->nSampleOverlapOffsetStart = (U16)((rtos_realTimer >> 8) / 20);
//  pEventArchive->nSampleOverlapOffset = 0;

  //Real date time record:
  pEventArchive->tTime.Year = RealTimeAct_T.Year;
  pEventArchive->tTime.Mon  = RealTimeAct_T.Mon;
  pEventArchive->tTime.Day  = RealTimeAct_T.Day;
  pEventArchive->tTime.Hour = RealTimeAct_T.Hour;
  pEventArchive->tTime.Min  = RealTimeAct_T.Min;
  pEventArchive->tTime.Sec  = RealTimeAct_T.Sec;
  

  dis32SaveMemFlagsDirect();
  
#if (defined FAT && defined EVENT_FAT)
  event_prev_errflag_save(nDISEventIndex);
#endif  

  if((nOptions & Q_ATTACH_SAMPLES) != Q_ATTACH_SAMPLES)
  {
    pEventArchive->bEveAttr = Q_DIS32_EVENT_RISE;
  }
     
  //Attachment record:
  if (nOptions & Q_ATTACH_VARIABLES)           // Varlist attachment
  {    
    pValArchive = dis32GetValuesPtr(nDISVarListIndex);
    dis32SaveValuesDirect(pValArchive);
    pEventArchive->pVarList = (U32)pValArchive;
    dis32NextValuesPtr();
  }

  if (nOptions & Q_ATTACH_SAMPLES)             // Graphics sample attachment
  {
    nDisSampleCopyInProgress = 1;
    nDISSampleStop = 1;
    dis32SetCurrSampleEventPtr(pEventArchive);
  }
  

  // Finish the recording, if the event has no attachment (otherwise, it will be saved as soon as the sampling overlap is reached):
  dis32NextEventPtr();
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Saves values of predefined variables to a temporary archive.
 */
static T_DIS_VARLIST_ARCHIVE* dis32SaveValuesDirect(T_DIS_VARLIST_ARCHIVE *pValArchive)
{
  U16 nI;
  U32 nValue;
  I32 *pData;
  const T_DIS_VAR_INIT *pValue;

  // Internal pointers:
  pData  = pValArchive->nValue;
  pValue = nDISVar;

  // Copy archive:
  for (nI = 0; nI < SIZEOF_ARRAY(nDISVar); nI++)
  {
    if ((pValue->nSize == 0) || (pValue->nAddress == 0))
    {
      continue;
    }

    switch (pValue->nSize & (DWORD_FLAG | WORD_FLAG | BYTE_FLAG))
    {
      case DWORD_FLAG:
        nValue = *((U32 *) pValue->nAddress);
        break;
#if (CHAR_BIT == 16)

      default:
#endif
      case WORD_FLAG:
        nValue = *((U16 *) pValue->nAddress);
        break;
#if (CHAR_BIT == 8)

      default:
        nValue = *((U8 *) pValue->nAddress);
        break;
#endif
    }

    *pData++ = (I32)nValue;
    pValue++;
  }

  return pValArchive;
}

/**
 * @brief Saves samples to an archive.
 */
static void dis32CopySamples(void)
{
  T_DIS_SAMPLES_ARCHIVE *pSamplesArchive;
  T_DIS_EVENTS_ARCHIVE  *pEventArchive;
  // T_DIS_EVENTS_ARCHIVE *p2rdEventArchive;

  // Internal pointer:
  pSamplesArchive = dis32GetSamplePtr(nDISSampleIndex);

  pSamplesArchive->tDisSamplingInfo.nSamplesIndex = DIS_SamplingHead.nSamplesIndex;
  pSamplesArchive->tDisSamplingInfo.nOverLap = DIS_SamplingHead.nOverLap + nSamplingOverlapOffset - 1u;
  // Archive:
  pEventArchive = dis32GetCurrSampleEventPtr();
  pEventArchive->bEveAttr = Q_DIS32_EVENT_RISE;
  pEventArchive->pSamples = (U32)pSamplesArchive;
  // save current event address into sampling info, for unattach sampling buffer
  pSamplesArchive->tDisSamplingInfo.nEventAddr = (U32)pEventArchive;//dis32GetEventPtr(nDISEventIndex);

  dis32NextSamplePtr();

  DIS_SamplingHead.nSamplesIndex = 0;

  U16 nI1_u16;

  for (nI1_u16 = 0; nI1_u16 < Q_DIS_N_PM; nI1_u16++)
  {
    DIS_aIndexInternal[nI1_u16] = 0;
  }
  // update new buffer to pointer for sampling
  pSamplesArchive = dis32GetSamplePtr(nDISSampleIndex);
  DIS_SamlingBuffStart = (U32)pSamplesArchive->aBuff;
  bOverLapDlyToBufEnd = 1;
  nSamplingOverlapOffset = 0;
}

static void dis32SaveMemFlagsDirect(void)
{
  nErrF1Mem    = nErrF1;
  nErrF2Mem    = nErrF2;
  nErrF3Mem    = nErrF3;
  nErrF4Mem    = nErrF4;
  nErrF5Mem    = nErrF5;
  nErrF6Mem    = nErrF6;

  nWarF1Mem    = nWarF1;
  nWarF2Mem    = nWarF2;
  nWarF3Mem    = nWarF3;
  nWarF4Mem    = nWarF4;
  nWarF5Mem    = nWarF5;
  nWarF6Mem    = nWarF6;

  nInfF1Mem    = nInfF1;
  nInfF2Mem    = nInfF2;
}

