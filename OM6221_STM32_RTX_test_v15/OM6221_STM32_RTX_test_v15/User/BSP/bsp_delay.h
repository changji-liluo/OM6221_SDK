/*******************************************************************************
* File Name          : delay.h
* Author             : ldj@Onmicro,AE department
* Date First Issued  : 03/11/2014
* Description        : delay from system tick
********************************************************************************/

#include "stm32f10x.h"

#ifndef __DELAY_H_
#define __DELAY_H_

void delay_init(unsigned char SYSCLK);

void delay_ms(unsigned int nms);

void delay_us(unsigned long nus);

#endif
