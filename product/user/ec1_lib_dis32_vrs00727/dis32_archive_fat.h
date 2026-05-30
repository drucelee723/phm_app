/**
 * @file
 * @brief               Module works with sd card for event system.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"
 * @par "File:"         dis32_archive_fat.h
 * @par "Charset:"      UTF-8
 * @par "Copyright:"    Skoda Electric, a.s.
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef DIS32_ARCHIVE_FAT_H
#define DIS32_ARCHIVE_FAT_H

#include "ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "dis32_def.h"
#include "dis32_archive.h"
//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

#define SIZEOF_U16(x) (sizeof(x)/2)

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
typedef struct
{
  U16 bCRC       :1;
  U16 bDataLog   :1;
  U16 bTraceLog  :1;
  U16 bNoVarList :1;
  U16 bNoSample  :1;
  U16 bForceErr  :1;
  U16            :10;
}ST_DIS32_SD_OPTION;

typedef union 
{
  U16                all;
  ST_DIS32_SD_OPTION bits;
}T_DIS32_SD_OPTION;
extern T_DIS32_SD_OPTION tDis32SdOption;

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
// type used for archive sd information, which saved in MRAM.
typedef struct
{
  U32 nDataValidStart;
  U32 nSDID;
  U16 nEventQuantity;
  U16 nEventSubFolder;
  U16 nFIFODepth;
  U16 nCapacityQuantity;
  U16 nSampleQuantity;
  U16 nVarlistQuantity;
  U16 nEventInternalIndx;
  U16 nEventIndx;
  U32 nDataValidEnd;
} T_DIS32_ARCHIVE_SD;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------
extern T_DIS32_ARCHIVE_SD tDIS32SdInfo;
extern U16 nNvmemInitOk;
//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

#endif
