/**
 * @file kwt_led.c
 * @author liuguangyu@inovance.com
 * @brief led control turn on/off
 * @version 0.1
 * @date 2022-12-13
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
#include "kwt_log.h"
#include "comm_error_code.h"
#include "comm_def.h"
#include "kwt_led.h"

#define TAG "kwt_led"

/* 
LED0-Red PA17
LED1-Green PI10 
*/
#define LED(NUM)   ((NUM == 0) ? "PA17" : "PI10")

typedef enum {
    KWT_LED_ON,
    KWT_LED_OFF,
};

typedef struct {
    BOOL_X bUsed;
    INT_X fdLed;
    INT_X flashStatus;
    INT_X preStatus;
} KWT_LED_ATTR_ST;

KWT_LED_ATTR_ST g_ledAttr[KWT_LED_MAX] = {
    {
        .bUsed = KWT_FALSE,
        .fdLed = -1,
        .flashStatus = KWT_LED_OFF,
    },
    {
        .bUsed = KWT_FALSE,
        .fdLed = -1,
        .flashStatus = KWT_LED_OFF,
    },
};

/**
 * @brief Led control trun on/off
 * @param [in] led_index 
 * @param [in] enable 
 * @return 0 if success; -1 if failed
 */
INT_X KWT_LED_CtrlOnOff(KWT_LED_EN led_index, BOOL_X enable)
{
    CHAR_X on[1] = {'0'};
    CHAR_X off[1] = {'1'};

    if (g_ledAttr[led_index].bUsed == KWT_FALSE) {
        fprintf(stderr, "%s[%d]: uninitialized\n", LED(led_index), __LINE__);
        return KWT_ERR;
    }

    switch (led_index)
    {
        case KWT_LED_0:
            if (enable) {
                write(g_ledAttr[led_index].fdLed, on, 1);
            } else {
                write(g_ledAttr[led_index].fdLed, off, 1);
            }
            break;
        case KWT_LED_1:
            if (enable) {
                write(g_ledAttr[led_index].fdLed, on, 1);
            } else {
                write(g_ledAttr[led_index].fdLed, off, 1);
            }
            break;
    }

    return KWT_OK;
}

/**
 * @brief Led control init
 * @return 0 if success; -1 if failed
 */
INT_X KWT_LED_Init()
{
    INT_X ret = -1;
    INT_X i;
    CHAR_X tmpPath[128] = {0};

    for (i = 0; i < KWT_LED_MAX; i++)
    {
        if (g_ledAttr[i].bUsed)
        {
            printf("%s has been initialized, exit !\n", __func__);
            return KWT_ERR;
        }

        sprintf(tmpPath, "/sys/class/gpio_sw/%s/data", LED(i));
        
        g_ledAttr[i].fdLed = open(tmpPath, O_RDWR);
        if (g_ledAttr[i].fdLed < 0) {
            fprintf(stderr, "Failed to open %s\n", tmpPath);
            return KWT_ERR;
        }

        g_ledAttr[i].bUsed = 1;
    }

    return KWT_OK;
}

/**
 * @brief Led control deinit
 * @return none
 */
void KWT_LED_DeInit()
{
    INT_X i;

    for (i = 0; i < KWT_LED_MAX; i++)
    {
        if (g_ledAttr[i].bUsed)
        {
            close(g_ledAttr[i].fdLed);
            g_ledAttr[i].bUsed = 0;
        }
    }    
}