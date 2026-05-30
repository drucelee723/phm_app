/**
 * @file
 * @brief               This library calculates the CRC-16
 *                      (polynomial 0xA001 - reversed 0x8005, initial value 0xFFFF)
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         crc16.c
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
#include "crc16.h"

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

const U32 N_GLIB_CRC16_VERSION = Q_GLIB_GLOBAL_VERSION;

/**
 * @brief Table of values for all possible bytes
 */
const U16 aCRC16Table[256] =
{
  0x0000u, 0xC0C1u, 0xC181u, 0x0140u, 0xC301u, 0x03C0u, 0x0280u, 0xC241u, /* 00 - 07 */
  0xC601u, 0x06C0u, 0x0780u, 0xC741u, 0x0500u, 0xC5C1u, 0xC481u, 0x0440u, /* 08 - 0F */
  0xCC01u, 0x0CC0u, 0x0D80u, 0xCD41u, 0x0F00u, 0xCFC1u, 0xCE81u, 0x0E40u, /* 10 - 17 */
  0x0A00u, 0xCAC1u, 0xCB81u, 0x0B40u, 0xC901u, 0x09C0u, 0x0880u, 0xC841u, /* 18 - 1F */
  0xD801u, 0x18C0u, 0x1980u, 0xD941u, 0x1B00u, 0xDBC1u, 0xDA81u, 0x1A40u, /* 20 - 27 */
  0x1E00u, 0xDEC1u, 0xDF81u, 0x1F40u, 0xDD01u, 0x1DC0u, 0x1C80u, 0xDC41u, /* 28 - 2F */
  0x1400u, 0xD4C1u, 0xD581u, 0x1540u, 0xD701u, 0x17C0u, 0x1680u, 0xD641u, /* 30 - 37 */
  0xD201u, 0x12C0u, 0x1380u, 0xD341u, 0x1100u, 0xD1C1u, 0xD081u, 0x1040u, /* 38 - 3F */
  0xF001u, 0x30C0u, 0x3180u, 0xF141u, 0x3300u, 0xF3C1u, 0xF281u, 0x3240u, /* 40 - 47 */
  0x3600u, 0xF6C1u, 0xF781u, 0x3740u, 0xF501u, 0x35C0u, 0x3480u, 0xF441u, /* 48 - 4F */
  0x3C00u, 0xFCC1u, 0xFD81u, 0x3D40u, 0xFF01u, 0x3FC0u, 0x3E80u, 0xFE41u, /* 50 - 57 */
  0xFA01u, 0x3AC0u, 0x3B80u, 0xFB41u, 0x3900u, 0xF9C1u, 0xF881u, 0x3840u, /* 58 - 5F */
  0x2800u, 0xE8C1u, 0xE981u, 0x2940u, 0xEB01u, 0x2BC0u, 0x2A80u, 0xEA41u, /* 60 - 67 */
  0xEE01u, 0x2EC0u, 0x2F80u, 0xEF41u, 0x2D00u, 0xEDC1u, 0xEC81u, 0x2C40u, /* 68 - 6F */
  0xE401u, 0x24C0u, 0x2580u, 0xE541u, 0x2700u, 0xE7C1u, 0xE681u, 0x2640u, /* 70 - 77 */
  0x2200u, 0xE2C1u, 0xE381u, 0x2340u, 0xE101u, 0x21C0u, 0x2080u, 0xE041u, /* 78 - 7F */
  0xA001u, 0x60C0u, 0x6180u, 0xA141u, 0x6300u, 0xA3C1u, 0xA281u, 0x6240u, /* 80 - 87 */
  0x6600u, 0xA6C1u, 0xA781u, 0x6740u, 0xA501u, 0x65C0u, 0x6480u, 0xA441u, /* 88 - 8F */
  0x6C00u, 0xACC1u, 0xAD81u, 0x6D40u, 0xAF01u, 0x6FC0u, 0x6E80u, 0xAE41u, /* 90 - 97 */
  0xAA01u, 0x6AC0u, 0x6B80u, 0xAB41u, 0x6900u, 0xA9C1u, 0xA881u, 0x6840u, /* 98 - 9F */
  0x7800u, 0xB8C1u, 0xB981u, 0x7940u, 0xBB01u, 0x7BC0u, 0x7A80u, 0xBA41u, /* A0 - A7 */
  0xBE01u, 0x7EC0u, 0x7F80u, 0xBF41u, 0x7D00u, 0xBDC1u, 0xBC81u, 0x7C40u, /* A8 - AF */
  0xB401u, 0x74C0u, 0x7580u, 0xB541u, 0x7700u, 0xB7C1u, 0xB681u, 0x7640u, /* B0 - B7 */
  0x7200u, 0xB2C1u, 0xB381u, 0x7340u, 0xB101u, 0x71C0u, 0x7080u, 0xB041u, /* B8 - BF */
  0x5000u, 0x90C1u, 0x9181u, 0x5140u, 0x9301u, 0x53C0u, 0x5280u, 0x9241u, /* C0 - C7 */
  0x9601u, 0x56C0u, 0x5780u, 0x9741u, 0x5500u, 0x95C1u, 0x9481u, 0x5440u, /* C8 - CF */
  0x9C01u, 0x5CC0u, 0x5D80u, 0x9D41u, 0x5F00u, 0x9FC1u, 0x9E81u, 0x5E40u, /* D0 - D7 */
  0x5A00u, 0x9AC1u, 0x9B81u, 0x5B40u, 0x9901u, 0x59C0u, 0x5880u, 0x9841u, /* D8 - DF */
  0x8801u, 0x48C0u, 0x4980u, 0x8941u, 0x4B00u, 0x8BC1u, 0x8A81u, 0x4A40u, /* E0 - E7 */
  0x4E00u, 0x8EC1u, 0x8F81u, 0x4F40u, 0x8D01u, 0x4DC0u, 0x4C80u, 0x8C41u, /* E8 - EF */
  0x4400u, 0x84C1u, 0x8581u, 0x4540u, 0x8701u, 0x47C0u, 0x4680u, 0x8641u, /* F0 - F7 */
  0x8201u, 0x42C0u, 0x4380u, 0x8341u, 0x4100u, 0x81C1u, 0x8081u, 0x4040u  /* F8 - FF */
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
 * @brief Counts CRC16 of an array of given length.
 * @param[in] pAddr Pointer to an array.
 * @param[in] nLen  Length of the array.
 * @return CRC16 sum
 */
U16 crc16Array(const U16 *pAddr, U16 nLen)
{
  U16 nI;
  U16 nCrc = Q_CRC16_INIT_VALUE;

  for (nI = 0u; nI < nLen; nI++)
  {
    nCrc = crc16Word(nCrc, pAddr[nI]);
  }

  return nCrc;
}

/**
 * @brief Counts CRC16 of an array of 8-bit bytes of given length.
 * @param[in] pAddr Pointer to an array.
 * @param[in] nLen  Length of the array.
 * @return CRC16 sum
 */
#if (CHAR_BIT == 16)
U16 crc16ArrayByte(const U16 *pAddr, U16 nLen)
#elif (CHAR_BIT == 8)
U16 crc16ArrayByte(const U8 *pAddr, U16 nLen)
#else
#error Unsupported bit length!
#endif
{
  U16 nI;
  U16 nCrc = Q_CRC16_INIT_VALUE;

  for (nI = 0u; nI < nLen; nI++)
  {
    nCrc = crc16Byte(nCrc, pAddr[nI]);
  }

  return nCrc;
}

/**
 * @brief Calculates CRC-16 for one word.
 * @param[in] nCrc  Current CRC value.
 * @param[in] nWord Data word.
 * @return Updated CRC-16 checksum.
 */
U16 crc16Word(U16 nCrc, const U16 nWord)
{
  register U16 nTmp = nCrc;
  register U16 x = nWord;

  nTmp = aCRC16Table[(nTmp ^ (x >> 8u)) & 0xFFu] ^ (nTmp >> 8u);
  nTmp = aCRC16Table[(nTmp ^ (x      )) & 0xFFu] ^ (nTmp >> 8u);

  return nTmp;
}

/**
 * @brief Calculates CRC-16 for one byte
 * @param[in] nCrc  Current CRC value.
 * @param[in] nByte Data word.
 * @return Updated CRC-16 checksum.
 */
#if (CHAR_BIT == 16)
U16 crc16Byte(U16 nCrc, const U16 nByte)
#elif (CHAR_BIT == 8)
U16 crc16Byte(U16 nCrc, const U8 nByte)
#else
#error Unsupported bit length!
#endif
{
  return aCRC16Table[(nCrc ^ nByte) & 0xFFu] ^ (nCrc >> 8u);
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

