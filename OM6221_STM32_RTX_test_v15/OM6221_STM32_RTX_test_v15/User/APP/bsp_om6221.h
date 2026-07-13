#ifndef __BSP_OM6221_H__
#define __BSP_OM6221_H__

//-------------RF command---------------------
#define OM6221_R_REGISTER			0x00 // Define read command to register
#define OM6221_W_REGISTER			0x20 // Define write command to register
#define OM6221_R_RX_PAYLOAD			0x61 // Define RX payload register address
#define OM6221_W_TX_PAYLOAD			0xA0 // Define TX payload register address
#define OM6221_FLUSH_TX				0xE1 // Define flush TX register command
#define OM6221_FLUSH_RX				0xE2 // Define flush RX register command
#define OM6221_REUSE_TX_PL			0xE3 // Define reuse TX payload register command
#define OM6221_ACTIVATE				0x50 // Define ACTIVATE features register command
#define OM6221_R_RX_PL_WID			0x60 // Define read RX payload width register command
#define OM6221_W_ACK_PAYLOAD		0xA8 // Define write ACK payload register command
#define OM6221_W_TX_PAYLOAD_NOACK	0xB0 // Define disable TX ACK for one time register command
#define OM6221_NOP					0xFF // Define No Operation, might be used to read status register
#define OM6221_READ_STATUS			0xFF

#define OM6221_ACTIVATE_DATA		0x53

#define OM6221_CMD_CE_HIGH			0xD5
#define OM6221_CMD_CE_LOW			0xD6
#define OM6221_CMD_CE_PULSE			0xD9

///  OM6221 Bank0 Register Addr
/**************************************************/               
#define OM6221_BANK0_CONFIG			0x00 // 'Config' register address
#define OM6221_BANK0_EN_AA			0x01 // 'Enable Auto Acknowledgment' register address
#define OM6221_BANK0_EN_RXADDR		0x02 // 'Enabled RX addresses' register address
#define OM6221_BANK0_PMU_CTL		0x03 // 'Setup address width' register address
#define OM6221_BANK0_SETUP_RETR		0x04 // 'Setup Auto. Retrans' register address
#define OM6221_BANK0_RF_CH			0x05 // 'OM6221 channel' register address
#define OM6221_BANK0_RF_SETUP		0x06 // 'OM6221 setup' register address
#define OM6221_BANK0_STATUS			0x07 // 'Status' register address  
#define OM6221_BANK0_OBSERVE_TX	0x08
#define OM6221_BANK0_RX_ADDR_P0		0x0A // 'RX address pipe0' register address
#define OM6221_BANK0_RX_ADDR_P1		0x0B // 'RX address pipe1' register address
#define OM6221_BANK0_RX_ADDR_P2		0x0C // 'RX address pipe2' register address
#define OM6221_BANK0_EXT_IO_INOUT	0x0E
#define OM6221_BANK0_EXT_IO_CTL		0x0F
#define OM6221_BANK0_TX_ADDR		0x10 // 'TX address' register address
#define OM6221_BANK0_RX_PW_P0		0x11 // 'RX payload width, pipe0' register address
#define OM6221_BANK0_RX_PW_P1		0x12 // 'RX payload width, pipe1' register address
#define OM6221_BANK0_RX_PW_P2		0x13 // 'RX payload width, pipe2' register address
#define OM6221_BANK0_STATUS_EXT		0x16
#define OM6221_BANK0_FIFO_STATUS	0x17 // 'FIFO Status Register' register address
#define OM6221_BANK0_CONFIG_EXT		0x18
#define OM6221_BANK0_DYNPD			0x1C // 'Enable dynamic payload length' register address
#define OM6221_BANK0_FEATURE		0x1D // 'Feature' register address
#define OM6221_BANK0_SETUP_VALUE	0x1E
#define OM6221_BANK0_PRE_GURD		0x1F

///   OM6221 Bank1 register
#define OM6221_BANK1_CHIP_ID		0x00
#define OM6221_BANK1_PLL_CTL0		0x01
#define OM6221_BANK1_PLL_CTL1		0x02
#define OM6221_BANK1_CAL_CTL		0x03
#define OM6221_BANK1_STATUS			0x07
#define OM6221_BANK1_STATE			0x08
#define OM6221_BANK1_CHAN			0x09
#define OM6221_BANK1_FDEV			0x0C
#define OM6221_BANK1_DAC_RANGE		0x0D
#define OM6221_BANK1_CTUNING		0x0F
#define OM6221_BANK1_FTUNING		0x10
#define OM6221_BANK1_RX_CTRL		0x11
#define OM6221_BANK1_FAGC_CTRL_1	0x13
#define OM6221_BANK1_W_PLL_LCK_2	0x14
#define OM6221_BANK1_DOC_DACI		0x1A
#define OM6221_BANK1_DOC_DACQ		0x1B
#define OM6221_BANK1_AGC_CTRL		0x1C
#define OM6221_BANK1_AGC_GAIN		0x1D
#define OM6221_BANK1_RF_IVGEN		0x1E
#define OM6221_BANK1_TEST_PKDET		0x1F

#define OM6221_STATUS_RX_DR			0x40
#define OM6221_STATUS_TX_DS			0x20
#define OM6221_STATUS_MAX_RT		0x10
#define OM6221_STATUS_TX_FULL		0x01

typedef enum {
	OM6221_Bank0 = 0,
	OM6221_Bank1 = 0x80
}OM6221_Bank_TypeDef;

typedef enum {
	OM6221_PRX_Mode = 0,
	OM6221_PTX_Mode,
	OM6221_Carrier_Mode
}OM6221_ModeTypeDef;

typedef enum {
	OM6221_Pwr_8db = 0,
	OM6221_Pwr_5db,
	OM6221_Pwr_4db,
	OM6221_Pwr_0db,
	OM6221_Pwr_n6db,
	OM6221_Pwr_n12db,
	OM6221_Pwr_n16db,
	OM6221_Pwr_n43db,
}OM6221_Pwr_TypeDef;

extern unsigned char low_dr[];
extern unsigned char dr_idx; // 通信速率索引值

// OM6221 初始化函数
void OM6221_Init(void);
// OM6221 CE 拉高
void OM6221_CE_High(void);
// OM6221 CE 拉低
void OM6221_CE_Low(void);
// OM6221 CE拉高拉低
void OM6221_CE_Pulse(void);
// OM6221 BANK 切换
void OM6221_Bank_Switch(OM6221_Bank_TypeDef bank);
// OM6221 切换地址
void OM6221_Change_Addr(unsigned char *buf, unsigned char len);
/* 切换晶体负载电容值 */
void OM6221_Change_Xtalcc(unsigned char xtal_cc);
// OM6221 发送数据包
void OM6221_SendPack(unsigned char cmd, unsigned char* buf, unsigned char len);
/* 写自动ACK数据到TX_FIFO，这个命令需要在进入接收之前先写好，接收到
** 要回ACK的数据之后就会自动把数据回回去发送端。*/
void OM6221_Write_Ack_Payload(unsigned char PipeNum, unsigned char *pBuf, unsigned char bytes);
/* 芯片进入低功耗模式 */
void OM6221_Enter_sleep(void);
/* 芯片退出低功耗模式 */
void OM6221_Leave_sleep(void);
// 打印OM6220所有寄存器函数，，调试的时候可以使用，产品上不需要移植这个
void OM6221_Dump_RF_Register(void);

#endif
