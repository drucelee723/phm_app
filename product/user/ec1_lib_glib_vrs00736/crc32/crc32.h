/**
 * @file
 * @brief               Header file for CRC-16 library
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         crc16.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __CRC32_H__
#define __CRC32_H__

#include <limits.h>
#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

#define Q_CRC32_INIT_VALUE      0u  /**< Initial value of CRC-32 */

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

extern const U32 aCRC32Table[];

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

U32 crc32Array(U32 *pAddr, U32 nLen);
U32 crc32Dword(U32 nCrc, const U32 nDword);
#if (CHAR_BIT == 16)
U32 crc32ArrayByte(U32 *pAddr, U16 nLen);
U32 crc32Byte(U32 nCrc, const U32 nByte);
#elif (CHAR_BIT == 8)
U32 crc32ArrayByte(U8 *pAddr, U16 nLen);
U32 crc32Byte(U32 nCrc, const U8 nByte);
#else
#error Unsupported bit length!
#endif

#endif

