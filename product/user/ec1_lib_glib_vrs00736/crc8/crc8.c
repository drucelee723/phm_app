/**
 * @file
 * @brief               This library calculates the CRC-8
 *                      poly: x^8 + x^5 + x^4 + 1
 *                      initial value: 0x00
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         crc8.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------

#include "../glib_global.h"
#include "crc8.h"

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

#define BYTE_WIDTH      (8u)    /**< Byte width */
#define CRC8_DOW_MASK   (0x30u) /**< Auxiliary mask connected with polynom */

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

const U32 huge N_GLIB_CRC8_VERSION = Q_GLIB_GLOBAL_VERSION;

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

static const U16 bit_reverse_table[] =
{
  0x00u, 0x08u, 0x04u, 0x0Cu,
  0x02u, 0x0Au, 0x06u, 0x0Eu,
  0x01u, 0x09u, 0x05u, 0x0Du,
  0x03u, 0x0Bu, 0x07u, 0x0Fu
};

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Updates CRC-8 for one 8-bit byte
 * @param[in] nCrc  Current value of CRC.
 * @param[in] nByte Data word.
 * @return Updated value of CRC-16.
 */
U16 crc8Update(U16 nCrc, U16 nByte)
{
  U16 ii;
  register U16 ibit;
  register U16 temp;

  for (ii = 0u; ii < BYTE_WIDTH; ii++)
  {
    ibit = (nCrc >> (BYTE_WIDTH - 1u)) ^ (nByte & 1u);
    nByte >>= 1u;

    nCrc = ((U16)(nCrc << 1u)) | ibit;

    if (ibit != 0u)
    {
      temp = (U16)(~nCrc) & CRC8_DOW_MASK;
    }
    else
    {
      temp =        nCrc  & CRC8_DOW_MASK;
    }

    nCrc = temp | (nCrc & 0xCFu);
  }

  return nCrc;
}

/**
 * @brief Finishes the calculation - reverses the bit order.
 * @param[in] nCrc Current value of CRC-8.
 * @return Final value of CRC-8.
 */
U16 crc8Finish(U16 nCrc)
{
  return ((U16)(bit_reverse_table[ nCrc        & 0x0Fu] << 4u) |
          (bit_reverse_table[(nCrc >> 4u) & 0x0Fu]));
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

