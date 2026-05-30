//--------------------------------------------------------------------------------------------------
// EC1 H1 Anti-multiple include protection
//--------------------------------------------------------------------------------------------------
#ifndef __PRJ_CFG_PRARM_H__
#define __PRJ_CFG_PRARM_H__


//--------------------------------------------------------------------------------------------------
// EC1 H2 Global symbolic constant definitions
//--------------------------------------------------------------------------------------------------
#include "../ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "par/par_def.h"

//--------------------------------------------------------------------------------------------------
// EC1 H3 Global parameterized macro definitions
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 H4 Global type definitions
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 H5 Global variable declarations
//--------------------------------------------------------------------------------------------------
/*****************************************RESTRICTION OF PARAMETER*********************************/
#define P_MAX_VELOCITY                 (9000U)
//--------------------------------------------------------------------------------------------------
// EC1 H6 Global inline function definitions
//--------------------------------------------------------------------------------------------------
#define SEC_TO_MS                       (1000)
#define MIN_TO_SEC                      (60)
#define HOUR_TO_MIN                     (60)
#define HOUR_TO_SEC                     (MIN_TO_SEC*HOUR_TO_MIN)
#define KW_TO_W                         (1000)
#define KM_TO_M                         (1000)
#define M_TO_MM                         (1000)
#define MPS_TO_KMPH                     (3.6f)
#define RADS_TO_RPM                     (30.0f/Q_PI_F32)      //rad/s -> r/min
#define POW_EFFICIENCY                         (0.85f)
/****************** APPLICATION MODE **************************/
#define N_TRAM                        1   // operation on tram
#define N_METRO                       3   // operation on metro

//--------------------------------------------------------------------------------------------------
// EC1 H7 Global function complete prototypes
//--------------------------------------------------------------------------------------------------
#define Q_REL_TORQ_PCT_MAX              (100)   //100% percent of MAX Torque
#define Q_MAX_REL_TORQUE                (1000)

/********************************SPEED**********************************/
#define Q_MAX_VELOCITY                      (tPar.qParSpdMax)         //90.0km/h

/*************************** TRAIN WEIGHT ****************************/
#define Q_AW0_MASS                          (tPar.qParTrainMassAW0*10)   //184698.0
#define Q_AW2_MASS                          (tPar.qParTrainMassAW2*10)   //360510.0
#define Q_AW3_MASS                          (tPar.qParTrainMassAW3*10)   //323600.0
#define Q_EDM_MASS                          (tPar.qParTrainMassAW3*10)   //323600.0
#define Q_CAM_MASS                          (tPar.qParTrainMassAW3*10)   //323600.0
#define Q_HIP_MASS                          (tPar.qParTrainMassAW2*10)   //360510.0  High Power



/************************************************************************************
                                   TRAIN CONFIGURATION
*************************************************************************************/
typedef struct
{
  U16 nCodePin;
  U16 nBoxId;
} STRUCT_BOX_PIN_ID;

#define SIDE_TC1        0x01
#define SIDE_TC2        0x02

typedef struct
{
  U16 nBoxId;
  U16 nCarNum;
  U16 nSideTc1OrTc2;
} STRUCT_TRAIN_TOPO;

#define CAR_NUM                         6                   //
#define TCU_BOX_NUM                     4                   //number of TCU Box
#define BCU_TRAILER_BOX_NUM             2                   //number of BCU Box in Trailer Bogie

//defination of CAR Number
#define CAR_1                                            (1)
#define CAR_2                                            (2)
#define CAR_3                                            (3)
#define CAR_4                                            (4)
#define CAR_5                                            (5)
#define CAR_6                                            (6)

//Relation Of BOX Node ID WITH Cabinet Location
#define NO_TCU_BOX                                       (0)
#define BOX_ID_1                                         (1)
#define BOX_ID_2                                         (2)
#define BOX_ID_3                                         (3)
#define BOX_ID_4                                         (4)

//Relation Of BOX PIN CODE WITH BOX Node ID
#define BOX_CODE_1                                       (0b001)//Mp1:001
#define BOX_CODE_2                                       (0b010)//M1 :010
#define BOX_CODE_3                                       (0b100)//M2 :100
#define BOX_CODE_4                                       (0b111)//Mp2:111

#define BOX_CODE_VAL                   {                              \
                                              {BOX_CODE_1,BOX_ID_1},  \
                                              {BOX_CODE_2,BOX_ID_2},  \
                                              {BOX_CODE_3,BOX_ID_3},  \
                                              {BOX_CODE_4,BOX_ID_4}   \
                                       }

#define TRAIN_TOPO_VAL                 {                                 \
                                              {BOX_ID_1,CAR_2,SIDE_TC1}, \
                                              {BOX_ID_2,CAR_3,SIDE_TC1}, \
                                              {BOX_ID_3,CAR_4,SIDE_TC2}, \
                                              {BOX_ID_4,CAR_5,SIDE_TC2}  \
                                       }

extern const STRUCT_TRAIN_TOPO nTrainTopo[TCU_BOX_NUM];
extern const STRUCT_BOX_PIN_ID stBoxPinId[TCU_BOX_NUM];

/************************************************************************************
                                   PROJECT CONFIGURATION
*************************************************************************************/
#define MASCON_TYPE_STEP              0x00
#define MASCON_TYPE_NOSTEP            0x01

#define EDB_FO_CMD_TCU                0x00
#define EDB_FO_CMD_VCU                0x01

#define TRUST_COM_SIGNAL              0x00
#define TRUST_IO_SIGNAL               0x01
#define TRUST_BOTH_SIGNAL             0x02


typedef struct
{
  U16 fNoBcuSpd         : 1; /**<@brief TCU CANNOT get speed and speed sensor of current bogie from BCU*/
  U16 fBrkRelDiag       : 1; /**<@brief Brake release diagnostic switch*/
  U16 fHscbOnCtrl       : 1; /**<@brief Control Switch on HSCB*/
  U16 fMasConType       : 1; /**<@brief linear 0 - Step-Level*/
  U16 fBrkInEDMDis      : 1; /**<@brief EDB disabled in EDM*/
  U16 fSpdLimitDis      : 1; /**<@brief Disable speed limiation function*/
  U16 fEdbFadeOutCmd    : 1; /**<@brief Control base on by TCU send to VCU/BCU, 1 - Command Received from VCU*/
  U16 fMotorOmgMes      : 1; /**<@brief Enable motor speed measure function in MASTER*/
  U16 fDrvNatCharOff    : 1; /**<@brief Traction char. drive torque limiation of Nature Char disable*/
  U16 fTorqCompByBox    : 1; /**<@brief Torque Compensate when find Other Box is in VVVF Out Status*/
  U16 fMotorOmgSIL2     : 1; /**<@brief Motor speed measure function SIL2*/
  U16 fRealTorqSIL2     : 1; /**<@brief Real Torque Feedback function SIL2*/
  U16 fTrdpSdtEnable    : 1; 
  U16 fAnalogCorrect    : 1; 
  U16 fEDMHardLine      : 1; /**<@brief  EDM IO Signal is available                         */
  U16 fOvspApproachDis  : 1;
} ST_PROJECT_CFG;

typedef union
{
  U16                  all;
  ST_PROJECT_CFG       bit;
} STRUCT_PROJECT_CFG;

extern STRUCT_PROJECT_CFG   stPrjCfg;

typedef struct
{
  U16 fZeroSpd_fb    : 1; /**<@brief  Zerospeed feedback IO Signal is available          */
  U16 fEDBOk_fb      : 1; /**<@brief  EDBOOK    feedback IO Signal is available          */
  U16 fPantoRised    : 1; /**<@brief  Pantograph rised status  IO Signal is available    */
  U16 fPantoDownCmd  : 1; /**<@brief  Pantograph down  command IO Signal is available    */
  U16 fBrkReleased   : 1; /**<@brief  Brake Release status  IO Signal is available       */
  U16 fHscbOffCmd    : 1; /**<@brief  HSCB OFF command IO Signal is available            */
  U16 fHscbOnCmd     : 1; /**<@brief  HSCB ON  command IO Signal is available            */
  U16 fMSBCmd        : 1; /**<@brief  Max Service brake command IO Signal is available   */
  U16 fEBCmd         : 1; /**<@brief  Emergency brake command IO signal is available     */
  U16 fFastBrkCmd    : 1; /**<@brief  Fast   brake command IO signal is available        */
  U16 fSecBCmd       : 1; /**<@brief  Safety brake command IO signal is available        */
  U16 fDriveBlock    : 1; /**<@brief  Traction Inhibit command IO signal is available    */
  U16                : 4;
} ST_SIGNAL_CFG;

typedef union
{
  U16                  all;
  ST_SIGNAL_CFG       bit;
} T_SIGNAL_CFG;
extern T_SIGNAL_CFG   stIOCfg;
extern T_SIGNAL_CFG   stComCfg;

typedef struct
{
  U16 bIOTx      : 1;
  U16 bIORx      : 1;
  U16 bInoTx     : 1;
  U16 bInoRx     : 1;
  U16 bPWM       : 1;
  U16 bWatchDog  : 1;
  U16 bDiag      : 1;
  U16 bAnalog    : 1;
  U16 bTest      : 1;
  U16            : 7;
} STRUCT_SIM_DEBUG;
extern STRUCT_SIM_DEBUG stSimDebug;

extern U16 qNumTrailerBogie;
extern U16 qNumOfBox;
extern U16 qNumOfMotorPerBox;
extern U16 qNumMotorTotal;
extern F32 qRampCalcBrkCoeff;
extern F32 qRampCalcDrvCoeff;

extern I16 qTorqueMax;

extern I16 qRelTorqBrakeMax;
extern I16 qRelTorqDriveMax;
extern I16 qRelTorqHiPowMax;

extern I16 qTracCharBrakeRpsMax;
extern I16 qTracCharDriveRpsMax;
extern I16 qTracCharHiPowRpsMax;
extern I16 qTracCharDriveRpsMax2;

/*********tracCharCorrCalc****************/
extern F32 qTracCharMotorT_K;
extern F32 qTracCharMotorT_B;
extern F32 qPowLimDrvDCVolt_K1;
extern F32 qPowLimDrvDCVolt_B1;
extern F32 qPowLimBrkDCVolt_K1;
extern F32 qPowLimBrkDCVolt_B1;
extern F32 qPowLimDrvDCVolt_K2;
extern F32 qPowLimDrvDCVolt_B2;
extern F32 qPowLimBrkDCVolt_K2;
extern F32 qPowLimBrkDCVolt_B2;

extern F32 qIgbtLim0CoolNok_K;
extern F32 qIgbtLim0CoolNok_B;
extern F32 qIgbtLim1CoolNok_K;
extern F32 qIgbtLim1CoolNok_B;
extern F32 qIgbtLim1CoolOk_K;
extern F32 qIgbtLim1CoolOk_B;
extern F32 qIgbtLim2_K;
extern F32 qIgbtLim2_B;
extern F32 qIgbtLim3_K;
extern F32 qIgbtLim3_B;


void MramInitCheck(void);
void PrjCfgParameterInit(void);
void PrjCfgParaReInit(void);
U16  CheckValidBoxId(U16 nBoxId);
U16  checkBox(U16 node);
void y_kx_b(F32 X0, F32 Y0, F32 X1, F32 Y1, F32 *K, F32 *B);

#endif


