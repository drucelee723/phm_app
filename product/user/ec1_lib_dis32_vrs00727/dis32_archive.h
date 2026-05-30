/**
 * @file
 * @brief               DIS32 archive
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_archive_var.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @authors             jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 * @updated             10.5.11-19.11.13
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#ifndef DIS32_ARCHIVE_H
#define DIS32_ARCHIVE_H

#include "dis32_def.h"
#include "ec1_lib_glib_vrs00736/rtc/rtc.h"
#include "ec1_lib_types_vrs00715.h"

#include "dis32.h"
#include "dis32_sampling.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

#define __MRAM_DIS32_SECTION__    
#define __SDRAM_DIS32_SECTION__   
#define __RAM_DIS32_SECTION__    

#define Q_ATTACH_SAMPLES        1       /**< Internal flag: attach samples to current event. */
#define Q_ATTACH_VARIABLES      2       /**< Internal flag: attach list of values to current event. */

#define Q_ARCHIVE_LOCKED        1       /**< Internal flag: archive is temporarily locked */
#define Q_ARCHIVE_EV_VARIABLES  2       /**< Internal flag: current event has an attachment of type "variables" */
#define Q_ARCHIVE_EV_SAMPLES    4       /**< Internal flag: current event has an attachment of type "samples" */

#define Q_SAMPLES_ANYTIME       1       /**< Flag: save samples to any event */
#define Q_VARLIST_ANYTIME       2       /**< Flag: attach a list of variables to any event */

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
#define Q_DIS32_VALID_FLAG      (0xC3A55A3C)

#define Q_DIS32_EVENT_NONE       0x0000      //event attribute - idle(initial status)
#define Q_DIS32_EVENT_RISE       0xFFFF      //event attribute - new arised in sram
#define Q_DIS32_EVENT_FLAG1      0x0001      //event attribute - new arised in sram
#define Q_DIS32_EVENT_FLAG2      0x0002      //event attribute - new arised in sram

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

/**
 * @brief Structure describing one event (of events archive).
 */
typedef struct
{
  U16 nNumber;                         /**< Event number */
  U16 nHours;                          /**< Time of operation (hours) */
  U32 pSamples;                        /**< Pointer to samples (U32) */
  U32 pVarList;                        /**< Pointer to list of values of selected variables (U32) */
  T_DATE_TIME tTime;                   /**< Date and time information */
  U16 nErr1[4];                        /**< Error status words */
  U16 nWar1[3];                        /**< Warning status words */
  U16 nInf1[1];                        /**< Information status word */
  U16 nErr2[2];                        /**< Error status words */
  U16 nWar2[1];                        /**< Warning status word */
  U16 nInf2[1];                        /**< Information status word */
  U16 nWar3[2];                        /**< Warning status words */
  U16 bEveAttr;
  U16 nCrc;
} T_DIS_EVENTS_ARCHIVE;

/**
 * @brief Structure describing one copy of samples in a sampling archive.
 */
typedef struct
{
  T_DIS_SAMPLING_INFO tDisSamplingInfo; /**< Structure with information about sampling. */
  U32 aBuff[Q_DIS_SAMPL_BUFF_SIZE_U32]; /**< Copy of samples. */
  T_DIS_SAMPLING tDisSampling;          /**< Information about sampled variables. */
  U8 reserve[512 - (sizeof(T_DIS_SAMPLING_INFO) + Q_DIS_SAMPL_BUFF_SIZE_U32 * sizeof(U32) + sizeof(T_DIS_SAMPLING) + 2U) % 512];
  U16 nCrc;
} T_DIS_SAMPLES_ARCHIVE;

/**
 * @brief Structure describing one copy of values in an archive of values.
 */

//make sure align with Dword
typedef struct
{
  I32 nValue[Q_DIS_N_VAR];             /**< Values. */
  U16 reserve;
  U16 nCrc;
} T_DIS_VARLIST_ARCHIVE;

/**
 * @brief Structure for accessing particular bits of status words.
 */
typedef struct
{
#if (BYTE_ORDER == BIG_ENDIAN)
  U16 fBit15 : 1;
  U16 fBit14 : 1;
  U16 fBit13 : 1;
  U16 fBit12 : 1;
  U16 fBit11 : 1;
  U16 fBit10 : 1;
  U16 fBit9  : 1;
  U16 fBit8  : 1;
  U16 fBit7  : 1;
  U16 fBit6  : 1;
  U16 fBit5  : 1;
  U16 fBit4  : 1;
  U16 fBit3  : 1;
  U16 fBit2  : 1;
  U16 fBit1  : 1;
  U16 fBit0  : 1;
#else
  U16 fBit0  : 1;
  U16 fBit1  : 1;
  U16 fBit2  : 1;
  U16 fBit3  : 1;
  U16 fBit4  : 1;
  U16 fBit5  : 1;
  U16 fBit6  : 1;
  U16 fBit7  : 1;
  U16 fBit8  : 1;
  U16 fBit9  : 1;
  U16 fBit10 : 1;
  U16 fBit11 : 1;
  U16 fBit12 : 1;
  U16 fBit13 : 1;
  U16 fBit14 : 1;
  U16 fBit15 : 1;
#endif
} T_DIS_STATUS_BITS;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

// Events flags:
extern volatile U16  fErrFlag;
extern volatile U16  fErrQuit;
extern volatile U16  nErrorNum;
extern volatile U16  nErrorTestNum;
extern volatile U16  nWarningNum;
extern volatile U16  nInfomationNum;
extern volatile U16  nErrF1;
extern volatile U16  nErrF2;
extern volatile U16  nErrF3;
extern volatile U16  nErrF4;
extern volatile U16  nErrF5;
extern volatile U16  nErrF6;
extern volatile U16  nWarF1;
extern volatile U16  nWarF2;
extern volatile U16  nWarF3;
extern volatile U16  nWarF4;
extern volatile U16  nWarF5;
extern volatile U16  nWarF6;
extern volatile U16  nInfF1;
extern volatile U16  nInfF2;

// Events safe flags:
extern volatile U16  nErrF1Mem;
extern volatile U16  nErrF2Mem;
extern volatile U16  nErrF3Mem;
extern volatile U16  nErrF4Mem;
extern volatile U16  nErrF5Mem;
extern volatile U16  nErrF6Mem;
extern volatile U16  nWarF1Mem;
extern volatile U16  nWarF2Mem;
extern volatile U16  nWarF3Mem;
extern volatile U16  nWarF4Mem;
extern volatile U16  nWarF5Mem;
extern volatile U16  nWarF6Mem;
extern volatile U16  nInfF1Mem;
extern volatile U16  nInfF2Mem;

// Archive index:
extern U32  nDISEventIndex;           /**< Index of current event from 0 to Q_DIS_N_EVENTS */
extern U32  nDISEventTotalIndex;      /**< Index of current event from 0 to 0xFFFFFFFF */
extern U16  nDISEventNewIndex;        /**< flag when events reach  Q_DIS_N_EVENTS*/

extern U32  nDISSampleIndex;          /**< Index of current sample from 0 to Q_DIS_N_SAMPLES */
extern U32  nDISSampleTotalIndex;     /**< Index of current sample from 0 to 0xFFFFFFFF */
extern U16  nDISSampleNewIndex;       /**< flag when sample reach  Q_DIS_N_SAMPLES*/

extern U32  nDISVarListIndex;         /**< Index of current varlist from 0 to Q_DIS_N_VARLIST */
extern U32  nDISVarListTotalIndex;    /**< Index of current varlist from 0 to 0xFFFFFFFF */
extern U16  nDISVarListNewIndex;      /**< flag when varlist reach  Q_DIS_N_VARLIST*/

// DIS configuration:
extern U16  nDISOptions;     /**< Configuration of DIS32 */
// bit 0: enables saving of samples for all events without exception
// bit 1: enables saving of attachements for all events without exception

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------
extern const U16 nDISArchEventSize;
extern const U32 nDISArchSampleSize;
extern const U16 nDISArchVarListSize;

extern U16 nDisSampleCopyInProgress; ///< Internal flag: samples are being copied from sampling buffer to an archive

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
//T_DIS_EVENTS_ARCHIVE* dis32GetEvent(U32 nIndex);
#if defined(Q_DIS_SD_ENABLED)
void dis32NvmemClear(void);
#endif

#endif

