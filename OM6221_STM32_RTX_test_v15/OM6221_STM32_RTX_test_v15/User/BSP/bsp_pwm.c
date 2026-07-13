/*******************************************************************************
* File Name          :  sys_hw.c
* Author             : ldj@Onmicro,AE department
* Date First Issued  : 03/11/2014
* Description        : hardware configuration
********************************************************************************/
#include "stm32f10x.h"
#include "misc.h"

#include "bsp_pwm.h"

/*******************************************************************************
* Function Name  : PWM_Configuration
* Description    : Configures the timer controller,TIM3 for PWM out.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void PWM_Configuration(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_OCInitTypeDef TIM_OCInitStructure;
  GPIO_InitTypeDef GPIO_InitStructure;

	/* configure for PWM,remap */
	GPIO_InitStructure.GPIO_Pin = PWM_CH1_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(PWM_CH1_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = PWM_CH2_PIN;
  GPIO_Init(PWM_CH2_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = PWM_CH3_PIN;
  GPIO_Init(PWM_CH3_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = PWM_CH4_PIN;
  GPIO_Init(PWM_CH4_PORT, &GPIO_InitStructure);
	/*end*/
	
	/* -----------------------------------------------------------------------
    TIM3 Configuration: generate 4 PWM signals with 4 different duty cycles:
    TIM3CLK = 36 MHz, Prescaler = 0x0, TIM3 counter clock = 36 MHz
    TIM3 ARR Register = 999 => TIM3 Frequency = TIM3 counter clock/(ARR + 1)
    TIM3 TIMx->PSC = 35 => TIM3 Frequency = TIM3 counter clock/(ARR + 1)/(PSC+1)
    TIM3 Frequency = 1 KHz.
  ----------------------------------------------------------------------- */
	
  /* Time base configuration */
  TIM_TimeBaseStructure.TIM_Period = 999;
  TIM_TimeBaseStructure.TIM_Prescaler = 35;
  TIM_TimeBaseStructure.TIM_ClockDivision = 0;
  TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;

  TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

  /* PWM1 Mode configuration: Channel1 */
  TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
  TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Disable;
  TIM_OCInitStructure.TIM_Pulse = 0;
  TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

  TIM_OC1Init(TIM3, &TIM_OCInitStructure);

  TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);

  /* PWM1 Mode configuration: Channel2 */
  TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Disable;
  TIM_OCInitStructure.TIM_Pulse = 0;

  TIM_OC2Init(TIM3, &TIM_OCInitStructure);

  TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);

  /* PWM1 Mode configuration: Channel3 */
  TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Disable;
  TIM_OCInitStructure.TIM_Pulse = 0;

  TIM_OC3Init(TIM3, &TIM_OCInitStructure);

  TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);

  /* PWM1 Mode configuration: Channel4 */
  TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Disable;
  TIM_OCInitStructure.TIM_Pulse = 0;

  TIM_OC4Init(TIM3, &TIM_OCInitStructure);

  TIM_OC4PreloadConfig(TIM3, TIM_OCPreload_Enable);

  TIM_ARRPreloadConfig(TIM3, ENABLE);

  /* TIM3 enable counter */
  TIM_Cmd(TIM3, ENABLE);
  //TIM_Cmd(TIM3, DISABLE);
}
