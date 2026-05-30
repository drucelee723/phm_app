/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#include "inobus.h"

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

STRUCT_INOBUS_CHN     stInoChn[INOBUS_CHN_MAX];

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
void InobusInit(void)
{
  memset(stInoChn,       0, sizeof(STRUCT_INOBUS_CHN)  *INOBUS_CHN_MAX);
  memset(stInoChnCfgApp, 0, sizeof(STRUCT_INO_CHN_INFO)*INOBUS_CHN_MAX);
  InobusMBoxInit();
  InobusPdInit();
}


/*******************************************************************************
 * @brief     InobusChnCfgInit
 * @param[in] enInoChn - Channel Number
 * @param[in] bImMaster - Master Or Slave
 * @return 0-initial configuration success, 1-initial configuration failed
**********************************************************************************/
U16 InobusChnCfgInit(U16 Chn, ENUM_INOBUS_ROLE   enRole, U32 nBaudRate, U32 nSyncPeriod)
{
  U16 ret = ERR_NONE;
  STRUCT_INOBUS_CHN    *pInoChn     = NULL;

  if(ret == ERR_NONE)
  {
    if (Chn < INOBUS_CHN_MAX)
    {
    
      InobusMBoxChnInit(Chn);
      memset((void*)&stInoChnCfgApp[Chn], 0, sizeof(STRUCT_INO_CHN_INFO));
      memset((void*)&stInoChn[Chn],       0, sizeof(STRUCT_INOBUS_CHN));
    
      pInoChn = &stInoChn[Chn];
      pInoChn->enRole          = enRole;
      pInoChn->nBaudRate       = nBaudRate;
      pInoChn->nSyncPeriod     = nSyncPeriod;
      pInoChn->DiagDly         = INOBUS_DIAG_DLY;
    
      
      InobusSetNodeRole(Chn, (Bool)(pInoChn->enRole == en_Master));
    
      ret  = InobusSetBaudRate(Chn, pInoChn->nBaudRate);
      ret |= InobusSetSyncPeriod(Chn, (U16)pInoChn->nSyncPeriod);
      if(ret != True)
      {
        if (pInoChn->enRole == en_Master)
        {
          InobusSetHandShakeInfo(Chn, pInoChn->stHandShakeInfo.nDevSerial, pInoChn->stHandShakeInfo.nProdType);
        }
        else
        {
          InobusSetHandShakeInfo(Chn, pInoChn->stHandShakeInfo.nSlaveType, pInoChn->stHandShakeInfo.nSlaveVer);
        }
        
        pInoChn->stChnStat.Used   = True;
        pInoChn->stChnStat.CfgOk  = True;
        pInoChn->nInitCtc++;
      }
      else
      {
        ret = ERR_REG_ACCESS;
        inobus_printf("[Inobus-%d]:Channel Configure Failed - Register Access\n", Chn);
      }
    }
    else
    {
      ret = ERR_CHANNEL;
      inobus_printf("[Inobus-%d]:Channel Configure Failed - Channel Out Of Range\n", Chn);
    }
  }


  return ret;
}


STRUCT_MSG_STAT* InobusMsgStatusGet(U16 nChn, ENUM_INOBUS_DIR nDir, U16 nMsgId)
{

  STRUCT_INOBUS_CHN *pInoChn = &stInoChn[nChn];
  STRUCT_MSG_STAT   *pMsgSt  = NULL;
  U8 pd_idx;
  
  if(nDir == en_Dir_Rx)
  {
    for(pd_idx=0;pd_idx<pInoChn->nPdRxNum;pd_idx++)
    {
      if(nMsgId == pInoChn->stRxMsg[pd_idx].pMsgAttr->nMsgId)
      {
        pMsgSt = &pInoChn->stRxMsg[pd_idx].stMsgSt;
      }
    }
  }

  if(nDir == en_Dir_Tx)
  {
    for(pd_idx=0;pd_idx<pInoChn->nPdTxNum;pd_idx++)
    {
      if(nMsgId == pInoChn->stTxMsg[pd_idx].pMsgAttr->nMsgId)
      {
        pMsgSt = &pInoChn->stTxMsg[pd_idx].stMsgSt;
      }
    }
  }  

  return pMsgSt;
}


void InobusDiagProcess(U16 period)
{
  InobusHandShakeOnlineDiagnostic(period);
}

#if 0

U16 InobusChnRxIntUsed(U16 chn)
{
  return stInoChn[chn].stChnStat.Rx_Int;
}

void InobusPdGetISR(U16 chn)
{
  U16 i;
  if((stInoChn[chn].stChnStat.CfgOk == 1)&&(stInoChn[chn].stChnStat.Online == 1)&&(stInoChn[chn].stChnStat.Rx_Int == 1))
  {
    for(i=0;i<stInoChn[chn].nPdRxNum;i++)
    {
      if(fpgaInobusGetIntStat(chn,stInoChn[chn].stRxMsg[i].nMBoxIdx) != 0)
      {
        InobusPdDataGetISR(chn,stInoChn[chn].stRxMsg[i].pMsgAttr->nMsgId);
      }
    }
  }
}

#endif
