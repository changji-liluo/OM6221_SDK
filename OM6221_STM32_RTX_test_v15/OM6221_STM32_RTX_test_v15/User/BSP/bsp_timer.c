/*******************************************************************************
* File Name          :  sys_hw.c
* Author             : ldj@Onmicro,AE department
* Date First Issued  : 03/11/2014
* Description        : hardware configuration
********************************************************************************/
#include "stm32f10x.h"
#include "misc.h"

#include "bsp_timer.h"

/*******************************************************************************
* Function Name  : TIMERx_Configuration
* Description    : Configures the timer controller,TIM2 only.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TIMERx_Configuration(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
  NVIC_InitTypeDef NVIC_InitStructure;

	TIM_DeInit(TIM2);
	
  /*no preemption mode*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);
	
  /* Enable the TIM2 gloabal Interrupt */
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	/* Time2  configuration */
  TIM_TimeBaseStructure.TIM_Period = 50;
  TIM_TimeBaseStructure.TIM_Prescaler = 1439;
  TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
  TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
  TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);

  /* Prescaler configuration */
//  TIM_PrescalerConfig(TIM2, 1, TIM_PSCReloadMode_Immediate);

	/* TIM IT enable */
  TIM_ITConfig(TIM2,TIM_IT_Update, ENABLE);

  /* TIM2 enable counter */
  TIM_Cmd(TIM2, ENABLE);
}
