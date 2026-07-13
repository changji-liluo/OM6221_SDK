//------------------------------------------------------------------------------------
// bsp_spi.h
//------------------------------------------------------------------------------------
// Copyright 2019, HunterSun Electronics Co., Ltd.
// crazy_code@yeah.net
// 2019-07-17
//
// Program Description:
//
//
//


#ifndef __BSP_SPI_H__
#define __BSP_SPI_H__

#include "gpio.h"

#define USE_HARDWARE_SPI		0 // 0--不使用硬件SPI，1--使用硬件SPI

#define SPI_3_WIRE					3 // SPI使用3线制通信
#define SPI_4_WIRE					4 // SPI使用4线制通信

#define RF_SPI_NWIRE				SPI_3_WIRE // 使用几线制SPI通信方式

/****************************************************************/
#if USE_HARDWARE_SPI
// 如果使用的是硬件SPI，硬件SPI的脚位是固定的
#define SPI_CS_HIGH()				Spi_SetCS(TRUE);
#define SPI_CS_LOW()				Spi_SetCS(FALSE);
#else
#define SPI_CSN_PORT				GpioPort0
#define SPI_CSN_PIN					GpioPin2 // P02
#define SPI_SCK_PORT				GpioPort3
#define SPI_CLK_PIN					GpioPin6 // P36 
#define SPI_MOSI_PORT				GpioPort1
#define SPI_MOSI_PIN				GpioPin5 // P15 
#define SPI_MISO_PORT				GpioPort2
#define SPI_MISO_PIN				GpioPin6 // P26
#define SPI_SDIO_PORT				GpioPort3
#define SPI_SDIO_PIN				GpioPin4 // P34
#define SPI_IRQ_PIN					GpioPort1 
#define SPI_IRQ_PORT				GpioPin0 // P10
/****************************************************************/

/***********************软件模拟SPI操作时每一个IO口的控制，SDIO是3线SPI时用的**********************/
#define SPI_CS_HIGH()				SPI_CSN_H()
#define SPI_CS_LOW()				SPI_CSN_L()	

// 这种方式的操作，可以达到300k左右
#define SPI_CSN_H()					{SetBit((uint32_t)&M0P_GPIO->P0OUT + SPI_CSN_PORT, SPI_CSN_PIN, TRUE);}
#define SPI_CSN_L()					{SetBit((uint32_t)&M0P_GPIO->P0OUT + SPI_CSN_PORT, SPI_CSN_PIN, FALSE);}
#define SPI_MOSI_H()				{SetBit((uint32_t)&M0P_GPIO->P0OUT + SPI_MOSI_PORT, SPI_MOSI_PIN, TRUE);}
#define SPI_MOSI_L()				{SetBit((uint32_t)&M0P_GPIO->P0OUT + SPI_MOSI_PORT, SPI_MOSI_PIN, FALSE);}
#define SPI_SDIO_H()				{SetBit((uint32_t)&M0P_GPIO->P0OUT + SPI_SDIO_PORT, SPI_SDIO_PIN, TRUE);}
#define SPI_SDIO_L()				{SetBit((uint32_t)&M0P_GPIO->P0OUT + SPI_SDIO_PORT, SPI_SDIO_PIN, FALSE);}
#define SPI_CLK_H()					{SetBit((uint32_t)&M0P_GPIO->P0OUT + SPI_SCK_PORT, SPI_CLK_PIN, TRUE);}
#define SPI_CLK_L()					{SetBit((uint32_t)&M0P_GPIO->P0OUT + SPI_SCK_PORT, SPI_CLK_PIN, FALSE);}

#define SPI_Reag_MISO()			GetBit((uint32_t)&M0P_GPIO->P0IN + SPI_MISO_PORT, SPI_MISO_PIN)
#define SPI_Reag_SDIO()			GetBit((uint32_t)&M0P_GPIO->P0IN + SPI_SDIO_PORT, SPI_SDIO_PIN)

#endif
/****************************************************************/

/*********************涉及到最底层的操作函数***********************/
// 4线SPI读写1字节数据操作函数
unsigned char SPI_4wire_wrd(unsigned char Data);
// 设置SDIO口方向的函数，这个是在3线SPI操作的时候，SDIO口是要切换输入，输出功能的
void GPIO_Switch_Dir(unsigned int GPIO_Port, unsigned int GPIO_PinX, en_gpio_dir_t mode);
// 3线SPI写1字节数据操作函数
void SPI_3wire_sendByte(unsigned char TxData);
// 3线SPI读1字节数据操作函数
unsigned char SPI_3wire_readByte(void);
// RF 模拟SPI(3,4线)接口初始化函数
void RF_SPI_Init(void);
// SPI 硬件SPI(4线)接口初始化函数
void hard_spi_init(void);

// 封装起来对外用的SPI写1字节数据操作函数
void SPI_SendByte(unsigned char data);
// 封装起来对外用的SPI读1字节数据操作函数
unsigned char SPI_ReadByte(void);

// SPI 直接写命令的函数
void SPI_Operation(unsigned char opt);
// SPI 写一个寄存器一个值的函数
void SPI_write_byte(unsigned char addr, unsigned char D);
// SPI 写一个寄存器多个值的函数
void SPI_wr_buffer(unsigned char addr, const unsigned char* buf, unsigned char len);
// SPI 读一个寄存器一个值的函数
unsigned char SPI_read_byte(unsigned char addr);
// SPI 读一个寄存器多个值的函数
void SPI_read_buffer(unsigned char addr, unsigned char* buf, unsigned char len);

#endif 
