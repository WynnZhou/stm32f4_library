/*
 * @Description: 
 * @FilePath: /STM32/USER/bsp/exit.c
 * @Author: Wei Zhou
 * @Github: https://github.com/zromyk
 * @Date: 2021-04-28 15:25:19
 * @LastEditors: Wei Zhou
 * @LastEditTime: 2021-04-28 21:58:32
 * @Copyright: Copyright  2017 muyiro. All rights reserved.
 */

#include "exti.h"
#include "nvic.h"

static void exti_configuration(PIN_Dev pin, EXTITrigger_TypeDef EXTI_Trigger)
{
    EXTI_InitTypeDef EXTI_InitStructure;

    uint8_t EXTI_PortSourceGPIOx = getGPIO(pin);
    uint8_t EXTI_PinSourcex      = getPIN(pin);
    uint32_t EXTI_Line           = EXTI_Line0 << getPIN(pin);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE); /* 使能SYSCFG时钟 */
    /* 系统配置控制器 (SYSCFG) */
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOx, EXTI_PinSourcex);
    EXTI_InitStructure.EXTI_Line    = EXTI_Line;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;  /* 中断事件 */
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger;         /* 下降沿触发 */
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;               /* 中断线使能 */
    EXTI_Init(&EXTI_InitStructure);                         /* 配置 */
}

static IRQn_Type IRQn[] = 
{
    EXTI0_IRQn, EXTI1_IRQn, EXTI2_IRQn, EXTI3_IRQn, EXTI4_IRQn
};

void exti_init(PIN_Dev pin, EXTITrigger_TypeDef EXTI_Trigger, uint8_t priority, uint8_t subPriority)
{
    if (getPIN(pin) >= sizeof(IRQn) / sizeof(IRQn_Type)) { 
        assert_param(0); /* error */
        return; 
    }
    nvic_configuration(IRQn[getPIN(pin)], priority, subPriority);
    exti_configuration(pin, EXTI_Trigger);
}
