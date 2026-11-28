//-----------------------------------------------------------------------------
// Description:
//     Software delay routines with different time bases: 1us, 1ms
// Author:    OpenSourceSDRLab
// Start date: 
// End date: 
// Modified:
// Version: 
// Tools:     8051 MCU
// Notes: 
//     (1) System clock used for debugging: Fsysclk = 22.1184 MHz
//     
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include "delay.h"
#include <reg52.h>


//-----------------------------------------------------------------------------
// void delay_1ms(uint z)
//-----------------------------------------------------------------------------
//
// Function: delay with a 1 ms time base
// Example: Delay_ms(20) gives a 20 ms delay
// Parameter: unsigned 8-bit integer
// Returns: none
// Global variables: none
// Calls: none
// Remarks: for an 8051 with an 11.0592 MHz crystal
//-----------------------------------------------------------------------------
void delay_1ms(uint timer)   //millisecond delay 
{  
	uchar i;  
	while(timer--)  
	{
		for(i=200;i>0;i--);   
		for(i=120;i>0;i--);
	}  
}   


//-----------------------------------------------------------------------------
// void delay_us(uint z)
//-----------------------------------------------------------------------------
//
// Function: delay with a 1 us time base
// Example: Delay_us(20) gives a 20 us delay
// Parameter: unsigned 8-bit integer
// Returns: none
// Global variables: none
// Calls: none
// Remarks: for an 8051 with an 11.0592 MHz crystal
//-----------------------------------------------------------------------------
void delay_us(uchar timer)   //microsecond delay 
{  
	while(timer--); 
}

//-----------------------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------------------