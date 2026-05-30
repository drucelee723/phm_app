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

#ifndef __EVENT_VAR_STR_H__
#define __EVENT_VAR_STR_H__


#include "ec1_lib_types_vrs00715.h"
#include "bbox_var_str.h"
/*
typedef struct 
{
	char name[40];
	U16  var_type;
} ST_VARSTR;
*/
extern ST_VARSTR aSampleVarString[Q_DIS_N_PM];
extern ST_VARSTR aVarlistVarString[Q_DIS_N_VAR];


#endif
