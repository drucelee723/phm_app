/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus_mdmsg.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd 
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __INOBUS_MDMSG_H__
#define __INOBUS_MDMSG_H__

#include "inobus_cfg.h"
#include "inobus_reg.h"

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
#define MD_MSG_ID         0x8000

#define MD_REQ_HDR_LEN    2u //MsgAttr MsgSubId 2word
#define MD_REQ_USR_LEN    (USER_DATA_MAX - MD_REQ_HDR_LEN)

#define MD_ACK_HDR_LEN    3u //MsgAttr MsgSubId Ack 3word
#define MD_ACK_USR_LEN    (USER_DATA_MAX - MD_ACK_HDR_LEN)

#define MD_SYN_HDR_LEN    1u //MsgSubId

/********MsgAttr**********/
//request - PUSH ACK
#define MD_REQ_PUSH   0x0001
//request - PUSH NO ACK
#define MD_REQ_NOACK  0x0002
//request - PULL
#define MD_REQ_PULL   0x0003

/********MsgSubId**********/
#define MD_ACK_SUBID      0xFFFF
#define MD_SYN_SUBID      0xFFFE

/*****Ack*********/
#define ACK_OK            0x0000
#define ACK_NOK           0x0001

/*****Ack DATA*********/
#define ACK_MSGATTR       0x0001
#define ACK_MSGSUBID      0x0002
#define ACK_MSGLEN        0x0003

typedef struct
{
  U16 MsgSubId;
  U16 MsgAttr;
  U16 nData[MD_REQ_USR_LEN];
} STRUCT_MD_REQ;

typedef struct
{
  U16 MsgSubId;
  U16 ReqMsgId;
  U16 Ack;
  U16 nData[MD_ACK_USR_LEN];
} STRUCT_MD_ACK;

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
U16 InobusMdInit  (U16 chn);
U16 InobusMdDeInit(U16 chn);
U16 InobusMdPutReq(U16 chn, U16   MsgAttr, U16   MsgSubId, U16  *pData, U16  Len);
U16 InobusMdGetReq(U16 chn, U16 *pMsgAttr, U16 *pMsgSubId, U16 **pData, U16 *pLen);
U16 InobusMdPutAck(U16 chn, U16 ReqMsgId,  U16   Ack,      U16  *pData, U16   Len);
U16 InobusMdGetAck(U16 chn, U16 ReqMsgId,  U16 *pAck,      U16 **pData, U16 *pLen);
U16 InobusMdPutSyn(U16 chn);
U16 InobusMdGetSyn(U16 chn);
#endif
