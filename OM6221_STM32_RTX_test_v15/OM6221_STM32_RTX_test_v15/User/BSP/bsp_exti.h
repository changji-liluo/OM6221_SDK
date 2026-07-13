/*******************************************************************************
* File Name          : sys_hw.h
* Author             : ldj@Onmicro,AE department
* Date First Issued  : 03/11/2014
* Description        : hardware configuration
********************************************************************************/
#ifndef __BSP_EXTI_H__
#define __BSP_EXTI_H__

#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_exti.h"

#define EXTI_KEY1_CLK           RCC_APB2Periph_GPIOB
#define EXTI_KEY1_PORT          GPIOB
#define EXTI_KEY1_PIN           GPIO_Pin_5
#define EXTI_KEY1_PORTSOURCE    GPIO_PortSourceGPIOB
#define EXTI_KEY1_PINSOURCE     GPIO_PinSource5
#define EXTI_KEY1_LINE          EXTI_Line5

#define EXTI_KEY2_CLK           RCC_APB2Periph_GPIOB
#define EXTI_KEY2_PORT          GPIOB
#define EXTI_KEY2_PIN           GPIO_Pin_6
#define EXTI_KEY2_PORTSOURCE    GPIO_PortSourceGPIOB
#define EXTI_KEY2_PINSOURCE     GPIO_PinSource6
#define EXTI_KEY2_LINE          EXTI_Line6

#define EXTI_KEY3_CLK           RCC_APB2Periph_GPIOB
#define EXTI_KEY3_PORT          GPIOB
#define EXTI_KEY3_PIN           GPIO_Pin_7
#define EXTI_KEY3_PORTSOURCE    GPIO_PortSourceGPIOB
#define EXTI_KEY3_PINSOURCE     GPIO_PinSource7
#define EXTI_KEY3_LINE          EXTI_Line7

#define EXTI_KEY4_CLK           RCC_APB2Periph_GPIOC
#define EXTI_KEY4_PORT          GPIOC
#define EXTI_KEY4_PIN           GPIO_Pin_10
#define EXTI_KEY4_PORTSOURCE    GPIO_PortSourceGPIOC
#define EXTI_KEY4_PINSOURCE     GPIO_PinSource10
#define EXTI_KEY4_LINE          EXTI_Line10

#define EXTI_KEY5_CLK           RCC_APB2Periph_GPIOC
#define EXTI_KEY5_PORT          GPIOC
#define EXTI_KEY5_PIN           GPIO_Pin_11
#define EXTI_KEY5_PORTSOURCE    GPIO_PortSourceGPIOC
#define EXTI_KEY5_PINSOURCE     GPIO_PinSource11
#define EXTI_KEY5_LINE          EXTI_Line11

#define EXTI_KEY6_CLK           RCC_APB2Periph_GPIOC
#define EXTI_KEY6_PORT          GPIOC
#define EXTI_KEY6_PIN           GPIO_Pin_12
#define EXTI_KEY6_PORTSOURCE    GPIO_PortSourceGPIOC
#define EXTI_KEY6_PINSOURCE     GPIO_PinSource12
#define EXTI_KEY6_LINE          EXTI_Line12

void Exti_Configuration(void);

#endif
