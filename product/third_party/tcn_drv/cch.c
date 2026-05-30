/* ==========================================================================
 *
 *  Module      :   CCH.C
 *
 *  Purpose     :   Communication Channel: PAR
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

/* ==========================================================================
 *
 *  Pre-processor Definitions:
 *  --------------------------
 *  - CCH_PRINT   - debug printouts
 *
 * ==========================================================================
 */

/* ==========================================================================
 *
 *  Include Files
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  Communications channel
 * --------------------------------------------------------------------------
 */
#include "cch.h"
#include "tcn_prj.h"

/* --------------------------------------------------------------------------
 *  Windows API for PAR device
 * --------------------------------------------------------------------------
 */



/* ==========================================================================
 *
 *  Public Variables
 *
 * ==========================================================================
 */

/* ==========================================================================
 *
 *  Local Variables
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  Configuration of PAR device:
 *  - cch_data_reg   : address of PAR register RXTXD0
 *  - cch_stat_reg   : address of PAR register STAT0
 *  - rrdy_timeout   : timeout by loop, until bit RRDY of PAR register STAT
 *                     should indicate 'Received Data Ready'
 *  - trdy_timeout   : timeout by loop, until bit TRDY of PAR register STAT
 *                     should indicate 'Transmitter Ready'
 * --------------------------------------------------------------------------
 */
CCH_DWORD  cch_data_reg;
CCH_DWORD  cch_stat_reg;

CCH_BYTE   cch_stat_rxf;
CCH_BYTE   cch_stat_txe;

CCH_DWORD  cch_par_trdy_timeout;
CCH_DWORD  cch_par_rrdy_timeout;

CCH_DWORD  cch_tx_min_timeout;
CCH_DWORD  cch_rx_min_timeout;

CCH_DWORD  cch_tx_timeout_cnt;
CCH_DWORD  cch_rx_timeout_cnt;

#define MVB_READ_STATE_CMD      0x4900
#define MVB_WRITE_DATA_CMD      0x5000
#define MVB_READ_DATA_CMD       0x4800


#define cch_put_cmd(cmd) (fpga_mvb_data_put(cmd))

//#define cch_put_data(data) (cch_put_cmd(MVB_WRITE_DATA_CMD | (data & 0xff)))


#define cch_tx_ready() ( (cch_get_stat() & cch_stat_txe) == cch_stat_txe )
#define cch_rx_ready() ( (cch_get_stat() & cch_stat_rxf) == cch_stat_rxf )

#define RX_TIMEOUT	(5000U)
#define TX_TIMEOUT	(5000U)

/* --------------------------------------------------------------------------
 *  Timeout (Implementation dependent)
 * --------------------------------------------------------------------------
 */
CCH_VOLATILE CCH_DWORD cch_timeout;

/* ==========================================================================
 *
 *  Local Procedures
 *
 * ==========================================================================
 */
/* --------------------------------------------------------------------------
 *	Procedure : cch_reset
 *
 *	Purpose 	: reset mvb moudle.
 *
 *	Syntax		: void
 *							cch_reset (void);
 *
 *	Return		: none
 * --------------------------------------------------------------------------
 */
static U8 cch_put_data(U8 data)
{
   fpga_mvb_data_put(MVB_WRITE_DATA_CMD | (U8)data);
}

static U8 cch_get_stat(void)
{
  cch_put_cmd(MVB_READ_STATE_CMD);
  return (CCH_BYTE)fpga_mvb_stat();
}

static U8 cch_get_data(void) 
{
  cch_put_cmd(MVB_READ_DATA_CMD);
  return fpga_mvb_data_get();
}    

void cch_reset(void)
{
  MVB_MOUDLE_RST_CFG;
  MVB_MOUDLE_RST_ACTIVE;
  //printf("MVB Moudle Reset.... \n");
}


void cch_VarInit(void)
{
  cch_reset();
  cch_stat_reg				= MVB_DEVICE_ADDR_TCM;
  cch_data_reg				= MVB_DEVICE_ADDR_TCM + 2;

  cch_stat_rxf				= 0x01;
  cch_stat_txe				= 0x80;

  cch_par_trdy_timeout = TX_TIMEOUT;
  cch_par_rrdy_timeout = RX_TIMEOUT;

  cch_tx_timeout_cnt = 0;
  cch_rx_timeout_cnt = 0;

  cch_tx_min_timeout = TX_TIMEOUT;
  cch_rx_min_timeout = RX_TIMEOUT;

}

#if 0

/* --------------------------------------------------------------------------
 *  Procedure : timeout_start
 *
 *  Purpose   : Initialise the timeout. Implementation dependent.
 *
 *  Syntax    : static
 *              void
 *              timeout_start
 *              (
 *                  CCH_DWORD val
 *              )
 *
 *  Input     : val - (optional) may be used to initialize timeout
 *
 *  Return    : -
 * --------------------------------------------------------------------------
 */
static void timeout_start (CCH_DWORD val)
{
  cch_timeout = val;
}

/* --------------------------------------------------------------------------
 *  Procedure : timeout_expired
 *
 *  Purpose   : Initialise the timeout. Implementation dependent.
 *
 *  Syntax    : static
 *              CCH_BYTE
 *              timeout_expired (void);
 *
 *  Return    : 0, timeout not expired; 1, timeout expired
 * --------------------------------------------------------------------------
 */
static CCH_BYTE timeout_expired (void)
{
  if ( timeout > 0 )
  {
    timeout--;
  }

  return (timeout == 0);
}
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
 *  Syntax    : static
 *              CCH_RESULT
 *              cch_init (void);
 *
 *  Return    : result code; any CCH_RESULT
 * --------------------------------------------------------------------------
 */
CCH_RESULT cch_init (void)
{
  CCH_RESULT      cch_result;

#ifdef CCH_PRINT
  CCH_OSL_PRINTF("cch_init()\n");
#endif

  cch_result = CCH_RESULT_OK;

  return (cch_result);

} /* cch_init */


/* --------------------------------------------------------------------------
 *  Procedure : cch_transmit
 *
 *  Purpose   : Transmit data packet to communication channel.
 *
 *  Syntax    : static
 *              CCH_RESULT
 *              cch_transmit
 *              (
 *                  CCH_WORD  size,
 *                  CCH_BYTE  *p_packet
 *              );
 *
 *  Input     : size     - size of data packet (number of bytes)
 *              p_packet - pointer to data packet
 *
 *  Return    : result code; any CCH_RESULT
 * --------------------------------------------------------------------------
 */
CCH_RESULT cch_transmit(CCH_WORD size, CCH_BYTE *p_packet)
{
  CCH_RESULT  cch_result;

#ifdef CCH_PRINT
  CCH_OSL_PRINTF("Tx %d bytes: ", size);
#endif
  //printf("kwt: %s[%d] size=%d ", __func__, __LINE__, size);
  if (0 == size)
  {
    cch_result = CCH_RESULT_OK;
  } /* if (0 == size) */
  else
  {
    // U32 time1 = getTime_getUs();
    while ( 0 < size-- )
    {
      
      // __asm__ __volatile__ ("isb");
      // __asm__ __volatile__ ("dmb");
      // __asm__ __volatile__ ("dsb");
      
      // send next char
      cch_put_data(*p_packet);
#ifdef CCH_PRINT
      CCH_OSL_PRINTF("%02x ", *p_packet);
#endif
      p_packet++;
    }
    // U32 time2 = getTime_getUs();
    // printf("mvb_tx_diff=%d\n", time2-time1);
    cch_result = CCH_RESULT_OK;
  }

#ifdef CCH_PRINT
  CCH_OSL_PRINTF("\n");
#endif
  return (cch_result);

} /* cch_transmit */


/* --------------------------------------------------------------------------
 *  Procedure : cch_receive
 *
 *  Purpose   : Receive data packet from communication channel.
 *
 *  Syntax    : static
 *              CCH_RESULT
 *              cch_receive
 *              (
 *                  CCH_WORD  size,
 *                  CCH_BYTE  *p_packet
 *              );
 *
 *  Input     : size     - size of data packet (number of bytes)
 *
 *  Output    : p_packet - pointer to data packet
 *
 *  Return    : result code; any CCH_RESULT
 * --------------------------------------------------------------------------
 */
CCH_RESULT cch_receive(CCH_WORD size, CCH_BYTE *p_packet)
{
  CCH_RESULT  cch_result;
  CCH_WORD    bytes_read;
  CCH_BYTE    RxRdy = 0;


  //CCH_OSL_PRINTF("Rx %d bytes:  ", size);

  //printf("kwt: %s[%d] size=%d ", __func__, __LINE__, size);
  if (0 == size)
  {
    cch_result = CCH_RESULT_OK;
  } /* if (0 == size) */
  else
  {
    bytes_read = 0;
    cch_timeout = cch_par_rrdy_timeout;

    while ((cch_timeout > 0) && (RxRdy == 0))
    {
      cch_timeout--;

      if (cch_rx_ready() == 1)
      {
        //printf("rx ready................ \n");
        RxRdy = 1;

        if (cch_timeout < cch_rx_min_timeout)
        {
          cch_rx_min_timeout = cch_timeout;
        }

        break;
      }
      
      // __asm__ __volatile__ ("isb");
      // __asm__ __volatile__ ("dmb");
      // __asm__ __volatile__ ("dsb");

    }
#if 1
    if (RxRdy == 1)
    {
      // U32 time1 = getTime_getUs();
      while ( bytes_read < size )
      {
        // get next char
        *p_packet = cch_get_data();
        //printf("%s[%d] %02x \n", __func__, __LINE__, *p_packet);
        p_packet++;
        bytes_read++;
      }
      // U32 time2 = getTime_getUs();
      // printf("mvb_rx_diff=%d\n", time2-time1);
      cch_result = CCH_RESULT_OK;
    }
    else
    {
      cch_result = CCH_RESULT_TIMEOUT;
      printf("[MVB_D013]:Access Rx TimeOut: 0x%2x", cch_get_stat());
      cch_rx_timeout_cnt++;
#ifdef CCH_PRINT
      CCH_OSL_PRINTF(" -- t.o.");
#endif
    }
#endif
  }

#ifdef CCH_PRINT
  CCH_OSL_PRINTF("\n");
#endif

  return (cch_result);
} /* cch_receive */

/* --------------------------------------------------------------------------
 *  Procedure : cch_wait_txr
 *
 *  Purpose   : Waits until the comunications channel is ready to transmit.
 *
 *  Syntax    : static
 *              CCH_RESULT
 *              cch_wait_txr();
 *
 *  Input     : -
 *
 *  Return    : result code; any CCH_RESULT
 * --------------------------------------------------------------------------
 */
CCH_RESULT cch_wait_txr(void)
{
  CCH_RESULT  cch_result = CCH_RESULT_TIMEOUT;

  cch_timeout = cch_par_trdy_timeout;

  while (cch_timeout > 0)
  {
    cch_timeout--;

    if ( cch_tx_ready() == 1)
    {
      //printf("kwt: %s[%d]\n", __func__, __LINE__);
      cch_result = CCH_RESULT_OK;
      break;
    }

    // __asm__ __volatile__ ("isb");
    // __asm__ __volatile__ ("dmb");
    // __asm__ __volatile__ ("dsb");
  }

  if (cch_timeout < cch_tx_min_timeout)
  {
    cch_tx_min_timeout = cch_timeout;
  }

  if (cch_result == CCH_RESULT_TIMEOUT)
  {
    //printf("[MVB_D013]:Access Tx TimeOut: 0x%02x", cch_get_stat());
    cch_tx_timeout_cnt++;
  }

  return (cch_result);
}

