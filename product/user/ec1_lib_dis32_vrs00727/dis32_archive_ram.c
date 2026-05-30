/**
 * @file
 * @brief               Modul pro vytvoreni rozhrani ukladani zaznamu do ram
 *                      pameti
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"
 * @par "File:"         dis32_archive_ram.c
 * @par "Charset:"      UTF-8
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              vaclav.malat@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------
#include <string.h>
//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#include "ec1_lib_types_vrs00715.h"
#include "dis32_def.h"
#include "dis32_archive.h"
#include "dis32_archive_ram.h"

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

/**
 * @brief Archive of events.
 */
__SDRAM_DIS32_SECTION__ T_DIS_EVENTS_ARCHIVE   nDISArchEvent[Q_DIS_N_EVENTS] ;
/**
 * @brief Archive of samples.
 */
__SDRAM_DIS32_SECTION__ T_DIS_SAMPLES_ARCHIVE  nDISArchSample[Q_DIS_N_SAMPLES+1u];
/**
 * @brief Archive of values.
 */
__SDRAM_DIS32_SECTION__ T_DIS_VARLIST_ARCHIVE  nDISArchVarList[Q_DIS_N_VARLIST];

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------
T_DIS_EVENTS_ARCHIVE  *pCurrEventWithSample;

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------
void dis32ResetEventPtr(void)
{
  nDISEventNewIndex    = 0;
  nDISEventIndex       = 0;
  nDISEventTotalIndex  = 0;
}

void dis32NextEventPtr(void)
{ 
  // Index increment and check of range
  nDISEventIndex++;
  nDISEventTotalIndex++;
  
  // Check of index range
  if (nDISEventIndex >= Q_DIS_N_EVENTS)
  {
    nDISEventIndex = 0;
    nDISEventNewIndex++; 
  }
}
/**
 * @brief Returns pointer of DIS_ArchivUd on actual index
 */
T_DIS_EVENTS_ARCHIVE *dis32GetEventPtr(U32 index)
{
  return &nDISArchEvent[index];
}


void dis32ResetSamplePtr(void)
{
  nDISSampleIndex      = 0;
  nDISSampleNewIndex   = 0;
  nDISSampleTotalIndex = 0;
}


void dis32NextSamplePtr(void)
{
  nDISSampleIndex++;
  nDISSampleTotalIndex++;
  if (nDISSampleIndex >= (Q_DIS_N_SAMPLES+1u))
  {
    nDISSampleIndex = 0;
    nDISSampleNewIndex++;
  }
}

/**
 * @brief Returns pointer of DIS_ArchivVz on actual index
 */
T_DIS_SAMPLES_ARCHIVE *dis32GetSamplePtr(U32 index)
{
  // Reset index (and integrity check):
  return (&nDISArchSample[index]);
}

void dis32ResetValuesPtr(void)
{
  nDISVarListNewIndex    = 0;
  nDISVarListIndex       = 0;
  nDISVarListTotalIndex  = 0;
}

void dis32NextValuesPtr(void)
{
  nDISVarListIndex ++;
  nDISVarListTotalIndex++;
  if (nDISVarListIndex >= Q_DIS_N_VARLIST)
  {
    nDISVarListIndex = 0;
    nDISVarListNewIndex++;
  }
}

/**
 * @brief Returns pointer of DIS_ArchivVz on actual index
 */
T_DIS_VARLIST_ARCHIVE *dis32GetValuesPtr(U32 index)
{
  // Reset index (and integrity check):
  return (&nDISArchVarList[index]);
}

void dis32SetCurrSampleEventPtr(T_DIS_EVENTS_ARCHIVE  *pEventArchive)
{
  pCurrEventWithSample = pEventArchive;
}

T_DIS_EVENTS_ARCHIVE  * dis32GetCurrSampleEventPtr(void)
{
  return pCurrEventWithSample;
}

/**
 * @brief Function called after event save is finished
 */
void dis32SetSaveEventFinish(U16 nOptions)
{
  if (nOptions == nOptions){};	//prevent complie warning

  return;
}


/**
 * @brief Return One, if new event may be saved
 */
U16 dis32EventsSaveEnabled(void)
{
  return 1;
}
/**
 * @brief Called after event save finished
 */
void dis32SetSaveEventServiceFinish(void)
{
  return;
}
/**
 * @brief Called when request for inicialization is active
 */
void dis32SetArchiveClear(void)
{
  return;
}
/**
 * @brief Called after reset for main variables inicialization
 */
void dis32SetInit(void)
{
  return;
}
//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------
