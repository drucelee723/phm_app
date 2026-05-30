/**
 * @file
 * @brief               Definition of data interface MAS<=>VCU
 * @par "Archive:"      EC2_TM12.3_MAS_VRS01093
 * @par "Standard:"     SM-TU-07P, rev. 2
 * @par "File:"         mvb_struct.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              libor.linhart@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __MVB_STRUCT_H__
#define __MVB_STRUCT_H__

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
#include "../../ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "mvb_cfg.h"

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
#define DATA_BIG_ENDIAN
//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//*************************************************************************
// Data Interface VCU -> MAS
//*************************************************************************
//port 0x001 T=16msec, Size=16Byte
typedef struct
{
  U16 LifeSign;
#ifdef DATA_BIG_ENDIAN
  U16                : 1;
  U16 fATO           : 1;
  U16 fEBApplied     : 1;
  U16                : 1;
  U16 fFastBrakeCmd  : 1;
  U16 fBrakeCmd      : 1;
  U16 fTracCmd       : 1;
  U16                : 1;

  U16 CusTrainSet    : 8;
  I16 CiEffDmd;                  //valid range: -100%~100%
  //brake:-100%~0
  //drive:0~+100%
  //-200%��+200%:-32768��32767

  U16 CusDateYear    : 8;
  U16 CusDateMonth   : 8;
  U16 CusDateDay     : 8;
  U16 CusDateHour    : 8;
  U16 CusDateMinute  : 8;
  U16 CusDateSecond  : 8;
#else
  U16 CusTrainSet    : 8;

  U16                : 1;
  U16 fTracCmd       : 1;
  U16 fBrakeCmd      : 1;
  U16 fFastBrakeCmd  : 1;
  U16                : 1;
  U16 fEBApplied     : 1;
  U16 fATO           : 1;
  U16                : 1;

  I16 CiEffDmd;                  //valid range: -100%~100%
  //brake:-100%~0
  //drive:0~+100%
  //-200%��+200%:-32768��32767
  U16 CusDateMonth   : 8;
  U16 CusDateYear    : 8;
  U16 CusDateHour    : 8;
  U16 CusDateDay     : 8;
  U16 CusDateSecond  : 8;
  U16 CusDateMinute  : 8;

#endif
  U16 Spare1;
  U16 Spare2;
#ifdef MVB_COM_SIL2
  U16 reserved1;
  U16 reserved2;
  U16 reserved3;
  U16 reserved4;
  U16 port_addr;
  U16 device_id;
  U16 RCR32_L_val;
  U16 RCR32_H_val;
#endif
} ST_VCU_TO_TCU_DS1;
typedef union
{
#ifndef MVB_COM_SIL2
  U16               all[PD_SIZE_16B / 2U];
#else
  U16               all[PD_SIZE_32B / 2U];
#endif
  ST_VCU_TO_TCU_DS1 bits;
} T_VCU_TO_TCU_DS1;

//port 0x020 T=16msec, Size=16Byte
typedef struct
{
#ifdef DATA_BIG_ENDIAN
  U16 fDirForward    : 1;
  U16 fRscMode       : 1;
  U16 fWashMode      : 1;
  U16                : 2;
  U16 fSleepMode     : 1;
  U16 fCab2Act       : 1;
  U16 fCab1Act       : 1;
                     
  U16                : 7;
  U16 fDirReverse    : 1;

  U16                : 5;
  U16 fTracSafeCut   : 1;
  U16 fHscbOFF       : 1;
  U16 fHscbON        : 1;
                     
  U16                : 8;
                     
  U16 fBrkDistCmd    : 1;
  U16                : 2;
  U16 fEPReleased    : 1; //all EP brake release
  U16 fEDBCutoutMp2  : 1;
  U16 fEDBCutoutM2   : 1;
  U16 fEDBCutoutM1   : 1;
  U16 fEDBCutoutMp1  : 1;
  
  U16                : 7;
  U16 fSelfTestCmd   : 1;
                     
  U16                : 8;
  
  U16 fMp2_Locked    : 1;
  U16 fMp2_Shop      : 1;
  U16 fMp2_Ground    : 1;
  U16 fMp2_Line      : 1;
  U16 fMp1_Locked    : 1;
  U16 fMp1_Shop      : 1;
  U16 fMp1_Ground    : 1;
  U16 fMp1_Line      : 1;
#else                
  U16 fDirReverse    : 1;
  U16                : 7;
  U16 fCab1Act       : 1;
  U16 fCab2Act       : 1;
  U16 fSleepMode     : 1;
  U16                : 2;
  U16 fWashMode      : 1;
  U16 fRscMode       : 1;
  U16 fDirForward    : 1;


  U16                : 8;
  U16 fHscbON        : 1;
  U16 fHscbOFF       : 1;
  U16 fTracSafeCut   : 1;
  U16                : 5;

  U16 fSelfTestCmd   : 1;
  U16                : 7;
  U16 fEDBCutoutMp1  : 1;
  U16 fEDBCutoutM1   : 1;
  U16 fEDBCutoutM2   : 1;
  U16 fEDBCutoutMp2  : 1;
  U16 fEPReleased    : 1; //all EP brake release
  U16                : 2;
  U16 fBrkDistCmd    : 1;

  U16 fMp1_Line      : 1;
  U16 fMp1_Ground    : 1;
  U16 fMp1_Shop      : 1;
  U16 fMp1_Locked    : 1;
  U16 fMp2_Line      : 1;
  U16 fMp2_Ground    : 1;
  U16 fMp2_Shop      : 1;
  U16 fMp2_Locked    : 1;
  U16                : 8;
#endif
  U16 Reserve1;
  U16 nTrainWeight;
  U16 Reserve2;
#ifdef DATA_BIG_ENDIAN
  U16                : 8;
  U16 SpeedLimit     : 8; //0-12: No Limit,0,25,30,35,40,45,50,55,60,65,70,80
#else
  U16 SpeedLimit     : 8; //0-12: No Limit,0,25,30,35,40,45,50,55,60,65,70,80
  U16                : 8;
#endif
#ifdef MVB_COM_SIL2
  U16 reserved1;
  U16 reserved2;
  U16 reserved3;
  U16 reserved4;
  U16 port_addr;
  U16 device_id;
  U16 RCR32_L_val;
  U16 RCR32_H_val;
#endif
} ST_VCU_TO_TCU_DS2;
typedef union
{
#ifndef MVB_COM_SIL2
  U16 			  all[PD_SIZE_16B / 2U];
#else
  U16 			  all[PD_SIZE_32B / 2U];
#endif
  ST_VCU_TO_TCU_DS2 bits;
} T_VCU_TO_TCU_DS2;

//port 0x021 T=64msec, Size=8Byte
typedef struct
{
#ifdef DATA_BIG_ENDIAN
  U16 CusWD_Mp1         : 8;
  U16 CusWD_M1          : 8;    //770��840 mm��1mm/bit��0x00=770mm�� 0x46=840mm��

  U16 CusWD_M2          : 8;
  U16 CusWD_Mp2         : 8;

  U16                   : 4;
  U16 fNewWDSet_Mp2     : 1;
  U16 fNewWDSet_M2      : 1;
  U16 fNewWDSet_M1      : 1;
  U16 fNewWDSet_Mp1     : 1;
  
  U16                   : 8;
#else
  U16 CusWD_M1          : 8; //770��840 mm��1mm/bit��0x00=770mm�� 0x46=840mm��
  U16 CusWD_Mp1         : 8;
                        
  U16 CusWD_Mp2         : 8;
  U16 CusWD_M2          : 8;
                        
  U16                   : 8;
  U16 fNewWDSet_Mp1     : 1;
  U16 fNewWDSet_M1      : 1;
  U16 fNewWDSet_M2      : 1;
  U16 fNewWDSet_Mp2     : 1;
  U16                   : 4;
#endif
  U16 Reserve1;
#ifdef MVB_COM_SIL2
  U16 port_addr;
  U16 device_id;
  U16 RCR32_L_val;
  U16 RCR32_H_val;
#endif
} ST_VCU_TO_TCU_DS3;
typedef union
{
#ifndef MVB_COM_SIL2
  U16 			  all[PD_SIZE_08B / 2U];
#else
  U16 			  all[PD_SIZE_16B / 2U];
#endif
  ST_VCU_TO_TCU_DS3 bits;
} T_VCU_TO_TCU_DS3;

//*************************************************************************
// Data Interface BCU -> TCU
//*************************************************************************
//port 0xiCF (i=1,3,4,6) T=64msec, Size=32Byte

typedef struct
{
#ifdef DATA_BIG_ENDIAN
  U16 fMp_B2N2    : 1;
  U16 fMp_B2N1    : 1;
  U16 fMp_B1N2    : 1;
  U16 fMp_B1N1    : 1;
  U16 fTc_B2N2    : 1;
  U16 fTc_B2N1    : 1;
  U16 fTc_B1N2    : 1;
  U16 fTc_B1N1    : 1;

  U16 fSlide_Mp_B2: 1;
  U16 fSlide_Mp_B1: 1;
  U16 fSlide_Tc_B2: 1;
  U16 fSlide_Tc_B1: 1;
  U16 fM_B2N2     : 1;
  U16 fM_B2N1     : 1;
  U16 fM_B1N2     : 1;
  U16 fM_B1N1     : 1;
#else
  U16 fM_B1N1     : 1;
  U16 fM_B1N2     : 1;
  U16 fM_B2N1     : 1;
  U16 fM_B2N2     : 1;
  U16 fSlide_Tc_B1: 1;
  U16 fSlide_Tc_B2: 1;
  U16 fSlide_Mp_B1: 1;
  U16 fSlide_Mp_B2: 1;

  U16 fTc_B1N1    : 1;
  U16 fTc_B1N2    : 1;
  U16 fTc_B2N1    : 1;
  U16 fTc_B2N2    : 1;
  U16 fMp_B1N1    : 1;
  U16 fMp_B1N2    : 1;
  U16 fMp_B2N1    : 1;
  U16 fMp_B2N2    : 1;
#endif
} T_SPEED_VALID_HALF_BITS;

typedef union
{
  U16                     all;
  T_SPEED_VALID_HALF_BITS bit;
} T_SPEED_VALIDITY_HALF;

typedef struct
{
#ifdef DATA_BIG_ENDIAN
  U16 fEPAvail_M_B2   : 1;
  U16 fEPAvail_M_B1   : 1;
  U16 fEPAvail_Mp_B2  : 1;
  U16 fEPAvail_Mp_B1  : 1;
  U16 fEPAvail_Tc_B2  : 1;
  U16 fEPAvail_Tc_B1  : 1;
  U16 fSlide_M_B2     : 1;
  U16 fSlide_M_B1     : 1;

  U16 fMediumFault    : 1;
  U16 fMajorFault     : 1;
  U16 fEBAvail_M_B2   : 1;
  U16 fEBAvail_M_B1   : 1;
  U16 fEBAvail_Mp_B2  : 1;
  U16 fEBAvail_Mp_B1  : 1;
  U16 fEBAvail_Tc_B2  : 1;
  U16 fEBAvail_Tc_B1  : 1;
#else
  U16 fEBAvail_Tc_B1  : 1;
  U16 fEBAvail_Tc_B2  : 1;
  U16 fEBAvail_Mp_B1  : 1;
  U16 fEBAvail_Mp_B2  : 1;
  U16 fEBAvail_M_B1   : 1;
  U16 fEBAvail_M_B2   : 1;
  U16 fMajorFault     : 1;
  U16 fMediumFault    : 1;

  U16 fSlide_M_B1     : 1;
  U16 fSlide_M_B2     : 1;
  U16 fEPAvail_Tc_B1  : 1;
  U16 fEPAvail_Tc_B2  : 1;
  U16 fEPAvail_Mp_B1  : 1;
  U16 fEPAvail_Mp_B2  : 1;
  U16 fEPAvail_M_B1   : 1;
  U16 fEPAvail_M_B2   : 1;
#endif
} T_EP_AVAILABLE_HALF_BITS;
typedef union
{
  U16                      all;
  T_EP_AVAILABLE_HALF_BITS bit;
} T_EP_AVAILABLE_HALF;

typedef struct
{
#ifdef DATA_BIG_ENDIAN
  U16 fEPSlide             : 1;
  U16 fCanBus2Faulty       : 1;
  U16 fCanBus1Faulty       : 1;
  U16 fLocCanMajorEvt      : 1;
  U16 fBrkNotReleased      : 1;
  U16 fBSRVeryLow          : 1;
  U16                      : 2;

  U16 fParkBrkReleased     : 1;
  U16 fGatewayPrimary      : 1;
  U16 fRemoteRelease       : 1;
  U16 fEDCutoutM           : 1;
  U16 fEDCutoutMp          : 1;
  U16 fBrkNotRelCmd        : 1;
  U16 fBrkReleasedClosed   : 1;
  U16 fEmergencyBrk        : 1;
#else
  U16 fEmergencyBrk        : 1;
  U16 fBrkReleasedClosed   : 1;
  U16 fBrkNotRelCmd        : 1;
  U16 fEDCutoutMp          : 1;
  U16 fEDCutoutM           : 1;
  U16 fRemoteRelease       : 1;
  U16 fGatewayPrimary      : 1;
  U16 fParkBrkReleased     : 1;

  U16                      : 2;
  U16 fBSRVeryLow          : 1;
  U16 fBrkNotReleased      : 1;
  U16 fLocCanMajorEvt      : 1;
  U16 fCanBus1Faulty       : 1;
  U16 fCanBus2Faulty       : 1;
  U16 fEPSlide             : 1;
#endif
} T_EP_STAT_BITS;
typedef union
{
  U16            all;
  T_EP_STAT_BITS bit;
} T_EP_STAT;

typedef struct
{
  U16 LifeSign;
  U16 AxleSpeedA11_A;
  U16 AxleSpeedA12_A;
  U16 AxleSpeedA21_A;
  U16 AxleSpeedA22_A;
  U16 AxleSpeedA11_B;
  U16 AxleSpeedA12_B;
  U16 AxleSpeedA21_B;
  U16 AxleSpeedA22_B;
  U16 AxleSpeedA11_C;
  U16 AxleSpeedA12_C;
  U16 AxleSpeedA21_C;
  U16 AxleSpeedA22_C;

  T_SPEED_VALIDITY_HALF Validity;
  T_EP_AVAILABLE_HALF   EPAvailable;
  T_EP_STAT             EPStat;
} T_BCU_TO_TCU_DS1;

//*************************************************************************
// Data Interface TCU -> VCU
//*************************************************************************
//port 0xiA0  ��i=2,3,4,5�� T=16msec, Size=32Byte
typedef struct
{
#ifdef DATA_BIG_ENDIAN
  U16 LifeSign;

  U16 fHvySlip       : 1;   //Over 1 Second
  U16 fSlipSlide     : 1;
  U16 fEBReq         : 1;
  U16 fOverSpeed     : 1;
  U16                : 1;
  U16 fEDBApplied    : 1;
  U16                : 2;
  
  U16                : 7;
  U16 fHvySlide      : 1;   //Over 1 Second

  U16 fChrContOn     : 1;
  U16 fLineContOn    : 1;
  U16                : 4;
  U16 fHscbBlock     : 1;
  U16 fHscbOn        : 1;
  
  U16 nHexID         : 8;

  U16 fSelfTestDone  : 1;
  U16 fSelfTestFault : 1;
  U16 fMinorFault    : 1;
  U16 fMajorFault    : 1;
  U16 fCriticalFault : 1;
  U16 fVVVFOut       : 1;
  U16 fPantoRaised   : 1;
  U16 fPantoDown     : 1;

  U16 fTracSafeCut   : 1;
  U16 fNoHV          : 1;
  U16 fWDSetOk       : 1;
  U16 fFanVVVFSpd2   : 1;
  U16 fFanVVVFSpd1   : 1;
  U16 fFanBrResSpd2  : 1;
  U16 fFanBrResSpd1  : 1;
  U16 fSelfTestAct   : 1;

  U16 BrakeDistance;    //0.01m/bit
  U16 RefSpeed;         //0.01kph/bit
  U16 RefSpeed_Tc1;
  U16 RefSpeed_Tc2;
  U16 RefSpeedAlex1;
  U16 RefSpeedAlex2;
  U16 RefSpeedAlex3;
  U16 RefSpeedAlex4;

  U16 nParaCrc;
  U16 TracEffAch;       //range:-500~500KN, 30.5N/bit

  U16                : 5;
  U16 fEDM           : 1;
  U16 fATP           : 1;
  U16 fATO           : 1;
  
  U16                : 2;
  U16 fSelfTest      : 1;
  U16 fVVVFOutMode   : 1;
  U16                : 1;
  U16 fWM            : 1;
  U16 fRscM          : 1;
  U16                : 1;

  U16 fDirReverse    : 1;
  U16 fDirForward    : 1;
  U16 fBrkEnable     : 1;
  U16 fPowEnable     : 1;
  U16 fContInhibit   : 1;
  U16 fEDBInhibit    : 1;
  U16 fPulseInhibit  : 1;
  U16 fDriveInhibit  : 1;
  
  U16                : 1;
  U16 fEmergencyBrk  : 1;
  U16 fEBReleased    : 1;
  U16 fEDMBrake      : 1;
  U16 fEDMTraction   : 1;
  U16 fEDCUZeroSpeed : 1;
  U16 fPCEZeroSpeed  : 1;
  U16 fCoast         : 1;
#else
  U16 LifeSign;

  U16 fHvySlide      : 1;   //Over 1 Second
  U16                : 7;
  U16                : 2;
  U16 fEDBApplied    : 1;
  U16                : 1;
  U16 fOverSpeed     : 1;
  U16 fEBReq         : 1;
  U16 fSlipSlide     : 1;
  U16 fHvySlip       : 1;   //Over 1 Second

  U16                : 8;
  U16 fHscbOn        : 1;
  U16 fHscbBlock     : 1;
  U16                : 4;
  U16 fLineContOn    : 1;
  U16 fChrContOn     : 1;

  U16 fSelfTestAct   : 1;
  U16 fFanBrResSpd1  : 1;
  U16 fFanBrResSpd2  : 1;
  U16 fFanVVVFSpd1   : 1;
  U16 fFanVVVFSpd2   : 1;
  U16 fWDSetOk       : 1;
  U16 fNoHV          : 1;
  U16 fTracSafeCut   : 1;
  U16 fPantoDown     : 1;
  U16 fPantoRaised   : 1;
  U16 fVVVFOut       : 1;
  U16 fCriticalFault : 1;
  U16 fMajorFault    : 1;
  U16 fMinorFault    : 1;
  U16 fSelfTestFault : 1;
  U16 fSelfTestDone  : 1;

  U16 BrakeDistance;    //0.01m/bit
  U16 RefSpeed;         //0.01kph/bit
  U16 RefSpeed_Tc1;
  U16 RefSpeed_Tc2;
  U16 RefSpeedAlex1;
  U16 RefSpeedAlex2;
  U16 RefSpeedAlex3;
  U16 RefSpeedAlex4;

  U16 nSpare;

  U16 TracEffAch;       //range:-500~500KN, 30.5N/bit

  U16                : 1;
  U16 fRscM          : 1;
  U16 fWM            : 1;
  U16                : 1;
  U16 fVVVFOutMode   : 1;
  U16 fSelfTest      : 1;
  U16                : 2;
  U16 fATO           : 1;
  U16 fATP           : 1;
  U16 fEDM           : 1;
  U16                : 5;

  U16 fCoast         : 1;
  U16 fPCEZeroSpeed  : 1;
  U16 fEDCUZeroSpeed : 1;
  U16 fEDMTraction   : 1;
  U16 fEDMBrake      : 1;
  U16 fEBReleased    : 1;
  U16 fEmergencyBrk  : 1;
  U16                : 1;
  U16 fDriveInhibit  : 1;
  U16 fPulseInhibit  : 1;
  U16 fEDBInhibit    : 1;
  U16 fContInhibit   : 1;
  U16 fPowEnable     : 1;
  U16 fBrkEnable     : 1;
  U16 fDirForward    : 1;
  U16 fDirReverse    : 1;
#endif
} ST_TCU_TO_VCU_DS1;
typedef union
{
  U16               all[PD_SIZE_32B / 2U];
  ST_TCU_TO_VCU_DS1 bits;
} T_TCU_TO_VCU_DS1;

//port 0xiA1  ��i=2,3,4,5��T=256msec, Size=32Byte
typedef struct
{
#ifdef DATA_BIG_ENDIAN
  U16 fIoutHw            : 1;
  U16 fFPGA              : 1;
  U16 fHWComparA         : 1;
  U16 fHWComparB         : 1;
  U16 fDriveErr          : 1;
  U16 fInterComFail      : 1;
  U16 fItrHw             : 1;
  U16 fItrDiffHw         : 1;
  
  U16 fSupplyVoltErr     : 1;
  U16 fDrv4              : 1;
  U16 fDrv3              : 1;
  U16 fDrv2              : 1;
  U16 fDrv1              : 1;
  U16 fUdcHw             : 1;
  U16 fBR2OvCurHw        : 1;
  U16 fBR1OvCurHw        : 1;

  U16 fDirFail           : 1;
  U16 fContFail          : 1;
  U16 fChrgFail          : 1;
  U16 fItrSw             : 1;
  U16 fItrDiffSw         : 1;
  U16 fVcuCom            : 1;
  U16                    : 1;
  U16 fIOComFail         : 1;
  
  U16                    : 1;
  U16 fChrgROverT        : 1;
  U16 fPUOverT           : 1;
  U16 fMotorOverT        : 1;
  U16 fBrResOverT        : 1;
  U16 fBoxOverT          : 1;
  U16 fSomeAxleBlk       : 1;
  U16 fAllSensFlt        : 1;

  U16 fUdcSw             : 1;
  U16 fIoutSw            : 1;
  U16 fMotorTWarn        : 1;
  U16 fOppositeDir       : 1;
  U16 fSpdSenor4Flt      : 1;
  U16 fSpdSenor3Flt      : 1;
  U16 fSpdSenor2Flt      : 1;
  U16 fSpdSenor1Flt      : 1;
  
  U16                    : 5;
  U16 fSysErr            : 1;
  U16 fBROvCurSw         : 1;
  U16 fMachSpdMax        : 1;

  U16 fDisChrgFlt        : 1;
  U16 fWhDiamWarn        : 1;
  U16 fBrkDriveMis       : 1;
  U16 fBRCurrDiff        : 1;
  U16 fBrResTInval       : 1;
  U16                    : 1;
  U16 fStackTInval       : 1;
  U16 fMotTInval         : 1;
  
  U16                    : 2;
  U16 fAxle4blocked      : 1;
  U16 fAxle3blocked      : 1;
  U16 fAxle2blocked      : 1;
  U16 fAxle1blocked      : 1;
  U16 fHSCBOffFlt        : 1;
  U16 fCircBrkOff        : 1;

  U16                    : 8;
  
  U16                    : 1;
  U16 fCoolFail          : 1;
  U16 fInvalModeChange   : 1;
  U16 fEPNotReleased     : 1;
  U16 fBrkRelMis2        : 1;
  U16 fBrkRelMis1        : 1;
  U16                    : 2;
#else
  U16 fBR1OvCurHw        : 1;
  U16 fBR2OvCurHw        : 1;
  U16 fUdcHw             : 1;
  U16 fDrv1              : 1;
  U16 fDrv2              : 1;
  U16 fDrv3              : 1;
  U16 fDrv4              : 1;
  U16 fSupplyVoltErr     : 1;
  
  U16 fItrDiffHw         : 1;
  U16 fItrHw             : 1;
  U16 fInterComFail      : 1;
  U16 fDriveErr          : 1;
  U16 fHWComparB         : 1;
  U16 fHWComparA         : 1;
  U16 fFPGA              : 1;
  U16 fIoutHw            : 1;

  U16 fAllSensFlt        : 1;
  U16 fSomeAxleBlk       : 1;
  U16 fBoxOverT          : 1;
  U16 fBrResOverT        : 1;
  U16 fMotorOverT        : 1;
  U16 fPUOverT           : 1;
  U16 fChrgROverT        : 1;
  U16                    : 1;
  U16 fIOComFail         : 1;
  U16                    : 1;
  U16 fVcuCom            : 1;
  U16 fItrDiffSw         : 1;
  U16 fItrSw             : 1;
  U16 fDClinkCharFail    : 1;
  U16 fContFail          : 1;
  U16 fDirFail           : 1;

  U16 fMachSpdMax        : 1;
  U16 fBROvCurSw         : 1;
  U16 fSysErr            : 1;
  U16                    : 5;
  U16 fSpdSenor1Flt      : 1;
  U16 fSpdSenor2Flt      : 1;
  U16 fSpdSenor3Flt      : 1;
  U16 fSpdSenor4Flt      : 1;
  U16 fOppositeDir       : 1;
  U16 fMotorTWarn        : 1;
  U16 fIoutSw            : 1;
  U16 fUdcSw             : 1;

  U16 fCircBrkOff        : 1;
  U16 fHSCBOffFlt        : 1;
  U16 fAxle1blocked      : 1;
  U16 fAxle2blocked      : 1;
  U16 fAxle3blocked      : 1;
  U16 fAxle4blocked      : 1;
  U16                    : 2;
  U16 fMotTInval         : 1;
  U16 fStackTInval       : 1;
  U16                    : 1;
  U16 fBrResTInval       : 1;
  U16 fBRCurrDiff        : 1;
  U16 fBrkPowerMis       : 1;
  U16 fWhDiamWarn        : 1;
  U16 fDisChargeFail     : 1;

  U16                    : 2;
  U16 fBrkRelMis1        : 1;
  U16 fBrkRelMis2        : 1;
  U16 fEPNotReleased     : 1;
  U16 fInvalModeChange   : 1;
  U16 fCoolFail          : 1;
  U16                    : 1;
  U16                    : 8;
#endif
  U16 LineVolt;
  U16 DcLinkVolt;
  U16 LineCurr;
  U16 MotorCurr;
  U16 Res[7];
} ST_TCU_TO_VCU_DS2;
typedef union
{
  U16               all[PD_SIZE_32B / 2U];
  ST_TCU_TO_VCU_DS2 bits;
} T_TCU_TO_VCU_DS2;

//port 0xiA2 ��i=2,3,4,5��T=1024msec, Size=32Byte
typedef struct
{
  U16 TotalDistance_Hi;
  U16 TotalDistance_Lo;
  U16 TotalTime_Hi;
  U16 TotalTime_Lo;
  U16 ConsumedEnergy_Hi;
  U16 ConsumedEnergy_Lo;
  U16 RegenEnergy_Hi;
  U16 RegenEnergy_Lo;
  U16 SwVersion_Hi;
  U16 SwVersion_Lo;
  U16 DistanceABR;
  U16 TimeABR;
  U16 Reserve1;

#ifdef DATA_BIG_ENDIAN
  U16            : 8;
  U16            : 7;
  U16 fCntDist   : 1;
#else
  U16 fCntDist : 1;
  U16          : 7;
  U16          : 8;
#endif
  U16 Reserve2;
  U16 Reserve3;
} ST_TCU_TO_VCU_DS3;
typedef union
{
  U16               all[PD_SIZE_32B / 2U];
  ST_TCU_TO_VCU_DS3 bits;
} T_TCU_TO_VCU_DS3;

//*************************************************************************
// Data Interface TCU -> BCU
//*************************************************************************
//port 0xiAF ��i=2,3,4,5��T=64msec, Size=8Byte
typedef struct
{
  U16 LifeSign;
#ifdef DATA_BIG_ENDIAN
  U16                 : 4;
  U16 fHoldBrkRelCmd  : 1;
  U16 fEDBFadeOut     : 1;
  U16 fEDBOk          : 1;
  U16 fSlideAct       : 1;
  
  U16                 : 8;
#else
  U16                 : 8;
  U16 fSlideAct       : 1;
  U16 fEDBOk          : 1;
  U16 fEDBFadeOut     : 1;
  U16 fHoldBrkRelCmd  : 1;
  U16                 : 4;
#endif
  U16 EdbPoss;
  U16 EdbAch;
#ifdef MVB_COM_SIL2
  U16 port_addr;
  U16 device_id;
  U16 RCR32_L_val;
  U16 RCR32_H_val;
#endif
} ST_TCU_TO_BCU_DS1;
typedef union
{
#ifndef MVB_COM_SIL2
  U16				all[PD_SIZE_08B / 2U];
#else
  U16				all[PD_SIZE_16B / 2U];
#endif
  ST_TCU_TO_BCU_DS1 bits;
} T_TCU_TO_BCU_DS1;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

#endif  //__MVB_STRUCT_H__
