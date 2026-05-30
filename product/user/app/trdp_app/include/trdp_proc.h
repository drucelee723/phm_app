/*
 * trdpProcess.h
 *
 *  Created on: 28. 11. 2021
 *      Author: david.ma
 */

#ifndef __TRDP_PROC_H__
#define __TRDP_PROC_H__

#include "trdp_cfg_remote.h"

typedef enum
{
  TRDP_INIT,
  TRDP_CFG_CHK,
  TRDP_CFG,
  TRDP_RUN,
}TRDP_PROCESS;

typedef struct
{
  TRDP_APP_SESSION_T     appHandle;  /*    Our identifier to the library instance    */
  TRDP_PROCESS           enTrdpProc;
  TRDP_PD_CONFIG_T      *p_pdConfiguration;
  TRDP_PROCESS_CONFIG_T *p_processConfig;

  U16 nTrdpCfgOkCnt;
  U16 nTrdpCfgNokCnt;
  U16 nTrdpTxPdCnt;
  U16 nTrdpRxPdCnt;
  U16 nTrdpInitCnt;
  U16 nTrdpCfgChkCnt;
  U16 nTrdpCfgCnt;
  U16 nTrdpRunCnt;
}T_TRDP_PROC;
extern T_TRDP_PROC tTrdpProc[TRDP_CHN_MAX];


void trdpProcess(en_trdp_chn chn, const char* entif, ETH_TRDP_CFG_PARA *pTrdpCfg);


#endif /* __TRDP_FW_H__ */

