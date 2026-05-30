/**
 * @file comm_def.h
 * @author liuguangyu@inovance.com
 * @brief common macro and data struct header
 * @version 0.1
 * @date 2022-09-06
 *
 */

#ifndef __COMM_DEF_H__
#define __COMM_DEF_H__

#include <unistd.h>
#include "ec1_lib_types_vrs00715.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"
{
#endif
#endif /* __cplusplus */

typedef enum
{
    KWT_FALSE,
    KWT_TRUE,

}BOOL_X;

typedef long long DLONG_X;
typedef DLONG_X *PDLONG_X;
typedef unsigned long long DDWORD_X;
typedef DDWORD_X *PDDWORD_X;
typedef float FLOAT_X;
typedef FLOAT_X *PFLOAT_X;
typedef signed int INT_X;
typedef int *PINT_X;
typedef void VOID_X;
typedef void *PVOID_X;
typedef char CHAR_X;
typedef char *PCHAR_X;
typedef signed char SCHAR_X;
typedef unsigned char UCHAR_X;
typedef short SHORT_X;
typedef unsigned short USHORT_X;
typedef short *PSHORT_X;
typedef long LONG_X;
typedef unsigned long ULONG_X;
typedef long *PLONG_X;
typedef unsigned char BYTE_X;
typedef BYTE_X *PBYTE_X;
typedef unsigned short WORD_X;
typedef WORD_X *PWORD_X;
typedef unsigned int DWORD_X;
typedef DWORD_X *PDWORD_X;
typedef unsigned int UINT_X;
typedef unsigned int *PUINT_X;
typedef BOOL_X *PBOOL_X;
typedef long long int INT64_X;
typedef INT64_X *PINT64_X;
typedef unsigned long long int UINT64_X;
typedef UINT64_X *PUINT64_X;
typedef short INT16_X;
typedef INT16_X *PINT16_X;
typedef unsigned short UINT16_X;
typedef UINT16_X *PUINT16_X;
typedef char INT8_X;
typedef INT8_X *PINT8_X;
typedef unsigned char UINT8_X;
typedef UINT8_X *PUINT8_X;
typedef double DOUBLE_X;
typedef double *PDOUBLE_X;

typedef ULONG_X TIME_MS;
typedef ULONG_X TIME_S;
typedef unsigned int TIME_X;

//#define INI_FILE_PATH       "/etc/init/"
#define INI_FILE_PATH       "/home/ino/product/etc/init"
#define INI_FILE_NAME       "kwt_config.ini"

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __COMM_DEF_H__ */
