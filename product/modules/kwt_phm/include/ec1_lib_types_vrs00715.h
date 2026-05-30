/**
* @file 			        ec1_lib_types_vrs00715.h
* @date 			        19-08-07
* @version			      1.0.0
* @par "Copyright:"   KingWay
* @par "Archive:"	    wind_tcm
* @par "Charset:"	    UTF-8
* @author			        jules.hu@jskwt.com
* @brief			        type definitions
* @details			      type definitions
*/

//--------------------------------------------------------------------------------------------------
// EC1 H1 Anti-multiple include protection
//--------------------------------------------------------------------------------------------------

#ifndef EC1_LIB_TYPES_VRS00715_H
#define EC1_LIB_TYPES_VRS00715_H

//--------------------------------------------------------------------------------------------------
// EC1 H4 Global type definitions
//--------------------------------------------------------------------------------------------------

#include <limits.h>


#include <stdbool.h>

typedef   signed       char   ILEAST;
typedef unsigned       char   ULEAST;

typedef unsigned       char   U8;       /**< Unsigned, 8-bits wide number */
typedef   signed       char   I8;       /**< Signed, 8-bits wide number */
typedef unsigned       short  U16;      /**< Unsigned, 16-bits wide number */
typedef                short  I16;      /**< Signed, 16-bits wide number */
typedef unsigned       int    U32;      /**< Unsigned, 32-bits wide number */
typedef                int    I32;      /**< Signed, 32-bits wide number */
typedef unsigned long  long   U64;      /**< Unsigned, 64-bits wide number */
typedef          long  long   I64;      /**< Signed, 64-bits wide number */
typedef                float  F32;      /**< IEEE 754 single precision floating point number */
typedef          long  double F64;      /**< IEEE 754 double precision floating point number */

#define Bool  bool
#define True  true
#define False false


//--------------------------------------------------------------------------------------------------
// EC1 H2 Global symbolic constant definitions
//--------------------------------------------------------------------------------------------------
#ifndef LITTLE_ENDIAN
#  define LITTLE_ENDIAN (0x3412u)
#endif
#ifndef BIG_ENDIAN
#  define BIG_ENDIAN    (0x1234u)
#endif


#ifndef BYTE_ORDER
#  define BYTE_ORDER    LITTLE_ENDIAN
#endif


#define I8_MAX          ((ILEAST) 0x7F)                 /**< Maximal value of I8 */
#define I8_MIN          (-I8_MAX - 1)                   /**< Minimal value of I8 */
#define I8_MIN_SAFE     (-I8_MAX)                       /**< Minimal value of I8 which can be safely negated without getting into numerical problems. */
#define U8_MAX          (((U16) I8_MAX * 2u) + 1u)      /**< Maximal value of U8 */

#define I16_MAX         ((I16) 0x7FFF)                  /**< Maximal value of I16 */
#define I16_MIN         (-I16_MAX - 1)                  /**< Minimal value of I16 */
#define I16_MIN_SAFE    (-I16_MAX)                      /**< Minimal value of I16 which can be safely negated without getting into numerical problems. */
#define U16_MAX         (((U16) I16_MAX * 2u) + 1u)     /**< Maximal value of U16 */

#define I32_MAX         ((I32) 0x7FFFFFFF)              /**< Maximal value of I32 */
#define I32_MIN         (-I32_MAX - 1L)                 /**< Minimal value of I32 */
#define I32_MIN_SAFE    (-I32_MAX)                      /**< Minimal value of I32 which can be safely negated without getting into numerical problems. */
#define U32_MAX         (((U32) I32_MAX * 2u) + 1u)     /**< Maximal value of U32 */

#define I64_MAX         ((I64) 0x7FFFFFFFFFFFFFFF)      /**< Maximal value of I64 */
#define I64_MIN         (-I64_MAX - 1)                  /**< Minimal value of I64 */
#define I64_MIN_SAFE    (-I64_MAX)                      /**< Minimal value of I64 which can be safely negated without getting into numerical problems. */
#define U64_MAX         (((U64) I64_MAX * 2u) + 1u)     /**< Maximal value of U64 */

#  define PACKED_TYPEDEF    __attribute__ ((packed))
#  define PACKED_           __attribute__ ((aligned (1)))           /**< __attribute__((packed)) */
#  define ROOT_                                                     /**< Must be resolved by linker script; also consider a usage of --no_remove IAR linker switch. */
#  define NOINIT_           __attribute__ ((section(".noinit")))    /**< Must be tested. */
#  define IRQ               __attribute__ ((interrupt("IRQ")))
#  define FIQ               __attribute__ ((interrupt("FIQ")))
#  define FORCED_INLINE     __attribute__ ((always_inline))          /**< Function attribute to force the linker to insert this function as the inline one */
#  define DEPRECATED        __attribute__ ((deprecated))             /**< The deprecated attribute results in a warning if the type or function or variable is used anywhere in the source file. */

//--------------------------------------------------------------------------------------------------
// EC1 H3 Global parameterized macro definitions
//--------------------------------------------------------------------------------------------------

/**
 * @brief Returns the size of an object as a number of 8-bit bytes.
 */
#define sizeofBytes(x) (sizeof(x) * ((size_t) CHAR_BIT / 8u))

/**
 * @brief Returns the size of an object as a number of 16-bit bytes.
 */
#define sizeofWords(x) (sizeof(x) / (16u / (size_t) CHAR_BIT))

/**
 * @brief For given size of object in 8-bit bytes, returns the corresponding size as a
 *        number of platform dependent bytes.
 */
#define byte2sizeof(x) ((x) / ((size_t) CHAR_BIT / 8u))

//--------------------------------------------------------------------------------------------------
// EC1 H5 Global variable declarations
//--------------------------------------------------------------------------------------------------
#define STR_END     '\0'

#define SWAP_U16( word)            (U16)(((word  & 0x00ff    )<< 8u) |((word  & 0xff00)    >>8u))
#define SWAP_U32_WORD(dword)       (U32)(((dword & 0x0000ffff)<<16u) |((dword & 0xffff0000)>>16u))
#define SWAP_U32_BYTE(dword)       (U32)(((dword & 0x000000ff)<<24u) |((dword & 0x0000ff00)<<8u) | ((dword & 0x00ff0000)>>8u) | ((dword & 0xff000000)>>24u))

#define GetLoWord(dword)           (U16)(dword & 0x0000ffff)
#define GetHiWord(dword)           (U16)((dword>>16u) & 0x0000ffff)

#define COMB_U16(Lo_U16,Hi_U16)    (U16)(((Hi_U16 & 0x00ff) << 8) | (Lo_U16 & 0x00ff))
#define COMB_U32(Lo_U16,Hi_U16)    (((U32)Lo_U16) | ((U32)Hi_U16 << 16U))

typedef union
{
  F32 f;
  U32 i;
}UN_F32_U32;

typedef struct
{
  U16 nU16_Hi;
  U16 nU16_Lo;
}ST_U32;

typedef union
{
  ST_U32 part;
  U32    all;
}UN_U32;

//--------------------------------------------------------------------------------------------------
// EC1 H6 Global inline function definitions
//--------------------------------------------------------------------------------------------------
/**
 * @brief Support for declaration of bit structures.
 */
#define M_BIT8_STRUCT_DEF(name) \
 T_X_##name; \
typedef union \
{ \
  U8  all; \
  T_X_##name bits; \
} T_##name

#define M_BIT16_STRUCT_DEF(name) \
 T_X_##name; \
typedef union \
{ \
  U16 all; \
  T_X_##name bits; \
} T_##name

#define M_BIT32_STRUCT_DEF(name) \
 T_X_##name; \
typedef union \
{ \
  U32 all; \
  T_X_##name bits; \
} T_##name


#define UNION_DEF_U16(name) \
T_##name; \
typedef union \
{ \
  U16      all; \
  T_##name bit; \
} ST_##name


//--------------------------------------------------------------------------------------------------
// EC1 H7 Global function complete prototypes
//--------------------------------------------------------------------------------------------------

#endif

