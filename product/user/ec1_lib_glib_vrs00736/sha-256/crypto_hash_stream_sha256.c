/**
 * @file
 * @brief               SHA256 library - stream interface wrapper
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         crypto_hash_stream_sha256.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jiri.dobry@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------
#include <string.h> // memcpy

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#include "../glib_global.h"
#include "crypto_hash_stream_sha256.h"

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
const U32 huge N_GLIB_SHA256_VERSION = Q_GLIB_GLOBAL_VERSION;

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------
static const U8 iv[32] =
{
  0x6au, 0x09u, 0xe6u, 0x67u,
  0xbbu, 0x67u, 0xaeu, 0x85u,
  0x3cu, 0x6eu, 0xf3u, 0x72u,
  0xa5u, 0x4fu, 0xf5u, 0x3au,
  0x51u, 0x0eu, 0x52u, 0x7fu,
  0x9bu, 0x05u, 0x68u, 0x8cu,
  0x1fu, 0x83u, 0xd9u, 0xabu,
  0x5bu, 0xe0u, 0xcdu, 0x19u,
} ;

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

void crypto_hash_sha256_init(SHA256_CONTEXT *pSC)
{
  U16 i;

  for (i = 0; i < CRYPTO_HASH_SHA256_BYTES; ++i)
  {
    pSC->hash[i] = iv[i];
  }

  pSC->total_len = 0;
  pSC->buffer_ptr = 0;
}

void crypto_hash_sha256_update(SHA256_CONTEXT *pSC, const U8 *pData, U32 len)
{
  U16 bfree;

  pSC->total_len += len;

  while (len != 0u)
  {
    bfree = (U16)(64 - pSC->buffer_ptr);

    if (bfree > len)
    {
      (void) memcpy(&pSC->buffer[pSC->buffer_ptr], pData, (size_t) len);
      pSC->buffer_ptr += (U32) len;
      len = 0;                          // this will end the while-loop
    }
    else
    {
      (void) memcpy(&pSC->buffer[pSC->buffer_ptr], pData, bfree);
      pData += bfree;
      pSC->buffer_ptr = 0;
      crypto_hashblocks_sha256(pSC->hash, pSC->buffer, 64);
      len -= bfree;
    }
  }
}

U8 *crypto_hash_sha256_finalize(SHA256_CONTEXT *pSC)
{
  U32 i;
  pSC->buffer[pSC->buffer_ptr] = 0x80u;

  if (pSC->buffer_ptr < 56)
  {
    i = pSC->buffer_ptr + 1;
  }
  else
  {
    for (i = pSC->buffer_ptr + 1; i < 64; ++i)
    {
      pSC->buffer[i] = 0;
    }

    crypto_hashblocks_sha256(pSC->hash, pSC->buffer, 64);
    i = 0;
  }

  while (i < 59)
  {
    pSC->buffer[i] = 0;
    ++i;
  }

  {
    U32 len = pSC->total_len;
    pSC->buffer[59] = (U8)(len >> 29);
    pSC->buffer[60] = (U8)(len >> 21);
    pSC->buffer[61] = (U8)(len >> 13);
    pSC->buffer[62] = (U8)(len >> 5);
    pSC->buffer[63] = (U8)(len << 3);
  }

  crypto_hashblocks_sha256(pSC->hash, pSC->buffer, 64);
  return pSC->hash;
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------
