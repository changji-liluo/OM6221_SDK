#include "bsp_hardware.h"
#include "bsp_delay.h"

unsigned char ch_cnt; // 频点索引计数值

// 注意这几个定时器计数值都是8位的，不能超过255
unsigned char tim2_1ms_cnt;
unsigned char stop_1ms_cnt;
unsigned char reset_1ms_cnt;

/* 指向要发送的数据数组的指针 */
rf_packet_struct *p_rf_packet_tx = (rf_packet_struct *)&Tx_Payload[0];
/* 指向接收到的数据数组的指针 */
rf_packet_struct *p_rf_packet_rx = (rf_packet_struct *)&Rx_Payload[0];

/* 公共地址，对码的时候使用这个地址，频点固定是2440 */
unsigned char rf_comm_addr[5] = {0x4F,0x4D,0x36,0x32,0x32}; 
/* 私有地址，正常控制的数据是在这个地址发送的 */
unsigned char rf_private_addr[5] = {0x32,0x32,0x36,0x4D,0x4F}; 

/* rx端序列号，正常遥控时候的地址要根据这个序列号去计算得到。
发送端：上电的时候默认是要设置为全FF发出去的，因为不知道接收端的地址信息
对完码之后，接收端的地址信息就拷贝到这个数组来。
接收端：通过烧录的方式烧录唯一的序列号，上电的时候得到这个序列号之后，写
到对码时要回的ack包里面去会给发送端。*/
unsigned char rx_chip_sn[3] = {0x00,0x00,0x00}; // 测试用的，事迹是烧录芯片的时候所烧录的序列号

/* tx端序列号，这个是tx端唯一的识别码，对完码之后遥控和接收只能是一一对应。
发送端：上电的时候要把这个信息写到发送数据包去，发给接收端做对码信息。
接收端：由于还不知道发送端的这个私有信息，所以上电的时候设置为全FF，当接
收到发送端的对码信息之后，这个信息就拷贝到这个数组来。*/
unsigned char tx_chip_sn[3] = {0x00,0x00,0x00}; // 测试用的，事迹是烧录芯片的时候所烧录的序列号

/* 正常通信的时候的跳频频点，第一个为对码的公共频点，后面4个为正常控制时候的频点 */
unsigned char rf_comm_ch[RF_HOP_CH_NUM] = {13, 51, 7, 34, 69};//{95, 96, 97, 98, 99}; // 

/* 要发送的数据写到这个数组。
对于发送端来说就是要发送的数据，
对于接收端来说就是要回的ack的数据。*/
unsigned char Tx_Payload[sizeof(rf_packet_struct)];

/* 接收的数据写到这个数组。
对于发送端来说就是接收到的ack的数据，
对于接收端来说就是接收到发送端的数据。*/
unsigned char Rx_Payload[sizeof(rf_packet_struct)];

// LED指示灯端口初始化函数
void Led_port_init(void)
{
	stc_gpio_cfg_t stcGpioCfg;
	
	// 打开GPIO外设时钟门控
	Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE); 
	
	// 端口方向配置->输出(其它参数与以上（输入）配置参数一致)
	stcGpioCfg.enDir = GpioDirOut;
	// 端口上下拉配置->下拉
	stcGpioCfg.enPu = GpioPuDisable;
	stcGpioCfg.enPd = GpioPdEnable;
	// GPIO IO LED端口初始化
	Gpio_Init(LED_GPIO_PORT, LED_GPIO_PINS, &stcGpioCfg);
	// LED关闭
	Gpio_WriteOutputIO(LED_GPIO_PORT, LED_GPIO_PINS, FALSE);
}

#if (RF_TEST_SELECT == RF_TEST_TX)
// 遥控端按键检测端口初始化函数
void Key_port_init(void)
{
	stc_gpio_cfg_t stcGpioCfg;
	
	// 打开GPIO外设时钟门控
	Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE);
	
	// 端口方向配置->输入
	stcGpioCfg.enDir = GpioDirIn;
	// 端口驱动能力配置->高驱动能力
	stcGpioCfg.enDrv = GpioDrvL;
	// 端口上下拉配置->无
	stcGpioCfg.enPu = GpioPuEnable;
	stcGpioCfg.enPd = GpioPdDisable;
	// 端口开漏输出配置->开漏输出关闭
	stcGpioCfg.enOD = GpioOdDisable;
	// GPIO IO USER KEY初始化
	Gpio_Init(KEY_F_GPIO_PORT, KEY_F_GPIO_PINS, &stcGpioCfg); 
	Gpio_Init(KEY_B_GPIO_PORT, KEY_B_GPIO_PINS, &stcGpioCfg); 
	Gpio_Init(KEY_L_GPIO_PORT, KEY_L_GPIO_PINS, &stcGpioCfg); 
	Gpio_Init(KEY_R_GPIO_PORT, KEY_R_GPIO_PINS, &stcGpioCfg); 
}
#elif (RF_TEST_SELECT == RF_TEST_RX)
// 接收端马达控制端口初始化函数
void Motor_port_init(void)
{
	stc_gpio_cfg_t stcGpioCfg;
	
	// 打开GPIO外设时钟门控
	Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE); 
	
	// 端口方向配置->输出(其它参数与以上（输入）配置参数一致)
	stcGpioCfg.enDir = GpioDirOut;
	// 端口上下拉配置->下拉
	stcGpioCfg.enPu = GpioPuEnable;
	stcGpioCfg.enPd = GpioPdDisable;

	Gpio_Init(MOTOR1_P_GPIO_PORT, MOTOR1_P_GPIO_PINS, &stcGpioCfg);
	Gpio_Init(MOTOR1_N_GPIO_PORT, MOTOR1_N_GPIO_PINS, &stcGpioCfg);
	Gpio_Init(MOTOR2_P_GPIO_PORT, MOTOR2_P_GPIO_PINS, &stcGpioCfg);
	Gpio_Init(MOTOR2_N_GPIO_PORT, MOTOR2_N_GPIO_PINS, &stcGpioCfg);

	Gpio_WriteOutputIO(MOTOR1_P_GPIO_PORT, MOTOR1_P_GPIO_PINS, FALSE);
	Gpio_WriteOutputIO(MOTOR1_N_GPIO_PORT, MOTOR1_N_GPIO_PINS, FALSE);
	Gpio_WriteOutputIO(MOTOR2_P_GPIO_PORT, MOTOR2_P_GPIO_PINS, FALSE);
	Gpio_WriteOutputIO(MOTOR2_N_GPIO_PORT, MOTOR2_N_GPIO_PINS, FALSE);
}
#endif
