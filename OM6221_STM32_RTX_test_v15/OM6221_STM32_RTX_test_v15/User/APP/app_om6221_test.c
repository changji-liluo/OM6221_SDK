//------------------------------------------------------------------------------------
// app_OM6221_test.c
//------------------------------------------------------------------------------------
// Copyright 2019, HunterSun Electronics Co., Ltd.
// crazy_code@yeah.net
// 2019-07-17
//
// Program Description:
#include "bsp_spi.h"
#include "bsp_om6221.h"
#include "bsp_delay.h"
#include "bsp_hardware.h"
#include "app_om6221_test.h"

#if (RF_TEST_SELECT == RF_TEST_TX)	
unsigned char pwr_chang_cnt = 0;
#endif

volatile unsigned char gpio_rw = 0; // gpio读写值
volatile om6221_gpio_rw_t *p_om6221_gpio_rw = (om6221_gpio_rw_t *)&gpio_rw; // gpio读写值指针

#if (RF_TEST_SELECT == RF_TEST_TX)
static unsigned long tx_done_cnt = 0;
static unsigned long tx_timeout_cnt = 0;
#elif (RF_TEST_SELECT == RF_TEST_RX)
static unsigned long rx_done_cnt = 0;
static unsigned long rx_bad_cnt = 0;
#endif

unsigned char low_dr[7] = {
	0x00, /* 0: 1M通信速率 */
	0x20, /* 1: 500K通信速率 */
	0x40, /* 2: 250K通信速率 */
	0x60, /* 3: 125K通信速率 */ 
	0x80, /* 4: 62.5K通信速率 */
	0xa0, /* 5: 31.25K通信速率 */
	0xc0, /* 6: 15.625K通信速率 */
};
/* 注意：因为15.625K速率的时候，发9个字节数据需要的时间超过10ms，也就是1秒钟内都没有100个数据包
对控制的灵敏度来说其实不是很好了，加上丢包的话，能收到的数据包更少，所以不建议使用最低速率，
建议使用62.5K以上的速率。本例程支持从62.5K速率到1M速率的通信。里面的延时，跳频间隔都通用。*/
unsigned char dr_idx = 0; // 通信速率索引值

/*******************************************************************************
* 函数名   : rf_switch_ch_pwr
* 功能描述 : 用于根据频点来做相关的设置
* 传入参数 ：无
* 返回值   : 无
*******************************************************************************/
void rf_switch_ch_pwr(void)
{
#if (RF_TEST_SELECT == RF_TEST_TX)	
	SPI_Operation(OM6221_FLUSH_TX); // 清TX FIFO
	SPI_write_byte(OM6221_BANK0_STATUS, 0x70); // 清状态寄存器
	
	if(pwr_chang_cnt ++ % 2)
		SPI_write_byte(OM6221_BANK0_RF_SETUP, 0x47); // 切换最大功率
	else
		SPI_write_byte(OM6221_BANK0_RF_SETUP, 0x07); // 切换中间功率
#else
	SPI_Operation(OM6221_FLUSH_RX); // 清RX FIFO
	SPI_write_byte(OM6221_BANK0_STATUS, 0x70); // 清状态寄存器
#endif
	
	if(ch_cnt ++ >= RF_HOP_CH_NUM) // 如果超过所设置的频点个数，则频点切换索引值归零
		ch_cnt = 0;
	
	SPI_write_byte(OM6221_BANK0_RF_CH, rf_comm_ch[ch_cnt]); // 切换频点
	log_debug("[RF] switch channel index=%u, ch=%u\r\n", ch_cnt, rf_comm_ch[ch_cnt]);
}

#if (RF_TEST_SELECT == RF_TEST_TX)
/* OM6221 IO口输入输出配置 
没有用到做按键检测，按键唤醒的扩展IO要配置成上拉或者是下拉 */
void OM6221_GPIO_INOUT_SET(void)
{
	om6221_gpio_ctl_t om6221_gpio_ctl;
	
	om6221_gpio_ctl.gpio2_0_pu_en = 0x07; // gpio0~2配置上拉
	om6221_gpio_ctl.irq_pu_en = 1; // irq脚配置上拉
	om6221_gpio_ctl.miso_pu_en = 1; // miso脚配置上拉
	
	om6221_gpio_ctl.mosi_pu_en = 1; // mosi/sda脚配置上拉

	om6221_gpio_ctl.gpio2_0_wk_en = 0x00; // gpio0~2做输入使能唤醒
	om6221_gpio_ctl.irq_wk_en = 0; // irq做输入使能唤醒
	om6221_gpio_ctl.miso_wk_en = 1; // miso做输入使能唤醒

	om6221_gpio_ctl.gpio2_0_pd_en = 0x00; // gpio0~2不配置下拉
	om6221_gpio_ctl.irq_pd_en = 0; // irq不配置下拉
	om6221_gpio_ctl.miso_pd_en = 0; // miso不配置下拉

	om6221_gpio_ctl.irq_sel = 0; // irq_sel=0, irq脚做为扩展IO

	om6221_gpio_ctl.gpio2_0_oe = 0x00; // gpio0~2不使能输出
	om6221_gpio_ctl.irq_oe = 0; // irq不使能输出
	om6221_gpio_ctl.miso_oe = 0; // miso不使能输出
	
//	om6221_gpio_ctl.gpio_drv = 1;
//	om6221_gpio_ctl.irq_drv = 1;
//	om6221_gpio_ctl.miso_drv = 1;

//	om6221_gpio_ctl.mosi_drv = 1;

	SPI_wr_buffer(OM6221_BANK0_EXT_IO_CTL, (unsigned char *)&om6221_gpio_ctl, 4); // 配置扩展IO工作模式

//	gpio_rw = SPI_read_byte(OM6221_BANK0_EXT_IO_INOUT); // 读取扩展IO的值
}

void om6221_tx_test(void)
{
	unsigned char sta;
	unsigned char time_out_cnt;
	unsigned char paire_flag = 0;
	unsigned char led_cnt = 0;
	
	Key_port_init(); // 按键检测端口初始化

	OM6221_Init(); // 初始化 om6221
	log_debug("[TX] tx test start\r\n");
	
	SPI_write_byte(OM6221_BANK0_CONFIG, 0x8a); // 发送模式

	OM6221_GPIO_INOUT_SET(); // OM6221扩展IO配置，放在RF初始化配置之后，不要放错位置了
	
//	OM6221_Dump_RF_Register(); // 打印所有的寄存器内容
	
	tx_chip_sn[0] = 0x11; // 比如说mcu的id是芯片烧录的时候烧进去的，那么在这里读取出来
	tx_chip_sn[1] = 0x11;
	tx_chip_sn[2] = 0x11;
	
	p_rf_packet_tx->packet_type = 0x00; // 刚上电的时候数据包类型为0
	p_rf_packet_tx->tx_sn[0] = tx_chip_sn[0]; // 把mcu的id放到发送数据包里
	p_rf_packet_tx->tx_sn[1] = tx_chip_sn[1];
	p_rf_packet_tx->tx_sn[2] = tx_chip_sn[2];

	while(0 == paire_flag) // 上电对码
	{
		if(stop_1ms_cnt > 250) { // 对码的时候LED闪灯，正常控制的时候有按键按下LED灯才亮起。
			stop_1ms_cnt = 0;

			switch(led_cnt ++ % 2) {
				case 0:	LED_LOW();		break;
				case 1:	LED_HIGH();		break;
			}
		}
		
		if(tim2_1ms_cnt >= TX_HOP_INTERVAL) { // 发送数据间隔到的时候就进来准备发数据
			tim2_1ms_cnt = 0; // 定时器计数器值要清零，这样发送间隔才是标准的间隔
			
			OM6221_CE_Low(); // CE拉低
			SPI_Operation(OM6221_FLUSH_TX); // 清TX FIFO
			SPI_Operation(OM6221_FLUSH_RX); // 清RX FIFO
			SPI_write_byte(OM6221_BANK0_STATUS, 0x70); // 清状态寄存器
			
			OM6221_SendPack(OM6221_W_TX_PAYLOAD, Tx_Payload, sizeof(rf_packet_struct)); // 把要发送的数据写到tx fifo
			OM6221_CE_Pulse(); // CE脉冲激活发送，
			
			time_out_cnt = 0; // 计数器，用于避免while(1)不出来
			while(1) { // 等待接收到ack，或者是出现最大重传
				delay_ms(1); // 延时1ms，不用频繁读取状态寄存器，当然频繁读取也没有问题还省了这一句代码
				time_out_cnt ++;
				
				sta = SPI_read_byte(OM6221_BANK0_STATUS); // 读状态寄存器

				if(time_out_cnt >= TX_HOP_INTERVAL) {
					tx_timeout_cnt ++;
					log_debug("[TX] pair packet timeout, cnt=%lu, status=0x%02X\r\n", tx_timeout_cnt, sta);
					break;
				} else if(OM6221_STATUS_RX_DR & sta) { // 收到数据
					SPI_read_buffer(OM6221_R_RX_PAYLOAD, Rx_Payload, sizeof(rf_packet_struct)); // 读取RX FIFO的内容
					log_debug("[TX] pair ack rx, status=0x%02X, rx_sn=%02X%02X%02X\r\n",
					          sta,
					          p_rf_packet_rx->rx_sn[0],
					          p_rf_packet_rx->rx_sn[1],
					          p_rf_packet_rx->rx_sn[2]);
					
					// 如果收到的ACK跟之前的接收端的mcu的id对上，则对码成功，否则需要等待对码超时，超时未完成对码需要重新跑对码流程
					if ((rx_chip_sn[0] == p_rf_packet_rx->rx_sn[0]) &&
							(rx_chip_sn[1] == p_rf_packet_rx->rx_sn[1]) &&
							(rx_chip_sn[2] == p_rf_packet_rx->rx_sn[2])) { 
						SPI_write_byte(OM6221_BANK0_EN_AA, 0x00 | low_dr[dr_idx]); // 不使能自动应答
					#if (RF_SPI_NWIRE == SPI_4_WIRE) 
						SPI_write_byte(OM6221_BANK0_DYNPD, 0x08); // 4线SPI模式，固定数据包长度
					#else
						SPI_write_byte(OM6221_BANK0_DYNPD, 0x00); // 3线SPI模式，固定数据包长度
					#endif
						SPI_write_byte(OM6221_BANK0_FEATURE, 0x10); // 不使能ack，

						paire_flag = 1; // 对码成功，出去，往下去发控制数据
						log_debug("[TX] pair success, private addr set\r\n");
								
						break ;
					}

					p_rf_packet_tx->rx_sn[0] = p_rf_packet_rx->rx_sn[0]; // 把接收端的ID放到要发送的数据包里面去发送
					p_rf_packet_tx->rx_sn[1] = p_rf_packet_rx->rx_sn[1];
					p_rf_packet_tx->rx_sn[2] = p_rf_packet_rx->rx_sn[2];

					rx_chip_sn[0] = p_rf_packet_rx->rx_sn[0]; // 把接收端的ID保存下来
					rx_chip_sn[1] = p_rf_packet_rx->rx_sn[1];
					rx_chip_sn[2] = p_rf_packet_rx->rx_sn[2];

					OM6221_Change_Addr(rf_private_addr, 5); // 设置私有地址
					SPI_write_byte(OM6221_BANK0_RF_CH, rf_comm_ch[0]); // 私有频点
					log_debug("[TX] pair info saved, switch to private channel=%u\r\n", rf_comm_ch[0]);
					
					break ;
				}else if(OM6221_STATUS_MAX_RT & sta) { // 如果是最大重传，则直接退出while(1)
					log_debug("[TX] pair max retry, status=0x%02X\r\n", sta);
					break ;
				}
			}
		}
	}
	
	LED_LOW(); // LED灭灯
	
	p_rf_packet_tx->packet_type = 0x02; // 正常控制的数据包类型为2。
	
	OM6221_Enter_sleep(); // 低功耗模式配置，等待按键唤醒然后发数据
	
	while(1) { // 正常遥控阶段
		if (tim2_1ms_cnt >= TX_HOP_INTERVAL) {
			p_rf_packet_tx->user_data = 0; // 按键值清零，然后再检测看是否有按键按下
			if(0 == KEY_F_READ())
				p_rf_packet_tx->user_data |= 0x01;
			if(0 == KEY_B_READ())
				p_rf_packet_tx->user_data |= 0x02;
			if(0 == KEY_L_READ())
				p_rf_packet_tx->user_data |= 0x04;
			if(0 == KEY_R_READ())
				p_rf_packet_tx->user_data |= 0x08;
		
			gpio_rw = SPI_read_byte(OM6221_BANK0_EXT_IO_INOUT); // 读取扩展IO的值
			// 这里需要注意的是，如果没有配置扩展IO中的irq脚检测按键，就不要判断他，否则会一直读到按键然后一直发数据不进入睡眠，其他扩展IO也一样
//			if(p_om6221_gpio_rw->irq == 0) 
//				p_rf_packet_tx->user_data |= 0x10;
			if(p_om6221_gpio_rw->miso == 0)
				p_rf_packet_tx->user_data |= 0x20;
//			printf("%02x\n", p_rf_packet_tx->user_data);
			
			if(p_rf_packet_tx->user_data != 0) { // 如果有按键按下，则计数值清零
				stop_1ms_cnt = 0; // 这个值小于200就会去发送数据
				LED_HIGH(); // LED灯亮
			} else { // 按键松开，则开始计时，计时期间发的是停止码，即使完成就不发了，进入睡眠了。
				LED_LOW(); // LED灯灭
				if(stop_1ms_cnt > 200) // 如果计数器值大于200，则停止码发送结束
				{
					stop_1ms_cnt = 200;

					OM6221_Enter_sleep(); // 发完停止码，进入睡眠
				}
			}
			
			if(stop_1ms_cnt < 200) { // stop_1ms_cnt计数值用来发送停止码		
				tim2_1ms_cnt = 0; // 定时计数器值清零

				rf_switch_ch_pwr(); // 切换频点，功率，等相关操作

				OM6221_SendPack(OM6221_W_TX_PAYLOAD_NOACK, Tx_Payload, sizeof(rf_packet_struct)); // 使用不需要回ack的命令来发送
				
				OM6221_CE_Pulse(); // CE拉高拉低一下，激活发送
				
				time_out_cnt = 0; // 计数器，用于避免while(1)不出来
				while(1) {
					delay_ms(1);
					time_out_cnt ++;
					sta = SPI_read_byte(OM6221_BANK0_STATUS); // 读状态寄存器

					if (OM6221_STATUS_TX_DS & sta) { // 发送完成
						tx_done_cnt ++;
						log_debug("[TX] packet done, cnt=%lu, ch=%u, user=0x%02X, status=0x%02X\r\n",
						          tx_done_cnt,
						          rf_comm_ch[ch_cnt],
						          p_rf_packet_tx->user_data,
						          sta);
						break;
					} else if (time_out_cnt >= TX_HOP_INTERVAL - 1) {
						tx_timeout_cnt ++;
						log_debug("[TX] packet timeout, cnt=%lu, ch=%u, user=0x%02X, status=0x%02X\r\n",
						          tx_timeout_cnt,
						          rf_comm_ch[ch_cnt],
						          p_rf_packet_tx->user_data,
						          sta);
						break;
					}
				}
			}
		}
	}
}

#elif (RF_TEST_SELECT == RF_TEST_RX)
/* OM6221 IO口输出控制配置 */
void OM6221_GPIO_INOUT_SET(void)
{
	om6221_gpio_ctl_t om6221_gpio_ctl;
	
	om6221_gpio_ctl.gpio2_0_pu_en = 0x07; // gpio0~2配置上拉
	om6221_gpio_ctl.irq_pu_en = 1; // irq脚配置上拉
	om6221_gpio_ctl.miso_pu_en = 1; // miso脚配置上拉
	om6221_gpio_ctl.mosi_pu_en = 1; // mosi/sda脚配置上拉

	om6221_gpio_ctl.gpio2_0_wk_en = 0x00; // gpio0~2做输出不使能唤醒
	om6221_gpio_ctl.irq_wk_en = 0; // irq做输出不使能唤醒
	om6221_gpio_ctl.miso_wk_en = 0; // miso做输出不使能唤醒

	om6221_gpio_ctl.gpio2_0_pd_en = 0x00; // gpio0~2不配置下拉
	om6221_gpio_ctl.irq_pd_en = 0; // irq不配置下拉
	om6221_gpio_ctl.miso_pd_en = 0; // miso不配置下拉

	om6221_gpio_ctl.irq_sel = 0; // irq_sel=0,irq脚做为扩展IO

	om6221_gpio_ctl.gpio2_0_oe = 0x07; // gpio0~2使能输出
	om6221_gpio_ctl.irq_oe = 1; // irq使能输出
	om6221_gpio_ctl.miso_oe = 1; // miso使能输出

	om6221_gpio_ctl.gpio_drv = 1; // 设置gpio驱动能力
	om6221_gpio_ctl.irq_drv = 1; // 设置irq驱动能力
	om6221_gpio_ctl.miso_drv = 1; // 设置miso驱动能力
	om6221_gpio_ctl.mosi_drv = 1; // 设置moio驱动能力
	
	SPI_wr_buffer(OM6221_BANK0_EXT_IO_CTL, (unsigned char *)&om6221_gpio_ctl, 4); // 配置扩展IO工作模式
	
	p_om6221_gpio_rw->gpio_0 = 0; // 输出低电平
	p_om6221_gpio_rw->gpio_1 = 0; // 输出低电平
	p_om6221_gpio_rw->gpio_2 = 0;
	p_om6221_gpio_rw->irq = 0;
	SPI_write_byte(OM6221_BANK0_EXT_IO_INOUT, gpio_rw); // 让扩展IO输出对应的电平
}

void om6221_rx_test(void)
{
	unsigned char sta;
	unsigned char lost_packet_cnt = 0;
	unsigned char lost_packet_timers_cnt = 0;
	unsigned char paire_flag = 0;
	unsigned char ctrl_data = 0;
	
	Motor_port_init(); // 马达输出口初始化

	OM6221_Init(); // 初始化 om6221
	log_debug("[RX] rx test start\r\n");
//	SPI_write_byte(OM6221_BANK0_CONFIG, 0x8b); // 初始化里设置的就是接收模式，所以这里可以省掉
	
	OM6221_GPIO_INOUT_SET(); // OM6221扩展IO配置，放在RF初始化配置之后，不要放错位置了
	
//	OM6221_Dump_RF_Register(); // 打印所有的寄存器内容
	
	rx_chip_sn[0] = 0x22; // 比如说mcu的id是芯片烧录的时候烧进去的，那么在这里读取出来
	rx_chip_sn[1] = 0x22;
	rx_chip_sn[2] = 0x22;
	
	p_rf_packet_tx->packet_type = 0x00; // 刚上电的时候数据包类型为0
	p_rf_packet_tx->rx_sn[0] = rx_chip_sn[0]; // 把mcu的id放到ack数据包里
	p_rf_packet_tx->rx_sn[1] = rx_chip_sn[1];
	p_rf_packet_tx->rx_sn[2] = rx_chip_sn[2];
	
	OM6221_CE_Low(); // CE拉低
	SPI_Operation(OM6221_FLUSH_TX); // 清TX FIFO
	SPI_Operation(OM6221_FLUSH_RX); // 清RX FIFO
	SPI_write_byte(OM6221_BANK0_STATUS, 0x70); // 清状态寄存器

	OM6221_Write_Ack_Payload(0x00, Tx_Payload, sizeof(rf_packet_struct)); // 把要回的ack内容写入TX FIFO，收到TX端的数据的时候就会自动回回去。
	
	OM6221_CE_High(); // CE拉高才能接收到数据

	while(0 == paire_flag) { // 对码阶段
		sta = SPI_read_byte(OM6221_BANK0_STATUS); // 读状态寄存器

		if(OM6221_STATUS_RX_DR & sta) { // 如果读到有接收到数据
			// 以下这个代码里面根据具体的通信速录直接写死就行，我这里主要是测试不同速率使用的
			/* 1M, 500K, 250K, 125K速率的时候，数据包内容是9字节长度的时候，这里延时1.5ms时间足够回ACK到发送端了。
			低于125K速率的时候，这个时间会更大，这里我们以计数180us为基础，1左移乘以通信速率索引值位，也能得到合适的时间 */
			delay_us(190 * (1 << dr_idx)); // 最好是延时500us让ack数据回到发送端，这个延时时间跟通信速率也有关系，通信速率越低延时要越长
			
			OM6221_CE_Low(); // 先拉低CE，再去(读数据包长度)读RX FIFO的内容
			
			SPI_read_buffer(OM6221_R_RX_PAYLOAD, Rx_Payload, sizeof(rf_packet_struct)); // 读取RF FIFO的数据
			log_debug("[RX] pair packet rx, status=0x%02X, tx_sn=%02X%02X%02X\r\n",
			          sta,
			          p_rf_packet_rx->tx_sn[0],
			          p_rf_packet_rx->tx_sn[1],
			          p_rf_packet_rx->tx_sn[2]);

			// 如果收到的数据跟之前的发送端的mcu的id对上，则对码成功，否则需要等待对码超时，超时未完成对码需要重新跑对码流程
			if ((tx_chip_sn[0] == p_rf_packet_rx->tx_sn[0]) &&
					(tx_chip_sn[1] == p_rf_packet_rx->tx_sn[1]) &&
					(tx_chip_sn[2] == p_rf_packet_rx->tx_sn[2])) {
				paire_flag = 1; // 对码成功，出去，往下去收控制数据
				log_debug("[RX] pair success\r\n");
							
				break ; // 这里啥也不配置直接出去，因为对完码不会马上有按键按下，利用250ms没有收到数据软件复位进入接收可以省点代码
			}

			p_rf_packet_tx->tx_sn[0] = p_rf_packet_rx->tx_sn[0]; // 把tx 端的id放到ack里面去回给发送端
			p_rf_packet_tx->tx_sn[1] = p_rf_packet_rx->tx_sn[1];
			p_rf_packet_tx->tx_sn[2] = p_rf_packet_rx->tx_sn[2];

			tx_chip_sn[0] = p_rf_packet_rx->tx_sn[0]; // 把tx端的id保存下来
			tx_chip_sn[1] = p_rf_packet_rx->tx_sn[1];
			tx_chip_sn[2] = p_rf_packet_rx->tx_sn[2];

			OM6221_Change_Addr(rf_private_addr, 5); // 设置私有地址
			SPI_write_byte(OM6221_BANK0_RF_CH, rf_comm_ch[0]); // 私有频点
			
			SPI_Operation(OM6221_FLUSH_TX); // 清TX FIFO
			SPI_Operation(OM6221_FLUSH_RX); // 清RX FIFO
			SPI_write_byte(OM6221_BANK0_STATUS, 0x70); // 清状态寄存器
			
			OM6221_Write_Ack_Payload(0x00, Tx_Payload, sizeof(rf_packet_struct)); // 把要回的ack内容写入TX FIFO，收到TX端的数据的时候就会自动回回去。
	
			OM6221_CE_High(); // CE拉高才能接收到数据
			log_debug("[RX] pair ack prepared, switch to private channel=%u\r\n", rf_comm_ch[0]);
		}
	}

	tim2_1ms_cnt = 0; // 清零跳频计时器
	
	while(1) {
LOOP:
		sta = SPI_read_byte(OM6221_BANK0_STATUS); // 读取状态寄存器
		
		if(OM6221_STATUS_RX_DR & sta) { // 如果读到有接收到数据
			OM6221_CE_Low(); // 先拉低CE，再去(读数据包长度)读RX FIFO的内容
			
			SPI_read_buffer(OM6221_R_RX_PAYLOAD, Rx_Payload, sizeof(rf_packet_struct)); // 读取rx fifo的数据

			if(( tx_chip_sn[0] == p_rf_packet_rx->tx_sn[0]) &&
					(tx_chip_sn[1] == p_rf_packet_rx->tx_sn[1]) &&
					(tx_chip_sn[2] == p_rf_packet_rx->tx_sn[2]) &&
					(rx_chip_sn[0] == p_rf_packet_rx->rx_sn[0]) &&
					(rx_chip_sn[1] == p_rf_packet_rx->rx_sn[1]) &&
					(rx_chip_sn[2] == p_rf_packet_rx->rx_sn[2]) &&
					(2 == p_rf_packet_rx->packet_type)) {
				ctrl_data = p_rf_packet_rx->user_data; // 取控制数据
				rx_done_cnt ++;
				log_debug("[RX] packet done, cnt=%lu, ch=%u, user=0x%02X, status=0x%02X\r\n",
				          rx_done_cnt,
				          rf_comm_ch[ch_cnt],
				          ctrl_data,
				          sta);
						
				if(p_rf_packet_rx->user_data)
					LED_HIGH(); // LED灯亮
				else
					LED_LOW(); // LED灯灭
			} else {
				rx_bad_cnt ++;
				log_debug("[RX] invalid packet, cnt=%lu, type=0x%02X, status=0x%02X\r\n",
				          rx_bad_cnt,
				          p_rf_packet_rx->packet_type,
				          sta);
			}
			
			/*******写IO扩展输出的动作一定要在进入下一次接收状态之前*********/
			if(ctrl_data & 0x10) {
				p_om6221_gpio_rw->irq = 1;
			} 
			if(ctrl_data & 0x20) {
				p_om6221_gpio_rw->miso = 1;
			} else {
				p_om6221_gpio_rw->irq = 0;
				p_om6221_gpio_rw->miso = 0;
			}
			SPI_write_byte(OM6221_BANK0_EXT_IO_INOUT, gpio_rw); // 让扩展IO输出对应的电平
			/****************************************************************/
			
			SPI_Operation(0x8B); // 复位状态机			

			rf_switch_ch_pwr(); // 收到一包数据之后手动切换到下一个频点
			
			OM6221_CE_High(); // 拉高CE等待接收
			
			SysTick->VAL = 0; // 清零定时器当前值，这样时序上才对得更好
			reset_1ms_cnt = 0; // 清零复位RF计时器
			tim2_1ms_cnt = 0; // 清零跳频计时器
			lost_packet_cnt = 0; // 如果收到数据，则丢包个数计数器清零。
			
			if(ctrl_data & 0x01) {
				MOTOR1_N_LOW(); // 要先拉低对应的脚
				MOTOR1_P_HIGH(); // 再拉高对应的脚，避免同时驱动马达
			} else if(ctrl_data & 0x02) {
				MOTOR1_P_LOW();
				MOTOR1_N_HIGH();
			} else {
				MOTOR1_P_LOW();
				MOTOR1_N_LOW();
			}

			if(ctrl_data & 0x04) {
				MOTOR2_N_LOW(); // 要先拉低对应的脚
				MOTOR2_P_HIGH(); // 再拉高对应的脚，避免同时驱动马达
			} else if(ctrl_data & 0x08) {
				MOTOR2_P_LOW();
				MOTOR2_N_HIGH();
			} else {
				MOTOR2_P_LOW();
				MOTOR2_N_LOW();
			}

			ctrl_data = 0; // 清掉接收的数据内容
		}
		else
			delay_ms(1); // 这个延时的作用是不用频繁的去读取状态寄存器，但是最好是1ms读取一次状态寄存器，避免RF接收到的数据长度有问题。
		
		if(tim2_1ms_cnt >= TX_HOP_INTERVAL) // 如果跳频时间到
		{
			tim2_1ms_cnt = 0; // 清零跳频计数器
			lost_packet_cnt ++; // 丢包计数器计数 
			if(lost_packet_cnt < RF_HOP_CH_NUM) { // 如果丢包计数器的值小于跳频频点的个数，先正常跳频
				rf_switch_ch_pwr(); // 切换频点，功率，等相关操作
				OM6221_CE_High(); // 拉高CE等待接收
			} else { // 丢包超过一轮
				lost_packet_cnt = RF_HOP_CH_NUM; // 避免进到上面那个正常跳频分支
				lost_packet_timers_cnt ++;
				if (lost_packet_timers_cnt >= RF_HOP_CH_NUM) { // 启动慢跳频
					lost_packet_timers_cnt = 0;

					rf_switch_ch_pwr(); // 切换频点，功率，等相关操作
					OM6221_CE_High(); // 拉高CE等待接收
				}
			}
		}

		if(reset_1ms_cnt > 250) { // 如果250ms都没有收到1包数据，则复位RF重新初始化
			// 如果250ms收不到控制码或者停止码，则马达停止转动
			MOTOR1_P_LOW();
			MOTOR1_N_LOW();
			MOTOR2_P_LOW();
			MOTOR2_N_LOW();
			LED_LOW(); // LED灯灭

			log_debug("[RX] no packet for 250ms, reinit RF\r\n");
			OM6221_Init(); // 重新初始化RF
			// SPI_write_byte(OM6221_BANK0_CONFIG, 0x8b); // 接收模式，因为OM6221_Init里面初始化默认是接收模式，所以这里可以省掉。
	
			OM6221_GPIO_INOUT_SET(); // OM6221扩展IO配置，放在RF初始化配置之后，不要放错位置了

			// 按照前面对完码的配置重新配置
			SPI_write_byte(OM6221_BANK0_EN_AA, 0x00 | low_dr[dr_idx]); // 不使能自动应答
			OM6221_Change_Addr(rf_private_addr, 5); // 设置公共地址
			SPI_write_byte(OM6221_BANK0_RF_CH, rf_comm_ch[0]); // 私有频点
			#if (RF_SPI_NWIRE == SPI_4_WIRE) 
				SPI_write_byte(OM6221_BANK0_DYNPD, 0x08); // 4线SPI模式，固定数据包长度
			#else
				SPI_write_byte(OM6221_BANK0_DYNPD, 0x00); // 3线SPI模式，固定数据包长度
			#endif
			SPI_write_byte(OM6221_BANK0_FEATURE, 0x10); // 不使能ack，不使能动态数据长度
			
			OM6221_CE_High(); // 拉高CE等待接收
			
			reset_1ms_cnt = 0; // 定时计数器清零
		}
	}
}
#endif
