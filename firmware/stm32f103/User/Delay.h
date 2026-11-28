//-----------------------------------------------------------------
//     Header for the delay routines
// Header file: Delay.h
// Author:    OpenSourceSDRLab
// Start date: 2014-01-28
// End date:   2014-01-28
// Modified:   2014-04-13
// Version:    V2.0.5
// History: 
//	 -V2.0: STM32 delays: ns, 10us, 250us, 1ms, 5ms, 50ms
//  -2.0.1: (2014-02-07) reformatted
//	-2.0.2: (2014-02-10) measured delay lengths, adjusted some parameters
//  -2.0.3: (2014-02-15) separated SysTick and software delays
//  -2.0.4: (2014-02-16) header no longer includes other headers
//	-2.0.5: (2014-04-13) added 2us delay
//-----------------------------------------------------------------

#ifndef _DELAY_H
#define _DELAY_H

//-----------------------------------------------------------------
// External function declarations
//-----------------------------------------------------------------
extern void TimingDelay_Decrement(void);
extern void Delay_ns (unsigned char t);			// ns delay
extern void Delay_1us (u16 t);							// delay time base: 1us
extern void Delay_2us (u16 t);							// delay time base: 2us
extern void Delay_10us (u16 t);   					// delay time base: 10us
extern void Delay_882us (void);							// 822us delay
extern void Delay_250us (unsigned char t);  // delay time base: 250us
extern void Delay_5ms (u16 t);							// delay time base: 5ms
extern void Delay_1ms (__IO uint32_t t);		// delay time base: 1ms
extern void Delay_50ms (unsigned char t);		// delay time base: 50ms
extern void Delay(__IO uint32_t nCount);

#endif

//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------
