/*******************************************************************************
* File Name          : sys_hw.h
* Author             : ldj@Onmicro,AE department
* Date First Issued  : 03/11/2014
* Description        : hardware configuration
********************************************************************************/
#ifndef __BSP_LED_H__
#define __BSP_LED_H__

#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "misc.h"

#define LED1_CLK            RCC_APB2Periph_GPIOB
#define LED1_PORT           GPIOB
#define LED1_PIN            GPIO_Pin_1

#define LED2_CLK            RCC_APB2Periph_GPIOB
#define LED2_PORT           GPIOB
#define LED2_PIN            GPIO_Pin_2

#define LED3_CLK            RCC_APB2Periph_GPIOB
#define LED3_PORT           GPIOB
#define LED3_PIN            GPIO_Pin_3

#define LED4_CLK            RCC_APB2Periph_GPIOB
#define LED4_PORT           GPIOB
#define LED4_PIN            GPIO_Pin_4

#define LED1_ON             GPIO_ResetBits(LED1_PORT, LED1_PIN)
#define LED1_OFF            GPIO_SetBits(LED1_PORT, LED1_PIN)

#define LED2_ON             GPIO_ResetBits(LED2_PORT, LED2_PIN)
#define LED2_OFF            GPIO_SetBits(LED2_PORT, LED2_PIN)

#define LED3_ON             GPIO_ResetBits(LED3_PORT, LED3_PIN)
#define LED3_OFF            GPIO_SetBits(LED3_PORT, LED3_PIN)

#define LED4_ON             GPIO_ResetBits(LED4_PORT, LED4_PIN)
#define LED4_OFF            GPIO_SetBits(LED4_PORT, LED4_PIN)

void LED_Configuration(void);
void LED_Test(void);

#endif
