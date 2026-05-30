/**--------------------------------------------------------------------------
 * @file
 * @brief               Header for GLIB sqrt.
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              frantisek.kosta@skoda.cz
 * @updated             2.5.11-10.2.12
-----------------------------------------------------------------------------*/

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#ifndef __GLIB_MATH_SQRT_H__
#define __GLIB_MATH_SQRT_H__

#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
#if !defined(CPUTYPE_ST10)
#define msqrt_mac           msqrt
#endif

#define msqrt2(AfQrt_i32)     msqrt(AfQrt_i32, 14, 20000)
#define msqrt2_max(AfQrt_i32) msqrt_mac(AfQrt_i32, 14, 20000)

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
//Odmocnina - p�len� interval�:
I16 msqrt(I32 AfQrt_i32, I16 AnSteps, I16 AnMaxSqrt);

//Odmocnina - newtonova metoda:
//I16 msqrt_kunes(I32 AfQrt_i32);

//Odmocnina - p�len� interval� (ST10 MAC):
#if defined(CPUTYPE_ST10)
I16 msqrt_mac(I32 AfQrt_i32, I16 AnSteps, I16 AnMaxSqrt);
#endif


#endif  //__GLIB_MATH_SQRT_H__

