/**
 * @file    bbox_fat.h
 * @brief   bbox_fat Header File.
 * @version 0.1.0
 */
#ifndef __BBOX_FAT_H__
#define __BBOX_FAT_H__

#include "ec1_lib_types_vrs00715.h"
#include "fat_app.h"

#define BBOX_PATH "/mnt/emmc/bbox"


#define BBOX_PATH_LEN          (32u)
#define BBOX_FILE_NAME_LEN     (32u)
#define BBOX_FILE_PATH_LEN     (BBOX_PATH_LEN + BBOX_FILE_NAME_LEN)

extern U8  b_bbox_delete;
extern U8  b_bbox_renew;
extern U32 bbox_sample_cnt;
extern U32 bbox_enable_time;
extern U32 bbox_start_time;


void    bbox_fat_init(void);
void    bbox_fat_process(void);
FRESULT bbox_get_file_name(U16 file_idx, char ** filename);
I16     bbox_get_file_idx(U32 start_sector);
U32     bbox_get_file_offset(U16 file_idx, U32 start_sector);
void    bbox_close(void);

#endif 


