//-----------------------------------------------------------------
// Description:
//   MCU peripheral initialisation
// Author:    OpenSourceSDRLab
// Start date: 2014-01-24
// End date:   2014-01-24
// Modified:   2014-02-2
// Version:    V1.0
// History:
//  - V1.0: STM32F103VCT6 peripheral initialisation
// Tools: STM32 core board, 1602 LCD, ST-Link/V2
// Notes: 
//				
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Includes
//-----------------------------------------------------------------
#include <stm32f10x.h>
#include "Delay.h"
#include "CharLCD.h"
#include "PeripheralInit.h"
#include "key.h"
#include "TIM_TimeBase.h"
#include "led.h"

//-----------------------------------------------------------------
// Initialisation section
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// void PeripheralInit(void)
//-----------------------------------------------------------------
// 
// Function: initialise the system peripherals
// Parameters: none 
// Returns: none
// Remarks: none
//    
//-----------------------------------------------------------------
void PeripheralInit(void)
{
	LCM_Init();																// initialise the 1602 LCD 
	Key_Init();
  GPIO_LED_Configuration();
	TIM1_Init();
	TIM2_GPIO_Init();
	TIM2_Init();
}




//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------
