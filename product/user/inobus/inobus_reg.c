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
#include "inobus_cfg.h"
#include "inobus_reg.h"
#include "inobus_err.h"
//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
STRUCT_INOBUS_REGISTER stInoReg[INOBUS_CHN_MAX]; 

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
#define inobus_reg_set(ch,reg,val)				(stInoReg[ch].reg = (U16)val)
#define inobus_reg_get(ch,reg)	    			(stInoReg[ch].reg)
#define inobus_reg_bitset(ch,reg,bit,val)	(stInoReg[ch].reg.bit = val)
#define inobus_reg_bitget(ch,reg,bit)	    (stInoReg[ch].reg.bit)
//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//-- Constants for INOBUS base address area for each channel
//-----------------------------------------------------------------------------




/*******************************************************************************
 * @brief Set Node master or slave and sync producer or consumer
 * @param[in] Chn - Channel Number
 * @param[in] bImMaster - Master Or Slave
 * @return void
**********************************************************************************/
void InobusSetNodeRole(U8 Chn, Bool bImMaster)
{
  if (bImMaster == True)
  {
    inobus_reg_bitset(Chn, sync_produce, bMaster, True);
    inobus_reg_bitset(Chn, sync_produce, bSyncProducer, True);    
  }
  else
  {
    inobus_reg_bitset(Chn, sync_produce, bMaster, False);
    inobus_reg_bitset(Chn, sync_produce, bSyncProducer, False);
  }
  fpga_spi_wt(Offset_sync_produce,2,OP_REG_WRT, &stInoReg[Chn].sync_produce);  
}

/*******************************************************************************
 * @brief Enable Send synchronization frame
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
Bool InobusGetOnlineStatus(U8 Chn)
{
  fpga_spi_rd(Offset_ino_state,2, &stInoReg[Chn].ino_state);  
  return (Bool)inobus_reg_bitget(Chn, ino_state, bOnline);
}

/*******************************************************************************
 * @brief Get CRC Status of current channel
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
Bool InobusGetCrcStatus(U8 Chn)
{
  fpga_spi_rd(Offset_ino_state,2, &stInoReg[Chn].ino_state);  
  return (Bool)inobus_reg_bitget(Chn, ino_state, bCrcErr);
}

/*******************************************************************************
 * @brief Enable Send synchronization frame
 * @param[in] Chn - Channel Number
 * @return void
 * nSyncPeriod : MicroSecond
**********************************************************************************/
Bool InobusSetSyncPeriod(U8 Chn, U16 nSyncPeriod_us)
{
  Bool ret = False;
  
  inobus_reg_set(Chn, sync_prd, nSyncPeriod_us);
  fpga_spi_wt(Offset_sync_prd,2, OP_REG_WRT, &stInoReg[Chn].sync_prd);  

  fpga_spi_rd(Offset_sync_prd,2, &stInoReg[Chn].sync_prd);  

  if(stInoReg[Chn].sync_prd != nSyncPeriod_us)
  {
    ret = True;
  }
	
	return ret;
}

/*******************************************************************************
 * @brief Set Node Role
 * @param[in] Chn - Channel Number
 * @param[in] bImMaster - Master Or Slave
 * @return void
**********************************************************************************/
Bool InobusSetBaudRate(U8 Chn, U32 Inobus_Freq_Khz)
{
	Bool ret = False;
  
	volatile U16 val;
  val = (100*1000 / Inobus_Freq_Khz) - 1u;
  
  inobus_reg_set(Chn, period, val);
  fpga_spi_wt(Offset_period,2, OP_REG_WRT, &stInoReg[Chn].period);  

  fpga_spi_rd(Offset_period,2, &stInoReg[Chn].period);  
	
//  rtos_aprintf("[Inobus-%d]:Channel Configure BaudRate - %d KHZ\n", Chn, Inobus_Freq_Khz);
  if(stInoReg[Chn].period != val)
  {
    ret = True;
  }
	return ret;
}


/*******************************************************************************
 * @brief Enable Send synchronization frame
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusSetHandShakeInfo(U8 Chn, U16 LoWord, U16 UpWord)
{
  inobus_reg_set(Chn, conn_txmsg_1of2, LoWord);
  fpga_spi_wt(Offset_conn_txmsg_1of2,2, OP_REG_WRT, &stInoReg[Chn].conn_txmsg_1of2);  
  
  inobus_reg_set(Chn, conn_txmsg_2of2, (UpWord & 0x00ffu));
  fpga_spi_wt(Offset_conn_txmsg_2of2,2, OP_REG_WRT, &stInoReg[Chn].conn_txmsg_2of2);  
}


/*******************************************************************************
 * @brief Enable Send synchronization frame
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
U16 InobusGetCrcErrCount(U8 Chn)
{
  fpga_spi_rd(Offset_crc_err_cnt,2, &stInoReg[Chn].crc_err_cnt);  
  return inobus_reg_get(Chn, crc_err_cnt);
}

/*******************************************************************************
 * @brief Enable Send synchronization frame
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
U16 InobusGetUnExpectedMsgCount(U8 Chn)
{
  fpga_spi_rd(Offset_msgId_err_cnt,2, &stInoReg[Chn].msgId_err_cnt);  
  return inobus_reg_get(Chn, msgId_err_cnt);
}

/*******************************************************************************
 * @brief Enable Send synchronization frame
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusGetHandShakeInfo(U8 Chn, U16 *pLoWord, U16 *pUpWord)
{
  fpga_spi_rd(Offset_conn_rxmsg_1of2,2, &stInoReg[Chn].conn_rxmsg_1of2);  
  fpga_spi_rd(Offset_conn_rxmsg_2of2,2, &stInoReg[Chn].conn_rxmsg_2of2);  
  
  *pLoWord = inobus_reg_get(Chn, conn_rxmsg_1of2);
  *pUpWord = inobus_reg_get(Chn, conn_rxmsg_2of2) & 0x00ff;
}


/*******************************************************************************
 * @brief Enable Send synchronization frame
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusMBoxInit(void)
{
  U16 Chn;

  for (Chn = 0; Chn < INOBUS_CHN_MAX; Chn++)
  {
    memset(&stInoReg, 0, sizeof(stInoReg));
    InobusMBoxChnInit(Chn);
  }
}


void InobusMBoxChnInit(U16 Chn)
{
  U16 Msg;
    
  for (Msg = 0; Msg < INOBUS_MBOX_NUM; Msg++)
  {
    InobusRxMBoxChnInit(Chn, Msg);
    InobusTxMBoxChnInit(Chn, Msg);
  }
}
/*******************************************************************************
 * @brief Initial mailbox address
 * @param[in] void
 * @return void
**********************************************************************************/

void InobusRxMBoxChnInit(U8 Chn, U8 Mbox)
{
  if ((Chn < INOBUS_CHN_MAX) && (Mbox < INOBUS_MBOX_NUM))
  {
    memset((void*)&stInoReg[Chn].stRxMsg[Mbox], 0, sizeof(STRUCT_RX_MSG));
    fpga_spi_wt(Offset_rx_box_msgId(Mbox), sizeof(STRUCT_RX_MSG), OP_REG_WRT, &stInoReg[Chn].stRxMsg[Mbox]);  
    
    memset((void*)&stInoReg[Chn].tRxData[Mbox], 0, sizeof(STRUCT_MSG_DATA));
    fpga_spi_wt(Offset_rx_data_msglen(Mbox), sizeof(STRUCT_MSG_DATA), OP_REG_WRT, &stInoReg[Chn].tRxData[Mbox]);  
  }
}

void InobusTxMBoxChnInit(U8 Chn, U8 Mbox)
{
  if ((Chn < INOBUS_CHN_MAX) && (Mbox < INOBUS_MBOX_NUM))
  {
    memset((void*)&stInoReg[Chn].stTxMsg[Mbox], 0, sizeof(STRUCT_TX_MSG));
    fpga_spi_wt(Offset_tx_box_msgId(Mbox), sizeof(STRUCT_TX_MSG), OP_REG_WRT, &stInoReg[Chn].stTxMsg[Mbox]);  


    memset((void*)&stInoReg[Chn].tTxData[Mbox], 0, sizeof(STRUCT_MSG_DATA));
    TxMsgLock(Chn, Mbox);
    fpga_spi_wt(Offset_tx_data_msglen(Mbox), sizeof(STRUCT_MSG_DATA), OP_REG_WRT, &stInoReg[Chn].tTxData[Mbox]);  
    TxMsgUnLock(Chn, Mbox);

    InobusDelay();

    TxMsgLock(Chn, Mbox);
    fpga_spi_wt(Offset_tx_data_msglen(Mbox), sizeof(STRUCT_MSG_DATA), OP_REG_WRT, &stInoReg[Chn].tTxData[Mbox]);  
    TxMsgUnLock(Chn, Mbox);
    
    InobusDelay();


  }
}


/*******************************************************************************
 * @brief Set Rx message period
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusSetRxMboxPeriod(U8 Chn, U8 Mbox, U16 LoWord, U16 UpWord)
{
  stInoReg[Chn].stRxPrd[Mbox].prd_hi = UpWord;
  stInoReg[Chn].stRxPrd[Mbox].prd_lo = LoWord;
  fpga_spi_wt(Offset_rx_box_prd_1of2(Mbox), sizeof(STRUCT_RX_PRD), OP_REG_WRT, &stInoReg[Chn].stRxPrd[Mbox]);  
}


/*******************************************************************************
 * @brief Enable Send synchronization frame
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusEnableTxMailBox(U8 Chn, U8 Mbox)
{
  ST_MSG_STATUS bMsgSt = {.all = 0};
  if ((Chn < INOBUS_CHN_MAX) && (Mbox < INOBUS_MBOX_NUM))
  {
    stInoReg[Chn].stTxMsg[Mbox].bMsgSt.enable = True;
    bMsgSt.bit.enable = 1;
    fpga_spi_wt(Offset_tx_box_status(Mbox), 2, OP_BIT_SET, &bMsgSt.all);  
  }
}

/*******************************************************************************
 * @brief Enable Send synchronization frame
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusEnableRxMailBox(U8 Chn, U8 Mbox)
{
  ST_MSG_STATUS bMsgSt = {.all = 0};
  if ((Chn < INOBUS_CHN_MAX) && (Mbox < INOBUS_MBOX_NUM))
  {
    stInoReg[Chn].stRxMsg[Mbox].bMsgSt.enable = True;
     
    bMsgSt.bit.enable = 1;
    fpga_spi_wt(Offset_rx_box_status(Mbox), 2, OP_BIT_SET, &bMsgSt.all);  
  }
}

/*******************************************************************************
 * @brief disable mailbox
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusDisableTxMailBox(U8 Chn, U8 Mbox)
{
  ST_MSG_STATUS bMsgSt = {.all = 0};
  if ((Chn < INOBUS_CHN_MAX) && (Mbox < INOBUS_MBOX_NUM))
  {
    stInoReg[Chn].stTxMsg[Mbox].bMsgSt.enable = 0;
     
    bMsgSt.bit.enable = 1;
    fpga_spi_wt(Offset_tx_box_status(Mbox), 2, OP_BIT_RESET, &bMsgSt.all);  
  }
}



/*******************************************************************************
 * @brief InobusDisableRxMsg
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusDisableRxMailBox(U8 Chn, U8 Mbox)
{
  ST_MSG_STATUS bMsgSt = {.all = 0};
  if ((Chn < INOBUS_CHN_MAX) && (Mbox < INOBUS_MBOX_NUM))
  {
    stInoReg[Chn].stRxMsg[Mbox].bMsgSt.enable = 0;
     
    bMsgSt.bit.enable = 1;
    fpga_spi_wt(Offset_rx_box_status(Mbox), 2, OP_BIT_RESET, &bMsgSt.all);  
  }
}

U8 InobusApplyRxMailBox(U8 Chn)
{
  U8 Mbox = U8_MAX;

  if (Chn < INOBUS_CHN_MAX)
  {
    //check mailbox which is not "enable"
    for (Mbox = 0; Mbox < INOBUS_MBOX_NUM; Mbox++)
    {
      if (stInoReg[Chn].stRxMsg[Mbox].nMsgId == 0)
      {
        return Mbox;
      }
    }
  }

  return Mbox;
}


U8 InobusApplyTxMailBox(U8 Chn)
{
  U8 Mbox = U8_MAX;

  if (Chn < INOBUS_CHN_MAX)
  {
    //check mailbox which is not "enable"
    for (Mbox = 0; Mbox < INOBUS_MBOX_NUM; Mbox++)
    {
      if (stInoReg[Chn].stTxMsg[Mbox].nMsgId == 0)
      {
        return Mbox;
      }
    }
  }

  return Mbox;
}


U8 InobusFindTxMailBox(U8 Chn, U16 nMsgId)
{
  U8 Mbox = U8_MAX;

  if (Chn < INOBUS_CHN_MAX)
  {
    for (Mbox = 0; Mbox < INOBUS_MBOX_NUM; Mbox++)
    {
      if (stInoReg[Chn].stTxMsg[Mbox].nMsgId == nMsgId)
      {
        break;
      }
    }
  }

  return Mbox;
}


U8 InobusFindRxMailBox(U8 Chn, U16 nMsgId)
{
  U8 Mbox = U8_MAX;

  if (Chn < INOBUS_CHN_MAX)
  {
    for (Mbox = 0; Mbox < INOBUS_MBOX_NUM; Mbox++)
    {
      if (stInoReg[Chn].stRxMsg[Mbox].nMsgId == nMsgId)
      {
        break;
      }
    }
  }

  return Mbox;
}

/*******************************************************************************
 * @brief disable Tx MsgId
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusDisableTxMsgId(U8 Chn, U16 MsgId)
{
  U8 Mbox = U8_MAX;

  if (Chn < INOBUS_CHN_MAX)
  {
    Mbox = InobusFindTxMailBox(Chn, MsgId);

    if (Mbox < INOBUS_MBOX_NUM)
    {
      InobusDisableTxMailBox(Chn, Mbox);
    }
  }
}

/*******************************************************************************
 * @brief disable MsgId
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusDisableRxMsgId(U8 Chn, U16 MsgId)
{
  U8 Mbox = U8_MAX;

  if (Chn < INOBUS_CHN_MAX)
  {
    Mbox = InobusFindRxMailBox(Chn, MsgId);

    if (Mbox < INOBUS_MBOX_NUM)
    {
      InobusDisableRxMailBox(Chn, Mbox);
    }
  }
}

/*******************************************************************************
 * @brief enable Tx MsgId
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusEnableTxMsgId(U8 Chn, U16 MsgId)
{
  U8 Mbox = U8_MAX;

  if (Chn < INOBUS_CHN_MAX)
  {
    Mbox = InobusFindTxMailBox(Chn, MsgId);

    if (Mbox < INOBUS_MBOX_NUM)
    {
      InobusEnableTxMailBox(Chn, Mbox);
    }
  }
}

/*******************************************************************************
 * @brief Enable MsgId
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusEnableRxMsgId(U8 Chn, U16 MsgId)
{
  U8 Mbox = U8_MAX;

  if (Chn < INOBUS_CHN_MAX)
  {
    Mbox = InobusFindRxMailBox(Chn, MsgId);

    if (Mbox < INOBUS_MBOX_NUM)
    {
      InobusEnableRxMailBox(Chn, Mbox);
    }
  }
}

/*******************************************************************************
 * @brief disable Tx MsgId
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusFreeTxMsgId(U8 Chn, U16 MsgId)
{
  U8 Mbox = U8_MAX;

  if (Chn < INOBUS_CHN_MAX)
  {
    Mbox = InobusFindTxMailBox(Chn, MsgId);

    if (Mbox < INOBUS_MBOX_NUM)
    {
      InobusDisableTxMailBox(Chn, Mbox);

      SetTxMsgId(Chn,Mbox,0);
    }
  }
}

/*******************************************************************************
 * @brief disable MsgId
 * @param[in] Chn - Channel Number
 * @return void
**********************************************************************************/
void InobusFreeRxMsgId(U8 Chn, U16 MsgId)
{
  U8 Mbox = U8_MAX;

  if (Chn < INOBUS_CHN_MAX)
  {
    Mbox = InobusFindRxMailBox(Chn, MsgId);

    if (Mbox < INOBUS_MBOX_NUM)
    {
      InobusDisableRxMailBox(Chn, Mbox);
      SetRxMsgId(Chn,Mbox,0);
    }
  }
}


Bool IsTxMsgLocked(U8 Chn, U8 Mbox)
{
  fpga_spi_rd(Offset_tx_box_status(Mbox), 2, &stInoReg[Chn].stTxMsg[Mbox].bMsgSt);  
  return (Bool)stInoReg[Chn].stTxMsg[Mbox].bMsgSt.lock_fpga;
}

void TxMsgLock(U8 Chn, U8 Mbox)
{
  stInoReg[Chn].stTxMsg[Mbox].bMsgSt.lock_mcu = 1;
  
  ST_MSG_STATUS bMsgSt = {.all = 0};
   
  bMsgSt.bit.lock_mcu = 1;   
  fpga_spi_wt(Offset_tx_box_status(Mbox), 2, OP_BIT_SET, &bMsgSt.all);  
}

void TxMsgUnLock(U8 Chn, U8 Mbox)
{  
  stInoReg[Chn].stTxMsg[Mbox].bMsgSt.lock_mcu = 0;
  
  ST_MSG_STATUS bMsgSt = {.all = 0};
   
  bMsgSt.bit.lock_mcu = 1;
  fpga_spi_wt(Offset_tx_box_status(Mbox), 2, OP_BIT_RESET, &bMsgSt.all);  
}

Bool IsRxMsgLocked(U8 Chn, U8 Mbox)
{
  fpga_spi_rd(Offset_rx_box_status(Mbox), 2, &stInoReg[Chn].stRxMsg[Mbox].bMsgSt);  
  return (Bool)stInoReg[Chn].stRxMsg[Mbox].bMsgSt.lock_fpga;
}

void RxMsgLock(U8 Chn, U8 Mbox)
{
  stInoReg[Chn].stRxMsg[Mbox].bMsgSt.lock_mcu = 1;
  ST_MSG_STATUS bMsgSt = {.all = 0};
   
  bMsgSt.bit.lock_mcu = 1;
  fpga_spi_wt(Offset_rx_box_status(Mbox), 2, OP_BIT_SET, &bMsgSt.all);  
}

void RxMsgUnLock(U8 Chn, U8 Mbox)
{
  stInoReg[Chn].stRxMsg[Mbox].bMsgSt.lock_mcu = 0;
  ST_MSG_STATUS bMsgSt = {.all = 0};
   
  bMsgSt.bit.lock_mcu = 1;
  fpga_spi_wt(Offset_rx_box_status(Mbox), 2, OP_BIT_RESET, &bMsgSt.all);  
}

U16 GetRxMsgId(U8 Chn, U8 Mbox)
{
  fpga_spi_rd(Offset_rx_data_msgId(Mbox), 2, &stInoReg[Chn].tRxData[Mbox].nMsgId);  
  return stInoReg[Chn].tRxData[Mbox].nMsgId;
}

void SetRxMsgId(U8 Chn, U8 Mbox, U16 MsgId)
{
  stInoReg[Chn].stRxMsg[Mbox].nMsgId = MsgId;
  fpga_spi_wt(Offset_rx_box_msgId(Mbox), 2, OP_REG_WRT, &stInoReg[Chn].stRxMsg[Mbox].nMsgId);  
  
  stInoReg[Chn].tRxData[Mbox].nMsgId = MsgId;
  fpga_spi_wt(Offset_rx_data_msgId(Mbox), 2, OP_REG_WRT, &stInoReg[Chn].tRxData[Mbox].nMsgId);  
}

U32 GetRxMsgFreshness(U8 Chn, U8 Mbox)
{
  U32 nFreshness;
  
  fpga_spi_rd(Offset_rx_box_updtim_1of2(Mbox), 2, &stInoReg[Chn].stRxMsg[Mbox].nFshnessLo);  
  fpga_spi_rd(Offset_rx_box_updtim_2of2(Mbox), 2, &stInoReg[Chn].stRxMsg[Mbox].nFshnessHi);  
  
  nFreshness = ((U32)stInoReg[Chn].stRxMsg[Mbox].nFshnessLo) | ((U32)stInoReg[Chn].stRxMsg[Mbox].nFshnessHi << 16U);
  return nFreshness;
}


U16 GetRxMsgLen(U8 Chn, U8 Mbox)
{
  fpga_spi_rd(Offset_rx_data_msgId(Mbox), 2, &stInoReg[Chn].tRxData[Mbox].nMsgLen);  
  return stInoReg[Chn].tRxData[Mbox].nMsgLen - 1U;	//MsgLen 
}

void GetRxData(U8 Chn, U8 Mbox, U8 numofBytes, U8 *pdata)
{
  fpga_spi_rd(Offset_rx_data_msglen(Mbox), numofBytes, &stInoReg[Chn].tRxData[Mbox]);  
  memcpy(pdata, (U8*)&stInoReg[Chn].tRxData[Mbox], numofBytes);
}

void SetTxMsgId(U8 Chn, U8 Mbox, U16 MsgId)
{
  stInoReg[Chn].stTxMsg[Mbox].nMsgId = MsgId;
  fpga_spi_wt(Offset_tx_box_msgId(Mbox), 2, OP_REG_WRT, &stInoReg[Chn].stTxMsg[Mbox].nMsgId);  
  
  stInoReg[Chn].tTxData[Mbox].nMsgId = MsgId;
  fpga_spi_wt(Offset_tx_data_msgId(Mbox), 2, OP_REG_WRT, &stInoReg[Chn].tTxData[Mbox].nMsgId);  

}

void SetTxMsgCycle(U8 Chn, U8 Mbox, U32 Cycle)
{
  stInoReg[Chn].stTxMsg[Mbox].nCycLo = (U16)(Cycle & 0x0000FFFF);
  fpga_spi_wt(Offset_tx_box_prd_1of2(Mbox), 2, OP_REG_WRT, &stInoReg[Chn].stTxMsg[Mbox].nCycLo);  
  
  stInoReg[Chn].stTxMsg[Mbox].nCycHi = (U16)((Cycle >> 16) & 0x0000FFFF);
  fpga_spi_wt(Offset_tx_box_prd_2of2(Mbox), 2, OP_REG_WRT, &stInoReg[Chn].stTxMsg[Mbox].nCycHi);  
}

void SetTxMsgLen(U8 Chn, U8 Mbox, U16 nMsgLen)
{
  stInoReg[Chn].tTxData[Mbox].nMsgLen = nMsgLen + 1U;		//MsgLen
  fpga_spi_wt(Offset_tx_data_msglen(Mbox), 2, OP_REG_WRT, &stInoReg[Chn].tTxData[Mbox].nMsgLen);  
  
}

void SetTxData(U8 Chn, U8 Mbox, U8 numofBytes, U8 *pdata)
{
  memcpy((U8*)&stInoReg[Chn].tTxData[Mbox], pdata, numofBytes);
  fpga_spi_wt(Offset_tx_data_msglen(Mbox), numofBytes, OP_REG_WRT, (U8*)&stInoReg[Chn].tTxData[Mbox]);  
}

Bool IsRxMsgNew(U8 Chn, U8 Mbox)
{
  fpga_spi_rd(Offset_tx_box_status(Mbox), 2, &stInoReg[Chn].stRxMsg[Mbox].bMsgSt);  
  return stInoReg[Chn].stRxMsg[Mbox].bMsgSt.rx_new;
}

void InobusDelay(void)
{

}


