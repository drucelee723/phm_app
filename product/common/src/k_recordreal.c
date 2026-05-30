#include <stdio.h>
#include <kwt_base.h>
#include <comm_def.h>

#define RECORDREAL_PATH "/mnt/emmc/recordreal.bin"

typedef struct {
    BOOL_X bUsed;
    INT_X rdreal_fd;
    OSI_MUTEX mutex;
} RECORDREAL_ST;

RECORDREAL_ST g_recordreal;

U8 recordreal_write(U8 *RecordReal_wBuf, U32 len)
{
    if (RecordReal_wBuf != NULL) {
        fprintf(stderr, "Failed to get recordreal write buffer pointer\n");
        return KWT_ERR;
    }

    Thread_Mutex_Lock(&g_recordreal.mutex);
    write(g_recordreal.rdreal_fd, RecordReal_wBuf, len);
    Thread_Mutex_UnLock(&g_recordreal.mutex);
    close(g_recordreal.rdreal_fd);
}

U8 recordreal_read(U8 *RecordReal_rBuf, U32 len)
{
    if (RecordReal_rBuf == NULL) {
        fprintf(stderr, "Failed to get recordreal read buffer pointer\n");
        return KWT_ERR;
    }

    read(g_recordreal.rdreal_fd, RecordReal_rBuf, len);
    close(g_recordreal.rdreal_fd);
}


INT_X recordreal_init()
{
    if (g_recordreal.bUsed == KWT_TRUE) {
        fprintf(stdout, "recordreal has been initialed\n");
        return KWT_ERR;
    }
    g_recordreal.rdreal_fd = open(RECORDREAL_PATH, O_RDWR | O_CREAT | O_APPEND);
    if (g_recordreal.rdreal_fd < 0)
    {
        fprintf(stderr, "Failed to open recordreal file\n");
        return KWT_ERR;
    }

    g_recordreal.bUsed = KWT_TRUE;
    Thread_Mutex_Create(&g_recordreal.mutex);
}