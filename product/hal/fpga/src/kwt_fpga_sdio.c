/**
 * @file kwt_fpga.c
 * @author liuguangyu@inovance.com
 * @brief fpga-sdio data read/write interface
 * @version 0.1
 * @date 2022-09-21
 */

#include <stdio.h>
#include <stdbool.h>
#include <getopt.h>
#include <string.h>
#include <libgen.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <time.h>
#include <sys/mman.h>
#include <pthread.h>
#include <sched.h>
#include <limits.h>
#include "kwt_base.h"
#include "kwt_log.h"
#include "comm_error_code.h"
#include "comm_def.h"
#include "kwt_fpga.h"

#define TAG "kwt_fpga_sdio"
#define SDIO_DEV "/dev/iv_sdio3"

#define BUF_SIZE 4096

enum transf_mode {
	BY_DMA = 0,
	BY_DIRECT,
};

typedef struct sdio_arg {
	unsigned int cnt;
	unsigned int addr;
	void *buf;
	enum transf_mode mode;
	unsigned char value;
	char cmd[50];
} KWT_SDIO_ARG_ST;

KWT_SDIO_ARG_ST g_sdioArg;

typedef struct {
    BOOL_X bInit;
    OSI_MUTEX mutex;
    INT_X sdioDev;

} KWT_SDIO_ATTR_ST;

KWT_SDIO_ATTR_ST g_sdioAttr;

#define IV_SDIO_IOC_MAGIC		'S'
#define IV_SDIO_READ			_IOR(IV_SDIO_IOC_MAGIC,  1, struct sdio_arg)
#define IV_SDIO_WRITE			_IOW(IV_SDIO_IOC_MAGIC,  2, struct sdio_arg)
#define IV_SDIO_IOC_MAXNR		2

static INT_X sdioDevOpen()
{
    g_sdioAttr.sdioDev = open(SDIO_DEV, O_RDWR);
    if (g_sdioAttr.sdioDev < 0) {
        printf("Failed to open sdio device\n");
        return KWT_ERR;
    }

    return KWT_OK;
}

/**
 * @brief SDIO data write with multi-block
 * @param [in] offset   sdio data address offset
 * @param [in] len      write data length, min 4, max 4096; need 4 bytes align
 * @param [in] tx_buf   transfer data buffer 
 */
INT_X KWT_FPGA_SdioDev_Write(UINT_X offset, UINT16_X len, PCHAR_X tx_buf)
{
    int ret = 0;

    g_sdioArg.addr = offset;
    g_sdioArg.cnt = len;
    g_sdioArg.mode = BY_DMA;
    g_sdioArg.buf = tx_buf;

    Thread_Mutex_Lock(&g_sdioAttr.mutex);
    ret = ioctl(g_sdioAttr.sdioDev, IV_SDIO_WRITE, (ULONG_X)&g_sdioArg);
    Thread_Mutex_UnLock(&g_sdioAttr.mutex);
    if (ret < 0) {
        // printf("Failed to ioctl write sdio\n");
        return KWT_ERR;
    }

    return KWT_OK;
}

/**
 * @brief SDIO data read with multi-block
 * @param [in] offset   sdio data address offset
 * @param [in] len      read data length, min 4, max 4096; need 4 bytes align
 * @param [in] rx_buf   receive data buffer 
 */
INT_X KWT_FPGA_SdioDev_Read(UINT_X offset, UINT16_X len, PCHAR_X rx_buf)
{
    int ret = 0;
    
    memset(&g_sdioArg, 0, sizeof(KWT_SDIO_ARG_ST));
    g_sdioArg.addr = offset;
    g_sdioArg.cnt = len;
    g_sdioArg.mode = BY_DMA;
    g_sdioArg.buf = rx_buf;

    // Thread_Mutex_Lock(&g_sdioAttr.mutex);
    ret = ioctl(g_sdioAttr.sdioDev, IV_SDIO_READ, (ULONG_X *)&g_sdioArg); //数据全部缓存到一个buf
    // Thread_Mutex_UnLock(&g_sdioAttr.mutex);

    if (ret < 0) {
        // printf("Failed to ioctl read sdio\n");
        return KWT_ERR;
    }

    return KWT_OK;
}

/**
 * @brief SDIO device init
 * @return 0 success, else failure
 */
INT_X KWT_FPGA_SdioDev_Init()
{
    PCHAR_X tx_buf, rx_buf;

    sdioDevOpen();

    tx_buf = malloc(BUF_SIZE);
    if (tx_buf == NULL)
    {
        fprintf(stderr, "Failed to malloc tx_buf memory\n");
        return KWT_ERR;
    }

    rx_buf = malloc(BUF_SIZE);
    if (rx_buf == NULL)
    {
        fprintf(stderr, "Failed to malloc rx_buf memory\n");
        return KWT_ERR;
    }

    Thread_Mutex_Create(&g_sdioAttr.mutex);
    
    return KWT_OK;
}

/**
 * @brief Close SDIO device
 * @return none
 */
VOID_X  KWT_FPGA_SdioDev_DeInit()
{
    Thread_Mutex_Destroy(&g_sdioAttr.mutex);

    close(g_sdioAttr.sdioDev);
}