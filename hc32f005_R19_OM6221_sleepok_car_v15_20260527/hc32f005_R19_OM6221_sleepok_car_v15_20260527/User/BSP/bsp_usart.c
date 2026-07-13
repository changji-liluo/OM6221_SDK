#include <stdbool.h>
#include <stdio.h>

#include "bsp_usart.h"

uint8_t u8RxData[2] = {0x55,0x00};
uint8_t u8RxFlg = 0;

// UART1 中断服务函数
void Uart1_IRQHandler(void)
{
	if(TRUE == Uart_GetStatus(M0P_UART1, UartRC))
	{
		Uart_ClrStatus(M0P_UART1, UartRC);

		u8RxData[1] = Uart_ReceiveData(M0P_UART1);
		u8RxFlg = 1;
	}
}

/**
 * @brief  USART GPIO init.
 * @param  null
 * @retval null
 */
void debug_usart_init(uint32_t baud)
{
	uint16_t timer=0;
	stc_gpio_cfg_t stcGpioCfg;
	stc_uart_baud_cfg_t stcBaud;
	stc_bt_cfg_t stcBtCfg;
	stc_uart_cfg_t stcCfg;

	DDL_ZERO_STRUCT(stcGpioCfg);
	DDL_ZERO_STRUCT(stcBaud);
	DDL_ZERO_STRUCT(stcBtCfg);

	//外设时钟使能
	Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE); // 使能GPIO模块时钟
	Sysctrl_SetPeripheralGate(SysctrlPeripheralBt, TRUE); // 模式0/2可以不使能
	Sysctrl_SetPeripheralGate(SysctrlPeripheralUart1, TRUE); // 使能UART1模块时钟

	stcGpioCfg.enDir = GpioDirOut;
	Gpio_Init(GpioPort3, GpioPin5, &stcGpioCfg);
	Gpio_SetAfMode(GpioPort3, GpioPin5, GpioAf1); // 配置P35 端口为URART1_TX

//	stcGpioCfg.enDir = GpioDirIn;
//	Gpio_Init(GpioPort3, GpioPin6, &stcGpioCfg);
//	Gpio_SetAfMode(GpioPort3, GpioPin6, GpioAf1); // 配置P36 端口为URART1_RX
	
	stcBaud.bDbaud  = 0u; // 双倍波特率功能
	stcBaud.u32Baud = baud; // 更新波特率位置
	stcBaud.enMode  = UartMode3; // 计算波特率需要模式参数
	stcBaud.u32Pclk = Sysctrl_GetPClkFreq(); // 获取PCLK
	timer = Uart_SetBaudRate(M0P_UART1, &stcBaud);

	stcBtCfg.enMD = BtMode2;
	stcBtCfg.enCT = BtTimer;
	Bt_Init(TIM1, &stcBtCfg); // 调用basetimer1设置函数产生波特率
	Bt_ARRSet(TIM1,timer);
	Bt_Cnt16Set(TIM1,timer);
	Bt_Run(TIM1);
	
	stcCfg.enRunMode = UartMode3; // 更改此处来转换4种模式
	Uart_Init(M0P_UART1, &stcCfg);

	// UART中断配置
	Uart_EnableIrq(M0P_UART1, UartRxIrq);
	Uart_ClrStatus(M0P_UART1, UartRC);
	EnableNvic(UART1_IRQn, IrqLevel3, TRUE);
	Uart_DisableFunc(M0P_UART1, UartRenFunc);
}

/****************** send a array ************************/
void Usart_SendArray(uint8_t *array, uint16_t num)
{
	uint8_t i;

	for(i = 0; i < num; i ++) {
		Uart_SendDataPoll(M0P_UART1, array[i]);
	}
}

/*****************  send a string **********************/
void Usart_SendString(unsigned char pUSARTx, char *str)
{
	unsigned int k=0;
	do {
		Uart_SendDataPoll(M0P_UART1, *(str + k));
		k++;
	} while(*(str + k)!='\0');
}

int fputc(int ch, FILE *f)
{
	if (((uint8_t)ch) == '\n') {
		Uart_SendDataPoll(M0P_UART1, '\r');
	}

	Uart_SendDataPoll(M0P_UART1, ch);

	return ch;
}

int fgetc(FILE *f)
{
	return (int)Uart_ReceiveData(M0P_UART1);
}
