/*
 * monProcess.h
 *
 *  Created on: Jun 14, 2022
 *      Author: 10004265
 */
#ifndef KWT_DISMON_H_
#define KWT_DISMON_H_
#include "comm_def.h"
#include "ec1_lib_types_vrs00715.h"

#define CC_ODPOVED  			  0x40
#define CC_OK    				  CC_ODPOVED
#define CC_FLAGA   				  0xF0
#define CC_IDENT   				  0xFC
#define CC_READ   				  0xF1
#define CC_WRITE  				  0xF2
#define FA_EXT_CONFIG             0x80
#define FA_269_FLAG               0x10
#define FA2_IDENT_MESSAGE         0x80
#define FA2_RECORD_NODES          0x40
#define FA2_IDENT_MESSAGE         0x80
#define FA2_FLAG_A3               0x20
#define FA2_IDENT_EX              8
#define DELKA_COMM_BUFF           0x100    // Delka komunikacniho bufferu v bytech

#define CC_LEN_IDENT              20
#define CC_LEN_IDENT_EX           64
#define CC_ERR                    0x80
#define DELKA_COMM_BUFF 	      0x100
#define N_SW_IDENT_STRING         (20+2)
#define N_SW2_APP                 (10+2)

#define N_SW_ALLAPP_STRING (20 + 2)
#define N_SW_UNIT (12 + 2)
#define N_SW_DEVICE (12 + 2)
#define N_SW_IDENT (8 + 2)
#define N_SW_IDENT2 (8 + 2)
#define N_SW_IDENT_HELP (100 + 2)
#define N_SW_DATE_POZ (100 + 2)
#define N_SW_VER (8 + 2)
#define N_SW_VER_LOCAL (4 + 2)
#define N_SW_VER_GLOBAL_DATE (10 + 2)
#define N_SW_VER_LOCAL_DATE (10 + 2)
#define N_SW_DATE (10 + 2)
#define N_SW_PERSON (26 + 2)
#define N_SW_VER_GLOBAL (4 + 2)
#define N_SW_VER_BUILD (6 + 2)
//#define N_SW2_APP (10 + 2)
#define N_SW2_LOCAL_APP (10 + 2)

typedef struct {
    CHAR_X swIdentString[N_SW_IDENT_STRING];            //HVAC_OS
    CHAR_X swAllAppString[N_SW_ALLAPP_STRING];          //SuZhou
    CHAR_X swUnit[N_SW_UNIT];                           //MASTER
    CHAR_X swDevice[N_SW_DEVICE];                       //000.000

    UINT16_X swApp;                            
    UINT16_X swLocalApp;                       
    UINT16_X swVerDef;                         
                                              
    CHAR_X swIdent[N_SW_IDENT];                         //CA002177            
    CHAR_X swIdent2[N_SW_IDENT2];                       //VRS01093
    CHAR_X swIdentHelp[N_SW_IDENT_HELP];                //TCM Drive Management (master)
    CHAR_X swDatePoz[N_SW_DATE_POZ];                    //Metro ShenZhen Line 16
                                               
    CHAR_X swVer[N_SW_VER];                             //1.5.0-b
    CHAR_X swVerLocal[N_SW_VER_LOCAL];                  //
    CHAR_X swVerDate[N_SW_VER_GLOBAL_DATE];             //30.05.2019
    CHAR_X swVerLocalDate[N_SW_VER_LOCAL_DATE];         //28.04.2021
                                               
    CHAR_X swDate[N_SW_DATE];                           //17.11.2022
    CHAR_X swPerson[N_SW_PERSON];                       //David.Ma
                                                
    CHAR_X swVerGlobal[N_SW_VER_GLOBAL];                //0
    CHAR_X swVerBuild[N_SW_VER_BUILD];                  //007105
                                                
    CHAR_X sw2App[N_SW2_APP];                           //HVAC_OS
    CHAR_X sw2LocalApp[N_SW2_LOCAL_APP];                
    UINT_X sw2DateTime;                                 //0x555094DA                
} TDismonInfo;

typedef struct 
{
  U16 nErrF[6];                        /**< Error status words */
  U16 nWarF[6];                        /**< Warning status words */
  U16 nInfF[2];                        /**< Information status word */
} ST_EVENTS;

typedef struct
{
	char name[40];                        /**< Name of sampled variable */
    U32 nAddress;                         /**< Address of sampled variable */
    U16 nType;                            /**< Type of variable. */
} T_VAR_CFG_NAME;

typedef struct
{                      /**< Name of sampled variable */
    U32 nAddress;                         /**< Address of sampled variable */
    U16 nType;                            /**< Type of variable. */
} T_VAR_CFG;

VOID_X KWT_DIS_dismonProcess_Init(const TDismonInfo info);
VOID_X KWT_DIS_dismonProcess_DeInit(VOID_X);

INT_X KWT_App_Sample_Thread();
void EventUpdate(ST_EVENTS *pEve);

/**
 * @brief Diagnostic recorder for off-line sample
 * @param vars T_VAR_CFG struct pointer
 * @param size  Number of variables list in a diagnostic record (Q_DIS_N_VAR = 68)
 * @return INT_X 
 */
INT_X Set_Event_Sample_Var_Def(T_VAR_CFG_NAME *vars, INT_X size);

/**
 * @brief Chart recorder for on-line sample
 * @param vars  T_DIS_VAR_INIT struct pointer
 * @param size  Maximal number of monitored variables (Q_DIS_N_CHR = 67)
 * @return INT_X 
 */
INT_X Set_Online_Sample_Var_Def(T_VAR_CFG *vars, INT_X size);

/**
 * @brief BBox recorder for BBox sample
 * @param vars T_VAR_CFG struct pointer
 * @param size Maximal Number of variables in a bbox sample(Q_BBOX_N_VAR = 70)
 * @return INT_X 
 */
INT_X Set_BBox_Sample_Var_Def(T_VAR_CFG_NAME *vars, INT_X size);

/**
 * @brief Set BBox sample period
 * @param period default 100ms, min 20ms(n * 4)
 * @return INT_X 
 */
INT_X Set_BBox_Sample_Period(INT_X period);

#endif

