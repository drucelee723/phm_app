/**
 * @file
 * @brief               Header for crc16_slow library.
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         crc16_slow.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __CRC16_SLOW_H__
#define __CRC16_SLOW_H__

#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

#define CRC16_POLY          (0x8005u)   /**< Standard CRC-16 polynomial */
#define CRC16_RPOLY         (0xA001u)   /**< Reversed CRC-16 polynomial */
#define CRC16_CCITT_POLY    (0x1021u)   /**< CRC-CCITT polynomial */
#define CRC16_CCITT_RPOLY   (0x8408u)   /**< Reversed CRC-CCITT polynomial */

#define CRC16_INIT_VALUE    (0xFFFFu)   /**< Initial value of all commonly used CRC algorithms */

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

const U32 huge N_GLIB_CRC16_SLOW_VERSION;

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

U16 crcSlowLSB(U16 crc, U8 byte, U16 rpoly);
U16 crcSlowMSB(U16 crc, U8 byte, U16 poly);

void crcInitLSBLUT(U16 rpoly, U16 *pLUT);
void crcInitMSBLUT(U16 poly,  U16 *pLUT);

#endif

