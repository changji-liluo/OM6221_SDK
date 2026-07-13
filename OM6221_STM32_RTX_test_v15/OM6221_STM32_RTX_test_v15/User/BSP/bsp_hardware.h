#ifndef __BSP_HARDWARE_H__
#define __BSP_HARDWARE_H__

#include <stdio.h>
#include "stm32f10x.h"
#include "bsp_om6221.h"
#include "app_om6221_test.h"
#include "bsp_delay.h"

/* Pin map follows the OM6220 STM32 reference project where possible. */
#define MOTOR1_P_GPIO_PORT      GPIOC
#define MOTOR1_P_GPIO_PINS      GPIO_Pin_6
#define MOTOR1_N_GPIO_PORT      GPIOC
#define MOTOR1_N_GPIO_PINS      GPIO_Pin_7
#define MOTOR2_P_GPIO_PORT      GPIOC
#define MOTOR2_P_GPIO_PINS      GPIO_Pin_8
#define MOTOR2_N_GPIO_PORT      GPIOC
#define MOTOR2_N_GPIO_PINS      GPIO_Pin_9

#define LED_GPIO_PORT           GPIOB
#define LED_GPIO_PINS           GPIO_Pin_1

#define KEY_F_GPIO_PORT         GPIOB
#define KEY_F_GPIO_PINS         GPIO_Pin_5
#define KEY_B_GPIO_PORT         GPIOB
#define KEY_B_GPIO_PINS         GPIO_Pin_6
#define KEY_L_GPIO_PORT         GPIOB
#define KEY_L_GPIO_PINS         GPIO_Pin_7
#define KEY_R_GPIO_PORT         GPIOC
#define KEY_R_GPIO_PINS         GPIO_Pin_10

#define MOTOR1_P_HIGH()         do { GPIO_SetBits(MOTOR1_P_GPIO_PORT, MOTOR1_P_GPIO_PINS); delay_us(10); } while (0)
#define MOTOR1_P_LOW()          do { GPIO_ResetBits(MOTOR1_P_GPIO_PORT, MOTOR1_P_GPIO_PINS); delay_us(10); } while (0)
#define MOTOR1_N_HIGH()         do { GPIO_SetBits(MOTOR1_N_GPIO_PORT, MOTOR1_N_GPIO_PINS); delay_us(10); } while (0)
#define MOTOR1_N_LOW()          do { GPIO_ResetBits(MOTOR1_N_GPIO_PORT, MOTOR1_N_GPIO_PINS); delay_us(10); } while (0)
#define MOTOR2_P_HIGH()         do { GPIO_SetBits(MOTOR2_P_GPIO_PORT, MOTOR2_P_GPIO_PINS); delay_us(10); } while (0)
#define MOTOR2_P_LOW()          do { GPIO_ResetBits(MOTOR2_P_GPIO_PORT, MOTOR2_P_GPIO_PINS); delay_us(10); } while (0)
#define MOTOR2_N_HIGH()         do { GPIO_SetBits(MOTOR2_N_GPIO_PORT, MOTOR2_N_GPIO_PINS); delay_us(10); } while (0)
#define MOTOR2_N_LOW()          do { GPIO_ResetBits(MOTOR2_N_GPIO_PORT, MOTOR2_N_GPIO_PINS); delay_us(10); } while (0)

#define LED_HIGH()              GPIO_ResetBits(LED_GPIO_PORT, LED_GPIO_PINS)
#define LED_LOW()               GPIO_SetBits(LED_GPIO_PORT, LED_GPIO_PINS)

#define KEY_F_READ()            GPIO_ReadInputDataBit(KEY_F_GPIO_PORT, KEY_F_GPIO_PINS)
#define KEY_B_READ()            GPIO_ReadInputDataBit(KEY_B_GPIO_PORT, KEY_B_GPIO_PINS)
#define KEY_L_READ()            GPIO_ReadInputDataBit(KEY_L_GPIO_PORT, KEY_L_GPIO_PINS)
#define KEY_R_READ()            GPIO_ReadInputDataBit(KEY_R_GPIO_PORT, KEY_R_GPIO_PINS)

#define LOG_OUT_EN              1
#define RF_DEBUG_LOG_EN         1

#if (LOG_OUT_EN && RF_DEBUG_LOG_EN)
#define log_debug(format, ...)  printf(format, ## __VA_ARGS__)
#else
#define log_debug(format, ...)
#endif

typedef struct packet_struct {
    unsigned char packet_type;
    unsigned char rx_sn[3];
    unsigned char tx_sn[3];
    unsigned char user_data;
    unsigned char crc;
} rf_packet_struct;

extern unsigned char ch_cnt;
extern unsigned char tim2_1ms_cnt;
extern unsigned char stop_1ms_cnt;
extern unsigned char reset_1ms_cnt;

extern rf_packet_struct *p_rf_packet_tx;
extern rf_packet_struct *p_rf_packet_rx;

extern unsigned char rf_comm_addr[5];
extern unsigned char rf_private_addr[5];
extern unsigned char rx_chip_sn[3];
extern unsigned char tx_chip_sn[3];
extern unsigned char rf_comm_ch[RF_HOP_CH_NUM];

extern unsigned char Tx_Payload[sizeof(rf_packet_struct)];
extern unsigned char Rx_Payload[sizeof(rf_packet_struct)];

void Led_port_init(void);

#if (RF_TEST_SELECT == RF_TEST_TX)
void Key_port_init(void);
#elif (RF_TEST_SELECT == RF_TEST_RX)
void Motor_port_init(void);
#endif

#endif
