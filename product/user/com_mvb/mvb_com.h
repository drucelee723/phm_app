/**
 * @file
 * @brief               Inicializace a obsluha MVB rozhrani
 * @par "Archive:"      EC2_TM12_MAS_VRS00918
 * @par "Standard:"     SM-TU-07P, rev. 2
 * @par "File:"         src\ec2_tm12_mas_vrs00918\mvb_com\mvb_com.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              libor.linhart@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __MVB_COM_H__
#define __MVB_COM_H__

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
#include "../../ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "mvb_struct.h"

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
#include "mvb_cfg.h"
#include "mvb_cfg_dis.h"


//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
typedef struct
{
  U16 fPort1_Ok : 1;
  U16 fPort2_Ok : 1;
  U16 fPort3_Ok : 1;
  U16 fPort4_Ok : 1;
  U16 fPort5_Ok : 1;
  U16 fPort6_Ok : 1;
  U16 fPort7_Ok : 1;
  U16 fPort8_Ok : 1;
  U16 fPort9_Ok : 1;
  U16 fPortA_Ok : 1;
  U16 fPortB_Ok : 1;
  U16 fPortC_Ok : 1;
  U16 fPortD_Ok : 1;
  U16 fPortE_Ok : 1;
  U16 fPortF_Ok : 1;
} T_MVB_PORT_DIAG_BIT;

typedef union
{
  U16                 all;
  T_MVB_PORT_DIAG_BIT bit;
} T_MVB_PORT_DIAG;
//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------
extern T_VCU_TO_TCU_DS1 tVCUtoTCU_1;
extern T_VCU_TO_TCU_DS2 tVCUtoTCU_2;
extern T_VCU_TO_TCU_DS3 tVCUtoTCU_3;
extern T_BCU_TO_TCU_DS1 tBCUtoTCU_1;
extern T_BCU_TO_TCU_DS1 tBCUtoTCU_2;
extern T_BCU_TO_TCU_DS1 tBCUtoTCU_3;
extern T_BCU_TO_TCU_DS1 tBCUtoTCU_4;
extern T_TCU_TO_VCU_DS1 tTCUtoTCU_1;
extern T_TCU_TO_VCU_DS1 tTCUtoTCU_2;
extern T_TCU_TO_VCU_DS1 tTCUtoTCU_3;

extern T_TCU_TO_VCU_DS1 tTCUtoVCU_1;
extern T_TCU_TO_VCU_DS2 tTCUtoVCU_2;
extern T_TCU_TO_VCU_DS3 tTCUtoVCU_3;
extern T_TCU_TO_BCU_DS1 tTCUtoBCU_1;

extern T_MVB_PORT_DIAG  bMVBPortDiag;   /**<@brief MVB Port Diag , [(-)],1,1,b*/

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
void Mvb_Cfg_Init(void);
void MvbCom_Init_Process(U16 exe_cyc_ms, U16 pd_proc_cyc_ms);

#endif //__MVB_COM_H__
