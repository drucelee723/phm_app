/**
 * @file kwt_gpio.h
 * @author liuguangyu@inovance.com
 * @brief gpio control header
 * @version 0.1
 * @date 2023-03-14
 */

#ifndef _KWT_GPIO_H_
#define _KWT_GPIO_H_

#include "comm_def.h"

/**
 * @brief Get gpio multiplex function
 * @param gp [in]   gpip group [0-8]
 * @param num [in]  gpio num [0-27]
 * @param mult [out] gpio mult value output [0:Input, 1:Output, ..., 7:IO Disable]
 * @return 0 if success, -1 if failed
 */
INT_X KWT_GPIO_Get_Mult(INT_X gp, INT_X num, INT_X mult);

/**
 * @brief Set gpio multiplex function
 * @param gp [in]   gpip group [0-8]
 * @param num [in]  gpio num [0-27]
 * @param mult [in] gpio mult value input [0:Input, 1:Output, ..., 7:IO Disable]
 * @return 0 if success, -1 if failed
 */
INT_X KWT_GPIO_Set_Mult(INT_X gp, INT_X num, INT_X mult);

/**
 * @brief Get gpio value
 * @param [in] gp   gpio group [0-8]
 * @param [in] num  gpio num [0-27]
 * @param [out] val  bool value [0,1]
 * @return 0 if success, -1 if failed
 */
INT_X KWT_GPIO_Get_Val(INT_X gp, INT_X num, INT_X *val);

/**
 * @brief Set gpio value
 * @param [in] gp   gpio group [0-8]
 * @param [in] num  gpio num [0-27]
 * @param [in] val  bool value [0,1]
 * @return 0 if success, -1 if failed
 */
INT_X KWT_GPIO_Set_Val(INT_X gp, INT_X num, BOOL_X val);

/**
 * @brief Gpio port init
 * @return 0 if success, -1 if failed
 */
INT_X KWT_GPIO_Init(void);

/**
 * @brief Set core hardware watchdog control
 * @return 0 if success, -1 if failed
 */
INT_X KWT_HWD_SetCoreWdog();

INT_X KWT_Core_SetWDO(BOOL_X enable);

#endif