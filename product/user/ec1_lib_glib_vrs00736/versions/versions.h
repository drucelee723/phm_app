/**
 * @file
 * @brief               Functions related to SW version information
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         versions.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#ifndef VERSIONS_H
#define VERSIONS_H

#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

extern const U32  N_GLIB_VERSIONS_VERSION;

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

U32   versionPack(const char *sVersion);
U32   versionPack2(const char *sVersion);
char *versionUnpack(U32 packedVersion, char *sVersion, U16 size);
char *versionUnpack2(U32 packedVersion, char *sVersion, Bool includeSuffix);
U32   versionCAPack(const char *sCA);
char *versionCAUnpack(U32 ident, char *sCA);
U16   datePack(const char *sDate);
char *dateUnpack(U16 pckDate, char *sDate);
void swVersionUnPack(U32 An, char *As);

#endif

