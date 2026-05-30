/**
 * @file
 * @brief               BBOX chart recorder.
 * @par "Archive:"      BBOX
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         bbox.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    kingway
 * @updated             2021-03-07
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------
#include <string.h>
#include <limits.h>

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#include "ec1_lib_glib_vrs00736/crc16/crc16.h"
#include "ec1_lib_glib_vrs00736/rtc/rtc.h"
#include "fat_app.h"
#include "bbox_var_str.h"
#include "bbox.h"
#include "bbox_fat.h"
#include "dismonCfg.h"
//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

#define BBOX_SDRAM_SECTION  /* __attribute__ ((section (".sdram_bbox"))) */
#define BBOX_RAM_SECTION    /* __attribute__ ((section (".dma_ram")))    */
#define BBOX_MRAM_SECTION   /* __attribute__ ((section (".mram_bbox")))  */

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

Q_BBOX_VAR_INIT

U32 nBBoxSamplePeriod;
U32 nBBoxDefaultSamplePeriod = Q_BBOX_PERIOD;
U16 nBBoxVarActNum;
U16 nBBoxChartEnable;
U16 nBBoxVarSizeSum;
U16 nBBoxOnePointSZ;    //size of bytes
U16 nBBoxActualSize;
U16 nBBoxTotalSize;
U16 bBBoxIsSampling;
U16 nBBoxArrayClearCmd;
U16 nBBoxArrayClearFlag;
U16 bBBoxInitOk;
U16 nBBoxVarDefNum;
const U16 nBBoxChartMaxNum = Q_BBOX_N_VAR;      /**< Maximal number of variables in an on-line chart. */
T_BBOX_VAR aBBoxChr[Q_BBOX_N_VAR];       /**< Array of pointers to data for recording (0 - do not sample) */
U32 nStartSector;
U32 nSectorFullSize;
U32 nEndSector;

U16 bBBoxCreateNewCmd;
U32 nBBoxSampleTimr;

U16 g_nCRC;

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------


// --------------- for read bbox -------------------
#define BBOX_RD_BUF_SECTOR    16
#define BBOX_WT_BUF_SECTOR    1

BBOX_RAM_SECTION U8 aBBoxBufRdSD[SD_SECTOR_SZ*BBOX_RD_BUF_SECTOR];

typedef enum
{
  BBOX_SD_RD_WAIT_REQ,
  BBOX_SD_RD_REG_CMD,
  BBOX_SD_RD_WAIT_FNH,  
}EN_BBOX_SD_RD;

BBOX_SDRAM_SECTION EN_BBOX_SD_RD enBBoxSdRdStep;
BBOX_SDRAM_SECTION U32 nBBoxSdRdSectorStart;
BBOX_SDRAM_SECTION U16 nBBoxSdRdSectorNum;
BBOX_SDRAM_SECTION U32 nActBBoxSdRdSectorStart;
BBOX_SDRAM_SECTION U16 nActBBoxSdRdSectorNum;

typedef struct
{
  U16 nReadErr;
} T_BBOX_SD_STATICS;
T_BBOX_SD_STATICS tSdBBoxStatistics;

typedef struct
{
  U16 bEnable    :1;
  U16 bCRC_Wt    :1;
  U16 bCRC_Rd    :1;
  U16 bDataLog   :1;
  U16 bTraceLog  :1;
  U16 bForceErr  :1;
  U16 bCRCTest   :1;
  U16 bPrintOut  :1;
  U16            :9;
}ST_BBOX_SD_OPTION;

typedef union 
{
  U16                all;
  ST_BBOX_SD_OPTION bits;
}T_BBOX_SD_OPTION;
T_BBOX_SD_OPTION tBBoxSdOption = {.all = 0};

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

BBOX_SDRAM_SECTION T_BBOX_VAR_CRC     stBBoxVarSram;
BBOX_MRAM_SECTION  T_BBOX_VAR_MRAM    stBBoxVarMram;

BBOX_SDRAM_SECTION T_BBOX_VAR_STR_CRC stBBoxVarStrSram;
BBOX_MRAM_SECTION  T_BBOX_VAR_STR_CRC stBBoxVarStrMram;

T_BBOX_INFO        stBBoxInfo;


BBOX_SDRAM_SECTION U16 bBBoxClearCmd;
BBOX_SDRAM_SECTION U16 bBBoxWtVarCmd;
BBOX_SDRAM_SECTION U16 bBBoxWtVarCmdOk;

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------
BBOX_RAM_SECTION ST_BBOX_BUF stBboxBuf[BBOX_BUF_NUM];

U16 nBboxInBufOfs = 0;
U8  nBboxInBufIdx = 0;
U8  bBboxBuffStat = 0;
U16 nBboxOverWrite = 0;
U16 nBboxInCnt  = 0;
U8  nBboxOutBufIdx = 0;
U8  nBboxBuffRdyMax = 0;

char *pBboxName;
char  RdBboxPath[BBOX_FILE_PATH_LEN] = "/mnt/emmc/bbox/yyyymmddhhmmss_cccc_cccc.olbbox";
char  gBboxCfgPath[] = "/mnt/emmc/bbox/bbox.cfg";

static void BBoxDataIn(U8 *pPushData, U8 sz)
{
  for(U8 i=0;i<sz;i++)
  {
    stBboxBuf[nBboxInBufIdx].nBboxData[nBboxInBufOfs++] = pPushData[i];

    U16 len  = (tBBoxSdOption.bits.bCRC_Wt == 1) ? BBOX_BUF_LEN-2 : BBOX_BUF_LEN;
    if(nBboxInBufOfs == len)
    {
      //crc if needed
      if(tBBoxSdOption.bits.bCRC_Wt == 1)
      {
        stBboxBuf[nBboxInBufIdx].nCRC = crc16ArrayByte((U8 *)&stBboxBuf[nBboxInBufIdx], BBOX_BUF_LEN - 2u);
      }

      //mark buffer status
      if((bBboxBuffStat & (1u<<nBboxInBufIdx)) != 0)
      {
        nBboxOverWrite++;
      }
      bBboxBuffStat |= 1u<<nBboxInBufIdx;
      
      //reset bbox buffer offset
      nBboxInBufOfs = 0;

      //update bbox buffer index  
      nBboxInBufIdx++;
      if(nBboxInBufIdx == BBOX_BUF_NUM)
      {
        nBboxInBufIdx = 0;
      }
      
      //update bbox buffer counter  
      nBboxInCnt++;
      
    }
  }
}
//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------                                  


void BBoxMramArrayClear(void)
{
  if(nBBoxArrayClearCmd == 1)
  {
    rtos_kprintf("[BBOX]:BBox Clear Config Command Received\n");
    nBBoxArrayClearCmd = 0;
    memset(&stBBoxVarMram,    0 , sizeof(stBBoxVarMram));   
    memset(&stBBoxVarStrMram, 0 , sizeof(stBBoxVarStrMram));   
    nBBoxArrayClearFlag = 1;
  }
}

/**
 * @brief Samples data for chart recorder.
 * @param[in] nPeriod Period (ms) in which this function is being called.
 */
void BBoxChartRec(U16 nPeriod)
{
  U16 nI;

  if(bBBoxInitOk == 0)
  {
    return;
  }

  nBBoxSampleTimr += nPeriod;
  
  if(nBBoxSampleTimr >= nBBoxSamplePeriod)
  {
    
    nBBoxSampleTimr = 0;
    
    
    if (nBBoxChartEnable || tBBoxSdOption.bits.bEnable)
    {
      tBBoxSdOption.bits.bEnable = 0;
      //time alignment
      if(bbox_enable_time == RealTime_TD48)
      {
        return;
      }
      
      if(bbox_start_time == 0)
      {
        bbox_start_time = RealTime_TD48;
      }
      
      bBBoxIsSampling = 1;
      // counter
      bbox_sample_cnt++;
      BBoxDataIn((U8*)&bbox_sample_cnt,sizeof(bbox_sample_cnt));
      // Loop over all active variables:
      for (nI = 0; nI < nBBoxVarActNum; nI++)
      {
        // Test for the size of sampled variable:
        switch (aBBoxChr[nI].nType & 0x0F)
        {
          case 2:
            BBoxDataIn((U8*)aBBoxChr[nI].nAddress,sizeof(U16));
            break;
    
          case 4:
            BBoxDataIn((U8*)aBBoxChr[nI].nAddress,sizeof(U32));
            break;
            
          default:
            BBoxDataIn((U8*)aBBoxChr[nI].nAddress,sizeof(U8));
            break;
        }
      }
    
      nBBoxTotalSize  += nBBoxOnePointSZ;
    }
    bBBoxIsSampling = 0;
  }    
}

/**
 * @brief Initializes variables of BBOX recorder.
 */
void BBoxChartRecInit(void)
{
  U16 nI, nCrc;
  T_BBOX_VAR *pBBoxVar;

  //1.initial variable
  bBBoxInitOk         = 0;
  nBBoxChartEnable    = 0;
  bBBoxIsSampling     = 0;
  nBBoxVarActNum      = 0;
  nBBoxArrayClearCmd  = 0;
  nBBoxArrayClearFlag = 0;  

  nBBoxSampleTimr     = 0;
  bBBoxCreateNewCmd   = 0;

  nBboxInBufOfs       = 0;
  nBboxInBufIdx       = 0;
  bBboxBuffStat       = 0;
  nBboxOverWrite      = 0;
  nBboxInCnt       = 0;
  nBboxOutBufIdx      = 0;
  nBboxBuffRdyMax     = 0;

  nBBoxVarDefNum = sizeof(aBBoxVarInit)/sizeof(aBBoxVarInit[0]);

  U8 b_use_default_cfg = 0;

  FILE *pBboxCfg   = NULL;
  pBboxCfg = fopen(gBboxCfgPath, "r");
  if(pBboxCfg != NULL)
  {
    fread(&stBBoxVarMram,    sizeof(stBBoxVarMram),    1, pBboxCfg);  
    fread(&stBBoxVarStrMram, sizeof(stBBoxVarStrMram), 1, pBboxCfg);      
    rtos_kprintf( "[BBOX]:BBox Config File Load Success\n");       
    fclose(pBboxCfg);
    pBboxCfg = NULL;
  }
  else
  {
    rtos_kprintf( "[BBOX]:BBox Config File Load Failed\n");       
    stBBoxVarMram.nCRC = 0;
  }

  //2.check the bbox variable setting in mram
  nCrc = crc16ArrayByte((U8 *)&stBBoxVarMram, sizeof(T_BBOX_VAR_MRAM) - 2u);   // nCRC not included 
  //3.compute bbox variable actual used number
  //4.get bbox variable setting address 
  if(nCrc == stBBoxVarMram.nCRC)
  {
    if(stBBoxVarMram.nVarMapCrc == nMapVarCrc)
    {
      //if check ok
      pBBoxVar = stBBoxVarMram.tBBOXVar;
      /*for(int i =0 ; i < Q_BBOX_N_VAR;i++ )
      {
        if(stBBoxVarMram.tBBOXVar[i].nAddress !=0)
        {
          nBBoxVarActNum += 1;
        }
      } */
      
      nBBoxSamplePeriod   = (stBBoxVarMram.nSamplePeriod < Q_BBOX_PERIOD_MIN) ? Q_BBOX_PERIOD_MIN : stBBoxVarMram.nSamplePeriod;
      nBBoxSamplePeriod   = ((nBBoxSamplePeriod+(Q_BBOX_PERIOD_MIN-1u)) / Q_BBOX_PERIOD_MIN)*Q_BBOX_PERIOD_MIN;
      rtos_aprintf("[BBOX]:BBOX Using MRAM Config, %d variables at %d ms", nBBoxVarActNum, nBBoxSamplePeriod);
    }
    else
    {
      rtos_aprintf("[BBOX]:BBOX VarCfg Is NOT Suitable For Current VarTab:[%04X:%04X]", stBBoxVarMram.nVarMapCrc, nMapVarCrc);
      b_use_default_cfg = 1;
    }
  }  
  else
  {
    rtos_aprintf("[BBOX]:BBOX VarCfg CRC Wrong:[%04X:%04X]", nCrc, stBBoxVarMram.nCRC);
    b_use_default_cfg = 1;
  }
  
  //5.if mram error then use default setting "Q_BBOX_VAR_INIT"
  if(b_use_default_cfg == 1)
  {
    pBBoxVar = (T_BBOX_VAR *)aBBoxVarInit;
//    nBBoxVarActNum = nBBoxVarDefNum;
    nBBoxSamplePeriod   = nBBoxDefaultSamplePeriod;    
    memset(&stBBoxVarStrMram, 0 , sizeof(stBBoxVarStrMram));   //to use "aBboxVarStrConst" default variable string corresponding "aBBoxVarInit" variable
    rtos_aprintf("[BBOX]:BBOX Using Default Config, %d variables at %d ms", nBBoxVarActNum, nBBoxSamplePeriod);
  }

  //5 inital stBBoxVarSram
  memset((void*)&stBBoxVarSram, 0, sizeof(stBBoxVarSram));
  stBBoxVarSram.nSamplePeriod = nBBoxSamplePeriod;
  for (nI = 0; nI < Q_BBOX_N_VAR; nI++)
  {
    if((pBBoxVar[nI].nAddress != 0)&&(((pBBoxVar[nI].nType & 0x000f) == 1) || ((pBBoxVar[nI].nType & 0x000f) == 2) || ((pBBoxVar[nI].nType & 0x000f) == 4)))
    {
      stBBoxVarSram.tBBOXVar[nI].nAddress = pBBoxVar[nI].nAddress; 
      stBBoxVarSram.tBBOXVar[nI].nType    = pBBoxVar[nI].nType;
      nBBoxVarActNum++;
    }
    else
    {
      break;
    }

  }
  stBBoxVarSram.nCRC = crc16ArrayByte((U8 *)&stBBoxVarSram, sizeof(T_BBOX_VAR_CRC) - 2u);  

  //6.initial actual use struct "aBBoxChr"
  memset(aBBoxChr, 0, sizeof(aBBoxChr));
  nBBoxVarSizeSum = 0;
  printf("%s[%d] nBBoxVarActNum=%d\n", __func__, __LINE__, nBBoxVarActNum);
  for (nI = 0; nI < nBBoxVarActNum; nI++)
  {
    //6.from saved setting to run ram variable
    aBBoxChr[nI].nAddress = pBBoxVar[nI].nAddress;
    aBBoxChr[nI].nType    = pBBoxVar[nI].nType;
    //compute bbox variable sum size
    switch (aBBoxChr[nI].nType & 0x0F)
    {
      case 2:
        nBBoxVarSizeSum += sizeof(U16);
        break;

      case 4:
        nBBoxVarSizeSum += sizeof(U32);
        break;
        
      default:
        nBBoxVarSizeSum += sizeof(U8);
        break;
    }  
  }

  //7. "aBboxVarString" inital, from aBboxVarStrConst or stBBoxVarStrMram  
  nCrc = crc16ArrayByte((U8 *)&stBBoxVarStrMram, sizeof(T_BBOX_VAR_STR_CRC) - 2u);   // nCRC not included  
  if(nCrc != stBBoxVarStrMram.nCRC)
  {
    memcpy((void*)aBboxVarString,(void*)&aBboxVarStrConst,sizeof(ST_VARSTR)*Q_BBOX_N_VAR);
    rtos_aprintf("[BBOX]:BBOX Variables Set Config For Offline Using Default");
  }
  else
  {
    memcpy((void*)aBboxVarString,(void*)&stBBoxVarStrMram,sizeof(ST_VARSTR)*Q_BBOX_N_VAR);
    rtos_aprintf("[BBOX]:BBOX Variables Set Config For Offline Using MRAM");
  }


  nBBoxTotalSize  = 0;
  nBBoxOnePointSZ = sizeof(bbox_sample_cnt) + nBBoxVarSizeSum;
  rtos_aprintf("[BBOX]:BBOX nBBoxOnePointSZ = %d", nBBoxOnePointSZ);

  nStartSector    = BBOX_SECTOR_SD_START;
  nSectorFullSize = BBOX_SECTOR_CNT_MAX * BBOX_NUM_MAX;
  nEndSector      = nStartSector + nSectorFullSize;


  //7.initial buffer for read and write
  memset(aBBoxBufRdSD,  0, sizeof(aBBoxBufRdSD));

  memset((void*)&stBBoxInfo, 0, sizeof(T_BBOX_INFO));
  strncpy(stBBoxInfo.unit_name, lcfg_ram.SW_IDENT_STRING, sizeof(stBBoxInfo.unit_name));

  //9.initial for read and write bbox record
  enBBoxSdRdStep = BBOX_SD_RD_WAIT_REQ;
  nBBoxSdRdSectorStart    = 0;
  nBBoxSdRdSectorNum      = 0;
  nActBBoxSdRdSectorStart = 0;
  nActBBoxSdRdSectorNum   = 0;

  //10.initial for clear bbox record 
  bBBoxClearCmd   = 0;
  //11.initial for change bbox variable
  bBBoxWtVarCmd   = 0; 
    
  //12.bbox option for debug and control bit
//  tBBoxSdOption.all       = 0;

  //13.bbox Statistics
  memset((void*)&tSdBBoxStatistics, 0, sizeof(tSdBBoxStatistics));

  //14.initial ok flag
  bBBoxInitOk = 1;
  
  //15.enable bbox
//  nBBoxChartEnable = 1;
}

/**
 * @brief Change BBOX record variable.
 */

void BBoxChartReConfig(void)
{
  U16 nCrc1,nCrc2;
  
  if(bBBoxWtVarCmd == 1)
  {
    rtos_kprintf( "[BBOX]:BBox Chart ReConfig Command Received\n");
    bBBoxWtVarCmdOk = 0;
    // nCRC not included 
    nCrc1 = crc16ArrayByte((U8 *)&stBBoxVarSram,   sizeof(T_BBOX_VAR_CRC)     - 2u); 
    nCrc2 = crc16ArrayByte((U8 *)&stBBoxVarStrSram,sizeof(T_BBOX_VAR_STR_CRC) - 2u);   // nCRC not included  
    if((nCrc1 == stBBoxVarSram.nCRC)&&(nCrc2 == stBBoxVarStrSram.nCRC))
    {
      FILE *pBboxCfg   = NULL;
      pBboxCfg = fopen(gBboxCfgPath, "wb+");
      if(pBboxCfg != NULL)
      { 
        bBBoxWtVarCmdOk = 1;
        b_bbox_renew    = 1;
        
        memcpy((void*)&stBBoxVarMram, (void*)&stBBoxVarSram, sizeof(T_BBOX_VAR_CRC)-2U);
        stBBoxVarMram.nVarMapCrc  = nMapVarCrc;
        stBBoxVarMram.nCRC        = crc16ArrayByte((U8 *)&stBBoxVarMram,   sizeof(T_BBOX_VAR_MRAM) -2u);
        rtos_kprintf( "[BBOX]:BBox Chart ReConfig stBBoxVarMram.nCRC %04x\n",stBBoxVarMram.nCRC);       
        memcpy((void*)&stBBoxVarStrMram, (void*)&stBBoxVarStrSram, sizeof(T_BBOX_VAR_STR_CRC));
        fwrite(&stBBoxVarMram,    sizeof(stBBoxVarMram),    1, pBboxCfg);  
        fwrite(&stBBoxVarStrMram, sizeof(stBBoxVarStrMram), 1, pBboxCfg);
        fclose(pBboxCfg);
        pBboxCfg = NULL;
        rtos_kprintf( "[BBOX]:BBox Chart ReConfig Ok\n");       
      }
      else
      {
        rtos_kprintf( "[BBOX]:BBox Config Parameter Write Failed\n");       
      }
      

    }
    else
    {
      if(nCrc1 != stBBoxVarSram.nCRC)
      {
        rtos_kprintf( "[BBOX]:stBBoxVarSram CRC Wrong [%04x : %04x]\n", nCrc1, stBBoxVarSram.nCRC);
      }
      if(nCrc2 != stBBoxVarStrSram.nCRC)
      {
        rtos_kprintf( "[BBOX]:stBBoxVarStrSram CRC Wrong [%04x : %04x]\n", nCrc2, stBBoxVarStrSram.nCRC);
      }
    }
    bBBoxWtVarCmd = 0;
  }
}

/**
 * @brief Clear BBOX record.
 */
void BBoxClear(void)
{
  if(bBBoxClearCmd == 1)
  {
    rtos_kprintf( "[BBOX]:BBox Clear Command Received\n");
    bBBoxClearCmd = 0;
    //stop bbox sampling chart 
    nBBoxChartEnable = 0;
    
    nBBoxTotalSize   = 0;              
    
    memset(aBBoxBufRdSD, 0, sizeof(aBBoxBufRdSD));
    
    memset((void*)&stBBoxInfo, 0, sizeof(T_BBOX_INFO));
    strncpy(stBBoxInfo.unit_name, lcfg_ram.SW_IDENT_STRING, sizeof(stBBoxInfo.unit_name));
    
    b_bbox_delete    = 1;
  }
}


FILE   *pBboxRd = NULL;
U16     nSeekCounter = 0;
U32     nBBoxSdRdOpenSector = 0;

void fat_BBoxSDReadProcess(void)
{
  FRESULT fr  = FR_OK;
  UINT    br = 0;
  static I16     idx = -1;
  U32     read_bytes = 0;
  U32     read_ofs;


  if(tBBoxSdOption.bits.bCRCTest == 1)
  {
    g_nCRC = crc16ArrayByte((U16 *)&stBBoxInfo, sizeof(T_BBOX_INFO) - 2u);
    tBBoxSdOption.bits.bCRCTest = 0;
  }

  if(nBBoxSdRdOpenSector == 0xFFFFFFFF)
  {
    nBBoxSdRdOpenSector = 0;
    if(pBboxRd != NULL)
    {
      fclose(pBboxRd);
      pBboxRd = NULL;
    }
  }

  if(nBBoxSdRdOpenSector != 0)
  {
    idx = bbox_get_file_idx(nBBoxSdRdOpenSector);
    if(idx >= 0)
    {
      fr = bbox_get_file_name(idx, &pBboxName);
        
      if(fr == FR_OK)
      {
        //memcpy(&RdBboxPath[BBOX_PATH_LEN],pBboxName, BBOX_FILE_NAME_LEN);
        memcpy(&RdBboxPath[strlen(BBOX_PATH)+1],pBboxName, BBOX_FILE_NAME_LEN);
        pBboxRd = fopen(RdBboxPath, "r");
        if(pBboxRd == NULL)
        {
          if(tBBoxSdOption.bits.bPrintOut == 0)
          {
            rtos_kprintf( "[BBOX]:f_open file: %s error", RdBboxPath);
          }
          else
          {
            uart_printf( "[BBOX]:f_open file: %s error", RdBboxPath);
          }
        }
        else
        {
          fr = fseek(pBboxRd, nBboxHeadLength, SEEK_SET);
          if(fr != FR_OK)
          {
            if(tBBoxSdOption.bits.bPrintOut == 0)
            {
              rtos_kprintf( "[BBOX]:seek HeadLength error");
            }
            else
            {
              uart_printf("[BBOX]:seek HeadLength error");
            }
          }
        }
      }
    }
    nBBoxSdRdOpenSector = 0;
  }

  
  if((nBBoxSdRdSectorStart >= BBOX_SECTOR_SD_START)&&(nBBoxSdRdSectorNum <= BBOX_RD_BUF_SECTOR)&&(nBBoxSdRdSectorNum >= 1u))
  {
    nActBBoxSdRdSectorNum   = nBBoxSdRdSectorNum; 
    nActBBoxSdRdSectorStart = nBBoxSdRdSectorStart;
    enBBoxSdRdStep          = BBOX_SD_RD_REG_CMD;
    if(tBBoxSdOption.bits.bTraceLog == 1)
    {
      rtos_kprintf( "[BBOX]:Dismon Try Read %d Sectors Start %d", nActBBoxSdRdSectorNum, nActBBoxSdRdSectorStart);
    }

    if(pBboxRd == NULL)
    {
      fr = FR_ERR;
    }

    if(fr == FR_OK)
    {
      if(tBBoxSdOption.bits.bTraceLog == 1)
      {
        rtos_kprintf( "[BBOX]:Dismon Try Read %d file Start %d", idx, nActBBoxSdRdSectorStart);
      }
      read_ofs = bbox_get_file_offset(idx, nActBBoxSdRdSectorStart);
      if((read_ofs + nBboxHeadLength) != ftell(pBboxRd))
      {
        fr = fseek(pBboxRd, nBboxHeadLength+read_ofs, SEEK_SET);
        nSeekCounter++;
      }
        
      if(fr == FR_OK)
      {
        read_bytes = nActBBoxSdRdSectorNum*SD_SECTOR_SZ;
        br = fread((void*)aBBoxBufRdSD, read_bytes,1,pBboxRd);
        if(1 == br)
        {
          if(tBBoxSdOption.bits.bTraceLog == 1)
          {
            rtos_kprintf( "[BBOX]:Read %d Bytes from file: %s", read_bytes, RdBboxPath);
          }
        }
        else
        {
          if(tBBoxSdOption.bits.bPrintOut == 0)
          {
            rtos_kprintf( "[BBOX]:error[%d] Read [%d:%d] Bytes from file: %s", fr,read_bytes,br,RdBboxPath);
          }
          else
          {
            uart_printf("[BBOX]:error[%d] Read [%d:%d] Bytes from file: %s", fr,read_bytes,br,RdBboxPath);
          }
        }
      }
      else
      {
        if(tBBoxSdOption.bits.bPrintOut == 0)
        {
          rtos_kprintf( "[BBOX]:error[%d] f_lseek [%d] Bytes from file: %s", fr,nBboxHeadLength+read_ofs,RdBboxPath);
        }
        else
        {
          uart_printf("[BBOX]:error[%d] f_lseek [%d] Bytes from file: %s", fr,nBboxHeadLength+read_ofs,RdBboxPath);
        }
      }
    }
    
    enBBoxSdRdStep = BBOX_SD_RD_WAIT_REQ;
    nBBoxSdRdSectorStart    = 0;
    if(fr == FR_OK)
    {
      nBBoxSdRdSectorNum      = 0;
    }
    nActBBoxSdRdSectorStart = 0;
    nActBBoxSdRdSectorNum   = 0;
  }

}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

