/*
 * @Author: ljx
 * @Date: 2025-11-06 09:34:18
 * @LastEditors: ljx
 * @LastEditTime: 2025-11-06 09:38:20
 * @FilePath: \shenzhen_l16d2_phm_app\product\modules\kwt_dismon\include\diag_df.h
 * @Description: 
 * 
 * Copyright (c) 2025 by 10033607 , All Rights Reserved. 
 */
/**
 *@file
 *@brief                SW identification
 *@par "Archive:"     
 *@par "Standard:"
 *@par "File:"          kwt_dismon/include/diag_df.h
 *@par "Charset:"       UTF-8
 *@par "Copyright:"     JiangSu Kwt
 *@author               jian
 *@desc                 SW identification
 *@updated              21.11.2022
 */

//--------------------------------------------------------------------------------------------------
// EC1 H1 Anti-multiple include protection
//--------------------------------------------------------------------------------------------------

#ifndef DIAG_DF_H
#define DIAG_DF_H

//--------------------------------------------------------------------------------------------------
// EC1 H1.1 System header includes
//--------------------------------------------------------------------------------------------------

#include <stddef.h>

#define DF_SW_CA_NUMBER           2108

#define DF_SW_DATE                "07.01.2026"
#define DF_SW2_DATE_TIME          0x5C066F02
#define DF_SW_PERSON              "JingWei"

#define DF_SW_VER_BUILD           "000927"
//Application info:
#define DF_SW_VER_GLOBAL          "0"
#define DF_SW_VER_GLOBAL_DATE     "25.02.2024"
//Application identification info:
#define DF_SW_IDENT_STRING        "SZ16_PHM_APP"         /* shown in DisMon status bar - Login:base */
#define DF_SW2_APP                "SZ16_PHM_APP"
#define DF_SW_APP                 SW_APP_##DF_SW2_APP /* to add this symbol as an argument of the linker oprion --keep */
#define DF_SW_VER_DEF             SW_VER_DEF_100 /* to add this symbol as an argument of the linker oprion --keep */
#define DF_SW2_VER_DEF            100
#define DF_SW_IDENT               "CA002177"
#define DF_SW_IDENT2              "VRS01093"
#define DF_SW_IDENT_HELP          "JINGWEI APP"
#define DF_SW_DEVICE              "000.000"
#define DF_SW_UNIT                "MAS (-)"                //  [lcfg_ram]

//Translated application info:
//**********************************************
// version info in text and binary form
// text form hava max length N_SW_VER (9 chars + \0)
#define DF_SW_VER1            	  "1"
#define DF_SW_VER2            	  "0"
#define DF_SW_VER3            	  "2"

#define DF_SW_VER4            	  "a"
#define DF_SW_VER                 DF_SW_VER1"."DF_SW_VER2"."DF_SW_VER3"-"DF_SW_VER4  //for new moirs-"wind"
#define DF_SW_VER_TXT             DF_SW_VER

#define DF_SW_VER_LOCAL_DATE      "25.02.2024"
#define DF_SW_DATE_POZ            "JingWei"
#define DF_SW_VER_LOCAL           "1"
#define DF_SW2_LOCAL_APP          ""
#define DF_SW_ALLAPP_STRING       "SuZhou"

//System configuration:
//********************************
#define DF_CFG_STRUCT_OPTIONS     0x11           // Options
// bit0: using extended id (50B - display CC_IDENT)
// bit4: DisMon expect all in UTF-8

#define DF_M96_IDENT              44222      /* M96 map is present, M96 start address is 32bit long *//* Don't change*/
#define DF_M96_ADRESS             0xCFFFFFFF   /* start address of M96 - currently NOT overridden by the linker file symbol *//* Don't change*/

//Ostatni:
#define DEF_SW_DIS_VER            501

#endif // DIAG_DF_H

