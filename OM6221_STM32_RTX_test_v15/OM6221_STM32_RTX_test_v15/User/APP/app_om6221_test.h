//------------------------------------------------------------------------------------
// app_ble.h
//------------------------------------------------------------------------------------
// Copyright 2019, HunterSun Electronics Co., Ltd.
// crazy_code@yeah.net
// 2019-07-18
//
// Program Description:
//
//
//
#ifndef __USER_OM6221_TEST_H__
#define __USER_OM6221_TEST_H__

#define RF_TEST_TX				1
#define RF_TEST_RX				2
#define RF_TEST_SELECT		RF_TEST_TX

/* 公共频点 */
#define RF_COM_CH					35

#define RF_HOP_CH_NUM			5

/* 发送端跳频时间间隔 */
#define TX_HOP_INTERVAL		10

/* 1字节，8位 */
typedef struct
{
	unsigned char gpio_0 :1; // gpio 0写0输出低，写1输出高电平，读0输入低电平，读1输入高电平
	unsigned char gpio_1 :1; // gpio 1写0输出低，写1输出高电平，读0输入低电平，读1输入高电平
	unsigned char gpio_2 :1; // gpio 2写0输出低，写1输出高电平，读0输入低电平，读1输入高电平
	unsigned char irq :1; // irq 写0输出低，写1输出高电平，读0输入低电平，读1输入高电平
	unsigned char miso :1; // miso 写0输出低，写1输出高电平，读0输入低电平，读1输入高电平
	unsigned char revs :3; // 保留位
}om6221_gpio_rw_t;

/* 4字节，32位 */
typedef struct
{
	unsigned int gpio2_0_pu_en :3; // gpio 2到0 150k上拉使能
	unsigned int irq_pu_en :1; // irq 150k上拉使能
	unsigned int miso_pu_en :1; // miso 150k上拉使能
	unsigned int mosi_pu_en :1; // mosi 150k上拉使能

	unsigned int gpio2_0_wk_en :3; // gpio 2到0 唤醒使能
	unsigned int irq_wk_en :1; // irq 150k唤醒使能
	unsigned int miso_wk_en :1; // miso 150k唤醒使能

	unsigned int gpio2_0_pd_en :3; // gpio 2到0 150k下拉使能
	unsigned int irq_pd_en :1; // irq 150k下拉使能
	unsigned int miso_pd_en :1; // miso 150k下拉使能

	unsigned int irq_sel :1; // irq_sel=0,irq脚做为扩展IO，ir_sel=1，irq脚做为RF的中断信号映射脚

	unsigned int gpio2_0_oe :3; // gpio 2到0 输出使能
	unsigned int irq_oe :1; // 当irq做为扩展IO时，irq 输出使能
	unsigned int miso_oe :1; // 当miso做为扩展IO时，miso 输出使能

	unsigned int gpio_drv :1; // gpio 输出驱动能力
	unsigned int irq_drv :1; // irq 输出驱动能力
	unsigned int miso_drv :1; // miso 输出驱动能力
	unsigned int mosi_drv :1; // miso 输出驱动能力

	unsigned int revs :6; // 保留
}om6221_gpio_ctl_t;

#if (RF_TEST_SELECT == RF_TEST_TX)
// 发送数据函数
void om6221_tx_test(void);
#elif (RF_TEST_SELECT == RF_TEST_RX)
// 接收数据函数
void om6221_rx_test(void);
#endif

#endif
