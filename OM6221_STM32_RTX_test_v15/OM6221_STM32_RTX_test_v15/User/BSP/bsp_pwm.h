/*******************************************************************************
* File Name          : sys_hw.h
* Author             : ldj@Onmicro,AE department
* Date First Issued  : 03/11/2014
* Description        : hardware configuration
********************************************************************************/
#ifndef __BSP_PWM_H__
#define __BSP_PWM_H__

#include "stm32f10x.h"
#include "stm32f10x_tim.h"

#define PWM_CH1_CLK         RCC_APB2Periph_GPIOC
#define PWM_CH1_PORT        GPIOC
#define PWM_CH1_PIN         GPIO_Pin_6

#define PWM_CH2_CLK         RCC_APB2Periph_GPIOC
#define PWM_CH2_PORT        GPIOC
#define PWM_CH2_PIN         GPIO_Pin_7

#define PWM_CH3_CLK         RCC_APB2Periph_GPIOC
#define PWM_CH3_PORT        GPIOC
#define PWM_CH3_PIN         GPIO_Pin_8

#define PWM_CH4_CLK         RCC_APB2Periph_GPIOC
#define PWM_CH4_PORT        GPIOC
#define PWM_CH4_PIN         GPIO_Pin_9

void PWM_Configuration(void);

#endif
