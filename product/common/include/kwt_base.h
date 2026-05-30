/**
 * @file kwt_base.h
 * @author liuguangyu@inovance.com
 * @brief basic functions header
 * @version 0.1
 * @date 2022-09-06
 * 
 */

#ifndef __KWT_BASE_H__
#define __KWT_BASE_H__

#include <semaphore.h>
#include <pthread.h>

#include <comm_def.h>

#ifdef __cplusplus
#if __cplusplus
extern "C"
{
#endif
#endif /* __cplusplus */

/* base common error*/
#define BASE_COMM_ERR (-1)
#define alignment_down(a, size) (a & (~(size-1)) )
#define alignment_up(a, size) ((a+size-1) & (~ (size-1)))

/* number of timer*/
#define     KWT_BASE_TIEMR_NUM      16

/* thread mutex */
typedef pthread_mutex_t OSI_MUTEX;

/* semaphore param*/
#define SEM_NO_WAIT      (0)    /* [in]  try to obtain, return if no obtain */
#define SEM_TRY_FAILED   (-2)   /* [out] try to obtain, return error code if no obtain */

#define SEM_FOREVER      (-1)   /* [in]  block to wait all the time */
#define SEM_WAIT_TIMEOUT (-3)   /* [out] block to wait for timeout */

typedef sem_t OSI_SEM;

#if 1
/**
 * @description: create thread and setup destach attribute
 * @param [in] func：pthread routine function
 * @param [in] arg：pthread routine input param, default as NULL
 * @return 0：success，-1：failure
 */
int Task_CreateThread(void *func, void *arg);
#endif

#if 0
/**
 * @description: Create a thread
 * @param [in] func：thread routine
 * @param [in] priority: thread sched priority level, value [1-99]
 * @param [in] arg：thread routine input param, default as NULL
 * @return 0：success，-1：false
 */
int Task_CreateThread(void *func, int priority, void *arg);
#endif
/**
 * @description: create mutex
 * @param [out] pMutex：handle
 * @return 0：success，-1：failure
 */
int Thread_Mutex_Create(OSI_MUTEX *pMutex);

/**
 * @description: destroy mutex
 * @param [in] pMutex：handle
 * @return 0：success，-1：failure
 */
int Thread_Mutex_Destroy(OSI_MUTEX *pMutex);

/**
 * @description: mutex lock
 * @param [in] pMutex：handle
 * @return 0：success，-1：failure
 */
int Thread_Mutex_Lock(OSI_MUTEX *pMutex);

/**
 * @description: mutex unlock
 * @param [in] pMutex：handle
 * @return 0：success，-1：failure
 */
int Thread_Mutex_UnLock(OSI_MUTEX *pMutex);

/**
 * @description: Create semaphore, only for single process, and not used for multi-process
 * @param [in] value：resource number, 0: used as mutex, >0: used as resource lock
 * @param [out] pSem：handle
 * @return 0：success，-1：failed
 */
int Semaphore_Create(unsigned int value, OSI_SEM *pSem);

/**
 * @description: Destory semaphore
 * @param [in] pSem：handle
 * @return 0：0：success，-1：false
 */
int Semaphore_Destroy(OSI_SEM *pSem);

/**
 * @description: Release semaphore, +1 operator
 * @param [in] pSem：handle
 * @return 0：success，-1：fail
 */
int Semaphore_Post(OSI_SEM *pSem);

/**
 * @description: Get semaphore, -1 operator
 * @param [in] pSem：handle
 * @param [in] waitMs：wait time, -1: forever, 0: return, >0: timeout
 * @return 0：success，-1：fail
 */
int Semaphore_Pend(OSI_SEM *pSem, int waitMs);

/**
 * @description: Get system start time
 * @param void
 * @return [out] time：unit:S
 */
unsigned int getTime_getS(void);

/**
 * @description: Get system time of bootup
 * @param void
 * @return [out] time：Unit:ms
 */
unsigned int getTime_getMs(void);

/**
 * @description: Get system time of booting
 * @param void
 * @return [out] time：Unit:us
 */
unsigned long int getTime_getUs(void);

#define     KWT_BASE_QUE_MAXSIZE     64
#define     KWT_BASE_RECT_NUM_MAX    8

/**
 * @description: Get EventTime's value, timestamp
 * @return unsigned int
 */
unsigned int GetEventTime();

/**
 * @description: Set current time as EventTime's value, timestamp
 * @return void
 */
void SetEventTime();

/******************************************************************
 *                                                                *
 *                         Queue basic functions                  *
 *                                                                *
 ******************************************************************/

typedef void(*CallBackFunc)(void *pCallBackInfo);

/* msg data */
typedef struct
{
	/* add more message data 
	......
	*/
    void *pCallBackInfo;                                /* callback entry */
    CallBackFunc pCallBackFunc;                         /* callback */

}KWT_BASE_MSGDATA_ST;

/* queue structure*/
typedef struct
{
    KWT_BASE_MSGDATA_ST msgData[KWT_BASE_QUE_MAXSIZE];
    int front;
    int rear;

}KWT_BASE_MSGQUE_ST;

KWT_BASE_MSGQUE_ST g_data_que;
OSI_MUTEX g_data_que_mux;

/**
 * @description: Message queue init
 * @return 0 success，false otherwise
 */
int InitQueue();

/**
 * @description: Message queue length
 * @param [in] pQue  
 * @return 0 success，false otherwise
 */
int QueueLength(KWT_BASE_MSGQUE_ST *pQue);

/**
 * @description: Message queue in
 * @param [in] pQue queue
 * @param [in] pInData queue out data
 * @return 0 success，false otherwise
 */
int PushQueue(KWT_BASE_MSGQUE_ST *pQue, KWT_BASE_MSGDATA_ST *pInData);

/**
 * @description: Message queue out
 * @param [in] pQue queue
 * @param [out] pOutData queue out data
 * @return 0：success，-1：fail
 */
int PopQueue(KWT_BASE_MSGQUE_ST *pQue, KWT_BASE_MSGDATA_ST *pOutData);

/* Perform system command safety */
int KWT_BASE_System_CMD(char *pCmd);


/******************************************************************
 *                                                                *
 *                         Timer fucntions                        *
 *                                                                *
 ******************************************************************/

/* timer callback */
typedef void *(pFuncTimerProcessCB)(void *args);

/* timer structure */
typedef struct
{
    int bTimeStartEnable;           /* timer start run time interval enabled, that is, how long callback again */
    int     timeStartValue;         /* timer run time interval*/
    int     bIntervalEnable;        /* timer loop enabled*/
    unsigned int    timeInterval;   /* timer loop time interval, unit: ms */
    pFuncTimerProcessCB   *pTimerProcess; /* timer callback*/
    void * cbArgs;

}KWT_BASE_TIMER_PARAM;

/**
 * @description: Timer init
 * @return 0 success，-1 failed
 */
int KWT_BASE_TimeInit();

/**
 * @description: Create timer
 * @param [in] pParam timer param
 * @return timer id return if success, -1 return if failed 
 */
int KWT_BASE_TimerCreate(KWT_BASE_TIMER_PARAM *pParam);

/**
 * @description: Enabled timer
 * @param [in] timerID timer id
 * @return 0 success，-1 failed
 */
int KWT_BASE_TimerStart(int timerID);

/**
 * @description: Destroy timer
 * @param [in] timerID timer id
 * @return 0 success，-1 failed
 */
int KWT_BASE_TimerDestroy(int timerID);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __KWT_BASE_H__ */
