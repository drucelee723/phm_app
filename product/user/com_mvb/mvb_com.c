/**
 * @file
 * @brief               Initialization & service of MVB interface
 * @par "Archive:"      EC2_TM12_MAS_VRS00918
 * @par "Standard:"     SM-TU-07P, rev. 2
 * @par "File:"         src\ec2_tm12_mas_vrs00918\mvb_com\mvb_com.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              libor.linhart@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------
#include <string.h>
//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#include "../../ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "mvb_com.h"
#include "vcu_app_inf.h"
//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------
T_VCU_TO_TCU_DS1 tVCUtoTCU_1;
T_VCU_TO_TCU_DS2 tVCUtoTCU_2;
T_VCU_TO_TCU_DS3 tVCUtoTCU_3;

T_TCU_TO_VCU_DS1 tTCUtoVCU_1;
T_TCU_TO_VCU_DS2 tTCUtoVCU_2;
T_TCU_TO_VCU_DS3 tTCUtoVCU_3;

T_MVB_PORT_DIAG  bMVBPortDiag;   /**<@brief MVB Port Diag , [(-)],1,1,b*/
//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------
void mvbUserInit(void);

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------
/**
 * @brief Messages addition
 */

/**
 * @brief User initialization of MVB communication
 */
void mvbUserInit(void)
{
  bMVBPortDiag.all   = 0;
}


void Mvb_Cfg_Init(void)
{
  MVB_Srv_Init();
  mvbUserInit();
  Tcn_Init((Bool)False, (Bool)True);
}

void MvbCom_Init_Process(U16 exe_cyc_ms, U16 pd_proc_cyc_ms)
{
 
  //  if (g_MvbInitCfgDly < g_MvbInitCfgDlyMax)
  //  {
  //    g_MvbInitCfgDly = g_MvbInitCfgDly + exe_cyc_ms;
  //  }
  //  else
  //  {
     stTrainComStat.bit.fInitDly = True;
    MvbCfgCtrlProcess(pd_proc_cyc_ms);
  // }

  if (enMvbCfgDis == MVB_CFG_DIS_MVBRUN)
  {
    stTrainComStat.bit.fComInitOk = 1;
  }
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------
