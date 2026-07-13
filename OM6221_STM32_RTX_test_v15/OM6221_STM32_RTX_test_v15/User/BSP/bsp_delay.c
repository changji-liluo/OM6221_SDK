/*******************************************************************************
* File Name          : delay.c
* Author             : ldj@Onmicro,AE department
* Date First Issued  : 03/11/2014
* Description        : delay from system tick
********************************************************************************/
#include "stm32f10x.h"
#include "misc.h"

#include "bsp_delay.h"

#define SYSTICK_COUNTFLAG			16

static unsigned char fac_us = 0; // us延时倍乘数
static unsigned int fac_ms = 0; // ms延时倍乘数

void delay_init(unsigned char SYSCLK)
{
	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8); // 选择外部时钟  HCLK/8
	fac_us = SYSCLK / 8;		    
	fac_ms = (unsigned int)fac_us * 1000;
}								    

// SYSTICK的时钟固定为HCLK的时钟的1/8
// SYSCLK:系统时钟
void SysTick_Initaize(void)
{                                                       
	SysTick->CTRL &= (~2); // 0xfffffffb; // bit2清空，选择外部时钟  HCLK/8
	
	fac_us = (72000000 / 1000000) / 8; // 1us需计算的脉冲个数,其中(SystemFrequency/1000000)代表1US的脉冲个数,8是需要8分频	 
	fac_ms = (unsigned int)fac_us * 1000; // 1ms需计算的脉冲个数
}

void delay_ms(unsigned int nms)
{	 		  	  
	unsigned long temp;	
	
	SysTick->LOAD = (unsigned long)nms * fac_ms; // 时间加载(SysTick->LOAD为24bit)
	SysTick->VAL = 0x00; // 关闭计数器
	SysTick->CTRL = 0x01 ; // 开始倒计数
	
	do
	{
		temp = SysTick->CTRL;
	}
	while(temp & 0x01 && !(temp & (1 << 16))); // 等待时间到达  
	SysTick->CTRL = 0x00; // 关闭计数器
	SysTick->VAL = 0X00; // 清空计数器	  	    
}   
	    								   
void delay_us(unsigned long nus)
{		
	unsigned long temp;	    	 
	SysTick->LOAD = nus * fac_us; // 时间加载	  		 
	SysTick->VAL = 0x00; // 清空计数器
	SysTick->CTRL = 0x01 ; // 开始倒计数	 
	
	do
	{
		temp = SysTick->CTRL;
	}
	while(temp & 0x01 && !(temp & (1 << 16))); // 等待时间到达   
	SysTick->CTRL = 0x00; // 关闭计数器
	SysTick->VAL = 0X00; // 清空计数器 
}

