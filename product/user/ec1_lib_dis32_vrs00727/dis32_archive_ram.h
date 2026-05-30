/**
 * @file
 * @brief               Modul pro vytvoreni rozhrani ukladani zaznamu do ram
 *                      pameti
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"
 * @par "File:"         dis32_archive_ram.h
 * @par "Charset:"      US-UTF8
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              vaclav.malat@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef DIS32_ARCHIVE_RAM_H
#define DIS32_ARCHIVE_RAM_H

#include "ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "dis32_def.h"
//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
#include "dis32_archive.h"

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------
extern T_DIS_EVENTS_ARCHIVE   nDISArchEvent[Q_DIS_N_EVENTS];
extern T_DIS_SAMPLES_ARCHIVE  nDISArchSample[Q_DIS_N_SAMPLES+1u];
extern T_DIS_VARLIST_ARCHIVE  nDISArchVarList[Q_DIS_N_VARLIST];
//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
/**
 * @brief Function called after event save is finished
 */
void dis32SetSaveEventFinish(U16 nOptions);
/**
 * @brief Returns pointer to last item of DIS_ArchivVz according current index
 */
T_DIS_SAMPLES_ARCHIVE *dis32GetLastSamplePtr(void);
/**
 * @brief Set the actual sample archive to actual event
 */
U32 dis32SetArchiveSamples(T_DIS_SAMPLES_ARCHIVE *pSamplesArchive);
/**
 * @brief Return pointer to next item of DIS_ArchivVel according current index
 */
T_DIS_VARLIST_ARCHIVE *dis32Get2rdValuesPtr(void);
/**
 * @brief Called after values save finished
 */
U32 dis32SetSaveValuesFinished(void);
/**
 * @brief Called after values save finished
 */
U32 dis32SetSave2rdValuesFinished(void);
/**
 * @brief Return One, if new event may be saved
 */
U16 dis32EventsSaveEnabled(void);
/**
 * @brief Called after event save finished
 */
void dis32SetSaveEventServiceFinish(void);
/**
 * @brief Called when request for inicialization is active
 */
void dis32SetArchiveClear(void);
/**
 * @brief Called after reset for main variables inicialization
 */
void dis32SetInit(void);


void dis32ResetEventPtr(void);
void dis32NextEventPtr(void);
T_DIS_EVENTS_ARCHIVE *dis32GetEventPtr(U32 index);
void dis32ResetSamplePtr(void);
void dis32NextSamplePtr(void);
T_DIS_SAMPLES_ARCHIVE *dis32GetSamplePtr(U32 index);
void dis32ResetValuesPtr(void);
void dis32NextValuesPtr(void);
T_DIS_VARLIST_ARCHIVE *dis32GetValuesPtr(U32 index);

void dis32SetCurrSampleEventPtr(T_DIS_EVENTS_ARCHIVE  *pEventArchive);
T_DIS_EVENTS_ARCHIVE  * dis32GetCurrSampleEventPtr(void);









#endif
