/**
 * @file
 * @brief               SHA1 library - fast implementation (huge code!)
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

const U32 huge N_GLIB_SHA1_FAST_VERSION = Q_GLIB_GLOBAL_VERSION;

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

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
  *(p_dw + 0) = 0u;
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
#if (BYTE_ORDER == BIG_ENDIAN)
  U32 *buffer = (U32 *) pSC->buffer;
#else
  register U16 ii;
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

  // fast but large code
  k = K1;
  STEP_A(buffer[0x0]);
  STEP_A(buffer[0x1]);
  STEP_A(buffer[0x2]);
  STEP_A(buffer[0x3]);
  STEP_A(buffer[0x4]);
  STEP_A(buffer[0x5]);
  STEP_A(buffer[0x6]);
  STEP_A(buffer[0x7]);
  STEP_A(buffer[0x8]);
  STEP_A(buffer[0x9]);
  STEP_A(buffer[0xA]);
  STEP_A(buffer[0xB]);
  STEP_A(buffer[0xC]);
  STEP_A(buffer[0xD]);
  STEP_A(buffer[0xE]);
  STEP_A(buffer[0xF]);
  BUFFER(0x10u);
  STEP_A(buffer[0x0]);
  BUFFER(0x11u);
  STEP_A(buffer[0x1]);
  BUFFER(0x12u);
  STEP_A(buffer[0x2]);
  BUFFER(0x13u);
  STEP_A(buffer[0x3]);

  k = K2;
  BUFFER(0x14u);
  STEP_B(buffer[0x4]);
  BUFFER(0x15u);
  STEP_B(buffer[0x5]);
  BUFFER(0x16u);
  STEP_B(buffer[0x6]);
  BUFFER(0x17u);
  STEP_B(buffer[0x7]);
  BUFFER(0x18u);
  STEP_B(buffer[0x8]);
  BUFFER(0x19u);
  STEP_B(buffer[0x9]);
  BUFFER(0x1Au);
  STEP_B(buffer[0xA]);
  BUFFER(0x1Bu);
  STEP_B(buffer[0xB]);
  BUFFER(0x1Cu);
  STEP_B(buffer[0xC]);
  BUFFER(0x1Du);
  STEP_B(buffer[0xD]);
  BUFFER(0x1Eu);
  STEP_B(buffer[0xE]);
  BUFFER(0x1Fu);
  STEP_B(buffer[0xF]);
  BUFFER(0x20u);
  STEP_B(buffer[0x0]);
  BUFFER(0x21u);
  STEP_B(buffer[0x1]);
  BUFFER(0x22u);
  STEP_B(buffer[0x2]);
  BUFFER(0x23u);
  STEP_B(buffer[0x3]);
  BUFFER(0x24u);
  STEP_B(buffer[0x4]);
  BUFFER(0x25u);
  STEP_B(buffer[0x5]);
  BUFFER(0x26u);
  STEP_B(buffer[0x6]);
  BUFFER(0x27u);
  STEP_B(buffer[0x7]);

  k = K3;
  BUFFER(0x28u);
  STEP_C(buffer[0x8]);
  BUFFER(0x29u);
  STEP_C(buffer[0x9]);
  BUFFER(0x2Au);
  STEP_C(buffer[0xA]);
  BUFFER(0x2Bu);
  STEP_C(buffer[0xB]);
  BUFFER(0x2Cu);
  STEP_C(buffer[0xC]);
  BUFFER(0x2Du);
  STEP_C(buffer[0xD]);
  BUFFER(0x2Eu);
  STEP_C(buffer[0xE]);
  BUFFER(0x2Fu);
  STEP_C(buffer[0xF]);
  BUFFER(0x30u);
  STEP_C(buffer[0x0]);
  BUFFER(0x31u);
  STEP_C(buffer[0x1]);
  BUFFER(0x32u);
  STEP_C(buffer[0x2]);
  BUFFER(0x33u);
  STEP_C(buffer[0x3]);
  BUFFER(0x34u);
  STEP_C(buffer[0x4]);
  BUFFER(0x35u);
  STEP_C(buffer[0x5]);
  BUFFER(0x36u);
  STEP_C(buffer[0x6]);
  BUFFER(0x37u);
  STEP_C(buffer[0x7]);
  BUFFER(0x38u);
  STEP_C(buffer[0x8]);
  BUFFER(0x39u);
  STEP_C(buffer[0x9]);
  BUFFER(0x3Au);
  STEP_C(buffer[0xA]);
  BUFFER(0x3Bu);
  STEP_C(buffer[0xB]);

  k = K4;
  BUFFER(0x3Cu);
  STEP_D(buffer[0xC]);
  BUFFER(0x3Du);
  STEP_D(buffer[0xD]);
  BUFFER(0x3Eu);
  STEP_D(buffer[0xE]);
  BUFFER(0x3Fu);
  STEP_D(buffer[0xF]);
  BUFFER(0x40u);
  STEP_D(buffer[0x0]);
  BUFFER(0x41u);
  STEP_D(buffer[0x1]);
  BUFFER(0x42u);
  STEP_D(buffer[0x2]);
  BUFFER(0x43u);
  STEP_D(buffer[0x3]);
  BUFFER(0x44u);
  STEP_D(buffer[0x4]);
  BUFFER(0x45u);
  STEP_D(buffer[0x5]);
  BUFFER(0x46u);
  STEP_D(buffer[0x6]);
  BUFFER(0x47u);
  STEP_D(buffer[0x7]);
  BUFFER(0x48u);
  STEP_D(buffer[0x8]);
  BUFFER(0x49u);
  STEP_D(buffer[0x9]);
  BUFFER(0x4Au);
  STEP_D(buffer[0xA]);
  BUFFER(0x4Bu);
  STEP_D(buffer[0xB]);
  BUFFER(0x4Cu);
  STEP_D(buffer[0xC]);
  BUFFER(0x4Du);
  STEP_D(buffer[0xD]);
  BUFFER(0x4Eu);
  STEP_D(buffer[0xE]);
  BUFFER(0x4Fu);
  STEP_D(buffer[0xF]);

  pSC->hash[0] += a;
  pSC->hash[1] += b;
  pSC->hash[2] += c;
  pSC->hash[3] += d;
  pSC->hash[4] += e;
}

