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

#ifndef __CRC16_H__
#define __CRC16_H__

#include <limits.h>
#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
#define Q_CRC16_INIT_VALUE  (0xFFFFu)   /**< Initial value of CRC-16 */

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

extern const U16 aCRC16Table[256];
extern const U32 N_GLIB_CRC16_VERSION;

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

U16 crc16Array(const U16 *pAddr, U16 nLen);
U16 crc16Word(U16 nCrc, const U16 nWord);
#if (CHAR_BIT == 16)
U16 crc16ArrayByte(const U16 *pAddr, U16 nLen);
U16 crc16Byte(U16 nCrc, const U16 nByte);
#elif (CHAR_BIT == 8)
U16 crc16ArrayByte(const U8 *pAddr, U16 nLen);
U16 crc16Byte(U16 nCrc, const U8 nByte);
#else
#error Unsupported bit length!
#endif

#endif

