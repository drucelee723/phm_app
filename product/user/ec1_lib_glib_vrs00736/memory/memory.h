/**--------------------------------------------------------------------------
 * @file
 * @brief               Header for GLIB memory functions.
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              frantisek.kosta@skoda.cz
 * @updated             14.4.11
-----------------------------------------------------------------------------*/

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#ifndef __GLIB_MEMORY_H__
#define __GLIB_MEMORY_H__

#include <string.h>

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
// Memory movement functions compatibility:
#define memcopy(s1,s2,n)     memcpy(s1,s2,n)
#define fmemcopy(s1,s2,n)    fmemcpy(s1,s2,n)
#define hmemcopy(s1,s2,n)    hmemcpy(s1,s2,n)
#define xmemcopy(s1,s2,n)    xmemcpy(s1,s2,n)
#define setmem(s,n,val)      memset(s,val,n)
#define fsetmem(s,n,val)     fmemset(s,val,n)
#define hsetmem(s,n,val)     hmemset(s,val,n)
#define xsetmem(s,n,val)     xmemset(s,val,n)

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------
/**
 * @brief  Auxiliary function for byte swapping within U16
 * @returns Word with swapped bytes according to parameter of the function.
 */
#if !defined(CPUTYPE_ARM_R) /* ARM Cortex-R4, R5, R7 */ || defined(LINK)
static inline U16 swapU16(U16 var)
{
  U16 ret;
  *((U8 *)&ret)     = *((U8 *)&var + 1);
  *((U8 *)&ret + 1) = *((U8 *)&var);

  return ret;
}
#else
static inline U16 swapU16(U16 var)
{
  register U16 ret;
#ifdef LINK                               ///<for testing in Pclint
  ret = var;
#else
  __asm__ __volatile__ ("rev16 %0, %1" : "=r" (ret) : "r" (var));
#endif

  return ret;
}
#endif

/**
 * @brief  Auxiliary function for byte swapping within U32
 * @returns DWord with swapped bytes according to parameter of the function.
 */
#if !defined(CPUTYPE_ARM_R) /* ARM Cortex-R4, R5, R7 */ || defined(LINK)
static inline U32 swapU32(U32 var)
{
  U32 ret;
  U8 *pSrc = (U8*)&var;
  U8 *pDst = ((U8*)&ret) + 3;

  *pDst-- = *pSrc++;
  *pDst-- = *pSrc++;
  *pDst-- = *pSrc++;
  *pDst   = *pSrc;

  return ret;
}
#else
inline U32 swapU32 (U32 var)
{
  register U32 ret;
  __asm__ __volatile__ ("rev %0, %1" : "=r" (ret) : "r" (var));
  return ret;
}

/**
 * @brief  Auxiliary function for mirror bits in U32
 * @returns DWord with swapped bytes according to parameter of the function.
 * for (i = 0; i < 32; i++) retBit[i] = varBit[31–i]
 * @note must be compiled as "thumb" code.
 */
inline U32 mirrorU32 (U32 var)
{
  register U32 ret;
#ifdef LINK                               ///<for testing in Pclint
  ret = 0;
#else
  __asm__ __volatile__ ("rbit %0, %1" : "=r" (ret) : "r" (var));
#endif
  return ret;
}
#endif

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------


#endif  //__GLIB_MEMORY_H__

