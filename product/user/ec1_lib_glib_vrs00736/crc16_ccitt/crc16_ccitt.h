/**
 * @file
 * @brief               Header file for CRC-CCITT library
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         crc16_ccitt.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __CRC16_CCITT_H__
#define __CRC16_CCITT_H__

#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
#define CRC_CCITT_INIT_VALUE (0x0000u)  /**< Initial value of CRC-CCITT */

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

extern const U32 huge N_GLIB_CRC16_CCITT_VERSION;
extern const U16 aCrcCcittTable[256];

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

U16 crcCcittByte(U16 crc, const U16 byte);
U16 crcCcittWord(U16 crc, const U16 word);
U16 crcCcittArray(const U16 *pAddr, U16 len);

#endif

