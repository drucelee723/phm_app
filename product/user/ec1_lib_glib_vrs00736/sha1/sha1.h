/**
 * @file
 * @brief               SHA1 library - header file
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         sha1.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef SHA1_H
#define SHA1_H

#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

#define SHA1_HASH_WORDS (5u)
#define SHA1_BUFFER_LEN (64u)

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
  U32 hash[SHA1_HASH_WORDS];
  U8  buffer[SHA1_BUFFER_LEN];
  U32 total_len;
  U32 buffer_ptr;
} SHA1_CONTEXT;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

extern const U32 huge N_GLIB_SHA1_FAST_VERSION;
extern const U32 huge N_GLIB_SHA1_SLOW_VERSION;

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
void SHA1_init(SHA1_CONTEXT *pSC);
void SHA1_update(SHA1_CONTEXT *pSC, const U8 *pData, U32 len);
void SHA1_finalize(SHA1_CONTEXT *pSC);

#endif

