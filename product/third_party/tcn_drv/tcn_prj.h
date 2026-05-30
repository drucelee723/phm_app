#ifndef TCN_PRJ_H
#define TCN_PRJ_H

/* ==========================================================================
 *
 *  File      : TCN_PRJ.H
 *
 *  Purpose   : Project specific Definitions
 *              - UART: MVB UART Emulation 'MDFULL'
 *
 *  Project   : TCN Driver Software for D013
 *              - MVB UART Emulation Protocol (d-000206-nnnnnn)
 *              - TCN Software Architecture (d-000487-nnnnnn)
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
#include "ec1_lib_types_vrs00715.h"


/* ==========================================================================
 *
 *  Project configuration by pre-processor definitions:
 *  ---------------------------------------------------
 *
 *  TCN application:
 *  - TCN_TEST   - select TCN test application
 *  - TCN_CFG    - select TCN demo application
 *
 * ==========================================================================
 */


/* ==========================================================================
 *
 *  Project specific pre-processor definitions
 *
 *  (MVB interface hardware, i.e. bus controller link layer)
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  MVB interface hardware (MVB UART Emulation 'MDFULL')
 * --------------------------------------------------------------------------
 */

#define TS_ID 0u
#define FSI   16u


/* ==========================================================================
 *
 *  Project specific pre-processor definitions
 *
 *  (driver software configuration)
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
*  System does not support 64-bit data types. So define 'long' (32-bit)
*  as dummy data type (don't use 64-bit data types, e.g. UNSIGNED64).
* --------------------------------------------------------------------------
*/
#define TCN_DEF_BASE_TYPE64 long

/* --------------------------------------------------------------------------
*  Don't support POSIX, since system did not support REALTIME POSIX
*  (e.g. semaphores, execution scheduling, threads, mutex).
* --------------------------------------------------------------------------
*/
//#define TCN_OSL_INCLUDE_POSIX_SEMAPHORE_H   0
//#define TCN_OSL_INCLUDE_POSIX_SCHED_H       0
//#define TCN_OSL_INCLUDE_POSIX_PTHREAD_H     0





#endif /* #ifndef TCN_PRJ_H */
