/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus_cfg.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __INOBUS_H__
#define __INOBUS_H__

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
#include "inobus_msg_cfg.h"
#include "inobus_msg_def.h"
#include "inobus_reg.h"
#include "inobus_pdmsg.h"
#include "inobus_mdmsg.h"
#include "inobus_diag.h"
#include "inobus_cfg.h"
#include "inobus_err.h"

#include "kwt_base.h"

/******************************************************
  MD MASTER       MD SLAVE  
------------      --------
| REQ_PUSH | ---> |     |
|          | <--- | ACK |
| REQ_PULL | ---> |     | 
|          | <--- | ACK |
|   SYN    | ---> |     |

*******************************************************/
typedef struct
{
  U16 bCh_Cfg     :1;
  U16 bMd_Cfg     :1;
  U16 bPd_Cfg     :1;
  U16 bRxMd_Ok    :1;    //Md Tx Ok
  U16 bTxMd_Ok    :1;    //Md Rx Ok
  U16 bSyn        :1;    //syn
  U16 bRxPd_Ok    :1;
  U16 bTxPd_Ok    :1;
  U16 bCrc        :1;
  U16 bComStart   :1;
  U16 bOnline     :1;
  U16             :3;
  U16 bPdEnable   :1;
  U16 bPushReq    :1;
  U16 bPullReq    :1;
}T_INOBUS_STAT_BIT;
typedef union
{
  T_INOBUS_STAT_BIT bit;
  U16               all;
}T_INOBUS_STAT;

typedef enum
{
  COM_IDLE,
  MD_INIT,
  MD_TX_REQ,
  MD_RX_ACK,
  MD_TX_SYN,
  MD_RX_REQ,
  MD_TX_ACK,
  MD_RX_SYN,
  PD_INIT,
  PD_PROC
} EN_INOBUS_PROCESS;


void InobusInit(void);
U16 InobusChnCfgInit(U16 Chn, ENUM_INOBUS_ROLE   enRole, U32 nBaudRate, U32 nSyncPeriod);
void InobusDiagProcess(U16 period);
STRUCT_MSG_STAT* InobusMsgStatusGet(U16 nChn, ENUM_INOBUS_DIR nDir, U16 nMsgId);
void InobusPdGetISR(U16 chn);
U16 InobusChnRxIntUsed(U16 chn);



#endif

