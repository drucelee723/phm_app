/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus_cfg.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __INOBUS_CFG_H__
#define __INOBUS_CFG_H__

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
#include "ec1_lib_types_vrs00715.h"
#include "crc16/crc16.h"
#include "fpga_reg.h"
#include "log.h"
//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
#define inobus_printf   log_f_i

/********************* Definition of inobus channel *****************/
#define INOBUS_CH00	0
#define INOBUS_CH01	1
#define INOBUS_CH02	2
#define INOBUS_CH03	3
#define INOBUS_CH04	4
#define INOBUS_CH05	5
#define INOBUS_CH06	6
#define INOBUS_CH07	7
#define INOBUS_CH08	8
#define INOBUS_CH09	9
#define INOBUS_CH10	10
#define INOBUS_CH11	11

//How Many Cycles of seq no change lead to timeout
#define CYCLE_NUM_OF_TIMEOUT    3U

//inobus stack process period
#define INOBUS_PROC_CYCLE       1U

//diagnostic for pd timeout
#define INOBUS_DIAG_CYCLE       4U

#define INOBUS_DIAG_DLY         200    //ms

#define DEFAULT_SYNC_PERIOD     200U	 //us
#define DEFAULT_BAUDRATE        20000U //KHz


#endif

