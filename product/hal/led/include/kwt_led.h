/**
 * @file kwt_led.h
 * @author liuguagnyu@inovance.com
 * @brief LED on/off header
 * @version 0.1
 * @date 2022-12-27
 */

#ifndef __KWT_LED_H__
#define __KWT_LED_H__

#include "comm_def.h"

typedef enum {
    KWT_LED_0,  // PA17
    KWT_LED_1,  // PI10
    KWT_LED_MAX,
} KWT_LED_EN;

/**
 * @brief Led control trun on/off
 * @param [in] led_index 
 * @param [in] enable 
 * @return 0 if success; -1 if failed
 */
INT_X KWT_LED_CtrlOnOff(KWT_LED_EN led_index, BOOL_X enable);

/**
 * @brief Led control init
 * @return 0 if success; -1 if failed 
 */
INT_X KWT_LED_Init();

/**
 * @brief Led control deinit
 * @return none
 */
void KWT_LED_DeInit();

#endif  /* __KWT_LED_H__ */