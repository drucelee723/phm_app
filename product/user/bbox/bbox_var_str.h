/**
 * @file
 * @brief               Header file with definitions for DIS32 library.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_def.h
 * @par "Charset:"      UTF-8
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __BBOX_VAR_STR_H__
#define __BBOX_VAR_STR_H__


#include "ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "bbox_def.h"

#pragma pack (2)
typedef struct 
{
	char name[40];
	U16  var_type;
} ST_VARSTR; 

typedef struct
{
  ST_VARSTR tBBOXVarStr[Q_BBOX_N_VAR];
  U16       nCRC;
} T_BBOX_VAR_STR_CRC;

#pragma pack ( )

extern ST_VARSTR aBboxVarStrConst[Q_BBOX_N_VAR];  //default variable config
extern ST_VARSTR aBboxVarString[Q_BBOX_N_VAR];    //current variable config


#endif
