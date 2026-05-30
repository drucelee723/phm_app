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

#ifndef __INOBUS_MSG_DEF_H__
#define __INOBUS_MSG_DEF_H__


#include "inobus_cfg.h"
#include "inobus_reg.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
#define PDMSG_TXNUM_MAX         INOBUS_MBOX_NUM      //Max Number of Tx MBOX 
#define PDMSG_RXNUM_MAX         INOBUS_MBOX_NUM      //Max Number of Rx MBOX 

#define PDMSG_NUM_MAX           (PDMSG_TXNUM_MAX+PDMSG_RXNUM_MAX)       //Total Number of MBOX 
//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
#define INVALID_MSGID       0x0000
#define USER_MSG_ID_MAX     0x7FFF
//md message
#define CFG_MSG_ID          0x8000
#define ACK_MSG_ID          0x8001
#define SYN_MSG_ID          0x8002

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

#define USER_DATA_MAX     (INOBUS_LEN_MAX-5U)//128Words - 5Words(MsgLen + MsgId + CRC + SeqCounter)
#define FRM_HDR_LEN       (3u)// CRC + SeqCounter


typedef enum
{
  en_Master = 1,
  en_Slave
} ENUM_INOBUS_ROLE;

typedef enum
{
  en_Dir_Tx = 0,
  en_Dir_Rx
} ENUM_INOBUS_DIR;

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------
typedef struct
{
  U16             nMsgId;
  ENUM_INOBUS_DIR nDir;
  U32             nCycle_us;      //microsecond -us
  U16             nMsgLen;
  U16             *pBuffer;
} ST_INOBUS_MSG_ATTR;


typedef struct
{
  U16                           : 10;
  U16               Rx_Int      : 1;
  U16               CfgOk       : 1;
  U16               ReInitReq   : 1;
  U16               OnlineOld   : 1;
  U16               Online      : 1;
  U16               Used        : 1;
} ST_INOBUS_CHN_STAT;

typedef struct
{
  ENUM_INOBUS_ROLE   enRole;
  U16                nMsgNum;
  ST_INOBUS_MSG_ATTR stMsgAttr[PDMSG_NUM_MAX];
} STRUCT_INO_CHN_INFO;

typedef struct
{
  U16               nDevSerial;// Master Info(Low Byte of U16)
  U16               nProdType; // Master Info
  U16               nSlaveType;// Slave Info(Low Byte of U16)
  U16               nSlaveVer; // Slave Info
} ST_INOBUS_HANDSHAKE_INFO;

//MESSAGE STATUS
typedef struct
{
  U16                : 5;
  U16 com_ok_o       : 1;
  U16 fsh_ok_o       : 1;
  U16 life_ok_o      : 1;
  U16                : 1;
  U16 seq_ok         : 1;
  U16 com_ok         : 1;
  U16 fsh_ok         : 1;
  U16 life_ok        : 1;
  U16 diag_start     : 1;
  U16 com_start      : 1;
  U16 cfg_ok         : 1;
} ST_MSG_STAT;

typedef union
{
  ST_MSG_STAT bits;
  U16         all;
}STRUCT_MSG_STAT;

//MESSAGE CONTROL
typedef struct
{
  U16                : 9;
  U16 swap_u16       : 1;
  U16 prd_calc_dis   : 1;
  U16 err_count_dis  : 1;
  U16 tx_each        : 1;
  U16 seq_dis        : 1;
  U16 crc_dis        : 1;
  U16 disable        : 1;
} STRUCT_MSG_CTRL;

typedef struct
{
  ST_INOBUS_MSG_ATTR       *pMsgAttr;
  U8                        nInoChn ;                   ///< Inobus Channel Index
  U8                        nMBoxIdx;                   ///< MailBox Number Index
  STRUCT_MSG_CTRL           stMsgCtrl;
  STRUCT_MSG_STAT           stMsgSt;
  U16                       nRetStat;
  U16                       nRxOKCtc;                   ///< Counter of number of OK message
  U16                       nRxSameCtc;                 ///< Counter of number which is Sequece counter not update
  U16                       nRxNotComeCtc;              ///< Counter of number try to get frame
  U16                       nRxLifeActive;
  U32                       nLifeDeadTimr;              ///< unit: millisecond
  U32                       nLifeDeadLimit;             ///< unit: millisecond
  U16                       nCrcSum;                    ///< crc checksum
  U16                       nCrcSumErrCnt;              ///< crc checksum   error counter
  U16                       nMsgLenErrCnt;              ///< Msg Length counter
  U16                       nMsgIdErrCnt;               ///< Msg Id counter
  U16                       nSeqLostCtc;                ///< sequence counter Lost counter
  U16                       nLifeErrCtc;                ///< Counter of number of Life Timeout
  U16                       nFrshErrCtc;                ///< Counter of number of Freshness Timeout
  U16                       nRxErrCtc;                  ///< Counter of number of timeout message
  U16                       nOthErrCtc;                 ///< Counter of number of other errors
  U16                       nSeqDescendCtc;             ///< sequence descend
  U16                       nSeqLost;                   ///< sequence counter Lost
  U16                       nSeqLostMax;                ///< sequence counter Lost  - max
  U32                       nSeqCnt;                    ///< sequence counter
  U32                       nSeqCntOld;                 ///< sequence counter - Previous Value
  U32                       nFreshness;                 ///< age of received message
  U32                       nFrshLimit;                 ///< age of received message - Limit for diagnose rx error
  U32                       nFreshnessMax;              ///< age of received message - max
  //Period Diagnostic
  U32                       nTimeStampNow;              ///< Period of sending or receiving messages - Now
  U32                       nSeqTimePrev;               ///< TimeStamp of messages when seq changed - last
  U32                       diagPeriod;                 ///< Period of seq changed in receive message
  U32                       diagPeriodMax;              ///< Period of seq changed in receive message - max
  U32                       diagPeriodMin;              ///< Period of seq changed in receive message - min
} ST_INOBUS_RX_MSG;

typedef struct
{
  ST_INOBUS_MSG_ATTR       *pMsgAttr;
  U8                        nInoChn ;                   ///< Inobus Channel Index
  U8                        nMBoxIdx;                   ///< MailBox Number Index
  STRUCT_MSG_CTRL           stMsgCtrl;
  STRUCT_MSG_STAT           stMsgSt;
  U32                       nTxTimr;                    ///< Timer for Send Delay
  U16                       nCrcSum;                    ///< crc checksum
  U32                       nSeqCnt;                    ///< sequence counter
  U32                       nSeqCntOld;                 ///< sequence counter - Previous Value
  U32                       nTimeStampNow;              ///< Period of sending or receiving messages - Now
  U32                       nSeqTimePrev;               ///< TimeStamp of messages when seq changed - last
  U32                       diagPeriod;                 ///< Period of seq changed in receive message
  U32                       diagPeriodMax;              ///< Period of seq changed in receive message - max
  U32                       diagPeriodMin;              ///< Period of seq changed in receive message - min
} ST_INOBUS_TX_MSG;
//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
typedef struct
{
  ENUM_INOBUS_ROLE             enRole;
  U32                          nBaudRate;  //KHz
  U32                          nSyncPeriod;//us
  U16                          OnlineCnt;
  U16                          DiagDly;
  ST_INOBUS_CHN_STAT           stChnStat;
  ST_INOBUS_HANDSHAKE_INFO     stHandShakeInfo;
  U16                          nMsgIdErrCtc;
  U16                          nCrcErrCtc;
  U16                          nInitCtc;
  U16                          nPdRxNum;
  U16                          nPdTxNum;
  ST_INOBUS_RX_MSG             stRxMsg[PDMSG_RXNUM_MAX];
  ST_INOBUS_TX_MSG             stTxMsg[PDMSG_TXNUM_MAX];

} STRUCT_INOBUS_CHN;
extern STRUCT_INOBUS_CHN   stInoChn[INOBUS_CHN_MAX];


typedef struct
{
  U16   nCrcSum;
  U16   nSeqCntLo;
  U16   nSeqCntHi;
  U16   nUsrData[USER_DATA_MAX];
} STRUCT_INOBUS_FRAME;


#endif


