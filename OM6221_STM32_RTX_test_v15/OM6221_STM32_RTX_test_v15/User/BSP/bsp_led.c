/*******************************************************************************
* File Name          :  sys_hw.c
* Author             : ldj@Onmicro,AE department
* Date First Issued  : 03/11/2014
* Description        : hardware configuration
********************************************************************************/
#include "bsp_led.h"
#include "bsp_delay.h"

/*******************************************************************************
* Function Name  : LED_Configuration
* Description    : Configures the different GPIO ports.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void LED_Configuration(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;

	/*configure for LED*/
  /* Configure PB1~4. as Output push-pull */
  GPIO_InitStructure.GPIO_Pin = LED1_PIN;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_Init(LED1_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = LED2_PIN;
  GPIO_Init(LED2_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = LED3_PIN;
  GPIO_Init(LED3_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = LED4_PIN;
  GPIO_Init(LED4_PORT, &GPIO_InitStructure);
  /*end*/
}

/*******************************************************************************
* Function Name  : LED_Test
* Description    : flicker LED1~LED4 for system powerup action 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void LED_Test(void)
{
  unsigned char i;

  for(i = 0; i < 3; i ++)
  {
    LED1_ON;
    LED2_ON;
    LED3_ON;
    LED4_ON;
    delay_ms(200);
    LED1_OFF;
    LED2_OFF;
    LED3_OFF;
    LED4_OFF;
    delay_ms(200);
  }
}
