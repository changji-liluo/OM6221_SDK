/*******************************************************************************
* File Name          :  sys_hw.c
* Author             : ldj@Onmicro,AE department
* Date First Issued  : 03/11/2014
* Description        : hardware configuration
********************************************************************************/
#include "misc.h"
#include "bsp_exti.h"

/*******************************************************************************
* Function Name  : KeyBoard_Configuration
* Description    : Configures the EXTI9_5_IRQ Channel and EXTI15_10_IRQ Channel for keyboard input
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void Exti_Configuration(void)
{
	EXTI_InitTypeDef EXTI_InitStructure;
  GPIO_InitTypeDef GPIO_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
#ifdef  VECT_TAB_RAM  
  /* Set the Vector Table base location at 0x20000000 */ 
  NVIC_SetVectorTable(NVIC_VectTab_RAM, 0x0); 
#else  /* VECT_TAB_FLASH  */
  /* Set the Vector Table base location at 0x08000000 */ 
  NVIC_SetVectorTable(NVIC_VectTab_FLASH, 0x0);   
#endif
	/*no preemption mode*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);
	
	/* Enable the EXTI9_5_IRQ gloabal Interrupt ,for GPIO*/
	NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	/* Enable the EXTI15_10_IRQ gloabal Interrupt ,for GPIO*/
	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	/*connect GPIOB.5~GPIOB.7 to EXTI9_5_IRQChannel */
	GPIO_EXTILineConfig(EXTI_KEY1_PORTSOURCE, EXTI_KEY1_PINSOURCE);
	GPIO_EXTILineConfig(EXTI_KEY2_PORTSOURCE, EXTI_KEY2_PINSOURCE);
	GPIO_EXTILineConfig(EXTI_KEY3_PORTSOURCE, EXTI_KEY3_PINSOURCE);
	
	EXTI_InitStructure.EXTI_Line = EXTI_KEY1_LINE;	
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);

	EXTI_InitStructure.EXTI_Line = EXTI_KEY2_LINE;
	EXTI_Init(&EXTI_InitStructure);

	EXTI_InitStructure.EXTI_Line = EXTI_KEY3_LINE;
	EXTI_Init(&EXTI_InitStructure);

	/*connect GPIOB.5~GPIOB.7 to EXTI15_10_IRQChannel */
	GPIO_EXTILineConfig(EXTI_KEY4_PORTSOURCE, EXTI_KEY4_PINSOURCE);
	GPIO_EXTILineConfig(EXTI_KEY5_PORTSOURCE, EXTI_KEY5_PINSOURCE);
	GPIO_EXTILineConfig(EXTI_KEY6_PORTSOURCE, EXTI_KEY6_PINSOURCE);
	
	EXTI_InitStructure.EXTI_Line = EXTI_KEY4_LINE;	
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);

	EXTI_InitStructure.EXTI_Line = EXTI_KEY5_LINE;
	EXTI_Init(&EXTI_InitStructure);

	EXTI_InitStructure.EXTI_Line = EXTI_KEY6_LINE;
	EXTI_Init(&EXTI_InitStructure);

  /*configure for KEY BOARD*/
  /* Configure PB5~7,PC10~PC12*/
  GPIO_InitStructure.GPIO_Pin = EXTI_KEY1_PIN;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
  GPIO_Init(EXTI_KEY1_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = EXTI_KEY2_PIN;
  GPIO_Init(EXTI_KEY2_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = EXTI_KEY3_PIN;
  GPIO_Init(EXTI_KEY3_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = EXTI_KEY4_PIN;
  GPIO_Init(EXTI_KEY4_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = EXTI_KEY5_PIN;
  GPIO_Init(EXTI_KEY5_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = EXTI_KEY6_PIN;
  GPIO_Init(EXTI_KEY6_PORT, &GPIO_InitStructure);
  /*end*/
}
