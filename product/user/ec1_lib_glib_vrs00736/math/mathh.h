/**--------------------------------------------------------------------------
 * @file
 * @brief               Header for GLIB math functions.
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              frantisek.kosta@skoda.cz
 * @updated             2.5.11-29.2.12
-----------------------------------------------------------------------------*/

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#ifndef __GLIB_MATHH_H__
#define __GLIB_MATHH_H__

#include "ec1_lib_types_vrs00715.h"
#include "math_atan.h"
#include "math_sin.h"
#include "math_sqrt.h"
#include "math_sqrt_tab.h"


//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
// Mathematical constants
#define Q_PI                 3142                // PI [1000]
#define Q_PI_F32             3.141593f           // PI [F32]
#define Q_PI_F64             3.141592653589793   // PI [F64]

#define Q_ANGLE_90           0x4000              // PI/2 [Q15]
#define Q_ANGLE_120          0x5555              // 2PI/3 [Q15]
#define Q_ANGLE_180          0x8000              // PI [Q15]
#define Q_ANGLE_270          (-0x4000)           // 3/2 PI [Q15]

#define Q_AG_CONST           982                 // Gravitacni zrychleni [0.01 m/s2]
#define Q_G_CONST            981                 // Tihove zrychleni [0.01 m/s2]

// Normalization:
#define Q1_SHIFT             1                   //Shiftovaci konstanta Q1 (2)
#define Q1                   (1 << Q1_SHIFT)     //Normovaci konstanta Q1 (2)
#define Q2_SHIFT             2                   //Shiftovaci konstanta Q2 (4)
#define Q2                   (1 << Q2_SHIFT)     //Normovaci konstanta Q2 (4)
#define Q3_SHIFT             3                   //Shiftovaci konstanta Q3 (8)
#define Q3                   (1 << Q3_SHIFT)     //Normovaci konstanta Q3 (8)
#define Q4_SHIFT             4                   //Shiftovaci konstanta Q4 (16)
#define Q4                   (1 << Q4_SHIFT)     //Normovaci konstanta Q4 (16)
#define Q5_SHIFT             5                   //Shiftovaci konstanta Q5 (32)
#define Q5                   (1 << Q5_SHIFT)     //Normovaci konstanta Q5 (32)
#define Q6_SHIFT             6                   //Shiftovaci konstanta Q6 (64)
#define Q6                   (1 << Q6_SHIFT)     //Normovaci konstanta Q6 (64)
#define Q7_SHIFT             7                   //Shiftovaci konstanta Q7 (128)
#define Q7                   (1 << Q7_SHIFT)     //Normovaci konstanta Q7 (128)
#define Q8_SHIFT             8                   //Shiftovaci konstanta Q8 (256)
#define Q8                   (1 << Q8_SHIFT)     //Normovaci konstanta Q8 (256)
#define Q9_SHIFT             9                   //Shiftovaci konstanta Q9 (512)
#define Q9                   (1 << Q9_SHIFT)     //Normovaci konstanta Q9 (512)
#define Q10_SHIFT            10                  //Shiftovaci konstanta Q10 (1024)
#define Q10                  (1 << Q10_SHIFT)    //Normovaci konstanta Q10 (1024)
#define Q11_SHIFT            11                  //Shiftovaci konstanta Q11 (2048)
#define Q11                  (1 << Q11_SHIFT)    //Normovaci konstanta Q11 (2048)
#define Q12_SHIFT            12                  //Shiftovaci konstanta Q12 (4096)
#define Q12                  (1 << Q12_SHIFT)    //Normovaci konstanta Q12 (4096)
#define Q13_SHIFT            13                  //Shiftovaci konstanta Q13 (8192)
#define Q13                  (1 << Q13_SHIFT)    //Normovaci konstanta Q13 (8192)
#define Q14_SHIFT            14                  //Shiftovaci konstanta Q14 (16384)
#define Q14                  (1 << Q14_SHIFT)    //Normovaci konstanta Q14 (16384)
#define Q15_SHIFT            15                  //Shiftovaci konstanta Q15 (32768)
#define Q15                  (1 << Q15_SHIFT)    //Normovaci konstanta Q15 (32768)
#define Q16_SHIFT            16                  //Shiftovaci konstanta Q16 (65536)
#define Q16                  (1L << Q16_SHIFT)   //Normovaci konstanta Q16 (65536)
#define Q17_SHIFT            17                  //Shiftovaci konstanta Q17 (131072)
#define Q17                  (1L << Q17_SHIFT)   //Normovaci konstanta Q17 (131072)
#define Q18_SHIFT            18                  //Shiftovaci konstanta Q18 (262144)
#define Q18                  (1L << Q18_SHIFT)   //Normovaci konstanta Q18 (262144)
#define Q19_SHIFT            19                  //Shiftovaci konstanta Q19 (524288)
#define Q19                  (1L << Q19_SHIFT)   //Normovaci konstanta Q19 (524288)
#define Q20_SHIFT            20                  //Shiftovaci konstanta Q20 (1048576)
#define Q20                  (1L << Q20_SHIFT)   //Normovaci konstanta Q20 (1048576)
#define Q21_SHIFT            21                  //Shiftovaci konstanta Q21 (2097152)
#define Q21                  (1L << Q21_SHIFT)   //Normovaci konstanta Q21 (2097152)
#define Q22_SHIFT            22                  //Shiftovaci konstanta Q22 (4194304)
#define Q22                  (1L << Q22_SHIFT)   //Normovaci konstanta Q22 (4194304)
#define Q23_SHIFT            23                  //Shiftovaci konstanta Q23 (8388608)
#define Q23                  (1L << Q23_SHIFT)   //Normovaci konstanta Q23 (8388608)
#define Q24_SHIFT            24                  //Shiftovaci konstanta Q24 (16777216)
#define Q24                  (1L << Q24_SHIFT)   //Normovaci konstanta Q24 (16777216)
#define Q25_SHIFT            25                  //Shiftovaci konstanta Q25 (33554432)
#define Q25                  (1L << Q25_SHIFT)   //Normovaci konstanta Q25 (33554432)
#define Q26_SHIFT            26                  //Shiftovaci konstanta Q26 (67108864)
#define Q26                  (1L << Q26_SHIFT)   //Normovaci konstanta Q26 (67108864)
#define Q27_SHIFT            27                  //Shiftovaci konstanta Q27 (134217728)
#define Q27                  (1L << Q27_SHIFT)   //Normovaci konstanta Q27 (134217728)
#define Q28_SHIFT            28                  //Shiftovaci konstanta Q28 (268435456)
#define Q28                  (1L << Q28_SHIFT)   //Normovaci konstanta Q28 (268435456)
#define Q29_SHIFT            29                  //Shiftovaci konstanta Q29 (536870912)
#define Q29                  (1L << Q29_SHIFT)   //Normovaci konstanta Q29 (536870912)
#define Q30_SHIFT            30                  //Shiftovaci konstanta Q30 (1073741824)
#define Q30                  (1L << Q30_SHIFT)   //Normovaci konstanta Q30 (1073741824)
#define Q31_SHIFT            31                  //Shiftovaci konstanta Q31 (2147483648)
#define Q31                  (1L << Q31_SHIFT)   //Normovaci konstanta Q31 (2147483648)

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
// Standard math operations with cast:
#define mull2(x1,x2)         (I32)((I32)((I16)(x1)) * ((I16)(x2)))
#define mullu2(x1,x2)        (U32)((U32)((U16)(x1)) * ((U16)(x2)))
#define divl2(y,x)           (I16)(((I32)(y)) / ((I16)(x)))
#define divul2(y,x)          (U16)(((U32)(y)) / ((U16)(x)))
#define modl2(y,x)           (I16)(((I32)(y)) % ((I16)(x)))
#define modul2(y,x)          (U16)(((U32)(y)) % ((U16)(x)))
#define dmull2(x1,x2,y)      (I16)(((I32)((I16)(x1)) * ((I16)(x2))) / ((I16)(y)))
#define dmullu2(x1,x2,y)     (U16)(((U32)((U16)(x1)) * ((U16)(x2))) / ((U16)(y)))

// Absolute value
#if defined(CPUTYPE_ARM_R)
static inline I16 mabs(I16 AnVal)
{
  return ((AnVal < 0) ? -AnVal : AnVal);
}
static inline I32 mlabs(I32 AnVal)
{
  return ((AnVal < 0) ? -AnVal : AnVal);
}
static inline F32 Fabs(F32 AnVal)
{
  return ((AnVal < 0) ? -AnVal : AnVal);
}
#else
#define mabs(wX)           (((wX)  < 0) ? -(wX)  : (wX))
#define mlabs(dwX)         (((dwX) < 0) ? -(dwX) : (dwX))
#define Fabs(FX)           (((FX)  < 0) ? -(FX)  : (FX))
#endif

// Moving Average Filters:
#define M_FILTER_MOV_AVRG(AnValFil, AnValNew, AnFilter, AnSuma_i32) \
{ \
  AnSuma_i32 += (AnValNew); \
  AnValFil    = divl2(AnSuma_i32, (AnFilter)); \
  AnSuma_i32 -= AnValFil; \
}

#define M_FILTER_MOV_AVRG_SHIFT(AnValFil, AnValNew, AnFilter, AnSuma_i32) \
{ \
  AnSuma_i32 += (AnValNew); \
  AnValFil   =  (I16)(AnSuma_i32 >> (AnFilter)); \
  AnSuma_i32 -= AnValFil; \
}

// Value limitation:
#define M_LIMIT(AnVal, AnMax, AnMin) \
{ \
  if(AnVal > (AnMax)) \
  { AnVal = (AnMax); } \
  else if(AnVal < (AnMin)) \
  { AnVal = (AnMin); } \
  else \
  { AnVal =(AnVal);} \
}

// Minimum and maximum:
#define M_MIN(AnVal1, AnVal2)     (((AnVal1) < (AnVal2)) ? (AnVal1) : (AnVal2))
#define M_MAX(AnVal1, AnVal2)     (((AnVal1) > (AnVal2)) ? (AnVal1) : (AnVal2))

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
#define NORM_X               Q12                 // Standard calculations for regulation

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------


#endif  //__GLIB_MATHH_H__

