/**
 * @file
 * @brief               Library for slow but low memory demanding calculations of CRC-16.
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         crc16_slow.c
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
#include "crc16_slow.h"

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

const U32 huge N_GLIB_CRC16_SLOW_VERSION = Q_GLIB_GLOBAL_VERSION;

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
 * @brief Calculates any CRC-16 with the least significant bit processed as the first one.
 * @param[in] crc   Actual value of CRC checksum (usually initialised to FFFFh).
 * @param[in] byte  Byte for processing.
 * @param[in] rpoly Reversed CRC-16 polynomial (most likely A001h or 8408h).
 * @return New value of CRC-16 checksum.
 */
U16 crcSlowLSB(U16 crc, U8 byte, U16 rpoly)
{
  U8 ii;

  crc = byte ^ crc;

  for (ii = 0u; ii < 8u; ++ii)
  {
    if ((crc & 1u) != 0u)
    {
      crc = (crc >> 1u) ^ rpoly;
    }
    else
    {
      crc = crc >> 1u;
    }
  }

  return crc;
}

/**
 * @brief Calculates any CRC-16 with the most significant bit processed as the first one.
 * @param[in] crc  Actual value of CRC checksum (usually initialised to FFFFh).
 * @param[in] byte Byte for processing.
 * @param[in] poly CRC-16 polynomial (most likely 8005h or 1021h).
 * @return New value of CRC-16 checksum.
 */
U16 crcSlowMSB(U16 crc, U8 byte, U16 poly)
{
  U8 ii;

  crc = crc ^ ((U16)((U16) byte << 8u));

  for (ii = 0u; ii < 8u; ++ii)
  {
    if ((crc & 0x8000u) != 0u)
    {
      crc = ((U16)(crc << 1u)) ^ poly;
    }
    else
    {
      crc = ((U16)(crc << 1u));
    }
  }

  return crc;
}

/**
 * @brief Initializes a look-up table for any CRC-16 with the least significant
 *        bit processed as the first one.
 * @param[in]  rpoly CRC-16 polynomial (most likely A001h or 8408h).
 * @param[out] pLUT  Pointer to look-up table with 256 16-bit items.
 */
void crcInitLSBLUT(U16 rpoly, U16 *pLUT)
{
  U16 remaind;          // remainder
  U16 dividend;
  U8  bitIndex;

  // compute the remainder of each possible dividend:
  for (dividend = 0u; dividend <= U8_MAX; ++dividend)
  {
    remaind = dividend;

    // perform modulo-2 division, a bit at a time:
    for (bitIndex = 8u; bitIndex > 0u; --bitIndex)
    {
      // try to divide the current data bit:
      if ((remaind & 0x0001u) != 0u)
      {
        remaind = (remaind >> 1u) ^ rpoly;
      }
      else
      {
        remaind = (remaind >> 1u);
      }
    }

    pLUT[dividend] = remaind;
  }
}

/**
 * @brief Initializes a look-up table for any CRC-16 with the most significant
 *        bit processed as the first one.
 * @param[in]  poly CRC-16 polynomial (most likely 8005h or 1021h).
 * @param[out] pLUT Pointer to look-up table with 256 16-bit items.
 */
void crcInitMSBLUT(U16 poly, U16 *pLUT)
{
  U16 remaind;          // remainder
  U16 dividend;
  U8  bitIndex;

  // compute the remainder of each possible dividend:
  for (dividend = 0u; dividend <= U8_MAX; ++dividend)
  {
    // start with the dividend followed by zeros:
    remaind = (U16)(dividend << 8u);

    // perform modulo-2 division, a bit at a time:
    for (bitIndex = 8u; bitIndex > 0u; --bitIndex)
    {
      // try to divide the current data bit:
      if ((remaind & 0x8000u) != 0u)
      {
        remaind = ((U16)(remaind << 1u)) ^ poly;
      }
      else
      {
        remaind = ((U16)(remaind << 1u));
      }
    }

    pLUT[dividend] = remaind;
  }
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

