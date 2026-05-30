#include <stdio.h>
#include <string.h>
#include <errno.h> 

#include "dis32_archive_fat.h"
#include "fat_app.h"
#include "log.h"

#define  rtos_kprintf  log_t_i
#define  rtos_aprintf  log_t_i

void fat_test(void);

U32 FileSysInitOk;
U32 FileSysInitNok;
U8  b_format_cmd   = 0;
U8  b_show_files   = 0;
U16 nMapVarCrc;

typedef struct
{
  U32 dwAdrStart;
  U32 dwAdrEnd;
  U16 wCrc;
  U16 wVoid;
} T_HEX_CRC;

U16 getMapVarCrc(U8 *pMapVarStart)
{
  U16 crc = 0;
  U32 tmp = 0;
  U32 len = 0;
  
  if ((U32)pMapVarStart >= 0 && (U32)pMapVarStart < 0x400000LU && (pMapVarStart)[0] == 44) 
  {
    if (((pMapVarStart)[1]) & 4) 
    {
      if (((pMapVarStart)[1]) & 0x10) 
      {
        tmp = ((U32)(pMapVarStart[10])<<0) + ((U32)(pMapVarStart[11])<<8) + ((U32)(pMapVarStart[12])<<16) + ((U32)(pMapVarStart[13])<<24);
        pMapVarStart += (14LU + tmp);
      }
      else 
      {
        tmp = ((U32)(pMapVarStart[6])<<0) + ((U32)(pMapVarStart[7])<<8);
        pMapVarStart += (8LU + tmp);
      }
      tmp = ((U32)(pMapVarStart[0])<<0) + ((U32)(pMapVarStart[1])<<8) + ((U32)(pMapVarStart[2])<<16) + ((U32)(pMapVarStart[3])<<24);
      if (tmp == 0xAA4444AA) 
      {
        len = ((U32)(pMapVarStart[4])<<0) + ((U32)(pMapVarStart[5])<<8);
        if (len < 32)
        {
          pMapVarStart += 8LU;
    		  pMapVarStart += (len-1)*sizeof(T_HEX_CRC);
    		  crc = ((U16)(pMapVarStart[8])<<0) + ((U16)(pMapVarStart[9])<<8);
        }
      }
    }
  }
  return crc;
}

FRESULT fat_file_write_new(const TCHAR* path, char *pbuf, uint32_t len)
{
  FILE *pFile;            /* File object */
  uint32_t byteswritten = 0; 
  FRESULT fr = FR_OK;
  /*##-- Create and Open a new text file object with write access #####*/
  pFile = fopen(path, "wb+");
  if(pFile != NULL)
  {
    /*##-- Write data to the text file ################################*/  
#if 0
    for(U16 i=0;i<len; i+=16)
    {
      U16 *pdata = (U16*)&pbuf[i];
      rtos_aprintf("%04x: %04x %04x %04x %04x %04x %04x %04x %04x", i, pdata[0],pdata[1],pdata[2],pdata[3],pdata[4],pdata[5],pdata[6],pdata[7]);
    } 
#endif
    byteswritten = fwrite(pbuf, len, 1, pFile);
  }
  /*##-- Close the open text file #############################*/
  fclose(pFile);

  if(1 != byteswritten)
  {
    fr = FR_ERR;
    rtos_kprintf( "file [%s] write new failed! \n",path); // write failed
  }
  else
  {
    rtos_aprintf("file [%s] write success! sz=%d\n",path, byteswritten); // write success
  }
	return fr;

}

FRESULT fat_file_write_append(const TCHAR* path, char *pbuf, uint32_t len)
{
  FILE *pFile;            /* File object */
  uint32_t byteswritten = 0; 
  FRESULT fr = FR_OK;
  /*##-- Create and Open a new text file object with write access #####*/
  pFile = fopen(path, "ab+");
  if(pFile != NULL)
  {
    /*##-- Write data to the text file ################################*/  
#if 0
    for(U16 i=0;i<len; i+=16)
    {
      U16 *pdata = (U16*)&pbuf[i];
      rtos_aprintf("%04x: %04x %04x %04x %04x %04x %04x %04x %04x", i, pdata[0],pdata[1],pdata[2],pdata[3],pdata[4],pdata[5],pdata[6],pdata[7]);
    } 
#endif
    byteswritten = fwrite(pbuf, len, 1, pFile);
  }
  /*##-- Close the open text file #############################*/
  fclose(pFile);

  if(len != byteswritten)
  {
    fr = FR_ERR;
    rtos_kprintf( "file [%s] write append failed! \n",path); // write failed
  }
  else
  {
//    rtos_aprintf("file [%s] write success! sz=%d\n",path, byteswritten); // write success
  }
	
	return fr;

}

FRESULT fat_file_write_seek(const TCHAR* path, FSIZE_t ofs,char *pbuf, uint32_t len)
{
  FILE *pFile;            /* File object */
  uint32_t byteswritten = 0; 
  FRESULT fr = FR_OK;
  /*##-- Create and Open a new text file object with write access #####*/
  pFile = fopen(path,"ab+");
  if(pFile != NULL)
  {
    /*##-- Write data to the text file ################################*/  
#if 0
    for(U16 i=0;i<len; i+=16)
    {
      U16 *pdata = (U16*)&pbuf[i];
      rtos_aprintf("%04x: %04x %04x %04x %04x %04x %04x %04x %04x", i, pdata[0],pdata[1],pdata[2],pdata[3],pdata[4],pdata[5],pdata[6],pdata[7]);
    } 
#endif
    
    INT ret = fseek(pFile, ofs, SEEK_SET);
    
    if(ret == 0)
    {
      byteswritten = fwrite(pbuf, len, 1, pFile);
    }
  }
  /*##-- Close the open text file #############################*/
  fclose(pFile);

  if(len != byteswritten)
  {
    fr = FR_ERR;
    rtos_kprintf( "file [%s] write append failed!\n",path); // write failed
  }
  else
  {
//    rtos_aprintf("file [%s] write success! ofs = %d, sz=%d\n",path, ofs, byteswritten); // write success
  }
	
	return fr;

}

UINT fat_file_write_buffer( FILE* fp, const void* buff, UINT btw)
{
  UINT bw; 
#if 0
  for(U16 i=0;i<btw; i+=16)
  {
   U16 *pdata = (U16*)&buff[i];
   rtos_aprintf("%04x: %04x %04x %04x %04x %04x %04x %04x %04x", i, pdata[0],pdata[1],pdata[2],pdata[3],pdata[4],pdata[5],pdata[6],pdata[7]);
  } 
#endif

  bw = fwrite(buff, btw, 1, fp);  
  bw *= btw; 

  return bw;
}

void fat_app_init(void)
{
  b_format_cmd   = 0;
  b_show_files   = 0;
  FileSysInitOk  = 0;
  FileSysInitNok = 0;
//  nMapVarCrc = getMapVarCrc((U8*)DF_M96_ADRESS);
  nMapVarCrc = 0x2222;
  rtos_kprintf(  "Variable Table CRC: %04X", nMapVarCrc);
}

void fat_file_show(char *path)
{
  DIR           *pDirInfo;
  struct dirent *pDirentp;

  pDirInfo = opendir((const char*)path);
  if(pDirInfo != NULL)
  {
    while(1)
    {
      pDirentp = readdir(pDirInfo);
      if(pDirentp != NULL)
      {
        rtos_aprintf("File Name : %s", pDirentp->d_name);
      }
      else
      {
        break;
      }
    }
  }
  
  closedir(pDirInfo);
}


#include <sys/stat.h>
#include <dirent.h>
#include <fcntl.h>
 
/**

*Recursively delete the directory (delete the directory and the files and directories contained in the directory)

*@ dir: The absolute path of the directory to be deleted

*/
int fat_rm_rf_dir(const char *dir)
{
	char cur_dir[] = ".";
	char up_dir[] = "..";
	char dir_name[128];
	DIR *dirp;
	struct dirent *dp;
	struct stat dir_stat;
 
	// The directory passed in by the parameter does not exist, and is returned directly
	if ( 0 != access(dir, F_OK) ) 
	{
		return 0;
	}
 
	// Failed to get directory properties, error returned
	if ( 0 > stat(dir, &dir_stat) ) 
	{
		perror("get directory stat error");
		return -1;
	}
 
	if ( S_ISREG(dir_stat.st_mode) ) 
	{	// Delete ordinary files directly
		remove(dir);
	} 
	else if ( S_ISDIR(dir_stat.st_mode) ) 	
	{	// Directory file, recursively delete the contents in the directory
		dirp = opendir(dir);
		while ( (dp=readdir(dirp)) != NULL ) 
    {
			// Ignore. and
			if ( (0 == strcmp(cur_dir, dp->d_name)) || (0 == strcmp(up_dir, dp->d_name)) ) 
      {
				continue;
			}
			
			sprintf(dir_name, "%s/%s", dir, dp->d_name);
			fat_rm_rf_dir(dir_name);   // Recursively call
		}
		closedir(dirp);
 
		rmdir(dir);		// delete non-empty directory
	} 
  else 
  {
		perror("unknow file type!");	
	}
	
	return 0;
}

void file_delete(const char *path, const char *name)
{
  char *p;
  char fpath[100];
  DIR           *pDirInfo;
  struct dirent *pDirentp;

  pDirInfo = opendir(path);
  if(pDirInfo != NULL)/* directory information are in DirInfo*/
  {
    while(1)  /* File information are in FilInfo*/
    {
      pDirentp = readdir(pDirInfo);
      if(pDirInfo != NULL)
      {
        // printf("%s[%d] d_type=%d\n", __func__, __LINE__, pDirentp->d_type);
        if (pDirentp->d_type == DT_REG)
        {
          // printf("d_name=%s name=%s\n", pDirentp->d_name, name);
          p = strstr(pDirentp->d_name, name);
          if(p != NULL)
          {
          
            strcpy(fpath,path);
            strcat(fpath,"/");
            strcat(fpath,pDirentp->d_name);
            // printf("fpath=%s\n", fpath);
            if(remove(fpath) == 0)
            {
              rtos_kprintf("delete file: %s", fpath);
              break;
            }
            else
            {
              rtos_kprintf("delete error: %s", fpath);
              break;
            }
          } //end if(p != NULL)
        } //end if (pDirentp->d_type == DT_REG)
        // printf("kwt:%s[%d]\n", __func__, __LINE__);
      }
      else
      {
        break;
      }
    }
    
    closedir(pDirInfo);
  }

}

// 0 - ok 
FRESULT fat_get_file(U16 file_idx, char * suffix, char * filename)
{
  FRESULT result = FR_NO_FILE;
  struct dirent *pDirentp;
  U16 i=0;
  char *p;

  DIR *pDirInfo = opendir("/mnt/emmc");  
  
  if(pDirInfo != NULL)/* directory information are in DirInfo*/
  {
    while(1)
    {
      //print the path
      pDirentp = readdir(pDirInfo);
      if(pDirentp != NULL)
      {
        p = strstr(pDirentp->d_name, suffix);
        if(p != NULL)
        {
          if(file_idx == i)
          {
            memcpy(filename, pDirentp->d_name, strlen(filename));
            result = FR_OK;
            break;
          }
          i++;
        }
      }
    }
  }

  return result;
}






Bool b_fat_create_dir = 0;
Bool b_fat_delete_dir = 0;
Bool b_fat_write_file = 0;
Bool b_fat_show_files = 0;
char n_fat_write_file = 0;

char buffer[] = "0123456789abcdefghijklmnopqrstuvwxyz";


U8 b_fat_read_file;
U32 event_rd_tmr1[4];
U32 event_rd_tmr2[4];
U32 event_rd_dur[4];
U8 n_fat_open_err;
U8 n_fat_mkdir_err;

FILE  *pFILE;



void fat_test(void)
{
  FRESULT fr = FR_OK;
  int ret;
  #if 1
  char file_name[] = "/mnt/emmc/event/x/test_xx.test";
  char file_path[] = "/mnt/emmc/event/x";
  
  if(b_fat_create_dir == 1)
  {
    for(U8 path_cnt=0;path_cnt<10;path_cnt++)
    {
      //unmask(0);
      ret = mkdir(file_path,S_IRWXU);
      if(ret == 0)
      {
        for(U8 name_cnt=0;name_cnt<100;name_cnt++)
        {
          snprintf(file_name,sizeof(file_name),"/mnt/emmc/event/%u/test_%02u.test",path_cnt, name_cnt);    
          fr = fat_file_write_new((const char *)file_name, buffer, sizeof(buffer));    
        }
      }
      else
      {
        n_fat_mkdir_err++;
//        extern int errno;       
        char * mesg = strerror(errno);
        rtos_kprintf("mkdir error:%s/n",mesg); 
      }
    }

    b_fat_create_dir = 0;    
  }
  
  if(b_fat_read_file == 1)
  {
    
    event_rd_tmr1[0] = getTime_getUs();
    pFILE = fopen("/mnt/emmc/event/0/test_00.test", "wb+");
    if(pFILE == NULL)
    {
      n_fat_open_err++;
    }
    event_rd_tmr2[0] = getTime_getUs();
    event_rd_dur[0] = event_rd_tmr2[0] - event_rd_tmr1[0];
    fclose(pFILE);

    event_rd_tmr1[1] = getTime_getUs();
    pFILE = fopen("/mnt/emmc/event/0/test_99.test", "wb+");
    if(pFILE == NULL)
    {
      n_fat_open_err++;
    }
    event_rd_tmr2[1] = getTime_getUs();
    event_rd_dur[1]  = event_rd_tmr2[1] - event_rd_tmr1[1];
    fclose(pFILE);
    
    event_rd_tmr1[2] = getTime_getUs();
    pFILE = fopen("0:/event/9/test_00.test", "wb+");
    if(pFILE == NULL)
    {
      n_fat_open_err++;
    }
    event_rd_tmr2[2] = getTime_getUs();
    event_rd_dur[2]  = event_rd_tmr2[2] - event_rd_tmr1[2];
    fclose(pFILE);

    event_rd_tmr1[3] = getTime_getUs();
    pFILE = fopen("/mnt/emmc/event/9/test_99.test", "wb+");
    if(pFILE == NULL)
    {
      n_fat_open_err++;
    }
    event_rd_tmr2[3] = getTime_getUs();
    event_rd_dur[3]  = event_rd_tmr2[3] - event_rd_tmr1[3];
    fclose(pFILE);

    b_fat_read_file = 0;

  }
#endif
  
  if(b_fat_write_file == 1)
  {
    char file_name[] = "/mnt/emmc/test/test_xx.test";
    snprintf(file_name,sizeof(file_name),"/mnt/emmc/test/test_%02u.test",n_fat_write_file);    
    fr = fat_file_write_new(file_name, buffer, sizeof(buffer));    
    b_fat_write_file = 0;
    if(fr == FR_OK)
    {
      n_fat_write_file++;
    }
  }

  if(b_fat_show_files == 1)
  {
    fat_file_show("/mnt/emmc/test");
    b_fat_show_files = 0;
  }

  if(b_fat_delete_dir == 1)
  {
    fr = fat_rm_rf_dir("/mnt/emmc/test"); 
    b_fat_delete_dir = 0;
  }

  if(b_fat_create_dir == 1)
  {
    ret = mkdir("/mnt/emmc/test",S_IRWXU); 
    b_fat_create_dir = 0;
    if(ret != 0)
    {
//      extern int errno;       
      char * mesg = strerror(errno);
      rtos_kprintf("mkdir error:%s/n",mesg); 
    }
  }

  if(fr != FR_OK)
  {
    rtos_kprintf( "fat test failed, fr=%d\n", fr); // fat test failed
  }
}



