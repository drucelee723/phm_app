/**
 * @file
 * @brief               SHA1 library - slow implementation
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         sha1.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------

#include <string.h>
#include <stddef.h>

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------

#include "../glib_global.h"
#include "sha1.h"

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

#define H0      (0x67452301u)
#define H1      (0xEFCDAB89u)
#define H2      (0x98BADCFEu)
#define H3      (0x10325476u)
#define H4      (0xC3D2E1F0u)

#define K1      (0x5A827999u)
#define K2      (0x6ED9EBA1u)
#define K3      (0x8F1BBCDCu)
#define K4      (0xCA62C1D6u)

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

#define ROTL(x, n) (((x) << (n)) | ((x) >> (32u - (n))))
#define MKTEMP(w)  temp = (ROTL(a, 5u) + f + e + k + (w))
#define STEP_A(w)               \
{                               \
  f = (b & c) | ((~b) & d);     \
  MKTEMP(w);                    \
  e = d;                        \
  d = c;                        \
  c = ROTL(b, 30u);             \
  b = a;                        \
  a = temp;                     \
}
#define STEP_B(w)               \
{                               \
  f = b ^ c ^ d;                \
  MKTEMP(w);                    \
  e = d;                        \
  d = c;                        \
  c = ROTL(b, 30u);             \
  b = a;                        \
  a = temp;                     \
}
#define STEP_C(w)               \
{                               \
  f = (b & c) | (b & d) | (c & d);      \
  MKTEMP(w);                    \
  e = d;                        \
  d = c;                        \
  c = ROTL(b, 30u);             \
  b = a;                        \
  a = temp;                     \
}
#define STEP_D(w)               \
{                               \
  f = b ^ c ^ d;                \
  MKTEMP(w);                    \
  e = d;                        \
  d = c;                        \
  c = ROTL(b, 30u);             \
  b = a;                        \
  a = temp;                     \
}

#define BUFFER(i)       buffer[(i) & 0xFu] = ROTL((buffer[((i) - 3u) & 0xFu] ^ buffer[((i) - 8u) & 0xFu] ^ buffer[((i) - 14u) & 0xFu] ^ buffer[((i) - 16u) & 0xFu]), 1u)

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------
const U32 huge N_GLIB_SHA1_SLOW_VERSION = Q_GLIB_GLOBAL_VERSION;

static const U8 padding[64] =
{
  0x80u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
  0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
  0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
  0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
  0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
  0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
  0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
  0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u
};

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

static void SHA1_count(SHA1_CONTEXT *pSC);

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Initializes SAH1 context
 * @param[out] Pointer to SHA1_CONTEXT
 */
void SHA1_init(SHA1_CONTEXT *pSC)
{
  pSC->hash[0] = H0;
  pSC->hash[1] = H1;
  pSC->hash[2] = H2;
  pSC->hash[3] = H3;
  pSC->hash[4] = H4;

  pSC->buffer_ptr = 0u;
  pSC->total_len = 0u;
}

/**
 * @brief Processes input data
 * @param[in,out] pSC   Pointer to SHA1_CONTEXT
 * @param[in]     pData Pointer to data
 * @param[in]     len   Length of data
 */
void SHA1_update(SHA1_CONTEXT *pSC, const U8 *pData, U32 len)
{
  U16 bfree;

  pSC->total_len += len;

  while (len != 0u)
  {
    bfree = (U16)(64u - pSC->buffer_ptr);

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
      SHA1_count(pSC);
      len -= bfree;
    }
  }
}

/**
 * @brief Finishes the SHA1 calculation.
 * @param[in,out] pSC Pointer to SHA1_CONTEXT
 */
void SHA1_finalize(SHA1_CONTEXT *pSC)
{
  U32 *p_dw;
  U32 dw_tmp;

  if (pSC->buffer_ptr < (SHA1_BUFFER_LEN - 8u))
  {
    (void) memcpy(&pSC->buffer[pSC->buffer_ptr], padding, SHA1_BUFFER_LEN - 8u - (size_t) pSC->buffer_ptr);
  }
  else
  {
    (void) memcpy(&pSC->buffer[pSC->buffer_ptr], padding, SHA1_BUFFER_LEN - (size_t) pSC->buffer_ptr);
    SHA1_count(pSC);
    (void) memset(&pSC->buffer, 0, SHA1_BUFFER_LEN - 8u);
  }

  dw_tmp = pSC->total_len * 8u;
#if (BYTE_ORDER == LITTLE_ENDIAN)
  // swapping bytes
  dw_tmp = ((dw_tmp & 0xFF00FF00u) >> 8u) | ((dw_tmp & 0x00FF00FFu) << 8u);
  // swapping words
  dw_tmp = ((dw_tmp & 0xFFFF0000u) >> 16u) | ((dw_tmp & 0x0000FFFFu) << 16u);
#endif

  p_dw = (U32 *)(pSC->buffer + (SHA1_BUFFER_LEN - 8u));
  *(p_dw + 0) = 0;
  *(p_dw + 1) = dw_tmp;
  SHA1_count(pSC);
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Calculates SHA1 hash for one 512-bits long chunk of data.
 * @param[in,out] pSC Pointer to SHA1_CONTEXT
 */
static void SHA1_count(SHA1_CONTEXT *pSC)
{
  U32 a, b, c, d, e, f, k, temp;
  register U16 ii;
#if (BYTE_ORDER == BIG_ENDIAN)
  U32 *buffer = (U32 *) pSC->buffer;
#else
  U32 buffer[16];
  U32 *p_dw = (U32 *) pSC->buffer;

  for (ii = 0u; ii < 16u; ii++)
  {
    U32 dw_tmp = *p_dw;

    p_dw++;

    // big-endianizing:
    // swapping bytes
    dw_tmp = ((dw_tmp & 0xFF00FF00u) >> 8u) | ((dw_tmp & 0x00FF00FFu) << 8u);
    // swapping words
    dw_tmp = ((dw_tmp & 0xFFFF0000u) >> 16u) | ((dw_tmp & 0x0000FFFFu) << 16u);
    buffer[ii] = dw_tmp;
  }

#endif

  a = pSC->hash[0];
  b = pSC->hash[1];
  c = pSC->hash[2];
  d = pSC->hash[3];
  e = pSC->hash[4];

  // slow but short code
  k = K1;

  for (ii = 0u; ii < 16u; ii++)
  {
    STEP_A(buffer[ii]);
  }

  for (ii = 16u; ii < 20u; ii++)
  {
    BUFFER(ii);
    STEP_A(buffer[ii & 0xFu]);
  }

  k = K2;

  for (ii = 20u; ii < 40u; ii++)
  {
    BUFFER(ii);
    STEP_B(buffer[ii & 0xFu]);
  }

  k = K3;

  for (ii = 40u; ii < 60u; ii++)
  {
    BUFFER(ii);
    STEP_C(buffer[ii & 0xFu]);
  }

  k = K4;

  for (ii = 60u; ii < 80u; ii++)
  {
    BUFFER(ii);
    STEP_D(buffer[ii & 0xFu]);
  }

  pSC->hash[0] += a;
  pSC->hash[1] += b;
  pSC->hash[2] += c;
  pSC->hash[3] += d;
  pSC->hash[4] += e;
}

