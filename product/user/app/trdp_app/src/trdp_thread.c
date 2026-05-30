/**
 * @file main.c
 * @author liuguangyu@inovance.com
 * @brief main entry for application
 * @version 0.1
 * @date 2022-09-29
 *  
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/prctl.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/time.h>
#include "kwt_eth.h"
#include "kwt_base.h"
#include "comm_def.h"
#include "kwt_log.h"
#include "comm_error_code.h"
#include "kwt_iniparse.h"
#include <sys/ioctl.h>
#include <net/if.h>

#include "vos_utils.h"
#include "trdp_proc.h"
#include "trdp_cfg.h"
#include "trdp_if_light.h"
#include "log.h"

#define KWT_LOG_ERR  log_f_e
#define printf       log_f_e

TRDP_STATISTICS_T      pdStatistics;
TRDP_SUBS_STATISTICS_T pdSubStatistics[COMID_RPD_MAX+1];
UINT16 numberOfSubscriber;
UINT16 b_reset_trdp_statistics = 0;
UINT16 b_get_trdp_statistics   = 0;
UINT16 b_get_statistics_sel    = 0;

U8 bTrdpStackInitOK;

ETH_TRDP_CFG_PARA stTrdpCfg0;
ETH_TRDP_CFG_PARA stTrdpCfg1;
#define RESERVED_MEMORY  320000
UINT8   gMemoryArea[RESERVED_MEMORY];
TRDP_MEM_CONFIG_T       dynamicConfig   = {&gMemoryArea[0], RESERVED_MEMORY, {0}};

/** callback routine for TRDP logging/error output
 *
 *  @param[in]      pRefCon            user supplied context pointer
 *  @param[in]        category        Log category (Error, Warning, Info etc.)
 *  @param[in]        pTime            pointer to NULL-terminated string of time stamp
 *  @param[in]        pFile            pointer to NULL-terminated string of source module
 *  @param[in]        LineNumber        line
 *  @param[in]        pMsgStr         pointer to NULL-terminated string
 *  @retval         none
 */
static void dbgOut (
    void        *pRefCon,
    TRDP_LOG_T  category,
    const CHAR8 *pTime,
    const CHAR8 *pFile,
    UINT16      LineNumber,
    const CHAR8 *pMsgStr)
{
    (void) pRefCon;

    const char *catStr[] = {"**Error:", "Warning:", "   Info:", "  Debug:", "   User:"};
    CHAR8       *pF = strrchr(pFile, VOS_DIR_SEP);
    printf("%s %s:%d %s",
           catStr[category],
           (pF == NULL)? "" : pF + 1,
           LineNumber,
           pMsgStr);
}

U16 n_trdp_thread_cnt;

TRDP_IP_ADDR_T OwnIpAddress;
int trdp_thread(void)
{
    TRDP_APP_SESSION_T     appHandle = NULL;
    TRDP_ERR_T err;
    INT_X ret;

    prctl(PR_SET_NAME, "trdp");

#if 0
    //load kwt_config.ini
    ret = KWT_INIParse_Load(INI_FILE_NAME);
    if(ret == KWT_OK)
    {
      log_f_i("ini file[%s] success!\n", INI_FILE_NAME);
    }
#endif

    bTrdpStackInitOK = 0;
    /*    Init the library for non-blocking operation    */
    if (tlc_init(dbgOut,NULL,&dynamicConfig) != TRDP_NO_ERR)
    {
      KWT_LOG_ERR("TRDP_CFG","Initialize the TRDP stack error\n");
      bTrdpStackInitOK = 0;
    }
    else
    {
      bTrdpStackInitOK = 1;
      KWT_LOG_ERR("TRDP_CFG","Initialize the TRDP stack success\n");
    }
    
    while(1)
    {
      //trdpProcess(TRDP_CHN_1, "eth0", &stTrdpCfg0);
      trdpProcess(TRDP_CHN_2, "eth1", &stTrdpCfg1);
      
      if(b_get_statistics_sel == 1)
      {
        appHandle = tTrdpProc[TRDP_CHN_1].appHandle;
      }
      if(b_get_statistics_sel == 2)
      {
        appHandle = tTrdpProc[TRDP_CHN_2].appHandle;
      }

      if((b_get_trdp_statistics == 1)&&(appHandle != NULL))
      {        
        /* Get PD Statistics */
        err = tlc_getStatistics(appHandle, &pdStatistics);
        if(err == TRDP_NO_ERR)
        {
          /* Set Number Of Subscribers */
          numberOfSubscriber = pdStatistics.pd.numSubs;
          /* Get PD Statistics */
          tlc_getSubsStatistics (appHandle, &numberOfSubscriber, &pdSubStatistics[0]);      
        }
      }
      
      if((b_reset_trdp_statistics == 1)&&(appHandle != NULL))
      {
        tlc_resetStatistics(appHandle);
        b_reset_trdp_statistics = 0;
      }

      OwnIpAddress = tlc_getOwnIpAddress(appHandle);
      n_trdp_thread_cnt++;

      vos_threadDelay(10*1000u);
    }
    
    return 0;
}


/**
 * @brief ethernet data packet process init
 * @return 0 success; else fail
 */
INT_X KWT_Trdp_Thread_Init(void)
{
    do
    {
        Task_CreateThread(trdp_thread, NULL); 
        fprintf(stdout, "%s done\n", __func__);
    } while (0);

    return KWT_OK;
}

/**
 * @brief Trdp recv messages
 * @param [in] chn            trdp channel enum
 * @param [in] nComID         trdp COMID
 * @param [out] pBuf          trdp rx buffer
 * @param [in] p_numofbytes   trdp rx size
 * @param [in] psrcIP         trdp rx message port IP
 * @return 0 if success, -1 if failed
 */
TRDP_ERR_T trdp_read(en_trdp_chn chn, U32 nComID, U8 *pBuf, U8 *p_numofbytes, U32 *psrcIP)
{
  TRDP_ERR_T  err = TRDP_PARAM_ERR;
  T_TRDP_CHN *pTrdpChn = &tTrdpChn[chn];
  STRUCT_TRDP_COMID *pTrdpComId = &pTrdpChn->stTrdpComId;
  U8 numofbytes;

    for (U8 pd = 0; pd < pTrdpComId->nRxComIdNum; pd++)
    {
      if(nComID == pTrdpComId->stRxComId[pd].stRxComIdInfo.uiComId)
      {
          for (U8 ip = 0; ip < COMID_SRCIP_MAX; ip++)
          {
              if (pTrdpComId->stRxComId[pd].stRxStat[ip].SrcIpAddr != 0xFFFFFFFF)
              {
                  if (pTrdpComId->stRxComId[pd].stRxStat[ip].Err == TRDP_NO_ERR)
                  {
                      numofbytes = *p_numofbytes < pTrdpComId->stRxComId[pd].stRxComIdInfo.uiComIdSize ? *p_numofbytes : pTrdpComId->stRxComId[pd].stRxComIdInfo.uiComIdSize;
                      *p_numofbytes = numofbytes;

                      memcpy(pBuf, pTrdpComId->stRxComId[pd].stRxStat[ip].pDataBuf, numofbytes);
                      *psrcIP = pTrdpComId->stRxComId[pd].stRxStat[ip].SrcIpAddr;
                      return TRDP_NO_ERR;
                  }
              }
          }
      }
    }

    return err;
}

/**
 * @brief Trdp send messages
 * @param [in] chn            trdp channel enum
 * @param [in] nComID         trdp COMID
 * @param [in] pBuf           trdp tx buffer
 * @param [in] p_numofbytes   trdp tx size
 * @return 0 if success, -1 if failed
 */
TRDP_ERR_T trdp_write(en_trdp_chn chn, U32 nComID, U8 *pBuf, U8 *p_numofbytes)
{
  TRDP_ERR_T  err = TRDP_PARAM_ERR;
  T_TRDP_CHN *pTrdpChn = &tTrdpChn[chn];
  STRUCT_TRDP_COMID *pTrdpComId = &pTrdpChn->stTrdpComId;
  U8 numofbytes;

  for (U8 pd = 0; pd < pTrdpComId->nTxComIdNum; pd++)
  {
    if(nComID == pTrdpComId->stTxComId[pd].uiComId)
    {
      numofbytes = *p_numofbytes < pTrdpComId->stTxComId[pd].uiComIdSize ? *p_numofbytes : pTrdpComId->stTxComId[pd].uiComIdSize;
      *p_numofbytes = numofbytes;

      memcpy(pTrdpComId->stTxComId[pd].pComIdDataBuf, pBuf,numofbytes);
      err = TRDP_NO_ERR;
      return err;
    }
  }

  return err;
}