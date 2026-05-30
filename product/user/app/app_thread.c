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

#include "ec1_lib_types_vrs00715.h"
#include "rtc/rtc.h"
#include "kwt_eth.h"
#include "kwt_base.h"
#include "comm_def.h"
#include "comm_error_code.h"
#include "kwt_iniparse.h"
#include "log.h"
#include "dis32.h"
#include "kwt_dismon.h"
#include "bbox.h"
#include "bbox_def.h"
#include "dis32_sampling.h"
#include "event_var_str.h"

U16 n_app_thread_cnt;
extern T_DIS_VAR_INIT aDISChartRecInit[Q_DIS_N_CHR];
extern T_DIS_VAR_INIT  aDISVarInit[Q_DIS_N_VAR];
extern T_DIS_SAMPLING_INIT aDISSampleInit[Q_DIS_N_VAR];
extern T_BBOX_VAR  aBBoxVarInit[Q_BBOX_N_VAR];
extern U32 nBBoxDefaultSamplePeriod;

extern volatile U16  nErrF1;         /**< Error flag 1 */
extern volatile U16  nErrF2;         /**< Error flag 2 */
extern volatile U16  nErrF3;         /**< Error flag 3 */
extern volatile U16  nErrF4;         /**< Error flag 4 */
extern volatile U16  nErrF5;         /**< Error flag 5 */
extern volatile U16  nErrF6;         /**< Error flag 6 */
extern volatile U16  nWarF1;         /**< Warning flag 1 */
extern volatile U16  nWarF2;         /**< Warning flag 2 */
extern volatile U16  nWarF3;         /**< Warning flag 3 */
extern volatile U16  nWarF4;         /**< Warning flag 4 */
extern volatile U16  nWarF5;         /**< Warning flag 5 */
extern volatile U16  nWarF6;         /**< Warning flag 6 */
extern volatile U16  nInfF1;         /**< Information flag 1 */
extern volatile U16  nInfF2;         /**< Information flag 1 */

/**
 * @brief Diagnostic recorder for off-line sample
 * @param vars T_VAR_CFG struct pointer
 * @param size  Number of variables list in a diagnostic record (Q_DIS_N_VAR = 68)
 * @return INT_X 
 */
INT_X Set_Event_Sample_Var_Def(T_VAR_CFG_NAME *vars, INT_X size)
{
    if (vars == NULL) {
        fprintf(stderr, "%s[%d] error\n", __func__, __LINE__);
        return KWT_ERR;   
    }

    if (size > Q_DIS_N_VAR)
        size = Q_DIS_N_VAR;

    for(INT_X i = 0; i < size; i++)
    {
        if(vars[i].nType != sizeof(CHAR_X) 
        && vars[i].nType != sizeof(INT16_X)
        && vars[i].nType != sizeof(INT_X))
        {
            return KWT_ERR;
        }
    }
    memset(aDISVarInit,0,sizeof(aDISVarInit));
    memset(aDISSampleInit,0,sizeof(aDISSampleInit));
    memset(aSampleVarString,0,sizeof(aSampleVarString));
    memset(aVarlistVarString,0,sizeof(aVarlistVarString));
    
    for(INT_X i = 0; i < size; i++)
    {
       aDISVarInit[i].nAddress =  vars[i].nAddress;
       aDISVarInit[i].nSize =  vars[i].nType;
       aDISSampleInit[i].nAddress =  vars[i].nAddress;
       aDISSampleInit[i].nType =  vars[i].nType;
       aSampleVarString[i].var_type = vars[i].nType;
       memcpy(aSampleVarString[i].name, vars[i].name, 40);
       aVarlistVarString[i].var_type = vars[i].nType;
       memcpy(aVarlistVarString[i].name, vars[i].name, 40);
    }
   
    return KWT_OK;
}

/**
 * @brief Chart recorder for on-line sample
 * @param vars  T_DIS_VAR_INIT struct pointer
 * @param size  Maximal number of monitored variables (Q_DIS_N_CHR = 67)
 * @return INT_X 
 */
INT_X Set_Online_Sample_Var_Def(T_VAR_CFG *vars, INT_X size)
{
    if (vars == NULL) {
        fprintf(stderr, "%s[%d] error\n", __func__, __LINE__);
        return KWT_ERR;   
    }
    if (size > Q_DIS_N_CHR)
        size = Q_DIS_N_CHR;

    for(INT_X i = 0; i < size; i++)
    {
        if(vars[i].nType != sizeof(CHAR_X) 
        && vars[i].nType != sizeof(INT16_X)
        && vars[i].nType != sizeof(INT_X))
        {
            return KWT_ERR;
        }
    }
    memset(aDISChartRecInit,0,sizeof(aDISChartRecInit));
    memcpy((void *)aDISChartRecInit, vars, sizeof(T_DIS_VAR_INIT) * size);

    return KWT_OK;
}

/**
 * @brief BBox recorder for BBox sample
 * @param vars T_VAR_CFG struct pointer
 * @param size Maximal Number of variables in a bbox sample(Q_BBOX_N_VAR = 70)
 * @return INT_X 
 */
INT_X Set_BBox_Sample_Var_Def(T_VAR_CFG_NAME *vars, INT_X size)
{
    if (vars == NULL) {
        fprintf(stderr, "%s[%d] error\n", __func__, __LINE__);
        return KWT_ERR;   
    }

    if (size > Q_BBOX_N_VAR)
    {
        size = Q_BBOX_N_VAR;
    }

    for(INT_X i = 0;i < size;i++)
    {
        
        if(vars[i].nType != sizeof(CHAR_X) 
        && vars[i].nType != sizeof(INT16_X)
        && vars[i].nType != sizeof(INT_X))
        {
            return KWT_ERR;
        }
    }
    memset(aBBoxVarInit,0,sizeof(aBBoxVarInit));
    memset(aBboxVarStrConst,0,sizeof(aBboxVarStrConst));
    for(INT_X i = 0;i < size;i++)
    {
       aBBoxVarInit[i].nAddress =  vars[i].nAddress;
       aBBoxVarInit[i].nType =  vars[i].nType;
       aBboxVarStrConst[i].var_type = vars[i].nType;
       memcpy(aBboxVarStrConst[i].name,vars[i].name, 40);
    }
    
    return KWT_OK;
}

/**
 * @brief Set BBox sample period
 * @param period default 100ms, min 20ms(n * 4)
 * @return INT_X 
 */
INT_X Set_BBox_Sample_Period(INT_X period)
{
    nBBoxDefaultSamplePeriod   = (period < Q_BBOX_PERIOD_MIN) ? Q_BBOX_PERIOD_MIN : period;
    nBBoxDefaultSamplePeriod   = ((nBBoxDefaultSamplePeriod+(Q_BBOX_PERIOD_MIN-1u)) / Q_BBOX_PERIOD_MIN)*Q_BBOX_PERIOD_MIN;

    return KWT_OK;
}

VOID_X realtime_update(void)
{  
  time_t cur_t;
  struct tm cur_tm;
  
  time(&cur_t);
  localtime_r(&cur_t, &cur_tm);

  RealTimeAct_T.Year = cur_tm.tm_year+1900;
  RealTimeAct_T.Mon  = cur_tm.tm_mon+1;
  RealTimeAct_T.Day  = cur_tm.tm_mday;
  RealTimeAct_T.Hour = cur_tm.tm_hour;
  RealTimeAct_T.Min  = cur_tm.tm_min;
  RealTimeAct_T.Sec  = cur_tm.tm_sec;
}

VOID_X EventUpdate(ST_EVENTS *pEve)
{
    nErrF1 = pEve->nErrF[0];    /**< Error flag 1 */
    nErrF2 = pEve->nErrF[1];    /**< Error flag 2 */
    nErrF3 = pEve->nErrF[2];    /**< Error flag 3 */
    nErrF4 = pEve->nErrF[3];    /**< Error flag 4 */
    nErrF5 = pEve->nErrF[4];    /**< Error flag 5 */
    nErrF6 = pEve->nErrF[5];    /**< Error flag 6 */

    nWarF1 = pEve->nWarF[0];    /**< Warning flag 1 */
    nWarF2 = pEve->nWarF[1];    /**< Warning flag 2 */
    nWarF3 = pEve->nWarF[2];    /**< Warning flag 3 */
    nWarF4 = pEve->nWarF[3];    /**< Warning flag 4 */    
    nWarF5 = pEve->nWarF[4];    /**< Warning flag 5 */
    nWarF6 = pEve->nWarF[5];    /**< Warning flag 6 */

    nInfF1 = pEve->nInfF[0];     /**< Information flag 1 */
    nInfF2 = pEve->nInfF[1];     /**< Information flag 2 */

}

/** Delay the execution of the current thread by the given delay in us.
 *
 *
 *  @param[in]      delay           Delay in ms
 *  @retval         VOS_NO_ERR      no error
 *  @retval         VOS_PARAM_ERR   parameter out of range/invalid
 */

void threadDelay (unsigned int delayms)
{
    struct timespec wanted_delay;
    struct timespec remaining_delay;
    struct timespec current_time;
    struct timespec target_time;
    int ret;

    wanted_delay.tv_sec     = delayms / 1000u;
    wanted_delay.tv_nsec    = (delayms % 1000) * 1000000;
    // Using absolute time to avoid program block with nanosleep
    (void)clock_gettime(CLOCK_MONOTONIC, &current_time);
    target_time.tv_sec    = current_time.tv_sec + wanted_delay.tv_sec;
    target_time.tv_nsec   = current_time.tv_nsec + wanted_delay.tv_nsec;
    if (target_time.tv_nsec >= 1000000000)
    {
        ++target_time.tv_sec;
        target_time.tv_nsec -= 1000000000;
    }
    do
    {
        pthread_testcancel();
        ret = clock_nanosleep(
                              CLOCK_MONOTONIC,
                              TIMER_ABSTIME,
                              &target_time,
                              &remaining_delay);
        // This nanosleep can block program as remaining delay can be bigger than wanted delay
        // if another thread is calling to this same function at the same time. It could get
        // interrupted all time and cannot get away from this loop
        // Danger code with nanosleep
        //ret = nanosleep(&wanted_delay, &remaining_delay);
        if (ret == -1 && errno == EINTR)
        {
            (void)clock_gettime(CLOCK_MONOTONIC, &current_time);
            target_time.tv_sec    = current_time.tv_sec + remaining_delay.tv_sec;
            target_time.tv_nsec   = current_time.tv_nsec + remaining_delay.tv_nsec;
            if (target_time.tv_nsec >= 1000000000)
            {
                ++target_time.tv_sec;
                target_time.tv_nsec -= 1000000000;
            }
            // Danger code with nanosleep
            //wanted_delay = remaining_delay;
        }
    }
    while (errno == EINTR);

}

#define APP_THREAD_CYC 10   //ms
int app_thread(void)
{
  
     prctl(PR_SET_NAME, "app");

    // dis32 lib initialization
    dis32ChartRecInit();      
    dis32SamplingInit();
    dis32ArchiveInit();
    //event trigger initial
    errTriggerInit();

    while(1)
    { 
      n_app_thread_cnt++;

      realtime_update();
      RealTime_TD48  = rtcDateTimeToTD48(&RealTimeAct_T);

      // dis32 functions group B
      dis32ChartRec(APP_THREAD_CYC);                      //online sampling

      dis32EventServiceStart(n_app_thread_cnt);

      // dis32 lib group A
      dis32SamplingFast();

      dis32SamplingSlow();
 
      //bbox chart sample process
      BBoxChartRec(APP_THREAD_CYC);
      
      //event trigger
      errTriggerService();

      threadDelay(APP_THREAD_CYC);
    }
    
    return 0;
}

/**
 * @brief User application process thread
 * @return 0 success; else fail
 */
INT_X KWT_App_Sample_Thread(void)
{
    do
    {
        Task_CreateThread(app_thread, NULL); 
    } while (0);

    return KWT_OK;
}

