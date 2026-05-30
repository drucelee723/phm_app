#include <string.h>
#include <errno.h>


#include "dis32_def.h"
#include "dis32_archive_ram.h"
#include "dis32_archive_fat.h"
#include "crc16/crc16.h"
#include "event_info.h"
#include "event_fat.h"


static DIR           *pDirInfo;
static struct dirent *pDirentp;


char gEveRootPath[] = "/mnt/emmc/event";
char gEveHeadPath[] = "/mnt/emmc/event/xxxx";
char gEveSubFPath[] = "/mnt/emmc/event/xxxx/n";

char gEveHeadName[]     = "xxxx.evhdr";
char gEveHeadFullName[] = "/mnt/emmc/event/xxxx/xxxx.evhdr";

char gEveFileSuffix[]   = "olev";
char gEveFileName[]     = "yyyymmdd-cch-ccm-cc.cccs.olev";
char gEveFileFullName[] = "/mnt/emmc/event/xxxx/n/yyyymmdd-cch-ccm-cc.cccs.olev";

const U8 nOffsetOf_n     = sizeof(gEveSubFPath)-2;
const U8 nOffsetEveName  = sizeof(gEveSubFPath);

typedef struct
{
  char   fname[sizeof(gEveFileFullName)];
}EVE_FILE_NAME;

FAT_FILE_SECTION EVE_FILE_NAME file_event[Q_DIS_SD_N_EVENTS];

typedef enum 
{
  FAT_IDLE,
  FAT_INIT,
  SAVE_HEAD,
  SAVE_EVENTS
}EVE_FAT_PROC;
EVE_FAT_PROC enEveFatProc;


U32 nEveHeadFileWtOk;
U32 nEveHeadFileWtNok;
U32 nEveFileWtOk;
U32 nEveFileWtNok;
U32 nEveFileWtS1Nok;
U32 nEveFileWtS2Nok;
U32 nEveFileWtS3Nok;
U32 nEveFileWtS4Nok;

U8  b_event_write_method;
U8  b_delete_events   = 0;
U8  b_show_events     = 0;

U8  b_root_folder_ok  = 0;
U8  b_head_folder_ok  = 0;
U8  b_event_head_ok   = 0;



U8  event_check_start = 0;
U16 eve_subfolder_bit;  //event subfolder bits
U8  eve_subfolder_idx;
U16 start_eve_idx_dis = 0;

void event_fat_init(void)
{
  event_info_init();
  memset((void*)file_event,0,sizeof(file_event));
  enEveFatProc = FAT_INIT;
  b_event_write_method = 2;
  b_delete_events = 0;
  b_event_head_ok = 0;
  event_check_start = 0;
}


const U16 nEveHeadLength    = _ceil(sizeof(EVE_HEAD), SD_SECTOR_SZ);
const U16 nEveInfoLength    = _ceil(sizeof(EVE_INFO), SD_SECTOR_SZ);
const U16 nEveArchLenLength = _ceil(sizeof(T_DIS_EVENTS_ARCHIVE),  SD_SECTOR_SZ);
const U16 nEveVarListLength = _ceil(sizeof(T_DIS_VARLIST_ARCHIVE), SD_SECTOR_SZ);
const U16 nEveSampleLength  = _ceil(sizeof(T_DIS_SAMPLES_ARCHIVE), SD_SECTOR_SZ);

U16 nEveWriteTotal;


FRESULT event_write_method1(EVE_INFO *pEveInfo, T_DIS_EVENTS_ARCHIVE   *pDISArchEvent, const TCHAR* path)
{
  FRESULT fr;
  nEveWriteTotal   = 0;
  fr = fat_file_write_new(path, (char *)pEveInfo, nEveInfoLength);
  if(fr != FR_OK)
  {
    enEveFatProc = FAT_INIT;
    nEveFileWtS1Nok++;
  }
  else
  {
    nEveWriteTotal += nEveInfoLength;
    fr = fat_file_write_append(path, (char *)pDISArchEvent, nEveArchLenLength);
    if(fr != FR_OK)
    {
      enEveFatProc = FAT_INIT;
      nEveFileWtS2Nok++;
    }
  
    else if(pDISArchEvent->pVarList != 0)
    {
      nEveWriteTotal += nEveArchLenLength;
      fr = fat_file_write_append(path, (char *)pDISArchEvent->pVarList, nEveVarListLength);
      if(fr != FR_OK)
      {
        enEveFatProc = FAT_INIT;
        nEveFileWtS3Nok++;
      }
      else if(pDISArchEvent->pSamples != 0)
      {
        nEveWriteTotal += nEveVarListLength;
        fr = fat_file_write_append(path, (char *)pDISArchEvent->pSamples, nEveSampleLength);
        if(fr != FR_OK)
        {
          nEveWriteTotal += nEveSampleLength;
          enEveFatProc = FAT_INIT;
          nEveFileWtS4Nok++;
        }
      }
    }
  }
  
  return fr;
}



FRESULT event_write_method2(EVE_INFO *pEveInfo, T_DIS_EVENTS_ARCHIVE *pDISArchEvent, const TCHAR* path)
{
  FRESULT fr = FR_ERR;
  FILE*   pFile;
  UINT    byteswritten = 0; 

  pFile = fopen(path, "wb+");
  if(pFile == NULL)
  {
    rtos_aprintf("file [%s] open failed! fr=%d\n",path, fr); // open failed
    return FR_ERR;
  }
  nEveWriteTotal = 0;

  //write create puf - pEveInfo, len - nEveInfoLength  
  byteswritten = fat_file_write_buffer(pFile, (char *)pEveInfo, nEveInfoLength);
  if(nEveInfoLength != byteswritten)
  {
    nEveFileWtS1Nok++;
    rtos_kprintf( "file [%s] write EveFifo failed! [%d:%d]\n",path, nEveInfoLength, byteswritten); // write failed
    fr = fclose(pFile);
    return FR_ERR;  
  }
  else
  {
    nEveWriteTotal += nEveInfoLength;
//    rtos_aprintf("file [%s] write EveFifo success! sz=%d\n",path, byteswritten); // write success
  }


  //write append puf - pDISArchEvent, len - nEveArchLenLength  
  if(tDis32SdOption.bits.bCRC == 1)
  {
    pDISArchEvent->nCrc = crc16ArrayByte((const U8*)pDISArchEvent, sizeof(T_DIS_EVENTS_ARCHIVE) - 2);
  }

  if(tDis32SdOption.bits.bForceErr == 1)
  {
    pDISArchEvent->nCrc = 0;
  }
    
  byteswritten = fat_file_write_buffer(pFile, (char *)pDISArchEvent, nEveArchLenLength);
  if(nEveArchLenLength != byteswritten)
  {
    rtos_kprintf( "file [%s] write DISArchEvent failed! [%d:%d]\n",path, nEveArchLenLength, byteswritten); // write failed
    nEveFileWtS2Nok++;
    fr = fclose(pFile);
    return FR_ERR;  
  }
  else
  {
    nEveWriteTotal += nEveArchLenLength;
//    rtos_aprintf("file [%s] write DISArchEvent success! sz=%d\n",path, byteswritten); // write success
  }
  
  if(pDISArchEvent->pVarList != 0)
  {
    
    T_DIS_VARLIST_ARCHIVE * pVarList = (T_DIS_VARLIST_ARCHIVE *)pDISArchEvent->pVarList;
    if(tDis32SdOption.bits.bCRC == 1)
    {
      pVarList->nCrc = crc16ArrayByte((const U8*)pVarList, sizeof(T_DIS_VARLIST_ARCHIVE) - 2);
    }

    if(tDis32SdOption.bits.bForceErr == 1)
    {
      pVarList->nCrc = 0;
    }

    //write append puf - pVarList, len - nEveVarListLength  
    byteswritten = fat_file_write_buffer(pFile, (char *)pDISArchEvent->pVarList, nEveVarListLength);
    if(nEveVarListLength != byteswritten)
    {
      rtos_kprintf( "file [%s] write pVarList failed! [%d:%d]\n",path, nEveVarListLength, byteswritten); // write failed
      nEveFileWtS3Nok++;
      fr = fclose(pFile);
      return FR_ERR;  
    }
    else
    {
      nEveWriteTotal += nEveVarListLength;
  //    rtos_aprintf("file [%s] write pVarList success! sz=%d\n",path, byteswritten); // write success
    }
  }

  if(pDISArchEvent->pSamples != 0)
  {
    T_DIS_SAMPLES_ARCHIVE * pSamples = (T_DIS_SAMPLES_ARCHIVE *)pDISArchEvent->pSamples;
    if(tDis32SdOption.bits.bCRC == 1)
    {
      pSamples->nCrc = crc16ArrayByte((const U8*)pSamples, sizeof(T_DIS_SAMPLES_ARCHIVE) - 2);
    }

    if(tDis32SdOption.bits.bForceErr == 1)
    {
      pSamples->nCrc = 0;
    }
    
    //write append puf - pSamples, len - nEveSampleLength  
    byteswritten = fat_file_write_buffer(pFile, (char *)pDISArchEvent->pSamples, nEveSampleLength);
    if(nEveSampleLength != byteswritten)
    {
      rtos_kprintf( "file [%s] write pSamples failed! [%d:%d]\n",path, nEveSampleLength, byteswritten); // write failed
      nEveFileWtS4Nok++;
      fr = fclose(pFile);
      return FR_ERR;  
    }
    else
    {
      nEveWriteTotal += nEveSampleLength;
  //    rtos_aprintf("file [%s] write pSamples success! sz=%d\n",path, byteswritten); // write success
    }
  }

  fr = fclose(pFile);

  return fr;
}

// 0 - ok 
FRESULT event_get_file_name(U16 file_idx, char ** filename)
{
  FRESULT result = FR_NO_FILE;
  if(file_idx < Q_DIS_SD_N_EVENTS)
  {
    if(file_event[file_idx].fname[0] != 0)
    {
      *filename = file_event[file_idx].fname;
       result = FR_OK;
    }
  }
  return result;
}




FRESULT event_dir_delete(void)
{
  FRESULT fr = FR_OK;
  if(fat_rm_rf_dir(gEveRootPath) == KWT_OK)
  {
    rtos_kprintf( "event_dir_delete success: %s",gEveRootPath);
    fr = FR_OK;
  }
  else
  {
    rtos_kprintf( "event_dir_delete failed[%d]: %s",fr, gEveRootPath);
    fr = FR_ERR;
  }
  return fr;
}

void event_file_delete(void)
{
//  file_delete(EVENT_PATH,EVENT_HEAD_SUFFIX);
//  file_delete(EVENT_PATH,EVENT_SUFFIX);
  FRESULT fr;
  fr = event_dir_delete();
  
  if(fr == FR_OK)
  {
    tDIS32SdInfo.nEventQuantity   = 0;
    tDIS32SdInfo.nSampleQuantity  = 0;
    tDIS32SdInfo.nVarlistQuantity = 0;
    
    tDIS32SdInfo.nEventSubFolder  = 0;
    tDIS32SdInfo.nEventInternalIndx   = 0;
    tDIS32SdInfo.nEventIndx           = 0;
    
    event_check_start = 0;
    rtos_kprintf(   "Events Log Cleared"); 
  }
}


void event_path_name_init(void)
{  
  //initial "gEveHeadPath"
  rtos_snprintf(gEveHeadPath,sizeof(gEveHeadPath),"/mnt/emmc/event/%04x",stEveHead.nCRC); 
  //initial "gEveSubFPath"
  rtos_snprintf(gEveSubFPath,sizeof(gEveSubFPath),"/mnt/emmc/event/%04x/n",stEveHead.nCRC); 
  
  //initial "gEveHeadName"
  rtos_snprintf(gEveHeadName,sizeof(gEveHeadName),"%04x.evhdr",stEveHead.nCRC); 
   
  //initial "gEveHeadFullName"
  rtos_snprintf(gEveHeadFullName,sizeof(gEveHeadFullName),"/mnt/emmc/event/%04x/%04x.evhdr",stEveHead.nCRC,stEveHead.nCRC);   

  //initial "gEveFileFullName"
  rtos_snprintf(gEveFileFullName,sizeof(gEveFileFullName),"/mnt/emmc/event/%04x/n/yyyymmdd-cch-ccm-cc.cccs.olev",stEveHead.nCRC); 

}

//(1)check root folder: "/mnt/emmc/event", if not exist, create new folder, named "event"
void event_root_folder_scan(void)
{
  
  b_root_folder_ok = 0;

  pDirInfo = opendir(gEveRootPath);
  if(pDirInfo != NULL)/* directory information are in DirInfo*/
  {
    b_root_folder_ok = 1;
    rtos_kprintf( "Event Root Directory Founded[%s]", gEveRootPath); 
  }
  else
  {
     
    INT ret = mkdir(gEveRootPath,S_IRWXU);
    if(ret == 0)
    {
      rtos_kprintf( "Event Root Directory Created Success:[%s]",gEveRootPath); 
      b_root_folder_ok = 1;
    }
    else
    {
//      extern int errno;       
      char * mesg = strerror(errno);
      rtos_kprintf( "Event Root Directory Created Failed:[%s]:[%s]",mesg, gEveRootPath); 
    }
  }

  closedir(pDirInfo);
  
}

//(1)check header folder: "0:/event/xxxx", if not exist, create new folder, named "xxxx"
void event_header_folder_scan(void)
{
  b_head_folder_ok = 0;

  pDirInfo = opendir(gEveHeadPath);
  if(pDirInfo != NULL)/* directory information are in DirInfo*/
  {
    b_head_folder_ok = 1;
    rtos_kprintf( "Event Head Directory Founded[%s]", gEveHeadPath); 
  }
  else
  {
     
    INT ret = mkdir(gEveHeadPath,S_IRWXU);
    if(ret == 0)
    {
      rtos_kprintf( "Event Head Directory Created Success:[%s]",gEveHeadPath); 
      b_head_folder_ok = 1;
    }
    else
    {
//      extern int errno;       
      char * mesg = strerror(errno);
      rtos_kprintf( "Event Head Directory Created Failed:[%s]:[%s]",mesg, gEveHeadPath); 
    }
  }

  closedir(pDirInfo);
}

//(1)check header folder: "etc/init/event/xxxx", if not exist, create new folder, named "xxxx"
//(2)if "xxxx" exist, read dir to check file   : "xxxx.evhdr" , if not exist, will create new later in process.
void event_header_scan(void)
{
  char   *p;

  b_head_folder_ok = 0;
  b_event_head_ok  = 0;

  pDirInfo = opendir(gEveHeadPath);
  if(pDirInfo != NULL)/* directory information are in DirInfo*/
  {
    b_head_folder_ok = 1;
    rtos_kprintf( "Event Head Directory Founded[%s]", gEveHeadPath); 
    while(1)  
    {
      pDirentp = readdir(pDirInfo);
      if(pDirentp != NULL)
      {
        if (pDirentp->d_type == DT_REG)
        {
          //find header file
          p = strstr(pDirentp->d_name, gEveHeadName);
          if(p != NULL)
          {
            b_event_head_ok = 1;
            rtos_kprintf( "Header File Found Success[%s]",gEveHeadName); 
            break;
          }
        }
      }
      else
      {
        break;
      }  
    }

  }
  else
  {
    INT ret = mkdir(gEveHeadPath,S_IRWXU);
    if(ret == 0)
    {
      rtos_kprintf( "Event Head Directory Created Success:[%s]",gEveHeadPath); 
      b_head_folder_ok = 1;
    }
    else
    {
//      extern int errno;       
      char * mesg = strerror(errno);
      rtos_kprintf( "Event Head Directory Created Failed:[%s]:[%s]",mesg, gEveHeadPath); 
    }
  }

  closedir(pDirInfo);
  
  if(b_event_head_ok == 0)
  {
    rtos_kprintf( "Header File NOT Found[%s], Will be Created later",gEveHeadName); 
  }
}



void event_file_folder_scan(void)
{
  eve_subfolder_bit = 0;
  
  for(U8 i=0; i<EVE_SUBFOLDER_NUM; i++)
  {
    gEveSubFPath[nOffsetOf_n] = i+'0';
    
    pDirInfo = opendir(gEveSubFPath);
    if(pDirInfo != NULL)
    {
      eve_subfolder_bit |= (1<<i);
      rtos_kprintf( "Event File Folder Founded[%s]",gEveSubFPath); 
    }
    else
    {
      break;
    }
    
    closedir(pDirInfo);
  }    

}

void event_file_scan(void)
{
  char   *p;
  U16     nTotalEventCnt;

  U8 b_stop_scan       = 0;
  U8 nInternalEventCnt = 0; //event counter in subfolder 

  eve_subfolder_bit = 0;
  eve_subfolder_idx = 0;
  start_eve_idx_dis = 0;
  
  memset((void*)file_event,0,sizeof(file_event));

  nTotalEventCnt = 0;
  for(U8 i=0; i<EVE_SUBFOLDER_NUM; i++)
  {
    nInternalEventCnt = 0;
    gEveSubFPath[nOffsetOf_n] = i + '0';
    
    rtos_kprintf( "Try to Open[%s]",gEveSubFPath); 
    pDirInfo = opendir(gEveSubFPath);
    if(pDirInfo != NULL)
    {
      eve_subfolder_bit |= (1<<i);
      eve_subfolder_idx  = i;

      while(1)  
      {
        pDirentp = readdir(pDirInfo);
        if(pDirentp != NULL)
        {
          if (pDirentp->d_type == DT_REG)
          {
            p = strstr(pDirentp->d_name, gEveFileSuffix);
            if(p != NULL)
            {       
              nInternalEventCnt++;          
              if(nTotalEventCnt < Q_DIS_SD_N_EVENTS)
              {
                memcpy(&file_event[nTotalEventCnt].fname[0], gEveSubFPath, sizeof(gEveSubFPath));
                file_event[nTotalEventCnt].fname[nOffsetEveName-1] = '/';
                memcpy(&file_event[nTotalEventCnt].fname[nOffsetEveName], pDirentp->d_name, sizeof(gEveFileName));
    //            rtos_kprintf( "Event [%d] Founded:[%s]", nTotalEventCnt, file_event[nTotalEventCnt].fname); 
                nTotalEventCnt++;
              }
              else
              {
                rtos_kprintf( "Event Scan Exit: Total Events Full"); 
                b_stop_scan = 2;
              }
            }
          }
        }
        else
        {
          //scan stop when folder not full
          if(nInternalEventCnt != EVE_NUM_OF_SUBFLODER)
          {
//            rtos_kprintf( "Event Scan Exit: Sub Folder [%d] Events Number [%d] Not Full",i, nInternalEventCnt); 
            b_stop_scan = 1;
          }
          break;
        }  
      }    
    }
    else
    {
      rtos_kprintf( "Event Scan Exit: No Path[%s]",gEveSubFPath); 
      b_stop_scan = 3;
    }

    closedir(pDirInfo);  
    
    if(b_stop_scan != 0)
    {
      break;
    }
    
  }    

  // abnormal :
  // total event counter more than "Q_DIS_SD_N_EVENTS"
  if(b_stop_scan == 2)
  {
    rtos_kprintf( "event counter overflow [%d] - [%d]", nInternalEventCnt, nTotalEventCnt); 
    memset((void*)file_event,0,sizeof(file_event));

    //----delete char gEveHeadPath[] = "etc/init/event/xxxx";
    b_head_folder_ok = 0;
    if(fat_rm_rf_dir(gEveHeadPath) == KWT_OK)
    {
      rtos_kprintf( "Event Head Directory Deleted Success:[%s]",gEveHeadPath);
    }
    else
    {
      rtos_kprintf( "Event Head Directory Deleted Failed:[%s]", gEveHeadPath);
    }
    
    //----and re-create "etc/init/event/xxxx"
    
     
    INT ret = mkdir(gEveHeadPath,S_IRWXU);
    if(ret == 0)
    {
      rtos_kprintf( "Event Head Directory Created Success:[%s]",gEveHeadPath); 
      b_head_folder_ok = 1;
    }
    else
    {
//      extern int errno;       
      char * mesg = strerror(errno);
      rtos_kprintf( "Event Head Directory Created Failed:[%s]:[%s]",mesg, gEveHeadPath); 
    }
    
    eve_subfolder_bit = 0;
    eve_subfolder_idx = 0;
    nTotalEventCnt    = 0;
    nInternalEventCnt = 0;
    b_event_head_ok = 0;
  }

  tDIS32SdInfo.nEventQuantity     = nTotalEventCnt;
  tDIS32SdInfo.nEventIndx         = nTotalEventCnt;   
  tDIS32SdInfo.nEventSubFolder    = nTotalEventCnt/EVE_NUM_OF_SUBFLODER; 
  tDIS32SdInfo.nEventInternalIndx = nTotalEventCnt%EVE_NUM_OF_SUBFLODER; 

  gEveSubFPath[nOffsetOf_n]     = tDIS32SdInfo.nEventSubFolder+'0';
  gEveFileFullName[nOffsetOf_n] = tDIS32SdInfo.nEventSubFolder+'0';
  
  //delete folder behind nEventSubFolder
  char tempPath[sizeof(gEveSubFPath)];
  memcpy(tempPath, gEveSubFPath, sizeof(gEveSubFPath));
  U8 start = (b_stop_scan == 1) ? tDIS32SdInfo.nEventSubFolder + 1u :  tDIS32SdInfo.nEventSubFolder;
  for(U8 j=start; j<EVE_SUBFOLDER_NUM;j++)
  {
    tempPath[nOffsetOf_n] = j +'0';
    
    if(fat_rm_rf_dir(tempPath) == KWT_OK)
    {
      rtos_kprintf( "Event File Directory Deleted Success:[%s]",tempPath);
    }
    else
    {
      rtos_kprintf( "Event File Directory Deleted Failed:[%s]", tempPath);
    }
    
     
    INT ret = mkdir(tempPath,S_IRWXU);
    if(ret == 0)
    {
      rtos_kprintf( "Event File Directory Created Success:[%s]",tempPath); 
      b_head_folder_ok = 1;
    }
    else
    {
//      extern int errno;       
      char * mesg = strerror(errno);
      rtos_kprintf( "Event File Directory Created Failed:[%s]:[%s]",mesg, tempPath); 
    }
  }

  //if full then roll back to index 0, prepare for new events 
  if(tDIS32SdInfo.nEventQuantity == Q_DIS_SD_N_EVENTS)
  {
    tDIS32SdInfo.nEventIndx          = 0;
    tDIS32SdInfo.nEventSubFolder     = 0;
    tDIS32SdInfo.nEventInternalIndx  = 0;
    //delete first event 
    memset(file_event[tDIS32SdInfo.nEventIndx].fname, 0, sizeof(gEveFileFullName));

    fat_rm_rf_dir(file_event[tDIS32SdInfo.nEventIndx].fname);
    
    start_eve_idx_dis = (tDIS32SdInfo.nEventIndx + 1) %  Q_DIS_SD_N_EVENTS;
    tDIS32SdInfo.nEventQuantity = Q_DIS_SD_N_EVENTS - 1u;
  }

}

U32 event_wt_tmr1;
U32 event_wt_tmr2;
U32 event_wt_dur;
U32 event_wt_dur_max;


char *pEventPath;
FILE *pEveFIL;
U8   b_open_events;
U8   open_events_ok;
U8   open_events_nok;
U16  nOpenEventIndex;

U32 event_rd_tmr1;
U32 event_rd_tmr2;
U32 event_rd_dur;
U32 event_rd_dur_max;


void event_fat_process(void)
{
  FRESULT fr;
  EVE_INFO stEveInfo;
  
  if(b_delete_events == 1)
  {
    event_info_init();
    event_file_delete();
    b_delete_events = 0;
    enEveFatProc = FAT_INIT;
  }
  
  switch(enEveFatProc)
  {
    case FAT_IDLE:
      
    break;
    case FAT_INIT:
    {
      event_head_init();
      event_path_name_init();
      event_root_folder_scan();
      event_header_scan();
      
      event_file_scan();
      enEveFatProc = (b_event_head_ok == 0) ? SAVE_HEAD : SAVE_EVENTS;
    }
    break;
    case SAVE_HEAD:
    {
      fr = fat_file_write_new(gEveHeadFullName, (char *)&stEveHead, nEveHeadLength);
      if(fr != FR_OK)
      {
        enEveFatProc = FAT_INIT;
        nEveHeadFileWtNok++;
        rtos_kprintf(  "Event Header Saved Failed(%d)", nEveHeadLength);
      }
      else
      {
        enEveFatProc  = SAVE_EVENTS;
        b_event_head_ok = 1;
        nEveHeadFileWtOk++;
        rtos_aprintf("Event Header Saved Success(%d)", nEveHeadLength);
      }
    }
    break;
    case SAVE_EVENTS:
    {
      U8 i,j;
      T_DIS_EVENTS_ARCHIVE  *pEvent   = NULL;
      for(j=event_check_start; j<event_check_start+Q_DIS_N_EVENTS; j++)
      {
        i = j%Q_DIS_N_EVENTS;
        // get the buffer for event to read
        pEvent = dis32GetEventPtr(i);
        if((pEvent->bEveAttr & Q_DIS32_EVENT_FLAG1) != 0)
        {          
          
          stEveInfo.pEve = pEvent;
          
          memcpy((void*)&(stEveInfo.ErrFlag), (void*)&bErrFlag[i], sizeof(T_ERR_FLAG));
          stEveInfo.nHeadCrc   = stEveHead.nCRC;
          stEveInfo.nMapVarCrc = nMapVarCrc;
          
          rtos_aprintf("New event (%08x) Found in FIFO(%d)", pEvent, i);

          rtos_snprintf(gEveFileName,sizeof(gEveFileName),"%04u%02u%02u-%02uh-%02um-%02u.%03us.olev", 
                                                            pEvent->tTime.Year,  
                                                            pEvent->tTime.Mon,
                                                            pEvent->tTime.Day,
                                                            pEvent->tTime.Hour,
                                                            pEvent->tTime.Min,
                                                            pEvent->tTime.Sec,
                                                            pEvent->nHours%1000);    
        
          gEveSubFPath[nOffsetOf_n]     = tDIS32SdInfo.nEventSubFolder +'0';
          gEveFileFullName[nOffsetOf_n] = tDIS32SdInfo.nEventSubFolder +'0';
          memcpy(&gEveFileFullName[nOffsetEveName],gEveFileName, sizeof(gEveFileName));
          
          event_wt_tmr1 = getTime_getUs();
          fr = (b_event_write_method == 1) ? event_write_method1(&stEveInfo, pEvent, gEveFileFullName) : event_write_method2(&stEveInfo, pEvent, gEveFileFullName);
          event_wt_tmr2 = getTime_getUs();
          event_wt_dur  = event_wt_tmr2 - event_wt_tmr1;
          if(event_wt_dur > event_wt_dur_max)
          {
            event_wt_dur_max = event_wt_dur;
          }

          if(fr == FR_OK)
          {
            rtos_aprintf("New Event (%08x) FAT Saved Success in FIFO(%d)", pEvent,i);
            pEvent->bEveAttr &= ~Q_DIS32_EVENT_FLAG1; 
            nEveFileWtOk++;
 
            memcpy(file_event[tDIS32SdInfo.nEventIndx].fname, gEveFileFullName, sizeof(gEveFileFullName));
            if(tDIS32SdInfo.nEventQuantity < Q_DIS_SD_N_EVENTS)
            {
              tDIS32SdInfo.nEventQuantity++;
            }
            
            if(pEvent->pVarList != 0)
            {
              tDIS32SdInfo.nVarlistQuantity++;
            }
            if(pEvent->pSamples != 0)
            {
              tDIS32SdInfo.nSampleQuantity++;
            }

            
            tDIS32SdInfo.nEventIndx++;
            if(tDIS32SdInfo.nEventIndx == Q_DIS_SD_N_EVENTS)
            {
              tDIS32SdInfo.nEventIndx = 0;              
            }

            tDIS32SdInfo.nEventInternalIndx++;
            if(tDIS32SdInfo.nEventInternalIndx == EVE_NUM_OF_SUBFLODER)
            {
              tDIS32SdInfo.nEventInternalIndx = 0;
              tDIS32SdInfo.nEventSubFolder++;
              if(tDIS32SdInfo.nEventSubFolder == EVE_SUBFOLDER_NUM)
              {
                tDIS32SdInfo.nEventSubFolder = 0;
              }
            }
            
            
            if(file_event[tDIS32SdInfo.nEventIndx].fname[0] != 0)
            {
              fat_rm_rf_dir(file_event[tDIS32SdInfo.nEventIndx].fname);              
              memset(file_event[tDIS32SdInfo.nEventIndx].fname, 0, sizeof(gEveFileFullName));
              
              start_eve_idx_dis = (tDIS32SdInfo.nEventIndx + 1) %  Q_DIS_SD_N_EVENTS;
              tDIS32SdInfo.nEventQuantity = Q_DIS_SD_N_EVENTS - 1u;
            }
          }
          else
          {
            nEveFileWtNok++;
            enEveFatProc   = FAT_INIT;
            rtos_kprintf(  "New Event (%08x) FAT Saved Failed in FIFO(%d)", pEvent,i);
          }          
        }
        else
        {
          event_check_start = i;
          break;
        }
      }
      
      if(b_show_events == 1)
      {
        fat_file_show(gEveRootPath);
        b_show_events = 0;
      }

      if(b_open_events == 1)
      {
        b_open_events = 0;
        FRESULT fr = event_get_file_name( nOpenEventIndex, &pEventPath);
        if(fr == FR_OK)
        {
          event_rd_tmr1 = getTime_getUs();
          pEveFIL = fopen(pEventPath, "r");
          event_rd_tmr2 = getTime_getUs();
          event_rd_dur  = event_rd_tmr2 - event_rd_tmr1;
          if(event_rd_dur > event_rd_dur_max)
          {
            event_rd_dur_max = event_rd_dur;
          }
          if(fr == FR_OK)
          {
            open_events_ok++;
          }
          else
          {
            open_events_nok++;
          }
          
          fclose(pEveFIL);
        }
      }
      
    }
    break;
    
    default:
    break;
    
  }
}







