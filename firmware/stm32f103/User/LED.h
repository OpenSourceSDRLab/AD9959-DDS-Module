//-----------------------------------------------------------------
// Header for the LED driver
// Header file: LED.h
// Author:    OpenSourceSDRLab
// Start date: 2014-01-28
// End date:   2014-01-28
// Modified:   2014-02-16
// Version:    V1.0.1
// History:
//   - V1.0: (2014-02-07) LED I/O configuration
// - V1.0.1: (2014-02-16) header no longer includes other headers
//-----------------------------------------------------------------

#ifndef _LED_H
#define _LED_H

//-----------------------------------------------------------------
// bit operations
//-----------------------------------------------------------------
#define LED1_ON 		GPIO_ResetBits(GPIOE,GPIO_Pin_4)
#define LED1_OFF 		GPIO_SetBits(GPIOE,GPIO_Pin_4)
#define LED1_State	GPIO_ReadOutputDataBit(GPIOE, GPIO_Pin_4)
#define LED1_Toggle GPIO_WriteBit(GPIOE, GPIO_Pin_4,(BitAction)(1-LED1_State))
#define LED2_ON			GPIO_ResetBits(GPIOE,GPIO_Pin_5)
#define LED2_OFF 		GPIO_SetBits(GPIOE,GPIO_Pin_5)
#define LED2_State	GPIO_ReadOutputDataBit(GPIOE, GPIO_Pin_5)
#define LED2_Toggle GPIO_WriteBit(GPIOE, GPIO_Pin_5,(BitAction)(1-LED2_State))
#define L3_ON			GPIO_ResetBits(GPIOE,GPIO_Pin_6)
#define L3_OFF 		GPIO_SetBits(GPIOE,GPIO_Pin_6)
#define L3_State	GPIO_ReadOutputDataBit(GPIOE, GPIO_Pin_6)
#define L3_Toggle GPIO_WriteBit(GPIOE, GPIO_Pin_6,(BitAction)(1-L3_State))
#define L4_ON			GPIO_ResetBits(GPIOE,GPIO_Pin_7)
#define L4_OFF 		GPIO_SetBits(GPIOE,GPIO_Pin_7)
#define L4_State	GPIO_ReadOutputDataBit(GPIOE, GPIO_Pin_7)
#define L4_Toggle GPIO_WriteBit(GPIOE, GPIO_Pin_7,(BitAction)(1-L4_State))

//-----------------------------------------------------------------
// External function declarations
//-----------------------------------------------------------------
extern void GPIO_LED_Configuration(void);
extern void TIM2_GPIO_Init(void);
#endif

//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------
