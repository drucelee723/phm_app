/**
 * @file
 * @brief               Modul pro vytvoreni rozhrani ukladani zaznamu do non-volatile
 *                      pameti
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"
 * @par "File:"         dis32_archine_nvm.c
 * @par "Charset:"      UTF-8
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              vaclav.malat@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------

#include <string.h>
#include <limits.h>

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------

#include "ec1_lib_types_vrs00715.h"
#include "../ec1_lib_dis32_vrs00727_cfg/dis32_def.h"
#include "../ec1_lib_nvmemapi_vrs00753/nvmem_api.h"
#include "dis32_sampling.h"
#include "dis32_archive.h"
#include "dis32_archive_nvm.h"

#if (NVMEM_API_VERSION < 0x10600 || NVMEM_API_VERSION >= 0x20000)
#error Unsupported version of NVMEM API!
#endif

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

#define ERASED_WORD                       0xFFFF //deleted memory is always 0xFFFF
#define ERASED_DWORD                      0xFFFFFFFF //deleted memory is always 0xFFFF

#define Q_SERIAL_MEM_EVENTS_START         0U
#define Q_SERIAL_MEM_VALUES_START         (Q_SERIAL_MEM_EVENTS_START + ((sizeof(T_DIS_EVENTS_ARCHIVE) + sizeof(U32)) * Q_DIS_N_EVENTS))
#define Q_SERIAL_MEM_SAMPLES_START        (Q_SERIAL_MEM_VALUES_START + ((sizeof(T_DIS_VARLIST_ARCHIVE)) * Q_DIS_N_VARLIST))

#define Q_VOID_DATA                       "\xFF\xFF\xFF\xFF"

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

#define UNUSED_PARAMETER(x) ((x) = (x))         /**< Used to silencing the compilers */

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------
U16 __NEAR_DATA_MODEL__ dtf_new_event_buffered;
U16 __NEAR_DATA_MODEL__ dtf_new_values_buffered;
U16 __NEAR_DATA_MODEL__ dtf_new_samples_buffered;
U32 __NEAR_DATA_MODEL__ dtf_sample_write_cycle;
U32 __NEAR_DATA_MODEL__ sample_read_cycle;
U32 __NEAR_DATA_MODEL__ dtf_event_write_cycle;
U32 __NEAR_DATA_MODEL__ dtf_values_write_cycle;
//DIS32 - vycitani diagnostiky ze ser. dataflash AT45DB321:
U16 __NEAR_DATA_MODEL__ dtf_event_ready;
U16 __NEAR_DATA_MODEL__ dtf_values_ready;
U16 __NEAR_DATA_MODEL__ dtf_samples_ready;
//Pomocne promenne:
U16 __NEAR_DATA_MODEL__ dtf_mem_event_erase_done;
U16 __NEAR_DATA_MODEL__ dtf_mem_event_erase_req;
U16 __NEAR_DATA_MODEL__ dtf_mem_event_block_erase_ctc;
U16 __NEAR_DATA_MODEL__ dtf_mem_event_erase_timeout_ctc;
//Ridici a stavove promenne pro komunikaci mezi DisShow a DIS32:
U16 __NEAR_DATA_MODEL__ DIS_data_req;         //<1,DIS_N_UDALOSTI>, kde nahozeni 15.bitu (0x8000) je zadost o vzorky nebo veliciny
U16 __NEAR_DATA_MODEL__ DIS_buffer_ready;     //<1,DIS_N_UDALOSTI>, kde nahozeni 15.bitu (0x8000) je naplneni vzorky nebo velicinami
U32 __NEAR_DATA_MODEL__ dtf_index_event;      //Poradovy index ukladani do DataFlash
U16 __NEAR_DATA_MODEL__ dtf_index_sample;     //Poradovy index ukladani do DataFlash
U16 __NEAR_DATA_MODEL__ dtf_index_value;      //Poradovy index ukladani do DataFlash

const U16 __CONST_DATA_MODEL__ _DIS_Ser_Mem_Events_start  = Q_SERIAL_MEM_EVENTS_START;
const U16 __CONST_DATA_MODEL__ _DIS_Ser_Mem_Values_start  = Q_SERIAL_MEM_VALUES_START;
const U16 __CONST_DATA_MODEL__ _DIS_Ser_Mem_Samples_start = Q_SERIAL_MEM_SAMPLES_START;

/**
 * @brief Archive of events.
 */
T_DIS_EVENTS_ARCHIVE   __EV_SAFE_DATA_MODEL__ nDISArchEvent[1] __RAM_SECTION_ATTRIBUTE__;
/**
 * @brief Archive of samples.
 */
T_DIS_SAMPLES_ARCHIVE  __XSAFE_DATA_MODEL__   nDISArchSample[1] __RAM_SECTION_ATTRIBUTE__;
/**
 * @brief Archive of values.
 */
T_DIS_VARLIST_ARCHIVE  __SAFE_DATA_MODEL__    nDISArchVarList[1] __RAM_SECTION_ATTRIBUTE__;


//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

//Tmp:
U16 __NEAR_DATA_MODEL__ nValueIndexFoundTmp1;
U16 __NEAR_DATA_MODEL__ nSampleIndexFoundTmp1;
U32 __NEAR_DATA_MODEL__ nDataTmp1;

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

static void dis32GetSanityCheck(void);
static void dis32NvmemClearEvents(void);
static void getEventsAttachmentIndexes(U32 baseAdr, U16 *pValueIndexFound, U16 *pSampleIndexFound, U16 setIndexFound);
static void dis32InitMemValues(void);
static I16 dis32NvmemGetEvent(void);
static I16 dis32NvmemReadSamples(void);
static I16 dis32NvmemReadValues(void);
static I16 dis32NvmemWriteSamples(void);
static I16 dis32NvmemWriteValues(void);
static I16 dis32NvmemWriteEvents(void);

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Returns pointer of DIS_ArchivUd on actual index
 */
T_DIS_EVENTS_ARCHIVE __EV_SAFE_DATA_MODEL__ *dis32GetEventPtr(void)
{
  return &nDISArchEvent[0];
}

/**
 * @brief Function called after event save is finished
 */
void dis32SetSaveEventFinish(U16 nOptions)
{
  nOptions = nOptions;	//prevent complie warning

  if (!(nOptions & Q_ATTACH_SAMPLES))
  {
    dtf_new_event_buffered = 1;
  }
}

/**
 * @brief Returns pointer of DIS_ArchivVz on actual index
 */
T_DIS_SAMPLES_ARCHIVE __XSAFE_DATA_MODEL__ *dis32GetSamplePtr(void)
{
  if (nDISSampleIndex > Q_DIS_N_SAMPLES)
  {
    nDISSampleIndex = 1;
  }

  if (dtf_index_sample >= Q_DIS_N_SAMPLES)
  {
    dtf_index_sample = 0;
  }

  //Internal pointer:
  return (&nDISArchSample[0]);
}

/**
 * @brief Set the actual sample archive to actual event
 */
U32 dis32SetArchiveSamples(T_DIS_SAMPLES_ARCHIVE __XSAFE_DATA_MODEL__ *pSamplesArchive)
{
  UNUSED_PARAMETER(pSamplesArchive);
  return ((U32)nDISSampleIndex);
}

/**
 * @brief Return nValue from actual index of DIS_ArchivVel
 */
T_DIS_VARLIST_ARCHIVE __SAFE_DATA_MODEL__ *dis32GetValuesPtr(void)
{
  if (nDISVarListIndex > Q_DIS_N_VARLIST)
  {
    nDISVarListIndex = 1;
  }

  if (dtf_index_value >= Q_DIS_N_VARLIST)
  {
    dtf_index_value = 0;
  }

  // Internal pointers:
  return (&nDISArchVarList[0]);
}

/**
 * @brief Called after values save finished
 */
U32 dis32SetSaveValuesFinished(void)
{
  dtf_new_values_buffered = 1;
  return ((U32)nDISVarListIndex);
}

/**
 * @brief Return One, if new event may be saved
 */
U16 dis32EventsSaveEnabled(void)
{
  //ochrana proti chybnemu zapisu do DFlash
  return 1 && !dtf_new_event_buffered && !dtf_new_values_buffered && !dtf_new_samples_buffered;
}

/**
 * @brief Called after event save finished
 */
void dis32SetSaveEventServiceFinish(void)
{
  dtf_new_event_buffered   = 1;
  dtf_new_samples_buffered = 1;
}

/**
 * @brief Called when request for inicialization is active
 */
void dis32SetArchiveClear(void)
{
  //todo tohle je asi blbost, mela by byt samostatna funkce smazani dataflash
  dtf_mem_event_erase_done = 0;
  dtf_mem_event_erase_req = 1;

  dtf_index_event = 0;

  //Vymazani predavaciho bufferu pro udalosti:
  nDISSampleIndex = 1;                      //0 znaci zadne vzorky nejsou ulozeny k udalosti
  dtf_index_sample = 0;
  nDISVarListIndex = 1;                          //0 znaci zadne veliciny nejsou ulozeny k udalosti!
  dtf_index_value = 0;
}

/**
 * @brief Called after reset for main variables inicialization
 */
void dis32SetInit(void)
{
  U16 ii;
  U32 nTempAdr;
  U16 __SAFE_DATA_MODEL__ *pValueIndexFound  = (U16 __SAFE_DATA_MODEL__ *)&nValueIndexFoundTmp1;
  U16 __SAFE_DATA_MODEL__ *pSampleIndexFound = (U16 __SAFE_DATA_MODEL__ *)&nSampleIndexFoundTmp1;
  U32 __SAFE_DATA_MODEL__ *pData             = (U32 __SAFE_DATA_MODEL__ *)&nDataTmp1;

  nValueIndexFoundTmp1  = 0;
  nSampleIndexFoundTmp1 = 0;
  nDataTmp1             = 0;

  if (nDISVarListIndex > Q_DIS_N_VARLIST)
  {
    nDISVarListIndex = 1;
  }

  if (nDISSampleIndex > Q_DIS_N_SAMPLES)
  {
    nDISSampleIndex = 1;
  }

  dtf_new_event_buffered = 0;
  dtf_new_values_buffered = 0;
  dtf_new_samples_buffered = 0;
  dtf_sample_write_cycle = 0;
  dtf_event_write_cycle = 0;
  dtf_values_write_cycle = 0;

  dtf_event_ready = 0;
  dtf_values_ready = 0;
  dtf_samples_ready = 0;

  dtf_mem_event_erase_done = 0;
  dtf_mem_event_erase_req = 0;
  dtf_mem_event_block_erase_ctc = 0;
  dtf_mem_event_erase_timeout_ctc = 0;

  DIS_data_req = 0;
  DIS_buffer_ready = 0;

  dtf_index_event = 0;
  dtf_index_value = 0;
  dtf_index_sample = 0;

  nDISEventIndex = 0;
  nDISEventNewIndex  = 0;
  nDISVarListIndex = 1;
  nDISSampleIndex = 1;

  //Inicialization of pointers to event buffer
  for (ii = 0; ii < Q_DIS_N_EVENTS; ii++)
  {
    nTempAdr = ((sizeof(T_DIS_EVENTS_ARCHIVE) + sizeof(U32)) * ii) + _DIS_Ser_Mem_Events_start;
    DIS_WDT_KICK;
#if CHAR_BIT == 8

    if (nvmemRead(Q_DIS32_NVMEM, nTempAdr, (U8*)pData, sizeof(U32)) == sizeof(U32))
#else
    if (nvmemRead(Q_DIS32_NVMEM, nTempAdr, (U16*)pData, sizeof(U32)) == sizeof(U32))
#endif
    {
      if (*pData != ERASED_DWORD)
      {
        if ((*pData % Q_DIS_N_EVENTS) == ii)
        {
          //nalezeno maximum v indexu udalosti
          if (*pData + 1 > dtf_index_event)
          {
            dtf_index_event = *pData + 1;
            nDISEventIndex = ii + 1;

            *pValueIndexFound = 0;
            *pSampleIndexFound = 0;

            getEventsAttachmentIndexes(nTempAdr + sizeof(U32), pValueIndexFound, pSampleIndexFound, 1);
          }
          else
          {
            //nalezen prechod mezi maximem a dalsimi udalostmi - misto od ktereho se prepisuji ostatni zaznamy
            nDISEventNewIndex = 1;
            getEventsAttachmentIndexes(nTempAdr + sizeof(U32), pValueIndexFound, pSampleIndexFound, 0);
          }

        }
        //nalezen konec nebo poskozeni archivu
        else
        {
          break;
        }
      }
      //vzorek je bud vymazany nebo v horsim pripade uz bylo ulozeno celkem 65535 indexu a cele
      //to preteklo -  //prazdno
      else
      {
        break;
      }
    }
    else
    {
      break;
    }
  }

  if (dtf_index_event == ERASED_DWORD)
  {
    dtf_index_event = ERASED_DWORD - 1;
  }

  //reload memory from nvmem
  dis32InitMemValues();
}

/**
 * @brief Service function
 * returns -1 when error, 0 otherwise
 */
I16 dis32NvmemService(void)
{
  I16 nRetVal = 0;
  //NVM mem memory check
  dis32GetSanityCheck();

  //read events, quantities, and samples from DFlash (DIS32):
  //------------------------------------------------------
  //DisShow asks for reading event diagnosis:
  //DIS_data_req - <1,DIS_N_UDALOSTI> , where 15th bit (0x8000) is seized for samples or quantities
  if (DIS_data_req & 0x7fff)
  {
    if (dis32NvmemGetEvent() < 0)
    {
      nRetVal = -1;
    }
  }
  //vymazani pameti udalosti v DFlash (DIS32):
  //-----------------------------------------
  else if (dtf_mem_event_erase_req || dtf_mem_event_block_erase_ctc)
  {
    //Vymazani pameti udalosti v dflash pameti
    // maze se archiv udalosti:
    dis32NvmemClearEvents();
  }
  //ulozeni udalosti do DFlash (DIS32):
  //-----------------------------------------
  else if (dtf_new_event_buffered)
  {
    if (dis32NvmemWriteEvents() < 0)
    {
      nRetVal = -1;
    }
  }
  //ulozeni velicin do DFlash (DIS32):
  //-----------------------------------------

  else if (dtf_new_values_buffered)
  {
    if (dis32NvmemWriteValues() < 0)
    {
      nRetVal = -1;
    }
  }
  //ulozeni vzorku do DFlash (DIS32):
  //-----------------------------------------
  else if (dtf_new_samples_buffered)
  {
    if (dis32NvmemWriteSamples() < 0)
    {
      nRetVal = -1;
    }
  }
  else
  {
    //..
  }

  return nRetVal;
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

/**
* @brief Check possibility of sampling to memory
*/
static void dis32GetSanityCheck(void)
{
  if (((U32)_DIS_Ser_Mem_Samples_start + ((U32)sizeof(T_DIS_SAMPLES_ARCHIVE) * Q_DIS_N_SAMPLES)) > nvmemGetSize(Q_DIS32_NVMEM))
  {
    nDISArchiveMemErr = 1;
  }
}

/**
 * @brief Clear all events stroed in NVMEM
 */
static void dis32NvmemClearEvents(void)
{
  U16 ii;
  U16 nTemp;

  if (dtf_mem_event_erase_req)
  {
    dtf_mem_event_block_erase_ctc = 0;
    dtf_mem_event_erase_req = 0;
    dtf_mem_event_erase_done = 0;
  }

  nTemp = Q_DIS_N_EVENTS - dtf_mem_event_block_erase_ctc;

  if (nTemp > Q_DIS_NVMEM_ERASE_EV_NUM)
  {
    nTemp = Q_DIS_NVMEM_ERASE_EV_NUM;
  }

  for (ii = 0; ii < nTemp; ii++)
  {
#if CHAR_BIT == 8
    nvmemWrite(Q_DIS32_NVMEM, (sizeof(T_DIS_EVENTS_ARCHIVE) + sizeof(U32)) * ((U32)dtf_mem_event_block_erase_ctc + ii), Q_VOID_DATA, 4);
#else
    nvmemWrite(Q_DIS32_NVMEM, (sizeof(T_DIS_EVENTS_ARCHIVE) + sizeof(U32)) * ((U32)dtf_mem_event_block_erase_ctc + ii), (U16 *) Q_VOID_DATA, 2);
#endif
  }

  dtf_mem_event_block_erase_ctc += nTemp;

  //Mazani dokonceno
  if (dtf_mem_event_block_erase_ctc >= Q_DIS_N_EVENTS)
  {
    dtf_mem_event_erase_req = 0;  // pro jistotu
    dtf_mem_event_erase_done = 1;
    dtf_mem_event_block_erase_ctc = 0;
    dtf_index_event = 0;
    dtf_index_value = 0;
    dtf_index_sample = 0;
  }
}

/**
 * @brief Set indexes from attachements in NVMEM
 */
static void getEventsAttachmentIndexes(U32 baseAdr, U16 *pValueIndexFound, U16 *pSampleIndexFound, U16 setIndexFound)
{
  T_DIS_EVENTS_ARCHIVE tArchive;
  T_DIS_EVENTS_ARCHIVE __SAFE_DATA_MODEL__ *pArchive = (T_DIS_EVENTS_ARCHIVE __SAFE_DATA_MODEL__*)&tArchive;
#if CHAR_BIT == 8

  if (nvmemRead(Q_DIS32_NVMEM, baseAdr, (U8*)pArchive, sizeof(T_DIS_EVENTS_ARCHIVE)) == sizeof(T_DIS_EVENTS_ARCHIVE))
#else
  if (nvmemRead(Q_DIS32_NVMEM, baseAdr, (U16*)pArchive, sizeof(T_DIS_EVENTS_ARCHIVE)) == sizeof(T_DIS_EVENTS_ARCHIVE))
#endif
  {
    if (pArchive->pVarList != 0 && *pValueIndexFound == 0)
    {
      dtf_index_value = (U16)pArchive->pVarList;
      nDISVarListIndex = pArchive->pVarList + 1;

      if (setIndexFound)
      {
        *pValueIndexFound = 1;
      }
    }

    if (pArchive->pSamples != 0 && *pSampleIndexFound == 0)
    {
      dtf_index_sample = (U16)pArchive->pSamples;
      nDISSampleIndex = pArchive->pSamples + 1;

      if (setIndexFound)
      {
        *pSampleIndexFound = 1;
      }
    }
  }
  else
  {
    //chybne nacteno z dflash nic, dalsi pokus
  }
}

/**
 * @brief Restore errors flags from NVMEM
 */
static void dis32InitMemValues(void)
{
  T_DIS_EVENTS_ARCHIVE tArchive;
  T_DIS_EVENTS_ARCHIVE __SAFE_DATA_MODEL__ *pArchive = (T_DIS_EVENTS_ARCHIVE __SAFE_DATA_MODEL__*)&tArchive;
  U32 nTempAdr;

  if (dtf_index_event > 0)
  {
    nTempAdr = ((sizeof(T_DIS_EVENTS_ARCHIVE) + sizeof(U32)) * ((dtf_index_event - 1) % Q_DIS_N_EVENTS))  + sizeof(U32);
#if CHAR_BIT == 8

    if (nvmemRead(Q_DIS32_NVMEM, nTempAdr, (U8*)pArchive, sizeof(T_DIS_EVENTS_ARCHIVE)) == sizeof(T_DIS_EVENTS_ARCHIVE))
#else
    if (nvmemRead(Q_DIS32_NVMEM, nTempAdr, (U16*)pArchive, sizeof(T_DIS_EVENTS_ARCHIVE)) == sizeof(T_DIS_EVENTS_ARCHIVE))
#endif
    {
      nErrF1Mem = pArchive->nErr1[0];
      nErrF2Mem = pArchive->nErr1[1];
      nErrF3Mem = pArchive->nErr1[2];
      nErrF4Mem = pArchive->nErr1[3];
      nErrF5Mem = pArchive->nErr2[0];
      nErrF6Mem = pArchive->nErr2[1];
      nWarF1Mem = pArchive->nWar1[0];
      nWarF2Mem = pArchive->nWar1[1];
      nWarF3Mem = pArchive->nWar1[2];
      nWarF4Mem = pArchive->nWar2[0];
      nWarF5Mem = pArchive->nWar3[0];
      nWarF6Mem = pArchive->nWar3[1];
      nInfF1Mem = pArchive->nInf1[0];
      nInfF2Mem = pArchive->nInf2[0];
    }
    else
    {
      //...
    }
  }
  else
  {
    nErrF1Mem = 0;
    nErrF2Mem = 0;
    nErrF3Mem = 0;
    nErrF4Mem = 0;
    nErrF5Mem = 0;
    nErrF6Mem = 0;
    nWarF1Mem = 0;
    nWarF2Mem = 0;
    nWarF3Mem = 0;
    nWarF4Mem = 0;
    nWarF5Mem = 0;
    nWarF6Mem = 0;
    nInfF1Mem = 0;
    nInfF2Mem = 0;
  }
}

/**
 * @brief return Zero success
 */
static I16 dis32NvmemGetEvent(void)
{
  U32 nTempAdr;
  I16 nRetVal = 0;
  DIS_buffer_ready = 0;          //the data is not in the buffer

  if (!dtf_event_ready)
  {
    nTempAdr = _DIS_Ser_Mem_Events_start + ((U32)((DIS_data_req & 0x7fff) - 1) * (sizeof(T_DIS_EVENTS_ARCHIVE) + sizeof(U32)));
#if CHAR_BIT == 8

    if (nvmemRead(Q_DIS32_NVMEM,  nTempAdr + sizeof(U32), (U8*)&nDISArchEvent, sizeof(T_DIS_EVENTS_ARCHIVE)) != sizeof(T_DIS_EVENTS_ARCHIVE))
#else
    if (nvmemRead(Q_DIS32_NVMEM,  nTempAdr + sizeof(U32), (U16*)&nDISArchEvent, sizeof(T_DIS_EVENTS_ARCHIVE)) != sizeof(T_DIS_EVENTS_ARCHIVE))
#endif
    {
      nRetVal = -1;
    }
    else
    {
      dtf_event_ready = 1;
      dtf_samples_ready = 0;
      dtf_values_ready = 0;
      sample_read_cycle = 0;
    }
  }

  //DisShow zada o vycteni vzorku nebo velicin dane udalosti:
  if (DIS_data_req & 0x8000)
  {
    if (dtf_event_ready && !dtf_values_ready)  //data udalosti jsou spravne zkopirovana v predavacim bufferu
    {
      if (dis32NvmemReadValues() < 0)
      {
        nRetVal = -1;
      }
    }

    if (dtf_event_ready && !dtf_samples_ready)  //data udalosti jsou spravne zkopirovana v predavacim bufferu
    {
      if (dis32NvmemReadSamples() < 0)
      {
        nRetVal = -1;
      }
    }
  }
  else
  {
    dtf_values_ready = 1;
    dtf_samples_ready = 1;
  }

  //vsechna data jsou pripravena v bufferu -> DIS muze stahovat:
  if (dtf_event_ready && dtf_values_ready && dtf_samples_ready)
  {
    DIS_buffer_ready = DIS_data_req;
    DIS_data_req = 0;
    dtf_event_ready = 0;
    dtf_values_ready = 0;
    dtf_samples_ready = 0;
  }
  else
  {
    //..
  }

  return nRetVal;
}

/**
 * @brief Restore samples from NVMEM
 */
static I16 dis32NvmemReadSamples(void)
{
  U32 nTempAdr;
  U32 nTempLen;
  I16 nBytesRead;
  I16 nRetVal = 0;

  if ((nDISArchEvent[0].pSamples != ERASED_WORD) && (nDISArchEvent[0].pSamples != 0))
  {
    nTempLen = (U32)sizeof(T_DIS_SAMPLES_ARCHIVE) - sample_read_cycle;

    if (nTempLen > Q_DIS_NVMEM_SAMPLE_CACHE)
    {
      nTempLen = Q_DIS_NVMEM_SAMPLE_CACHE;
    }

    nTempAdr = ((nDISArchEvent[0].pSamples - 1) * (sizeof(T_DIS_SAMPLES_ARCHIVE)));
    nTempAdr += sample_read_cycle + _DIS_Ser_Mem_Samples_start;
#if CHAR_BIT == 8

    if ((nBytesRead = nvmemRead(Q_DIS32_NVMEM, nTempAdr, (U8*)&nDISArchSample + sample_read_cycle, (I16)nTempLen)) < 0)
#else
    if ((nBytesRead = nvmemRead(Q_DIS32_NVMEM, nTempAdr, (U16*)&nDISArchSample + sample_read_cycle, (I16)nTempLen)) < 0)
#endif
    {
      nRetVal = -1;
    }
    else
    {
      sample_read_cycle += nBytesRead;

      if (sample_read_cycle >= (U32)sizeof(T_DIS_SAMPLES_ARCHIVE))
      {
        sample_read_cycle = 0;
        dtf_samples_ready = 1;
      }
    }
  }
  else
  {
    dtf_samples_ready = 1;
  }

  return nRetVal;
}

/**
 * @brief Restore values from NVMEM
 */
static I16 dis32NvmemReadValues(void)
{
  U32 nTempAdr;
  I16 nRetVal = 0;

  if ((nDISArchEvent[0].pVarList != ERASED_WORD) && (nDISArchEvent[0].pVarList != 0))
  {
    nTempAdr = (nDISArchEvent[0].pVarList - 1) * (sizeof(T_DIS_VARLIST_ARCHIVE)) + _DIS_Ser_Mem_Values_start;
#if CHAR_BIT == 8

    if (nvmemRead(Q_DIS32_NVMEM, nTempAdr, (U8*)&nDISArchVarList, sizeof(T_DIS_VARLIST_ARCHIVE)) != sizeof(T_DIS_VARLIST_ARCHIVE))
#else
    if (nvmemRead(Q_DIS32_NVMEM, nTempAdr, (U16*)&nDISArchVarList, sizeof(T_DIS_VARLIST_ARCHIVE)) != sizeof(T_DIS_VARLIST_ARCHIVE))
#endif
    {
      nRetVal = -1;
    }
    else
    {
      dtf_values_ready = 1;
    }
  }
  else
  {
    dtf_values_ready  = 1;
  }

  return nRetVal;
}

/**
 * @brief Store samples to NVMEM
 */
static I16 dis32NvmemWriteSamples(void)
{
  I16 nRetVal = 0;
  U32 nTempLen;
  U32 nTempAdr;
  I16 nBytesWritten;

  nTempLen = (U32)sizeof(T_DIS_SAMPLES_ARCHIVE) - dtf_sample_write_cycle;

  if (nTempLen > Q_DIS_NVMEM_SAMPLE_CACHE)
  {
    nTempLen = Q_DIS_NVMEM_SAMPLE_CACHE;
  }

  nTempAdr = (U32)dtf_index_sample * sizeof(T_DIS_SAMPLES_ARCHIVE);
  nTempAdr += dtf_sample_write_cycle + _DIS_Ser_Mem_Samples_start;
#if CHAR_BIT == 8

  if ((nBytesWritten = nvmemWrite(Q_DIS32_NVMEM, nTempAdr, (U8*)&nDISArchSample + dtf_sample_write_cycle, (I16)nTempLen)) < 0)
#else
  if ((nBytesWritten = nvmemWrite(Q_DIS32_NVMEM, nTempAdr, (U16*)&nDISArchSample + dtf_sample_write_cycle, (I16)nTempLen)) < 0)
#endif
  {
    nRetVal = -1;
  }
  else
  {
    dtf_sample_write_cycle += nBytesWritten;

    if (dtf_sample_write_cycle >= (U32)sizeof(T_DIS_SAMPLES_ARCHIVE))
    {
      dtf_sample_write_cycle = 0;
      dtf_new_samples_buffered = 0; //dtf_sample_write_cycle = 0;
      dtf_index_sample++;           //Index poradi vzorku v Dataflashce
      dtf_index_sample %= Q_DIS_N_SAMPLES;
    }
  }

  return nRetVal;
}

/**
 * @brief Store valeues to NVMEM
 */
static I16 dis32NvmemWriteValues(void)
{
  I16 nRetVal = 0;
  U32 nTempAdr;
  I16 nTempLen;
  I16 nBytesWritten;
  nTempAdr = ((U32)((dtf_index_value) % Q_DIS_N_VARLIST) * (sizeof(T_DIS_VARLIST_ARCHIVE)));
  nTempAdr +=  _DIS_Ser_Mem_Values_start + dtf_values_write_cycle;

  nTempLen = (I16)(sizeof(T_DIS_VARLIST_ARCHIVE) - dtf_values_write_cycle);

#if CHAR_BIT == 8

  if ((nBytesWritten = nvmemWrite(Q_DIS32_NVMEM, nTempAdr, (U8*)&nDISArchVarList + dtf_values_write_cycle, nTempLen)) < 0)
#else
  if ((nBytesWritten = nvmemWrite(Q_DIS32_NVMEM, nTempAdr, (U16*)&nDISArchVarList + dtf_values_write_cycle, nTempLen)) < 0)
#endif
  {
    nRetVal = -1;
  }
  else
  {
    dtf_values_write_cycle += nBytesWritten;

    if (dtf_values_write_cycle >= sizeof(T_DIS_VARLIST_ARCHIVE))
    {
      dtf_values_write_cycle = 0;
      dtf_new_values_buffered = 0;
      dtf_index_value++;                   //Index poradi velicin v Dataflashce
    }
  }

  return nRetVal;
}

/**
 * @brief Store events to NVMEM
 */
static I16 dis32NvmemWriteEvents(void)
{
  I16 nRetVal = 0;
  U32 nTempAdr;
  I16 nBytesWritten;
  I16 nTempLen;
  dtf_sample_write_cycle = 0;
  dtf_values_write_cycle = 0;
  nTempAdr = _DIS_Ser_Mem_Events_start + ((dtf_index_event % Q_DIS_N_EVENTS)  * (sizeof(T_DIS_EVENTS_ARCHIVE) + sizeof(U32)));

  if (dtf_event_write_cycle >= (sizeof(T_DIS_EVENTS_ARCHIVE)))
  {
#if CHAR_BIT == 8

    if (nvmemWrite(Q_DIS32_NVMEM, nTempAdr, (U8*)&dtf_index_event, sizeof(U32)) != sizeof(U32))
#else
    if (nvmemWrite(Q_DIS32_NVMEM, nTempAdr, (U16*)&dtf_index_event, sizeof(U32)) != sizeof(U32))
#endif
    {
      nRetVal = -1;
    }
    else
    {
      dtf_event_write_cycle = 0;
      dtf_new_event_buffered = 0;
      dtf_index_event++;

      if (dtf_index_event == ERASED_DWORD)
      {
        dtf_index_event = ERASED_DWORD - 1;
      }
    }
  }
  else
  {
    nTempAdr += dtf_event_write_cycle;
    nTempLen = (I16)(sizeof(T_DIS_EVENTS_ARCHIVE)  - dtf_event_write_cycle);
#if CHAR_BIT == 8

    if ((nBytesWritten = nvmemWrite(Q_DIS32_NVMEM, nTempAdr + sizeof(U32), (U8*)&nDISArchEvent + dtf_event_write_cycle, nTempLen)) < 0)
#else
    if ((nBytesWritten = nvmemWrite(Q_DIS32_NVMEM, nTempAdr + sizeof(U32), (U16*)&nDISArchEvent + dtf_event_write_cycle, nTempLen)) < 0)
#endif
    {
      nRetVal = -1;
    }
    else
    {
      dtf_event_write_cycle += nBytesWritten;

    }
  }

  return nRetVal;
}

