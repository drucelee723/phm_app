/* ==========================================================================
 *
 *  File      : MUE_ACC.C
 *
 *  Purpose   : MVB UART Emulation - Access Interface
 *              - HOST: PC
 *              - OS  : - Windows 9x       (Microsoft Visual C++ V6.0)
 *                      - Windows NT/2K/XP (Microsoft Visual C++ V6.0)
 *              - UART: MVB UART Emulation 'MDFULL'
 *
 *  Project   : TCN Driver Software for D013
 *              - MVB UART Emulation Protocol (d-000206-nnnnnn)
 *              - TCN Software Architecture   (d-000487-nnnnnn)
 *
 *  Licence   : Duagon Software Licence (see file 'licence.txt')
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
 *  - MUE_ACC_HW_LE   - the MVB UART Emulation of the MVB interface board
 *                      is configured to handle words (16-bit values) with
 *                      little-endian number representation; this applies
 *                      to parameters and data of all MVB UART Emulation
 *                      commands
 *                      (default is big-endian number representation)
 *  - MUE_ACC_PRINT   - debug printouts
 *
 * ==========================================================================
 */


/* ==========================================================================
 *
 *  Project specific Definitions used for Conditional Compiling
 *
 * ==========================================================================
 */
#include "tcn_prj.h"
#include "tcn_def.h"


/* ==========================================================================
 *
 *  Definitions
 *
 * ==========================================================================
 */
// #if defined (MUE_ACC_HW_LE) && defined (TCN_LE)
// #   define  MUE_ACC_BYTE_SWAP
// #endif
// #if defined (MUE_ACC_HW_LE) && !defined (TCN_LE)
// #   define MUE_ACC_BYTE_SWAP
// #endif
// #if !defined (MUE_ACC_HW_LE) && defined (TCN_LE)
// #   define MUE_ACC_BYTE_SWAP
// #endif
// #if !defined (MUE_ACC_HW_LE) && !defined (TCN_LE)
// #   undef  MUE_ACC_BYTE_SWAP
// #endif


/* ==========================================================================
 *
 *  Include Files
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  TCN Software Architecture
 * --------------------------------------------------------------------------
 */
#include "tcn_def.h"

/* --------------------------------------------------------------------------
 *  MVB UART Emulation
 * --------------------------------------------------------------------------
 */
#include "mue_def.h"
#ifdef MUE_ACC_PRINT
#include "mue_osl.h"
#endif
#include "mue_acc.h"
/* --------------------------------------------------------------------------
 *  Communications channel
 * --------------------------------------------------------------------------
 */
#include "cch.h"

/* ==========================================================================
 *
 *  Local Variables - Communication Channel (common)
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  Data buffer for communication channel
 * --------------------------------------------------------------------------
 */
WORD8        cch_data_buf[35];
UNSIGNED16   cch_data_cnt;
WORD8        *cch_data_ptr;

/* ==========================================================================
 *
 *  Public Procedures (general)
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_timeout_calibrate
 *
 *  Purpose   : Calibrate the timeout value for getting ready status bits
 *              of the UART register LSR.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_timeout_calibrate
 *              (
 *                  void        *p_bus_ctrl,
 *                  UNSIGNED32  timeout_cal
 *              );
 *
 *  Input     : p_bus_ctrl  - pointer to bus controller specific values
 *              timeout_cal - timeout value used for calibration
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - A MVB controller is identified by 'p_bus_ctrl'.
 *              - The structure of this procedure is the same like
 *                "mue_acc_tx_start()" and "mue_acc_rx_wait()".
 *              - For calibration of the timeout value the condition for
 *                UART register LSR will never hit.
 *                This will trigger the timeout.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_timeout_calibrate
(
  void        *p_bus_ctrl,
  UNSIGNED32  timeout_cal
)
{
  /* avoid warnings */
  p_bus_ctrl  = p_bus_ctrl;
  timeout_cal = timeout_cal;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_timeout_calibrate()\n");
#endif /* #ifdef MUE_ACC_PRINT */

  return (MUE_RESULT_TIMEOUT);/*lint !e438 Do not want to used p_bus_ctrl timeout_cal in this define */

} /* mue_acc_timeout_calibrate */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_init
 *
 *  Purpose   : Initialises the access to the UART (check for availability).
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_init
 *              (
 *                  void        *p_bus_ctrl
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_init
(
  void        *p_bus_ctrl
)
{
  MUE_RESULT  mue_result;
  CCH_RESULT  cch_result;

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_init()\n");
#endif /* #ifdef MUE_ACC_PRINT */

  cch_data_cnt = 0;
  cch_data_ptr = cch_data_buf;


  cch_result = cch_init();
  if ( CCH_RESULT_OK == cch_result )
  {
    mue_result = MUE_RESULT_OK;
  }
  else if (CCH_RESULT_TIMEOUT == cch_result)
  {
    mue_result = MUE_RESULT_TIMEOUT;
  }
  else
  {
    mue_result = MUE_RESULT_ERROR;
  }

  return (mue_result);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_init */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_clean_up
 *
 *  Purpose   : Perform a clean-up of the UART communication
 *              (synchronise access protocol of the MVB UART Emulation).
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_clean_up
 *              (
 *                  void        *p_bus_ctrl
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - If a process using the MVB UART Emulation was interrupted
 *                the access protocol of the MVB UART Emulation remains in
 *                one of the following three states (Sx):
 *                S1: The MVB UART Emulation is ready to receive a new
 *                    command character -> nothing must be done
 *                    * any transmitted data bytes with value 0x00 (see
 *                      state S2) will be ignored
 *                S2: A MVB UART Emulation command is still in progress and
 *                    requests more data bytes (in minimum the command
 *                    character was sent) -> synchronisation is necessary
 *                    * transmits 34 data bytes with value 0x00 (command 'P'
 *                      requests the max. number of data bytes; PD_16=33,
 *                      PD_16F=33, PD_FULL=34, i.e. 34 data bytes); after
 *                      this the MVB UART Emulation may enter the state S3
 *                S3: A MVB UART Emulation command is still in progress and
 *                    transmits more data bytes -> synchronisation is
 *                    necessary
 *                    * transmit any command character which flushes the
 *                      transmit queue of the MVB UART Emulation
 *                    or (alternative)
 *                    * receive until nothing left (command 'G' transmits
 *                      the max. number of data bytes; PD_16=33, PD_16F=35,
 *                      PD_FULL=35, i.e. 35 data bytes)
 *              - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_clean_up
(
  void        *p_bus_ctrl
)
{
  MUE_RESULT  mue_result;
  CCH_RESULT  cch_result;
  UNSIGNED16  c;

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_clean_up()\n");
#endif /* #ifdef MUE_ACC_PRINT */

  /* ----------------------------------------------------------------------
   *  transmit 34 bytes with value 0x00
   * ----------------------------------------------------------------------
   */
  cch_data_cnt = 0;
  cch_data_ptr = cch_data_buf;

  for (c = 0; c < 34; c++)
  {
    cch_data_cnt++;
    *cch_data_ptr++ = 0x00;
  } /* for (c=0; c<34; c++) */

  cch_result = cch_transmit(cch_data_cnt, cch_data_buf);

  if ( CCH_RESULT_OK == cch_result )
  {
    mue_result = MUE_RESULT_OK;
  }
  else if ( CCH_RESULT_TIMEOUT == cch_result )
  {
    mue_result = MUE_RESULT_TIMEOUT;
  }
  else
  {
    mue_result = MUE_RESULT_ERROR;
  }

  /* ----------------------------------------------------------------------
   *  receive max. 35 bytes
   * ----------------------------------------------------------------------
   */
  if (MUE_RESULT_OK == mue_result)
  {
    cch_data_cnt = 0;
    cch_data_ptr = cch_data_buf;

//        cch_result = cch_receive(35, cch_data_buf);
    cch_result = CCH_RESULT_OK;

    if ( CCH_RESULT_OK == cch_result || CCH_RESULT_TIMEOUT == cch_result )
    {
      /* ignore MUE_RESULT_TIMEOUT */
      mue_result = MUE_RESULT_OK;
    }
    else
    {
      mue_result = MUE_RESULT_ERROR;
    }

  } /* if (MUE_RESULT_OK == mue_result) */

  return (mue_result);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_clean_up */


/* ==========================================================================
 *
 *  Public Procedures for Transmit (TX)
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_tx_start
 *
 *  Purpose   : Starts a transmission over the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_tx_start
 *              (
 *                  void        *p_bus_ctrl,
 *                  UNSIGNED16  size
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *              size       - number of bytes to transmit over the UART
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_tx_start
(
  void        *p_bus_ctrl,
  UNSIGNED16  size
)
{

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;
  size       = size;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_tx_start(size=%d)\n", size);
#endif /* #ifdef MUE_ACC_PRINT */

  if ( CCH_RESULT_OK == cch_wait_txr() )
  {
    cch_data_cnt = 0;
    cch_data_ptr = cch_data_buf;

    return (MUE_RESULT_OK);

  }
  else
  {
    return (MUE_RESULT_TIMEOUT);
  }

} /*lint !e438 Do not want to used p_bus_ctrl size in this define */
/* mue_acc_tx_start */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_tx_value8
 *
 *  Purpose   : Transmits a 8-bit value over the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_tx_value8
 *              (
 *                  void        *p_bus_ctrl,
 *                  WORD8       value8
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *              value8     - 8-bit value to transmit over the UART
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - Used for general parameters.
 *              - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_tx_value8
(
  void        *p_bus_ctrl,
  WORD8       value8
)
{

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_tx_value8(0x%02X)\n", value8);
#endif /* #ifdef MUE_ACC_PRINT */

  cch_data_cnt++;
  *cch_data_ptr++ = value8;

  return (MUE_RESULT_OK);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_tx_value8 */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_tx_value16
 *
 *  Purpose   : Transmits a 16-bit value over the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_tx_value16
 *              (
 *                  void        *p_bus_ctrl,
 *                  WORD16      value16
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *              value16    - 16-bit value to transmit over the UART
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - Used for general parameters.
 *              - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_tx_value16
(
  void        *p_bus_ctrl,
  WORD16      value16
)
{
#ifdef CPU_TYPE8
  WORD8 *p_word8 = (WORD8*)&value16;
#endif
  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_tx_value16(0x%04X)\n", value16);
#endif /* #ifdef MUE_ACC_PRINT */

#ifdef CPU_TYPE8
  /* first low then high byte */
  cch_data_cnt++;
  *cch_data_ptr++ = p_word8[1];
  cch_data_cnt++;
  *cch_data_ptr++ = p_word8[0];
#endif

  return (MUE_RESULT_OK);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_tx_value16 */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_tx_array
 *
 *  Purpose   : Transmits data of a buffer over the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_tx_array
 *              (
 *                  void        *p_bus_ctrl,
 *                  UNSIGNED16  size,
 *                  void        *p_buffer
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *              size       - size of the buffer (number of bytes to
 *                           transmit over the UART)
 *              p_buffer   - pointer to buffer that contains data
 *                           to transmit over the UART
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - Used for data related to a MVB process data port
 *                (size = 2, 4, 8, 16 or 32 bytes).
 *              - Used for data related to a MVB message data frame
 *                (size = 32 bytes).
 *              - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_tx_array
(
  void        *p_bus_ctrl,
  UNSIGNED16  size,
  void        *p_buffer
)
{
  UNSIGNED16  i;
#ifdef CPU_TYPE8
  WORD8 *p_word8 = (WORD8*)p_buffer;
#endif


  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_tx_array(size=%d)\n", size);
#endif /* #ifdef MUE_ACC_PRINT */



#ifdef CPU_TYPE8

  for (i = 0; i < size; i += 2)
  {
    cch_data_cnt++;
    *cch_data_ptr++ = p_word8[i + 1]; /* low  byte */
    cch_data_cnt++;
    *cch_data_ptr++ = p_word8[i + 0]; /* high byte */
  } /* for (i=0; i<size; i+=2) */


#endif

  return (MUE_RESULT_OK);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_tx_array */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_tx_fill
 *
 *  Purpose   : Transmits fill bytes over the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_tx_fill
 *              (
 *                  void        *p_bus_ctrl,
 *                  UNSIGNED16  size
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *              size       - number of fill bytes to transmit over the UART
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - Used for fill bytes related to a MVB process data port
 *                (size = 0, 16, 24, 28 or 30 bytes).
 *              - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_tx_fill
(
  void        *p_bus_ctrl,
  UNSIGNED16  size
)
{
  UNSIGNED16  i;

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_tx_fill(size=%d)\n", size);
#endif /* #ifdef MUE_ACC_PRINT */

  for (i = 0; i < size; i++)
  {
    cch_data_cnt++;
    *cch_data_ptr++ = 0x00;
  } /* for (i=0; i<size; i++) */

  return (MUE_RESULT_OK);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_tx_fill */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_tx_trigger
 *
 *  Purpose   : Triggers a transmission over the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_tx_trigger
 *              (
 *                  void        *p_bus_ctrl
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT mue_acc_tx_trigger(void *p_bus_ctrl)
{
  MUE_RESULT  mue_result;
  CCH_RESULT  cch_result;

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_tx_trigger()\n");
#endif /* #ifdef MUE_ACC_PRINT */
  //  for (int i=0; i<35; i++)
  //    printf("%s[%d] cch_data_buf=%02x\n", __func__, __LINE__, cch_data_buf[i]);

  cch_result = cch_transmit(cch_data_cnt, cch_data_buf);

  if ( CCH_RESULT_OK == cch_result )
  {
    mue_result = MUE_RESULT_OK;
  }
  else if ( CCH_RESULT_TIMEOUT == cch_result )
  {
    mue_result = MUE_RESULT_TIMEOUT;
  }
  else
  {
    mue_result = MUE_RESULT_ERROR;
  }

  return (mue_result);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_tx_trigger */


/* ==========================================================================
 *
 *  Public Procedures for Receive (RX)
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_rx_wait
 *
 *  Purpose   : Waits, until something to receive from the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_rx_wait
 *              (
 *                  void        *p_bus_ctrl,
 *                  UNSIGNED16  size
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *              size       - number of bytes to receive from the UART
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_rx_wait
(
  void        *p_bus_ctrl,
  UNSIGNED16  size
)
{
  MUE_RESULT  mue_result;
  CCH_RESULT  cch_result;

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

#ifdef MUE_ACC_PRINT
  //MUE_OSL_PRINTF("mue_acc_rx_wait(size=%d)\n", size);
#endif /* #ifdef MUE_ACC_PRINT */

  cch_data_cnt = 0;
  cch_data_ptr = cch_data_buf;
  //  for (int i=0; i<35; i++)
  //    printf("%s[%d] cch_data_buf=%02x\n", __func__, __LINE__, cch_data_buf[i]);

  cch_result = cch_receive(size, cch_data_buf);

  if ( CCH_RESULT_OK == cch_result )
  {
    mue_result = MUE_RESULT_OK;
  }
  else if ( CCH_RESULT_TIMEOUT == cch_result )
  {
    mue_result = MUE_RESULT_TIMEOUT;
  }
  else
  {
    mue_result = MUE_RESULT_ERROR;
  }

  if (MUE_RESULT_OK == mue_result)
  {
    cch_data_cnt = size;
  } /* if (MUE_RESULT_OK == mue_result) */

  return (mue_result);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_rx_wait */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_rx_value8
 *
 *  Purpose   : Receives a 8-bit value from the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_rx_value8
 *              (
 *                  void        *p_bus_ctrl,
 *                  WORD8       *p_value8
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *
 *  Output    : p_value8   - pointer to buffer that receives a 8-bit value
 *                           from the UART
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - Used for general parameters.
 *              - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_rx_value8
(
  void        *p_bus_ctrl,
  WORD8       *p_value8
)
{

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_rx_value8()\n");
#endif /* #ifdef MUE_ACC_PRINT */

  cch_data_cnt++;

  *p_value8 = *cch_data_ptr++;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_rx_value8(0x%02X)\n", *p_value8);
#endif /* #ifdef MUE_ACC_PRINT */

  return (MUE_RESULT_OK);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_tx_value8 */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_rx_value16
 *
 *  Purpose   : Receives a 16-bit value from the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_rx_value16
 *              (
 *                  void        *p_bus_ctrl,
 *                  WORD16      *p_value16
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *
 *  Output    : p_value16  - pointer to buffer that receives a 16-bit value
 *                             from the UART
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - Used for general parameters.
 *              - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_rx_value16
(
  void        *p_bus_ctrl,
  WORD16      *p_value16
)
{
#ifdef CPU_TYPE8
  WORD8 *p_word8 = (WORD8*)p_value16;
#endif
  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_rx_value16()\n");
#endif /* #ifdef MUE_ACC_PRINT */

#ifdef CPU_TYPE8
//printf("CPU_TYPE8_rx .......\n");
  /* first low then high byte */
  cch_data_cnt++;
  p_word8[1] = *cch_data_ptr++;
  cch_data_cnt++;
  p_word8[0] = *cch_data_ptr++;
#endif
  //printf("%s[%d] %02x\n", __func__, __LINE__, p_word8[1]);
  //printf("%s[%d] %02x\n", __func__, __LINE__, p_word8[0]);


#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_rx_value16(0x%04X)\n", *p_value16);
#endif /* #ifdef MUE_ACC_PRINT */
  return (MUE_RESULT_OK);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_rx_value16 */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_rx_array
 *
 *  Purpose   : Receives data into a buffer from the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_rx_array
 *              (
 *                  void        *p_bus_ctrl,
 *                  UNSIGNED16  size,
 *                  void        *p_buffer
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *              size       - size of the buffer (number of bytes to receive
 *                           from the UART)
 *
 *  Output    : p_buffer   - pointer to buffer that receives data from
 *                           the UART
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - Used for data related to a MVB process data port
 *                (size = 2, 4, 8, 16 or 32 bytes).
 *              - Used for data related to a MVB message data frame
 *                (size = 32 bytes).
 *              - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT mue_acc_rx_array(void *p_bus_ctrl, UNSIGNED16 size, void *p_buffer)
{
  UNSIGNED16  i;
#ifdef CPU_TYPE8
  WORD8       *p_word8 = (WORD8*)p_buffer;
#endif

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

  //printf("mue_acc_rx_array(size=%d)\n", size);

#ifdef CPU_TYPE8
  for (i = 0; i < size; i += 2)
  {
    cch_data_cnt++;
    *p_word8++ = *cch_data_ptr++; /* high byte */
    cch_data_cnt++;
    *p_word8++ = *cch_data_ptr++; /* low  byte */
  } /* for (i=0; i<size; i+=2) */

#endif

  return (MUE_RESULT_OK);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_rx_array */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_rx_fill
 *
 *  Purpose   : Receives fill bytes from the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_rx_fill
 *              (
 *                  void        *p_bus_ctrl,
 *                  UNSIGNED16  size
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *              size       - number of fill bytes to receive from the UART
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - Used for fill bytes related to a MVB process data port
 *                (size = 0, 16, 24, 28 or 30 bytes).
 *              - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT mue_acc_rx_fill (void *p_bus_ctrl, UNSIGNED16 size)
{
  UNSIGNED16  i;

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;
  size       = size;


  //printf("mue_acc_rx_fill(size=%d)\n", size);

  for (i = 0; i < size; i++)
  {
    cch_data_cnt++;
    cch_data_ptr++;
  } /* for (i=0; i<size; i++) */

  return (MUE_RESULT_OK);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_rx_fill */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_rx_ignore
 *
 *  Purpose   : Ignore surplus data (fill bytes) from the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_rx_ignore
 *              (
 *                  void        *p_bus_ctrl,
 *                  UNSIGNED16  size
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *              size       - number of fill bytes to ignore from the UART
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - Used for surplus bytes related to a MVB device status or
 *                a MVB process data port.
 *              - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_rx_ignore
(
  void        *p_bus_ctrl,
  UNSIGNED16  size
)
{

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;
  size       = size;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_rx_ignore(size=%d)\n", size);
#endif /* #ifdef MUE_ACC_PRINT */

  return (MUE_RESULT_OK);/*lint !e438 Do not want to used p_bus_ctrl size in this define */

} /* mue_acc_rx_ignore */


/* --------------------------------------------------------------------------
 *  Procedure : mue_acc_rx_close
 *
 *  Purpose   : Closes a receive block from the UART.
 *
 *  Syntax    : TCN_DECL_PUBLIC
 *              MUE_RESULT
 *              mue_acc_rx_close
 *              (
 *                  void        *p_bus_ctrl
 *              );
 *
 *  Input     : p_bus_ctrl - pointer to bus controller specific values
 *
 *  Return    : result code; any MUE_RESULT
 *
 *  Remarks   : - A MVB controller is identified by 'p_bus_ctrl'.
 * --------------------------------------------------------------------------
 */
//TCN_DECL_PUBLIC
MUE_RESULT
mue_acc_rx_close
(
  void        *p_bus_ctrl
)
{

  /* avoid warnings */
  p_bus_ctrl = p_bus_ctrl;

#ifdef MUE_ACC_PRINT
  MUE_OSL_PRINTF("mue_acc_rx_close()\n");
#endif /* #ifdef MUE_ACC_PRINT */

  return (MUE_RESULT_OK);/*lint !e438 Do not want to used p_bus_ctrl in this define */

} /* mue_acc_rx_close */
