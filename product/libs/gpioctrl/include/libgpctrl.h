/**
 * @file libgpctrl.h
 * @author liuguangyu@inovance.com
 * @brief gpio control library
 * @version 0.1
 * @date 2023-03-14
 */

#ifndef _LIB_GPIO_CTRL_H_
#define _LIB_GPIO_CTRL_H_

int gpio_ctrl_lib_init(void);


int set_gpio_val(int gp, int idx, int val);
int get_gpio_val(int gp, int idx, int *val);


int set_gpio_mult(int gp, int idx, int mult);
int get_gpio_mult(int gp, int idx, int *mult);


int set_gpio_pull(int gp, int idx, int pull);
int get_gpio_pull(int gp, int idx, int *pull);

int set_gpio_drv(int gp, int idx, int drv);
int get_gpio_drv(int gp, int idx, int *drv);

#endif
