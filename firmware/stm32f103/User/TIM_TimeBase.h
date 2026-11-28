//-----------------------------------------------------------------
//	Header for the TIMx timer
// Header file: TIMx.h
// Author:    OpenSourceSDRLab
// Written:   2014-01-31
// Modified:
//-----------------------------------------------------------------

#ifndef _TIM_TimeBase_H
#define _TIM_TimeBase_H

#define CCR4_Val  1500
#define CCR3_Val  3000
#define CCR2_Val  6000
#define CCR1_Val  12000
//-----------------------------------------------------------------
// External function declarations
//-----------------------------------------------------------------
void TIM1_Mode_Init(void);
static void NVIC_Configuration1(void);
extern void TIM1_Init(void);

void TIM2_Mode_Init(void);
static void NVIC_Configuration2(void);
extern void TIM2_Init(void);


void TIM8_Mode_Init(void);
static void NVIC_Configuration8(void);
extern void TIM8_Init(void);

#endif
