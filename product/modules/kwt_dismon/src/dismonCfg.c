//#include "dismonCfg.h"
#include "diag_df.h"
#include <string.h>
#include "kwt_dismon.h"
#include "dismonCfg.h"

#ifndef DF_FA4
#define DF_FA4 5
#endif

#ifndef DF_FA5
#define DF_FA5 0
#endif

#ifndef DF_FA6
#define DF_FA6 0
#endif

#ifndef DF_DISMON_VERSION_REQ
#define DF_DISMON_VERSION_REQ 0
#endif

#ifndef DF_DISMON_VERSION_WARNING
#define DF_DISMON_VERSION_WARNING 0
#endif

UINT16_X DF_SW_APP = 0;
UINT16_X DF_SW_LOCAL_APP = 0;
UINT16_X DF_SW_VER_DEF = 0;
UINT16_X SW_CFG_STRUCT_OPTIONS = DF_CFG_STRUCT_OPTIONS;

char SW_IDENT[N_SW_IDENT] = DF_SW_IDENT;
char SW_IDENT2[N_SW_IDENT2] = DF_SW_IDENT2;
char SW_IDENT_HELP[N_SW_IDENT_HELP] = DF_SW_IDENT_HELP;
char SW_DATE_POZ[N_SW_DATE_POZ] = DF_SW_DATE_POZ;

char SW_VER[N_SW_VER] = DF_SW_VER_TXT;
char SW_VER_LOCAL[N_SW_VER_LOCAL] = DF_SW_VER_LOCAL;
char SW_VER_DATE[N_SW_VER_GLOBAL_DATE] = DF_SW_VER_GLOBAL_DATE;
char SW_VER_LOCAL_DATE[N_SW_VER_LOCAL_DATE] = DF_SW_VER_LOCAL_DATE;

char SW_DATE[N_SW_DATE] = DF_SW_DATE;
char SW_PERSON[N_SW_PERSON] = DF_SW_PERSON;

char SW_VER_GLOBAL[N_SW_VER_GLOBAL] = DF_SW_VER_GLOBAL;
char SW_VER_BUILD[N_SW_VER_BUILD] = DF_SW_VER_BUILD;

char SW2_APP[N_SW2_APP] = DF_SW2_APP;
char SW2_LOCAL_APP[N_SW2_LOCAL_APP] = DF_SW2_LOCAL_APP;
UINT_X SW2_DATE_TIME = DF_SW2_DATE_TIME;
UINT16_X SW2_VER_DEF = DF_SW2_VER_DEF;
UINT16_X SW2_VER_DIS = DEF_SW_DIS_VER;
UINT16_X SW_VER_WORD = 100;

lcfg_ram_struct lcfg_ram = 
{
    DF_SW_IDENT_STRING,
    DF_SW_ALLAPP_STRING,
    DF_SW_UNIT,
    DF_SW_DEVICE
};

lcfg_struct lcfg =
    {
        DF_M96_ADRESS,         // M96Address
        DF_CFG_STRUCT_OPTIONS, // cfgStructOptions
        DF_SW_IDENT_STRING,    // SwIdentString
        DF_SW_ALLAPP_STRING,   // SwAllAppString
        DF_SW_UNIT,            // SwUnit
        DF_SW_DEVICE,          // SwDevice
                               //Dulezite identifikace aplikace:
        0,                     // SwApp
        0,                     // SwLocalApp
        0,                     // SwVerDef
                               //Identifikace softwaru aplikace:
        DF_SW_IDENT,           // SwIdent
        DF_SW_IDENT2,          // SwIdent2
        DF_SW_IDENT_HELP,      // SwIdentHelp
        DF_SW_DATE_POZ,        // SwDatePoz
                               //Verze softwaru aplikace 1:
        DF_SW_VER_TXT,         // SwVer
        DF_SW_VER_LOCAL,       // SwVerLocal
        DF_SW_VER_GLOBAL_DATE, // SwVerDate
        DF_SW_VER_LOCAL_DATE,  // SwVerLocalDate
                               //Informace o poslednich zmenach nebo nahravani software:
        DF_SW_DATE,            // SwDate
        DF_SW_PERSON,          // SwPerson
                               //Verze softwaru aplikace 2:
        DF_SW_VER_GLOBAL,      // SwVerGlobal
        DF_SW_VER_BUILD,       // SwVerBuild
                               //Dulezite identifikace aplikace 2:
        DF_SW2_APP,            // Sw2App
        DF_SW2_LOCAL_APP,      // Sw2LocalApp
        DF_SW2_DATE_TIME,      // Sw2DateTime

        DF_SW2_VER_DEF,        // Sw2VerDef
        DEF_SW_DIS_VER,        // Sw2VerDis

        FA3_CPU_ARM | FA3_ADDRESS_32B  | FA3_MAP_ADDRESS,
        DF_FA4,        // flagA4
        DF_FA5,        // flagA5
        DF_FA6,        // flagA6
        
        DF_M96_ADRESS, // mapAddress
        DF_DISMON_VERSION_REQ,
        DF_DISMON_VERSION_WARNING
};

// T_DATE_TIME RealTimeAct_T = 
//     {
//        10,50,16,28,11,10,2022
//     };
T_DATE_TIME RealTimeAct_T;
#define STRCPY(dst, src, len)   strncpy(dst, src, len)  /*if(src[0] != '\0')  {   strncpy(dst, src, len); }  */                             

VOID_X lcfgInfoInit(const TDismonInfo info)
{
    STRCPY(lcfg.swIdentString,info.swIdentString,N_SW_IDENT_STRING);
    STRCPY(lcfg.swAllAppString,info.swAllAppString,N_SW_ALLAPP_STRING);
    STRCPY(lcfg.swUnit,info.swUnit,N_SW_UNIT);
    STRCPY(lcfg.swDevice,info.swDevice,N_SW_DEVICE);

    lcfg.swApp = info.swApp;
    lcfg.swLocalApp = info.swLocalApp;
    lcfg.swVerDef = info.swVerDef;

    DF_SW_APP = info.swApp;
    DF_SW_LOCAL_APP = info.swLocalApp;
    DF_SW_VER_DEF = info.swVerDef;

    STRCPY(lcfg.swIdent,info.swIdent,N_SW_IDENT);
    STRCPY(lcfg.swIdent2,info.swIdent2,N_SW_IDENT2);
    STRCPY(lcfg.swIdentHelp,info.swIdentHelp,N_SW_IDENT_HELP);
    STRCPY(lcfg.swDatePoz,info.swDatePoz,N_SW_DATE_POZ);

    STRCPY(SW_IDENT,info.swIdent,N_SW_IDENT);
    STRCPY(SW_IDENT2,info.swIdent2,N_SW_IDENT2);
    STRCPY(SW_IDENT_HELP,info.swIdentHelp,N_SW_IDENT_HELP);
    STRCPY(SW_DATE_POZ,info.swDatePoz,N_SW_DATE_POZ);

    STRCPY(lcfg.swVer,info.swVer,N_SW_VER);
    STRCPY(lcfg.swVerLocal,info.swVerLocal,N_SW_VER_LOCAL);
    STRCPY(lcfg.swVerDate,info.swVerDate,N_SW_VER_GLOBAL_DATE);
    STRCPY(lcfg.swVerLocalDate,info.swVerLocalDate,N_SW_VER_LOCAL_DATE);

    STRCPY(SW_VER,info.swVer,N_SW_VER);
    STRCPY(SW_VER_LOCAL,info.swVerLocal,N_SW_VER_LOCAL);
    STRCPY(SW_VER_DATE,info.swVerDate,N_SW_VER_GLOBAL_DATE);
    STRCPY(SW_VER_LOCAL_DATE,info.swVerLocalDate,N_SW_VER_LOCAL_DATE);
    
    STRCPY(lcfg.swDate,info.swDate,N_SW_DATE);
    STRCPY(lcfg.swPerson,info.swPerson,N_SW_PERSON);

    STRCPY(SW_DATE,info.swDate,N_SW_DATE);
    STRCPY(SW_PERSON,info.swPerson,N_SW_PERSON);

    STRCPY(lcfg.swVerGlobal,info.swVerGlobal,N_SW_VER_GLOBAL);
    STRCPY(lcfg.swVerBuild,info.swVerBuild,N_SW_VER_BUILD);

    STRCPY(SW_VER_GLOBAL,info.swVerGlobal,N_SW_VER_GLOBAL);
    STRCPY(SW_VER_BUILD,info.swVerBuild,N_SW_VER_BUILD);

    STRCPY(lcfg.sw2App,info.sw2App,N_SW2_APP);
    STRCPY(lcfg.sw2LocalApp,info.sw2LocalApp,N_SW2_LOCAL_APP);

    STRCPY(SW2_APP,info.sw2App,N_SW2_APP);
    STRCPY(SW2_LOCAL_APP,info.sw2LocalApp,N_SW2_LOCAL_APP);

    lcfg.sw2DateTime = info.sw2DateTime;
    SW2_DATE_TIME = info.sw2DateTime;

    STRCPY(lcfg_ram.SW_IDENT_STRING,info.swIdentString,N_SW_IDENT_STRING);
    STRCPY(lcfg_ram.SW_ALLAPP_STRING,info.swAllAppString,N_SW_ALLAPP_STRING);
    STRCPY(lcfg_ram.SW_UNIT,info.swUnit,N_SW_UNIT);
    STRCPY(lcfg_ram.SW_DEVICE,info.swDevice,N_SW_DEVICE);
    
}