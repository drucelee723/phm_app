/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus_reg.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#include <limits.h>     // CHAR_BIT
#include <stddef.h>     // NULL
#include <string.h>     // memset()



#include "inobus_msg_cfg.h"
#include "inobus_err.h"
#include "inobus_pdmsg.h"
#include "inobus_diag.h"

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


//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

U16 InobusPdGetByMBoxIdx(ST_INOBUS_RX_MSG  *pInoRxMsg);
U16 InobusPdPutByMBoxIdx(U16 enInoChn, ST_INOBUS_TX_MSG  *pInoTxMsg);

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
void InobusDisableRxMsg(U16 enInoChn, U16 MsgId)
{
  U16 msg;

  for (msg = 0; msg < PDMSG_RXNUM_MAX; msg++)
  {
    if (MsgId == stInoChn[enInoChn].stRxMsg[msg].pMsgAttr->nMsgId)
    {
      stInoChn[enInoChn].stRxMsg[msg].stMsgCtrl.disable = True;
    }
  }
}

void InobusDisableTxMsg(U16 enInoChn, U16 MsgId)
{
  U16 msg;

  for (msg = 0; msg < PDMSG_TXNUM_MAX; msg++)
  {
    if (MsgId == stInoChn[enInoChn].stTxMsg[msg].pMsgAttr->nMsgId)
    {
      stInoChn[enInoChn].stRxMsg[msg].stMsgCtrl.disable = True;
    }
  }
}

void InobusEnableRxMsg(U16 enInoChn, U16 MsgId)
{
  U16 msg;

  for (msg = 0; msg < PDMSG_RXNUM_MAX; msg++)
  {
    if (MsgId == stInoChn[enInoChn].stRxMsg[msg].pMsgAttr->nMsgId)
    {
      stInoChn[enInoChn].stRxMsg[msg].stMsgCtrl.disable = False;
    }
  }
}


void InobusEnableTxMsg(U16 enInoChn, U16 MsgId)
{
  U16 msg;

  for (msg = 0; msg < PDMSG_TXNUM_MAX; msg++)
  {
    if (MsgId == stInoChn[enInoChn].stTxMsg[msg].pMsgAttr->nMsgId)
    {
      stInoChn[enInoChn].stTxMsg[msg].stMsgCtrl.disable = False;
    }
  }
}

U16 InobusPdGetByMBoxIdx(ST_INOBUS_RX_MSG  *pInoRxMsg)
{
  U16 ret = ERR_NONE;
  STRUCT_INOBUS_FRAME *pFrameData;
  U16 nCrc;
  U32 nSeqCnt;
  U16 nMsgId;
  U16 nMsgLen;

  STRUCT_MSG_DATA stRxMsg;
  
  if (ret == ERR_NONE)
  {
    if (IsRxMsgNew(pInoRxMsg->nInoChn,pInoRxMsg->nMBoxIdx) == True)
    {
      RxMsgLock(pInoRxMsg->nInoChn,pInoRxMsg->nMBoxIdx);

      GetRxData(pInoRxMsg->nInoChn, pInoRxMsg->nMBoxIdx, sizeof(U16)*(pInoRxMsg->pMsgAttr->nMsgLen+5u), (U8*)&stRxMsg);

      nMsgId  = stRxMsg.nMsgId;

      if (pInoRxMsg->pMsgAttr->nMsgId != nMsgId)
      {
        ret = ERR_MSGID;
        inobus_printf("[Inobus]:Pd Get - ERR_MSGID:%04x Vs %04x\n", nMsgId, pInoRxMsg->pMsgAttr->nMsgId);
      }

      nMsgLen = stRxMsg.nMsgLen;
      if ((pInoRxMsg->pMsgAttr->nMsgLen + FRM_HDR_LEN) != nMsgLen)
      {
        ret = ERR_MSGLEN;
        inobus_printf("[Inobus]:Pd Get[%04x] - ERR_MSGLEN:%04x Vs %04x\n", nMsgId, nMsgLen, pInoRxMsg->pMsgAttr->nMsgLen+FRM_HDR_LEN);
      }

      if (ret == ERR_NONE)
      {
        pFrameData = (STRUCT_INOBUS_FRAME *)(stRxMsg.Data);/*lint !e740 that ok*/

        if (pInoRxMsg->stMsgCtrl.crc_dis == False)
        {
          nCrc = crc16Array((U16*)&pFrameData->nSeqCntLo, 2U + pInoRxMsg->pMsgAttr->nMsgLen);

          if (nCrc == pFrameData->nCrcSum)
          {
            pInoRxMsg->nCrcSum = pFrameData->nCrcSum;

            nSeqCnt = (U32)pFrameData->nSeqCntLo | (U32)pFrameData->nSeqCntHi << 16U;

            if (pInoRxMsg->nSeqCnt != nSeqCnt)
            {
              pInoRxMsg->nSeqCnt           = nSeqCnt;
              pInoRxMsg->stMsgSt.bits.life_ok   = True;
              pInoRxMsg->stMsgSt.bits.com_start = True;
              pInoRxMsg->nLifeDeadTimr  = 0;
              pInoRxMsg->nRxLifeActive++;
              memcpy(pInoRxMsg->pMsgAttr->pBuffer, pFrameData->nUsrData, pInoRxMsg->pMsgAttr->nMsgLen * sizeof(U16));
            }
            else
            {
              ret = ERR_DATA_NOFRESH;
            }
          }
          else
          {
            inobus_printf("[Inobus]:Pd Get[%04x] - ERR_CHECKSUM:%04x Vs %04x\n", nMsgId, nCrc, pFrameData->nCrcSum);
            ret = ERR_CHECKSUM;
          }
        }
        else
        {
          nSeqCnt = (U32)pFrameData->nSeqCntLo | (U32)pFrameData->nSeqCntHi << 16U;

          if (pInoRxMsg->nSeqCnt != nSeqCnt)
          {
            pInoRxMsg->nSeqCnt           = nSeqCnt;
            pInoRxMsg->stMsgSt.bits.life_ok   = True;
            pInoRxMsg->stMsgSt.bits.com_start = True;
            pInoRxMsg->nLifeDeadTimr     = 0;
            pInoRxMsg->nRxLifeActive++;
            
            memcpy(pInoRxMsg->pMsgAttr->pBuffer, pFrameData->nUsrData, pInoRxMsg->pMsgAttr->nMsgLen * sizeof(U16));
          }
          else
          {
            ret = ERR_DATA_NOFRESH;
          }
        }
      }

      RxMsgUnLock(pInoRxMsg->nInoChn,pInoRxMsg->nMBoxIdx);
    }
    else
    {
      ret = ERR_DATA_NONEW;
    }
  }

  return ret;
}

U16 InobusPdPutByMBoxIdx(U16 enInoChn, ST_INOBUS_TX_MSG  *pInoTxMsg)
{
  U16 ret = ERR_NONE;

  STRUCT_INOBUS_FRAME *pFrameData;
  STRUCT_MSG_DATA stTxMsg;

  TxMsgLock(pInoTxMsg->nInoChn, pInoTxMsg->nMBoxIdx);
  
  stTxMsg.nMsgId = pInoTxMsg->pMsgAttr->nMsgId;
  stTxMsg.nMsgLen = pInoTxMsg->pMsgAttr->nMsgLen;
  
  pFrameData = (STRUCT_INOBUS_FRAME *)(stTxMsg.Data);/*lint !e740 that ok*/
  pFrameData->nSeqCntLo = (pInoTxMsg->nSeqCnt & 0x0000FFFF);
  pFrameData->nSeqCntHi = (pInoTxMsg->nSeqCnt & 0xFFFF0000) >> 16U;
  memcpy(pFrameData->nUsrData, pInoTxMsg->pMsgAttr->pBuffer, pInoTxMsg->pMsgAttr->nMsgLen * sizeof(U16));
  
  if (pInoTxMsg->stMsgCtrl.crc_dis == False)
  {
    pInoTxMsg->nCrcSum = crc16Array((U16*)&pFrameData->nSeqCntLo, 2U + pInoTxMsg->pMsgAttr->nMsgLen);
    pFrameData->nCrcSum = pInoTxMsg->nCrcSum;
  }

  SetTxData(pInoTxMsg->nInoChn, pInoTxMsg->nMBoxIdx, sizeof(U16)*(pInoTxMsg->pMsgAttr->nMsgLen+5u), (U8*)&stTxMsg);
  
  TxMsgUnLock(pInoTxMsg->nInoChn, pInoTxMsg->nMBoxIdx);

  if(pInoTxMsg->pMsgAttr->nCycle_us == 0)
  {
    InobusEnableTxMailBox(pInoTxMsg->nInoChn, pInoTxMsg->nMBoxIdx);
  }

  //update sequeece Counter after Mbox write finished
  if (pInoTxMsg->stMsgCtrl.seq_dis == False)
  {
    pInoTxMsg->nSeqCnt++;
  }


  return ret;
}

U16 InobusPdCfgInit(U16 Chn, ST_INOBUS_MSG_ATTR * pMsgAttr, U16 rx_swap, U16 tx_swap)
{
  U16 ret = ERR_NONE;
  STRUCT_INOBUS_CHN *pInoChn = NULL;
  ST_INOBUS_RX_MSG  *pInoRxMsg;
  ST_INOBUS_TX_MSG  *pInoTxMsg;
  U8 nMBoxIdx;
  STRUCT_INOBUS_FRAME *pFrameData;


  if (Chn < INOBUS_CHN_MAX)
  {
    pInoChn 		= &stInoChn[Chn];
  }

  //For diagnostic of Receive Message
  if (pMsgAttr->nDir == en_Dir_Rx)
  {
    pInoRxMsg = &(pInoChn->stRxMsg[pInoChn->nPdRxNum]);
    pInoRxMsg->pMsgAttr = pMsgAttr;
    memset(pInoRxMsg->pMsgAttr->pBuffer, 0, pInoRxMsg->pMsgAttr->nMsgLen * sizeof(U16));
    pInoRxMsg->nFrshLimit         = CYCLE_NUM_OF_TIMEOUT * pInoRxMsg->pMsgAttr->nCycle_us;
    pInoRxMsg->nLifeDeadLimit     = CYCLE_NUM_OF_TIMEOUT * pInoRxMsg->pMsgAttr->nCycle_us;
    pInoRxMsg->nRxLifeActive      = 0;
    pInoRxMsg->nLifeDeadTimr      = 0;
    pInoRxMsg->nTimeStampNow      = InobusGetTimeStamp();
    pInoRxMsg->nSeqTimePrev       = pInoRxMsg->nTimeStampNow;
    pInoRxMsg->diagPeriodMax      = 0;
    pInoRxMsg->diagPeriodMin      = U32_MAX;

    //Configuration Rx MailBox by Rx Message
    nMBoxIdx = InobusApplyRxMailBox(Chn);

    if (nMBoxIdx >= INOBUS_MBOX_NUM)
    {
      inobus_printf("[Inobus-%d]:Pd Register NOK] - ERR_MBOX_FULL\n", Chn);
      ret = ERR_MBOX_FULL;
      return ret;
    }
    InobusRxMBoxChnInit(Chn,nMBoxIdx);

    pInoRxMsg->nInoChn  = Chn;
    pInoRxMsg->nMBoxIdx = nMBoxIdx;
    SetRxMsgId(Chn, nMBoxIdx, pInoRxMsg->pMsgAttr->nMsgId);
    
    InobusSetRxMboxPeriod(Chn, nMBoxIdx, GetLoWord(pInoRxMsg->pMsgAttr->nCycle_us), GetHiWord(pInoRxMsg->pMsgAttr->nCycle_us));
    InobusEnableRxMailBox(Chn, nMBoxIdx);
    pInoRxMsg->stMsgCtrl.crc_dis = True;
    pInoRxMsg->stMsgCtrl.seq_dis = True;
    pInoRxMsg->stMsgCtrl.swap_u16 = rx_swap;
    pInoRxMsg->stMsgSt.bits.cfg_ok    = True;

    pInoChn->nPdRxNum++;
    inobus_printf("[Inobus-%d]:PD Register OK: Rx MsgId - 0x%04x applied mailbox - %d\n", Chn, pInoRxMsg->pMsgAttr->nMsgId, nMBoxIdx);
  }
  else
  {
    pInoTxMsg = &(pInoChn->stTxMsg[pInoChn->nPdTxNum]);
    pInoTxMsg->pMsgAttr = pMsgAttr;
    memset(pInoTxMsg->pMsgAttr->pBuffer, 0, pInoTxMsg->pMsgAttr->nMsgLen * sizeof(U16));

    nMBoxIdx = InobusApplyTxMailBox(Chn);

    if (nMBoxIdx >= INOBUS_MBOX_NUM)
    {
      inobus_printf("[Inobus-%d]:PD Register NOK - ERR_MBOX_FULL\n", Chn);
      ret = ERR_MBOX_FULL;
      return ret;
    }

    InobusTxMBoxChnInit(Chn,nMBoxIdx);
    //Configuration Tx MailBox by Tx Message
    pInoTxMsg->nInoChn  = Chn;
    pInoTxMsg->nMBoxIdx = nMBoxIdx;

    TxMsgLock(Chn,nMBoxIdx);
    SetTxMsgId(Chn,nMBoxIdx,    pInoTxMsg->pMsgAttr->nMsgId);   
    SetTxMsgCycle(Chn,nMBoxIdx, pInoTxMsg->pMsgAttr->nCycle_us);
    SetTxMsgLen(Chn,nMBoxIdx,   pInoTxMsg->pMsgAttr->nMsgLen + FRM_HDR_LEN);
    TxMsgUnLock(Chn,nMBoxIdx);

    InobusDelay();

    TxMsgLock(Chn,nMBoxIdx);
    SetTxMsgId(Chn,nMBoxIdx,    pInoTxMsg->pMsgAttr->nMsgId);
    SetTxMsgCycle(Chn,nMBoxIdx, pInoTxMsg->pMsgAttr->nCycle_us);
    SetTxMsgLen(Chn,nMBoxIdx,   pInoTxMsg->pMsgAttr->nMsgLen + FRM_HDR_LEN);
    TxMsgUnLock(Chn,nMBoxIdx);

    
    if(pInoTxMsg->pMsgAttr->nCycle_us != 0)
    {
      InobusEnableTxMailBox(Chn, nMBoxIdx);
    }
    pInoTxMsg->nTimeStampNow       = InobusGetTimeStamp();
    pInoTxMsg->nSeqTimePrev        = pInoTxMsg->nTimeStampNow;
    pInoTxMsg->nTxTimr             = 0;
    pInoTxMsg->diagPeriod          = 0;
    pInoTxMsg->diagPeriodMax       = 0;
    pInoTxMsg->diagPeriodMin       = U32_MAX;
    pInoTxMsg->stMsgCtrl.crc_dis   = True;
    pInoTxMsg->stMsgCtrl.seq_dis   = False;
    pInoTxMsg->stMsgCtrl.swap_u16  = tx_swap;
    pInoTxMsg->stMsgSt.bits.cfg_ok = True;
    pInoChn->nPdTxNum++;

    inobus_printf("[Inobus-%d]:PD Register OK: Tx MsgId - 0x%04x applied mailbox - %d\n", Chn, pInoTxMsg->pMsgAttr->nMsgId, nMBoxIdx);
  }

  return ret;
}


void InobusPdInit(void)
{

}

U16 InobusPdDataPut(U32 nPeriod_us, U16 nChn, U16 nMsgId)
{
  ST_INOBUS_TX_MSG  *pInoTxMsg = NULL;
  U16 ret = ERR_NONE;
  U16 i;


  if (nChn >= INOBUS_CHN_MAX)
  {
    ret = ERR_CHANNEL;

  }
  else if (InobusGetOnlineStatus(nChn) == False)
  {
    ret = ERR_OFFLINE;
  }
  else
  {

  }

  if (nChn < INOBUS_CHN_MAX)
  {
    for (i = 0; i < stInoChn[nChn].nPdTxNum; i++)
    {
      if (stInoChn[nChn].stTxMsg[i].pMsgAttr->nMsgId == nMsgId)
      {
        pInoTxMsg = &(stInoChn[nChn].stTxMsg[i]);
        break;
      }
    }
  }

  if (pInoTxMsg == NULL)
  {
    ret = ERR_MBOX_NOT_FOUND;
  }
  else if (pInoTxMsg->stMsgSt.bits.cfg_ok == False)
  {
    ret = ERR_MSGID_CFG;
  }
  else
  {

  }

  if (ret == ERR_NONE)
  {
    if (pInoTxMsg->stMsgCtrl.disable == False)
    {
      if ((pInoTxMsg->stMsgCtrl.tx_each == False)&&(pInoTxMsg->pMsgAttr->nCycle_us != 0))
      {
        if (pInoTxMsg->nTxTimr <= pInoTxMsg->pMsgAttr->nCycle_us)
        {
          pInoTxMsg->nTxTimr += nPeriod_us;
        }

        if (pInoTxMsg->nTxTimr >= pInoTxMsg->pMsgAttr->nCycle_us)
        {
          pInoTxMsg->nTxTimr = 0;
        }
      }
      else
      {
        pInoTxMsg->nTxTimr = 0;
      }

      if (pInoTxMsg->nTxTimr == 0)
      {
        ret = InobusPdPutByMBoxIdx(nChn, pInoTxMsg);
      }
    }

    InobusTxPdStatistics(nChn, pInoTxMsg);
  }

  pInoTxMsg->stMsgSt.bits.com_ok = (ret == ERR_NONE) ? 1 : 0;

  return ret;
}


U16 InobusPdDataGetISR(U16 nChn, U16 nMsgId)
{
  ST_INOBUS_RX_MSG  *pInoRxMsg = NULL;
  U16 ret = ERR_NONE;
  U16 i;
  
  if (nChn < INOBUS_CHN_MAX)
  {
    for (i = 0; i < stInoChn[nChn].nPdRxNum; i++)
    {
      if (stInoChn[nChn].stRxMsg[i].pMsgAttr->nMsgId == nMsgId)
      {
        pInoRxMsg = &(stInoChn[nChn].stRxMsg[i]);
        break;
      }
    }
  }
  
  if (pInoRxMsg->stMsgSt.bits.cfg_ok == False)
  {
    ret = ERR_MSGID_CFG;
  }

  if (ret == ERR_NONE)
  {
    //freshness diagnostic
    pInoRxMsg->nFreshness = GetRxMsgFreshness(pInoRxMsg->nInoChn, pInoRxMsg->nMBoxIdx);

    if (pInoRxMsg->nFreshness > pInoRxMsg->nFrshLimit)
    {
      pInoRxMsg->stMsgSt.bits.fsh_ok = False;
      ret = ERR_FSHNESS;
    }
    else
    {
      pInoRxMsg->stMsgSt.bits.fsh_ok = True;
    }

    if (pInoRxMsg->nFreshness > pInoRxMsg->nFreshnessMax)
    {
      pInoRxMsg->nFreshnessMax = pInoRxMsg->nFreshness;
    }

    if (pInoRxMsg->stMsgSt.bits.fsh_ok == True)
    {
      if (pInoRxMsg->stMsgCtrl.disable == False)
      {
        ret = InobusPdGetByMBoxIdx(pInoRxMsg);
      }
    }

    InobusRxPdStatistics(nChn, pInoRxMsg);

  }
	
  pInoRxMsg->nRetStat = ret;

	return ret;
  
}


U16 InobusPdDataGet(U32 nPeriod_us, U16 nChn, U16 nMsgId, STRUCT_MSG_STAT *pMsgSt)
{
  ST_INOBUS_RX_MSG  *pInoRxMsg = NULL;
  U16 ret = ERR_NONE;
  U16 i;


  if (nChn >= INOBUS_CHN_MAX)
  {
    ret = ERR_CHANNEL;

  }
  else if (InobusGetOnlineStatus(nChn) == False)
  {
    ret = ERR_OFFLINE;
  }
  else if (InobusGetCrcStatus(nChn) == True)
  {
    ret = ERR_CRC;
  }
  else
  {

  }

  if (nChn < INOBUS_CHN_MAX)
  {
    for (i = 0; i < stInoChn[nChn].nPdRxNum; i++)
    {
      if (stInoChn[nChn].stRxMsg[i].pMsgAttr->nMsgId == nMsgId)
      {
        pInoRxMsg = &(stInoChn[nChn].stRxMsg[i]);
        break;
      }
    }
  }

  if (pInoRxMsg == NULL)
  {
    inobus_printf("[Inobus-%d]:Pd Get[%04x] - ERR_MBOX_NOT_FOUND\n", nChn, nMsgId);
    ret = ERR_MBOX_NOT_FOUND;
  }
  else if (pInoRxMsg->stMsgSt.bits.cfg_ok == False)
  {
    ret = ERR_MSGID_CFG;
  }
  else
  {

  }

  if (ret == ERR_NONE)
  {
    if(stInoChn[nChn].stChnStat.Rx_Int == 0)
    {
      //freshness diagnostic
      pInoRxMsg->nFreshness = GetRxMsgFreshness(pInoRxMsg->nInoChn, pInoRxMsg->nMBoxIdx);
      
      if (pInoRxMsg->nFreshness > pInoRxMsg->nFrshLimit)
      {
        pInoRxMsg->stMsgSt.bits.fsh_ok = False;
        ret = ERR_FSHNESS;
      }
      else
      {
        pInoRxMsg->stMsgSt.bits.fsh_ok = True;
      }
      
      if (pInoRxMsg->nFreshness > pInoRxMsg->nFreshnessMax)
      {
        pInoRxMsg->nFreshnessMax = pInoRxMsg->nFreshness;
      }
      
      
      
      if (pInoRxMsg->stMsgSt.bits.fsh_ok == True)
      {
        if (pInoRxMsg->stMsgCtrl.disable == False)
        {
          ret = InobusPdGetByMBoxIdx(pInoRxMsg);
        }
      }
      
      InobusRxPdStatistics(nChn, pInoRxMsg);

    }
    else
    {
       ret = pInoRxMsg->nRetStat;
    }

    //Seq Countor(LifeSign) diagnostic
    if (pInoRxMsg->nRxLifeActive == 0)
    {
      pInoRxMsg->nLifeDeadTimr += nPeriod_us;

      if (pInoRxMsg->nLifeDeadTimr >= pInoRxMsg->nLifeDeadLimit)
      {
        pInoRxMsg->stMsgSt.bits.life_ok = False;
        ret = ERR_LIFE_ACTIVE;
      }
    }
    else
    {
      pInoRxMsg->nRxLifeActive = 0;
    }

    pInoRxMsg->stMsgSt.bits.com_ok = pInoRxMsg->stMsgSt.bits.fsh_ok & pInoRxMsg->stMsgSt.bits.life_ok;

    if (pInoRxMsg->stMsgCtrl.err_count_dis == False)
    {
      if (ret == ERR_NONE)
      {
        pInoRxMsg->nRxOKCtc++;
      }
      else if (ret == ERR_DATA_NOFRESH)
      {
        pInoRxMsg->nRxSameCtc++;
        ret = ERR_NONE;
      }
      else if (ret == ERR_DATA_NONEW)
      {
        pInoRxMsg->nRxNotComeCtc++;
        ret = ERR_NONE;
      }
      else if (ret == ERR_CHECKSUM)
      {
        pInoRxMsg->nCrcSumErrCnt++;
      }

      else if (ret == ERR_MSGLEN)
      {
        pInoRxMsg->nMsgLenErrCnt++;
      }

      else if (ret == ERR_MSGID)
      {
        pInoRxMsg->nMsgIdErrCnt++;
      }

      else
      {
        pInoRxMsg->nOthErrCtc++;
      }


      //Diagnostic Error Countor
      if ((pInoRxMsg->stMsgSt.bits.life_ok == False) && (pInoRxMsg->stMsgSt.bits.life_ok_o == True))
      {
        inobus_printf("[Inobus-%d]:Pd Get[%04x] - life NOK\n", nChn, nMsgId);
        pInoRxMsg->nLifeErrCtc++;
      }

      pInoRxMsg->stMsgSt.bits.life_ok_o = pInoRxMsg->stMsgSt.bits.life_ok;

      if ((pInoRxMsg->stMsgSt.bits.fsh_ok == False) && (pInoRxMsg->stMsgSt.bits.fsh_ok_o == True))
      {
        inobus_printf("[Inobus-%d]:Pd Get[%04x] - freshness NOK\n", nChn, nMsgId);
        pInoRxMsg->nFrshErrCtc++;
      }

      pInoRxMsg->stMsgSt.bits.fsh_ok_o = pInoRxMsg->stMsgSt.bits.fsh_ok;

      if ((pInoRxMsg->stMsgSt.bits.com_ok == False) && (pInoRxMsg->stMsgSt.bits.com_ok_o == True))
      {
        inobus_printf("[Inobus-%d]:Pd Get[%04x] - Commnuication NOK\n", nChn, nMsgId);
        pInoRxMsg->nRxErrCtc++;
        //  clear data buffer when receive error
        //    memset(pInoRxMsg->pMsgAttr->pBuffer,0,pInoRxMsg->pMsgAttr->nMsgLen*sizeof(U16));
      }

      pInoRxMsg->stMsgSt.bits.com_ok_o = pInoRxMsg->stMsgSt.bits.com_ok;
    }

    if(pMsgSt != NULL)
    {
      pMsgSt->all = pInoRxMsg->stMsgSt.all;
    }
  }

  return ret;
}




