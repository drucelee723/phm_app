#ifndef __VCU_APP_INF_H__
#define __VCU_APP_INF_H__

//--------------------------------------------------------------------------------------------------
// EC1 H2 Global symbolic constant definitions
//--------------------------------------------------------------------------------------------------
#include "../ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "../ec1_lib_glib_vrs00736/rtc/rtc.h"

//--------------------------------------------------------------------------------------------------
// EC1 H3 Global parameterized macro definitions
//--------------------------------------------------------------------------------------------------
#define Q_COM_DELAY_TIME     (60000U)     // Delay for VCU start [ms]
#define Q_COM_DELAY_TIME_EDM (1000U)      // Delay for VCU diagnostic after EDM recovery [ms]

#define Q_VCU_TIMEOUT        (1000U)      // Timeout for data acquisition failure evaluation [ms]
#define Q_VCU_LIFETIME_CYCLE (100U)        // UNIT:[ms]
#define Q_VCU_LIFE_TIMEOUT   (Q_VCU_LIFETIME_CYCLE*10U)        //without lifesign update in 10 cycle [ms]

#define Q_BCU_TIMEOUT        (1000U)      // Timeout for data acquisition failure evaluation [ms]
#define Q_BCU_LIFETIME_CYCLE (100U)        // UNIT:[ms]
#define Q_BCU_LIFE_TIMEOUT   (Q_BCU_LIFETIME_CYCLE*10U)        //without lifesign update in 10 cycle [ms]

#define Q_TCU_LIFETIME_CYCLE (100U)        // UNIT:[ms]
#define Q_TCU_LIFE_TIMEOUT   (Q_TCU_LIFETIME_CYCLE*10U)        //without lifesign update in 10 cycle [ms]

#define CONFLICT_CNT_MAX     (1000U)			 // UNIT:[ms] 

//--------------------------------------------------------------------------------------------------
// EC1 H4 Global type definitions
//--------------------------------------------------------------------------------------------------
#define Q_ED_ACTUAL_MIN_ON   (200)          //0,2kN
#define Q_ED_ACTUAL_MIN_OFF  (100)          //0,1kN
#define Q_1S_TIMEOUT         (1000/PROC_T10_CYC)//1000ms/10ms = 100
#define Q_2S_TIMEOUT         (2000/PROC_T10_CYC)//2000ms/10ms = 200

//--------------------------------------------------------------------------------------------------
// EC1 H5 Global variable declarations
//--------------------------------------------------------------------------------------------------


//--------------------------------------------------------------------------------------------------
// EC1 H6 Global inline function definitions
//--------------------------------------------------------------------------------------------------

typedef struct
{
  U16 fInitDly      : 1;  // Delay for inital after power on
  U16 fComInitOk    : 1;  // The Communication with VCU initalised OK
  U16 fComDly       : 1;  // Delay for commnuication after initial
  U16               : 1;   
  
  U16 fVCUComStart  : 1;  // VCU communication setup
  U16 fVCURecOK     : 1;  // Acknowledging the receipt of data from VCU
  U16 fVCULifeOK    : 1;  // Confirmation of data from VCU
  U16 fVCUMsgOK     : 1;  // Confirm receipt of VCU message

  U16               : 8;   
} TRAIN_COM_STAT_BIT;
typedef union
{
  U16                 all;
  TRAIN_COM_STAT_BIT  bit;
} T_TRAIN_COM_STAT;


typedef struct
{
  U16 bVCUInit    : 1;
  U16 bVCUTx      : 1;
  U16 bVCURx      : 1;
  U16 bVCUSim     : 1;
  U16 bIamVCU2    : 1;
  U16 bLifeSign_A : 1;
  U16 bLifeSign_B : 1;
  U16						  : 9;
} VCU_COMM_CTRL_BIT;
typedef union
{
  U16                all;
  VCU_COMM_CTRL_BIT  bit;
} T_VCU_COMM_CTRL;
extern T_VCU_COMM_CTRL	stVcuSimCtrl;



/***********************************************************/

typedef struct
{
  U16 fTc1_Axle1  : 1;
  U16 fTc1_Axle2  : 1;
  U16 fTc1_Axle3  : 1;
  U16 fTc1_Axle4  : 1;
  U16 fTc2_Axle1  : 1;
  U16 fTc2_Axle2  : 1;
  U16 fTc2_Axle3  : 1;
  U16 fTc2_Axle4  : 1;
  U16 fSelf_Axle1 : 1;
  U16 fSelf_Axle2 : 1;
  U16 fSelf_Axle3 : 1;
  U16 fSelf_Axle4 : 1;
  U16             : 4;
} T_BCU_SENS_VALID;

typedef struct
{
  I16                        nBCULifeSign;
  I16 						 nBCURefSpdTc1;     //BCU reference speed of 1th trailer car(Tc1)[0.01kmh]
  I16 						 nBCURefSpdTc2;     //BCU reference speed of 2th trailer car(Tc2)[0.01kmh]
  I16 						 nBCUSpdSelfAxle1;  //Axle1 speed of local bogie[0.01kmh]
  I16 						 nBCUSpdSelfAxle2;  //Axle2 speed of local bogie[0.01kmh]
  I16 						 nBCUSpdSelfAxle3;  //Axle3 speed of local bogie[0.01kmh]
  I16 						 nBCUSpdSelfAxle4;  //Axle4 speed of local bogie[0.01kmh]
  T_BCU_SENS_VALID           bSpdSensValid;
} STRUCT_BCU_INF_TO_APP;

typedef struct
{
  U16 fBrRelMisHalf1 : 1;		//Metro
  U16 fBrRelMisHalf2 : 1;		//Metro
  U16 fBrRelMisAll   : 1;		//Tram
  U16 fBCUCommErr    : 1;
  U16                : 12;
} T_BRAKE_STAT_DIAG;

/***************Comm Data***************/
typedef struct
{
  U16 nVCU_LifeSign;

  U16 fCab1Act			: 1;
  U16 fCab2Act			: 1;
  U16 fDirForward 	    : 1;
  U16 fDirReverse 	    : 1;
  U16 fTracCmd			: 1;
  U16 fBrakeCmd 		: 1;
  U16 fMCPos0     	    : 1;
  U16 fFastBrkCmd       : 1;
  U16 fMSBCmd	        : 1;
  U16 fEBCmd            : 1;
  U16 fSecBCmd		    : 1;
  U16 fATO			    : 1;
  U16 fSleepMode        : 1;
  U16 fWashMode 		: 1;
  U16 fRscMode			: 1;
  U16 fSocketMode       : 1;

  U16 fFAM              : 1;
  U16 fBrkReleased      : 1;
  U16 fHscbOnStat		: 1;
  U16 fHscbOnCmd 		: 1;
  U16 fHscbOffCmd		: 1;
  U16 fSelfTestCmd      : 1;
  U16 fBrkDistCmd       : 1;
  U16 fRegenBlock       : 1;
  U16 fDriveBlock       : 1;
  U16 fCruiseMode 	    : 1;
  U16 fBCUSlide   	    : 1;
  U16 fParkBrkRel       : 1;
  U16 fBCUMajorEvt	    : 1;
  U16 fPantoRised 	    : 1;
  U16 fASROff           : 1;
  U16 fEDBFadeOut       : 1;

  U16 fNewWDCalib       : 1;
  U16 fNewWDUpdate      : 1;
  U16 fCFMMode			: 1;
  U16 fPantoDownCmd	    : 1;
  U16 fZeroSpeed  	    : 1;
  U16 fEBApplied        : 1;
  U16 fCleanBrkMode     : 1;
  U16 fInching          : 1;
  U16 fEDBCutVCU        : 1;
  U16 fEDBCutBCU        : 1;
  U16 fHSCBAuthor       : 1;
  U16 fDiagResetCmd     : 1;
  U16 fAutoWashMode 	: 1;
  U16 fTracSafeCut      : 1;
  
  U16                   : 2;

  U16 					nTrainNum;
  T_DATE_TIME           tRealTime;
  F32 					nTrainMass;
  U16 					nWheelDiameter_1;
  U16 					nWheelDiameter_2;
  U16 					nWheelDiameter_3;
  U16 					nWheelDiameter_4;
  I16 					nRelForce;
  U16 					nSpeedLimit;   //[0.01km/h]
  U16 					nTrainSpeed;   //[km/h]
  STRUCT_BCU_INF_TO_APP stBcuInf2App;
} STRUCT_INF_TO_APP;

typedef union
{
  U16 all[4];
  STRUCT_INF_TO_APP bits;
} UNION_INF_TO_APP;


extern volatile T_TRAIN_COM_STAT stTrainComStat;

//VCU => TCU
extern volatile UNION_INF_TO_APP   stInf2App;
//CANOpen: VCU => TCU
//MVB    : BCU => TCU
extern volatile STRUCT_BCU_INF_TO_APP *pBcuInf2App;

extern volatile T_BRAKE_STAT_DIAG bBCUStatDiag;
extern I16 nBCURefSpdTc1Fil;
extern I16 nBCURefSpdTc2Fil;
extern U16 nWDUpdatePulse;
extern U16 nWDCalibPulse;

extern U16 nSlipSlideCnt;
extern U16 nSelfTestCnt;
extern U32 nTcuVerPacked_u32;
extern U16 nDistance_u16;

extern U32 nPowEnergyKwH;
extern U32 nRegenEnergyKwH;
extern U32 nBrakeEnergyKwH;
extern U16 nPowEnergyKwH_Pulse;
extern U16 nRegenEnergyKwH_Pulse;
extern U16 nBrakeEnergyKwH_Pulse;

extern U16 nDistanceKm_Pulse;

/********************************************************/
//TCU => VCU
//extern volatile STRUCT_APP_TO_INF   stApp2Inf;

extern U16 nVCURecErrCouter;
extern U16 nVCULifeErrCouter;
extern U16 nVCUMsgErrCounter;
extern U16 nBCUMsgErrCounter;
extern U16 nTCUMsgErrCounter;

void vcu_com_Init(void);
void vcu_com_init_process(U16 exe_cyc_ms, U16 pd_proc_cyc_ms);
void vcu_com_protocol_process(U16 exe_cyc_ms);
void vcu_com_rx_process(U16 exe_cyc_ms, U16 bEDM);
void vcu_com_tx_process(void);
void vcu_com_diag_process(U16 exe_cyc_ms, U16 bEDM);
void Inf_App_Update_Process(U16 exe_cyc_ms);

#endif
