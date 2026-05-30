/**
 * @file
 * @brief               SHA256 implementation
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 2
 * @par "File:"         src/ec1_lib_glib_vrs00736/sha-256/sha256.h
 * @par "Charset:"      UTF-8
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef SHA256_H
#define SHA256_H

//---------------------------------------------------------------------------
// EC1 H1.1 System headers inclusions
//---------------------------------------------------------------------------

#include <limits.h>     // CHAR_BIT
#include <stdlib.h>     // size_t

//---------------------------------------------------------------------------
// EC1 H1.2 User headers inclusions
//---------------------------------------------------------------------------

#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

#define SHA256_HASH_WORDS        (8u)
#define SHA256_BUFFER_LEN       (16u)
#define SHA256_BUFFER_LEN_BYTE  ((SHA256_BUFFER_LEN * sizeof(U32)) * ((size_t) CHAR_BIT / 8u))
#define SHA256_DATA_LEN_BYTE     (8u)   // data length is stored as a 64-bit big endian word

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

/**
 * @brief SHA-256 context
 */
typedef struct
{
  U32 hash[SHA256_HASH_WORDS];
  U32 buffer[SHA256_BUFFER_LEN];
  U32 total_len;
  U32 buffer_ptr;
} SHA256_CONTEXT;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

/**
 * @brief Initializes SHA-256 context
 * @param[out] Pointer to SHA256_CONTEXT
 */
void SHA256_init(SHA256_CONTEXT *pSC);

/**
 * @brief Processes input data
 * @param[in,out] pSC   Pointer to SHA256_CONTEXT
 * @param[in]     pData Pointer to data
 * @param[in]     len   Length of data as a number of octets
 */
void SHA256_update(SHA256_CONTEXT *pSC, const void *pData, U32 len);

/**
 * @brief Finishes the SHA256 calculation.
 * @param[in,out] pSC Pointer to SHA256_CONTEXT
 */
void SHA256_finalize(SHA256_CONTEXT *pSC);

#endif

