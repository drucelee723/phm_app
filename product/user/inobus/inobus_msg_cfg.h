/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus_frame.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd 
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __INOBUS_MSG_CFG_H__
#define __INOBUS_MSG_CFG_H__


#include "inobus_cfg.h"
#include "inobus_msg_def.h"





U16 InobusPdRegister (U16 nChn, U16 nMsgId, ENUM_INOBUS_DIR nDir, U32 nCycle_us, U16 nMsgLen, U16 *pBuffer, U16 rx_swap, U16 tx_swap);
U16 InobusChnRegister(U16 Chn, ENUM_INOBUS_ROLE   enRole, U32 nBaudRate, U32 nSyncPeriod);

/*=============================================================
  ===========   USER APPLICATION DEFINITION - CHANNEL =========
==============================================================*/
extern STRUCT_INO_CHN_INFO stInoChnCfgApp[INOBUS_CHN_MAX];

#endif

