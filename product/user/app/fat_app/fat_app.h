/**
 * @file fat_app.h
 * @brief fat app Header File.
 * @version 0.1.0
 */
#ifndef __FAT_APP_H__
#define __FAT_APP_H__

#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>
#include <dirent.h>
#include "ec1_lib_types_vrs00715.h"
#include "kwt_base.h"
#include "dis32_def.h"
//#include "../bbox/bbox.h"

#define FF_INTDEF 2
#include <stdint.h>
typedef   signed int	 INT;	/* int must be 16-bit or 32-bit */
typedef unsigned int	UINT;	/* int must be 16-bit or 32-bit */
typedef unsigned char	BYTE;	/* char must be 8-bit */
typedef uint16_t		WORD;	/* 16-bit unsigned integer */
typedef uint16_t		WCHAR;	/* 16-bit unsigned integer */
typedef uint32_t		DWORD;	/* 32-bit unsigned integer */
typedef uint64_t		QWORD;	/* 64-bit unsigned integer */

#define    TCHAR        char
#define    FSIZE_t      uint32_t       

typedef enum
{
  FR_OK,
  FR_NO_FILE,
  FR_NO_PATH,
  FR_ERR,
}FRESULT;


#define SD_SECTOR_SZ        512u
#define SD_DATA_BUF_SECTION __attribute__ ((section (".sdram_dis32")))
#define FAT_FILE_SECTION    __attribute__ ((section (".fat_file")))

#define _ceil(x,m) (m*((x+m-1)/m))

extern U16 nMapVarCrc;


FRESULT fat_file_write_new(const TCHAR* path, char *pbuf, uint32_t len);
FRESULT fat_file_write_append(const TCHAR* path, char *pbuf, uint32_t len);
FRESULT fat_file_write_seek(const TCHAR* path, FSIZE_t ofs,char *pbuf, uint32_t len);
UINT    fat_file_write_buffer( FILE* fp, const void* buff, UINT btw);
FRESULT fat_get_file(U16 file_idx, char * suffix, char * filename);
void    fat_app_init(void);
void    file_delete(const char *path, const char *name);
void    fat_file_show(char *path);
int     fat_rm_rf_dir(const char *dir);


#endif 

