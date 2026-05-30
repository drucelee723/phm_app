/**
 * @file
 * @brief               DIS32 archive
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_archive.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @authors             jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 *
 * @updated             10.5.11-11.9.13
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------
#include <string.h>
#include <limits.h>

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------

#include "../../ec1_lib_dis32_vrs00727_cfg/dis32_def.h"
#include "bbox_var_str.h"
//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------
ST_VARSTR aBboxVarString[Q_BBOX_N_VAR] /*__attribute__ ((section (".sdram_bbox")))*/;

ST_VARSTR aBboxVarStrConst[Q_BBOX_N_VAR] = {      
{ "n_app_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_app_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_app_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_app_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_app_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_app_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_app_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_trdp_thread_cnt" ,                                                          SIZEOF(U16)},\
{ "n_trdp_thread_cnt" ,                                                          SIZEOF(U16)},\
{ "n_trdp_thread_cnt" ,                                                          SIZEOF(U16)},\
{ "n_trdp_thread_cnt" ,                                                          SIZEOF(U16)},\
{ "n_trdp_thread_cnt" ,                                                          SIZEOF(U16)},\
{ "n_trdp_thread_cnt" ,                                                          SIZEOF(U16)},\
{ "n_trdp_thread_cnt" ,                                                          SIZEOF(U16)},\
{ "n_fat_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_fat_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_fat_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_fat_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_fat_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_fat_thread_cnt" ,                                                           SIZEOF(U16)},\
{ "n_fat_thread_cnt" ,                                                           SIZEOF(U16)}\
};
