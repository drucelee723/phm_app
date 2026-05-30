/**
 * @file kwt_eeprom.c
 * @author liuguangyu@inovance.com
 * @brief I2C eeprom read/write
 * @version 0.1
 * @date 2023-01-16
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
#include <linux/i2c.h>
#include <linux/i2c-dev.h>

#include "kwt_base.h"
#include "kwt_log.h"
#include "comm_error_code.h"
#include "comm_def.h"
#include "kwt_eeprom.h"

#define TAG "kwt_eeprom"

#define I2C_DEV "/dev/i2c-2"
#define SLAVE_ADDR 0x52
#define I2C_M_WT    0
#define EEPROM_PAGESIZE    256

typedef struct {
    BOOL_X bInit;
    INT_X fdEeprom;
    OSI_MUTEX mutex;
} KWT_EEPROM_ATTR_ST;

KWT_EEPROM_ATTR_ST g_eepromAttr = {
    .bInit = KWT_FALSE,
    .fdEeprom = -1,
    .mutex = PTHREAD_MUTEX_INITIALIZER,
};

/**
 * @brief Eeprom messages read
 * @param [in] offset eeprom register address
 * @param [out] rx_buf user recv messages buffer
 * @param [in] size data len (max 256)
 * @return 0 if messages read success, else -1
 */
INT_X KWT_EEPROM_ReadData(const UINT_X offset, CHAR_X *rx_buf, INT_X size)
{
    struct i2c_rdwr_ioctl_data rdwr;
    CHAR_X reg_buf[2] = {0};
    INT_X ret = 0;
    static INT_X i = 0;

    if (!g_eepromAttr.bInit) {
        fprintf(stderr, "EEPROM has not been initialized yet, exit !\n");
        return KWT_ERR;
    }

    if (size > EEPROM_PAGESIZE)
        size = EEPROM_PAGESIZE;

    ioctl(g_eepromAttr.fdEeprom, I2C_TIMEOUT, 2);   //I2C timeout
    ioctl(g_eepromAttr.fdEeprom, I2C_RETRIES, 2);   //I2C retry times

    memset((void *)rx_buf, 0, size);
    rdwr.msgs = (struct i2c_msg *)malloc(2 * sizeof(struct i2c_msg));
    if (!rdwr.msgs) {
        fprintf(stderr, "%s[%d] malloc error\n", __func__, __LINE__);
        return KWT_ERR;
    }

    reg_buf[0] = offset >> 8 & 0xff;
    reg_buf[1] = offset & 0xff;
    
    rdwr.nmsgs = 2; 
    rdwr.msgs[0].addr = SLAVE_ADDR;
    rdwr.msgs[0].flags = I2C_M_WT;  //I2C write
    rdwr.msgs[0].len = 2;
    rdwr.msgs[0].buf = reg_buf;
    // rdwr.msgs[0].buf[i++] = (U8)(offset >> 8); //keep the same offset value as write data
    // rdwr.msgs[0].buf[i++] = (U8)(offset & 0xff);

    rdwr.msgs[1].addr = SLAVE_ADDR;
    rdwr.msgs[1].flags = I2C_M_RD;  //I2C read
    rdwr.msgs[1].len = size;
    rdwr.msgs[1].buf = (CHAR_X *)malloc(size);

    memset((void *)rdwr.msgs[1].buf, 0, size);

    ret = ioctl(g_eepromAttr.fdEeprom, I2C_RDWR, (unsigned long)&rdwr);
    if (ret < 0) {
        fprintf(stderr, "Failed to read data from %s\n", I2C_DEV);
        return KWT_ERR;
    }
    
    //copy msg data to rx_buf
    memcpy((void *)rx_buf, rdwr.msgs[1].buf, size);

    free(rdwr.msgs[1].buf);
    free(rdwr.msgs);
    return KWT_OK;
}

/**
 * @brief Eeprom messages write
 * @param [in] offset eeprom register address
 * @param [in] tx_buf user send messages buffer
 * @param [in] size data len (max 256)
 * @return 0 if messages write success, else -1
 */
INT_X KWT_EEPROM_WriteData(const UINT_X offset, CHAR_X *tx_buf, INT_X size)
{
    struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS];
    struct i2c_rdwr_ioctl_data rdwr;
    INT_X ret = 0;
    CHAR_X *buf = NULL;
    static INT_X i = 0;

    if (!g_eepromAttr.bInit) {
        fprintf(stderr, "EEPROM has not been initialized yet, exit !\n");
        return KWT_ERR;
    }

    if (size > EEPROM_PAGESIZE)
        size = EEPROM_PAGESIZE;

    buf = malloc(size);
    memset(buf, 0, size);
    msgs[0].buf = buf;

    msgs[0].addr = SLAVE_ADDR;
    msgs[0].flags = I2C_M_WT;  //I2C write
    msgs[0].len = 2 + size;
    msgs[0].buf[i++] = (U8)(offset >> 8);
    msgs[0].buf[i++] = (U8)(offset & 0xff);
    memcpy((void *)&msgs[0].buf[i++], tx_buf, size);

    rdwr.msgs = msgs;
    rdwr.nmsgs = 1;

    ret = ioctl(g_eepromAttr.fdEeprom, I2C_RDWR, &rdwr);
    if (ret < 0) {
        fprintf(stderr, "Failed to write data into %s\n", I2C_DEV);
        return KWT_ERR;
    }

    free(buf);

    return KWT_OK;
}

/**
 * @brief Eeprom init
 * @return 0 if eeprom device open success, else -1 
 */
INT_X KWT_EEPROM_Init()
{
    INT_X ret = -1;

    if (g_eepromAttr.bInit)
    {
        printf("%s has been initialized, exit !\n", __func__);
        return KWT_ERR;
    }

    g_eepromAttr.fdEeprom = open(I2C_DEV, O_RDWR);
    if (g_eepromAttr.fdEeprom < 0) {
        fprintf(stderr, "Failed to open %s\n", I2C_DEV);
        return KWT_ERR;
    }

    g_eepromAttr.bInit = 1;

    return KWT_OK;
}

/**
 * @brief Eeprom deinit
 * @return none
 */
VOID_X KWT_EEPROM_DeInit()
{
    close(g_eepromAttr.fdEeprom);
    g_eepromAttr.bInit = 0;
}

