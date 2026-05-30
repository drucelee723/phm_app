/**
 * @file kwt_fpga.h
 * @author liuguangyu@inovance.com
 * @brief fpga data read/write by sdio
 * @version 0.1
 * @date 2022-10-23
 * 
 */

#ifndef __KWT_FPGA_H__
#define __KWT_FPGA_H__

#include "comm_def.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"
{
#endif
#endif /* __cplusplus */

#define DEV_LEN 64

typedef struct {
    CHAR_X dev[DEV_LEN];
    UINT_X speed;   //hz
    UINT_X size;    
    UINT_X cycle;
    UINT8_X bits;
    UINT_X mode;
    UINT16_X delay;
} SPI_PARAMS_ST;

typedef enum {
    OP_REG_WRT      = 0x0,
    OP_BIT_SET      = 0x1,
    OP_BIT_RESET    = 0x2,
    OP_BIT_MAX,
} SPI_OP_BIT_EN;

typedef enum {
    RD_CMD = 0x1,
    WR_CMD = 0x2,
} SPI_CMD_RW_EN;

/**
 * @brief FPGA register address to read value
 * @param [in]  offset      offset address   
 * @param [in]  size        read data size (always 2)
 * @param [out] recv_data   receive message data
 * @return 0 if success, -1 if failed;
 */
INT_X KWT_FPGA_SpiDev_Read(UINT_X offset, UINT16_X size, UINT16_X *recv_data);

/**
 * @brief FPGA register address to write value
 * @param [in] offset       offset address
 * @param [in] size         user data length (always 2)
 * @param [in] op_bit       spi message bit operate enum
 * @param [in] send_data    send message data from user	
 * @return 0 if success, -1 if failed
 */
INT_X KWT_FPGA_SpiDev_Write(UINT_X offset, UINT16_X size, SPI_OP_BIT_EN op_bit, UINT16_X *send_data);

/**
 * @brief SPI device init
 * @return PVOID_X if success, NULL if failed
 */
INT_X KWT_FPGA_SpiDev_Init();

/**
 * @brief SPI device deinit
 * @return none
 */
VOID_X  KWT_FPGA_SpiDev_DeInit();


/**
 * @brief SDIO data read with multi-block
 * @param [in] offset   sdio data address offset
 * @param [in] len      read data length, min 4, max 4096; need 4 bytes align
 * @param [in] rx_buf   receive data buffer 
 */
INT_X KWT_FPGA_SdioDev_Read(UINT_X offset, UINT16_X len, PCHAR_X rx_buf);

/**
 * @brief SDIO data write with multi-block
 * @param [in] offset   sdio data address offset
 * @param [in] len      write data length, min 4, max 4096; need 4 bytes align
 * @param [in] tx_buf   transfer data buffer 
 */
INT_X KWT_FPGA_SdioDev_Write(UINT_X offset, WORD_X len, PCHAR_X tx_buf);

/**
 * @brief SDIO device init
 * @return 0 success, else failure
 */
INT_X KWT_FPGA_SdioDev_Init();

/**
 * @brief Close SDIO device
 * @return none
 */
VOID_X  KWT_FPGA_SdioDev_DeInit();

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __KWT_FPGA_H__ */
