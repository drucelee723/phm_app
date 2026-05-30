/**
 * @file
 * @brief               Module works with sd card for event system.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"
 * @par "File:"         dis32_archine_sd.c
 * @par "Charset:"      UTF-8
 * @par "Copyright:"    Skoda Electric, a.s.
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
#include "dis32_def.h"
#include "crc16/crc16.h"
#include "dis32_sampling.h"
#include "dis32_archive.h"
#include "dis32_archive_ram.h"
#include "dis32_archive_fat.h"
#include "event_fat.h"
#include "log.h"
//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------
#define DIS32_SD_LOG                      log_f_i
#define DIS32_SD_ERR                      log_f_e

#define Q_SECTOR_NUM_EVENT_SZ     ((sizeof(T_DIS_EVENTS_ARCHIVE )  +(SD_SECTOR_SZ-1U)) / SD_SECTOR_SZ)
#define Q_SECTOR_NUM_VARLIST_SZ   ((sizeof(T_DIS_VARLIST_ARCHIVE)  +(SD_SECTOR_SZ-1U)) / SD_SECTOR_SZ)
#define Q_SECTOR_NUM_SAMPLES_SZ   ((sizeof(T_DIS_SAMPLES_ARCHIVE)  +(SD_SECTOR_SZ-1U)) / SD_SECTOR_SZ)

const U16 nDISSizeSecNumEvent    = Q_SECTOR_NUM_EVENT_SZ;  
const U16 nDISSizeSecNumVarList  = Q_SECTOR_NUM_VARLIST_SZ;  
const U16 nDISSizeSecNumSample   = Q_SECTOR_NUM_SAMPLES_SZ;  

#define Q_START_SECTOR_EVENTS         0U
#define Q_START_SECTOR_VARLIST        (Q_START_SECTOR_EVENTS  +  Q_DIS_SD_N_EVENTS * Q_SECTOR_NUM_EVENT_SZ)
#define Q_START_SECTOR_SAMPLES        (Q_START_SECTOR_VARLIST +  Q_DIS_SD_N_EVENTS * Q_SECTOR_NUM_VARLIST_SZ)
#define Q_END_DIAG_DIS32              (Q_START_SECTOR_SAMPLES +  Q_DIS_SD_N_EVENTS * Q_SECTOR_NUM_SAMPLES_SZ) 


const U16 _DIS_Start_Sector_Events   = Q_START_SECTOR_EVENTS;
const U16 _DIS_Start_Sector_VarList  = Q_START_SECTOR_VARLIST;
const U16 _DIS_Start_Sector_Samples  = Q_START_SECTOR_SAMPLES;

#define D_DIS32_SD_EVENT_TYPE             (0)
#define D_DIS32_SD_SAMPLE_TYPE            (2)
#define D_DIS32_SD_VARLIST_TYPE           (4)
#define Q_DIS32_SD_BUFFERED_NUM           16u

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

typedef struct
{
  U32 nTrySaveEventNum;
  U32 nSavedEventNum;
  
  U16 nEventWriteCmdRegErr;
  U16 nSampleWriteCmdRegErr;
  U16 nVarListWriteCmdRegErr;
  U16 nEventReadCmdRegErr;
  U16 nSampleReadCmdRegErr;
  U16 nVarListReadCmdRegErr;
  U16 nEventWriteCmdExeErr;
  U16 nSampleWriteCmdExeErr;
  U16 nVarListWriteCmdExeErr;
  U16 nEventReadCmdExeErr;
  U16 nSampleReadCmdExeErr;
  U16 nVarListReadCmdExeErr;
  U16 nEventReadCrcErr;
  U16 nSampleReadCrcErr;
  U16 nVarListReadCrcErr;
  
  U16 nEventWriteCmdRegOk;
  U16 nSampleWriteCmdRegOk;
  U16 nVarListWriteCmdRegOk;
  U16 nEventReadCmdRegOk;
  U16 nSampleReadCmdRegOk;
  U16 nVarListReadCmdRegOk;
  U16 nEventWriteCmdExeOk;
  U16 nSampleWriteCmdExeOk;
  U16 nVarListWriteCmdExeOk;
  U16 nEventReadCmdExeOk;
  U16 nSampleReadCmdExeOk;
  U16 nVarListReadCmdExeOk;
  U16 nEventReadCrcOk;
  U16 nSampleReadCrcOk;
  U16 nVarListReadCrcOk;
} T_DIS_SD_STATICS;
__MRAM_DIS32_SECTION__ T_DIS_SD_STATICS tSdDis32Statistics;
//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

__RAM_DIS32_SECTION__  T_DIS32_ARCHIVE_SD tDIS32SdInfo;

typedef struct
{
  U16 nSectorData[SD_SECTOR_SZ/2];
}T_SECTOR_DATA;

__RAM_DIS32_SECTION__ T_SECTOR_DATA  aDISArchEventSD  [Q_DIS32_SD_BUFFERED_NUM * Q_SECTOR_NUM_EVENT_SZ];
__RAM_DIS32_SECTION__ T_SECTOR_DATA  aDISArchSampleSD [Q_SECTOR_NUM_SAMPLES_SZ];
__RAM_DIS32_SECTION__ T_SECTOR_DATA  aDISArchVarListSD[Q_SECTOR_NUM_VARLIST_SZ];


#define Q_RD_SD_ATTCH_STS_IDLE     0
#define Q_RD_SD_ATTCH_STS_CMD_ERR  1
#define Q_RD_SD_ATTCH_STS_FIFO_ERR 2
#define Q_RD_SD_ATTCH_STS_ONGOING  3
#define Q_RD_SD_ATTCH_STS_RD_ERR   4
#define Q_RD_SD_ATTCH_STS_RD_CRC   5
#define Q_RD_SD_ATTCH_STS_RD_OK    0xFF

volatile U16 nDIS32SdReqEventQuantity;
volatile U16 nDIS32SdReqEventIndex;
volatile U16 nDIS32SdReqOption;
volatile U16 nDIS32SdReqAttchSts;
volatile U16 nDIS32SdReqAttchCmdValid;

U16 nActReqEventQuantity;
U16 nActReqEventIndex;
U16 nActReqAttchEventIndex;
U16 nActReqAttchOption;
U16 nSdReqAttchCmdValidOld;
#ifdef TRY_AGAIN        
U16 nCRCErrContinueCnt[Q_DIS32_SD_BUFFERED_NUM];
#endif

U32 nEveFilTimr;
//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

typedef enum
{
  DIS32_SD_RD_WAIT_REQ,
  DIS32_SD_RD_REG_CMD,
  DIS32_SD_RD_WAIT_FNH,  
}EN_DIS32_SD_RD;
__SDRAM_DIS32_SECTION__ EN_DIS32_SD_RD enDIS32SdRdEveStep;
__SDRAM_DIS32_SECTION__ EN_DIS32_SD_RD enDIS32SdRdAttchStep;

U16 nNvmemInitOk;

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

T_DIS32_SD_OPTION tDis32SdOption;

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------
static void dis32SDEventInit(void);
//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

/**
 * @brief set erase command, let service handle it.
 */
void dis32NvmemClear(void)
{
  
  DIS32_SD_LOG("[DIS32 SD LOG] SD Diagnose Log is Erased by Dismon");  
  
  memset((void*)&tSdDis32Statistics,0, sizeof(tSdDis32Statistics));

  dis32SDEventInit();

  b_delete_events = 1;
}
/**
 * @brief Init all datas for working
 */
void dis32NvmemInit(void)
{
  if(nNvmemInitOk == 0)
  {
    dis32SDEventInit();
    
    memset((void*)aDISArchEventSD,   0, sizeof(aDISArchEventSD)  );
    memset((void*)aDISArchSampleSD,  0, sizeof(aDISArchSampleSD) );
    memset((void*)aDISArchVarListSD, 0, sizeof(aDISArchVarListSD));
    
    enDIS32SdRdEveStep   = DIS32_SD_RD_WAIT_REQ;
    enDIS32SdRdAttchStep = DIS32_SD_RD_WAIT_REQ;
    
    nDIS32SdReqEventQuantity = 0;
    nDIS32SdReqEventIndex    = 0;
    nDIS32SdReqOption        = 0;
    nDIS32SdReqAttchSts      = 0;
    nDIS32SdReqAttchCmdValid = 0;
    
    nActReqEventQuantity   = 0;
    nActReqEventIndex      = 0;
    nActReqAttchEventIndex = 0;
    nActReqAttchOption     = 0;
    nSdReqAttchCmdValidOld = 0;

    nNvmemInitOk = 1;

    tDis32SdOption.all       = 0;
    tDis32SdOption.bits.bCRC = 1;
    
  }
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Reset saved data in MRAM.
 * returns next serving state
 */
static void dis32SDEventInit(void)
{
  // reset saved data in mram
  memset((U8 *)&tDIS32SdInfo, 0, sizeof(T_DIS32_ARCHIVE_SD));
  
  tDIS32SdInfo.nDataValidStart   = Q_DIS32_VALID_FLAG;
  tDIS32SdInfo.nSDID             = 0;
  tDIS32SdInfo.nFIFODepth        = Q_DIS32_SD_BUFFERED_NUM;
  tDIS32SdInfo.nCapacityQuantity = Q_DIS_SD_N_EVENTS;
  tDIS32SdInfo.nDataValidEnd     = Q_DIS32_VALID_FLAG;
}


void fat_dis32SDReadEventProcess(void)
{
  char *pFilePath  = NULL;
  FILE *pFileEve   = NULL;
  
  if( enDIS32SdRdEveStep == DIS32_SD_RD_WAIT_REQ)
  {
    if((nDIS32SdReqEventQuantity != 0) && (nDIS32SdReqEventQuantity <= tDIS32SdInfo.nFIFODepth)&& ((nDIS32SdReqEventIndex+nDIS32SdReqEventQuantity) <= tDIS32SdInfo.nEventQuantity))
    {
      nActReqEventQuantity   = nDIS32SdReqEventQuantity; 
      nActReqEventIndex      = nDIS32SdReqEventIndex;
      enDIS32SdRdEveStep     = DIS32_SD_RD_REG_CMD;
      if(tDis32SdOption.bits.bTraceLog == 1)
      {
        DIS32_SD_LOG("[DIS32 RD EVE]: Dismon try read  %d events start %d index\n", nActReqEventQuantity, nActReqEventIndex);
      }
    }
  }
  
  if( enDIS32SdRdEveStep == DIS32_SD_RD_REG_CMD )
  {
    for(U16 i=0;i<nActReqEventQuantity;i++)
    {
      U16 index = (start_eve_idx_dis+nActReqEventIndex+i) % Q_DIS_SD_N_EVENTS;
      FRESULT fr = event_get_file_name(index, &pFilePath);
      if(fr == FR_OK)
      {
        pFileEve = fopen(pFilePath, "r");
        if(pFileEve != NULL)
        {
          nEveFilTimr = getTime_getMs();
          fr = fseek(pFileEve, nEveInfoLength,SEEK_SET);
          if(fr == FR_OK)
          {
            UINT br;
            br = fread((void*)&aDISArchEventSD[i], nEveArchLenLength, 1, pFileEve);
            if(br == 1)
            {
              if(tDis32SdOption.bits.bTraceLog == 1)
              {
                DIS32_SD_LOG("[DIS32 RD EVE]: Read %d Bytes from file[%d]: %s\n", nEveArchLenLength, index, pFilePath);
              }
            }
            else
            {
              DIS32_SD_ERR("[DIS32 RD EVE]:f_read[%s] failed[%d]\n", pFilePath,fr);
            }
          }
          else
          {
            DIS32_SD_ERR("[DIS32 RD EVE]:f_lseek[%s] failed[%d]\n", pFilePath,fr);
          }
          
          fclose(pFileEve);
          pFileEve = NULL;
        }
        else
        {
          DIS32_SD_ERR("[DIS32 RD EVE]:f_open[%s] failed[%d]\n", pFilePath,fr);
        }        
      }
      else
      {
        DIS32_SD_ERR("[DIS32 RD EVE]:event_get_file_name event[%d] failed\n", index);
      }
    }
  
    
    enDIS32SdRdEveStep = DIS32_SD_RD_WAIT_REQ;
    nDIS32SdReqEventQuantity = 0;
    nActReqEventQuantity = 0;
  }

}

FILE *pFileRd   = NULL;
//read sample or varlist 
void fat_dis32SDReadAttchProcess(void)
{
  char *pFilePath  = NULL;
  FRESULT fr = FR_OK;
  UINT br;
  static I16 eve_idx = -1;
  INT ret;

  //if time over, the current opened file object need close
  if(getTime_getMs() - nEveFilTimr > 2000)
  {
    if(pFileRd != NULL)
    {
      fclose(pFileRd);
      pFileRd   = NULL;
      
      if(tDis32SdOption.bits.bTraceLog == 1)
      {
        DIS32_SD_LOG("[DIS32 RD ATTCH]: Event File Closed Over Time\n");
      }
    }
  }
  
  switch(enDIS32SdRdAttchStep)
  {
    case DIS32_SD_RD_WAIT_REQ:
    {
      if(nDIS32SdReqAttchCmdValid == 1)
      {
        if(nDIS32SdReqEventIndex < tDIS32SdInfo.nEventQuantity) //index = 0,1,2...
        {
          if (((nDIS32SdReqOption & D_DIS32_SD_VARLIST_TYPE) == D_DIS32_SD_VARLIST_TYPE)||
              ((nDIS32SdReqOption & D_DIS32_SD_SAMPLE_TYPE ) == D_DIS32_SD_SAMPLE_TYPE))
          {
            nActReqAttchEventIndex = (start_eve_idx_dis + nDIS32SdReqEventIndex) % Q_DIS_SD_N_EVENTS;
            nActReqAttchOption     = nDIS32SdReqOption;

            if((eve_idx != nActReqAttchEventIndex)||(pFileRd == NULL))
            {
              //if event index is changed, the previous opened file object need close before open new file
              if(pFileRd != NULL)
              {
                fclose(pFileRd);
                pFileRd = NULL;
              }
              eve_idx = nActReqAttchEventIndex;
              fr = event_get_file_name(nActReqAttchEventIndex, &pFilePath);
              if(fr == FR_OK)
              {                
                pFileRd = fopen(pFilePath, "r");
                if(pFileRd == NULL)
                {
                  DIS32_SD_ERR("[DIS32 RD ATTCH]:f_open [%s] of %d event failed[%d]\n", pFilePath, nActReqAttchEventIndex, fr);
                }
                else
                {
                  nEveFilTimr = getTime_getMs();
                }
              }
              else
              {
                DIS32_SD_ERR("[DIS32 RD ATTCH]: event_get_file_name 0x%04x of %d event failed\n", nActReqAttchOption, nActReqAttchEventIndex);
              }
            }
            else
            {
              fr = FR_OK;
            }
            

            if(fr != FR_OK)
            {
              nDIS32SdReqAttchSts    = Q_RD_SD_ATTCH_STS_RD_ERR;
            }
            else
            {
              nDIS32SdReqAttchSts    = Q_RD_SD_ATTCH_STS_ONGOING;
              enDIS32SdRdAttchStep   = DIS32_SD_RD_REG_CMD;
              if(tDis32SdOption.bits.bTraceLog == 1)
              {
                DIS32_SD_LOG("[DIS32 RD ATTCH]: Dismon try read attch 0x%04x of %d event\n", nActReqAttchOption, nActReqAttchEventIndex);
              }
            }
          }
          else
          {
            nDIS32SdReqAttchSts    = Q_RD_SD_ATTCH_STS_CMD_ERR;
          }
        }
        
        nDIS32SdReqAttchCmdValid = 0;
      }

    }
    break;
    case DIS32_SD_RD_REG_CMD:
    {
      if((nActReqAttchOption & D_DIS32_SD_VARLIST_TYPE) == D_DIS32_SD_VARLIST_TYPE)
      {
        ret = fseek(pFileRd, nEveInfoLength + nEveArchLenLength, SEEK_SET);
        if(ret == 0)
        {
          br = fread((void*)&aDISArchVarListSD, nEveVarListLength, 1, pFileRd);
          if(1 == br)
          {
            tSdDis32Statistics.nVarListReadCmdExeOk++;
            if(tDis32SdOption.bits.bTraceLog == 1)
            {
              DIS32_SD_LOG("[DIS32 RD VAR]: Varlist Read %d Bytes from file: %s\n", nEveVarListLength, pFilePath);
            }
          }
          else
          {
            tSdDis32Statistics.nVarListReadCmdExeErr++;
            DIS32_SD_ERR("[DIS32 RD VAR]: f_read error[%d]\n", fr);
          }
        }
        else
        {
          tSdDis32Statistics.nVarListReadCmdExeErr++;
          DIS32_SD_ERR("[DIS32 RD VAR]: f_lseek error[%d]\n", fr);
        }
      }
      
      if((nActReqAttchOption & D_DIS32_SD_SAMPLE_TYPE) == D_DIS32_SD_SAMPLE_TYPE)
      {
        if((nEveInfoLength + nEveArchLenLength + nEveVarListLength) != ftell(pFileRd))
        {
          ret = fseek(pFileRd, nEveInfoLength + nEveArchLenLength + nEveVarListLength, SEEK_SET);       
        }
        else
        {
          ret = FR_OK;
        }
        
        if(ret == FR_OK)
        {
          br = fread((void*)&aDISArchSampleSD, nEveSampleLength, 1, pFileRd);
          if(1 == br)
          {
            tSdDis32Statistics.nSampleReadCmdExeOk++;
            if(tDis32SdOption.bits.bTraceLog == 1)
            {
              DIS32_SD_LOG("[DIS32 RD SAMPLE]: Sample Read  %d Bytes from file: %s\n", nEveSampleLength, pFilePath);
            }
          }
          else
          {
            tSdDis32Statistics.nSampleReadCmdExeErr++;
            DIS32_SD_ERR("[DIS32 RD SAMPLE]: f_read error[%d]\n", fr);
          }
        }
        else
        {
          tSdDis32Statistics.nSampleReadCmdExeErr++;
          DIS32_SD_ERR("[DIS32 RD SAMPLE]: f_lseek error[%d]\n", fr);
        }
      }
//      fclose(pFileRd);

      enDIS32SdRdAttchStep   = DIS32_SD_RD_WAIT_REQ;
      nDIS32SdReqAttchSts    = (fr == FR_OK) ? Q_RD_SD_ATTCH_STS_RD_OK : Q_RD_SD_ATTCH_STS_RD_ERR;
    }
    break;
    case DIS32_SD_RD_WAIT_FNH:

    
    break;
    
  }
}

