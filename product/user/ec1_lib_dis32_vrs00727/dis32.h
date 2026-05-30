/**
 * @file
 * @brief               Header file for DIS32 library.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @authors             jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 * @updated             10-11.5.11
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#ifndef DIS32_H
#define DIS32_H

#include "ec1_lib_types_vrs00715.h"
#include "dis32_def.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

/**
 * @brief Macro that counts number of items in an array.
 */
#define SIZEOF_ARRAY(x) (sizeof(x) / sizeof(x[0]))

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

/**
 * Structure describing size and address of a variable.
 */
typedef struct
{
  U32 nAddress;                 /**< Address of a variable */
  U16 nSize;                    /**< Size of variable as a number of 8-bit bytes */
} T_DIS_VAR_INIT;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

void dis32SamplingFast(void);
void dis32SamplingSlow(void);
void dis32SamplingInit(void);
void dis32SamplingSanityCheck(void);

void dis32ChartRec(U16 nPeriod);
void dis32ChartRecInit(void);

void dis32ArchiveInit(void);
void dis32ArchiveClear(void);
void dis32ArchiveMemFlagsClear(void);
void dis32EventServiceStart(U16 nHours);
void dis32EventServiceFinish(void);
void dis32SaveEvent(U16 nEvent, U16 nIdent, U16 nOptions, U16 nHours);
void dis32SaveEvent2th(U16 nEvent, U16 nIdent, U16 nOptions, U16 nHours);

#if defined(Q_DIS32_NVMEM)
I16 dis32NvmemService(void);
#endif
#if defined(Q_DIS_SD_ENABLED)
extern U16 nNvmemInitOk;
void dis32NvmemInit(void);
void dis32SDWriteEventProcess(void);
void dis32SDReadEventProcess(void);
void dis32SDReadAttchProcess(void);
void fat_dis32SDReadEventProcess(void);
void fat_dis32SDReadAttchProcess(void);
#endif

Bool dis32AllEventSaved(void);

#endif

