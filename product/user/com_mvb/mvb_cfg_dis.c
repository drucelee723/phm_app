/* ==========================================================================
 *
 *  File      : MVB_CFG_DIS.C
 *
 *  Purpose   : Configuration TCN by Dismon
 *
 *  Project   :
 *
 *  Version   :
 *
 *  Licence   : Software Licence (see file 'licence.txt')
 *
 * --------------------------------------------------------------------------
 *
 *  (C) COPYRIGHT, KWT
 *  All Rights Reserved.
 *
 * ==========================================================================
 */
#include <tcn_sv.h>
#include <tcn_sv_m.h>
#include <tcn_as.h>

/* --------------------------------------------------------------------------
*  TCN Software Architecture - process data
* --------------------------------------------------------------------------
*/
#include <string.h>
#include <tcn_pd.h>
#include <tcn_ap.h>

#include "mvb_cfg_dis.h"


ENUM_MVB_CFG_DIS	enMvbCfgDis;
ENUM_MVB_CFG_DIS  enMvbCfgFailStep;
U16 g_CfgResult;
U16 g_PdCfgErrCnt;


U16 numof_16ms;
U16 numof_32ms;
U16 numof_64ms;
U16 numof_128ms;
U16 numof_256ms;
U16 numof_512ms;
U16 numof_1024ms;
U16 mvb_state;

UNSIGNED16 ConfigAllPd(U16 pd_proc_cyc_ms);
U16 CheckAllPdFormat(void);

void tcn_cfg_dis_init(void)
{
  enMvbCfgDis      = MVB_CFG_DIS_IDLE;
  enMvbCfgFailStep = MVB_CFG_DIS_IDLE;
  g_CfgResult         = 0;
}


U16 CheckAllPdFormat(void)
{
  U16 result;
  U16 pd_index;
  result = 0;

  for (pd_index = 0; pd_index < MAX_PD_NUM; pd_index++)
  {
    if ((stPDAttr[pd_index].port_addr == 0) && (stPDAttr[pd_index].port_size == 0) && (stPDAttr[pd_index].port_type == 0) && (stPDAttr[pd_index].port_period == 0))
    {
      break;//break when ended
    }

    result = PdAttrCheck(stPDAttr[pd_index].port_addr, stPDAttr[pd_index].port_size, stPDAttr[pd_index].port_type, stPDAttr[pd_index].port_period);
    //printf("THe PdAttrCheck result = %d \n.....",result);
    if (result != 0)
    {
      break;//break when failed
    }
  }

  return result;
}


UNSIGNED16 ConfigAllPd(U16 pd_proc_cyc_ms)
{
  /* process variables */
  AP_RESULT    ap_result;
  U16 			   pd_index;

  UNSIGNED16   port_addr;
  ENUM_PD_SIZE port_size;
  ENUM_PD_TYPE port_type;
  U16          port_period;


  ap_result	= AP_OK;

  numof_16ms 	  = 0;
  numof_32ms 	  = 0;
  numof_64ms 	  = 0;
  numof_128ms	  = 0;
  numof_256ms	  = 0;
  numof_512ms	  = 0;
  numof_1024ms    = 0;

  //first poll pd_list to find the pd is used or not
  for (pd_index = 0; pd_index < MAX_PD_NUM; pd_index++)
  {
    port_addr   = stPDAttr[pd_index].port_addr;
    port_size   = stPDAttr[pd_index].port_size;
    port_type   = stPDAttr[pd_index].port_type;
    port_period = stPDAttr[pd_index].port_period;

    if ((port_addr == 0) && (port_size == 0) && (port_type == 0) && (port_period == 0))
    {
      break;
    }

    ap_result = Pd_config(port_addr, port_size, port_type, PD_PRT_CMD_CONFIG);
    //printf("%s[%d] ap_result=%d\n", __func__, __LINE__, ap_result);
    if (ap_result == AP_OK)
    {
      stPDBuf[pd_index].pPdAttr = &stPDAttr[pd_index];
      //stPDBuf[pd_index].pPdAttr->pData = (U16 *)malloc(sizeof(U16));
      stPDBuf[pd_index].NumOfCycleMax = port_period / pd_proc_cyc_ms;

      if (port_period == 16U)
      {
        numof_16ms++;
        stPDBuf[pd_index].priority_lvl  = numof_16ms % stPDBuf[pd_index].NumOfCycleMax;
      }

      if (port_period == 32U)
      {
        stPDBuf[pd_index].priority_lvl  = numof_32ms % stPDBuf[pd_index].NumOfCycleMax;
        numof_32ms++;
      }

      if (port_period == 64U)
      {
        stPDBuf[pd_index].priority_lvl  = numof_64ms % stPDBuf[pd_index].NumOfCycleMax;
        numof_64ms++;
      }

      if (port_period == 128U)
      {
        stPDBuf[pd_index].priority_lvl  = numof_128ms % stPDBuf[pd_index].NumOfCycleMax;
        numof_128ms++;
      }

      if (port_period == 256U)
      {
        stPDBuf[pd_index].priority_lvl  = numof_256ms % stPDBuf[pd_index].NumOfCycleMax;
        numof_256ms++;
      }

      if (port_period == 512U)
      {
        stPDBuf[pd_index].priority_lvl  = numof_512ms % stPDBuf[pd_index].NumOfCycleMax;
        numof_512ms++;
      }

      if (port_period == 1024U)
      {
        stPDBuf[pd_index].priority_lvl  = numof_1024ms % stPDBuf[pd_index].NumOfCycleMax;
        numof_1024ms++;
      }

      stPDBuf[pd_index].NumOfCycleCnt = stPDBuf[pd_index].priority_lvl;

      if (g_MvbPeriodLostCnt < 1)
      {
        g_MvbPeriodLostCnt = 1;
      }

      stPDBuf[pd_index].freshness_M 	= (U16)(port_period * g_MvbPeriodLostCnt);

      if (stPDBuf[pd_index].freshness_M < 16)
      {
        stPDBuf[pd_index].freshness_M = 16;
      }

      stPDBuf[pd_index].stPdStat.ChkStart = True;
    }
    else
    {
      break;//if something error happend, do not continue, go out
    }
  }

  return (UNSIGNED16)ap_result;
}

void MvbCfgService(U16 pd_proc_cyc_ms)
{
  U16	result;

    switch (enMvbCfgDis)
    {
      case MVB_CFG_DIS_IDLE:
          g_MvbPdSrvEn = False;
          if(read_mvb_config() == KWT_OK)
          {
            enMvbCfgDis = MVB_CFG_DIS_ATTRCHK;
            
          }
          printf("MvbCfgService IDLE.....\n");

        break;

      case MVB_CFG_DIS_ATTRCHK:
        result = CheckAllPdFormat();

        if (result == 0)
        {
          g_MvbInitCfgCnt     = 0;
          enMvbCfgDis         = MVB_CFG_DIS_INIT;
          printf("MvbCfgService ATTRCHK success.....\n");
        }
        else
        {
          g_CfgResult        = result;
          enMvbCfgFailStep   = MVB_CFG_DIS_ATTRCHK;
          enMvbCfgDis        = MVB_CFG_DIS_STOP;
          printf("MvbCfgService ATTRCHK failed.....\n");
        }

        break;

      case MVB_CFG_DIS_INIT:
        result = tcn_config();
        if (result == 0)
        {
          enMvbCfgDis     = MVB_CFG_DIS_PDCFG;
          g_PdCfgErrCnt   = 0;
          printf("MvbCfgService MVB_CFG_DIS_INIT success.....\n");
        }
        else
        {
          g_MvbInitCfgCnt++;
          tcn_reset();
          //printf("[MVB_D013]:MVB Moudle Reset %d Times", g_MvbInitCfgCnt);
          g_MvbInitCfgDly = 0;  //Delay after reset

          if (g_MvbInitCfgCnt > TCN_CFG_MAX)
          {
            printf("[MVB_D013]:MVB Moudle Inital Failed In INIT Phase!");
            g_CfgResult			   = result;
            enMvbCfgFailStep   = MVB_CFG_DIS_INIT;
            enMvbCfgDis        = MVB_CFG_DIS_STOP;
          }
        }

        break;

      case MVB_CFG_DIS_PDCFG:
        //printf("%s[%d] MVB_CFG_DIS_PDCFG\n", __func__, __LINE__);
        result = ConfigAllPd(pd_proc_cyc_ms);

        if (result == 0)
        {
            enMvbCfgDis  = MVB_CFG_DIS_ADDR;
            printf("MvbCfgService MVB_CFG_DIS_PDCFG success.....\n");
        }
        else
        {
          g_PdCfgErrCnt++;

          if (g_PdCfgErrCnt > 3U)
          {
            printf("[MVB_D013]:MVB Moudle Inital Failed In PDCFG Phase!");
            g_CfgResult        = result;
            enMvbCfgFailStep   = MVB_CFG_DIS_PDCFG;
            enMvbCfgDis        = MVB_CFG_DIS_STOP;
          }
          else
          {
            enMvbCfgDis        = MVB_CFG_DIS_INIT;
          }
        }

        break;

      case MVB_CFG_DIS_ADDR:
        //printf("%s[%d] MVB_CFG_DIS_ADDR\n", __func__, __LINE__);
        result = mvb_config(g_MvbDevAddr);
        //printf("MVB_CFG_DIS_ADDR result = %d\n",result);
        if (result == 0)
        {
          g_MvbPdSrvEn = True;
          enMvbCfgDis = MVB_CFG_DIS_MVBRUN;
          printf("[MVB_D013]:Device Address Ok:0x%04x Congiguration Success !\n", g_MvbDevAddr);
          printf("[MVB_D013]:MVB Moudle Inital Configuration Successful !\n");
        }
        else
        {
          printf("[MVB_D013]:MVB Moudle Inital Failed In ADDR Phase!");
          g_CfgResult        = result;
          enMvbCfgFailStep   = MVB_CFG_DIS_ADDR;
          enMvbCfgDis        = MVB_CFG_DIS_STOP;
        }

        break;

      case MVB_CFG_DIS_MVBRUN:
        mvb_state = enMvbCfgDis;
        break;

      case MVB_CFG_DIS_STOP:

        break;

      default:
        break;
    }
  }


