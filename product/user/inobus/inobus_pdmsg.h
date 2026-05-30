/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus_pdmsg.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd 
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __INOBUS_PDMSG_H__
#define __INOBUS_PDMSG_H__

#include "inobus_cfg.h"
#include "inobus_reg.h"
#include "inobus_msg_def.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
#define INO_COM_NOK	0u
#define INO_COM_OK	1u

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
void InobusEnableRxMsg(U16 enInoChn, U16 MsgId);
void InobusEnableTxMsg(U16 enInoChn, U16 MsgId);
void InobusDisableRxMsg(U16 enInoChn, U16 MsgId);
void InobusDisableTxMsg(U16 enInoChn, U16 MsgId);
U16  InobusPdCfgInit(U16 Chn, ST_INOBUS_MSG_ATTR * pMsgAttr, U16 rx_swap, U16 tx_swap);
void InobusPdInit(void);
U16  InobusPdDataPut(U32 nPeriod_us, U16 nChn, U16 nMsgId);
U16  InobusPdDataGet(U32 nPeriod_us, U16 nChn, U16 nMsgId, STRUCT_MSG_STAT *pMsgSt);
U16  InobusPdDataGetISR(U16 nChn, U16 nMsgId);

#endif

