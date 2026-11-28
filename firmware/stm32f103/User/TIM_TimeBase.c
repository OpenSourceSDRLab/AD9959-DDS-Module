//-----------------------------------------------------------------
// Description: 
//     - TIM1 configuration and TIM1 interrupt vector setup
// Author:    OpenSourceSDRLab
// Start date: 2014-01-31
// End date:   2014-01-31
// Modified:
// Version:    V1.0
//   - V1.0: TIM1 timer interrupt
// Tools: STM32 core board, ST-Link/V2
// Notes:
//    - System clock used for debugging: Fsysclk = 72 MHz;
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Includes
//-----------------------------------------------------------------
#include <stm32f10x.h>
#include "TIM_TimeBase.h"
#include "stm32f10x_tim.h"


//-----------------------------------------------------------------
// Initialisation section
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// TIM1_Mode_Init(void)
//-----------------------------------------------------------------
//
// Function: configure TIM1 clock and time base
// Parameters: none
// Returns: none
// Remarks: TIMx time base T = ((Period+1)*(Prescaler+1))/TIMx_clk
//      - Period: auto-reload value. Period = 2, Prescaler = 2 for modulation; Period = 6, Prescaler = 11 for amplitude sweep; change these two values to change the frequency
//			- Prescaler: prescaler value
//			- TIMx_clk: APB2 clock, 72 MHz
//-----------------------------------------------------------------

void TIM1_Mode_Init(void)
{
	
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	// enable the TIM1 clock    
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
  // auto-reload period loaded at the next update event
	TIM_TimeBaseStructure.TIM_Period = 6-1;	  //
	// TIMx clock prescaler value
	TIM_TimeBaseStructure.TIM_Prescaler =6000-1; 			 
	// clock division: Tdts = Tck_int, no division
	TIM_TimeBaseStructure.TIM_ClockDivision = 0; 			 			
	// TIMx up-counting mode
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; 
	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure); 									
	// enable the TIMx update interrupt
	TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);													
	// enable TIMx
	TIM_Cmd(TIM1, ENABLE);  																						
	
}

//-----------------------------------------------------------------
// static void NVIC_Configuration1(void)
//-----------------------------------------------------------------
//
// Function: configure the TIM1 nested vectored interrupt
// Parameters: none
// Returns: none
// Remarks: 
//-----------------------------------------------------------------
static void NVIC_Configuration1(void)
{
  NVIC_InitTypeDef NVIC_InitStructure;
  // NVIC priority group 2: 2 bits pre-emption, 2 bits sub-priority
  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);               
  // TIM1 interrupt
  NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;		
	// pre-emption priority 0
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;	
	// sub-priority 0
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;	
	// enable the TIM1 interrupt
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;								
  NVIC_Init(&NVIC_InitStructure);
}


//-----------------------------------------------------------------
// Initialisation section
//-----------------------------------------------------------------



//-----------------------------------------------------------------
// TIM4_Mode_Init(void)
//-----------------------------------------------------------------
// Function: configure TIM4 clock, time base and PWM1 output compare mode
// Parameters: none
// Returns: none
// Remarks: TIMx time base T = ((Period+1)*(Prescaler+1))/TIMx_clk
//      - Period: auto-reload value
//			- Prescaler: prescaler value
//			- TIMx_clk: twice the APB1 clock, 72 MHz
//-----------------------------------------------------------------

void TIM2_Mode_Init(void)
{
	
	
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	
	
	//ErrorStatus HSEStartUpStatus;
  // enable the TIM1 clock  
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
  // auto-reload period loaded at the next update event
	TIM_TimeBaseStructure.TIM_Period = 65535;
	// TIMx clock prescaler value
	TIM_TimeBaseStructure.TIM_Prescaler =2; 
	// clock division: Tdts = Tck_int, no division
	TIM_TimeBaseStructure.TIM_ClockDivision = 0; 		
	// TIMx up-counting mode
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  				
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure); 									
	
	
	// timer mode: PWM mode 1
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_Toggle;
		// output polarity: output compare active high
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_Low; 	
	TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCNPolarity_High;
	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Set;
	TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCIdleState_Reset;
	TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Disable;
	
	// enable compare output
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	// pulse value loaded into the capture/compare register (duty cycle)
	TIM_OCInitStructure.TIM_Pulse = CCR1_Val; 					
	TIM_OC1Init(TIM2, &TIM_OCInitStructure);  
	TIM_OC1PreloadConfig(TIM2,TIM_OCPreload_Disable);
	
	// enable compare output
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = CCR2_Val;
  TIM_OC2Init(TIM2,&TIM_OCInitStructure); 
  TIM_OC2PreloadConfig(TIM2, TIM_OCPreload_Disable);
	
	// enable compare output
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = CCR3_Val;
  TIM_OC3Init(TIM2,&TIM_OCInitStructure); 
  TIM_OC3PreloadConfig(TIM2, TIM_OCPreload_Disable);
	
	// enable compare output
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = CCR4_Val;
  TIM_OC4Init(TIM2,&TIM_OCInitStructure); 
  TIM_OC4PreloadConfig(TIM2, TIM_OCPreload_Disable);
	
	// enable the TIMx preload register on ARR
	//TIM_ARRPreloadConfig(TIM2, ENABLE); 																
	// enable TIMx
	TIM_Cmd(TIM2, ENABLE); 
	TIM_CtrlPWMOutputs(TIM2,ENABLE);
	//TIM_ClearITPendingBit(TIM1,TIM_IT_CC1 |TIM_IT_CC2 |TIM_IT_CC3 |TIM_IT_CC4 |TIM_IT_Update);
  TIM_ITConfig(TIM2,TIM_IT_CC1 |TIM_IT_CC2 |TIM_IT_CC3 |TIM_IT_CC4 ,ENABLE);
	
	
}
//-----------------------------------------------------------------
// static void NVIC_Configuration1(void)
//-----------------------------------------------------------------
//
// Function: configure the TIM1 nested vectored interrupt
// Parameters: none
// Returns: none
// Remarks: 
//-----------------------------------------------------------------
static void NVIC_Configuration2(void)
{
  NVIC_InitTypeDef NVIC_InitStructure;
  // NVIC priority group 2: 2 bits pre-emption, 2 bits sub-priority
  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);               
  // TIM1 interrupt
  NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;		 
	// pre-emption priority 0
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;	
	// sub-priority 0
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;	
	// enable the TIM1 interrupt
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;								
  NVIC_Init(&NVIC_InitStructure);
}




//-----------------------------------------------------------------
// extern void TIM1_Init(void)
//-----------------------------------------------------------------
//
// Function: initialise TIM1
// Parameters: none
// Returns: none
// Remarks:
//-----------------------------------------------------------------
void TIM1_Init(void)
{
	TIM1_Mode_Init();
	NVIC_Configuration1();
}
//-----------------------------------------------------------------
// extern void TIM1_Init(void)
//-----------------------------------------------------------------
//
// Function: initialise TIM1
// Parameters: none
// Returns: none
// Remarks:
//-----------------------------------------------------------------
void TIM2_Init(void)
{
	TIM2_Mode_Init();
	NVIC_Configuration2();
}


//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------
