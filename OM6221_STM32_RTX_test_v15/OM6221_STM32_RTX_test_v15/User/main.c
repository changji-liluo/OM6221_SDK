#include <stdio.h>

#include "stm32f10x.h"
#include "bsp_delay.h"
#include "bsp_hardware.h"
#include "bsp_spi.h"
#include "bsp_timer.h"
#include "bsp_usart.h"
#include "bsp_utrl.h"
#include "app_om6221_test.h"

#define FW_VERSION "OM6221 STM32 firmware version v1.5.\n"
#define FW_DATE    "code date 20260713.\n"

int main(void)
{
    RCC_Configuration();
    delay_init(72);
    USART_Configuration();
    TIMERx_Configuration();
    SPI_Configuration();
    Led_port_init();

    printf(FW_VERSION);
    printf(FW_DATE);
    printf("OM6221 STM32, built %s %s\n", __TIME__, __DATE__);

    while (1) {
#if (RF_TEST_SELECT == RF_TEST_TX)
        om6221_tx_test();
#elif (RF_TEST_SELECT == RF_TEST_RX)
        om6221_rx_test();
#endif
    }
}

int fputc(int ch, FILE *f)
{
    USART_SendData(USART1, (uint8_t)ch);

    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET) {
    }

    return ch;
}
