/*
20080913
D. J. Bernstein
Public domain.
*/

#include "crypto_hashblocks_sha256.h"
#include "crypto_hash_sha256.h"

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

void crypto_hash_sha256(U8 *out, const U8 *in, U32 inlen)
{
  U8 h[32];
  U8 padded[128];
  U32 i;
  U32 inLen2 = inlen;

  for (i = 0; i < 32u; ++i)
  {
    h[i] = iv[i];
  }

  crypto_hashblocks_sha256(h, in, inlen);
  in += inlen;
  inlen &= 63;
  in -= inlen;

  for (i = 0; i < inlen; ++i)
  {
    padded[i] = in[i];
  }

  padded[inlen] = 0x80u;

  if (inlen < 56)
  {
    for (i = inlen + 1; i < 59; ++i)
    {
      padded[i] = 0;
    }

    padded[59] = (U8)(inLen2 >> 29);
    padded[60] = (U8)(inLen2 >> 21);
    padded[61] = (U8)(inLen2 >> 13);
    padded[62] = (U8)(inLen2 >> 5);
    padded[63] = (U8)(inLen2 << 3);
    crypto_hashblocks_sha256(h, padded, 64);
  }
  else
  {
    for (i = inlen + 1; i < 123; ++i)
    {
      padded[i] = 0;
    }

    padded[123] = (U8)(inLen2 >> 29);
    padded[124] = (U8)(inLen2 >> 21);
    padded[125] = (U8)(inLen2 >> 13);
    padded[126] = (U8)(inLen2 >> 5);
    padded[127] = (U8)(inLen2 << 3);
    crypto_hashblocks_sha256(h, padded, 128);
  }

  for (i = 0; i < 32u; ++i)
  {
    out[i] = h[i];
  }
}
