/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus_dismon.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#include <limits.h>     // CHAR_BIT
#include <stddef.h>     // NULL
#include <string.h>     // memset()
#include <stdio.h>      // printf


#include "inobus_cfg.h"
#include "inobus_msg_def.h"
#include "inobus_mdmsg.h"
#include "inobus_err.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
STRUCT_MSG_DATA stTxMsg;
STRUCT_MSG_DATA stRxMsg;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

static void SetTxMdMsg(STRUCT_MSG_DATA *pMsg, U16 Len) 
{
  pMsg->nMsgId = MD_MSG_ID;  
  pMsg->nMsgLen = Len + FRM_HDR_LEN;  
}
/*******************************************************************************
 * @brief     InobusMdLogIn
 * @param[in] nChn    - Message Belongs To Which Channel
 * @return 0-Register Success, others-Register Failed
**********************************************************************************/
static U16 InobusMdLogIn(U16 chn, U16 nMsgId, ENUM_INOBUS_DIR enDir)
{
  U16 ret = ERR_NONE;
  U8 mBox;

  if (chn > INOBUS_CHN_MAX)
  {
    ret = ERR_CHANNEL;
    return ret;
  }

  if (nMsgId <= USER_MSG_ID_MAX)
  {
    ret = ERR_MSGID;
    return ret;
  }

  if (enDir == en_Dir_Tx)
  {
    mBox = InobusApplyTxMailBox(chn);

    if (mBox >=  INOBUS_MBOX_NUM)
    {
      inobus_printf("[Inobus-%d]:Md Register NOK: Tx mailbox full\n", chn);
      ret = ERR_MBOX_FULL;
      return ret;
    }
    else
    {
      SetTxMsgId(chn, mBox, nMsgId);
      //tx mailbox is switch off when applied
      InobusDisableTxMailBox(chn, mBox);
      inobus_printf("[Inobus-%d]:Md Register OK: Tx MsgId - 0x%04x applied mailbox - %d\n", chn, nMsgId, mBox);
    }
  }
  else if (enDir == en_Dir_Rx)
  {
    mBox = InobusApplyRxMailBox(chn);

    if (mBox >=  INOBUS_MBOX_NUM)
    {
      inobus_printf("[Inobus-%d]:Md Register NOK: Rx mailbox full\n");
      ret = ERR_MBOX_FULL;
      return ret;
    }
    else
    {
      SetRxMsgId(chn, mBox, nMsgId);
      //tx mailbox is switch on when applied
      InobusEnableRxMailBox(chn, mBox);
      inobus_printf("[Inobus-%d]:Md Register OK: Rx MsgId - 0x%04x applied mailbox - %d\n", chn, nMsgId, mBox);
    }
  }
  else
  {
    ret = ERR_MSGDIR;
  }


  return ret;
}

/*******************************************************************************
 * @brief     InobusMdLogOut
 * @param[in] nChn - Channel
 * @return 0-Register Success, 1-Register Failed
**********************************************************************************/
static U16 InobusMdLogOut(U16 chn, U16 nMsgId, ENUM_INOBUS_DIR enDir)
{
  U16 ret = ERR_NONE;

  if (chn > INOBUS_CHN_MAX)
  {
    ret = ERR_CHANNEL;
    return ret;
  }

  if (enDir == en_Dir_Tx)
  {
    InobusFreeTxMsgId(chn, nMsgId);
    inobus_printf("[Inobus-%d]:Md LogOut OK: Tx MsgId - 0x%04x \n", chn, nMsgId);
  }
  else if (enDir == en_Dir_Rx)
  {
    InobusFreeRxMsgId(chn, nMsgId);
    inobus_printf("[Inobus-%d]:Md LogOut OK: Rx MsgId - 0x%04x \n", chn, nMsgId);
  }
  else
  {
    ret = ERR_MSGDIR;
  }

  return ret;
}


U16 InobusMdInit(U16 chn)
{
  U16 ret = ERR_NONE;

  ret |=  InobusMdLogIn(chn,MD_MSG_ID,en_Dir_Tx);
  ret |=  InobusMdLogIn(chn,MD_MSG_ID,en_Dir_Rx);

  return ret;
}

U16 InobusMdDeInit(U16 chn)
{
  U16 ret = ERR_NONE;

  ret |=  InobusMdLogOut(chn,MD_MSG_ID,en_Dir_Tx);
  ret |=  InobusMdLogOut(chn,MD_MSG_ID,en_Dir_Rx);

  return ret;
}


/*******************************************************************************
 * @brief     InobusMdPutReq
 * @param[in] nChn - Channel Number
 * @param[in] MsgAttr - PUSH / PULL
 * @param[in] pData - data buffer
 * @param[in] Len   - data length of word
 * @return    0 - success, others - failed
**********************************************************************************/
U16 InobusMdPutReq(U16 chn, U16 MsgAttr, U16 MsgSubId, U16 *pData, U16 Len)
{
  U16 ret = ERR_NONE;

  U8 mBox;
  STRUCT_INOBUS_FRAME *pFrameData = NULL;
  STRUCT_MD_REQ       *pMdData    = NULL;


  if (chn > INOBUS_CHN_MAX)
  {
    ret = ERR_CHANNEL;
  }
  else if (Len > MD_REQ_USR_LEN)
  {
    ret = ERR_MSGLEN;
  }  
  else if (InobusGetOnlineStatus(chn) == False)
  {
    ret = ERR_OFFLINE;
  }
  
  else
  {
    if (ret == ERR_NONE)
    {
      mBox = InobusFindTxMailBox(chn,MD_MSG_ID);
      if (mBox >=  INOBUS_MBOX_NUM)
      {
        ret = ERR_MSG_NOINIT;
      }
      else
      {
        TxMsgLock(chn, mBox);
        
        pFrameData = (STRUCT_INOBUS_FRAME *)(stTxMsg.Data);/*lint !e740 that ok size is 126 */
        pMdData    = (STRUCT_MD_REQ       *)(pFrameData->nUsrData); /*lint !e740 david.ma check */
        pMdData->MsgSubId = MsgSubId;
        pMdData->MsgAttr  = MsgAttr;
        
        if (pData != NULL)
        {        
          memcpy(pMdData->nData, pData, Len*sizeof(U16));
        }
        
        SetTxMdMsg(&stTxMsg, Len+MD_REQ_HDR_LEN);
        
        SetTxData(chn, mBox, sizeof(U16)*(Len+MD_REQ_HDR_LEN+5u), (U8*)&stTxMsg);
                
        TxMsgUnLock(chn, mBox);
        
        InobusEnableTxMailBox(chn, mBox);
        inobus_printf("[Inobus-%d]:Md Put Request - MsgAttr:%d, MsgSubId:%d, pData:0x%08x, len:%d\n", chn,MsgAttr,MsgSubId,pData,Len);
      }

    }
  }

  return ret;
}

/*******************************************************************************
 * @brief     InobusMdPutAck
 * @param[in] nChn - Channel Number
 * @param[in] MsgAttr - PUSH / PULL
 * @param[in] pData - data buffer
 * @param[in] Len   - data length of word
 * @return    0 - success, others - failed
**********************************************************************************/
U16 InobusMdPutAck(U16 chn, U16 ReqMsgId, U16 Ack, U16 *pData, U16 Len)
{
  U16 ret = ERR_NONE;

  U8 mBox;
  STRUCT_INOBUS_FRAME *pFrameData = NULL;
  STRUCT_MD_ACK       *pMdData    = NULL;

  if (chn > INOBUS_CHN_MAX)
  {
    ret = ERR_CHANNEL;
  }
  else if (Len > MD_ACK_USR_LEN)
  {
    ret = ERR_MSGLEN;
  }
  else if (InobusGetOnlineStatus(chn) == False)
  {
    ret = ERR_OFFLINE;
  }
  else
  {
    if (ret == ERR_NONE)
    {
      mBox = InobusFindTxMailBox(chn,MD_MSG_ID);
      if (mBox >=  INOBUS_MBOX_NUM)
      {
        ret = ERR_MSG_NOINIT;
      }
      else
      {
        TxMsgLock(chn, mBox);
        pFrameData = (STRUCT_INOBUS_FRAME *)(stTxMsg.Data);/*lint !e740 that ok size is 126 */
        pMdData    = (STRUCT_MD_ACK       *)(pFrameData->nUsrData);/*lint !e740 david.ma check */
        
        pMdData->MsgSubId = MD_ACK_SUBID;
        pMdData->ReqMsgId = ReqMsgId;
        pMdData->Ack      = Ack;
        
        if (pData != NULL)
        {
          memcpy(pMdData->nData, pData, Len*sizeof(U16));
        }
        
        SetTxMdMsg(&stTxMsg, Len+MD_ACK_HDR_LEN);
        SetTxData(chn, mBox, sizeof(U16)*(Len+MD_ACK_HDR_LEN+5u), (U8*)&stTxMsg);
        
        TxMsgUnLock(chn, mBox);
        InobusEnableTxMailBox(chn, mBox);
        inobus_printf("[Inobus-%d]:Md Put Ack - ReqMsgId:%d, pData:0x%08x, len:%d\n", chn,ReqMsgId,pData,Len);
      }

    }
  }

  return ret;
}

/*******************************************************************************
 * @brief     InobusMdPutSyn
 * @param[in] nChn - Channel Number
 * @return    0 - success, others - failed
**********************************************************************************/
U16 InobusMdPutSyn(U16 chn)
{
  U16 ret = ERR_NONE;

  U8 mBox;
  STRUCT_INOBUS_FRAME *pFrameData = NULL;
  U16                 *pMdData    = NULL;

  if (chn > INOBUS_CHN_MAX)
  {
    ret = ERR_CHANNEL;
  }
  else if (InobusGetOnlineStatus(chn) == False)
  {
    ret = ERR_OFFLINE;
  }
  else
  {
    if (ret == ERR_NONE)
    {
      mBox = InobusFindTxMailBox(chn,MD_MSG_ID);
      if (mBox >=  INOBUS_MBOX_NUM)
      {
        ret = ERR_MSG_NOINIT;
      }
      else
      {
        TxMsgLock(chn, mBox);
        pFrameData = (STRUCT_INOBUS_FRAME *)(stTxMsg.Data);/*lint !e740 that ok size is 126 */
        pMdData    =                        (pFrameData->nUsrData);/*lint !e740 david.ma check */
        
        pMdData[0] = MD_SYN_SUBID;
        
        SetTxMdMsg(&stTxMsg, MD_SYN_HDR_LEN);
        SetTxData(chn, mBox, sizeof(U16)*(MD_SYN_HDR_LEN+5u), (U8*)&stTxMsg);
                
        TxMsgUnLock(chn, mBox);
        InobusEnableTxMailBox(chn, mBox);
        inobus_printf("[Inobus-%d]:Md Put SYN\n", chn);
      }

    }
  }

  return ret;
}

/*******************************************************************************
 * @brief     InobusMdGetReq
 * @param[in] nChn  - Channel Number
 * @param[in] pData - data buffer
 * @param[in] pLen  - data lenth of words
 * @return    0 - success, others - failed
**********************************************************************************/
U16 InobusMdGetReq(U16 chn, U16 *pMsgAttr, U16 *pMsgSubId, U16 **pData, U16 *pLen)
{
  U16 ret = ERR_NONE;
  
  U8 mBox;
  STRUCT_INOBUS_FRAME *pFrameData = NULL;
  STRUCT_MD_REQ       *pMdData    = NULL;

  if (chn > INOBUS_CHN_MAX)
  {
    ret = ERR_CHANNEL;
  }
  else if (InobusGetOnlineStatus(chn) == False)
  {
    ret = ERR_OFFLINE;
  }
  else
  {
    mBox = InobusFindRxMailBox(chn,MD_MSG_ID);
    if (mBox >=  INOBUS_MBOX_NUM)
    {
      ret = ERR_MSG_NOINIT;
    }
    else
    {
      if (IsRxMsgNew(chn, mBox) == 1)
      {
        RxMsgLock(chn, mBox);
        
        GetRxData(chn, mBox, sizeof(stRxMsg), (U8*)&stRxMsg);
        
        pFrameData = (STRUCT_INOBUS_FRAME *)(stRxMsg.Data);/*lint !e740 that ok size is 126 */
        pMdData    = (STRUCT_MD_REQ       *)(pFrameData->nUsrData); /*lint !e740 david.ma check */
      
        (*pMsgAttr)   = pMdData->MsgAttr;
        (*pMsgSubId)  = pMdData->MsgSubId;
      
        if ((*pMsgAttr == MD_REQ_PUSH) || (*pMsgAttr == MD_REQ_NOACK))
        {
          U16 nMsgLen = stRxMsg.nMsgLen;
          if(nMsgLen > (FRM_HDR_LEN + MD_REQ_HDR_LEN))
          {
            (*pLen)  = nMsgLen - FRM_HDR_LEN - MD_REQ_HDR_LEN;
            (*pData) = pMdData->nData;
          }
          else
          {
            ret = ERR_MSGLEN;
          }
        }
        else if (pMdData->MsgAttr == MD_REQ_PULL)
        {
      
        }
        else
        {
          ret = ERR_MSG_ATTR;
        }
        inobus_printf("[Inobus-%d]:Md Get Request - MsgAttr:%d, MsgSubId:%d, pData:0x%08x, len:%d\n", chn,*pMsgAttr,*pMsgSubId,*pData,*pLen);
      
        RxMsgUnLock(chn, mBox);
      }
      else
      {
        ret = ERR_DATA_NONEW;
      }
    }
  }

	if(ret == ERR_NONE)
	{
		inobus_printf("[Inobus-%d]:Md Get Request - MsgAttr:%d, MsgSubId:%d, pData:0x%08x, len:%d\n", chn,*pMsgAttr,*pMsgSubId,*pData,*pLen);
	}
  return ret;
}

/*******************************************************************************
 * @brief     InobusMdGetAck
 * @param[in] nChn  - Channel Number
 * @param[in] pData - data buffer
 * @param[in] pLen  - data lenth of words
 * @return    0 - success, others - failed
**********************************************************************************/
U16 InobusMdGetAck(U16 chn,U16 ReqMsgId, U16 *pAck, U16 **pData, U16 *pLen)
{
  U16 ret = ERR_NONE;

  STRUCT_INOBUS_FRAME *pFrameData = NULL;
  STRUCT_MD_ACK       *pMdData    = NULL;
  U16 nActMdLen;
  U8 mBox;

  (*pData) = NULL;

  if (chn > INOBUS_CHN_MAX)
  {
    ret = ERR_CHANNEL;
  }
  else if ((*pLen) > MD_ACK_USR_LEN)
  {
    ret = ERR_MSGLEN;
  }
  else if (InobusGetOnlineStatus(chn) == False)
  {
    ret = ERR_OFFLINE;
  }
  else
  {
    
    mBox = InobusFindRxMailBox(chn,MD_MSG_ID);
    if (mBox >=  INOBUS_MBOX_NUM)
    {
      ret = ERR_MSG_NOINIT;
    }
    else
    {
      if (IsRxMsgNew(chn, mBox) == 1)
      {
        RxMsgLock(chn, mBox);

        GetRxData(chn, mBox, sizeof(stRxMsg), (U8*)&stRxMsg);
        
        pFrameData = (STRUCT_INOBUS_FRAME *)(stRxMsg.Data); /*lint !e740 that ok size is 126 */
        pMdData    = (STRUCT_MD_ACK       *)(pFrameData->nUsrData); /*lint !e740 david.ma check */
      
        if (MD_ACK_SUBID == pMdData->MsgSubId)
        {
          if (ReqMsgId == pMdData->ReqMsgId)
          {
            (*pAck) = pMdData->Ack;
      
            if ((*pAck) == ACK_OK)
            {
              nActMdLen = stRxMsg.nMsgLen- FRM_HDR_LEN - MD_ACK_HDR_LEN;
      
              if (nActMdLen < (*pLen))
              {
                (*pLen) = nActMdLen;
              }
              
              (*pData) = pMdData->nData;
              inobus_printf("[Inobus-%d]:Md Get ACK - ReqMsgId:%d, pData:0x%08x, len:%d\n", chn,ReqMsgId,*pData,*pLen);
            }
          }
          else
          {
            ret = ERR_MSG_SUBID;
          }
        }
        else
        {
          ret = ERR_MSG_ATTR;
        }
      
        RxMsgUnLock(chn, mBox);
      }
      else
      {
        ret = ERR_DATA_NONEW;
      }
    }
    
    inobus_printf("[Inobus-%d]:Md Get ACK Err[%d]- ReqMsgId:%d, pData:0x%08x, len:%d\n", chn,ret, ReqMsgId,*pData,*pLen);

  }

  return ret;
}

/*******************************************************************************
 * @brief     InobusMdGetSyn
 * @param[in] nChn  - Channel Number
 * @param[in] pData - data buffer
 * @param[in] pLen  - data lenth of words
 * @return    0 - success, others - failed
**********************************************************************************/
U16 InobusMdGetSyn(U16 chn)
{
  U16 ret = ERR_NONE;

  U8 mBox;
  STRUCT_INOBUS_FRAME *pFrameData = NULL;
  U16                 *pMdData    = NULL;

  if (chn > INOBUS_CHN_MAX)
  {
    ret = ERR_CHANNEL;
  }
  else if (InobusGetOnlineStatus(chn) == False)
  {
    ret = ERR_OFFLINE;
  }
  else
  {
    
    mBox = InobusFindRxMailBox(chn,MD_MSG_ID);
    if (mBox >=  INOBUS_MBOX_NUM)
    {
      ret = ERR_MSG_NOINIT;
    }
    else
    {
      if (IsRxMsgNew(chn, mBox) == 1)
      {
        RxMsgLock(chn, mBox);

        GetRxData(chn, mBox, sizeof(stRxMsg), (U8*)&stRxMsg);
        
        pFrameData = (STRUCT_INOBUS_FRAME *)(stRxMsg.Data); /*lint !e740 that ok size is 126 */
        pMdData    =                        (pFrameData->nUsrData); /*lint !e740 david.ma check */
      
        if (MD_SYN_SUBID == pMdData[0])
        {
          inobus_printf("[Inobus-%d]:Md Get SYN\n", chn);      
        }
        else
        {
          ret = ERR_MSG_ATTR;
        }
      
        RxMsgUnLock(chn, mBox);
      }
      else
      {
        ret = ERR_DATA_NONEW;
      }
    }
  }

  return ret;
}

