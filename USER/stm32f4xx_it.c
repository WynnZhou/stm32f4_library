/**
  ******************************************************************************
  * @file    Project/STM32F4xx_StdPeriph_Templates/stm32f4xx_it.c 
  * @author  MCD Application Team
  * @version V1.4.0
  * @date    04-August-2014
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and 
  *          peripherals interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2014 STMicroelectronics</center></h2>
  *
  * Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software 
  * distributed under the License is distributed on an "AS IS" BASIS, 
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_it.h"
#include "usart.h"
#include "spi.h"
#include "adc.h"

#include "rs485.h"

/** @addtogroup Template_Project
  * @{
  */

/******************************************************************************/
/*            Cortex-M4 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
 
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void TIM3_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) == SET)
    {
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update); //清除中断标志位
        
    }
}

void TIM7_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM7, TIM_IT_Update) == SET) 
    {
        TIM_ClearITPendingBit(TIM7, TIM_IT_Update); //清除中断标志位

    }
}

/******************************************************************************/
/*                 STM32F4xx Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f4xx.s).                                               */
/******************************************************************************/

static void USART_IRQHandler_Template(USART_Dev *usart, void (*func)(void))
{
    USART_TypeDef* USARTx = usart->USARTx;
    
    /* 清除标志位：先读 SR 寄存器，在读 DR 寄存器 */
    /* USART 接收缓冲区非空中断 */
    if (USART_GetITStatus(USARTx, USART_IT_RXNE) != RESET)
    {
        USART_ClearITPendingBit(USARTx, USART_IT_RXNE);
        usart->rx_buf[0] = USART_ReceiveData(USARTx);
        
        func();
    }
    
    /* 清除标志位：先读 SR 寄存器，在读 DR 寄存器 */
    /* USART 总线空闲中断：从忙碌到空闲 */
    if (USART_GetITStatus(USARTx, USART_IT_IDLE) != RESET)
    {
        /* USART_ClearITPendingBit(USARTx, USART_IT_IDLE); */
        USART_ReceiveData(USARTx);
        
        DMA_Stream_TypeDef* dma_rx_stream = usart->dma.rx_stream;
        
        DMA_Cmd(dma_rx_stream, DISABLE); /* 关闭DMA */
        usart->rx_cnt = usart->rx_buf_size - DMA_GetCurrDataCounter(dma_rx_stream); //得到真正接收数据个数

        func();
        
        DMA_ClearFlag(dma_rx_stream, usart->dma.rx_FLAG_TCIF); /* 清除传输完成标志 */
        dma_rx_stream->NDTR = usart->rx_buf_size; /* 重新设置接收数据个数         */
        DMA_Cmd(dma_rx_stream, ENABLE);  /* 开启DMA */
    }
    
    /* 溢出：如果发生溢出，需要先读SR，再读DR寄存器，则可以清除不进入中断的问题 */
    if (USART_GetFlagStatus(USARTx, USART_FLAG_ORE) == SET)
    {
        USART_ClearFlag(USARTx, USART_FLAG_ORE);
        USART_ReceiveData(USARTx);
    }
}

static void do_nothing(void)
{
    /* do_nothing... */
}

/**
  * @brief  This function handles USART1 global interrupt request.
  * @param  None
  * @retval None
  */
void USART1_IRQHandler(void)
{
    USART_IRQHandler_Template(&usart1, &do_nothing);
}

/**
  * @brief  This function handles USART2 global interrupt request.
  * @param  None
  * @retval None
  */
void USART2_IRQHandler(void)
{
    USART_IRQHandler_Template(&usart2, &do_nothing);
}

/**
  * @brief  This function handles USART3 global interrupt request.
  * @param  None
  * @retval None
  */
void USART3_IRQHandler(void)
{
    USART_IRQHandler_Template(&usart3, &do_nothing);
}

/**
  * @brief  This function handles UART4 global interrupt request.
  * @param  None
  * @retval None
  */
void UART4_IRQHandler(void)
{
    USART_IRQHandler_Template(&uart4, &do_nothing);
}

/**
  * @brief  This function handles UART5 global interrupt request.
  * @param  None
  * @retval None
  */
void UART5_IRQHandler(void)
{
    USART_IRQHandler_Template(&uart5, &do_nothing);
}

/**
  * @brief  This function handles USART6 global interrupt request.
  * @param  None
  * @retval None
  */
void USART6_IRQHandler(void)
{
    USART_IRQHandler_Template(&usart6, &do_nothing);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void SPI1_IRQHandler(void)
{
    if (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) != RESET) 
    {
        SPI_I2S_ClearFlag(SPI1, SPI_I2S_FLAG_RXNE); /* 一定要清除中断标志 */
        spi1.rx_buf[spi1.rx_cnt] = SPI_I2S_ReceiveData(SPI1);
        if (spi1.rx_cnt < spi1.rx_buf_size) {
            spi1.rx_cnt++;
        } else {
            spi1.rx_cnt = 0;
        }
    }
}

void SPI2_IRQHandler(void)
{
    if (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) != RESET)
    {
        SPI_I2S_ClearFlag(SPI2, SPI_I2S_FLAG_RXNE); /* 一定要清除中断标志 */
        spi2.rx_buf[spi2.rx_cnt] = SPI_I2S_ReceiveData(SPI2);
        if (spi2.rx_cnt < spi2.rx_buf_size) {
            spi2.rx_cnt++;
        } else {
            spi2.rx_cnt = 0;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
/* 外部中断0服务程序 */
void EXTI0_IRQHandler(void)
{
    EXTI_ClearITPendingBit(EXTI_Line0);     /* 清除LINE0上的中断标志位  */
}

/* 外部中断2服务程序 */
void EXTI2_IRQHandler(void)
{
    EXTI_ClearITPendingBit(EXTI_Line2);     /* 清除LINE2上的中断标志位  */
}

/* 外部中断3服务程序 */
void EXTI3_IRQHandler(void)
{
    EXTI_ClearITPendingBit(EXTI_Line3);     /* 清除LINE3上的中断标志位   */
}

/* 外部中断4服务程序 */
void EXTI4_IRQHandler(void)
{
    EXTI_ClearITPendingBit(EXTI_Line4);     /* 清除LINE4上的中断标志位   */
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
/**
  * @brief  DMA 发送完成中断 发送完毕之后触发中断 然后将总线切换到接收模式
  * @param  None
  * @retval None
  */
/* usart3 */
void DMA1_Stream3_IRQHandler(void)
{
    /* 传输完成中断 */
    if (DMA_GetFlagStatus(DMA1_Stream3, DMA_FLAG_TCIF3) != RESET)
    {
        DMA_ClearFlag(DMA1_Stream3, DMA_FLAG_TCIF3);
        DMA_Cmd(DMA1_Stream3, DISABLE);
    }
    /* 传输错误中断 */
    if (DMA_GetFlagStatus(DMA1_Stream3, DMA_FLAG_TEIF3) != RESET)
    {
        DMA_ClearFlag(DMA1_Stream3, DMA_FLAG_TEIF3);
        DMA_Cmd(DMA1_Stream3, DISABLE);
    }
}
/* uart4 spi2 */
void DMA1_Stream4_IRQHandler(void)
{
    /* 传输完成中断 */
    if (DMA_GetFlagStatus(DMA1_Stream4, DMA_FLAG_TCIF4) != RESET)
    {
        DMA_ClearFlag(DMA1_Stream4, DMA_FLAG_TCIF4);
        DMA_Cmd(DMA1_Stream4, DISABLE);
    }
    /* 传输错误中断 */
    if (DMA_GetFlagStatus(DMA1_Stream4, DMA_FLAG_TEIF4) != RESET)
    {
        DMA_ClearFlag(DMA1_Stream4, DMA_FLAG_TEIF4);
        DMA_Cmd(DMA1_Stream4, DISABLE);
    }
}
/* usart2 */
void DMA1_Stream6_IRQHandler(void)
{
    /* 传输完成中断 */
    if (DMA_GetFlagStatus(DMA1_Stream6, DMA_FLAG_TCIF6) != RESET)
    {
        DMA_ClearFlag(DMA1_Stream6, DMA_FLAG_TCIF6);
        DMA_Cmd(DMA1_Stream6, DISABLE);
    }
    /* 传输错误中断 */
    if (DMA_GetFlagStatus(DMA1_Stream6, DMA_FLAG_TEIF6) != RESET)
    {
        DMA_ClearFlag(DMA1_Stream6, DMA_FLAG_TEIF6);
        DMA_Cmd(DMA1_Stream6, DISABLE);
    }
}
/* uart5 */
void DMA1_Stream7_IRQHandler(void)
{
    /* 传输完成中断 */
    if (DMA_GetFlagStatus(DMA1_Stream7, DMA_FLAG_TCIF7) != RESET)
    {
        DMA_ClearFlag(DMA1_Stream7, DMA_FLAG_TCIF7);
        DMA_Cmd(DMA1_Stream7, DISABLE);
    }
    /* 传输错误中断 */
    if (DMA_GetFlagStatus(DMA1_Stream7, DMA_FLAG_TEIF7) != RESET)
    {
        DMA_ClearFlag(DMA1_Stream7, DMA_FLAG_TEIF7);
        DMA_Cmd(DMA1_Stream7, DISABLE);
    }
}
/* spi1 */
void DMA2_Stream3_IRQHandler(void)
{
    /* 传输完成中断 */
    if (DMA_GetFlagStatus(DMA2_Stream3, DMA_FLAG_TCIF3) != RESET)
    {
        DMA_ClearFlag(DMA2_Stream3, DMA_FLAG_TCIF3);
        DMA_Cmd(DMA2_Stream3, DISABLE);
    }
    /* 传输错误中断 */
    if (DMA_GetFlagStatus(DMA2_Stream3, DMA_FLAG_TEIF3) != RESET)
    {
        DMA_ClearFlag(DMA2_Stream3, DMA_FLAG_TEIF3);
        DMA_Cmd(DMA2_Stream3, DISABLE);
    }
}
/* usart6 */
void DMA2_Stream6_IRQHandler(void)
{
    /* 传输完成中断 */
    if (DMA_GetFlagStatus(DMA2_Stream6, DMA_FLAG_TCIF6) != RESET)
    {
        DMA_ClearFlag(DMA2_Stream6, DMA_FLAG_TCIF6);
        DMA_Cmd(DMA2_Stream6, DISABLE);
    }
    /* 传输错误中断 */
    if (DMA_GetFlagStatus(DMA2_Stream6, DMA_FLAG_TEIF6) != RESET)
    {
        DMA_ClearFlag(DMA2_Stream6, DMA_FLAG_TEIF6);
        DMA_Cmd(DMA2_Stream6, DISABLE);
    }
}
/* usart1 */
void DMA2_Stream7_IRQHandler(void)
{
    /* 传输完成中断 */
    if (DMA_GetFlagStatus(DMA2_Stream7, DMA_FLAG_TCIF7) != RESET)
    {
        DMA_ClearFlag(DMA2_Stream7, DMA_FLAG_TCIF7);
        DMA_Cmd(DMA2_Stream7, DISABLE);
    }
    /* 传输错误中断 */
    if (DMA_GetFlagStatus(DMA2_Stream7, DMA_FLAG_TEIF7) != RESET)
    {
        DMA_ClearFlag(DMA2_Stream7, DMA_FLAG_TEIF7);
        DMA_Cmd(DMA2_Stream7, DISABLE);
    }
}


/**
  * @brief  This function handles PPP interrupt request.
  * @param  None
  * @retval None
  */
/*void PPP_IRQHandler(void)
{
}*/

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
