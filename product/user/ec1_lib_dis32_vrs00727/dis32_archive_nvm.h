/**
 * @file
 * @brief               Modul pro vytvoreni rozhrani ukladani zaznamu do non-volatile
 *                      pameti
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"
 * @par "File:"         dis32_archive_nvm.h
 * @par "Charset:"      UTF-8
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              vaclav.malat@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef DIS32_ARCHIVE_NVM_H
#define DIS32_ARCHIVE_NVM_H

#include "ec1_lib_types_vrs00715.h"
#include "../ec1_lib_dis32_vrs00727_cfg/dis32_def.h"
#include "dis32_archive.h"
//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------
extern U16 __NEAR_DATA_MODEL__ dtf_new_event_buffered;
extern U16 __NEAR_DATA_MODEL__ dtf_new_values_buffered;
extern U16 __NEAR_DATA_MODEL__ dtf_new_samples_buffered;
extern U32 __NEAR_DATA_MODEL__ dtf_sample_write_cycle;
extern U32 __NEAR_DATA_MODEL__ sample_read_cycle;
//DIS32 - reading diagnostics from serial dataflash AT45DB321:
extern U16 __NEAR_DATA_MODEL__ dtf_event_ready;
extern U16 __NEAR_DATA_MODEL__ dtf_values_ready;
extern U16 __NEAR_DATA_MODEL__ dtf_samples_ready;
//auxiliary variables:
extern U16 __NEAR_DATA_MODEL__ dtf_mem_event_erase_done;
extern U16 __NEAR_DATA_MODEL__ dtf_mem_event_erase_req;
extern U16 __NEAR_DATA_MODEL__ dtf_mem_event_block_erase_ctc;
extern U16 __NEAR_DATA_MODEL__ dtf_mem_event_erase_timeout_ctc;
//Controls and status variables for communication between DisShow and DIS32:
extern U16 __NEAR_DATA_MODEL__ DIS_data_req;         //<1,DIS_N_UDALOSTI>, where 15th bit (0x8000) is seized for samples or quantities
extern U16 __NEAR_DATA_MODEL__ DIS_buffer_ready;     //<1,DIS_N_UDALOSTI>, where 15th bit (0x8000) is filled with samples or quantities
extern U32 __NEAR_DATA_MODEL__ dtf_index_event;      //Order index to DataFlash
extern U16 __NEAR_DATA_MODEL__ dtf_index_sample;     //Order index to DataFlash
extern U16 __NEAR_DATA_MODEL__ dtf_index_value;      //Order index to DataFlash


extern T_DIS_EVENTS_ARCHIVE  __EV_SAFE_DATA_MODEL__ nDISArchEvent[1];
extern T_DIS_SAMPLES_ARCHIVE __XSAFE_DATA_MODEL__   nDISArchSample[1];
extern T_DIS_VARLIST_ARCHIVE __SAFE_DATA_MODEL__    nDISArchVarList[1];
//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
/**
 * @brief Returns pointer of DIS_ArchivUd on actual index
 */
T_DIS_EVENTS_ARCHIVE __EV_SAFE_DATA_MODEL__ *dis32GetEventPtr(void);
/**
 * @brief Function called after event save is finished
 */
void dis32SetSaveEventFinish(U16 nOptions);
/**
 * @brief Returns pointer of DIS_ArchivVz on actual index
 */
T_DIS_SAMPLES_ARCHIVE __XSAFE_DATA_MODEL__ *dis32GetSamplePtr(void);
/**
 * @brief Set the actual sample archive to actual event
 */
U32 dis32SetArchiveSamples(T_DIS_SAMPLES_ARCHIVE __XSAFE_DATA_MODEL__ *pSamplesArchive);
/**
 * @brief Return nValue from actual index of DIS_ArchivVel
 */
T_DIS_VARLIST_ARCHIVE __SAFE_DATA_MODEL__ *dis32GetValuesPtr(void);
/**
 * @brief Called after values save finished
 */
U32 dis32SetSaveValuesFinished(void);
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
/**
 * Service funtion
 * returns -1 when error, 0 otherwise
 */
I16 dis32NvmemService(void);

#endif
