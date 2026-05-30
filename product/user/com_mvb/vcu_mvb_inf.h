/**
 * @file
 * @brief               Application service of MVB communication
 * @par "Archive:"      EC2_TM12_MAS_VRS00918
 * @par "Standard:"     SM-TU-07P, rev. 2
 * @par "File:"         src\ec2_tm12_mas_vrs00918\vcu_comm\com_mvb\vcu_mvb_inf.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    KingWay Railway Transportion Ltd Co
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __VCU_MVB_INF_H__
#define __VCU_MVB_INF_H__

#include "../../ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------



//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

typedef struct
{
  U16 fTc1_B1 	: 1;
  U16 fTc1_B2 	: 1;
  U16 fMp1_B1 	: 1;
  U16 fMp1_B2 	: 1;
  U16 fM1_B1	: 1;
  U16 fM1_B2	: 1;
  U16 fM2_B1	: 1;
  U16 fM2_B2	: 1;
  U16 fMp2_B1 	: 1;
  U16 fMp2_B2 	: 1;
  U16 fTc2_B1 	: 1;
  U16 fTc2_B2 	: 1;
  U16 fAll		: 1;
  U16 			: 3;
} T_BCU_BOGIES_BITS;
typedef union
{
  U16               all;
  T_BCU_BOGIES_BITS bit;
} T_BCU_BOGIES;

typedef struct
{
  U16 fTc1	 : 1;
  U16 fM1 	 : 1;
  U16 fTc2	 : 1;
  U16 fM2 	 : 1;
  U16 fTc1_N : 1;
  U16 fM1_N  : 1;
  U16 fTc2_N : 1;
  U16 fM2_N  : 1;
  U16        : 8;

} T_GATEWAY_PRIMARY_BITS;
typedef union
{
  U16                    all;
  T_GATEWAY_PRIMARY_BITS bit;
} T_GATEWAY_PRIMARY;

///for filtering of brake release mismatch
typedef struct
{
  U16 fHalf1;
  U16 fHalf2;
} T_BRAKE_REL_MISM_FILT;
//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
void MVB_Srv_Init(void);
void MVB_Rx(void);
void MVB_Send(void);

#endif //__MVB_SRV_H__
