#ifndef CFG_H
#define CFG_H

#include "comm_def.h"
#include "kwt_dismon.h"

#if 0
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
#endif

#define N_SW2_RESERVE (4)
#define N_SW_LOOPS_ID (10 + 2)
#define N_SW_LOOPS_VERSION (26 + 2)

#define N_SW_JEDNOTKA N_SW_UNIT


#define FA1_269_FLAG    0x10   /*(1)-je procesor 10F269 nebo 10F276, jinak Intel196 */
#define FA1_EXT_CONFIG  0x80 //Priznak, ze monitor ma rozsirenou konfiguraci //Indication that the monitor has an advanced configuration

#define FA2_MAP_COMMAND 1  //Priznak, ze jednotka ma specialni prikaz pro nacteni ulozene zapakovane mapy promennych
#define FA2_CPU_TMS281X 2  //TMS281x CPU
#define FA2_IDENT_EX 8     //Flag that the unit has extended identification (64B)
                           //- na prikaz CC_IDENT posila: SW_IDENT_STRING, SW2_APP, SW2_LOCAL_APP, SW2_DATE_TIME, SW2_VER_DEF a SW2_VER_DIS
                           //-                            17B,             12B,     12B,           4B,            2B            2B

#define FA2_PAR_TYPE 0x10      //Aplikace ma parametry typu monitor / komplet
#define FA2_FLAG_A3 0x20       //Kontroler pouziva plne 32b adresy (tj. jako adresa se posilaji 4B)
#define FA2_RECORD_NODES 0x40  //Monitor podporuje nahravani programu do vice uzlu najednou
#define FA2_IDENT_MESSAGE 0x80 //Podporovany identifikacni zpravy MCANu

#define FA3_ADDRESS_32B 0x01 // Processor is big-endian one, DisMon works with little-endian by default
#define FA3_BIG_ENDIAN 0x02  // Processor is big-endian one, DisMon works with little-endian by default
#define FA3_CPU_ARM 0x04     // Flag to identify ARM processor
#define FA3_MORE_APPLICATIOS 0x08
#define FA3_MAP_ADDRESS 0x10

#define FA4_REQDISVER   0x01
#define FA4_UTF8Strings 0x02
#define FA4_TCU3        0x04

typedef struct
{
    CHAR_X SW_IDENT_STRING[N_SW_IDENT_STRING];   //application identification string (ECU-DM2)
    CHAR_X SW_ALLAPP_STRING[N_SW_ALLAPP_STRING]; //device-type identification string (Neoplan-ETB)
    CHAR_X SW_UNIT[N_SW_UNIT];                   //device type identification string (Pr.: U01)
    CHAR_X SW_DEVICE[N_SW_DEVICE];               //device identification string as a whole (car number, etc.) (ETB1122)
} lcfg_ram_struct;

//**************************************************************************
//Struktura konstant konfigurace a diagnostiky systemu:
//**************************************************************************
#pragma pack(1)
typedef struct
{
    //UINT16_X m96Ident;                   //@<Identifikace konfiguraceni sekce (22444 nebo 22445)
    UINT_X m96Address; //@<Adresa ulozeni seznamu promennych aplikace (pakovany M96 soubor)
    //UINT16_X cfgStructIdent;             //@<Konstanta - test na existenci konfiguracni struktury (0x5AA5)
    UINT16_X cfgStructOptions; //@<Nastaveni (typ, verze) identifikacni struktury
    //@<bit0: pouzivat rozsireny identifikator (50B - prikaz CC_IDENT)
    //@<bit1: rezerva
    //@<bit2: nastaveni HLDEN
    //@<bit3: Ethernet Loops: 0..pouzit DHCP, 1..nepouzivat DHCP
    //@<bit4: Ethernet Loops: 0..pouzit DHCP server, 1..pouzit DHCP klienta
    //@<bit5: Ethernet Loops: 0..pouzit implicitni IP adresu, 1..pouzit IP adresu dle DF_IP_ADDRESS
    //@<bit6: Ethernet Loops: 0..pouzit reinit radice, 1..nepouzit reinit radice
    //@<bit7: Ethernet Loops: 0..pouze vnitrni sit, bez brany 1..povoleno nastaveni brany a masky
    //@<bit8: Ethernet Loops: 0..defaultni port 1065 1..nastaven port podle DF_SERVICE_UDP_PORT
    //UINT16_X cfgStructSize;              //@<Velikost lcfg_struct v bytech
    //UINT16_X cfgOptions;                 //@<nastaveni moznosti rozhrani
    //UINT16_X cfgVersion;                 //@<verze LCFG struktur

    //UINT16_X hwType;                     //@<typ HW, 1=HDK, 2=moris_v00, 0=autokonfigurace podle appl, ostatni rezervovano
    CHAR_X swIdentString[N_SW_IDENT_STRING];    //@<identifikacni retezec aplikace (Pr.: ECU-DM2)
    CHAR_X swAllAppString[N_SW_ALLAPP_STRING];  //@<identifikacni retezec typu zarizeni (Pr.: Neoplan-ETB)
    CHAR_X swUnit[N_SW_UNIT];                   //@<identifikacni retezec typoveho oznaceni zarizeni (Pr.: U01)
    CHAR_X swDevice[N_SW_DEVICE];               //@<device identification string as a whole (car number, etc.) (Pr.: ETB1122)
                                                //Dulezite identifikace aplikace:
    UINT16_X swApp;                             //@<identifikacni retezec aplikace popsany ve jmene promenne (Pr.: SW_APP_ECUDM)
    UINT16_X swLocalApp;                        //@<identifikacni retezec podaplikace popsany ve jmene promenne (Pr.: SW_LOCAL_APP_ETB)
    UINT16_X swVerDef;                          //@<identifikace a pouziti souboru DataDef (Pr.: SW_VER_DEF_100)
                                                //Identifikace softwaru aplikace:
    CHAR_X swIdent[N_SW_IDENT];                 //@<identifikacni retezec vysledneho software (Pr.: #CAxxxxxx)
    CHAR_X swIdent2[N_SW_IDENT2];               //@<identifikacni retezec zdrojoveho software (Pr.: #VRSxxxxx)
    CHAR_X swIdentHelp[N_SW_IDENT_HELP];        //@<nazev aplikace (Pr.: Electronic control unit - Main propulsion inverter.)
    CHAR_X swDatePoz[N_SW_DATE_POZ];            //@<nazev podaplikace (Pr.: Neoplan USA - ETB.)
                                                //Verze softwaru aplikace 1:
    CHAR_X swVer[N_SW_VER];                     //@<verze aplikace vzhledem k zakaznikovi - oficialni verze (jako retezec) (Pr.: 1.32)
    CHAR_X swVerLocal[N_SW_VER_LOCAL];          //@<verze podaplikace (jako retezec) (Pr.: 002)
    CHAR_X swVerDate[N_SW_VER_GLOBAL_DATE];     //@<datum poslednich zmen aplikace (SW_VER_GLOBAL) (Pr.: 09.11.2004)
    CHAR_X swVerLocalDate[N_SW_VER_LOCAL_DATE]; //@<datum poslednich zmen podaplikace (SW_VER_LOCAL) (Pr.: 09.11.2004)
                                                //Informace o poslednich zmenach nebo nahravani software:
    CHAR_X swDate[N_SW_DATE];                   //@<datum posledniho prekladu, zavedeni nebo konfigurace software (Pr.: 09.11.2004)
    CHAR_X swPerson[N_SW_PERSON];               //@<tyto posledni zmeny provedl... (Pr.: Ing. Jozka Cerny)
                                                //Verze softwaru aplikace 2:
    CHAR_X swVerGlobal[N_SW_VER_GLOBAL];        //@<verze spolecnych casti aplikace (jako retezec) (Pr.: 002)
    CHAR_X swVerBuild[N_SW_VER_BUILD];          //@<verze aplikace - build - automaticka inkrementace
                                                //Dulezite identifikace aplikace 2:
    CHAR_X sw2App[N_SW2_APP];                   //@<id aplikace - prepis DF_SW_APP
    CHAR_X sw2LocalApp[N_SW2_LOCAL_APP];        //@<id podaplikace - prepis DF_SW_LOCAL_APP
    UINT_X sw2DateTime;                         //@<datum poslednich uprav jako UINT_X - prepis SW_DATE

    UINT16_X sw2VerDef;                         //@<id datadef - prepis DF_SW_VER_DEF
    UINT16_X sw2VerDis;                         //@<ver dis32 - prepis DEF_SW_DIS_VER

    UINT8_X flagA3;                             //
    UINT8_X flagA4;                             //
    UINT8_X flagA5;                             //
    UINT8_X flagA6;                             //

    UINT_X mapAddress;
    UINT16_X dismonVersionReq;     // Required DisMon version - obligatory
    UINT16_X dismonVersionWarning; // Required DisMon version - warning
} lcfg_struct;
#pragma pack()

#if 0
/**
 * @brief Real-time structure
 */
typedef struct
{
  UINT8_X  Sec;              /**< Seconds, range <0; 59> */
  UINT8_X  Min;              /**< Minutes, range <0; 59> */
  UINT8_X  Hour;             /**< Hour, range <0; 23> */
  UINT8_X  Day;              /**< Day, range <1; 31> */
  UINT8_X  Mon;              /**< Month, range: from 1 (January) to 12 (December) */
  UINT8_X  DayOfWeek;        /**< Day of week, from 0 (Sunday) to 6 (Saturday) */
  UINT16_X Year;             /**< Year */
} T_DATE_TIME;
#else
#include "rtc.h"
#endif

extern lcfg_struct lcfg;
extern lcfg_ram_struct lcfg_ram;

extern UINT16_X DF_SW_APP;
extern UINT16_X DF_SW_LOCAL_APP;
extern UINT16_X DF_SW_VER_DEF;
extern UINT16_X SW_CFG_STRUCT_OPTIONS;

extern CHAR_X SW_IDENT[N_SW_IDENT];
extern CHAR_X SW_IDENT2[N_SW_IDENT2];
extern CHAR_X SW_IDENT_HELP[N_SW_IDENT_HELP];
extern CHAR_X SW_DATE_POZ[N_SW_DATE_POZ];

extern CHAR_X SW_VER[N_SW_VER];
extern CHAR_X SW_VER_LOCAL[N_SW_VER_LOCAL];
extern CHAR_X SW_VER_DATE[N_SW_VER_GLOBAL_DATE];
extern CHAR_X SW_VER_LOCAL_DATE[N_SW_VER_LOCAL_DATE];

extern CHAR_X SW_DATE[N_SW_DATE];
extern CHAR_X SW_PERSON[N_SW_PERSON];

extern CHAR_X SW_VER_GLOBAL[N_SW_VER_GLOBAL];
extern CHAR_X SW_VER_BUILD[N_SW_VER_BUILD];

extern CHAR_X SW2_APP[N_SW2_APP];
extern CHAR_X SW2_LOCAL_APP[N_SW2_LOCAL_APP];
extern UINT_X SW2_DATE_TIME;
extern UINT16_X SW2_VER_DEF;
extern UINT16_X SW2_VER_DIS;
extern UINT16_X SW_VER_WORD;

VOID_X lcfgInfoInit(const TDismonInfo info);
#endif //CFG_H
