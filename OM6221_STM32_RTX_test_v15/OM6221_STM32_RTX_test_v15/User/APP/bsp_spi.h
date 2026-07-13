#ifndef __BSP_SPI_H__
#define __BSP_SPI_H__

#include "stm32f10x.h"

#define USE_HARDWARE_SPI        0

#define SPI_3_WIRE              3
#define SPI_4_WIRE              4
#define RF_SPI_NWIRE            SPI_3_WIRE

#define SPI_CSN_PORT            GPIOA
#define SPI_CSN_PIN             GPIO_Pin_4
#define SPI_SCK_PORT            GPIOA
#define SPI_CLK_PIN             GPIO_Pin_5
#define SPI_MOSI_PORT           GPIOA
#define SPI_MOSI_PIN            GPIO_Pin_7
#define SPI_MISO_PORT           GPIOA
#define SPI_MISO_PIN            GPIO_Pin_6
#define SPI_SDIO_PORT           GPIOA
#define SPI_SDIO_PIN            GPIO_Pin_7

typedef enum {
    GpioDirOut = 0,
    GpioDirIn = 1
} en_gpio_dir_t;

#define SPI_CS_HIGH()           GPIO_SetBits(SPI_CSN_PORT, SPI_CSN_PIN)
#define SPI_CS_LOW()            GPIO_ResetBits(SPI_CSN_PORT, SPI_CSN_PIN)
#define SPI_MOSI_H()            GPIO_SetBits(SPI_MOSI_PORT, SPI_MOSI_PIN)
#define SPI_MOSI_L()            GPIO_ResetBits(SPI_MOSI_PORT, SPI_MOSI_PIN)
#define SPI_SDIO_H()            GPIO_SetBits(SPI_SDIO_PORT, SPI_SDIO_PIN)
#define SPI_SDIO_L()            GPIO_ResetBits(SPI_SDIO_PORT, SPI_SDIO_PIN)
#define SPI_CLK_H()             GPIO_SetBits(SPI_SCK_PORT, SPI_CLK_PIN)
#define SPI_CLK_L()             GPIO_ResetBits(SPI_SCK_PORT, SPI_CLK_PIN)

#define SPI_Reag_MISO()         GPIO_ReadInputDataBit(SPI_MISO_PORT, SPI_MISO_PIN)
#define SPI_Reag_SDIO()         GPIO_ReadInputDataBit(SPI_SDIO_PORT, SPI_SDIO_PIN)

void GPIO_Switch_Dir(GPIO_TypeDef *GPIO_Port, uint16_t GPIO_PinX, en_gpio_dir_t mode);
void RF_SPI_Init(void);
void hard_spi_init(void);
void SPI_Configuration(void);

void SPI_3wire_sendByte(unsigned char TxData);
unsigned char SPI_3wire_readByte(void);
unsigned char SPI_4wire_wrd(unsigned char Data);
void SPI_SendByte(unsigned char data);
unsigned char SPI_ReadByte(void);

void SPI_Operation(unsigned char opt);
void SPI_write_byte(unsigned char addr, unsigned char D);
void SPI_wr_buffer(unsigned char addr, const unsigned char *buf, unsigned char len);
unsigned char SPI_read_byte(unsigned char addr);
void SPI_read_buffer(unsigned char addr, unsigned char *buf, unsigned char len);

#endif
