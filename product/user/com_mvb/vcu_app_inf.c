#include <string.h>
#include "vcu_app_inf.h"
#include "mvb_cfg.h"
#include "mvb_com.h"
#include "kwt_mvb.h"

#define MUE_PD_PORT_SIZE_MAX 64
/*******************Comm Status*************************/
volatile T_TRAIN_COM_STAT stTrainComStat;
T_VCU_COMM_CTRL	stVcuSimCtrl;
volatile UNION_INF_TO_APP stInf2App;

U16 nComDelayCnt;
U16 nVCU_LifeTime_old;
U16 nVCURecOkCnt;
U16 nVCULifeOkCnt;
U16 nVCURecErrCouter;
U16 nVCULifeErrCouter;
U16 nVCURecOkTimeOut;
U16 nVCULifeOkTimeOut;
// U16 pd_port_data_put[MUE_PD_PORT_SIZE_MAX];
// U16 pd_port_data_get[MUE_PD_PORT_SIZE_MAX];

void vcu_com_Init(void) 
{

  /******Comm Status********/
  memset((void*)&stTrainComStat,    0, sizeof(T_TRAIN_COM_STAT));
  memset((void*)&stVcuSimCtrl, 		0, sizeof(T_VCU_COMM_CTRL));
  memset(pd_port_data_put, 		0, sizeof(pd_port_data_put));
  memset(pd_port_data_get, 		0, sizeof(pd_port_data_get));
  nComDelayCnt    = 0;
  nVCU_LifeTime_old   = 0;
  nVCURecOkCnt        = 0;
  nVCULifeOkCnt       = 0;
  nVCURecErrCouter    = 0;
  nVCULifeErrCouter   = 0;
  nVCURecOkTimeOut		= Q_VCU_TIMEOUT;
  nVCULifeOkTimeOut 	= Q_VCU_LIFE_TIMEOUT;
  Mvb_Cfg_Init();

}


/**
* @brief VCU status evaluation
* @param nPer Period of function Called [ms]
*/
void vcu_com_diag(U16 exe_cyc_ms)
{
  static U16 bVCUSimRx = 0;

  // Delay for diagnose after commnuication with VCU
  if (stTrainComStat.bit.fComInitOk == True)
  {
    if(stTrainComStat.bit.fVCUMsgOK && stTrainComStat.bit.fVCULifeOK)
    {
      nComDelayCnt = Q_COM_DELAY_TIME;
    }

    if (nComDelayCnt < Q_COM_DELAY_TIME)
    {
      nComDelayCnt += exe_cyc_ms;
      stTrainComStat.bit.fComDly = 0;
    }
    else
    {
      stTrainComStat.bit.fComDly = 1;
    }
  }

  // diagnostic for VCU lifesign
  if (stInf2App.bits.nVCU_LifeSign != nVCU_LifeTime_old)
  {
    stTrainComStat.bit.fVCULifeOK = 1;
    nVCU_LifeTime_old    = stInf2App.bits.nVCU_LifeSign;
    nVCULifeOkCnt   = 0;
  }
  else
  {
    if (nVCULifeOkCnt < nVCULifeOkTimeOut)
    {
      nVCULifeOkCnt += exe_cyc_ms;
    }
    else
    {
      if (stTrainComStat.bit.fVCULifeOK == 1)
      {
        nVCULifeErrCouter++;
        stTrainComStat.bit.fVCULifeOK = 0;
      }
    }
  }
 
  if ((stVcuSimCtrl.bit.bVCURx == 0) && (bVCUSimRx == 1))
  {
    memset((void*)&stTrainComStat,    0, sizeof(T_TRAIN_COM_STAT));
  }
  bVCUSimRx = stVcuSimCtrl.bit.bVCURx;
}


void vcu_com_init_process(U16 exe_cyc_ms, U16 pd_proc_cyc_ms)
{
  MvbCom_Init_Process(exe_cyc_ms, pd_proc_cyc_ms);
}


void vcu_com_protocol_process(U16 exe_cyc_ms)
{
  pd_service();
}

void vcu_com_rx_process(U16 exe_cyc_ms, U16 bEDM)
{
}

void vcu_com_tx_process(void)
{
}

void vcu_com_diag_process(U16 exe_cyc_ms, U16 bEDM)
{
  static U16 bEDM_Old = 0;

  if (bEDM == 0)
  {
    vcu_com_diag(exe_cyc_ms);
  }
  else if (bEDM_Old == 0)
  {
    stTrainComStat.bit.fVCURecOK = 0;
    stTrainComStat.bit.fVCUMsgOK = 0;
    stTrainComStat.bit.fComDly   = 0;
    nComDelayCnt = Q_COM_DELAY_TIME - Q_COM_DELAY_TIME_EDM;
  }
  else
  {
   //over esle if  need else
  }
  printf("MVB init successfully finally ....\n");
  bEDM_Old = bEDM;
}
