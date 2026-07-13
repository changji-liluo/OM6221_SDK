//------------------------------------------------------------------------------------
// bsp_spi.c
//------------------------------------------------------------------------------------
// Copyright 2019, HunterSun Electronics Co., Ltd.
// crazy_code@yeah.net
// 2019-07-17
//
// Program Description:
//
//
//

#include "ddl.h"
#include "spi.h"
#include "gpio.h"
#include "bsp_spi.h"
#include "bsp_delay.h"

/* SPI 模拟SPI(3,4线)接口初始化函数
  已经没有硬件CE的控制脚了，
  IRQ脚根据需要进行配置
*/
#if USE_HARDWARE_SPI
// 硬件SPI读写函数
static unsigned char RF_spi_wrd(unsigned char TxData)
{
	Spi_SendData(TxData);

	return Spi_ReceiveData();
}

// 硬件SPI初始化函数，4线制SPI，在对SPI读写速度有要求的必须要用硬件SPI
void hard_spi_init(void)
{
	stc_spi_config_t  SPIConfig;
	
	Clk_SwitchTo(ClkXTH);
	Clk_SetPeripheralGate(ClkPeripheralSpi,TRUE); 

	// 硬件SPI的时候，SPI口是固定的pin脚
	Gpio_SetFunc_SPI_CS_P03();
	Gpio_SetFunc_SPIMISO_P23();
	Gpio_SetFunc_SPIMOSI_P24();
	Gpio_SetFunc_SPICLK_P25();
	
	Spi_SetCS(TRUE);
	// 配置SPI
	SPIConfig.bCPHA = Spicphafirst;
	SPIConfig.bCPOL = Spicpollow;
	SPIConfig.bIrqEn = FALSE;
	SPIConfig.bMasterMode = SpiMaster;
	SPIConfig.u8BaudRate = SpiClkDiv2;
	SPIConfig.pfnIrqCb = NULL;

	Spi_Init(&SPIConfig);
	
	/*!< Start translate  */
	SPI_CS_LOW();
	RF_spi_wrd(0xff);	
	SPI_CS_HIGH();
}

#else
void RF_SPI_Init(void)
{
	stc_gpio_cfg_t stcGpioCfg;
	
	// 打开GPIO外设时钟门控
	Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE); 
	
	// 端口方向配置->输出(其它参数与以上（输入）配置参数一致)
	stcGpioCfg.enDir = GpioDirOut;
	// 端口上下拉配置->下拉
	stcGpioCfg.enPu = GpioPuDisable;
	stcGpioCfg.enPd = GpioPdDisable;

	Gpio_Init(SPI_CSN_PORT, SPI_CSN_PIN, &stcGpioCfg);
	Gpio_Init(SPI_SCK_PORT, SPI_CLK_PIN, &stcGpioCfg);
	Gpio_Init(SPI_SDIO_PORT, SPI_SDIO_PIN, &stcGpioCfg);
//	Gpio_Init(SPI_IRQ_PORT, SPI_IRQ_PIN, &stcGpioCfg);
	
	Gpio_WriteOutputIO(SPI_CSN_PORT, SPI_CSN_PIN, TRUE);
	Gpio_WriteOutputIO(SPI_SCK_PORT, SPI_CLK_PIN, TRUE);
	Gpio_WriteOutputIO(SPI_SDIO_PORT, SPI_SDIO_PIN, FALSE);
}

// 设置SDIO口方向的函数，这个是在3线SPI操作的时候，SDIO口是要切换输入，输出功能的
void GPIO_Switch_Dir(unsigned int GPIO_Port, unsigned int GPIO_PinX, en_gpio_dir_t mode)
{
	stc_gpio_cfg_t stcGpioCfg;
	
	// 端口方向配置
	stcGpioCfg.enDir = mode;
	// 端口驱动能力配置->高驱动能力
	stcGpioCfg.enDrv = GpioDrvL;
	// 端口上下拉配置->下拉
	stcGpioCfg.enPu = GpioPuEnable;
	stcGpioCfg.enPd = GpioPdDisable;
	// 端口开漏输出配置->开漏输出关闭
	stcGpioCfg.enOD = GpioOdDisable;
	
	Gpio_Init(GPIO_Port, GPIO_PinX, &stcGpioCfg);
}

// 3线SPI写操作函数
void SPI_3wire_sendByte(unsigned char TxData)
{
	unsigned char i;

	GPIO_Switch_Dir(SPI_SDIO_PORT, SPI_SDIO_PIN, GpioDirOut); // 设置DIO为输出

	for(i = 0; i < 8; i ++) 
	{
		SPI_CLK_L();
		if(TxData & 0x80){
			SPI_SDIO_H();
		}
		else{
			SPI_SDIO_L();
		}

		SPI_CLK_H();

		TxData <<= 1;
	}

	SPI_SDIO_L();
	SPI_CLK_L();
}

// 3线SPI读操作函数
unsigned char SPI_3wire_readByte(void)
{
	unsigned char i;
	unsigned char byte = 0;
	unsigned char temp = 0;

	GPIO_Switch_Dir(SPI_SDIO_PORT, SPI_SDIO_PIN, GpioDirIn); // 设置DIO为输入

	for(i = 0; i < 8; i ++) // output 8-bit
	{
		byte = byte << 1;
		SPI_CLK_H();   
		temp = SPI_Reag_SDIO();
		byte |= temp;          
		SPI_CLK_L();               
	}

	return (byte); // return read byte
}
#endif

// 4线SPI读写操作函数
unsigned char SPI_4wire_wrd(unsigned char Data)
{
#if USE_HARDWARE_SPI
	// 使用硬件SPI进行读写的时候
	return RF_spi_wrd(Data);
#else
	// 使用模拟SPI读写的时候
	unsigned char i, dt, dts;              
	dt = 0;
	dts = Data;
	for (i = 0; i < 8; i ++) 
	{   
		SPI_MOSI_L();
		if (dts & 0x80) 
			SPI_MOSI_H();
		dts <<= 1;            
		SPI_CLK_H();                              
		dt <<= 1;                 
		if (SPI_Reag_MISO()) 
			dt ++;       
		SPI_CLK_L();                 
	}

	return dt;  
#endif
}

// 封装起来的对外可调用的SPI写函数
void SPI_SendByte(unsigned char data)
{
#if (RF_SPI_NWIRE == SPI_3_WIRE)
	// 3线SPI写
	SPI_3wire_sendByte(data);
#else
	// 4线SPI读写
	SPI_4wire_wrd(data);
#endif
}

// 封装起来的对外可调用的SPI读函数
unsigned char SPI_ReadByte(void)
{
#if (RF_SPI_NWIRE == SPI_3_WIRE)
	// 3线SPI读
	return SPI_3wire_readByte();
#else
	// 4线SPI读
	return SPI_4wire_wrd(0);
#endif
}

// SPI写一个寄存器一个值操作函数
void SPI_write_byte(unsigned char addr, unsigned char D)
{
	SPI_CS_LOW();
	SPI_SendByte(0x20 | addr);
	SPI_SendByte(D);
	SPI_CS_HIGH();
}

// SPI写一个寄存器多个数值操作函数
void SPI_wr_buffer(unsigned char addr, const unsigned char* buf, unsigned char len)
{
	SPI_CS_LOW();
	SPI_SendByte(0x20 | addr);
	while(len --)
	{
		SPI_SendByte(*buf ++);
	}
	SPI_CS_HIGH();
}

// SPI读一个寄存器一个值操作函数
unsigned char SPI_read_byte(unsigned char addr)
{
	unsigned char rxdata;
	
	SPI_CS_LOW();
	SPI_SendByte(0x00 | addr);
	rxdata = SPI_ReadByte();
	SPI_CS_HIGH();
	
	return(rxdata);
}

// SPI读一个寄存器多个值操作函数
void SPI_read_buffer(unsigned char addr, unsigned char* buf, unsigned char len)
{
	SPI_CS_LOW();
	SPI_SendByte(0x00 | addr);
	
	while(len --)
	{
		*buf ++ = SPI_ReadByte();
	}
  SPI_CS_HIGH();
}

// SPI直接发命令函数
void SPI_Operation(unsigned char opt)
{	
	SPI_CS_LOW();
	SPI_SendByte(opt);
	SPI_CS_HIGH();
}
