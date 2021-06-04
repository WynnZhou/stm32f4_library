/*
 * @Description: 
 * @FilePath: /STM32/USER/bsp/gpio.h
 * @Author: Wei Zhou
 * @Github: https://github.com/zromyk
 * @Date: 2021-04-28 15:25:19
 * @LastEditors: Wei Zhou
 * @LastEditTime: 2021-04-28 15:25:19
 * @Copyright: Copyright  2017 muyiro. All rights reserved.
 */
 
#ifndef GPIO_INIT_H
#define GPIO_INIT_H

#include "my_include.h"

// 位带操作，实现51类似的GPIO控制功能
// 具体实现思想，参考<<CM3权威指南>>第五章(87页~92页).M4同M3类似，只是寄存器地址变了.
// IO口操作宏定义
#define BITBAND(addr, bitnum) ((addr & 0xF0000000)+0x2000000+((addr &0xFFFFF)<<5)+(bitnum<<2)) 
#define MEM_ADDR(addr)  *((volatile unsigned long  *)(addr)) 
#define BIT_ADDR(addr, bitnum)   MEM_ADDR(BITBAND(addr, bitnum)) 

// IO口地址映射
#define GPIOA_ODR_Addr    (GPIOA_BASE + 20) // 0x40020014
#define GPIOB_ODR_Addr    (GPIOB_BASE + 20) // 0x40020414 
#define GPIOC_ODR_Addr    (GPIOC_BASE + 20) // 0x40020814 
#define GPIOD_ODR_Addr    (GPIOD_BASE + 20) // 0x40020C14 
#define GPIOE_ODR_Addr    (GPIOE_BASE + 20) // 0x40021014 
#define GPIOF_ODR_Addr    (GPIOF_BASE + 20) // 0x40021414    
#define GPIOG_ODR_Addr    (GPIOG_BASE + 20) // 0x40021814   
#define GPIOH_ODR_Addr    (GPIOH_BASE + 20) // 0x40021C14    
#define GPIOI_ODR_Addr    (GPIOI_BASE + 20) // 0x40022014     

#define GPIOA_IDR_Addr    (GPIOA_BASE + 16) // 0x40020010 
#define GPIOB_IDR_Addr    (GPIOB_BASE + 16) // 0x40020410 
#define GPIOC_IDR_Addr    (GPIOC_BASE + 16) // 0x40020810 
#define GPIOD_IDR_Addr    (GPIOD_BASE + 16) // 0x40020C10 
#define GPIOE_IDR_Addr    (GPIOE_BASE + 16) // 0x40021010 
#define GPIOF_IDR_Addr    (GPIOF_BASE + 16) // 0x40021410 
#define GPIOG_IDR_Addr    (GPIOG_BASE + 16) // 0x40021810 
#define GPIOH_IDR_Addr    (GPIOH_BASE + 16) // 0x40021C10 
#define GPIOI_IDR_Addr    (GPIOI_BASE + 16) // 0x40022010 
 
// IO口操作,只对单一的IO口!
// 确保n的值小于16!
#define PAout(n)   BIT_ADDR(GPIOA_ODR_Addr, n)  // 输出 
#define PAin(n)    BIT_ADDR(GPIOA_IDR_Addr, n)  // 输入 

#define PBout(n)   BIT_ADDR(GPIOB_ODR_Addr, n)  // 输出 
#define PBin(n)    BIT_ADDR(GPIOB_IDR_Addr, n)  // 输入 

#define PCout(n)   BIT_ADDR(GPIOC_ODR_Addr, n)  // 输出 
#define PCin(n)    BIT_ADDR(GPIOC_IDR_Addr, n)  // 输入 

#define PDout(n)   BIT_ADDR(GPIOD_ODR_Addr, n)  // 输出 
#define PDin(n)    BIT_ADDR(GPIOD_IDR_Addr, n)  // 输入 

#define PEout(n)   BIT_ADDR(GPIOE_ODR_Addr, n)  // 输出 
#define PEin(n)    BIT_ADDR(GPIOE_IDR_Addr, n)  // 输入

#define PFout(n)   BIT_ADDR(GPIOF_ODR_Addr, n)  // 输出 
#define PFin(n)    BIT_ADDR(GPIOF_IDR_Addr, n)  // 输入

#define PGout(n)   BIT_ADDR(GPIOG_ODR_Addr, n)  // 输出 
#define PGin(n)    BIT_ADDR(GPIOG_IDR_Addr, n)  // 输入

#define PHout(n)   BIT_ADDR(GPIOH_ODR_Addr, n)  // 输出 
#define PHin(n)    BIT_ADDR(GPIOH_IDR_Addr, n)  // 输入

#define PIout(n)   BIT_ADDR(GPIOI_ODR_Addr, n)  // 输出 
#define PIin(n)    BIT_ADDR(GPIOI_IDR_Addr, n)  // 输入

//////////////////////////////////////////////////////////////////
#define getGPIO(pin)    ((pin & 0xF0) >> 4)
#define getPIN(pin)     (pin & 0x0F)

typedef enum 
{
    PA0 = 0x00, PA1, PA2, PA3, PA4, PA5, PA6, PA7, PA8, PA9, PA10, PA11, PA12, PA13, PA14, PA15,
    PB0 = 0x10, PB1, PB2, PB3, PB4, PB5, PB6, PB7, PB8, PB9, PB10, PB11, PB12, PB13, PB14, PB15,
    PC0 = 0x20, PC1, PC2, PC3, PC4, PC5, PC6, PC7, PC8, PC9, PC10, PC11, PC12, PC13, PC14, PC15,
    PD0 = 0x30, PD1, PD2, PD3, PD4, PD5, PD6, PD7, PD8, PD9, PD10, PD11, PD12, PD13, PD14, PD15,
    PE0 = 0x40, PE1, PE2, PE3, PE4, PE5, PE6, PE7, PE8, PE9, PE10, PE11, PE12, PE13, PE14, PE15,
    PF0 = 0x50, PF1, PF2, PF3, PF4, PF5, PF6, PF7, PF8, PF9, PF10, PF11, PF12, PF13, PF14, PF15,
    PG0 = 0x60, PG1, PG2, PG3, PG4, PG5, PG6, PG7, PG8, PG9, PG10, PG11, PG12, PG13, PG14, PG15,
    // PH0 = 0x70, PH1, PH2, PH3, PH4, PH5, PH6, PH7, PH8, PH9, PH10, PH11, PH12, PH13, PH14, PH15,
    // PI0 = 0x80, PI1, PI2, PI3, PI4, PI5, PI6, PI7, PI8, PI9, PI10, PI11, PI12, PI13, PI14, PI15,
    // PJ0 = 0x90, PJ1, PJ2, PJ3, PJ4, PJ5, PJ6, PJ7, PJ8, PJ9, PJ10, PJ11, PJ12, PJ13, PJ14, PJ15,
    // PK0 = 0xA0, PK1, PK2, PK3, PK4, PK5, PK6, PK7, PK8, PK9, PK10, PK11, PK12, PK13, PK14, PK15,
} PIN_Dev;

/* initialize functions ----------------------------------------------------- */

/**
 * @brief  GPIO 初始化（输出）
 * @param  pin: Select from PIN_Dev.
 * @param  PuPd: no pull, pull up or pull down.
 *             GPIO_PuPd_NOPULL = 0x00,
 *             GPIO_PuPd_UP     = 0x01,
 *             GPIO_PuPd_DOWN   = 0x02
 * @param  bit: low or high level. (0 or 1)
 * @retval None
 */
void gpio_out_init(PIN_Dev pin, GPIOPuPd_TypeDef PuPd, uint16_t bit);

/**
 * @brief  GPIO 初始化（输入）
 * @param  pin: Select from PIN_Dev.
 * @param  PuPd: no pull, pull up or pull down.
 *             GPIO_PuPd_NOPULL = 0x00,
 *             GPIO_PuPd_UP     = 0x01,
 *             GPIO_PuPd_DOWN   = 0x02
 * @retval None
 */
void gpio_in_init(PIN_Dev pin, GPIOPuPd_TypeDef PuPd);

/**
 * @brief  GPIO 初始化（复用）
 * @param  pin: Select from PIN_Dev.
 * @param  PuPd: no pull, pull up or pull down.
 *             GPIO_PuPd_NOPULL = 0x00,
 *             GPIO_PuPd_UP     = 0x01,
 *             GPIO_PuPd_DOWN   = 0x02
 * @param  GPIO_AF: GPIO Alternat function. See file: stm32f4xx_gpio.h
 * @retval None
 */
void gpio_af_init(PIN_Dev pin, GPIOPuPd_TypeDef PuPd, uint8_t GPIO_AF);

/**
 * @brief  GPIO 初始化（模拟输入）
 * @param  pin: Select from PIN_Dev.
 * @retval None
 */
void gpio_an_init(PIN_Dev pin);

/**
 * @brief  GPIO 写
 * @param  pin: Select from PIN_Dev.
 * @param  bit: low or high level. (0 or 1)
 * @retval None
 */
void gpio_write(PIN_Dev pin, uint8_t bit);

/**
 * @brief  GPIO 读
 * @param  pin: Select from PIN_Dev.
 * @retval None
 */
uint8_t gpio_read(PIN_Dev pin);

#endif /* GPIO_INIT_H */
