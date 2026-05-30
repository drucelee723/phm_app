#ifndef __TRDP_CFG_H__
#define __TRDP_CFG_H__

#include "trdp_private.h"
#include "trdp_cfg_default.h"
#include "trdp_cfg_remote.h"
#include "trdp_diag.h"

#define SELECT_MODE                 0   //select  mode: TRDP_OPTION_BLOCK and using callback functions
#define POLLING_MODE                1   //polling mode: TRDP_OPTION_NON_BLOCK and not providing callback functions

#define TRDP_RX_MODE                POLLING_MODE         
#define TRDP_BYTE_ORDER             LITTLE_ENDIAN

//-------------------------------------------------------------------------
//data structure defination for diagnose bit flag
//-------------------------------------------------------------------------
//defination for ConsumeHbOrSeq
#define CONSUME_NONE      0
#define CONSUME_HB        1
#define CONSUME_SEQ       2

typedef struct
{
   INT32          SeqCounter;      // SequenceCounter
   INT32          LastSeqCounter;
   INT32          FirstSeqCounter;
  UINT32          SeqCounterCnt;
  UINT32          SeqLostCnt;
  UINT32          LastestTime;     // ms
  UINT32          Interval;        // Interval between two continuous heartbeats 
  UINT32          Interval_M;      // Max of Interval
  UINT32          Freshness;       // The age of the heartbeat 
}STRUCT_SEQ_STAT;

typedef struct
{
  UINT32          HeartBeat;   // heartbeat
  UINT32          LastestTime;
  UINT32          Interval;    // Interval between two continuous heartbeats 
  UINT32          Interval_M;  // Max of Interval
	UINT32          Freshness;	 //The age of the heartbeat 
}STRUCT_HB_STAT;


//-------------------------------------------------------------------------
//data structure defination for local config
//-------------------------------------------------------------------------
typedef struct
{
    UINT32                  uiComId;
    UINT32                  uiComIdCycle;     //ms
    UINT32                  uiComIdTimeOut;   //ms
    UINT32                  uiComIdSize;      //byte
    UINT8                   ConsumeHbOrSeq;
    TRDP_IP_ADDR_T          uiDestIpAddr;
    UINT8                   uiSrcIpNum; 
    TRDP_IP_ADDR_T          uiSrcIpAddr[COMID_SRCIP_MAX];
    UINT8*                  pComIdDataBuf;
    TRDP_SUB_T              Handle;
}STRUCT_RX_COMID_INFO;

typedef struct
{
    TRDP_IP_ADDR_T     SrcIpAddr;
    TRDP_ERR_T         Err;
    TRDP_ERR_T         OldErr;
    STRUCT_SEQ_STAT    stSeqStat;
    STRUCT_HB_STAT     stHBStat;
    UINT8*             pDataBuf;
}STRUCT_RX_STAT;


typedef struct
{
    STRUCT_RX_COMID_INFO  stRxComIdInfo;
    STRUCT_RX_STAT        stRxStat[COMID_SRCIP_MAX];
}STRUCT_TRDP_COMID_RX;

typedef struct
{
    UINT32                  uiComId;
    UINT32                  uiComIdCycle;//ms
    UINT32                  uiComIdSize; //bytes
    TRDP_IP_ADDR_T          uiDestIpAddr;
    UINT8*                  pComIdDataBuf;
    TRDP_PUB_T              Handle;
    TRDP_ERR_T              Err;
}STRUCT_TRDP_COMID_TX;

typedef struct
{
 U16                  nRxComIdNum;
 U16                  nTxComIdNum;
 STRUCT_TRDP_COMID_RX stRxComId[COMID_RPD_MAX];
 STRUCT_TRDP_COMID_TX stTxComId[COMID_TPD_MAX];
}STRUCT_TRDP_COMID;

//-------------------------------------------------------------------------
//data structure defination for status bit flag
//-------------------------------------------------------------------------

typedef struct
{
	U16 bCfgChkOK     :1;
	U16 bConfigOK	  :1;
	U16 bTxEn         :1;
	U16 bRxEn         :1;
	U16 bComIdRxOK    :1;
	U16 bComIdTxOK    :1;
	U16 bFrameCntEn	  :1;
    U16 bDefCfg       :1; //use default config for test
	U16 			  :8;
}TRDP_FLAG_BIT;
typedef union
{
  TRDP_FLAG_BIT bit;
  U16           all;
}STRUCT_TRDP_FLAG;

typedef struct 
{
  UINT32            nStartTime;
  STRUCT_TRDP_FLAG  stTrdpFlag;
  ETH_TRDP_CFG_PARA stTrdpCfg;
  STRUCT_TRDP_COMID stTrdpComId;
  UINT8             ucComIdRxBuf[COMID_RPD_MAX*COMID_SIZE_MAX*COMID_SRCIP_MAX];
  UINT8             ucComIdTxBuf[COMID_TPD_MAX*COMID_SIZE_MAX];
}T_TRDP_CHN;
extern T_TRDP_CHN tTrdpChn[TRDP_CHN_MAX];


UINT32 OSMsecGet(void);
void trdp_cfg_init(en_trdp_chn chn);
UINT8 trdp_cfg_app_init(en_trdp_chn chn, ETH_TRDP_CFG_PARA *pCfg);
void trdp_config_init(en_trdp_chn chn, 
                      const char * eth_name,
                      TRDP_APP_SESSION_T*appHandle, 
	                    TRDP_PD_CONFIG_T  *pdConfiguration,
											TRDP_MD_CONFIG_T	*MdConfiguration,
	                    TRDP_PROCESS_CONFIG_T *processConfig);
void trdp_comid_tx_process(en_trdp_chn chn, TRDP_APP_SESSION_T appHandle);
void trdp_comid_rx_process(en_trdp_chn chn, TRDP_APP_SESSION_T appHandle);
void trdp_cancel_config(en_trdp_chn chn, TRDP_APP_SESSION_T appHandle);

#endif

