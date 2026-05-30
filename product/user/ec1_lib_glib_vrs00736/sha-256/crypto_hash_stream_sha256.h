/**
 * @file
 * @brief               SHA256 library - stream interface wrapper - header file
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         crypto_hash_stream_sha256.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jiri.dobry@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef CRYPTO_HASH_STREAM_SHA256_H
#define CRYPTO_HASH_STREAM_SHA256_H

#include "ec1_lib_types_vrs00715.h"
#include "crypto_hashblocks_sha256.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

#define SHA1_HASH_WORDS (5u)
#define SHA1_BUFFER_LEN (64u)
#define CRYPTO_HASH_SHA256_BYTES 32

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

/**
 * @brief SHA1 context
 */
typedef struct
{
  U8  hash[CRYPTO_HASH_SHA256_BYTES];
  U8  buffer[CRYPTO_HASHBLOCKS_SHA256_BLOCKBYTES];
  U32 total_len;
  U32 buffer_ptr;
} SHA256_CONTEXT;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

extern const U32 huge N_GLIB_SHA256_VERSION;

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
void crypto_hash_sha256_init(SHA256_CONTEXT *pSC);
void crypto_hash_sha256_update(SHA256_CONTEXT *pSC, const U8 *pData, U32 len);
U8 *crypto_hash_sha256_finalize(SHA256_CONTEXT *pSC);

#endif // CRYPTO_HASH_STREAM_SHA256_H
