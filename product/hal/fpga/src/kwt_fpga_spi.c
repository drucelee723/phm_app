/**
 * @file kwt_fpga_spi.c
 * @author liuguangyu@inovance.com
 * @brief fpga-spi data read/write interface
 * @version 0.2
 * @date 2022-12-13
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
#include <linux/spi/spidev.h> 

#include "kwt_base.h"
#include "log.h"
#include "comm_error_code.h"
#include "comm_def.h"
#include "kwt_fpga.h"
#include "crc16/crc16.h"

#define TAG "kwt_fpga_spi"

#define SPI_DEV "/dev/spidev1.1"

/**
 * spi address map table
 * ----------------------------------------------------------------------------------------
 * | 16 | 15 | 14 | 13 | 12 | 11 | 10 | 9 | 8 | 7 | 6 | 5 | 4 |   3   |   2  |  1  |  0  |
 * |<------------------------ 12bit --------------------------><--- 2bit ---><--- 2bit --->
 * ----------------------------------------------------------------------------------------
 */

typedef struct {
    BOOL_X bInit;
    OSI_MUTEX mutex;
    INT_X spi_dev_fd;
    SPI_PARAMS_ST spi_params;
    SPI_OP_BIT_EN op_bit;
    SPI_CMD_RW_EN rw_cmd;
} KWT_FPGA_SPI_ATTR_ST;

KWT_FPGA_SPI_ATTR_ST g_spiAttr = {
    .bInit = KWT_FALSE,
    .mutex = PTHREAD_MUTEX_INITIALIZER,
    .spi_params = {
        .dev = SPI_DEV,
        .mode = SPI_MODE_0,
        .bits = 8,
        .delay = 0,
        .speed = 25000000, //Hz
        .size = 4, 
    },
};

SPI_PARAMS_ST *params = &g_spiAttr.spi_params;

static INT_X spi_xfer(const CHAR_X *tx, const CHAR_X *rx)
{
    INT_X ret = -1;

   // printf("bits per word: %d\n", params->bits);
   // printf("max speed: %d Hz (%d MHz)\n", params->speed, params->speed / 1000 / 1000); 
   // printf("data size: %d\n", params->size);

    struct spi_ioc_transfer tr = {
        .tx_buf     = (unsigned long)tx, //发送数据缓存
        .rx_buf     = (unsigned long)rx, //接收数据缓存
        .len        = params->size,     //数据长度
        .speed_hz   = params->speed,    //通讯速率
    };

    Thread_Mutex_Lock(&g_spiAttr.mutex);
    ret = ioctl(g_spiAttr.spi_dev_fd, SPI_IOC_MESSAGE(1), &tr);
    Thread_Mutex_UnLock(&g_spiAttr.mutex);
    if (ret < 0) {
        fprintf(stderr, "Failed to send SPI message\n");
        return ret;
    }
}

/**
 * @brief FPGA register address to read value
 * @param [in]  offset      offset address   
 * @param [in]  size        read data size
 * @param [out] recv_data   receive message data
 * @return 0 if success, -1 if failed;
 */
INT_X KWT_FPGA_SpiDev_Read(UINT_X offset, UINT16_X size, UINT16_X *recv_data)
{
    CHAR_X *tx_buf;
	CHAR_X *rd_msg;
	INT_X ret = -1;
    UINT16_X crc = 0, crc_2 = 0, crc_3 = 0, crc_4 = 0;
    UINT_X i;
    
    tx_buf = (CHAR_X *)malloc(params->size);
    rd_msg = (CHAR_X *)malloc(params->size);

    memset(tx_buf, 0, params->size);
    memset(rd_msg, 0, params->size);

    tx_buf[0] = offset >> 4;
    tx_buf[1] = offset << 4 | (OP_REG_WRT << 2);   //read data operate b[3:2] set 0 always
    tx_buf[1] |= RD_CMD;

    for (i = 0; i < 1; i++) {
        crc = crc16ArrayByte(tx_buf, 4);    //ARM send data crc value
        // printf("CRC-1=%#x\n", crc);
        tx_buf[2] = 0;
        tx_buf[3] = 0;
        tx_buf[4] = crc >> 8 & 0xff;
        tx_buf[5] = crc & 0xff;
        ret = spi_xfer(tx_buf, rd_msg);
        if (ret < 0) {
            fprintf(stderr, "Failed to read out data from fpga\n");
            return ret;
        }
        
        *recv_data =  rd_msg[2] << 8 | rd_msg[3];
        // log_f_d("spi rx data=%#x[%#x]\n", *recv_data, offset);
        crc_4 = crc16ArrayByte(&rd_msg[2], 2);  //ARM count out crc value received data
        crc_2 = rd_msg[4] << 8 | rd_msg[5]; //ARM get back crc value which is count out MISO-data from FPGA

        crc_3 = rd_msg[6] << 8 | rd_msg[7]; //ARM get back crc value which is count out MOSI-data from FPGA
        // printf("CRC-1=%#x CRC-2=%#x CRC-3=%#x CRC-4=%#x\n", crc, crc_2, crc_3, crc_4);
        if ((crc == crc_3) && (crc_4 == crc_2)) 
        {
            break;
        }
        else 
        {
            log_f_d("%s[%d]: failed to get CRC value, CRC-1=%#x CRC-2=%#x CRC-3=%#x CRC-4=%#x\n", 
				__func__, __LINE__, crc, crc_2, crc_3, crc_4);
        }
    }
    
    free(tx_buf);
    free(rd_msg);
	return 0;
}

/**
 * @brief FPGA register address to write value
 * @param [in] offset       offset address
 * @param [in] size         user data length
 * @param [in] op_bit       spi message bit operate enum
 * @param [in] send_data    send message data from user	
 * @return 0 if success, -1 if failed
 */
INT_X KWT_FPGA_SpiDev_Write(UINT_X offset, UINT16_X size, SPI_OP_BIT_EN op_bit, UINT16_X *send_data)
{
    CHAR_X *tx_buf, *rx_buf;
	INT_X ret = -1;
    UINT16_X crc = 0, crc_3 = 0;
    UINT_X i;

    tx_buf = (CHAR_X *)malloc(params->size);
    rx_buf = (CHAR_X *)malloc(params->size);

    memset(tx_buf, 0, params->size);
    memset(rx_buf, 0, params->size);

    tx_buf[0] = offset >> 4;                 	//address used b[15:4]
    tx_buf[1] = offset << 4 | (op_bit << 2);	//operate bit used b[3:2]
    tx_buf[1] |= WR_CMD;                     	//cmd bit used b[1:0]
    tx_buf[2] = *send_data >> 8;                //high 8bit data          
    tx_buf[3] = *send_data & 0xff;              //low 8bit data   

    for (i = 0; i < 1; i++) {
        crc = crc16ArrayByte(tx_buf, 4);
        // printf("CRC-1=%#x\n", crc);
        tx_buf[4] = crc >> 8 & 0xff;
        tx_buf[5] = crc & 0xff;
        ret = spi_xfer(tx_buf, rx_buf);
        if (ret < 0) {
            fprintf(stderr, "failed to send data for fpga\n");
            return ret;
        }
        crc_3 = rx_buf[6] << 8 | rx_buf[7];
        // printf("CRC-1=%#x CRC-3=%#x\n", crc, crc_3);
        if (crc != crc_3) {
            log_t_d("%s[%d]: failed to get CRC value, CRC-1=%#x CRC-3=%#x\n", __func__, __LINE__, crc, crc_3);
            // return KWT_ERR;
        }
        else break;
    }

    free(tx_buf);
    free(rx_buf);
	return 0;
}

/**
 * @brief Set spi message options
 * @param [in] speed    spi max speed(hz)
 * @param [in] size     spi data size
 * @return SPI_PARAMS_ST pinter if success, NULL if failed
 */
static INT_X KWT_FPGA_SpiDev_SetOpt(UINT_X speed, UINT_X size)
{
    int ret = 0;

    params->mode = g_spiAttr.spi_params.mode;
    params->bits = g_spiAttr.spi_params.bits;
    params->speed = speed;
    params->size  = size;

    /* Set spi mode */
	ret = ioctl(g_spiAttr.spi_dev_fd, SPI_IOC_WR_MODE, &params->mode);
	if (ret == KWT_ERR) {
		fprintf(stderr, "Failed to set SPI_IOC_WR_MODE\n");
		return ret;
	}

	/* Get spi mode */
	ret = ioctl(g_spiAttr.spi_dev_fd, SPI_IOC_RD_MODE, &params->mode);
	if (ret == KWT_ERR) {
		fprintf(stderr, "Failed to get SPI_IOC_RD_MODE\n");
		return ret;
	}

    /* Set bits per word */
    ret = ioctl(g_spiAttr.spi_dev_fd, SPI_IOC_WR_BITS_PER_WORD, &params->bits);
    if (ret == KWT_ERR) {
        fprintf(stderr, "Failed to set SPI_IOC_WR_BITS_PER_WORD\n");
        return ret;
    }

    /* Get bits per word */
    ret = ioctl(g_spiAttr.spi_dev_fd, SPI_IOC_RD_BITS_PER_WORD, &params->bits);
    if (ret == KWT_ERR) {
        fprintf(stderr, "Failed to get SPI_IOC_WR_BITS_PER_WORD\n");
        return ret;
    }     

    /* Set max speed (Hz) */
    ret = ioctl(g_spiAttr.spi_dev_fd, SPI_IOC_WR_MAX_SPEED_HZ, &params->speed);
    if (ret == KWT_ERR) {
        fprintf(stderr, "Failed to set SPI_IOC_RD_MAX_SPEED_HZ\n");
        return ret;
    }

    /* Get max speed (Hz) */
    ret = ioctl(g_spiAttr.spi_dev_fd, SPI_IOC_RD_MAX_SPEED_HZ, &params->speed);
    if (ret == KWT_ERR) {
        fprintf(stderr, "Failed to get SPI_IOC_RD_MAX_SPEED_HZ\n");
        return ret;
    }

    log_f_d("spi mode: %#x\n", params->mode);
    log_f_d("bits per word: %d\n", params->bits);
    log_f_d("max speed: %d Hz (%d MHz)\n", params->speed, params->speed / 1000 / 1000); 
    log_f_d("data size: %d\n", params->size);

    return ret;
}

/**
 * @brief SPI device init
 * @return PVOID_X if success, NULL if failed
 */
INT_X KWT_FPGA_SpiDev_Init()
{
    //CHAR_X *tx_buf = NULL, *rx_buf = NULL;
    INT_X ret = -1;

    //memset(params, 0, sizeof(SPI_PARAMS_ST));
    g_spiAttr.spi_dev_fd = open(SPI_DEV, O_RDWR);
    if (g_spiAttr.spi_dev_fd < 0) {
        fprintf(stderr, "Failed to open %s\n", SPI_DEV);
        return KWT_ERR;
    }

    ret = KWT_FPGA_SpiDev_SetOpt(25000000, 8);  //lens with crc
    if (ret != KWT_OK) {
        fprintf(stderr, "Failed to get SPI_PARAMS_ST pointer\n");
        return KWT_ERR;
    }

    Thread_Mutex_Create(&g_spiAttr.mutex);

    return KWT_OK;
}

/**
 * @brief SPI device deinit
 * @return none
 */
VOID_X  KWT_FPGA_SpiDev_DeInit()
{
    Thread_Mutex_Destroy(&g_spiAttr.mutex);

    close(g_spiAttr.spi_dev_fd);

}
