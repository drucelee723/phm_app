/**
 * @file
 * @brief              Delay functions for CARMEN RTOS
 * @par "Archive:"     EC1_LIB_GLIB_VRS00736
 * @par "Standard:"    SM-TU-07P, rev. 2
 * @par "File:"        delay_carmen.c
 * @par "Charset:"     US-ASCII
 * @par "Copyright:"   Skoda Electric, a.s.
 * @author             jan.narovec@skoda.cz
 */

//--------------------------------------------------------------------------------------------------
// EC1 C0 System header includes
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 C1 User header includes
//--------------------------------------------------------------------------------------------------

#include "ec1_lib_types_vrs00715.h"
#include "../../ec2_lib_fw_carmen_iface_vrs01017/carmen.h"
#include "../glib_global.h"
#include "delay.h"

//--------------------------------------------------------------------------------------------------
// EC1 C2 Private symbolic constant definitions
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 C3 Private parameterized macro definitions
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 C4 Private type definitions
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 C5A Global variable definitions
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 C5B Private variable definitions
//--------------------------------------------------------------------------------------------------

const U32 huge N_GLIB_DELAY_CARMEN_VERSION = Q_GLIB_GLOBAL_VERSION;

//--------------------------------------------------------------------------------------------------
// EC1 C6 Private inline function definitions
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 C7 Private function complete prototypes
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
// EC1 C8A Global function definitions
//--------------------------------------------------------------------------------------------------

/**
 * @brief Does nothing for 1 us.
 */
void Delay1us(void)
{
  U32 waitTill = rtos_realTimer + 5u;

  // the casting and establishing the sign of difference is necessary to avoid
  // problems with possible overflowing of waitTill variable in the previous
  // calculation
  while (((I32) rtos_realTimer - (I32) waitTill) < 0)
  {
#ifndef LINK
    /* do nothing */
#else
    ++rtos_realTimer;
#endif
  }
}

/**
 * @brief Waits for a specified amount of time (microseconds).
 * @param[in] wtime in us (microseconds).
 */
void Delay(U16 wtime)
{
  if (wtime < 40u)
  {
    U32 waitTill = rtos_realTimer + 10u * wtime - 5u;

    // the casting and establishing the sign of difference is necessary to avoid
    // problems with possible overflowing of waitTill variable in the previous
    // calculation
    while (((I32) rtos_realTimer - (I32) waitTill) < 0)
    {
#ifndef LINK
      /* do nothing */
#else
      ++rtos_realTimer;
#endif
    }

  }
  else
  {
    rtos_sleepMicroSec((U32) wtime);
  }
}

//--------------------------------------------------------------------------------------------------
// EC1 C8B Private function definitions
//--------------------------------------------------------------------------------------------------




