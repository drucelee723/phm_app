/* ==========================================================================
 *
 *  File      : MVB_CFG.C
 *
 *  Purpose   : TCN Configuration
 *
 *  Project   : General TCN Driver Software
 *              - TCN Software Architecture (d-000487-nnnnnn)
 *
 *  Version   : d-000543-nnnnnn
 *
 *  Licence   : Duagon Software Licence (see file 'licence.txt')
 *
 * --------------------------------------------------------------------------
 *
 *  (C) COPYRIGHT, Duagon GmbH, CH-8953 Dietikon, Switzerland
 *  All Rights Reserved.
 *
 * ==========================================================================
 */


/* ==========================================================================
 *
 *  Pre-processor Definitions:
 *  --------------------------
 *  - TCN_CFG_BA_TCN     - enable MVB bus administrator:
 *                          - use BA configuration from TCN compatible
 *                            'MVB_Administrator' object (see IEC 61375-1)
 *  - TCN_CFG_BA_D2000   - enable MVB bus administrator:
 *                          - use BA configuration from D2000 configuration
 *                            file (use file name 'ba_d2000.bin')
 *  - TCN_CFG_MD         - enable MVB message data communication
 *
 * ==========================================================================
 */


/* ==========================================================================
 *
 *  Project specific Definitions used for Conditional Compiling
 *
 * ==========================================================================
 */
#include <tcn_prj.h>
#include <stdlib.h>
#include <cch.h>
#include "kwt_mvb.h"
/* ==========================================================================
 *
 *  Conditional Compiling
 *
 * ==========================================================================
 */

/* ==========================================================================
 *
 *  Include Files
 *
 * ==========================================================================
 */
#if defined MVB_COM_SIL2
#include "../../ec1_lib_glib_vrs00736/crc16/crc16.h"
#endif
/* --------------------------------------------------------------------------
 *  TCN Software Architecture - common
 * --------------------------------------------------------------------------
 */
#include <tcn_def.h>
#include <tcn_osl.h>
#include <tcn_bls.h>

/* --------------------------------------------------------------------------
 *  TCN Software Architecture - supervision
 * --------------------------------------------------------------------------
 */
#include <tcn_sv.h>
#include <tcn_sv_m.h>
#include <tcn_as.h>

/* --------------------------------------------------------------------------
 *  TCN Software Architecture - process data
 * --------------------------------------------------------------------------
 */
#include <tcn_pd.h>
#include <tcn_ap.h>

/* --------------------------------------------------------------------------
 *  TCN Software Architecture - message data
 * --------------------------------------------------------------------------
 */
#include <mue_pd.h>


/* --------------------------------------------------------------------------
 *  TCN Software Architecture - extra (configuration manager)
 * --------------------------------------------------------------------------
 */

#include "mvb_cfg.h"
#include "mvb_cfg_dis.h"
#include "kwt_mvb.h"
#define TCN_CFG_DELAY	1000	//1s delay to config mvb after power on
/* ==========================================================================
 *
 *  Macros
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  Miscellaneous
 * --------------------------------------------------------------------------
 */
#define TCN_CFG_ON_ERROR(_result_)

//#define TCN_CFG_PRINTF
//#define TCN_OSL_PRINTF rtos_aprintf

#define rtos_aprintf  log_f_i

STRUCT_PD_BUF		stPDBuf[MAX_PD_NUM];
STRUCT_PD_ATTR	stPDAttr[MAX_PD_NUM];

U16  g_MvbInitCfgCnt;
U16  g_MvbInitCfgDly;		 //ms
U16  g_MvbInitCfgDlyMax; //ms
U16  g_MvbDevAddr;
U16  g_MvbPdSrvRslt;
U16  g_MvbPdSrvErr;
U16  g_MvbPdSrvOk;
U16  g_MvbPdDiagClr;
U16  g_MvbPeriodLostCnt;//how many times of port period for diagnostic of port status
Bool g_MvbPdSrvEn;

/* ==========================================================================
 *
 *  Procedures
 *
 * ==========================================================================
 */
U16 g_mvb_cycle_test;
U16 g_mvb_test_16ms;
U16 g_mvb_test_64ms;
U16 g_NumOfCycleCnt_0;
U16 g_NumOfCycleCnt_1;
U16 g_NumOfCycleCnt_2;
U16 g_NumOfCycleCnt_3;
U16 g_NumOfCycleCnt_4;

U16 g_LineA_Ok;
U16 g_LineB_Ok;
U16 port_stat;

void pd_status_diag(STRUCT_PD_BUF *pstPdBuf, U16 port_status);
UNSIGNED16 pd_process (void);
void pd_port_diag_clr(void);
void tcn_cfg_init(void);

/* --------------------------------------------------------------------------
 *  Procedure : tcn_reset
 * --------------------------------------------------------------------------
 */
void tcn_reset(void)
{
  cch_reset();
}


/* --------------------------------------------------------------------------
 *  Procedure : tcn_config
 * --------------------------------------------------------------------------
 */

UNSIGNED16 tcn_config (void)
{
  /* miscellaneous */
  UNSIGNED16					result;
  AP_RESULT 					ap_result;

  /* supervision */
  AS_RESULT 					as_result;

  result = 0;

  as_result = as_init();
  //printf("The as_result = %d \n",as_result);
  if (as_result != AS_OK)
  {
    TCN_CFG_ON_ERROR(as_result);
    result = (UNSIGNED16)as_result;
  }
  //printf("%s[%d]\n", __func__, __LINE__);
  if (0 == result)
  {
    ap_result = ap_init();
   // printf("%s[%d]\n", __func__, __LINE__);
    if (ap_result != AP_OK)
    {
      TCN_CFG_ON_ERROR(ap_result);
      result = (UNSIGNED16)ap_result;
    } /* if (ap_result != AP_OK) */
  } /* if (0 == result) */

  /* ----------------------------------------------------------------------
   *  ap_ts_config()
   * ----------------------------------------------------------------------
   */
  if (0 == result)
  {
    ap_result = ap_ts_config(TS_ID, FSI);
    if (ap_result != AP_OK)
    {
      TCN_CFG_ON_ERROR(ap_result);
      result = (UNSIGNED16)ap_result;
    } /* if (ap_result != AP_OK) */

  } /* if (0 == result) */

  return (result);
}

/* --------------------------------------------------------------------------
 *  Procedure : mvb_config
 * --------------------------------------------------------------------------
 */
UNSIGNED16 mvb_config (UNSIGNED16 MVBDevAddr)
{
  /* miscellaneous */
  UNSIGNED16					result = 0;

  /* supervision */
  AS_RESULT 					as_result;
  SV_MVB_CONTROL			mvb_control;

#ifdef TCN_CFG_PRINTF
  TCN_OSL_PRINTF ("- as_service_handler(SV_MVB_SERVICE_WRITE_CONTROL)\n");
#endif
  /* set device address, enable MVB line A & B */
  mvb_control.device_address	= MVBDevAddr;
  mvb_control.reserved1 			= 0x00;
  mvb_control.t_ignore				= 0x00;
  mvb_control.reserved2 			= 0x00;
  mvb_control.command 				= SV_MVB_CTRL_CMD_BIT_SLA;
  mvb_control.command 			 |= SV_MVB_CTRL_CMD_BIT_SLB;
  mvb_control.reserved3 			= 0x0000;
  as_result = as_service_handler(TS_ID, SV_MVB_SERVICE_WRITE_CONTROL, (void*)&mvb_control);

  if (as_result != AS_OK)
  {
#ifdef TCN_CFG_PRINTF
    TCN_OSL_PRINTF("ERROR: as_result=%u\n", as_result);
#endif
    TCN_CFG_ON_ERROR(as_result);
    result = (UNSIGNED16)as_result;
  } /* if (as_result != AS_OK) */

  return (result);
}




/* --------------------------------------------------------------------------
 *  Procedure : PdAttrCheck
 *  verfiy the pd attribute is legal or not
 * -------------------------------------------------------------------------- */

U16 PdAttrCheck(UNSIGNED16 port_addr, ENUM_PD_SIZE port_size, ENUM_PD_TYPE port_type, U16 port_period)
{
  U16 result = 0;

  if (port_addr >= MAX_PD_ADDR)
  {
    result = 1;
  }

  if ((port_size != PD_SIZE_02B) && (port_size != PD_SIZE_04B) && (port_size != PD_SIZE_08B) && (port_size != PD_SIZE_16B) && (port_size != PD_SIZE_32B))
  {
    result = 2;
  }

  if ((port_type != PD_SINK) && (port_type != PD_SOURCE))
  {
    result = 3;
  }

  if (((port_period != 1) && ((port_period % 2) != 0)) || (port_period > 1024))
  {
    result = 4;
  }

  if ((port_addr == 0) || (port_size == 0) ||(port_type == 0)|| (port_period == 0))
  {
    result = 5;
  }

  return result;
}

/* --------------------------------------------------------------------------
 *  Procedure : Pd_config
 *  configuration the pd
 * -------------------------------------------------------------------------- */

AP_RESULT Pd_config(UNSIGNED16 port_addr, ENUM_PD_SIZE port_size, ENUM_PD_TYPE port_type, ENUM16 command)
{
  /* process variables */
  AP_RESULT 					ap_result;
  PD_PRT_ATTR 				pd_prt_attr;

  pd_prt_attr.port_size 		 = (U8)port_size;
  pd_prt_attr.port_config 	 = (port_type == PD_SINK) ? PD_SINK_PORT : PD_SOURCE_PORT ;
  pd_prt_attr.p_bus_specific = NULL;
  ap_result = ap_port_manage (TS_ID, port_addr, command, &pd_prt_attr);
  //printf("%s[%d] ap_result=%d\n", __func__, __LINE__, ap_result);
  if (ap_result == AP_OK)
  {
    pd_prt_attr.port_size   = 0;
    pd_prt_attr.port_config = 0;
    ap_result = ap_port_manage (TS_ID, port_addr, PD_PRT_CMD_STATUS, &pd_prt_attr);
    //printf("%s[%d] ap_result=%d\n", __func__, __LINE__, ap_result);
    if (ap_result == AP_OK)
    {
      if ((pd_prt_attr.port_size   == port_size) &&
          (pd_prt_attr.port_config == ((port_type == PD_SINK) ? PD_SINK_PORT : PD_SOURCE_PORT)))
      {
        rtos_aprintf("[MVB_D013]:Port Configuration Ok:0x%04x,port_size:%04d,port_type:%04d", port_addr, port_size, port_type);
      }
      else
      {
        ap_result = AP_ERROR;
        rtos_aprintf("[MVB_D013]:Port Configuration Readback Nok:0x%04x,port_size:%04d,port_type:%04d", port_addr, port_size, port_type);
      }
    }
  }
  else
  {
    rtos_aprintf("[MVB_D013]:Port Configuration Nok:0x%04x,port_size:%04d,port_type:%04d", port_addr, port_size, port_type);
  }

  return ap_result;
}

/*********************************************************************
	"pd_status_diag" should be in at least less than 4ms period loop
**********************************************************************/

/*********************************************************************
	"pd_status_diag" should be in at least less than 4ms period loop
**********************************************************************/
void pd_status_diag(STRUCT_PD_BUF *pstPdBuf, U16 port_status)
{
  port_status = (port_status >> 8U);

  if (pstPdBuf->freshness > pstPdBuf->freshness_M)
  {
    if (pstPdBuf->freshness_err < U32_MAX)
    {
      pstPdBuf->freshness_err++;
    }

    pstPdBuf->stPdStat.Frsh_Ok = False;
  }
  else
  {
    pstPdBuf->stPdStat.Frsh_Ok = True;
  }

  if ((port_status & MUE_PD_PORT_STATUS_SINK_MASK) == MUE_PD_PORT_STATUS_SINK_MASK)
  {
    pstPdBuf->stPdStat.LineA_Ok  = True;
    pstPdBuf->stPdStat.LineB_Ok  = True;
  }
  else if ((port_status & MUE_PD_PORT_STATUS_SINK_MASK) == MUE_PD_PORT_STATUS_SINK_A)
  {
    pstPdBuf->stPdStat.LineA_Ok  = True;
  }
  else if ((port_status & MUE_PD_PORT_STATUS_SINK_MASK) == MUE_PD_PORT_STATUS_SINK_B)
  {
    pstPdBuf->stPdStat.LineB_Ok  = True;
  }
  else
  {
    pstPdBuf->stPdStat.LineA_Ok = False;
    pstPdBuf->stPdStat.LineB_Ok = False;
  }

  g_LineA_Ok = pstPdBuf->stPdStat.LineA_Ok;
  g_LineB_Ok = pstPdBuf->stPdStat.LineB_Ok;

  if (pstPdBuf->stPdStat.LineA_Ok == False)
  {
    if (pstPdBuf->line_A_err < U32_MAX)
    {
      pstPdBuf->line_A_err++;
    }
  }

  if (pstPdBuf->stPdStat.LineB_Ok == False)
  {
    if (pstPdBuf->line_B_err < U32_MAX)
    {
      pstPdBuf->line_B_err++;
    }
  }
}


// extern U16       pd_port_data_put[MUE_PD_PORT_SIZE_MAX];
// extern U16       pd_port_data_get[MUE_PD_PORT_SIZE_MAX];

UNSIGNED16 pd_process (void)
{
  AP_RESULT 					ap_result = AP_OK;
  DS_NAME 						ds_name;
  U16 pd_index;
  U16 mvb_sendportindex,mvb_recvportindex;
  U16 port_status;

  for (pd_index = 0; pd_index < MAX_PD_NUM; pd_index++)
  {
    if (stPDBuf[pd_index].pPdAttr != NULL)
    {
      if (stPDBuf[pd_index].NumOfCycleCnt < stPDBuf[pd_index].NumOfCycleMax)
      {
         stPDBuf[pd_index].NumOfCycleCnt++;
      }
      else
      {
        stPDBuf[pd_index].NumOfCycleCnt = 0;

        if ((stPDBuf[pd_index].pPdAttr->port_type == PD_SINK) &&(stPDBuf[pd_index].pPdAttr->port_addr == mvb_usr_d.recv_port_addr))
        {
          // printf("pd_index=%d\n", pd_index);
          mvb_recvportindex = pd_index;
          stPDBuf[pd_index].pPdAttr->pData = &pd_port_data_get[pd_index-mvb_recvportindex];
          ds_name.traffic_store_id = TS_ID;
          ds_name.port_address		 = stPDBuf[pd_index].pPdAttr->port_addr;
          // U32 time1 = getTime_getUs();
          ap_result = ap_get_dataset(&ds_name, stPDBuf[pd_index].pPdAttr->pData, &stPDBuf[pd_index].freshness, &port_status);
          // U32 time2 = getTime_getUs();
          // printf("%s[%d] diff=%d port_size=%d\n", __func__, __LINE__, time2-time1, stPDBuf[pd_index].pPdAttr->port_size);
          if (ap_result == AP_OK)
          {
            stPDBuf[pd_index].nPdOkCnt++;
            port_stat = port_status >> 8U;
            pd_status_diag(&stPDBuf[pd_index], port_status);
            stPDBuf[pd_index].nPdNokCnt++;

            // pd_port_data_get[pd_index-mvb_recvportindex] = \
            // ((pd_port_data_get[pd_index-mvb_recvportindex] & 0xff) << 8) | (pd_port_data_get[pd_index-mvb_recvportindex] >> 8 & 0xff);
          }
        }

        if ((stPDBuf[pd_index].pPdAttr->port_type == PD_SOURCE) && (stPDBuf[pd_index].pPdAttr->port_addr == mvb_usr_d.send_port_addr))
        {

          mvb_sendportindex = pd_index;
          stPDBuf[pd_index].pPdAttr->pData = &pd_port_data_put[pd_index-mvb_sendportindex];
          ds_name.traffic_store_id = TS_ID;
          ds_name.port_address		 = stPDBuf[pd_index].pPdAttr->port_addr;
          ap_result = ap_put_dataset(&ds_name, stPDBuf[pd_index].pPdAttr->pData);

          if (ap_result == AP_OK)
          {
            stPDBuf[pd_index].nPdOkCnt++;
          }
          else
          {
            stPDBuf[pd_index].nPdNokCnt++;
          }
        }
      }


      if (g_mvb_cycle_test == 1)
      {
        if (g_mvb_test_16ms == 1)
        {
          g_NumOfCycleCnt_0 = stPDBuf[0].NumOfCycleCnt;
          g_NumOfCycleCnt_1 = stPDBuf[1].NumOfCycleCnt;
          g_NumOfCycleCnt_2 = stPDBuf[7].NumOfCycleCnt;
          g_NumOfCycleCnt_3 = stPDBuf[8].NumOfCycleCnt;
          g_NumOfCycleCnt_4 = stPDBuf[9].NumOfCycleCnt;
        }

        if (g_mvb_test_64ms == 1)
        {
          g_NumOfCycleCnt_0 = stPDBuf[2].NumOfCycleCnt;
          g_NumOfCycleCnt_1 = stPDBuf[3].NumOfCycleCnt;
          g_NumOfCycleCnt_2 = stPDBuf[4].NumOfCycleCnt;
          g_NumOfCycleCnt_3 = stPDBuf[5].NumOfCycleCnt;
          g_NumOfCycleCnt_4 = stPDBuf[6].NumOfCycleCnt;
        }
      }
    }
  }

  return (ap_result);

} /* pd_serivce */


void pd_port_diag_clr(void)
{
  U16 pd_index;

  for (pd_index = 0; pd_index < MAX_PD_NUM; pd_index++)
  {
    stPDBuf[pd_index].freshness_err = 0U;
    stPDBuf[pd_index].line_A_err = 0U;
    stPDBuf[pd_index].line_B_err = 0U;
  }
}

/******************************************
	pd_service
********************************************/

void pd_service(void)
{

  if (g_MvbPdSrvEn == True)
  {
    
    g_MvbPdSrvRslt = pd_process();
    if (g_MvbPdSrvRslt != AP_OK)
    {
      g_MvbPdSrvErr++;
    }
    else
    {
      g_MvbPdSrvOk++;
    }
  }

  if (g_MvbPdDiagClr == 1)
  {
    printf("%s[%d]\n", __func__, __LINE__);
    pd_port_diag_clr();
    g_MvbPdDiagClr = 0;
  }
  //printf("The pd_service running end......\n");
}

void tcn_cfg_init(void)
{
  cch_VarInit();
  bls_Init();
  memset(&stPDBuf, 0, sizeof(stPDBuf));
  memset(&stPDAttr, 0, sizeof(stPDAttr));

  g_MvbPdSrvRslt = 0;
  g_MvbPdSrvErr  = 0;
  g_MvbPdSrvOk   = 0;
  g_MvbInitCfgCnt = 0;
  g_MvbInitCfgDly	= 0;
  g_MvbInitCfgDlyMax = TCN_CFG_DELAY;
  g_MvbPdDiagClr = 0;
  g_MvbDevAddr = 0;

  g_MvbPdSrvEn = False;
  g_MvbPeriodLostCnt = 4;//defaut value is 4 times

  g_LineA_Ok = 0;
  g_LineB_Ok = 0;
  port_stat  = 0;

  g_mvb_cycle_test  = 0;
  g_mvb_test_16ms   = 0;
  g_mvb_test_64ms   = 0;
  g_NumOfCycleCnt_0 = 0;
  g_NumOfCycleCnt_1 = 0;
  g_NumOfCycleCnt_2 = 0;
  g_NumOfCycleCnt_3 = 0;
  g_NumOfCycleCnt_4 = 0;

}


void Tcn_Init(void)
{
  tcn_cfg_init();
  tcn_cfg_dis_init();
}


void MvbCfgCtrlProcess(U16 pd_proc_cyc_ms)
{
    MvbCfgService(pd_proc_cyc_ms);
}

INT_X read_mvb_config(void)
{
  INT_X ret =  KWT_ERR;
  int val;

  //read [mvb]
  ret = KWT_INIParse_GetInt(INI_FILE_NAME, "mvb", "dev_addr", &val);
  if(ret == KWT_OK)
  {
    g_MvbDevAddr = val;
    // printf("read success: [%s] - %s=%d!\n","mvb","dev_addr",g_MvbDevAddr);
  }
  else
  {
    printf("read failed: [%s] - %s!\n","mvb","dev_addr");
    return ret;
  }

  char key_str[20];
  STRUCT_PD_ATTR	stPd;
  for(U8 i=0;i<8;i++)
  {
    sprintf(key_str , "mvb-pd-%d", i+1);
    //port_num
    ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "port_num", &val);
    if(ret == KWT_OK)
    {
      stPd.port_addr = val;
      // printf("read success: [%s] - %s=%d!\n",key_str,"port_num",stPd.port_addr);
    }
    else
    {
      printf("read failed: [%s] - %s!\n",key_str,"port_num");
      return ret;
    } 

    //port_dir
    ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "port_dir", &val);
    if(ret == KWT_OK)
    {
      stPd.port_type = val;
      // printf("read success: [%s] - %s=%d!\n",key_str,"port_dir",stPd.port_type);
    }
    else
    {
      printf("read failed: [%s] - %s!\n",key_str,"port_dir");
      return ret;
    }
    //port_sz
    ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "port_sz", &val);
    if(ret == KWT_OK)
    {
      stPd.port_size = val;
      // printf("read success: [%s] - %s=%d!\n",key_str,"port_sz",stPd.port_size);
    }
    else
    {
      printf("read failed: [%s] - %s!\n",key_str,"port_sz");
      return ret;
    }
    //port_prd
    ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "port_prd", &val);
    if(ret == KWT_OK)
    {
      stPd.port_period = val;
      // printf("read success: [%s] - %s=%d!\n",key_str,"port_prd",stPd.port_period);
    }
    else
    {
      printf("read failed: [%s] - %s!\n",key_str,"port_prd");
      return ret;
    }

    if(i < MAX_PD_NUM)
    {
      stPDAttr[i].port_addr   = stPd.port_addr;
      stPDAttr[i].port_period = stPd.port_period;
      stPDAttr[i].port_size   = stPd.port_size;
      stPDAttr[i].port_type   = stPd.port_type;
    }
    else
    {
      printf("pd number over than limit - %d ",MAX_PD_NUM);
      return ret;
    }
  }
  return ret;
}