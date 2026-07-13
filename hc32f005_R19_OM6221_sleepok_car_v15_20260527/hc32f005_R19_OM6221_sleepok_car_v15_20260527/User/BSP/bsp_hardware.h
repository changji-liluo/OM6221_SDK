#ifndef __bsp_hardware_h__
#define __bsp_hardware_h__

#include "gpio.h"
#include "bsp_om6221.h"
#include "app_om6221_test.h"

#define MOTOR1_P_GPIO_PORT	GpioPort3 // P33
#define MOTOR1_P_GPIO_PINS	GpioPin3
#define MOTOR1_N_GPIO_PORT	GpioPort3 // P32
#define MOTOR1_N_GPIO_PINS	GpioPin2
#define MOTOR2_P_GPIO_PORT	GpioPort2 // P24
#define MOTOR2_P_GPIO_PINS	GpioPin4
#define MOTOR2_N_GPIO_PORT	GpioPort2 // P23
#define MOTOR2_N_GPIO_PINS	GpioPin3

#define LED_GPIO_PORT				GpioPort1 // P15
#define LED_GPIO_PINS				GpioPin5

#define KEY_F_GPIO_PORT			GpioPort3 // P33
#define KEY_F_GPIO_PINS			GpioPin3
#define KEY_B_GPIO_PORT			GpioPort3 // P32
#define KEY_B_GPIO_PINS			GpioPin2
#define KEY_L_GPIO_PORT			GpioPort2 // P24
#define KEY_L_GPIO_PINS			GpioPin4
#define KEY_R_GPIO_PORT			GpioPort2 // P23
#define KEY_R_GPIO_PINS			GpioPin3

// 加点延时，主要是为了避免马达转向切换时MOS同时通电导致短路，但是这个延时不要加太长，避免影响时序。
#define MOTOR1_P_HIGH()			{Gpio_WriteOutputIO(MOTOR1_P_GPIO_PORT, MOTOR1_P_GPIO_PINS, TRUE);  delay_us(10);} 
#define MOTOR1_P_LOW()			{Gpio_WriteOutputIO(MOTOR1_P_GPIO_PORT, MOTOR1_P_GPIO_PINS, FALSE); delay_us(10);}
#define MOTOR1_N_HIGH()			{Gpio_WriteOutputIO(MOTOR1_N_GPIO_PORT, MOTOR1_N_GPIO_PINS, TRUE);  delay_us(10);}
#define MOTOR1_N_LOW()			{Gpio_WriteOutputIO(MOTOR1_N_GPIO_PORT, MOTOR1_N_GPIO_PINS, FALSE); delay_us(10);}
#define MOTOR2_P_HIGH()			{Gpio_WriteOutputIO(MOTOR2_P_GPIO_PORT, MOTOR2_P_GPIO_PINS, TRUE);  delay_us(10);}
#define MOTOR2_P_LOW()			{Gpio_WriteOutputIO(MOTOR2_P_GPIO_PORT, MOTOR2_P_GPIO_PINS, FALSE); delay_us(10);}
#define MOTOR2_N_HIGH()			{Gpio_WriteOutputIO(MOTOR2_N_GPIO_PORT, MOTOR2_N_GPIO_PINS, TRUE);  delay_us(10);}
#define MOTOR2_N_LOW()			{Gpio_WriteOutputIO(MOTOR2_N_GPIO_PORT, MOTOR2_N_GPIO_PINS, FALSE); delay_us(10);}

#define LED_HIGH()					Gpio_WriteOutputIO(LED_GPIO_PORT, LED_GPIO_PINS, TRUE)
#define LED_LOW()						Gpio_WriteOutputIO(LED_GPIO_PORT, LED_GPIO_PINS, FALSE)

#define KEY_F_READ()				Gpio_GetInputIO(KEY_F_GPIO_PORT, KEY_F_GPIO_PINS)
#define KEY_B_READ()				Gpio_GetInputIO(KEY_B_GPIO_PORT, KEY_B_GPIO_PINS)
#define KEY_L_READ()				Gpio_GetInputIO(KEY_L_GPIO_PORT, KEY_L_GPIO_PINS)
#define KEY_R_READ()				Gpio_GetInputIO(KEY_R_GPIO_PORT, KEY_R_GPIO_PINS)

#define LOG_OUT_EN 					1 // 是否需要串口打印信息

#if	LOG_OUT_EN
#define log_debug(format, ...)	printf(format,  ## __VA_ARGS__) // level-4 debug level message
#else
#define log_debug(format, ...)
#endif

typedef struct packet_struct
{
	unsigned char packet_type; // 发送包类型
	unsigned char rx_sn[3]; // 接收端序列号
	unsigned char tx_sn[3]; // 发送端序列号
	unsigned char user_data; // 用户数据
	unsigned char crc; // crc
}rf_packet_struct;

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

// LED指示灯端口初始化函数
void Led_port_init(void);

#if (RF_TEST_SELECT == RF_TEST_TX)
// 遥控器按键检测端口初始化函数
void Key_port_init(void);
#elif (RF_TEST_SELECT == RF_TEST_RX)
// 接收端马达控制端口初始化函数
void Motor_port_init(void);
#endif

#endif
