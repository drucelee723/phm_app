/**
 * @file
 * @brief               Application service of MVB communication
 * @par "Archive:"      EC2_TM12_MAS_VRS00918
 * @par "Standard:"     SM-TU-07P, rev. 2
 * @par "File:"         src\ec2_tm12_mas_vrs00918\vcu_comm\com_mvb\vcu_mvb_inf.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              libor.linhart@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------
#include <string.h>
#include <stdlib.h>

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#include "../../ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "../../ec1_lib_glib_vrs00736/versions/versions.h"
#include "../../ec1_lib_glib_vrs00736/math/mathh.h"
#include "../../ec1_lib_glib_vrs00736/rtc/rtc.h"
#include "../../ec1_lib_params_vrs00770/parameters.h"
#include "prj_cfg_param.h"
#include "vcu_app_inf.h"
#include "vcu_mvb_inf.h"
#include "mvb_struct.h"
#include "mvb_com.h"
//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

#define N_BRAKE_RELEASE_MISMATCH_FILT   1250//750   //how many cycles is needed to wait to set err flag
//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------
volatile T_BCU_BOGIES       bMvbBceSlide;
volatile T_GATEWAY_PRIMARY  bMvbBcePrimaryGateway;
I16 nMvbRefSpeedTc1TCDS;
I16 nMvbRefSpeedTc2TCDS;
T_BCU_TO_TCU_DS1 *pBCUtoTCU_Half1;
T_BCU_TO_TCU_DS1 *pBCUtoTCU_Half2;
T_BRAKE_REL_MISM_FILT tBrakeRelMismatchCnt;

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------
const U16 nMvbSpeedLimit[13] = {85, 0, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 80};

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------
/**
 * @brief Inicializace MVB
 */
void MVB_Srv_Init(void)
{
  //Mvb Rx
  bMvbBceSlide.all = 0;
  bMvbBcePrimaryGateway.all = 0;
  bMvbBcePrimaryGateway.bit.fTc1 = 1;  //after resetting the data from Tc1 from the first train pulse
  bMvbBcePrimaryGateway.bit.fM2  = 1;  //after resetting the data from M2 from the second train pulse
  nMvbRefSpeedTc1TCDS  = 0;
  nMvbRefSpeedTc2TCDS  = 0;
  tBrakeRelMismatchCnt.fHalf1 = N_BRAKE_RELEASE_MISMATCH_FILT;
  tBrakeRelMismatchCnt.fHalf2 = N_BRAKE_RELEASE_MISMATCH_FILT;

}



