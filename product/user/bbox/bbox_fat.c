/**
 * @file
 * @brief               BBOX chart recorder.
 * @par "Archive:"      BBOX
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         bbox.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    kingway
 * @updated             2021-03-07
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------
#include <string.h>
#include <limits.h>
#include <stdlib.h>
#include <errno.h>
//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#include "../ec1_lib_glib_vrs00736/crc16/crc16.h"
#include "../ec1_lib_glib_vrs00736/rtc/rtc.h"
#include "bbox_def.h"
#include "bbox.h"
#include "bbox_fat.h"
#include "bbox_var_str.h"
#include "dismonCfg.h"


//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------
U32 nSiglBBoxSecCntMax;
//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

#pragma pack (2)
typedef struct 
{
	char IdentAPP[20];
	char NameAPP[20];
	char SW_IDENT_STRING[20];
	char SW_ALLAPP_STRING[20];
	char SW_DEVICE[20];
	char SW_UNIT[20];
	char SW_VER[8];
	char SW_VER_GLOBAL[4];
	char SW_VER_DATE[12];
	char SW_VER_LOCAL[4];
	char SW_VER_LOCAL_DATE[12];
	char SW_VER_BUILD[8];
	char SW_IDENT_HELP[100];
	char SW_DATE_POZ[100];
	char SW_DATE[12];
	char SW_PERSON[28];
	U32  SW2_DATE_TIME;
	U16  SW2_VER_DIS;
	U16  SW2_VER_DEF;
	U8   Flag1;
	U8   Flag2[2];
	U8   Flag3[4];
}ST_INFO; 

typedef struct 
{
  ST_INFO         stInfo;
  U32             RealTime_TD48;
  U32             nBBoxSamplePeriod; //ms
  U32             nBBoxSampleSize;   //bytes
  U16             nBBoxVarNumMax;
  U16             nBBoxVarNumAct;
  ST_VARSTR       stBboxVarString[Q_BBOX_N_VAR];
  U16             nCRC;
}BBOX_HEAD;
#pragma pack ( )

typedef enum 
{
  FAT_IDLE,
  FAT_INIT,
  SAVE_HEAD,
  SAVE_BBOX
}BBOX_FAT_PROC;

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

typedef struct
{
  U16    idx;
  char   fname[BBOX_FILE_NAME_LEN];
  U32    start_time;
  U32    start_sector;   //begin sector index
  U32    size_sector;    //number of sector
}ST_BBOX_FILE;

FAT_FILE_SECTION ST_BBOX_FILE file_bbox[BBOX_NUM_MAX];
FAT_FILE_SECTION U16 nBBoxActNum;
//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// BBOX FAT functions definitions
//---------------------------------------------------------------------------

char gBboxName[BBOX_FILE_NAME_LEN] = "yyyymmddhhmmss_cccc_cccc.olbbox";
char gBboxPath[BBOX_FILE_PATH_LEN] = "/mnt/emmc/bbox/yyyymmddhhmmss_cccc_cccc.olbbox";

SD_DATA_BUF_SECTION BBOX_HEAD stBboxHead;


extern const UINT16_X FlagA;
extern const UINT16_X FlagA2;


void bbox_head_init_nodeinfo(void)
{
  
  memset((void*)&stBboxHead, 0, sizeof(stBboxHead));
  
  strncpy(stBboxHead.stInfo.IdentAPP,          lcfg.swIdentString,        strlen(lcfg.swIdentString));
  strncpy(stBboxHead.stInfo.NameAPP,           lcfg.sw2App,               strlen(lcfg.sw2App));

  strncpy(stBboxHead.stInfo.SW_IDENT_STRING,   lcfg_ram.SW_IDENT_STRING,  strlen(lcfg_ram.SW_IDENT_STRING));
  strncpy(stBboxHead.stInfo.SW_ALLAPP_STRING,  lcfg_ram.SW_ALLAPP_STRING, strlen(lcfg_ram.SW_ALLAPP_STRING));
  strncpy(stBboxHead.stInfo.SW_DEVICE,         lcfg_ram.SW_DEVICE,        strlen(lcfg_ram.SW_DEVICE));
  strncpy(stBboxHead.stInfo.SW_UNIT,           lcfg_ram.SW_UNIT,          strlen(lcfg_ram.SW_UNIT));


  strncpy(stBboxHead.stInfo.SW_VER,            lcfg.swVer,                strlen(lcfg.swVer));
  strncpy(stBboxHead.stInfo.SW_VER_GLOBAL,     lcfg.swVerGlobal,          strlen(lcfg.swVerGlobal));
  strncpy(stBboxHead.stInfo.SW_VER_DATE,       lcfg.swVerDate,            strlen(lcfg.swVerDate));
  strncpy(stBboxHead.stInfo.SW_VER_LOCAL,      lcfg.swVerLocal,           strlen(lcfg.swVerLocal));
  strncpy(stBboxHead.stInfo.SW_VER_LOCAL_DATE, lcfg.swVerLocalDate,       strlen(lcfg.swVerLocalDate));
  strncpy(stBboxHead.stInfo.SW_VER_BUILD,      lcfg.swVerBuild,           strlen(lcfg.swVerBuild));
  strncpy(stBboxHead.stInfo.SW_IDENT_HELP,     lcfg.swIdentHelp,          strlen(lcfg.swIdentHelp));
  strncpy(stBboxHead.stInfo.SW_DATE_POZ,       lcfg.swDatePoz,            strlen(lcfg.swDatePoz));
  strncpy(stBboxHead.stInfo.SW_DATE,           lcfg.swDate,               strlen(lcfg.swDate));
  strncpy(stBboxHead.stInfo.SW_PERSON,         lcfg.swPerson,             strlen(lcfg.swPerson));
  
  stBboxHead.stInfo.SW2_DATE_TIME              = lcfg.sw2DateTime;
  stBboxHead.stInfo.SW2_VER_DIS                = lcfg.sw2VerDis;
  stBboxHead.stInfo.SW2_VER_DEF                = lcfg.sw2VerDef;  
  stBboxHead.stInfo.Flag1                      = FlagA;
  stBboxHead.stInfo.Flag2[0]                   = FlagA2;  
  stBboxHead.stInfo.Flag3[0]                   = lcfg.flagA3;
  
  stBboxHead.nBBoxVarNumMax    = Q_BBOX_N_VAR;
}

void bbox_head_init_sample(void)
{
  U8 i;
  stBboxHead.nBBoxSamplePeriod = nBBoxSamplePeriod;
  stBboxHead.nBBoxSampleSize   = nBBoxOnePointSZ;

  stBboxHead.nBBoxVarNumAct = 0;
  for(i=0; i<Q_BBOX_N_VAR; i++)
  {
    if((aBboxVarString[i].name !=0) && (aBboxVarString[i].var_type !=0))
    {
      stBboxHead.nBBoxVarNumAct++;  
      strncpy(stBboxHead.stBboxVarString[i].name, aBboxVarString[i].name, strlen(aBboxVarString[i].name));
      stBboxHead.stBboxVarString[i].var_type = aBboxVarString[i].var_type;
    }
    else
    {
      stBboxHead.stBboxVarString[i].var_type = 0;
      memset(stBboxHead.stBboxVarString[i].name, 0, sizeof(stBboxHead.stBboxVarString[i].name));
    }
  }
}

void bbox_head_init_starttime(U32 time)
{
  stBboxHead.RealTime_TD48 = time;
}


U16 nBboxHeadFileWtNok;
U16 nBboxHeadFileWtOk;
U16 nBboxFileWtOk;
U16 nBboxFileWtNok;

const U16 nBboxHeadLength    = _ceil(sizeof(BBOX_HEAD), SD_SECTOR_SZ);

BBOX_FAT_PROC enBboxFatProc = FAT_INIT;
U8 b_bbox_delete = 0;
U8 b_bbox_renew = 0;
bool b_show_bbox;
U16 nBBoxVarDefNum;

void bbox_fat_init(void)
{
  enBboxFatProc      = FAT_INIT;
  nBboxHeadFileWtNok = 0;
  nBboxHeadFileWtOk  = 0;
  nBboxFileWtOk      = 0;
  nBboxFileWtNok     = 0;
  b_bbox_delete      = 0;
  b_show_bbox        = 0;
  b_bbox_renew       = 0;
  nBBoxVarDefNum     = Q_BBOX_N_VAR;
  nSiglBBoxSecCntMax = BBOX_SECTOR_CNT_MAX;
  rtos_kprintf( "BBOX MAX SIZE: %d",nSiglBBoxSecCntMax);
  
  nBBoxActNum        = 0;
  memset((void*)file_bbox, 0,sizeof(file_bbox ));      
  bbox_head_init_nodeinfo();      
  //printf("%s[%d]\n", __func__, __LINE__);
}

void find_oldest_file_idx(U8 idx)
{
  U8 tmp = 0;
  U32 td48 = 0xFFFFFFFF;
  
  //find minimum td48
  for(U8 i=0;i<nBBoxActNum;i++)
  {
    if(file_bbox[i].idx == 0)
    {
      if(file_bbox[i].start_time < td48)
      {
        td48 = file_bbox[i].start_time;
        tmp = i;
      }
    }
  }
  
  file_bbox[tmp].idx = idx;
}

void bbox_sort(void)
{
  //find minimum td48
  for(U8 i=0;i<nBBoxActNum;i++)
  {
    find_oldest_file_idx(i+1);
  }
}

void bbox_resort(void)
{
  for(U8 i=0;i<nBBoxActNum;i++)
  {
    if(file_bbox[i].idx > 0)
    {
      file_bbox[i].idx--;
      if(file_bbox[i].idx == 0)
      {
        // printf("i=%d idx=%d fname=%s\n", i, file_bbox[i].idx, file_bbox[i].fname);
        file_delete(BBOX_PATH,file_bbox[i].fname);
        memset((void*)&file_bbox[i], 0, sizeof(ST_BBOX_FILE));
        printf("kwt:%s[%d]\n", __func__, __LINE__);
      }
    }
  }
}

U8 find_file_bbox(U8 idx)
{
  U8 index = 0;
  for(U8 i=0;i<BBOX_NUM_MAX;i++)
  {
    if(file_bbox[i].idx == idx)
    {
      index = i;
      break;
    }
  }
  return index;
}

U8 find_free_file_bbox(void)
{
  U8 index = 0;
  for(U8 i=0;i<BBOX_NUM_MAX;i++)
  {
    if(file_bbox[i].idx == 0)
    {
      index = i;
      break;
    }
  }
  return index;
}

void bbox_info_update(void)
{
  U8 index = 0;
  for(U8 i=0;i<nBBoxActNum;i++)
  {
    index = find_file_bbox(i+1u);
    
    stBBoxInfo.tBBOX[i].RealTime_TD48 = file_bbox[index].start_time;
    stBBoxInfo.tBBOX[i].size_sector   = file_bbox[index].size_sector;
  }

  for(U8 i=0;i<BBOX_NUM_MAX;i++)
  {
    stBBoxInfo.tBBOX[i].start_sector  = BBOX_SECTOR_SD_START + i*BBOX_SECTOR_CNT_MAX;
  }
  stBBoxInfo.EntriesCount = nBBoxActNum;
}

static DIR           *pDirInfo;
static struct dirent *pDirentp;

unsigned long get_file_size(const char *name)  
{  
    unsigned long filesize = 0;  
    FILE *fp;  
    
    // printf("%s[%d] name=%s\n", __func__, __LINE__, name);
    char  path[BBOX_FILE_PATH_LEN] = "/mnt/emmc/bbox/yyyymmddhhmmss_cccc_cccc.olbbox";
    //memcpy(&path[BBOX_PATH_LEN],name, BBOX_FILE_NAME_LEN);
    memcpy(&path[strlen(BBOX_PATH)+1],name, BBOX_FILE_NAME_LEN);

    fp = fopen(path, "r");  
    if(fp == NULL) return filesize;  
    fseek(fp, 0L, SEEK_END);  
    filesize = ftell(fp);  
    fclose(fp);  
    
    rtos_kprintf( "[BBOX]:%s size : %u", path, filesize); 
    
    return filesize;  
}


void bbox_file_scan(void)
{
  char *p;
  char str_bbox[] = "_cccc_cccc.olbbox";

  
  memset((void*)file_bbox,0,sizeof(file_bbox));
  nBBoxActNum  = 0;

  
  snprintf(str_bbox,sizeof(str_bbox),"_%04X_%04X.olbbox", nMapVarCrc,stBBoxVarSram.nCRC);   

  pDirInfo = opendir(BBOX_PATH);
  if(pDirInfo != NULL)/* directory information are in DirInfo*/
  {   
  // printf("%s[%d]\n", __func__, __LINE__);
    while(1)
    {
      pDirentp = readdir(pDirInfo);
      if(pDirentp != NULL)
      {
        // printf("%s[%d] d_type=%d\n", __func__, __LINE__, pDirentp->d_type);
        if (pDirentp->d_type == DT_REG)
        {
          //find olbbox file
          // printf("%s[%d] d_name=%s str_bbox=%s\n", __func__, __LINE__, pDirentp->d_name, str_bbox);
          p = strstr(pDirentp->d_name, str_bbox);
          if(p != NULL)
          {
            // printf("%s[%d]\n", __func__, __LINE__);
            memcpy((void*)file_bbox[nBBoxActNum].fname, pDirentp->d_name, sizeof(gBboxName));
          
            int Num;
            T_DATE_TIME td;
          
            char *pChar = (char *)pDirentp->d_name;
            char str[20];
          
            //20221025145359_xxxx_xxxx.olbbox
            memcpy(str, &pChar[0], 8); //20221025
            str[8] = '\0';
            Num = atoi(str);
            
            td.Year = Num/10000;        
            td.Mon  = (Num%10000)/100 ;
            td.Day  = Num%100;
          
          
            memcpy(str, &pChar[8], 6); //145359
            str[6] = '\0';
            Num = atoi(str);
            
            td.Hour = Num/10000;        
            td.Min  = (Num%10000)/100 ;
            td.Sec  = Num%100;
          
            file_bbox[nBBoxActNum].start_time   = rtcDateTimeToTD48(&td);
            // printf("%s[%d] d_name=%s\n", __func__, __LINE__, pDirentp->d_name);
            U32 filesize = get_file_size(pDirentp->d_name);

            file_bbox[nBBoxActNum].size_sector  = (filesize - nBboxHeadLength)/SD_SECTOR_SZ;
            
            nBBoxActNum++;
          }
        }
      }
      else
      {
        printf("%s[%d]\n", __func__, __LINE__);
        break;
      }  
    }
  }
  else
  {
    INT ret = mkdir(BBOX_PATH,S_IRWXU);
    if(ret == 0)
    {
      rtos_kprintf( "[BBOX]:Directory bbox created success"); 
    }
    else
    {
      char * mesg = strerror(errno);
      rtos_kprintf( "[BBOX]:Directory bbox [%s] created failed :[%s]",BBOX_PATH, mesg); 
    }
  }

  closedir(pDirInfo);

  bbox_sort();
  if(nBBoxActNum == BBOX_NUM_MAX)
  {
    bbox_resort();
    nBBoxActNum--;
  }
  bbox_info_update();
  rtos_kprintf("[BBOX]:Scan bbox: %s, Found:%d", str_bbox, nBBoxActNum);
}

void bbox_file_delete(void)
{
  FRESULT fr;
  fr = fat_rm_rf_dir(BBOX_PATH);
  if(fr == FR_OK)
  {
    rtos_kprintf( "bbox__dir_delete success: %s",BBOX_PATH);
  }
  else
  {
    rtos_kprintf( "bbox__dir_delete failed[%d]: %s",fr, BBOX_PATH);
  }
  memset((void*)file_bbox,0,sizeof(file_bbox));
  nBBoxActNum = 0;
  stBBoxInfo.EntriesCount = 0;
  memset((void*)stBBoxInfo.tBBOX, 0, sizeof(T_BBOX)*BBOX_NUM_MAX);
}

U32 bbox_wt_tmr1;
U32 bbox_wt_tmr2;
U32 bbox_wt_dur;
U32 bbox_wt_dur_max;
U32 bbox_enable_time;
U32 bbox_start_time;
U32 bbox_sample_cnt;

U8 file_bbox_idx;
bool bBboxStop = 0;
FILE *pBboxFile = NULL;

void bbox_fat_process(void)
{
  FRESULT fr;
  UINT byteswritten;
  static bool bBboxStopOld = 0;
  U8 counter = 0;
  U8 start   = 0;
  U16 WantedWtBytes;
  U8 i;
  T_DATE_TIME td;

  if(b_bbox_delete == 1)
  {
    fclose( pBboxFile);
    bbox_file_delete();
    b_bbox_delete = 0;
    enBboxFatProc = FAT_INIT;
  }

  //close bbox file, protect bbox file before power down
  if(bBboxStop == 1 && bBboxStopOld == 0)
  {
    fclose( pBboxFile);
    enBboxFatProc = FAT_IDLE;
  }
  bBboxStopOld = bBboxStop;

  if(b_bbox_renew == 1)
  {
    rtos_aprintf("[BBOX]:BBOX FAT Re-create new one \n");
    fclose( pBboxFile);
    enBboxFatProc = FAT_INIT;
    b_bbox_renew = 0;
  }

  switch(enBboxFatProc)
  {
    case FAT_IDLE:

    break;
    case FAT_INIT:
    {
        printf("%s[%d]\n", __func__, __LINE__);
        BBoxChartRecInit();
        bbox_head_init_sample();
        enBboxFatProc    = SAVE_HEAD;
        bbox_enable_time = RealTime_TD48;
        bbox_start_time  = 0;
        bbox_sample_cnt  = 0;
        bbox_file_scan();
        nBBoxChartEnable = 1;
    }
    break;
    case SAVE_HEAD:
    //printf("%s[%d]\n", __func__, __LINE__);
    {
      if(bbox_start_time == 0)
      {
         return;
      }
      bbox_head_init_starttime(bbox_start_time);
      rtcTD48ToDateTime(bbox_start_time, &td);
      snprintf(gBboxName,sizeof(gBboxName),"%04u%02u%02u%02u%02u%02u_%04X_%04X.olbbox", 
                    td.Year,td.Mon,td.Day,td.Hour,td.Min,td.Sec,nMapVarCrc,stBBoxVarSram.nCRC);    
      //memcpy(&gBboxPath[BBOX_PATH_LEN],gBboxName,BBOX_FILE_NAME_LEN);
      memcpy(&gBboxPath[strlen(BBOX_PATH)+1],gBboxName,BBOX_FILE_NAME_LEN);
      // printf("%s[%d] gBboxPath=%s\n", __func__, __LINE__, gBboxPath);
      pBboxFile = fopen(gBboxPath,"wb+");
      if(pBboxFile != NULL)
      {
        byteswritten = fat_file_write_buffer(pBboxFile, (char *)&stBboxHead, nBboxHeadLength);
        if(nBboxHeadLength != byteswritten)
        {
          rtos_aprintf("[BBOX]:BBOX Header Saved Failed! [%d : %d]\n", nBboxHeadLength, byteswritten); // write failed
          enBboxFatProc = FAT_INIT;
          nBboxFileWtNok++;
        }
        else
        {
          //fsync(fileno(pBboxFile));
          fflush(pBboxFile);
          enBboxFatProc = SAVE_BBOX;

          file_bbox_idx = find_free_file_bbox();
          memcpy((void*)file_bbox[file_bbox_idx].fname, gBboxName, sizeof(gBboxName));
          
          file_bbox[file_bbox_idx].start_time   = bbox_start_time;
          file_bbox[file_bbox_idx].size_sector  = 0;
          file_bbox[file_bbox_idx].idx          = nBBoxActNum+1u;

          stBBoxInfo.tBBOX[nBBoxActNum].RealTime_TD48 = file_bbox[file_bbox_idx].start_time;
          stBBoxInfo.tBBOX[nBBoxActNum].size_sector   = file_bbox[file_bbox_idx].size_sector;
          nBBoxActNum++;

          stBBoxInfo.EntriesCount = nBBoxActNum;
          nBboxFileWtOk++;
          rtos_aprintf("[BBOX]:BBOX Header Saved Success! (%d)\n", nBboxHeadLength); // write success
        }
      }
    }
    break;
    case SAVE_BBOX:
    {      
      counter = 0;
      start   = nBboxOutBufIdx;
      for(i=start;i<BBOX_BUF_NUM;i++)
      {
        if((bBboxBuffStat & (0x01<<i)) != 0)
        {
          bBboxBuffStat &=  ~(0x01<<i);
          counter++;
        }
        else
        {
          break;
        }
      }
      
      if(counter > nBboxBuffRdyMax)
      {
        nBboxBuffRdyMax = counter;
      }
      nBboxOutBufIdx = i;
      if(nBboxOutBufIdx >= BBOX_BUF_NUM)
      {
        nBboxOutBufIdx = 0;
      }


      if(counter > 0)
      {
        
        bbox_wt_tmr1 = getTime_getUs();
        
        if(pBboxFile != NULL)
        {
          WantedWtBytes  = counter*BBOX_BUF_LEN;
          byteswritten = fat_file_write_buffer( pBboxFile, &stBboxBuf[start], WantedWtBytes);
          if(WantedWtBytes != byteswritten)
          {
            nBboxFileWtNok++;
            rtos_aprintf("[BBOX]:BBOX FAT Saved Failed ! [%d:%d]\n", WantedWtBytes, byteswritten);
          }
          else
          {
            fflush(pBboxFile);
            nBboxFileWtOk++;
            stBBoxInfo.tBBOX[stBBoxInfo.EntriesCount-1u].size_sector += counter*BBOX_BUF_SEC;            
            file_bbox[file_bbox_idx].size_sector = stBBoxInfo.tBBOX[stBBoxInfo.EntriesCount-1u].size_sector ;
//            rtos_kprintf( "BBOX SIZE UPDATE: %d",file_bbox[file_bbox_idx].size_sector);

            if(stBBoxInfo.tBBOX[stBBoxInfo.EntriesCount-1u].size_sector >= nSiglBBoxSecCntMax)
            {
              b_bbox_renew = 1;
            }
          }         
        }
        bbox_wt_tmr2 = getTime_getUs();
        bbox_wt_dur = bbox_wt_tmr2 - bbox_wt_tmr1;
        if(bbox_wt_dur > bbox_wt_dur_max)
        {
          bbox_wt_dur_max = bbox_wt_dur;
        }                   
      }
      
      if(b_show_bbox == 1)
      {
        fat_file_show(BBOX_PATH);
        b_show_bbox = 0;
      }
      
    }
    break;
    
    default:
    break;
    
  }
}

// 0 - ok 
FRESULT bbox_get_file_name(U16 file_idx, char ** filename)
{
  FRESULT result = FR_NO_FILE;

  for(U8 i=0;i<nBBoxActNum;i++)
  {
    if(file_bbox[i].idx == file_idx+1u)
    {
      *filename = file_bbox[i].fname;
       result = FR_OK;
      break;
    }
  }
  return result;
}


// -1 : not found, [0 - BBOX_NUM_MAX) : found
I16 bbox_get_file_idx(U32 start_sector)
{
  U32 start;
  U32 end;
  I16 index = -1;
  
  for(U8 i=0;i<stBBoxInfo.EntriesCount;i++)
  {
    start = stBBoxInfo.tBBOX[i].start_sector;
    end   = stBBoxInfo.tBBOX[i].start_sector + stBBoxInfo.tBBOX[i].size_sector;
    if((start_sector >= start)&&(start_sector < end))
    {
      index = i;
      break;
    }
  }

  return index;
}

//return offset bytes
U32 bbox_get_file_offset(U16 file_idx, U32 start_sector)
{
  U32 start  = stBBoxInfo.tBBOX[file_idx].start_sector;
  U32 offset = start_sector - start;
  offset = offset * SD_SECTOR_SZ;  //sector --> bytes / offset in file for seek function 
  return offset;
}


void bbox_close(void)
{
  fclose(pBboxFile);
  pBboxFile = NULL;
}

