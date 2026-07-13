/******************************************************************************
 * Include files
 ******************************************************************************/
 
/*****************************************************************
* **************************HC32F003 PIN**************************
*SDA<-         AIN4/VCIN4/P34->1						20<-P33/AIN3/VCIN3      -> F / KEY_F
*              AIN5/VCIN5/P35->2						19<-P32/AIN2/VCIN2      -> B / KEY_B
*SCK<-   AIN6/VCIN6/AVREF/P36->3						18<-P31/SWCLK
*                  RESETB/P00->4						17<-P27/SWDIO
*         XTHI/AIN7/VCIN7/P01->5						16<-P26/AIN1            
*CSN<-          XTHO/AIN8/P02->6						15<-P25/LVDIN3/VC1
*                         VSS->7						14<-P24/AIN0            -> L / KEY_L
*                        VCAP->8						13<-P23/LVDIN2/CVIN0    -> R / KEY_R
*                         VDD->9						12<-P14
*                 LVDIN1/P03->10					  11<-P15                 -> LED
******************************************************************/

#include "sysctrl.h"
#include "gpio.h"
#include "lpm.h"

#include "bsp_usart.h"
#include "bsp_hardware.h"
#include "bsp_spi.h"
#include "bsp_om6221.h"
#include "bsp_delay.h"

#include "app_om6221_test.h"

unsigned char wakeup_flag = 0;

// 时钟初始化配置
void ClkInit(void)
{
	stc_sysctrl_clk_cfg_t stcCfg;

	// 设置要使用的时钟源：此处设置RCH为22.12MHz
	Sysctrl_SetRCHTrim(SysctrlRchFreq22_12MHz);

	// 选择内部RCH作为HCLK时钟源;
	stcCfg.enClkSrc = SysctrlClkRCH;
	// HCLK SYSCLK/1
	stcCfg.enHClkDiv = SysctrlHclkDiv1;
	// PCLK 为HCLK/1
	stcCfg.enPClkDiv = SysctrlPclkDiv1;
	// 系统时钟初始化
	Sysctrl_ClkInit(&stcCfg);
}

/**
 ******************************************************************************
 ** \brief  Main function of project
 **
 ** \return uint32_t return value, if needed
 **
 ** This sample
 **
 ******************************************************************************/
int32_t main(void)
{
	ClkInit(); // 系统时钟初始化，跑22.12M
	
	///< ===============================================
	///< ============ 警告，警告，警告！！！=============
	///< ===============================================
	///< 本样例程序会进入深度休眠模式，因此以下两行代码起防护作用（防止进入深度
	///< 休眠后芯片调试功能不能再次使用），
	///< 在使用本样例时，禁止在没有唤醒机制的情况下删除以下两行代码。
	delay1ms(2000);
	delay1ms(2000);
	delay1ms(2000);
	delay1ms(2000);
	
	// 内核函数，SysTick配置
	SysTick_Config(0x5668u); // 22.12M-> 1ms// 0x1f3fu;//8M-> 1ms// 0xF9Fu; //4M-> 1ms//

	Led_port_init(); // LED灯口初始化
	
#if LOG_OUT_EN	
	debug_usart_init(115200); // 115200波特率
	printf("uart init ok.\n");
#endif

	// SPI初始化
#if USE_HARDWARE_SPI
	// 使用硬件的SPI
	hard_spi_init();
#else
	// 使用模拟SPI
	RF_SPI_Init();
#endif

	while (1) {
#if (RF_TEST_SELECT == RF_TEST_TX)
		// om6221 发送数据
		om6221_tx_test(); // 发送处理函数
#elif (RF_TEST_SELECT == RF_TEST_RX)
		// om6221 接收数据
		om6221_rx_test(); // 接收处理函数
#endif
	}
}

void SysTick_IRQHandler(void)
{
	tim2_1ms_cnt ++;
	stop_1ms_cnt ++;
	reset_1ms_cnt ++;
}

// Port2 中断服务函数
void Port2_IRQHandler(void)
{
	__disable_irq(); // 关掉总中断
	
	delay_ms(30); // 延时去抖
	
	if ((TRUE == Gpio_GetIrqStatus(KEY_L_GPIO_PORT, KEY_L_GPIO_PINS)) ||
		  (TRUE == Gpio_GetIrqStatus(KEY_R_GPIO_PORT, KEY_R_GPIO_PINS))) {
		Lpm_DisableAutoSleep(); // 关掉睡眠
				
		EnableNvic(PORT2_IRQn, DDL_IRQ_LEVEL_DEFAULT, FALSE); // 禁止IO中断
				
		OM6221_Leave_sleep(); // OM6221退出睡眠
		
		Gpio_ClearIrq(KEY_L_GPIO_PORT, KEY_L_GPIO_PINS); // 清中断标志
		Gpio_ClearIrq(KEY_R_GPIO_PORT, KEY_R_GPIO_PINS); // 清中断标志
	}
			
#if LOG_OUT_EN	
	debug_usart_init(115200); // 115200波特率
#endif
	
	wakeup_flag = 1;
	__enable_irq(); // 使能总中断
}

// Port3 中断服务函数
void Port3_IRQHandler(void)
{
	__disable_irq(); // 关掉总中断
	
	delay_ms(30); // 延时去抖
	
	if ((TRUE == Gpio_GetIrqStatus(SPI_SDIO_PORT, SPI_SDIO_PIN)) ||
		  (TRUE == Gpio_GetIrqStatus(KEY_F_GPIO_PORT, KEY_F_GPIO_PINS)) ||
		  (TRUE == Gpio_GetIrqStatus(KEY_B_GPIO_PORT, KEY_B_GPIO_PINS))) {
		Lpm_DisableAutoSleep(); // 关掉睡眠
				
		EnableNvic(PORT3_IRQn, DDL_IRQ_LEVEL_DEFAULT, FALSE); // 禁止IO中断
				
		OM6221_Leave_sleep(); // OM6221退出睡眠

		Gpio_ClearIrq(SPI_SDIO_PORT, SPI_SDIO_PIN); // 清中断标志
		Gpio_ClearIrq(KEY_F_GPIO_PORT, KEY_F_GPIO_PINS); // 清中断标
		Gpio_ClearIrq(KEY_B_GPIO_PORT, KEY_B_GPIO_PINS); // 清中断标志
	}
	
#if LOG_OUT_EN	
	debug_usart_init(115200); // 115200波特率
#endif
	
	wakeup_flag = 1;
	__enable_irq(); // 使能总中断
}
