//-----------------------------------------------------------------
// Description:
//   Push-button driver
// Author:    OpenSourceSDRLab
// Start date: 2014-02-1
// End date:   2014-02-2
// Modified:   2014-02-2
// Version:    V1.0
// History:
//  - V1.0: key scan, returns the key value
// Tools: STM32 core board, 1602 LCD, ST-Link/V2
// Notes: 
//				
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Includes
//-----------------------------------------------------------------
#include "key.h"
#include "delay.h"

//-----------------------------------------------------------------
// void Key_Init(void)
//-----------------------------------------------------------------
//
// Function: initialise the key port
// Parameters: none
// Returns: none
// Global variables: none
// Calls: none    
// Remarks: none
//-----------------------------------------------------------------
void Key_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE,ENABLE);		// enable the GPIOE clock

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|
																GPIO_Pin_2|GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;						// input with pull-up
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;				// 50 MHz
	GPIO_Init(GPIOE,&GPIO_InitStructure);
}

//-----------------------------------------------------------------
// u8 Key_Scan(void)
//-----------------------------------------------------------------
//
// Function: scan the keys
// Parameters: none
// Returns: rst: key value
// Global variables: none
// Calls: none    
// Remarks: none
//-----------------------------------------------------------------
u8 Key_Scan(void)
{
	u8 rst = 0;
	
	// key priority: KEY1>KEY2>KEY3>KEY4
	if((KEY1==0) || (KEY2==0) || (KEY3==0) || (KEY4==0))
	{
		Delay_1ms(10);			// 10 ms debounce delay
		if(KEY1 == 0)				// KEY1 pressed
		{
			rst = 1;
			while(KEY1 == 0); // wait for release
		}
		if(KEY2 == 0)
		{
			rst = 2;
			while(KEY2 == 0);
		}
		if(KEY3 == 0)
		{
			rst = 3;
			while(KEY3 == 0);
		}
		if(KEY4 == 0)
		{
			rst = 4;
			while(KEY4 == 0);
		}
	}
	else
		rst = 0;
	return rst;
}
//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------
