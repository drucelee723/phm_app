/**
 * @file event_info.h
 * @brief eve Header File.
 * @version 0.1.0
 * @author Sang-sik Kim
 */
#ifndef __EVENT_INFO_H__
#define __EVENT_INFO_H__

#include "ec1_lib_types_vrs00715.h"
#include "fat_app.h"
#include "dis32_archive.h"
#include "event_var_str.h"

#define EVE_EMPTY  0x0000
#define EVE_NEW    0x0001
#define EVE_SEND   0x0002

#define DIS_VAR_MAX 100u
#if ((DIS_VAR_MAX < Q_DIS_N_VAR)|| (DIS_VAR_MAX < Q_DIS_N_PM))
  #error SPACE DEFINATION FOR OFFLINE DIAGNOSTIC EVENTS ERROR 
#endif

#pragma pack (2)
typedef struct 
{
	char IdentAPP[20];
	char NameAPP[20];
	char SW_IDENT_STRING[20];
	char SW_ALLAPP_STRING[20];
	char SW_DEVICE[20];
	char SW_UNIT[20];
	char SW_VER[8];
	char SW_VER_GLOBAL[4];
	char SW_VER_DATE[12];
	char SW_VER_LOCAL[4];
	char SW_VER_LOCAL_DATE[12];
	char SW_VER_BUILD[8];
	char SW_IDENT_HELP[100];
	char SW_DATE_POZ[100];
	char SW_DATE[12];
	char SW_PERSON[28];
	U32  SW2_DATE_TIME;
	U16  SW2_VER_DIS;
	U16  SW2_VER_DEF;
	U8   Flag1;
	U8   Flag2[2];
	U8   Flag3[4];
}ST_INFO;


typedef struct 
{
  ST_INFO       stInfo;
  
  U32           nSamplePeriod;  
	U16           nVarlistNumMax;
	U16           nVarlistNumAct;
  ST_VARSTR     stVarlist[DIS_VAR_MAX];
  
	U16           nSampleVarNumMax;
	U16           nSampleVarNumAct;
  ST_VARSTR     stSample [DIS_VAR_MAX];

  U16           nSpare;

  U16           nCRC;
}EVE_HEAD;
#pragma pack ( )


typedef struct
{
  U16 nErr1[4];                        /**< Error status words */
  U16 nWar1[3];                        /**< Warning status words */
  U16 nInf1[1];                        /**< Information status word */
  U16 nErr2[2];                        /**< Error status words */
  U16 nWar2[1];                        /**< Warning status word */
  U16 nInf2[1];                        /**< Information status word */
  U16 nWar3[2];                        /**< Warning status words */
}T_ERR_FLAG;

#pragma pack (2)
typedef struct
{
  U16                    stat;
  T_DIS_EVENTS_ARCHIVE  *pEve;
  T_ERR_FLAG             ErrFlag;
  U16                    nHeadCrc;
  U16                    nMapVarCrc;
  U16                    all[(SD_SECTOR_SZ-sizeof(U16)*3u-sizeof(void*)-sizeof(T_ERR_FLAG))/2u];
}EVE_INFO;
#pragma pack ( )

extern EVE_HEAD stEveHead;
extern T_ERR_FLAG  bErrFlag[Q_DIS_N_EVENTS];         // error flag
//extern EVE_INFO               *pEveInfo;
//extern T_DIS_EVENTS_ARCHIVE   *pDISArchEvent;

void event_head_init(void);
void event_info_init(void);
void event_prev_errflag_save(U16);

#endif	/*__EVENT_INFO_H__ */

