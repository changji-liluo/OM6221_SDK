#include "stm32f10x.h"
#include "bsp_spi.h"

static void spi_delay(void)
{
    volatile unsigned char i;

    for (i = 0; i < 10; i++) {
        __NOP();
    }
}

void GPIO_Switch_Dir(GPIO_TypeDef *GPIO_Port, uint16_t GPIO_PinX, en_gpio_dir_t mode)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = GPIO_PinX;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = (mode == GpioDirIn) ? GPIO_Mode_IN_FLOATING : GPIO_Mode_Out_PP;
    GPIO_Init(GPIO_Port, &GPIO_InitStructure);
}

void RF_SPI_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;

    GPIO_InitStructure.GPIO_Pin = SPI_CSN_PIN;
    GPIO_Init(SPI_CSN_PORT, &GPIO_InitStructure);
    SPI_CS_HIGH();

    GPIO_InitStructure.GPIO_Pin = SPI_CLK_PIN;
    GPIO_Init(SPI_SCK_PORT, &GPIO_InitStructure);
    SPI_CLK_H();

#if (RF_SPI_NWIRE == SPI_3_WIRE)
    GPIO_InitStructure.GPIO_Pin = SPI_SDIO_PIN;
    GPIO_Init(SPI_SDIO_PORT, &GPIO_InitStructure);
    SPI_SDIO_L();
#else
    GPIO_InitStructure.GPIO_Pin = SPI_MOSI_PIN;
    GPIO_Init(SPI_MOSI_PORT, &GPIO_InitStructure);
    SPI_MOSI_L();

    GPIO_InitStructure.GPIO_Pin = SPI_MISO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(SPI_MISO_PORT, &GPIO_InitStructure);
#endif
}

void hard_spi_init(void)
{
    SPI_InitTypeDef SPI_InitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;

    SPI_I2S_DeInit(SPI1);

    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = SPI_CSN_PIN;
    GPIO_Init(SPI_CSN_PORT, &GPIO_InitStructure);
    SPI_CS_HIGH();

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = SPI_CLK_PIN | SPI_MOSI_PIN;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Pin = SPI_MISO_PIN;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_16;
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
    SPI_InitStructure.SPI_CRCPolynomial = 7;
    SPI_Init(SPI1, &SPI_InitStructure);
    SPI_Cmd(SPI1, ENABLE);
}

void SPI_Configuration(void)
{
#if USE_HARDWARE_SPI
    hard_spi_init();
#else
    RF_SPI_Init();
#endif
}

#if USE_HARDWARE_SPI
static unsigned char RF_spi_wrd(unsigned char TxData)
{
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET) {
    }
    SPI_I2S_SendData(SPI1, TxData);
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET) {
    }

    return (unsigned char)SPI_I2S_ReceiveData(SPI1);
}
#endif

void SPI_3wire_sendByte(unsigned char TxData)
{
    unsigned char i;

    GPIO_Switch_Dir(SPI_SDIO_PORT, SPI_SDIO_PIN, GpioDirOut);

    for (i = 0; i < 8; i++) {
        SPI_CLK_L();
        spi_delay();
        if (TxData & 0x80) {
            SPI_SDIO_H();
        } else {
            SPI_SDIO_L();
        }
        SPI_CLK_H();
        spi_delay();
        TxData <<= 1;
    }

    SPI_SDIO_L();
    SPI_CLK_L();
}

unsigned char SPI_3wire_readByte(void)
{
    unsigned char i;
    unsigned char byte = 0;

    GPIO_Switch_Dir(SPI_SDIO_PORT, SPI_SDIO_PIN, GpioDirIn);

    for (i = 0; i < 8; i++) {
        byte <<= 1;
        SPI_CLK_H();
        spi_delay();
        if (SPI_Reag_SDIO()) {
            byte++;
        }
        SPI_CLK_L();
        spi_delay();
    }

    return byte;
}

unsigned char SPI_4wire_wrd(unsigned char Data)
{
#if USE_HARDWARE_SPI
    return RF_spi_wrd(Data);
#else
    unsigned char i;
    unsigned char rx = 0;

    for (i = 0; i < 8; i++) {
        SPI_MOSI_L();
        if (Data & 0x80) {
            SPI_MOSI_H();
        }
        Data <<= 1;
        SPI_CLK_H();
        spi_delay();
        rx <<= 1;
        if (SPI_Reag_MISO()) {
            rx++;
        }
        SPI_CLK_L();
        spi_delay();
    }

    return rx;
#endif
}

void SPI_SendByte(unsigned char data)
{
#if (RF_SPI_NWIRE == SPI_3_WIRE)
    SPI_3wire_sendByte(data);
#else
    (void)SPI_4wire_wrd(data);
#endif
}

unsigned char SPI_ReadByte(void)
{
#if (RF_SPI_NWIRE == SPI_3_WIRE)
    return SPI_3wire_readByte();
#else
    return SPI_4wire_wrd(0);
#endif
}

void SPI_write_byte(unsigned char addr, unsigned char D)
{
    SPI_CS_LOW();
    SPI_SendByte(0x20 | addr);
    SPI_SendByte(D);
    SPI_CS_HIGH();
}

void SPI_wr_buffer(unsigned char addr, const unsigned char *buf, unsigned char len)
{
    SPI_CS_LOW();
    SPI_SendByte(0x20 | addr);
    while (len--) {
        SPI_SendByte(*buf++);
    }
    SPI_CS_HIGH();
}

unsigned char SPI_read_byte(unsigned char addr)
{
    unsigned char rxdata;

    SPI_CS_LOW();
    SPI_SendByte(0x00 | addr);
    rxdata = SPI_ReadByte();
    SPI_CS_HIGH();

    return rxdata;
}

void SPI_read_buffer(unsigned char addr, unsigned char *buf, unsigned char len)
{
    SPI_CS_LOW();
    SPI_SendByte(0x00 | addr);
    while (len--) {
        *buf++ = SPI_ReadByte();
    }
    SPI_CS_HIGH();
}

void SPI_Operation(unsigned char opt)
{
    SPI_CS_LOW();
    SPI_SendByte(opt);
    SPI_CS_HIGH();
}
