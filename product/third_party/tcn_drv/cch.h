#ifndef CCH_H
#define CCH_H
/* ==========================================================================
 *
 *  Module      :   CCH.H
 *
 *  Purpose     :   Communication Channel
 *
 *  Project     :   D013 drivers
 *
 * --------------------------------------------------------------------------
 *
 *  (C) COPYRIGHT, Duagon GmbH, CH-8953 Dietikon, Switzerland
 *  All Rights Reserved.
 *
 * ==========================================================================
 */
#include <stdio.h>

#include "fpga_reg.h"
#include "log.h"
/* ==========================================================================
 *
 *  Definitions
 *
 * ==========================================================================
 */
//#define printf           log_t_d
#define CCH_OSL_PRINTF   log_t_d
/******************************************************************************/
/*                                                                            */
/*   Data Type Definitions                                                    */
/*                                                                            */
/******************************************************************************/
typedef unsigned char   	CCH_BYTE;
typedef unsigned short  	CCH_WORD;
typedef unsigned long     CCH_DWORD;

#define CCH_VOLATILE    volatile

#define MVB_MOUDLE_RST_CFG          fpgaPeriphResetPeriph(0x01)
#define MVB_MOUDLE_RST_ACTIVE       fpgaPeriphResetActive(    )

#define MVB_DEVICE_ADDR_TCM		0x13EL
#define MVB_REG_ADDR_TCM      


extern CCH_DWORD  cch_data_reg;
extern CCH_DWORD  cch_stat_reg;
extern CCH_BYTE   cch_stat_rxf;
extern CCH_BYTE   cch_stat_txe;
extern CCH_DWORD  cch_par_rrdy_timeout;
extern CCH_DWORD  cch_par_trdy_timeout;
extern CCH_DWORD  cch_rx_min_timeout;
extern CCH_DWORD  cch_tx_min_timeout;

/* --------------------------------------------------------------------------
 *  Enumerated Type : CCH_RESULT
 *
 *  Purpose         : Result of a procedure.
 * --------------------------------------------------------------------------
 */
typedef enum
{
  CCH_RESULT_OK         = 0,  /* correct termination  */
  CCH_RESULT_ERROR      = 1,  /* unspecified error    */
  CCH_RESULT_TIMEOUT    = 2  /* timeout occured      */
}   CCH_RESULT;

/* --------------------------------------------------------------------------
 *  Macro     : CCH_OSL_PRINTF
 *
 *  Purpose   : Print formatted output (used for diagnose messages).
 * --------------------------------------------------------------------------
 */
#ifdef __ECOS__
#   define CCH_OSL_PRINTF   diag_printf
#endif
#ifdef _MSC_VER
#   define CCH_OSL_PRINTF   printf
#endif

/* ==========================================================================
 *
 *  Public Procedures
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  Procedure : cch_init
 *
 *  Purpose   : Initialise communication channel.
 *
 *  Syntax    : extern
 *              CCH_RESULT
 *              cch_init (void);
 *
 *  Return    : result code; any CCH_RESULT
 * --------------------------------------------------------------------------
 */
extern CCH_RESULT cch_init (void);

/* --------------------------------------------------------------------------
 *  Procedure : cch_receive
 *
 *  Purpose   : Receive data packet from communication channel.
 *
 *  Syntax    : extern
 *              CCH_RESULT
 *              cch_receive
 *              (
 *                  CCH_WORD  size,
 *                  CCH_BYTE       *p_packet
 *              );
 *
 *  Input     : size     - size of data packet (number of bytes)
 *
 *  Output    : p_packet - pointer to data packet
 *
 *  Return    : result code; any CCH_RESULT
 * --------------------------------------------------------------------------
 */
extern CCH_RESULT cch_receive(CCH_WORD size, CCH_BYTE *p_packet);

/* --------------------------------------------------------------------------
 *  Procedure : cch_transmit
 *
 *  Purpose   : Transmit data packet to communication channel.
 *
 *  Syntax    : extern
 *              CCH_RESULT
 *              cch_transmit
 *              (
 *                  CCH_WORD  size,
 *                  CCH_BYTE       *p_packet
 *              );
 *
 *  Input     : size     - size of data packet (number of bytes)
 *              p_packet - pointer to data packet
 *
 *  Return    : result code; any CCH_RESULT
 * --------------------------------------------------------------------------
 */
extern CCH_RESULT cch_transmit(CCH_WORD size, CCH_BYTE *p_packet);

/* --------------------------------------------------------------------------
 *  Procedure : cch_wait_txr
 *
 *  Purpose   : Waits until the coomunications channel is ready to transmit.
 *
 *  Syntax    : extern
 *              CCH_RESULT
 *              cch_wait_txr();
 *
 *  Input     : -
 *
 *  Return    : result code; any CCH_RESULT
 * --------------------------------------------------------------------------
 */
extern CCH_RESULT cch_wait_txr(void);

extern void cch_VarInit(void);

extern void cch_reset(void);

#endif /* #ifndef CCH_H */
