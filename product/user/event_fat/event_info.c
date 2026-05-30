#include <string.h>


#include "dis32_def.h"
#include "dis32_archive_ram.h"
#include "dis32_archive_fat.h"
#include "crc16/crc16.h"
#include "fat_app.h"
#include "event_info.h"
#include "dismonCfg.h"

T_ERR_FLAG  bErrFlag[Q_DIS_N_EVENTS];         // error flag

const U16 LenOf_stInfo    = sizeof(ST_INFO);
const U16 LenOf_stVarStr  = sizeof(ST_VARSTR);
const U16 LenOf_stEveHead = sizeof(EVE_HEAD);

SD_DATA_BUF_SECTION EVE_HEAD stEveHead;

U16 nEveFifoOutCnt;
U16 nEveFifoInNokCnt;
U16 nEveFifoInOkCnt;
U16 nEveFifoOutOkCnt;
U16 nEveFifoOutNokCnt;


extern const UINT16_X FlagA;
extern const UINT16_X FlagA2;

void event_head_init(void)
{
  U8 i;
  
  memset((void*)&stEveHead, 0, sizeof(stEveHead));
  
  strncpy(stEveHead.stInfo.IdentAPP,          lcfg.swIdentString,        strlen(lcfg.swIdentString));
  strncpy(stEveHead.stInfo.NameAPP,           lcfg.sw2App,               strlen(lcfg.sw2App));

  strncpy(stEveHead.stInfo.SW_IDENT_STRING,   lcfg_ram.SW_IDENT_STRING,  strlen(lcfg_ram.SW_IDENT_STRING));
  strncpy(stEveHead.stInfo.SW_ALLAPP_STRING,  lcfg_ram.SW_ALLAPP_STRING, strlen(lcfg_ram.SW_ALLAPP_STRING));
  strncpy(stEveHead.stInfo.SW_DEVICE,         lcfg_ram.SW_DEVICE,        strlen(lcfg_ram.SW_DEVICE));
  strncpy(stEveHead.stInfo.SW_UNIT,           lcfg_ram.SW_UNIT,          strlen(lcfg_ram.SW_UNIT));


  strncpy(stEveHead.stInfo.SW_VER,            lcfg.swVer,                strlen(lcfg.swVer));
  strncpy(stEveHead.stInfo.SW_VER_GLOBAL,     lcfg.swVerGlobal,          strlen(lcfg.swVerGlobal));
  strncpy(stEveHead.stInfo.SW_VER_DATE,       lcfg.swVerDate,            strlen(lcfg.swVerDate));
  strncpy(stEveHead.stInfo.SW_VER_LOCAL,      lcfg.swVerLocal,           strlen(lcfg.swVerLocal));
  strncpy(stEveHead.stInfo.SW_VER_LOCAL_DATE, lcfg.swVerLocalDate,       strlen(lcfg.swVerLocalDate));
  strncpy(stEveHead.stInfo.SW_VER_BUILD,      lcfg.swVerBuild,           strlen(lcfg.swVerBuild));
  strncpy(stEveHead.stInfo.SW_IDENT_HELP,     lcfg.swIdentHelp,          strlen(lcfg.swIdentHelp));
  strncpy(stEveHead.stInfo.SW_DATE_POZ,       lcfg.swDatePoz,            strlen(lcfg.swDatePoz));
  strncpy(stEveHead.stInfo.SW_DATE,           lcfg.swDate,               strlen(lcfg.swDate));
  strncpy(stEveHead.stInfo.SW_PERSON,         lcfg.swPerson,             strlen(lcfg.swPerson));
  
  stEveHead.stInfo.SW2_DATE_TIME              = lcfg.sw2DateTime;
  stEveHead.stInfo.SW2_VER_DIS                = lcfg.sw2VerDis;
  stEveHead.stInfo.SW2_VER_DEF                = lcfg.sw2VerDef;  
  stEveHead.stInfo.Flag1                      = FlagA;
  stEveHead.stInfo.Flag2[0]                   = FlagA2;  
  stEveHead.stInfo.Flag3[0]                   = lcfg.flagA3;

  stEveHead.nSamplePeriod    = Q_DIS_SAMPL_PER/100;  /**< Sampling period [ms] */
  stEveHead.nSampleVarNumMax = Q_DIS_N_PM;
  stEveHead.nVarlistNumMax   = Q_DIS_N_VAR;

  stEveHead.nVarlistNumAct = 0;
  for(i=0; i<Q_DIS_N_VAR; i++)
  {
    if((aVarlistVarString[i].var_type !=0) && (aVarlistVarString[i].name !=0))
    {
      stEveHead.nVarlistNumAct++;
      strncpy(stEveHead.stVarlist[i].name, aVarlistVarString[i].name, strlen(aVarlistVarString[i].name));
      stEveHead.stVarlist[i].var_type = aVarlistVarString[i].var_type;
    }
  }

  stEveHead.nSampleVarNumAct = 0;
  for(i=0; i<Q_DIS_N_PM; i++)
  {
    if((aSampleVarString[i].var_type !=0) && (aSampleVarString[i].name !=0))
    {
      
      stEveHead.nSampleVarNumAct++;  
      strncpy(stEveHead.stSample[i].name, aSampleVarString[i].name, strlen(aSampleVarString[i].name));
      stEveHead.stSample[i].var_type = aSampleVarString[i].var_type;
    }
  }

  stEveHead.nCRC = crc16ArrayByte((const U8*)&stEveHead.nSamplePeriod, (sizeof(EVE_HEAD)-sizeof(ST_INFO))-2u); 
}

void event_info_init(void)
{  
  nEveFifoOutCnt    = 0;
  nEveFifoInOkCnt   = 0;
  nEveFifoInNokCnt  = 0;
  nEveFifoOutOkCnt  = 0;
  nEveFifoOutNokCnt = 0;

}

void event_prev_errflag_save(U16 EventIdx)
{
  bErrFlag[EventIdx].nErr1[0] = nErrF1Mem;
  bErrFlag[EventIdx].nErr1[1] = nErrF2Mem;
  bErrFlag[EventIdx].nErr1[2] = nErrF3Mem;
  bErrFlag[EventIdx].nErr1[3] = nErrF4Mem;
  bErrFlag[EventIdx].nErr2[0] = nErrF5Mem;
  bErrFlag[EventIdx].nErr2[1] = nErrF6Mem;
                
  bErrFlag[EventIdx].nWar1[0] = nWarF1Mem;
  bErrFlag[EventIdx].nWar1[1] = nWarF2Mem;
  bErrFlag[EventIdx].nWar1[2] = nWarF3Mem;
  bErrFlag[EventIdx].nWar2[0] = nWarF4Mem;
  bErrFlag[EventIdx].nWar3[0] = nWarF5Mem;
  bErrFlag[EventIdx].nWar3[1] = nWarF6Mem;
                
  bErrFlag[EventIdx].nInf1[0] = nInfF1Mem;
  bErrFlag[EventIdx].nInf2[0] = nInfF2Mem;
}



