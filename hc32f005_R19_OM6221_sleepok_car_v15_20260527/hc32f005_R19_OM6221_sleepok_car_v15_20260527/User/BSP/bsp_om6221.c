//------------------------------------------------------------------------------------
// bsp_om6221.c
//------------------------------------------------------------------------------------
// Copyright 2018, HunterSun Electronics Co., Ltd.
// crazy_code@yeah.net
// 2019-07-19
//
// Program Description:
//
//
//

#include "gpio.h"
#include "lpm.h"
#include "bt.h"
#include "uart.h"

#include "bsp_spi.h"
#include "bsp_om6221.h"
#include "bsp_delay.h"
#include "bsp_hardware.h"

void OM6221_Init(void)
{
	unsigned char temp[4];
	unsigned short chip_id = 0;

RE_INIT_RF:
	SPI_write_byte(OM6221_BANK0_FEATURE, 0x20); // 软件复位RF
	
	/* 默认是3线SPI的，如果要使用4线SPI，则上电之后要设置一下DYNPD这个寄存器，
	这个寄存器的bit3是控制SPI线数的，不管在哪里用到这个DYNPD寄存器一定要注意这点。*/
#if (RF_SPI_NWIRE == SPI_4_WIRE) 
	SPI_write_byte(OM6221_BANK0_DYNPD, 0x0F); // 4线SPI模式，默认初始化成动态数据长度
#else
	SPI_write_byte(OM6221_BANK0_DYNPD, 0x07); // 3线SPI模式，默认初始化成动态数据长度
#endif

	OM6221_CE_Low();	
	SPI_write_byte(OM6221_BANK0_CONFIG, 0x8b); // 给芯片上电，默认初始化成接收模式
	delay_ms(20); // 20ms的时间，这里延时20ms是为给了单端晶体起振预留足够时间，双端晶体可以改成3ms
	SPI_write_byte(OM6221_BANK0_PMU_CTL, 0xa8); // 设置芯片处于工作模式
	delay_ms(2); 
	
	SPI_write_byte(OM6221_BANK0_FEATURE, 0x17); // 默认初始化配置带ack
    
	OM6221_Bank_Switch(OM6221_Bank1); // 切换到BANK1

	temp[0] = 0x20; // 接收认证时配置成0x10
	temp[1] = 0xA0;
	temp[2] = 0x05;
	temp[3] = 0x0D;
	SPI_wr_buffer(OM6221_BANK1_FAGC_CTRL_1, temp, 4);

	OM6221_Bank_Switch(OM6221_Bank0); // 切换回BANK0
	
	OM6221_CE_Pulse(); // 脉冲方式激活内部校准RF
	
	delay_ms(30); // 延时35ms
	
	if((SPI_read_byte(OM6221_BANK0_RF_SETUP) & 0x20) == 0x00) // 延时了30ms还没有查到校准完成标志，则需要重新复位初始化
		goto RE_INIT_RF;
	// 如果校准完成，则继续往下执行
	
	SPI_write_byte(OM6221_BANK0_RF_SETUP, 0x47); // 清除校准完成位，写bit6为1是清除校准标志

	OM6221_Bank_Switch(OM6221_Bank1);	// 切换到BANK1
	
	SPI_read_buffer(OM6221_BANK1_CHIP_ID, (unsigned char *)&chip_id, 2);

	if ((chip_id == 0x0c05) || (chip_id == 0x0c10) || (chip_id == 0x0c13)) {
		/**********单端晶体配置***********/
//		temp[0] = 0x02; // 新增加的，固定AGC增益看下效果，如果效果不好改成自动AGC看下
//		temp[1] = 0x99;
//		temp[2] = 0xeb;
//		temp[3] = 0x9c;//0x1c;// // 自动AGC是0x1c
//		SPI_wr_buffer(OM6221_BANK1_AGC_GAIN, temp, 4);
		temp[0] = 0x0c;
		temp[1] = 0x0f;
		temp[2] = 0x09;
		SPI_wr_buffer(OM6221_BANK1_RF_IVGEN, temp, 3);
		temp[0] = 0x20;
		temp[1] = 0x00;
		temp[2] = 0x00;
		SPI_wr_buffer(OM6221_BANK1_TEST_PKDET, temp, 3);
	} else {
		/**********双端晶体配置***********/
		SPI_write_byte(OM6221_BANK1_RF_IVGEN, 0x0C);
	}
	
	temp[0] = SPI_read_byte(OM6221_BANK1_RX_CTRL);
	SPI_write_byte(OM6221_BANK1_RX_CTRL, temp[0] | 0x08);
	
	/* OM6221若想使用超过8dBm的发射功率，可以把CAL_CTL中的Pa_byps_en(bit23)配置1。结合PRE_GUARD寄存器中的Pa_bias，
	可以使最大发射功率达到10dBm。使用超过8dBm发射功率时，需要注意VDD滤波电容的位置，一定要放在VDD管脚附近，且滤波电容
	的地与芯片地管脚之间阻抗要小。否则PA在开/关瞬间的大电流，会导致VDD上产生大扰动，引起OM6221复位。 */
//	SPI_read_buffer(OM6221_BANK1_CAL_CTL, temp, 4);
//	temp[2] |= 0x80;
//	SPI_wr_buffer(OM6221_BANK1_CAL_CTL, temp, 4);

	OM6221_Bank_Switch(OM6221_Bank0);	// 注意一定要切换回BANK0，如果不在BANK0，则不能收发数据

	/* 6221最大功率档 比6220的要大 是因为6221把PA的偏置电流高大了 这样做有一个问题， 在VDD滤波电容距离管脚比较远的时候，
	PA关闭时会引起芯片复位，需要通过软件配置把PA电流调回去配置PRE_GUARD寄存器 0x0377 */
//	temp[0] = 0x77;
//	temp[1] = 0x03;
//	SPI_wr_buffer(OM6221_BANK0_PRE_GURD, temp, 2);

	SPI_write_byte(OM6221_BANK0_SETUP_RETR, 0x00); // 不开重传，默认值是0x03，也就是重传3次，所以这里要设置不重传
//	SPI_write_byte(OM6221_BANK0_EN_RXADDR, 0x0b); // 使能数据白化，使能接收，默认值是0x0b，所以这里也不用设置
	SPI_write_byte(OM6221_BANK0_RX_PW_P0, sizeof(rf_packet_struct)); // 设置数据包长度
	SPI_write_byte(OM6221_BANK0_RF_CH, RF_COM_CH); // 设置公共频点
	OM6221_Change_Addr(rf_comm_addr, 5); // 设置公共地址
	
	SPI_write_byte(OM6221_BANK0_EN_AA, 0x07 | low_dr[dr_idx]); // 使能自动应答

	// 以下这个代码里面根据具体的通信速录直接写死就行，我这里主要是测试不同速率使用的
	if (dr_idx == 0)
		SPI_write_byte(OM6221_BANK0_SETUP_VALUE, 16); // 1M速率时接收ACK超时时间，16*32us=512us，注意BANK1里面的RX_CTRL寄存器里面的RX_TM_MODE,设置超时时间单位1是32us单位，0是1us单位
	else if (dr_idx == 1)
		SPI_write_byte(OM6221_BANK0_SETUP_VALUE, 32);
	else if (dr_idx == 2)
		SPI_write_byte(OM6221_BANK0_SETUP_VALUE, 64);
	else if (dr_idx == 3)
		SPI_write_byte(OM6221_BANK0_SETUP_VALUE, 128);
	else
		SPI_write_byte(OM6221_BANK0_SETUP_VALUE, 255);
}

/*OM6220 读写寄存器函数
 cmd = code; 
 D = data
 */
void OM6221_wr_cmd(unsigned char cmd,unsigned char D)
{
	SPI_CS_LOW();
	SPI_SendByte(cmd);
	SPI_SendByte(D);
	SPI_CS_HIGH();
}

// 切换OM6220 BANK
void OM6221_Bank_Switch(OM6221_Bank_TypeDef bank)
{
	unsigned char sta;
	
	sta = SPI_read_byte(OM6221_BANK0_STATUS);
	
	if(bank != OM6221_Bank0)
	{
		if(!(sta & OM6221_Bank1))
		{
			OM6221_wr_cmd(OM6221_ACTIVATE, OM6221_ACTIVATE_DATA);
		}
	}
	else
	{
		if(sta & OM6221_Bank1)
		{
			OM6221_wr_cmd(OM6221_ACTIVATE, OM6221_ACTIVATE_DATA);
		}
	}
}

// OM6220 切换地址
void OM6221_Change_Addr(unsigned char *buf, unsigned char len)
{
	SPI_wr_buffer(OM6221_BANK0_RX_ADDR_P0, buf, len);
	SPI_wr_buffer(OM6221_BANK0_TX_ADDR, buf, len);
}

/* 切换晶体负载电容值 */
void OM6221_Change_Xtalcc(unsigned char xtal_cc)
{
	unsigned char tmp = 0x00;
	
	if(xtal_cc > 31)
		xtal_cc = 31;
	
	// 先切换到bank1,晶体负载电容值从0到31,数值越小频率月往大走，数值越大频率越往小走
	OM6221_Bank_Switch(OM6221_Bank1);  
	tmp = SPI_read_byte(OM6221_BANK1_RF_IVGEN);
	tmp &= ~0x1f;
	tmp |= xtal_cc;
	SPI_write_byte(OM6221_BANK1_RF_IVGEN, tmp);  
	OM6221_Bank_Switch(OM6221_Bank0); // 设置完之后要记得切回bank0
}

/* OM6220发送数据包函数
  buf:要发送的数据包内容指针 
  len:数据包的长度，从1到32字节 
  cmd: 发送数据包的命令，OM6221_W_TX_PAYLOAD和OM6221_W_TX_PAYLOAD_NOACK
*/
void OM6221_SendPack(unsigned char cmd, unsigned char* buf, unsigned char len)
{
	unsigned char sta;
	
	sta = SPI_read_byte(OM6221_BANK0_STATUS);
	if(!(sta & OM6221_STATUS_TX_FULL))
	{
		SPI_wr_buffer(cmd, buf, len);
	}
}

/* 写自动ACK数据到TX_FIFO，这个命令需要在进入接收之前先写好，接收到
** 要回ACK的数据之后就会自动把数据回回去发送端。*/
void OM6221_Write_Ack_Payload(unsigned char PipeNum, unsigned char *pBuf, unsigned char bytes)
{
	SPI_wr_buffer(OM6221_W_ACK_PAYLOAD | PipeNum, pBuf, bytes);
}

// OM6220 CE拉高
void OM6221_CE_High(void)
{
	SPI_Operation(OM6221_CMD_CE_HIGH);
}

// OM6220 CE拉低
void OM6221_CE_Low(void)
{
	// 使用命令的方式控制CE拉高拉低
	SPI_Operation(OM6221_CMD_CE_LOW);
}

// OM6220 CE拉高拉低
void OM6221_CE_Pulse(void)
{
	SPI_Operation(OM6221_CMD_CE_PULSE); // 6221可以直接使用命令
}

#if (RF_TEST_SELECT == RF_TEST_TX)
/*OM6221芯片睡眠时CNS为高电平mcu对应的脚要输出高电平，IRQ脚默认高对应的MCU脚不能配置下拉
*/
static void App_LowPowerModeGpioSet(void)
{
	///< 打开GPIO外设时钟门控
	Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE);

	// swd as gpio
	Sysctrl_SetFunc(SysctrlSWDUseIOEn, TRUE);

	///< 配置为数字端口
	M0P_GPIO->P0ADS = 0;
	M0P_GPIO->P1ADS = 0;
	M0P_GPIO->P2ADS = 0;
	M0P_GPIO->P3ADS = 0;

	///< 配置为端口输入（除LED,SCN,SCK端口外）
	M0P_GPIO->P0DIR = 0XFFFB; // P02->CSN
	M0P_GPIO->P1DIR = 0XFFDF; // P15->LED
	M0P_GPIO->P2DIR = 0XFFFF;
	M0P_GPIO->P3DIR = 0xFFBF; // P36->SCK

	///< 输入下拉（除KEY端口以外）
	M0P_GPIO->P0PD = 0xFFFB; // P02->CSN
	M0P_GPIO->P1PD = 0xFFDF; // P15->LED
	M0P_GPIO->P2PD = 0xFFE7; // P23,24->KEY
	M0P_GPIO->P3PD = 0xFFB3; // P32->KEY,33->KEY,34->SDA_WAKEUP,P36->SCK 因为P36是SCK,输出低电平，所以这里配置下拉
}
#endif

extern unsigned char wakeup_flag;

/* 芯片进入低功耗模式 */
void OM6221_Enter_sleep(void)
{  
#if (RF_TEST_SELECT == RF_TEST_TX)
	__disable_irq(); // 关闭总中断，避免IO抖动多次进入中断
	
	SPI_write_byte(OM6221_BANK0_PMU_CTL, 0xA9); // RF进入deepsleep模式

	delay_ms(1); // 不可缺少
	
	// 如果没有使用OM6221的扩展IO，可以直接使用SPI_write_byte(OM6221_BANK0_CONFIG, ret & ~0x02);这个操作
//	SPI_write_byte(OM6221_BANK0_CONFIG, 0x00); // config->pwrup=0,关电，因为CSN要晚拉高，所以不直接使用写函数，要拆开来操作
	
	/********* 如果使用OM6221的扩展IO唤醒，则改成这样操作 ***********/
	SPI_CS_LOW();
	SPI_SendByte(0x20 | OM6221_BANK0_CONFIG);
	SPI_SendByte(0x00); // config->pwrup=0,关电
	
	// SDA(MOSI)对应的MCU IO切换为输入，
	GPIO_Switch_Dir(SPI_SDIO_PORT, SPI_SDIO_PIN, GpioDirIn); // 设置DIO为输入
	// 设置该IO为低电平唤醒，然后拉高CSN，MCU需要在拉高CSN之后20us进入睡眠
	
	// 在这里加入设置低电平唤醒的代码
	///< 打开并配置按键端口为下降沿中断
	EnableNvic(PORT3_IRQn, DDL_IRQ_LEVEL_DEFAULT, TRUE);

	Gpio_ClearIrq(SPI_SDIO_PORT, SPI_SDIO_PIN); // 清SDA脚中断状态
	Gpio_EnableIrq(SPI_SDIO_PORT, SPI_SDIO_PIN, GpioIrqFalling); // 使能SDA脚下降沿中断
	
	// 下面这里的代码是MCU pin脚直接接的按键
	EnableNvic(PORT2_IRQn, DDL_IRQ_LEVEL_DEFAULT, TRUE);
	Gpio_ClearIrq(KEY_F_GPIO_PORT, KEY_F_GPIO_PINS);
	Gpio_ClearIrq(KEY_B_GPIO_PORT, KEY_B_GPIO_PINS);
	Gpio_ClearIrq(KEY_L_GPIO_PORT, KEY_L_GPIO_PINS);
	Gpio_ClearIrq(KEY_R_GPIO_PORT, KEY_R_GPIO_PINS);
	Gpio_EnableIrq(KEY_F_GPIO_PORT, KEY_F_GPIO_PINS, GpioIrqFalling);
	Gpio_EnableIrq(KEY_B_GPIO_PORT, KEY_B_GPIO_PINS, GpioIrqFalling);
	Gpio_EnableIrq(KEY_L_GPIO_PORT, KEY_L_GPIO_PINS, GpioIrqFalling);
	Gpio_EnableIrq(KEY_R_GPIO_PORT, KEY_R_GPIO_PINS, GpioIrqFalling);
	
	App_LowPowerModeGpioSet();
	
	SPI_CS_HIGH(); // MCU需要在拉高CSN之后20us进入睡眠
	/*****************************************************************/

	wakeup_flag = 0;
	__enable_irq(); // 打开总中断
	Lpm_GotoDeepSleep(TRUE); // 进入低功耗模式
	
	while(1) {
		if (wakeup_flag == 1)
			break;
	}
#else
	SPI_write_byte(OM6221_BANK0_PMU_CTL, 0xA9); // RF进入deepsleep模式

	delay_ms(1); // 不可缺少
	
	SPI_write_byte(OM6221_BANK0_CONFIG, 0x00); // config->pwrup=0,关电，因为CSN要晚拉高，所以不直接使用写函数，要拆开来操作
#endif
}
	
/* 芯片退出低功耗模式 */
void OM6221_Leave_sleep(void)
{  
	SPI_write_byte(OM6221_BANK0_CONFIG, 0x8A); // config->pwrup=1,上电
	
	delay_ms(10); // 等待晶体起振，这个延时根据晶体的情况修改，好的晶体2ms都可以，差的晶体可能要更久一些
	
	SPI_write_byte(OM6221_BANK0_PMU_CTL, 0xa8); // 设置芯片进入工作模式
	
	delay_ms(1); // 等RF恢复工作状态。
}

// 打印OM6220所有寄存器函数，，调试的时候可以使用，产品上不需要移植这个
void OM6221_Dump_RF_Register(void)
{
#if 0
	unsigned char reg_value;
	unsigned char temp[6]; 
	signed char i;

	SPI_Operation(OM6221_CMD_CE_LOW);
  
	OM6221_Bank_Switch(OM6221_Bank0);
    
	SPI_read_buffer(OM6221_BANK0_CONFIG, &reg_value, 1);
	printf("OM6221_BANK0_CONFIG: %02x\n", reg_value);  
  
	SPI_read_buffer(OM6221_BANK0_EN_AA, &reg_value, 1);
	printf("OM6221_BANK0_EN_AA: %02x\n", reg_value); 

	SPI_read_buffer(OM6221_BANK0_EN_RXADDR, &reg_value, 1);
	printf("OM6221_BANK0_EN_RXADDR: %02x\n", reg_value);  

	SPI_read_buffer(OM6221_BANK0_PMU_CTL, &reg_value, 1);
	printf("OM6221_BANK0_PMU_CTL: %02x\n", reg_value); 
  
	SPI_read_buffer(OM6221_BANK0_SETUP_RETR, &reg_value, 1);
	printf("OM6221_BANK0_SETUP_RETR: %02x\n", reg_value);	
	
	SPI_read_buffer(OM6221_BANK0_RF_CH, &reg_value, 1);
	printf("OM6221_BANK0_RF_CH: %02x\n", reg_value); 
  
	SPI_read_buffer(OM6221_BANK0_RF_SETUP, &reg_value, 1);
	printf("OM6221_BANK0_RF_SETUP: %02x\n", reg_value); 

	SPI_read_buffer(OM6221_BANK0_STATUS, &reg_value, 1);
	printf("OM6221_BANK0_STATUS: %02x\n", reg_value); 
	
	SPI_read_buffer(OM6221_BANK0_OBSERVE_TX, &reg_value, 1);
	printf("OM6221_BANK0_OBSERVE_TX: %02x\n", reg_value); 
	
	SPI_read_buffer(OM6221_BANK0_RX_ADDR_P0, temp, 5);
	printf("OM6221_BANK0_RX_ADDR_P0: "); 
	for(i = 4; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n");
  
	SPI_read_buffer(OM6221_BANK0_RX_ADDR_P1, &reg_value, 1);
	printf("OM6221_BANK0_RX_ADDR_P1: %02x\n", reg_value); 
  
	SPI_read_buffer(OM6221_BANK0_RX_ADDR_P2, &reg_value, 1);
	printf("OM6221_BANK0_RX_ADDR_P2: %02x\n", reg_value); 
	
	SPI_read_buffer(OM6221_BANK0_EXT_IO_INOUT, &reg_value, 1);
	printf("OM6221_BANK0_EXT_IO_INOUT: %02x\n", reg_value); 

	SPI_read_buffer(OM6221_BANK0_EXT_IO_CTL, temp, 4);
	printf("OM6221_BANK0_EXT_IO_CTL: "); 
	for(i = 3; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n");

	SPI_read_buffer(OM6221_BANK0_TX_ADDR, temp, 5);
	printf("OM6221_BANK0_TX_ADDR: "); 
	for(i = 4; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n");
	
	SPI_read_buffer(OM6221_BANK0_RX_PW_P0, &reg_value, 1);
	printf("OM6221_BANK0_RX_PW_P0: %02x\n", reg_value); 
  
	SPI_read_buffer(OM6221_BANK0_RX_PW_P1, &reg_value, 1);
	printf("OM6221_BANK0_RX_PW_P1: %02x\n", reg_value);	
	
	SPI_read_buffer(OM6221_BANK0_RX_PW_P2, &reg_value, 1);
	printf("OM6221_BANK0_RX_PW_P2: %02x\n", reg_value); 

	SPI_read_buffer(OM6221_BANK0_FIFO_STATUS, &reg_value, 1);
	printf("OM6221_BANK0_FIFO_STATUS: %02x\n", reg_value);  
  
	SPI_read_buffer(OM6221_BANK0_CONFIG_EXT, &reg_value, 1);
	printf("OM6221_BANK0_CONFIG_EXT: %02x\n", reg_value); 
	
	SPI_read_buffer(OM6221_BANK0_DYNPD, &reg_value, 1);
	printf("OM6221_BANK0_DYNPD: %02x\n", reg_value); 
  
	SPI_read_buffer(OM6221_BANK0_FEATURE, &reg_value, 1);
	printf("OM6221_BANK0_FEATURE: %02x\n", reg_value); 

	SPI_read_buffer(OM6221_BANK0_SETUP_VALUE, temp, 4);
	printf("OM6221_BANK0_SETUP_VALUE: ");
	for(i = 3; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n");
  
	SPI_read_buffer(OM6221_BANK0_PRE_GURD, temp, 3);
	printf("OM6221_BANK0_PRE_GURD: ");  
	for(i = 2; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\r\n");
  
	OM6221_Bank_Switch(OM6221_Bank1);

	SPI_read_buffer(OM6221_BANK1_CHIP_ID, temp, 2);
	printf("OM6221_BANK1_CHIP_ID:");
	for(i = 1; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n"); 
  
	SPI_read_buffer(OM6221_BANK1_PLL_CTL0, temp, 4);
	printf("OM6221_BANK1_PLL_CTL0:");
	for(i = 3; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n");  

	SPI_read_buffer(OM6221_BANK1_PLL_CTL1, temp, 3);
	printf("OM6221_BANK1_PLL_CTL1:");
	for(i = 2; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n");

	SPI_read_buffer(OM6221_BANK1_CAL_CTL, temp, 4);
	printf("OM6221_BANK1_CAL_CTL:");
	for(i = 3; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n");

	SPI_read_buffer(OM6221_BANK1_STATUS, &reg_value, 1);
	printf("OM6221_BANK1_STATUS:%02x\n", reg_value);   

	SPI_read_buffer(OM6221_BANK1_STATE, temp, 2);
	printf("OM6221_BANK1_STATE:");
	for(i = 1; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n"); 

	SPI_read_buffer(OM6221_BANK1_CHAN, temp, 4);
	printf("OM6221_BANK1_CHAN:");
	for(i = 3; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n");    

	SPI_read_buffer(OM6221_BANK1_FDEV, &reg_value, 1);
	printf("OM6221_BANK1_FDEV:%02x\n", reg_value);  
	
	SPI_read_buffer(OM6221_BANK1_DAC_RANGE, &reg_value, 1);
	printf("OM6221_BANK1_DAC_RANGE:%02x\n", reg_value);  

	SPI_read_buffer(OM6221_BANK1_CTUNING, temp, 2);
	printf("OM6221_BANK1_CTUNING:");
	for(i = 1; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n"); 
  
	SPI_read_buffer(OM6221_BANK1_FTUNING, temp, 2);
	printf("OM6221_BANK1_FTUNING:");
	for(i = 1; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n"); 
	
	SPI_read_buffer(OM6221_BANK1_RX_CTRL, temp, 2);
	printf("OM6221_BANK1_RX_CTRL:");
	for(i = 2; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n");    

	SPI_read_buffer(OM6221_BANK1_FAGC_CTRL_1, temp, 4);
	printf("OM6221_BANK1_FAGC_CTRL_1:");
	for(i = 3; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n"); 
	
	SPI_read_buffer(OM6221_BANK1_W_PLL_LCK_2, temp, 2);
	printf("OM6221_BANK1_W_PLL_LCK_2:");
	for(i = 1; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n"); 
	
	SPI_read_buffer(OM6221_BANK1_DOC_DACI, &reg_value, 1);
	printf("OM6221_BANK1_DOC_DACI:%02x\n", reg_value);  
	
	SPI_read_buffer(OM6221_BANK1_DOC_DACQ, &reg_value, 1);
	printf("OM6221_BANK1_DOC_DACQ:%02x\n", reg_value);  

	SPI_read_buffer(OM6221_BANK1_AGC_CTRL, temp, 3);
	printf("OM6221_BANK1_AGC_CTRL:");
	for(i = 2; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n"); 
	
	SPI_read_buffer(OM6221_BANK1_AGC_GAIN, temp, 4);
	printf("OM6221_BANK1_AGC_GAIN:");
	for(i = 3; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n"); 

	SPI_read_buffer(OM6221_BANK1_RF_IVGEN, temp, 3);
	printf("OM6221_BANK1_RF_IVGEN:");
	for(i = 2; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n"); 
	
	SPI_read_buffer(OM6221_BANK1_TEST_PKDET, temp, 3);
	printf("OM6221_BANK1_TEST_PKDET:");
	for(i = 2; i >= 0; i --)
		printf("%02x " , temp[i]);
	printf("\n");

	OM6221_Bank_Switch(OM6221_Bank0);
#endif
}
