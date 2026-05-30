/******************************************************************************/
/**
 * @file            trdp_cfg.c
 *
 * @brief           configuration for trdp
 *
 * @details
 *
 * @note            Project: TCNOpen TRDP configuration
 *
 * @author
 *
 * @remarks This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
 *          If a copy of the MPL was not distributed with this file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *          Copyright Bombardier Transportation Inc. or its subsidiaries and others, 2013. All rights reserved.
 *
 */

#include <stdio.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "../../common/include/comm_func.h"
#include "trdp_if_light.h"
#include "trdp_cfg.h"

#if (MD_SUPPORT == 1)
#include "trdp_cfg_md.h"
#endif

#include "log.h"

#define TAG "TRDP_CFG"

#define rtos_kprintf      log_f_e
#define printf            log_f_e


const ETH_TRDP_CFG_PARA stTrdpCfgDefault = TRDP_COMID;

T_TRDP_CHN tTrdpChn[TRDP_CHN_MAX];

#include "kwt_base.h"
UINT32 OSMsecGet(void)
{
  return getTime_getMs();
}

U32 pdSrcIpAddr = 0;
U16 findMatchPd(en_trdp_chn chn, const TRDP_PD_INFO_T *pMsg, UINT32 dataSize, U8 *pPd, U8 *pIp)
{
    STRUCT_TRDP_COMID *pTrdpComId = &tTrdpChn[chn].stTrdpComId;
    UINT8 i = 0, j = 0; 
    pdSrcIpAddr = pMsg->srcIpAddr;
    printf("kwt:%s[%d] comid=%ld srcIpAddr=%ld\n", __func__, __LINE__, pMsg->comId, pMsg->srcIpAddr);
    for (i = 0; i < pTrdpComId->nRxComIdNum; i++)
    {   
        if ((pTrdpComId->stRxComId[i].stRxComIdInfo.uiComId == pMsg->comId) &&
            (pTrdpComId->stRxComId[i].stRxComIdInfo.uiComIdSize == dataSize || dataSize == 0))
        {
            for (j = 0; j < pTrdpComId->stRxComId[i].stRxComIdInfo.uiSrcIpNum; j++)
            {
                if ((pTrdpComId->stRxComId[i].stRxComIdInfo.uiSrcIpAddr[j] == pMsg->srcIpAddr) ||
                    (pTrdpComId->stRxComId[i].stRxComIdInfo.uiSrcIpAddr[j] == IP_ANY))
                {
                    *pPd = i;
                    *pIp = j;
                    return 1;
                }
            }
        }
    }

  return 0;
}

U32 rx_callback_counter = 0;
U32 rx_timeout_counter  = 0;
U32 rx_noerr_counter    = 0;

void trdp_comid_rx_callback(void *pRefCon,
                            TRDP_APP_SESSION_T appHandle,
                            const TRDP_PD_INFO_T *pMsg,
                            UINT8 *pData,
                            UINT32 dataSize)
{
  en_trdp_chn chn = *(en_trdp_chn *)pRefCon;
  STRUCT_TRDP_COMID *pTrdpComId = &tTrdpChn[chn].stTrdpComId;

  UINT8 pd = 0, ip = 0;
  UINT8 found = 0;

  rx_callback_counter++;
  
  found = findMatchPd(chn, pMsg, dataSize, &pd, &ip);
  if (found == 1)
  {
    pTrdpComId->stRxComId[pd].stRxStat[ip].Err = pMsg->resultCode;
  }

  /* Check why we have been called */
  switch (pMsg->resultCode)
  {
  case TRDP_NO_ERR:
  {
    if (found == 1)
    {
      rx_noerr_counter++;

      memcpy(pTrdpComId->stRxComId[pd].stRxStat[ip].pDataBuf, (void *)pData, dataSize);

      // frame sequeece diagnose
      trdp_frame_counter(chn, pd, ip, pMsg->seqCount);
      // for trdp_comid_statistics
      pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.SeqCounter = pMsg->seqCount;
    }
    else
    {
      trdp_unexpect_ip_record(chn, pMsg->srcIpAddr);
    }
  }
  break;

  case TRDP_TIMEOUT_ERR:
        rx_timeout_counter++;
    break;

  default:
    rtos_kprintf( "Error on packet received (ComID %d), err = %d\n",
                 pMsg->comId,
                 pMsg->resultCode);
    break;
  }
}

U32 tx_callback_counter = 0;
void trdp_comid_tx_callback(void *pRefCon,
                            TRDP_APP_SESSION_T appHandle,
                            const TRDP_PD_INFO_T *pMsg,
                            UINT8 *pData,
                            UINT32 dataSize)
{
  en_trdp_chn chn = *(en_trdp_chn *)pRefCon;
  STRUCT_TRDP_COMID *pTrdpComId = &tTrdpChn[chn].stTrdpComId;
  
  tx_callback_counter++;
  
  UINT8 pd;

  for (pd = 0; pd < pTrdpComId->nTxComIdNum; pd++)
  {
    if (pMsg->comId == pTrdpComId->stTxComId[pd].uiComId)
    {
      pTrdpComId->stTxComId[pd].Err = tlp_put(appHandle,
                                              pTrdpComId->stTxComId[pd].Handle,
                                              pTrdpComId->stTxComId[pd].pComIdDataBuf,
                                              pTrdpComId->stTxComId[pd].uiComIdSize);
      if (pTrdpComId->stTxComId[pd].Err != TRDP_NO_ERR)
      {
        break;
      }
    }
  }
}

void trdp_comid_rx_process(en_trdp_chn chn, TRDP_APP_SESSION_T appHandle)
{
  T_TRDP_CHN *pTrdpChn = &tTrdpChn[chn];
  STRUCT_TRDP_FLAG *pTrdpFlag = &pTrdpChn->stTrdpFlag;
  STRUCT_TRDP_COMID *pTrdpComId = &pTrdpChn->stTrdpComId;
  UINT8 pd;

  if (pTrdpFlag->bit.bConfigOK == FALSE)
  {
    return;
  }

  if (pTrdpFlag->bit.bRxEn == FALSE)
  {
    return;
  }

  for (pd = 0; pd < pTrdpComId->nRxComIdNum; pd++)
  {
    tlp_get(appHandle,
            pTrdpComId->stRxComId[pd].stRxComIdInfo.Handle,
            NULL,
            NULL,
            NULL);
  }
}

void trdp_comid_tx_process(en_trdp_chn chn, TRDP_APP_SESSION_T appHandle)
{
  T_TRDP_CHN *pTrdpChn = &tTrdpChn[chn];
  STRUCT_TRDP_COMID *pTrdpComId = &pTrdpChn->stTrdpComId;
  STRUCT_TRDP_FLAG *pTrdpFlag = &pTrdpChn->stTrdpFlag;
  UINT8 pd;

  if (pTrdpFlag->bit.bConfigOK == FALSE)
  {
    return;
  }

  if (pTrdpFlag->bit.bTxEn == FALSE)
  {
    return;
  }

  for (pd = 0; pd < pTrdpComId->nTxComIdNum; pd++)
  {

    pTrdpComId->stTxComId[pd].Err = tlp_put(appHandle,
                                            pTrdpComId->stTxComId[pd].Handle,
                                            pTrdpComId->stTxComId[pd].pComIdDataBuf,
                                            pTrdpComId->stTxComId[pd].uiComIdSize);
  }
}

void trdp_cfg_init(en_trdp_chn chn)
{
  T_TRDP_CHN *pTrdpChn = &tTrdpChn[chn];
  memset((void *)pTrdpChn, 0, sizeof(T_TRDP_CHN));
}

UINT8 trdp_cfg_app_init(en_trdp_chn chn, ETH_TRDP_CFG_PARA *pCfg)
{
  UINT8 ret = 0;
  UINT8 pd, ip;

  T_TRDP_CHN *pTrdpChn = &tTrdpChn[chn];
  STRUCT_TRDP_COMID *pTrdpComId = &pTrdpChn->stTrdpComId;
  ETH_TRDP_CFG_PARA *pTrdpCfg = &pTrdpChn->stTrdpCfg;
  STRUCT_TRDP_FLAG *pTrdpFlag = &pTrdpChn->stTrdpFlag;

  pTrdpChn->nStartTime = 0;

  if (pTrdpFlag->bit.bDefCfg == 1)
  {
    // use default trdp comid config when remote configure failed
    memcpy((void *)pTrdpCfg, (void *)&stTrdpCfgDefault, sizeof(ETH_TRDP_CFG_PARA));
  }
  else
  {
    memcpy((void *)pTrdpCfg, (void *)pCfg, sizeof(ETH_TRDP_CFG_PARA));
  }

  if (((pTrdpCfg->nRxComIdNum == 0) && (pTrdpCfg->nTxComIdNum == 0)) ||
      (pTrdpCfg->nRxComIdNum > COMID_RPD_MAX) || (pTrdpCfg->nTxComIdNum > COMID_TPD_MAX))
  {
    ret = 1;
    return ret;
  }

  pTrdpComId->nRxComIdNum = pTrdpCfg->nRxComIdNum;
  pTrdpComId->nTxComIdNum = pTrdpCfg->nTxComIdNum;

  for (pd = 0; pd < pTrdpComId->nRxComIdNum; pd++)
  {
    pTrdpComId->stRxComId[pd].stRxComIdInfo.uiComId = pTrdpCfg->stRxComId[pd].uiComId;
    pTrdpComId->stRxComId[pd].stRxComIdInfo.uiComIdSize = pTrdpCfg->stRxComId[pd].uiComIdSize;
    pTrdpComId->stRxComId[pd].stRxComIdInfo.uiComIdCycle = pTrdpCfg->stRxComId[pd].uiComIdCycle;
    pTrdpComId->stRxComId[pd].stRxComIdInfo.uiComIdTimeOut = pTrdpCfg->stRxComId[pd].uiComIdCycle * 3u;
    pTrdpComId->stRxComId[pd].stRxComIdInfo.uiDestIpAddr = pTrdpCfg->stRxComId[pd].uiDestIpAddr;
    pTrdpComId->stRxComId[pd].stRxComIdInfo.ConsumeHbOrSeq = CONSUME_SEQ;
    pTrdpComId->stRxComId[pd].stRxComIdInfo.pComIdDataBuf = &pTrdpChn->ucComIdRxBuf[pd * COMID_SIZE_MAX*COMID_SRCIP_MAX];
    rtos_kprintf("rx-pd[%d]: comid:%d, sz:%d, cyc:%d\n", pd, pTrdpComId->stRxComId[pd].stRxComIdInfo.uiComId, pTrdpComId->stRxComId[pd].stRxComIdInfo.uiComIdSize, pTrdpComId->stRxComId[pd].stRxComIdInfo.uiComIdCycle);

    for (ip = 0; ip < COMID_SRCIP_MAX; ip++)
    {
      pTrdpComId->stRxComId[pd].stRxComIdInfo.uiSrcIpAddr[ip] = pTrdpCfg->stRxComId[pd].uiSrcIpAddr[ip];
      pTrdpComId->stRxComId[pd].stRxComIdInfo.uiSrcIpNum += (pTrdpCfg->stRxComId[pd].uiSrcIpAddr[ip] == IP_INV) ? 0 : 1;

      pTrdpComId->stRxComId[pd].stRxStat[ip].SrcIpAddr = pTrdpComId->stRxComId[pd].stRxComIdInfo.uiSrcIpAddr[ip];
      pTrdpComId->stRxComId[pd].stRxStat[ip].pDataBuf = pTrdpComId->stRxComId[pd].stRxComIdInfo.pComIdDataBuf+ip*COMID_SIZE_MAX;
      pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.SeqCounter = -1;
      pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.LastSeqCounter = -1;
      pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.FirstSeqCounter = -1;
      pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.LastestTime = OSMsecGet();
    //   pTrdpComId->stRxComId[pd].stRxStat[ip].Err    = TRDP_TIMEOUT_ERR;
    //   pTrdpComId->stRxComId[pd].stRxStat[ip].OldErr = TRDP_TIMEOUT_ERR;
    }

    if (pTrdpComId->stRxComId[pd].stRxComIdInfo.uiSrcIpNum == 0)
    {
      ret = 2;
      return ret;
    }
  }

  for (pd = 0; pd < pTrdpComId->nTxComIdNum; pd++)
  {
    pTrdpComId->stTxComId[pd].uiComId = pTrdpCfg->stTxComId[pd].uiComId;
    pTrdpComId->stTxComId[pd].uiComIdCycle = pTrdpCfg->stTxComId[pd].uiComIdCycle;
    pTrdpComId->stTxComId[pd].uiComIdSize = pTrdpCfg->stTxComId[pd].uiComIdSize;
    pTrdpComId->stTxComId[pd].uiDestIpAddr = pTrdpCfg->stTxComId[pd].uiDestIpAddr;
    rtos_kprintf("tx-pd[%d]: comid:%d, sz:%d, cyc:%d\n", pd, pTrdpComId->stTxComId[pd].uiComId, pTrdpComId->stTxComId[pd].uiComIdSize, pTrdpComId->stTxComId[pd].uiComIdCycle);

    pTrdpComId->stTxComId[pd].pComIdDataBuf = &pTrdpChn->ucComIdTxBuf[pd * COMID_SIZE_MAX];
    memset(pTrdpComId->stTxComId[pd].pComIdDataBuf, 0, COMID_SIZE_MAX);

    pTrdpComId->stTxComId[pd].Handle = (TRDP_PUB_T)NULL;
    pTrdpComId->stTxComId[pd].Err = TRDP_NO_ERR;
  }

  return ret;
}

int trdp_publish(
    TRDP_APP_SESSION_T appHandle,
    const void *pUserRef,
    TRDP_PD_CALLBACK_T pfCbFunction,
    UINT32 etbTopoCnt,
    UINT32 opTrnTopoCnt,
    UINT32 redId,
    TRDP_IP_ADDR_T srcIpAddr,
    TRDP_FLAGS_T pktFlags,
    const TRDP_SEND_PARAM_T *pSendParam,
    STRUCT_TRDP_COMID_TX *psTxComId)
{
  TRDP_ERR_T err;
  psTxComId->Handle = NULL;
  int ret = 0;

  /*		Publish  PD				*/
  err = tlp_publish(appHandle,                      /*		the handle returned by tlc_openSession				*/
                    &psTxComId->Handle,             /*		returned handle for related re/unpublish 				*/
                    pUserRef,                       /*   user supplied value returned within the info structure of callback function*/
                    pfCbFunction,                   /*   Pointer to pre-send callback function, NULL if not used*/
                    0u,                             /*   optional serviceId this telegram belongs to (default = 0)                         */
                    psTxComId->uiComId,             /*		comId of packet to send 										*/
                    etbTopoCnt,                     /*		ETB topocount to use, 0 if consist local communication								*/
                    opTrnTopoCnt,                   /*   operational topocount, != 0 for orientation/direction sensitive communication*/
                    srcIpAddr,                      /*		own IP address, 0 - srcIP will be set by the stack	*/
                    psTxComId->uiDestIpAddr,        /*		where to send the packet to									*/
                    psTxComId->uiComIdCycle * 1000, /*		frequency of PD packet (>= 10ms) in usec									*/
                    redId,                          /*		0 - Non-redundant, > 0 valid redundancy group 										*/
                    pktFlags,                       /*		TRDP_FLAGS_DEFAULT, TRDP_FLAGS_NONE, TRDP_FLAGS_MARSHALL, TRDP_FLAGS_CALLBACK 		*/
                    pSendParam,                     /*		optional pointer to send parameter, NULL - default parameters are used 							*/
                    psTxComId->pComIdDataBuf,       /* 	optional pointer to data packet / dataset, NULL if sending starts later with tlp_put() 										  */
                    psTxComId->uiComIdSize          /* 	size of data packet >= 0 and <= TRDP_MAX_PD_DATA_SIZE												  */
  );

  if ((err != TRDP_NO_ERR) || (psTxComId->Handle == NULL))
  {
    rtos_kprintf(  "tlp_publish error\n");
    ret = 1;
  }
  else
  {
    rtos_kprintf(  "tlp_publish success\n");
  }

  return ret;
}

int trdp_subscribe(
    TRDP_APP_SESSION_T appHandle,
    const void *pUserRef,
    TRDP_PD_CALLBACK_T pfCbFunction,
    UINT32 etbTopoCnt,
    UINT32 opTrnTopoCnt,
    TRDP_FLAGS_T pktFlags,
    TRDP_TO_BEHAVIOR_T toBehavior,
    STRUCT_TRDP_COMID_RX *psRxComId)
{
  TRDP_ERR_T err;
  int ret = 0;
  /*    Subscribe to control PD        */

  err = tlp_subscribe(appHandle,                                          /*    the handle returned by tlc_openSession           */
                      &psRxComId->stRxComIdInfo.Handle,                   /*    return a handle for this subscription          */
                      pUserRef,                                           /*    user supplied value returned within the info structure                       */
                      pfCbFunction,                                       /*    Pointer to subscriber specific callback function, NULL to use default function                   */
                      0,                                                  /*    optional serviceId this telegram belongs to (default = 0)                          */
                      psRxComId->stRxComIdInfo.uiComId,                   /*    comId of packet to receive                               */
                      etbTopoCnt,                                         /*    ETB topocount to use, 0 if consist local communication     */
                      opTrnTopoCnt,                                       /*    operational topocount, != 0 for orientation/direction sensitive communication      */
                      psRxComId->stRxComIdInfo.uiSrcIpAddr[0],            /*    Source IP address, lower address in case of address range, set to 0 if not used                    */
                      psRxComId->stRxComIdInfo.uiSrcIpAddr[1],            /*    upper address in case of address range, set to 0 if not used                     */
                      psRxComId->stRxComIdInfo.uiDestIpAddr,              /*    IP address to join                         */
                      pktFlags,                                           /*    TRDP_FLAGS_DEFAULT, TRDP_FLAGS_NONE, TRDP_FLAGS_MARSHALL, TRDP_FLAGS_CALLBACK */
                      NULL, /*    default interface                    */ /*    optional pointer to send parameter, NULL - default parameters are used  */
                                psRxComId->stRxComIdInfo.uiComIdTimeOut *
                                1000, /*    timeout (>= 10ms) in usec                      */
                      toBehavior      /*    timeout behavior: TRDP_TO_DEFAULT TRDP_TO_SET_TO_ZERO TRDP_TO_KEEP_LAST_VALUE      */
  );

  if ((err != TRDP_NO_ERR) || (psRxComId->stRxComIdInfo.Handle == NULL))
  {
    rtos_kprintf(  "tlp_subscribe error :%d, comid: %d\n", err, psRxComId->stRxComIdInfo.uiComId);
    ret = 1;
  }
  else
  {
    rtos_kprintf(  "tlp_subscribe success\n");
  }

  return ret;
}

int trdp_comid_config(en_trdp_chn chn, TRDP_APP_SESSION_T appHandle)
{
  UINT8 i;
  int ret = 0;

  STRUCT_TRDP_COMID *pTrdpComId = &tTrdpChn[chn].stTrdpComId;

  struct in_addr DesIp;
  struct in_addr SrcIp1;
  struct in_addr SrcIp2;

  char *p_DesIp;
  char *p_SrcIp1;
  char *p_SrcIp2;

  char sDesIp[20];
  char sSrcIp1[20];
  char sSrcIp2[20];

  for (i = 0; i < pTrdpComId->nRxComIdNum; i++)
  {
    ret = trdp_subscribe(appHandle,                                 /*		our application identifier					 */
                         NULL,                                      /*		user reference											 */
                         trdp_comid_rx_callback,                    /*		callback function 									 */
                         0,                                         /*		etbTopocount: local consist only		 */
                         0,                                         /*		opTopocount: local consist only 		 */
                         TRDP_FLAGS_CALLBACK | TRDP_FLAGS_FORCE_CB, /*		OPTION	                             */
                         TRDP_TO_SET_TO_ZERO,
                         &pTrdpComId->stRxComId[i]);

    if (ret != 0)
    {
      break;
    }
    else
    {

      DesIp.s_addr = SWAP_U32_BYTE(pTrdpComId->stRxComId[i].stRxComIdInfo.uiDestIpAddr);
      p_DesIp = inet_ntoa(DesIp);
      strcpy(sDesIp, p_DesIp);

      SrcIp1.s_addr = SWAP_U32_BYTE(pTrdpComId->stRxComId[i].stRxComIdInfo.uiSrcIpAddr[0]);
      p_SrcIp1 = inet_ntoa(SrcIp1);
      strcpy(sSrcIp1, p_SrcIp1);

      SrcIp2.s_addr = SWAP_U32_BYTE(pTrdpComId->stRxComId[i].stRxComIdInfo.uiSrcIpAddr[1]);
      p_SrcIp2 = inet_ntoa(SrcIp2);
      strcpy(sSrcIp2, p_SrcIp2);

      rtos_kprintf(   "[TRDP]:ComId [%d] Rx - Cyc:[%d], Size:[%d], DesIp:[%s], SrcIp:[%s],[%s] \n", pTrdpComId->stRxComId[i].stRxComIdInfo.uiComId,
                   pTrdpComId->stRxComId[i].stRxComIdInfo.uiComIdCycle,
                   pTrdpComId->stRxComId[i].stRxComIdInfo.uiComIdSize,
                   sDesIp, sSrcIp1, sSrcIp2);
    }
  }

  for (i = 0; i < pTrdpComId->nTxComIdNum; i++)
  {
    ret = trdp_publish(appHandle,              /*		our application identifier					 */
                       NULL,                   /*    user reference                       */
                       trdp_comid_tx_callback, /*    callback function                    */
                       0,                      /*		etbTopocount: local consist only		 */
                       0,                      /*		opTopocount: local consist only 		 */
                       0,                      /*		not redundant 											 */
                       appHandle->realIP,      /*		default source IP 									 */
                       TRDP_FLAGS_CALLBACK,    /*		pktFlags                       			 */
                       NULL,                   /*		default qos and ttl 								 */
                       &pTrdpComId->stTxComId[i]);

    if (ret != 0)
    {
      break;
    }
    else
    {
      DesIp.s_addr = SWAP_U32_BYTE(pTrdpComId->stTxComId[i].uiDestIpAddr);
      rtos_kprintf(   "[TRDP]:ComId [%d] Tx - Cyc:[%d], Size:[%d], DesIp:[%s] \n", pTrdpComId->stTxComId[i].uiComId,
                   pTrdpComId->stTxComId[i].uiComIdCycle,
                   pTrdpComId->stTxComId[i].uiComIdSize,
                   inet_ntoa(DesIp));
    }
  }

  if (ret != 0)
  {
    tlc_terminate();
  }
  return ret;
}

void trdp_config_init(en_trdp_chn chn,
                      const char *eth_name,
                      TRDP_APP_SESSION_T *appHandle,
                      TRDP_PD_CONFIG_T *pdConfiguration,
                      TRDP_MD_CONFIG_T *MdConfiguration,
                      TRDP_PROCESS_CONFIG_T *processConfig)
{
  int ret;
  T_TRDP_CHN *pTrdpChn = &tTrdpChn[chn];
  STRUCT_TRDP_FLAG *pTrdpFlag = &pTrdpChn->stTrdpFlag;

  UINT32 ownIP = 0u;

  if (pTrdpFlag->bit.bCfgChkOK == FALSE)
  {
    return;
  }

  get_localip(eth_name, &ownIP);
  rtos_kprintf(  "ownIP: %s - [0x%08x]\n", eth_name, ownIP);

  /*		Init the library for non-blocking operation 	 */
  if (tlc_openSession(appHandle,
                      SWAP_U32_BYTE(ownIP),             /* use default IP address/interface */
                      VOS_INADDR_ANY, NULL,             /* no Marshalling 									 */
                      pdConfiguration, MdConfiguration, /* system defaults for PD and MD		*/
                      processConfig) != TRDP_NO_ERR)
  {
    rtos_kprintf(  "tlc_openSession error\n");
    pTrdpFlag->bit.bConfigOK = FALSE;
    return;
  }

  ret = trdp_comid_config(chn, *appHandle);
  if (ret != 0)
  {
    rtos_kprintf(  "trdp_comid_config error\n");
    pTrdpFlag->bit.bConfigOK = FALSE;
    return;
  }
  pTrdpFlag->bit.bConfigOK = True;
  pTrdpFlag->bit.bTxEn = True;
  pTrdpFlag->bit.bRxEn = True;
  pTrdpFlag->bit.bFrameCntEn = True;
  pTrdpChn->nStartTime = OSMsecGet();
}

void trdp_cancel_config(en_trdp_chn chn, TRDP_APP_SESSION_T appHandle)
{
  /*     *    We always clean up behind us!     */
  STRUCT_TRDP_COMID *pTrdpComId = &tTrdpChn[chn].stTrdpComId;
  UINT8 i;
  for (i = 0; i < pTrdpComId->nTxComIdNum; i++)
  {
    tlp_unpublish(appHandle, pTrdpComId->stTxComId[i].Handle);
  }
  tlc_closeSession(appHandle);
  tlc_terminate();
}
