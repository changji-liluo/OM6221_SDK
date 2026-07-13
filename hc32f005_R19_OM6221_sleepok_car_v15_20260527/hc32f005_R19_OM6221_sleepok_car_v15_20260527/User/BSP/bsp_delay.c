#include "bsp_delay.h"

void delay_ms(unsigned short nms)
{	
	volatile unsigned short i;
	
	while(nms --)
	{
		for(i = 1700; i > 0; i --); // 8M
	//	for(i = 4500; i > 0; i --); // 22.12M
	}
}   
	    								   
void delay_us(unsigned int nus)
{		
	volatile unsigned short i;
	
	while(nus --)
	{
		for(i = 1; i > 0; i --); // 8M
	//	for(i = 3; i > 0; i --); // 22.12M
	}
}
