/**
 * @file main.c
 * @author liuguangyu@inovance.com
 * @brief main entry for application
 * @version 0.1
 * @date 2022-09-29
 *  
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/prctl.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/time.h>

#include "ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "rtc/rtc.h"
#include "kwt_eth.h"
#include "kwt_base.h"
#include "comm_def.h"
#include "comm_error_code.h"
#include "kwt_iniparse.h"
#include "log.h"
#include "dis32.h"

#include "ec1_lib_params_vrs00770/parameters.h"
#include "event_cfg/event_cfg.h"


U16 n_fat_thread_cnt;
I16 s12;

int fat_thread(void)
{ 
    prctl(PR_SET_NAME, "fat");
    
    paramemterInit();
    parInit();   // init parameter
    eventCfgInit();
#if defined FAT
    fat_app_init();
#endif
#if defined EVENT_FAT
    event_fat_init();
    event_head_init();
#endif
#if defined BBOX_FAT
    bbox_fat_init();
#endif
    dis32NvmemInit();

    while(1)
    {
      n_fat_thread_cnt++;
      
      #if defined EVENT_FAT 
      //printf("%s[%d]\n", __func__, __LINE__);
      event_fat_process();
      fat_dis32SDReadEventProcess();
      fat_dis32SDReadAttchProcess();
      // Dis32 - events - clear archive
      if (s12 == 1)
      {
        s12 = 0;
        dis32ArchiveClear();
      }
      #endif
        
      //initial after RTC ready
      #if defined BBOX_FAT  
        //printf("%s[%d]\n", __func__, __LINE__);
        bbox_fat_process();
        fat_BBoxSDReadProcess();
        BBoxClear();
        BBoxChartReConfig(); 
      #endif    
      
      parService();    //parameter service

    }
    
    return 0;
}

/**
 * @brief ethernet data packet process init
 * @return 0 success; else fail
 */
INT_X KWT_Fat_Thread_Init(void)
{
    do
    {
        Task_CreateThread(fat_thread, NULL); 
    } while (0);

    return KWT_OK;
}

