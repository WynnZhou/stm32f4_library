/*
 * @Description: 
 * @FilePath: /STM32/USER/bsp/adc.c
 * @Author: Wei Zhou
 * @Github: https://github.com/zromyk
 * @Date: 2021-04-28 15:25:19
 * @LastEditors: Wei Zhou
 * @LastEditTime: 2021-04-28 15:25:19
 * @Copyright: Copyright  2017 muyiro. All rights reserved.
 */
 
#include "adc.h"
#include "gpio.h"
#include "rcc.h"

static void gpio_configuration(PIN_Dev pin)
{
    gpio_an_init(pin);
}

static void adc_configuration(ADC_TypeDef* ADCx)
{
    ADC_CommonInitTypeDef ADC_CommonInitStruct;
    ADC_InitTypeDef       ADC_InitStruct;

    if      (ADCx == ADC1) { RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE); }
    else if (ADCx == ADC2) { RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC2, ENABLE); }
    else if (ADCx == ADC3) { RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC3, ENABLE); }

    ADC_CommonInitStruct.ADC_Mode             = ADC_Mode_Independent;           /* 独立模式 */
    ADC_CommonInitStruct.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;   /* 两个采样阶段之间的延迟5个时钟 */
    ADC_CommonInitStruct.ADC_DMAAccessMode    = ADC_DMAAccessMode_Disabled;     /* DMA失能 */
    ADC_CommonInitStruct.ADC_Prescaler        = ADC_Prescaler_Div4;             /* 预分频4分频。ADCCLK=PCLK2/4=84/4=21Mhz,ADC时钟最好不要超过36Mhz  */
    ADC_CommonInit(&ADC_CommonInitStruct);                                      /* 初始化 */

    ADC_InitStruct.ADC_Resolution             = ADC_Resolution_12b;             /* 12位模式 */
    ADC_InitStruct.ADC_ScanConvMode           = DISABLE;                        /* 非扫描模式  */
    ADC_InitStruct.ADC_ContinuousConvMode     = DISABLE;                        /* 关闭连续转换 */
    ADC_InitStruct.ADC_ExternalTrigConvEdge   = ADC_ExternalTrigConvEdge_None;  /* 禁止触发检测，使用软件触发 */
    ADC_InitStruct.ADC_DataAlign              = ADC_DataAlign_Right;            /* 右对齐  */
    ADC_InitStruct.ADC_NbrOfConversion        = 1;                              /* 1个转换在规则序列中 也就是只转换规则序列1  */
    ADC_Init(ADCx, &ADC_InitStruct);                                            /* ADC初始化 */
}

void adc_init(ADC_TypeDef* ADCx, PIN_Dev pin)
{
    gpio_configuration(pin);
    adc_configuration(ADCx);

    ADC_Cmd(ADCx, ENABLE); /* 使能指定的ADCx */
}

uint16_t adc_read(ADC_TypeDef* ADCx, uint8_t ch)
{
    /* 设置指定ADC的规则组通道，一个序列，采样时间 */
    ADC_RegularChannelConfig(ADCx, ch, 1, ADC_SampleTime_480Cycles);    /* ADCx,ADC通道,480个周期,提高采样时间可以提高精确度 */
    ADC_SoftwareStartConv(ADCx);                                        /* 使能指定的ADCx的软件转换启动功能  */
    while(!ADC_GetFlagStatus(ADCx, ADC_FLAG_EOC))                       /* 等待转换结束 */
        ;                      
    return ADC_GetConversionValue(ADCx);                                /* 返回最近一次ADCx规则组的转换结果 */
}
