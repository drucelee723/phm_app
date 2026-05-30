/**
 * @file kwt_gpio.c
 * @author liuguangyu@inovance.com
 * @brief gpio control interface
 * @version 0.1
 * @date 2023-03-14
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

#include "kwt_base.h"
#include "comm_error_code.h"
#include "comm_def.h"
#include "log.h"
#include "libgpctrl.h"
#include "kwt_gpio.h"

#define TAG "kwt_gpio"

#define GPIO_INPUT 0
#define GPIO_OUTPUT 1

/**
 * @brief Get gpio multiplex function
 * @param gp [in]   gpip group [0-8]
 * @param num [in]  gpio num [0-27]
 * @param mult [out] gpio mult value output [0:Input, 1:Output, ..., 7:IO Disable]
 * @return 0 if success, -1 if failed
 */
INT_X KWT_GPIO_Get_Mult(INT_X gp, INT_X num, INT_X mult)
{
    INT_X ret = -1;

    if ((gp >= 0 && gp <= 8) && (num >= 0 && num <= 27)
            && (mult >= 0 && mult <= 7)) {
        ret = get_gpio_mult(gp, num, &mult);
    }
    else {
        log_t_e("Failed to get multiplex value for gpio%d\n", num);
        return KWT_ERR;
    }

    log_t_i("gp%d num%d mult value=%d\n", gp, num, mult);

    return ret;
}

/**
 * @brief Set gpio multiplex function
 * @param gp [in]   gpip group [0-8]
 * @param num [in]  gpio num [0-27]
 * @param mult [in] gpio mult value input [0:Input, 1:Output, ..., 7:IO Disable]
 * @return 0 if success, -1 if failed
 */
INT_X KWT_GPIO_Set_Mult(INT_X gp, INT_X num, INT_X mult)
{
    INT_X ret = -1;
    
    if ((gp >= 0 && gp <= 8) && (num >= 0 && num <= 27)
            && (mult >= 0 && mult <= 7)) {
        ret = set_gpio_mult(gp, num, mult);
    }
    else {
        log_t_e("Failed to set multiplex value for gpio%d\n", num);
        return KWT_ERR;
    }

    return ret;
}

/**
 * @brief Get gpio value
 * @param [in] gp   gpio group [0-8]
 * @param [in] num  gpio num [0-27]
 * @param [out] val  bool value [0,1]
 * @return 0 if success, -1 if failed
 */
INT_X KWT_GPIO_Get_Val(INT_X gp, INT_X num, INT_X *val)
{
    INT_X ret = -1;

    if ((gp >= 0 && gp <= 8) && (num >= 0 && num <= 27)) {
        ret = get_gpio_val(gp, num, val);
    }
    else {
        log_t_e("Failed to get value for gpio%d\n", num);
        return KWT_ERR;
    }

    log_t_i("gp%d num%d read value=%d\n", gp, num, *val);

    return ret;
}

/**
 * @brief Set gpio value
 * @param [in] gp   gpio group [0-8]
 * @param [in] num  gpio num [0-27]
 * @param [in] val  bool value [0,1]
 * @return 0 if success, -1 if failed
 */
INT_X KWT_GPIO_Set_Val(INT_X gp, INT_X num, BOOL_X val)
{
    INT_X ret = -1;
    if ((gp >= 0 && gp <= 8) && (num >= 0 && num <= 27)) {
        ret = set_gpio_val(gp, num, val);
    }
    else {
        log_t_e("Failed to set value for gpio%d\n", num);
        return KWT_ERR;
    }

    return ret;
}

/**
 * @brief Gpio port init
 * @return 0 if success, -1 if failed
 */
INT_X KWT_GPIO_Init(void)
{
    INT_X ret = -1;

    ret = gpio_ctrl_lib_init();
    if (ret < 0) {
        log_t_e("Failed to get initial gpio library\n");
        return KWT_ERR;
    }

    return KWT_OK;
}

/**
 * @brief Set core hardware watchdog control
 * @return 0 if success, -1 if failed
 */
INT_X KWT_HWD_SetCoreWdog()
{
    INT_X ret = -1;

    ret = KWT_GPIO_Set_Mult(6, 6, GPIO_OUTPUT);
    ret = KWT_GPIO_Set_Val(6, 6, 0);
    threadDelay(500);
    ret = KWT_GPIO_Set_Val(6, 6, 1);
    threadDelay(500);
    if (ret < 0) {
        fprintf(stderr, "Failed to set core watchdog control\n");
        return KWT_ERR;
    }

    return KWT_OK;
}

INT_X KWT_Core_SetWDO(BOOL_X enable)
{
    INT_X ret = -1;

    ret = KWT_GPIO_Set_Mult(6, 6, GPIO_OUTPUT);     //PG6
    if (enable == KWT_TRUE)
    {
        ret = KWT_GPIO_Set_Val(6, 6, 1);
        printf("high!!!!!\n");
        if (ret < 0) {
            fprintf(stderr, "Failed to set core WDO high control\n");
            return KWT_ERR;
        }
    }
    else 
    {
        ret = KWT_GPIO_Set_Val(6, 6, 0);
        if (ret < 0) {
            fprintf(stderr, "Failed to set core WDO low control\n");
            return KWT_ERR;
        }
    }

    return ret;
}
