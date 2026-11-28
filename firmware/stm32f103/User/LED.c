//-----------------------------------------------------------------
// Description:
//     LED driver
// Author:    OpenSourceSDRLab
// Start date: 2014-01-28
// End date:   2014-01-28
// Modified:   2014-02-16
// Version:    V1.0.1
// History:
//  - V1.0: (2014-02-07) LED I/O configuration
// - V1.0.1: (2014-02-16) header no longer includes other headers
// Tools: STM32 core board, ST-Link/V2
// Notes: 
//    
//-----------------------------------------------------------------
//-----------------------------------------------------------------
// Includes
//-----------------------------------------------------------------
#include <stm32f10x.h>
#include "LED.h"

//-----------------------------------------------------------------
// Initialisation section
//-----------------------------------------------------------------
//-----------------------------------------------------------------
// void GPIO_LED_Configuration(void)
//-----------------------------------------------------------------
// 
// Function: configure the LED GPIOs
// Parameters: none 
// Returns: none
// Global variables: none
// Calls: RCC_APB2PeriphClockCmd();GPIO_Init();
// Remarks: none
//
//-----------------------------------------------------------------
void GPIO_LED_Configuration(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	// enable the I/O port clocks
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);  
	
	// LEDs on PE4, PE5, PE6, PE7
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 |GPIO_Pin_5 |GPIO_Pin_6 |GPIO_Pin_7;	
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	// push-pull output
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOE, &GPIO_InitStructure);
 
}

//-----------------------------------------------------------------
// void TIM4_GPIO_Init(void)
//-----------------------------------------------------------------
// Function: initialise the I/O for TIM4 channel 3 PWM output
// Parameters: none
// Returns: none
// Remarks: TIM4 channel 3 maps to pin PB.8
//-----------------------------------------------------------------

void TIM2_GPIO_Init(void)
{
	  GPIO_InitTypeDef GPIO_InitStructure;
	  // enable the GPIOA/AFIO and alternate function clocks
	  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);  	
  
	 	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 |GPIO_Pin_2 |GPIO_Pin_3;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_Init(GPIOA, &GPIO_InitStructure);
		
}
//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------





