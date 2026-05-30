/**
 * @file kwt_base.c
 * @author liuguangyu@inovance.com
 * @brief basic function and common interface
 * @version 0.1
 * @date 2022-09-06
 * 
 */
#include <stdio.h>
#include <time.h>
#include <string.h>

#include <sys/time.h>
#include <sys/prctl.h>

#include "kwt_event.h"
#include "kwt_base.h"
#include "comm_error_code.h"

/**
 * @description: Get system exact time
 * @param [in] wait_ms：retrieve the timeout
 * @param [out] tp：system time
 * @return void
 */
static inline void getTimespec(int wait_ms, struct timespec *tp)
{
    time_t sec, t;
    long long nsec;

    sec = 0;
    if (wait_ms == SEM_NO_WAIT)
    {
        nsec = 0;
    }
    else if (wait_ms < 0)
    {
        nsec = (1000*10000) * 1000000LL; /* max value maybe 10000s*/
    }
    else
    {
        nsec = wait_ms * 1000000LL;
    }

    if (clock_gettime(CLOCK_REALTIME, tp) == -1)
    {
        tp->tv_sec = time(NULL) + 1;
        tp->tv_nsec = 0;
    }
    else
    {
        t = time(NULL) + 1;
        if ((int)(tp->tv_sec - t) > 30)
        {
            tp->tv_sec = t;
            tp->tv_nsec = 0;
        }
    }

    nsec += tp->tv_nsec;
    if (nsec >= 1000000000)
    {
        sec = nsec / 1000000000;
        nsec = nsec % 1000000000;
    }

    tp->tv_sec += sec;
    tp->tv_nsec = nsec;

    return;
}

#if 1
/**
 * @description: Create a thread
 * @param [in] func：thread routine
 * @param [in] arg：thread routine input param, default as NULL
 * @return 0：success，-1：false
 */
int Task_CreateThread(void *func, void *arg)
{
    pthread_t threadId;

    if (NULL == func)
    {
        printf("%s:%d null prt!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    if (0 != pthread_create(&threadId, NULL, func, arg))
    {
        printf("%s:%d pthread_create error!\n", __func__, __LINE__);
        return BASE_COMM_ERR;

    }
    /* thread detach attribute */
    pthread_detach(threadId);

    return 0;
}
#endif

#if 0
/**
 * @description: Create a thread
 * @param [in] func：thread routine
 * @param [in] priority: thread sched priority level, value [1-99]
 * @param [in] arg：thread routine input param, default as NULL
 * @return 0：success，-1：false
 */
int Task_CreateThread(void *func, int priority, void *arg)
{
    pthread_t threadId;
    struct sched_param sched_params;
    pthread_attr_t pthread_attr;

    if (NULL == func)
    {
        printf("%s:%d null prt!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    if (pthread_attr_init(&pthread_attr) != 0) 
    {
        printf("Failed to init pthread attributes\n");
        return BASE_COMM_ERR;
    }

    /* Set scheduler policy and priority of pthread */
    if (pthread_attr_setschedpolicy(&pthread_attr, SCHED_FIFO) != 0)
    {
        printf("Failed to setschedpolicy\n");
        return BASE_COMM_ERR;
    }

    sched_params.sched_priority = priority;
    if (pthread_attr_setschedparam(&pthread_attr, &sched_params) != 0)
    {
        printf("Failed to setschedparam\n");
        return BASE_COMM_ERR;
    }

    /* Use scheduling parameters of attr */
    if (pthread_attr_setinheritsched(&pthread_attr, PTHREAD_EXPLICIT_SCHED) != 0)
    {
        printf("Failed to setinheritsched\n");
        return BASE_COMM_ERR;
    }

    if (0 != pthread_create(&threadId, &pthread_attr, func, arg))
    {
        printf("%s:%d pthread_create error!\n", __func__, __LINE__);
        return BASE_COMM_ERR;

    }
    /* thread detach attribute */
    pthread_detach(threadId);

    return 0;
}
#endif
/**
 * @description: Create thread mutex
 * @param [out] pMutex：mutex handle
 * @return 0：success，-1：false
 */
int Thread_Mutex_Create(OSI_MUTEX *pMutex)
{
    if (NULL == pMutex)
    {
        printf("%s:%d null ptr!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }
    /* static initial */
    //*pMutex = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_init(pMutex, NULL);

    return 0;
}

/**
 * @description: Destroy mutex
 * @param [in] pMutex：handle
 * @return 0：success，-1：false
 */
int Thread_Mutex_Destroy(OSI_MUTEX *pMutex)
{
    if (NULL == pMutex)
    {
        printf("%s:%d null ptr!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    pthread_mutex_destroy(pMutex);

    return 0;
}

/**
 * @description: Mutex lock
 * @param [in] pMutex：handle
 * @return 0：success，-1：false
 */
int Thread_Mutex_Lock(OSI_MUTEX *pMutex)
{
    if (NULL == pMutex)
    {
        printf("%s:%d null ptr!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    pthread_mutex_lock(pMutex);
    
    return 0;
}

/**
 * @description: Mutex unlock
 * @param [in] pMutex：handle
 * @return 0：success，-1：false
 */
int Thread_Mutex_UnLock(OSI_MUTEX *pMutex)
{
    if (NULL == pMutex)
    {
        printf("%s:%d null ptr!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    pthread_mutex_unlock(pMutex);
    
    return 0;
}

/**
 * @description: Create semaphore, only for single process, and not used for multi-process
 * @param [in] value：resource number, 0: used as mutex, >0: used as resource lock
 * @param [out] pSem：handle
 * @return 0：success，-1：failed
 */
int Semaphore_Create(unsigned int value, OSI_SEM *pSem)
{
    if (NULL == pSem)
    {
        printf("%s:%d null ptr!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    /* 0 only used in process */
    if (sem_init(pSem, 0, value) != 0)
    {
        printf("%s:%d init error!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    return 0;
}

/**
 * @description: Destory semaphore
 * @param [in] pSem：handle
 * @return 0：0：success，-1：false
 */
int Semaphore_Destroy(OSI_SEM *pSem)
{
    if (NULL == pSem)
    {
        printf("%s:%d null ptr!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    if (0 != sem_destroy(pSem))
    {
        printf("%s:%d error!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    return 0;
}

/**
 * @description: Release semaphore
 * @param [in] pSem：handle
 * @return 0：success，-1：fail
 */
int Semaphore_Post(OSI_SEM *pSem)
{
    if (NULL == pSem)
    {
        printf("%s:%d null ptr!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    if (0 != sem_post(pSem))
    {
        printf("%s:%d post error!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    return 0;
}

/**
 * @description: Get semaphore
 * @param [in] pSem：handle
 * @param [in] waitMs：wait time, -1: forever, 0: return, >0: timeout
 * @return 0：success，-1：fail
 */
int Semaphore_Pend(OSI_SEM *pSem, int waitMs)
{
    struct timespec timeout;

    if (pSem == NULL)
    {
        printf("%s:%d null ptr!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    /* wait mode */
    if (SEM_FOREVER == waitMs)
    {
        if (sem_wait(pSem) != 0)
        {
            printf("%s:%d sem_wait error!\n", __func__, __LINE__);
            return BASE_COMM_ERR;
        }
    }
    else if (SEM_NO_WAIT == waitMs)
    {
        if (sem_trywait(pSem) != 0)
        {
            printf("%s:%d sem_trywait error!\n", __func__, __LINE__);
            return BASE_COMM_ERR;
        }
    }
    else
    {
        getTimespec(waitMs, &timeout);
        if (sem_timedwait(pSem, &timeout) != 0)
        {
            printf("%s:%d sem_timedwait error!\n", __func__, __LINE__);
            return SEM_WAIT_TIMEOUT;
        }
    }

    return 0;
}

/**
 * @description: Get system start time
 * @param void
 * @return [out] time：unit:S
 */
unsigned int getTime_getS(void)
{
    /*
       Retrieve special clock's time, have defined 6 kinds of clock, as below:
       CLOCK_REALTIME       system real time, from on 1970/1/1
       CLOCK_MONOTONIC      system start time, cannot be set
       CLOCK_PROCESS_CPUTIME_ID     process run time
       CLOCK_THREAD_CPUTIME_ID      thread run time
       CLOCK_REALTIME_HR    CLOCK_REALTIME another version for high exact version
       CLOCK_MONOTONIC_HR   CLOCK_MONOTONIC another version for high exact version
    */

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return ((ts.tv_sec) + ts.tv_nsec / 1000000000);
}

/**
 * @description: Get system time of booting
 * @param void
 * @return [out] time：Unit:ms
 */
unsigned int getTime_getMs(void)
{
    struct timespec ts;
    
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return ((ts.tv_sec * 1000) + ts.tv_nsec / 1000000);
}

/**
 * @description: Get system time of booting
 * @param void
 * @return [out] time：Unit:us
 */
unsigned long int getTime_getUs(void)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);

    return ((ts.tv_sec * 1000000) + ts.tv_nsec / 1000);
}


/******************************************************************
 *                                                                *
 *                         Event start timestamp                   *
 *                                                                *
 ******************************************************************/
unsigned int EventTime = 0;

/**
 * @description: Get EventTime's value, timestamp
 * @return unsigned int
 */
unsigned int GetEventTime()
{
    //printf("%s:%d GetTime:[%d] \n", __func__, __LINE__, EventTime);
    return EventTime;
}

/**
 * @description: Set current time as EventTime's value, timestamp
 * @return void
 */
void SetEventTime()
{
    EventTime = getTime_getMs();
    //printf("%s:%d SetTime:[%d] \n", __func__, __LINE__, EventTime);
}

/******************************************************************
 *                                                                *
 *                         Queue basic functions                  *
 *                                                                *
 ******************************************************************/

/**
 * @description: Message queue init
 * @return 0 success，false otherwise
 */
int InitQueue()
{
    Thread_Mutex_Create(&g_data_que_mux);

    return 0;
}

/**
 * @description: Message queue length
 * @param [in] pQue  
 * @return 0 success，false otherwise
 */
int QueueLength(KWT_BASE_MSGQUE_ST *pQue)
{
    if(NULL == pQue)
    {
        printf("%s:%d Point NULL!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    return (pQue->rear - pQue->front + KWT_BASE_QUE_MAXSIZE) % KWT_BASE_QUE_MAXSIZE;
}

/**
 * @description: Message queue in
 * @param [in] pQue queue
 * @param [in] pInData queue out data
 * @return 0 success，false otherwise
 */
int PushQueue(KWT_BASE_MSGQUE_ST *pQue, KWT_BASE_MSGDATA_ST *pInData)
{
    if(NULL == pQue || NULL == pInData)
    {
        printf("%s:%d Point NULL!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    /* check full */
    if((pQue->rear + 1) % KWT_BASE_QUE_MAXSIZE == pQue->front)
    {
        return 0;
    }

    Thread_Mutex_Lock(&g_data_que_mux);
    memcpy(&pQue->msgData[pQue->rear], pInData, sizeof(KWT_BASE_MSGDATA_ST));
    pQue->rear = (pQue->rear + 1) % KWT_BASE_QUE_MAXSIZE;
    Thread_Mutex_UnLock(&g_data_que_mux);

    return 0;
}

/**
 * @description: Message queue out
 * @param [in] pQue queue
 * @param [out] pOutData queue out data
 * @return 0：success，-1：fail
 */
int PopQueue(KWT_BASE_MSGQUE_ST *pQue, KWT_BASE_MSGDATA_ST *pOutData)
{
    if(NULL == pQue || NULL == pOutData)
    {
        printf("%s:%d Point NULL!\n", __func__, __LINE__);
        return BASE_COMM_ERR;
    }

    /* check empty*/
    if(pQue->front == pQue->rear)
    {
        printf("%s:%d Queue is empty !\n", __func__, __LINE__);
        return 0;
    }

    Thread_Mutex_Lock(&g_data_que_mux);
    memcpy(pOutData, &pQue->msgData[pQue->front], sizeof(KWT_BASE_MSGDATA_ST));
    memset(&pQue->msgData[pQue->front], 0, sizeof(KWT_BASE_MSGDATA_ST));
    pQue->front = (pQue->front + 1) % KWT_BASE_QUE_MAXSIZE;
    Thread_Mutex_UnLock(&g_data_que_mux);

    return 0;
}

/* Perform system command safely */
int KWT_BASE_System_CMD(char *pCmd)
{
    INT_X ret = KWT_OK;
    CHAR_X cCmd[256] = {0};
    CHAR_X buffer[512] = {0};
    //strncpy(cCmd,256,pCmd);
    snprintf(cCmd, 256, pCmd);
    printf("cmd: %s\n",pCmd);
    FILE *pp = popen(cCmd, "r");
    if (NULL == pp)
    {
        ret = KWT_ERR;
        printf("KWT_BASE_System_CMD Err(%d)\n", ret);
        return ret;
    }

    while(fgets(buffer, sizeof(buffer), pp) != NULL)
    {
        printf("%s\n", buffer);
    }
 
    pclose(pp);

    return ret;
}

/******************************************************************
 *                                                                *
 *                         Timer fucntions                        *
 *                                                                *
 ******************************************************************/

typedef struct
{
    int     bTimerUsed;
    int     bTimeStart;         /* timer start flag */
    int     bTSEnd;             /* timer interval end flag */
    unsigned int lastTime;      /* last timestamp */
    unsigned int curTime;       /* current timestamp*/
    unsigned int startTime;     /* timer start run timestamp*/

}KWT_BASE_TIMER_INFO;

typedef struct
{
    int     bInit;
    OSI_MUTEX mux;
    KWT_BASE_TIMER_INFO  timerInfo[KWT_BASE_TIEMR_NUM];
    KWT_BASE_TIMER_PARAM timerParam[KWT_BASE_TIEMR_NUM];

}KWT_BASE_TIMER_ATTR;

KWT_BASE_TIMER_ATTR g_timerAttr;

/**
 * @description: Create timer
 * @param [in] pParam timer param
 * @return timer id return if success, -1 return if failed 
 */
int KWT_BASE_TimerCreate(KWT_BASE_TIMER_PARAM *pParam)
{
    if(NULL == pParam)
    {
        printf("%s:%d KWT_BASE_TimerCreate error, empty point!\n", __func__, __LINE__);
        return -1;
    }

    if(NULL == pParam->pTimerProcess)
    {
        printf("%s:%d KWT_BASE_TimerCreate error, invalid funcCB pointer!\n", __func__, __LINE__);
        return -1;
    }

    int timerID = 0;
    int ret = 0;

    Thread_Mutex_Lock(&g_timerAttr.mux);
    do{
        for(timerID = 0; timerID < KWT_BASE_TIEMR_NUM; timerID++)
        {
            if(!g_timerAttr.timerInfo[timerID].bTimerUsed)
            {
                break;
            }
        }

        /* check full */
        if(KWT_BASE_TIEMR_NUM == timerID)
        {
            printf("%s:%d KWT_BASE_TimerCreat error, The timer is full!\n", __func__, __LINE__);
            ret = -1;
            break;
        }

        memcpy(&g_timerAttr.timerParam[timerID], pParam, sizeof(KWT_BASE_TIMER_PARAM));
        g_timerAttr.timerInfo[timerID].bTimerUsed = 1;
        ret = timerID;
    }while(0);
    Thread_Mutex_UnLock(&g_timerAttr.mux);
    return ret;
}

/**
 * @description: Enabled timer
 * @param [in] timerID timer id
 * @return 0 success，-1 failed
 */
int KWT_BASE_TimerStart(int timerID)
{
    if(!g_timerAttr.timerInfo[timerID].bTimerUsed)
    {
        printf("%s:%d KWT_BASE_TimerStart error, The timer has not been created!\n", __func__, __LINE__);
        return -1;
    }

    g_timerAttr.timerInfo[timerID].bTimeStart = 1;

    return 0;
}

/**
 * @description: Destroy timer
 * @param [in] timerID timer id
 * @return 0 success，-1 failed
 */
int KWT_BASE_TimerDestroy(int timerID)
{
    if(timerID < 0)
    {
        printf("%s:%d KWT_BASE_TimerDestroy error, invalid timer ID!\n", __func__, __LINE__);
        return -1;
    }

    Thread_Mutex_Lock(&g_timerAttr.mux);
    memset(&g_timerAttr.timerInfo[timerID], 0, sizeof(KWT_BASE_TIMER_INFO));
    memset(&g_timerAttr.timerParam[timerID], 0, sizeof(KWT_BASE_TIMER_PARAM));
    Thread_Mutex_UnLock(&g_timerAttr.mux);

    return 0;
}

/**
 * @description: timer routine thread
 * @param [in] arg input param
 * @return 0 success，-1 failed
 */
void *KWT_base_timer_process(void *arg)
{
    int timerID = 0;
    int CBFuncFlag = 0;
    int destroyFlag = 0;

    prctl(PR_SET_NAME, "TIMER");

    KWT_BASE_TIMER_INFO  *pTimerInfo = NULL;
    KWT_BASE_TIMER_PARAM *pTimerParam = NULL;

    while(g_timerAttr.bInit)
    {
        for(timerID = 0; timerID < KWT_BASE_TIEMR_NUM; timerID++)
        {

            pTimerInfo = &g_timerAttr.timerInfo[timerID];
            pTimerParam = &g_timerAttr.timerParam[timerID];

            Thread_Mutex_Lock(&g_timerAttr.mux);

            if(pTimerInfo->bTimerUsed && pTimerInfo->bTimeStart)
            {
                pTimerInfo->curTime = getTime_getMs();

                /* enabled timer start run time interval*/
                if(pTimerParam->bTimeStartEnable && !pTimerInfo->bTSEnd)
                {
                    if(0 == pTimerInfo->startTime)
                    {
                        pTimerInfo->startTime = pTimerInfo->curTime;
                    }

                    if(pTimerInfo->curTime - pTimerInfo->startTime >= pTimerParam->timeStartValue)
                    {
                        if(NULL !=  pTimerParam->pTimerProcess)
                        {
                            CBFuncFlag = 1;
                        }
                        pTimerInfo->bTSEnd = 1;
                        pTimerInfo->lastTime = pTimerInfo->curTime;
                    }
                }
                /* loop run */
                else
                {             
                    if(0 == pTimerInfo->lastTime)
                    {
                        pTimerInfo->lastTime = pTimerInfo->curTime;
                    }

                    if(pTimerInfo->curTime - pTimerInfo->lastTime >= pTimerParam->timeInterval)
                    {
                        if(NULL !=  pTimerParam->pTimerProcess)
                        {
                            CBFuncFlag = 1;
                        }

                        //pTimerInfo->lastTime = pTimerInfo->curTime;
                        pTimerInfo->lastTime = 0;
                        
                        /* auto destroy*/
                        if (!pTimerParam->bIntervalEnable)
                        {
                            destroyFlag = 1;
                        }
                    }
                }
            }
            Thread_Mutex_UnLock(&g_timerAttr.mux);

            if(1 == CBFuncFlag)
            {
                pTimerParam->pTimerProcess(pTimerParam->cbArgs);
                CBFuncFlag = 0;
            }
            if(1 == destroyFlag)
            {
                printf("%s:%d timeInterval:%d timerID:%d\n", __func__, __LINE__, pTimerParam->timeInterval, timerID);
                memset(pTimerInfo, 0, sizeof(KWT_BASE_TIMER_INFO));
                memset(pTimerParam, 0, sizeof(KWT_BASE_TIMER_PARAM));
                destroyFlag = 0;
            }
            usleep(10 * 1000);
        }
        usleep(10 * 1000);
    }

    return (void*)0;
}

/**
 * @description: Timer init
 * @return 0 success, -1 failed
 */
int KWT_BASE_TimeInit()
{
    int ret = -1;

    memset(&g_timerAttr, 0 , sizeof(KWT_BASE_TIMER_ATTR));
    g_timerAttr.bInit = 1;

    Thread_Mutex_Create(&g_timerAttr.mux);

    ret = Task_CreateThread(KWT_base_timer_process, NULL);
    if(ret)
    {
       printf("%s:%d Task_CreateThread error!\n", __func__, __LINE__);
       return -1;
    }

    return 0;
}

