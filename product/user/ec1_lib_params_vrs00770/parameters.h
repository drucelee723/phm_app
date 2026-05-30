/**
 * @file
 * @brief               Header file for parameters library
 * @par "Archive:"      EC1_LIB_SYS_VRS00684
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         parameters.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              josef.kucera@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __PARAMETERS_H__
#define __PARAMETERS_H__

#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
// Virtual device identification:
#define NVMEM_SE_PARAM              1      // SerialEEPROM parameters  memory
#define NVMEM_SE_EVECFG             2      // SerialEEPROM event cfg   memory



#define Q_SE_EVECFG_PG_OFFSET           0
#define Q_HEADER_VERSION                10       /**< Version of the parameters header */

#define Q_PAR_IDLE                     0x0000    /**< Status flag: IDLE state */
#define Q_PAR_LOAD_OK                  0x0001    /**< Status flag: parameters loaded successfully */
#define Q_PAR_SAVE_OK                  0x0002    /**< Status flag: parameters saved successfully */
#define Q_PAR_SET_DEFAULT              0x0004    /**< Status flag: default values loaded */
#define Q_PAR_REINIT_OK                0x0008    /**< Status flag: recount of parameters executed */
#define Q_PAR_WRONG_HEADER_CRC         0x0010    /**< Status flag: wrong header checksum */
#define Q_PAR_WRONG_SWID               0x0020    /**< Status flag: wrong application ID */
#define Q_PAR_WRONG_VER                0x0040    /**< Status flag: wrong parameters version */
#define Q_PAR_WRONG_LEN                0x0080    /**< Status flag: wrong parameters area size */
#define Q_PAR_WRONG_PAR_CRC            0x0100    /**< Status flag: wrong parameters checksum */
#define Q_PAR_ERR_READ_HEADER          0x0200    /**< Status flag: loading of header failed */
#define Q_PAR_ERR_READ_PAR             0x0400    /**< Status flag: loading of parameters failed */
#define Q_PAR_ERR_WRITE_HEADER         0x0800    /**< Status flag: writing of header failed */
#define Q_PAR_ERR_WRITE_PAR            0x1000    /**< Status flag: writing of parameters failed */
#define Q_PAR_NO_DEFAULT               0x2000    /**< Status flag: mParDefaultFunc not defined */
#define Q_PAR_NO_REINIT                0x4000    /**< Status flag: mParReinitFunc not defined */
#define Q_PAR_REINIT_FAIL              0x8000    /**< Status flag: recount of parameters failed */
#define Q_PAR_NO_DEFINE                0xF000    /**< Status flag: NOT Define */

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
#define Q_PAR_CFG_INDEX                (0)       /**< parameters configure index */
#define Q_EVE_CFG_INDEX                (1)       /**< events configure index */

#define Q_INIT_LOAD_OK                 (0)       /**< parameters/events configure load success : default in flash same as mram */
#define Q_INIT_LOAD_NOT_DEFAULT        (1)       /**< parameters/events configure load success : mram used */
#define Q_INIT_LOAD_DEFAULT            (-1)      /**< parameters/events configure load success : default used */
#define Q_INIT_LOAD_REG                (-2)      /**< parameters/events configure load failed  : Register */

#define Q_RUN_OK                       (0)       /**< parameters/events Service run success */
#define Q_RUN_FAILED                   (-1)      /**< parameters/events Service run failed */

#define Q_PAR_IELE_CMD                 (0)
#define Q_PAR_LOAD_CMD                 (1)
#define Q_PAR_SAVE_CMD                 (2)
#define Q_PAR_REINIT_CMD               (4)
#define Q_PAR_DEFAULT_CMD              (10)
// state machine that writes parameter to flash   -------------------------------------------------------------------------
typedef enum
{
  EN_MEMWRITE_IDLE,            //Write parameter initialization status
  EN_MEMWRITE_PARAHEADER,      //Write parameter header status
  EN_MEMWRITE_PARA             //Write parameter  status
} EN_MEMWRITE_PROC;

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
/** Dismon Use Same Size,Must 128 bytes */
typedef struct
{
  U32 nSWID;                 // SW identification
  U32 nLastChangeDate;       // Date and time of last change of parameters
  U16 nParamVersion;         // Version of parameters
  U16 nParamLength;          // Size of parameters area
  U16 nReserved[64 - 43];         // Reserved for future expansion
  U16 nResDISMon[35];        // Reserved for DISMon purposes
  U16 nParamCRC;             // CRC of parameters
  U16 nHeaderCRC;            // CRC of this header
} T_PAR_HEADER;


typedef struct
{
  U16  *addr;                 // addr   
  U16   nLen;                 // memsize 
  U16   nSwVer;               // version  
  U16   nNvMemId;              // MRAMID 
  T_PAR_HEADER *header;       // Header   
} T_PAR_CFG;



//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

/**
 * @brief Header version
 */
extern U16 nAppChoose;                         /**Application choose(0 -parameter;1-event configure) */

extern const U16  nDISParHeaderVer;
extern U16  nDISParCmd;                 /**< DISMon command to handle parameters */
extern U16  nDISParFlag;                /**< DISMon status flag from handle parameters */
extern U16  *aDISParAddr;               /**< Address of parameters area */
extern U16  nDISParMemSize;             /**< Size of parameters area */
extern U16  nDISParVer;                 /**< Actual version of parameters */

extern T_PAR_HEADER  tDISParHeader;     /**< Parameters' header */
extern T_PAR_HEADER  tDISEveCfgHeader;

extern U16  *aDISEveAddr;
extern U16 nDISEveMemSize;
extern U16 nDISEveVer;
extern U16 nEveNum;

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

void paramemterInit(void);
I16  parInit();
I16  parService(void);
I16  evecfgInit(void);

#endif

