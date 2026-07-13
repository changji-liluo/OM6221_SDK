#include "bsp_hardware.h"

static void gpio_init_pin(GPIO_TypeDef *port, uint16_t pin, GPIOMode_TypeDef mode)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = pin;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = mode;
    GPIO_Init(port, &GPIO_InitStructure);
}

unsigned char ch_cnt;
unsigned char tim2_1ms_cnt;
unsigned char stop_1ms_cnt;
unsigned char reset_1ms_cnt;

rf_packet_struct *p_rf_packet_tx = (rf_packet_struct *)&Tx_Payload[0];
rf_packet_struct *p_rf_packet_rx = (rf_packet_struct *)&Rx_Payload[0];

unsigned char rf_comm_addr[5] = {0x4F, 0x4D, 0x36, 0x32, 0x32};
unsigned char rf_private_addr[5] = {0x32, 0x32, 0x36, 0x4D, 0x4F};
unsigned char rx_chip_sn[3] = {0x00, 0x00, 0x00};
unsigned char tx_chip_sn[3] = {0x00, 0x00, 0x00};
unsigned char rf_comm_ch[RF_HOP_CH_NUM] = {13, 51, 7, 34, 69};

unsigned char Tx_Payload[sizeof(rf_packet_struct)];
unsigned char Rx_Payload[sizeof(rf_packet_struct)];

void Led_port_init(void)
{
    gpio_init_pin(LED_GPIO_PORT, LED_GPIO_PINS, GPIO_Mode_Out_PP);
    LED_LOW();
}

#if (RF_TEST_SELECT == RF_TEST_TX)
void Key_port_init(void)
{
    gpio_init_pin(KEY_F_GPIO_PORT, KEY_F_GPIO_PINS, GPIO_Mode_IPU);
    gpio_init_pin(KEY_B_GPIO_PORT, KEY_B_GPIO_PINS, GPIO_Mode_IPU);
    gpio_init_pin(KEY_L_GPIO_PORT, KEY_L_GPIO_PINS, GPIO_Mode_IPU);
    gpio_init_pin(KEY_R_GPIO_PORT, KEY_R_GPIO_PINS, GPIO_Mode_IPU);
}
#elif (RF_TEST_SELECT == RF_TEST_RX)
void Motor_port_init(void)
{
    gpio_init_pin(MOTOR1_P_GPIO_PORT, MOTOR1_P_GPIO_PINS, GPIO_Mode_Out_PP);
    gpio_init_pin(MOTOR1_N_GPIO_PORT, MOTOR1_N_GPIO_PINS, GPIO_Mode_Out_PP);
    gpio_init_pin(MOTOR2_P_GPIO_PORT, MOTOR2_P_GPIO_PINS, GPIO_Mode_Out_PP);
    gpio_init_pin(MOTOR2_N_GPIO_PORT, MOTOR2_N_GPIO_PINS, GPIO_Mode_Out_PP);

    MOTOR1_P_LOW();
    MOTOR1_N_LOW();
    MOTOR2_P_LOW();
    MOTOR2_N_LOW();
}
#endif
