/**
 * @file
 * @brief              Header for GLIB F32 math functions.
 * @par "Archive:"     EC1_LIB_GLIB_VRS00736
 * @par "Standard:"    SM-TU-07P, rev. 2
 * @par "File:"        math\f32\math_f32.h
 * @par "Charset:"     UTF-8
 * @par "Copyright:"   Skoda Electric, a.s.
 * @author             david.simandl@skoda.cz
 */

//--------------------------------------------------------------------------------------------------
// EC1 H1 Anti-multiple include protection
//--------------------------------------------------------------------------------------------------

#ifndef GLIB_MATH_F32_H_
#define GLIB_MATH_F32_H_

#if defined(CPUTYPE_F28x)
#include <math.h>
#elif defined(CPUTYPE_ARM_R) // ARM Cortex-R4, R5, R7
#include <math.h>
#include "math_sin_f32.h"
#include "math_atan_f32.h"
// Pozor, pri pouziti funkci mSinf, mCosf na ARM je nutne na prelozit modul math_sin_f32_arm.c
// Pri pouziti funkce mAtan2f je nutne prelozit modul math_atan_f32_arm.S
#elif defined(CPUTYPE_PC32)  // Matlab
#include <math.h>
#elif defined(CPUTYPE_ST10)
#error Procesor nema float!
#else
#error Neni definovan typ procesoru
#endif

//--------------------------------------------------------------------------------------------------
// EC1 H2 Global symbolic constant definitions
//--------------------------------------------------------------------------------------------------

// Pozor, konstanty jsou definovany jako F64, pri pouziti v F32 vypoctech je nutne explicitne pretypovat na F32, jinak prekladac pouzije F64 vypocet
#define N_E         2.7182818284590452354
#define N_LOG2E     1.4426950408889634074
#define N_LOG10E    0.43429448190325182765
#define N_LN2       0.693147180559945309417
#define N_LN10      2.30258509299404568402
#define N_PI        3.14159265358979323846
#define N_2PI       (N_PI * 2.0)
#define N_PI_2      1.57079632679489661923
#define N_PI_4      0.78539816339744830962
#define N_3PI_4     2.3561944901923448370E0
#define N_SQRTPI    1.77245385090551602792981
#define N_1_PI      0.31830988618379067154
#define N_2_PI      0.63661977236758134308
#define N_2_SQRTPI  1.12837916709551257390
#define N_SQRT2     1.41421356237309504880
#define N_SQRT2_2   0.70710678118654752440
#define N_LN2LO     1.9082149292705877000E-10
#define N_LN2HI     6.9314718036912381649E-1
#define N_SQRT3     1.73205080756887719000
#define N_INVLN10   0.43429448190325182765   // (1 / log(10))
#define N_LOG2_E    N_LN2
#define N_INVLN2    1.4426950408889633870E0  // (1 / log(2))

// Powers of two 2^x:
#define Q_PW2_0     0
#define Q_PW2_1     1
#define Q_PW2_2     2
#define Q_PW2_3     3
#define Q_PW2_4     4
#define Q_PW2_5     5
#define Q_PW2_6     6
#define Q_PW2_7     7
#define Q_PW2_8     8
#define Q_PW2_9     9
#define Q_PW2_10    10
#define Q_PW2_11    11
#define Q_PW2_12    12
#define Q_PW2_13    13
#define Q_PW2_14    14
#define Q_PW2_15    15
#define Q_PW2_16    16
#define Q_PW2_17    17
#define Q_PW2_18    18
#define Q_PW2_19    19
#define Q_PW2_20    20
#define Q_PW2_21    21
#define Q_PW2_22    22
#define Q_PW2_23    23
#define Q_PW2_24    24
#define Q_PW2_25    25
#define Q_PW2_26    26
#define Q_PW2_27    27
#define Q_PW2_28    28
#define Q_PW2_29    29
#define Q_PW2_30    30
#define Q_PW2_31    31
#define Q_PW2_32    32

// Norming constants 2^x, float to normed fixed point:
#define Q_Q0        (1U  << Q_PW2_0)    // 2^0
#define Q_Q1        (1U  << Q_PW2_1)    // 2^1
#define Q_Q2        (1U  << Q_PW2_2)    // 2^2
#define Q_Q3        (1U  << Q_PW2_3)    // 2^3
#define Q_Q4        (1U  << Q_PW2_4)    // 2^4
#define Q_Q5        (1U  << Q_PW2_5)    // 2^5
#define Q_Q6        (1U  << Q_PW2_6)    // 2^6
#define Q_Q7        (1U  << Q_PW2_7)    // 2^7
#define Q_Q8        (1U  << Q_PW2_8)    // 2^8
#define Q_Q9        (1U  << Q_PW2_9)    // 2^9
#define Q_Q10       (1U  << Q_PW2_10)   // 2^10
#define Q_Q11       (1U  << Q_PW2_11)   // 2^11
#define Q_Q12       (1U  << Q_PW2_12)   // 2^12
#define Q_Q13       (1U  << Q_PW2_13)   // 2^13
#define Q_Q14       (1U  << Q_PW2_14)   // 2^14
#define Q_Q15       (1U  << Q_PW2_15)   // 2^15
#define Q_Q16       (1LU << Q_PW2_16)   // 2^16 (16Q16)
#define Q_Q17       (1LU << Q_PW2_17)   // 2^17 (15Q17)
#define Q_Q18       (1LU << Q_PW2_18)   // 2^18 (14Q18)
#define Q_Q19       (1LU << Q_PW2_19)   // 2^19 (13Q19)
#define Q_Q20       (1LU << Q_PW2_20)   // 2^20 (12Q20)
#define Q_Q21       (1LU << Q_PW2_21)   // 2^21 (11Q21)
#define Q_Q22       (1LU << Q_PW2_22)   // 2^22 (10Q22)
#define Q_Q23       (1LU << Q_PW2_23)   // 2^23 (9Q23)
#define Q_Q24       (1LU << Q_PW2_24)   // 2^24 (8Q24)
#define Q_Q25       (1LU << Q_PW2_25)   // 2^25 (7Q25)
#define Q_Q26       (1LU << Q_PW2_26)   // 2^26 (6Q26)
#define Q_Q27       (1LU << Q_PW2_27)   // 2^27 (5Q27)
#define Q_Q28       (1LU << Q_PW2_28)   // 2^28 (4Q28)
#define Q_Q29       (1LU << Q_PW2_29)   // 2^29 (3Q29)
#define Q_Q30       (1LU << Q_PW2_30)   // 2^30 (2Q30)
#define Q_Q31       (1LU << Q_PW2_31)   // 2^31 (1Q31)
#define Q_Q32       (1LU << Q_PW2_32)   // 2^32 (0Q32)

// Inverse norming constants 1/2^x, normed fixed point to float:
// Pozor - jedna se o F64 konstanty
#define Q_INVQ0     (1.0 / (F64)Q_Q0)
#define Q_INVQ1     (1.0 / (F64)Q_Q1)
#define Q_INVQ2     (1.0 / (F64)Q_Q2)
#define Q_INVQ3     (1.0 / (F64)Q_Q3)
#define Q_INVQ4     (1.0 / (F64)Q_Q4)
#define Q_INVQ5     (1.0 / (F64)Q_Q5)
#define Q_INVQ6     (1.0 / (F64)Q_Q6)
#define Q_INVQ7     (1.0 / (F64)Q_Q7)
#define Q_INVQ8     (1.0 / (F64)Q_Q8)
#define Q_INVQ9     (1.0 / (F64)Q_Q9)
#define Q_INVQ10    (1.0 / (F64)Q_Q10)
#define Q_INVQ11    (1.0 / (F64)Q_Q11)
#define Q_INVQ12    (1.0 / (F64)Q_Q12)
#define Q_INVQ13    (1.0 / (F64)Q_Q13)
#define Q_INVQ14    (1.0 / (F64)Q_Q14)
#define Q_INVQ15    (1.0 / (F64)Q_Q15)
#define Q_INVQ16    (1.0 / (F64)Q_Q16)
#define Q_INVQ17    (1.0 / (F64)Q_Q17)
#define Q_INVQ18    (1.0 / (F64)Q_Q18)
#define Q_INVQ19    (1.0 / (F64)Q_Q19)
#define Q_INVQ20    (1.0 / (F64)Q_Q20)
#define Q_INVQ21    (1.0 / (F64)Q_Q21)
#define Q_INVQ22    (1.0 / (F64)Q_Q22)
#define Q_INVQ23    (1.0 / (F64)Q_Q23)
#define Q_INVQ24    (1.0 / (F64)Q_Q24)
#define Q_INVQ25    (1.0 / (F64)Q_Q25)
#define Q_INVQ26    (1.0 / (F64)Q_Q26)
#define Q_INVQ27    (1.0 / (F64)Q_Q27)
#define Q_INVQ28    (1.0 / (F64)Q_Q28)
#define Q_INVQ29    (1.0 / (F64)Q_Q29)
#define Q_INVQ30    (1.0 / (F64)Q_Q30)
#define Q_INVQ31    (1.0 / (F64)Q_Q31)
#define Q_INVQ32    (1.0 / (F64)Q_Q32)

// Masks to set bit:
#define Q_S0        0x00000001
#define Q_S1        0x00000002
#define Q_S2        0x00000004
#define Q_S3        0x00000008
#define Q_S4        0x00000010
#define Q_S5        0x00000020
#define Q_S6        0x00000040
#define Q_S7        0x00000080
#define Q_S8        0x00000100
#define Q_S9        0x00000200
#define Q_S10       0x00000400
#define Q_S11       0x00000800
#define Q_S12       0x00001000
#define Q_S13       0x00002000
#define Q_S14       0x00004000
#define Q_S15       0x00008000
#define Q_S16       0x00010000
#define Q_S17       0x00020000
#define Q_S18       0x00040000
#define Q_S19       0x00080000
#define Q_S20       0x00100000
#define Q_S21       0x00200000
#define Q_S22       0x00400000
#define Q_S23       0x00800000
#define Q_S24       0x01000000
#define Q_S25       0x02000000
#define Q_S26       0x04000000
#define Q_S27       0x08000000
#define Q_S28       0x10000000
#define Q_S29       0x20000000
#define Q_S30       0x40000000
#define Q_S31       0x80000000

//#define N_PI_Q13      8192                // pi in Q13 (Thb=pi)

//--------------------------------------------------------------------------------------------------
// EC1 H3 Global parameterized macro definitions
//--------------------------------------------------------------------------------------------------

#if defined(CPUTYPE_F28x)
#define mSinf(x)                  sin(x)
#define mCosf(x)                  cos(x)
#define mSincosf(x,sinX,cosX)     sincos(x,sinX,cosX)
#define mAtan2f(y,x)              atan2(y,x)
#define mSqrtf(x)                 sqrt(x)
#define mFabsf(x)                 abs(x)   //??
#elif defined(CPUTYPE_ARM_R) // ARM Cortex-R4, R5, R7
#define mSinf(x)                  selc_sin_f32(x)
#define mCosf(x)                  selc_cos_f32(x)
#define mSincosf(x,sinX,cosX)     selc_sincos_f32(x,sinX,cosX)
#define mAtan2f(y,x)              selc_atan2_f32(y,x)
#define mSqrtf(x)                 sqrtf(x)
#define mFabsf(x)                 fabsf(x)
#elif defined(CPUTYPE_PC32)  // Matlab a Vectorcast
#define mSinf(x)                  sinf(x)              // Mozna by bylo lepsi na PC pouzivat selc_sin_f32(x), aby jsme pracovali se stejnou presnosti vypoctu sin
#define mCosf(x)                  cosf(x)
#define mSincosf(x,sinX,cosX)     sincosf(x,sinX,cosX) //? Problem - predpokladam, ze to neni ANSI C funkce, lze pouzit selc_sincos_f32(x,sinX,cosX)
#define mAtan2f(y,x)              atan2f(y,x)
#define mSqrtf(x)                 sqrtf(x)
#define mFabsf(x)                 fabsf(x)
// TODO pro PC32 jen odhaduji jak se maji funkce jmenovat, dopsat!
#else
#error Neni definovan typ procesoru
#endif

//--------------------------------------------------------------------------------------------------
// EC1 H4 Global type definitions
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 H5 Global variable declarations
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 H6 Global inline function definitions
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 H7 Global function complete prototypes
//--------------------------------------------------------------------------------------------------

#endif // GLIB_MATH_F32_H_
