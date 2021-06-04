/*
 * @Description: 
 * @FilePath: /STM32/USER/bsp/exit.h
 * @Author: Wei Zhou
 * @Github: https://github.com/zromyk
 * @Date: 2021-04-28 15:25:19
 * @LastEditors: Wei Zhou
 * @LastEditTime: 2021-04-28 15:25:19
 * @Copyright: Copyright  2017 muyiro. All rights reserved.
 */
 
#ifndef EXTI_INIT_H
#define EXTI_INIT_H

#include "my_include.h"
#include "gpio.h"

// !!!!!!!!!!! exit 库未经过测试 !!!!!!!!!!!

/**
 * @brief: EXTI initialize function.
 * @param  pin: Select from PIN_Dev.
 * @param  EXTI_Trigger: Select from EXTITrigger_TypeDef.
 * @param  priority:    主优先级
 * @param  subPriority: 子优先级
 * @eg.    exti_init(PA0, EXTI_Trigger_Falling, 0, 0);
 */
void exti_init(PIN_Dev pin, EXTITrigger_TypeDef EXTI_Trigger, uint8_t priority, uint8_t subPriority);

#endif /* EXTI_INIT_H */
