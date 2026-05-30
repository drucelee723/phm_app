/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus_reg.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __INOBUS_REG_H__
#define __INOBUS_REG_H__

#include "inobus_cfg.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
#include <limits.h>     // CHAR_BIT
#include <stddef.h>     // NULL
#include <string.h>     // memset()

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
#define INOBUS_CHN_MAX 		  1U	  //Number of Channels
#define INOBUS_MBOX_NUM		  4U		//Max quantity of MBox Each Direction
#define INOBUS_LEN_MAX	    128U	//size of Words (MsgLen + MsgId + Data[126])

#define MBOX_WAIT_DLY				50U		//50 microsecond

typedef enum
{
  INO_ERR_NONE = 0,
  INO_ERR_MSGLEN,
  INO_ERR_MSGID,
  INO_ERR_FIFO,
  INO_ERR_MEMORY
} ENUM_INOBUS_RESULT;

//definition of channel config register
typedef struct
{
  U16 bMaster       : 1;
  U16 bSyncProducer : 1;
  U16               : 14;
} STRUCT_CHN_CFG;

//definition of channel status register
typedef struct
{
  U16 bCrcErr 			: 1;
  U16 bOnline 			: 1;
  U16 							: 14;
} STRUCT_CHN_STATUS;

//MESSAGE STATUS
typedef struct
{
  U16 enable	      : 1;
  U16 rx_full 	    : 1;
  U16 rx_ov 		    : 1;
  U16 tx_empty	    : 1;
  U16 lock_mcu	    : 1;
  U16 lock_fpga     : 1;
  U16 rx_new        : 1;
  U16 			        : 9;
} STRUCT_MSG_STATUS;

typedef union
{
  STRUCT_MSG_STATUS bit;
  U16               all;
}ST_MSG_STATUS;

typedef struct
{
  U16 nMsgLen;                    //from nMsgId to Data, self[nMsgLen] not included
  U16 nMsgId;
  U16 Data[INOBUS_LEN_MAX - 2U];	//nMsgLen+nMsgId
} STRUCT_MSG_DATA;

//TX MESSAGE
typedef struct
{
  U16                 nMsgId;
  U16                 nCycLo;
  U16                 nCycHi;
  STRUCT_MSG_STATUS   bMsgSt;
} STRUCT_TX_MSG;

#if 0
//TX MESSAGE
typedef struct
{
  volatile STRUCT_TX_MSG   stMsgInfo;
  volatile STRUCT_MSG_DATA tData;
} STRUCT_TX_MBOX;
#endif
//RX MESSAGE
typedef struct
{
  U16                 nMsgId;
  U16                 nFshnessLo;
  U16                 nFshnessHi;
  STRUCT_MSG_STATUS   bMsgSt;
} STRUCT_RX_MSG;

#if 0
//RX MESSAGE
typedef struct
{
  volatile STRUCT_RX_MSG    stMsgInfo;
  volatile STRUCT_MSG_DATA  tData;
} STRUCT_RX_MBOX;
#endif
//RX MESSAGE PERIOD
typedef struct
{
  volatile U16 prd_lo;
  volatile U16 prd_hi;
} STRUCT_RX_PRD;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------
typedef struct
{
  volatile STRUCT_CHN_CFG       	 sync_produce;
  volatile U16 				             sync_prd;
  volatile U16 				             period;
  volatile U16 				             common_txstatus;
  volatile U16 				             conn_txmsg_1of2;
  volatile U16 				             conn_txmsg_2of2;
  volatile U16 				             common_rxstatus;
  volatile U16 				             conn_rxmsg_1of2;
  volatile U16 				             conn_rxmsg_2of2;
  volatile STRUCT_CHN_STATUS       ino_state;
  volatile U16 				             msgId_err_cnt;
  volatile U16 				             crc_err_cnt;
  
  volatile STRUCT_TX_MSG           stTxMsg[INOBUS_MBOX_NUM];
  volatile STRUCT_RX_MSG           stRxMsg[INOBUS_MBOX_NUM];

  volatile STRUCT_RX_PRD           stRxPrd[INOBUS_MBOX_NUM];

  volatile STRUCT_MSG_DATA         tTxData[INOBUS_MBOX_NUM];
  volatile STRUCT_MSG_DATA         tRxData[INOBUS_MBOX_NUM];
} STRUCT_INOBUS_REGISTER;



//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//-- Constants for INOBUS offset address area in each channel
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//-- Constants for INOBUS interrupt Configuration
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//-- Defination of register address of Inobus for each channal
//-----------------------------------------------------------------------------
#define	Offset_sync_produce              0x100
#define	Offset_sync_prd                  0x102
#define	Offset_period                    0x104
#define	Offset_common_txstatus           0x106
#define	Offset_conn_txmsg_1of2           0x108
#define	Offset_conn_txmsg_2of2           0x10A
#define	Offset_common_rxstatus           0x10C
#define	Offset_conn_rxmsg_1of2           0x10E
#define	Offset_conn_rxmsg_2of2           0x110
#define	Offset_ino_state                 0x112
#define	Offset_msgId_err_cnt             0x114
#define	Offset_crc_err_cnt               0x116

#define	Offset_tx_box_msgId(box)         (0x118 + 8 * box)
#define	Offset_tx_box_prd_1of2(box)      (0x11A + 8 * box)
#define	Offset_tx_box_prd_2of2(box)      (0x11C + 8 * box)
#define	Offset_tx_box_status(box)        (0x11E + 8 * box)

#define	Offset_rx_box_msgId(box)         (0x138 + 8 * box)
#define	Offset_rx_box_updtim_1of2(box)   (0x13A + 8 * box)
#define	Offset_rx_box_updtim_2of2(box)   (0x13C + 8 * box)
#define	Offset_rx_box_status(box)        (0x13E + 8 * box)

#define	Offset_rx_box_prd_1of2(box)      (0x198 + 4 * box)
#define	Offset_rx_box_prd_2of2(box)      (0x19A + 4 * box)

#define	Offset_tx_data_msglen(box)       (0x200 + 0x100 * box)
#define	Offset_tx_data_msgId(box)        (0x202 + 0x100 * box)
#define	Offset_tx_data_data(box)         (0x204 + 0x100 * box)

#define	Offset_rx_data_msglen(box)       (0x600 + 0x100 * box)
#define	Offset_rx_data_msgId(box)        (0x602 + 0x100 * box)
#define	Offset_rx_data_data(box)         (0x604 + 0x100 * box)





void InobusSetNodeRole(U8 Chn, Bool bImMaster);
Bool InobusGetOnlineStatus(U8 Chn);
Bool InobusGetCrcStatus(U8 Chn);
Bool InobusSetSyncPeriod(U8 Chn, U16 nSyncPeriod_us);
Bool InobusSetBaudRate(U8 Chn, U32 Inobus_Freq_Khz);
void InobusSetHandShakeInfo(U8 Chn, U16 LoWord, U16 UpWord);
U16 InobusGetCrcErrCount(U8 Chn);
U16 InobusGetUnExpectedMsgCount(U8 Chn);
void InobusGetHandShakeInfo(U8 Chn, U16 *pLoWord, U16 *pUpWord);
void InobusMBoxInit(void);
void InobusMBoxChnInit(U16 Chn);
void InobusRxMBoxChnInit(U8 Chn, U8 Mbox);
void InobusTxMBoxChnInit(U8 Chn, U8 Mbox);
void InobusSetRxMboxPeriod(U8 Chn, U8 Mbox, U16 LoWord, U16 UpWord);
void InobusEnableTxMailBox(U8 Chn, U8 Mbox);
void InobusEnableRxMailBox(U8 Chn, U8 Mbox);
void InobusDisableTxMailBox(U8 Chn, U8 Mbox);
void InobusDisableRxMailBox(U8 Chn, U8 Mbox);
U8 InobusApplyRxMailBox(U8 Chn);
U8 InobusApplyTxMailBox(U8 Chn);
U8 InobusFindTxMailBox(U8 Chn, U16 nMsgId);
U8 InobusFindRxMailBox(U8 Chn, U16 nMsgId);
void InobusDisableTxMsgId(U8 Chn, U16 MsgId);
void InobusDisableRxMsgId(U8 Chn, U16 MsgId);
void InobusEnableTxMsgId(U8 Chn, U16 MsgId);
void InobusEnableRxMsgId(U8 Chn, U16 MsgId);
void InobusFreeTxMsgId(U8 Chn, U16 MsgId);
void InobusFreeRxMsgId(U8 Chn, U16 MsgId);
Bool IsTxMsgLocked(U8 Chn, U8 Mbox);
void TxMsgLock(U8 Chn, U8 Mbox);
void TxMsgUnLock(U8 Chn, U8 Mbox);
Bool IsRxMsgLocked(U8 Chn, U8 Mbox);
void RxMsgLock(U8 Chn, U8 Mbox);
void RxMsgUnLock(U8 Chn, U8 Mbox);
U16 GetRxMsgId(U8 Chn, U8 Mbox);
void SetRxMsgId(U8 Chn, U8 Mbox, U16 MsgId);
U32 GetRxMsgFreshness(U8 Chn, U8 Mbox);
U16 GetRxMsgLen(U8 Chn, U8 Mbox);
void SetTxMsgId(U8 Chn, U8 Mbox, U16 MsgId);
void SetTxMsgCycle(U8 Chn, U8 Mbox, U32 Cycle);
void SetTxMsgLen(U8 Chn, U8 Mbox, U16 nMsgLen);
Bool IsRxMsgNew(U8 Chn, U8 Mbox);
void GetRxData(U8 Chn, U8 Mbox, U8 numofBytes, U8 *pdata);
void SetTxData(U8 Chn, U8 Mbox, U8 numofBytes, U8 *pdata);
void InobusDelay(void);



#endif


