//-----------------------------------------------------------------
// Description:
//     Delay routines with different time bases: 2us, 10us, 250us, 1ms, 5ms, 50ms
// Author:    OpenSourceSDRLab
// Start date: 2014-01-28
// End date:   2014-01-29
// Modified:   2014-04-13
// Version:    V2.0.5
// History:
//   - V2.0: STM32 delays: ns, 10us, 250us, 1ms, 5ms, 50ms
//   -2.0.1: (2014-02-07) reformatted
//	- 2.0.2: (2014-02-10) measured delay lengths, adjusted some parameters
//   -2.0.3: (2014-02-15) separated SysTick and software delays
//  - 2.0.4: (2014-02-16) header no longer includes other headers
//	- 2.0.5: (2014-04-13) added 2us delay
// Tools: STM32 core board, ST-Link/V2
// Notes: 
//     (1) System clock used for debugging: Fsysclk = 72 MHz;
//		 (2) Two delay methods are used
//							A: precise delay using the STM32 SysTick 
//							B: software delay functions
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Includes
//-----------------------------------------------------------------
#include "stm32f10x.h"
#include "Delay.h"

//-----------------------------------------------------------------
// Function section
//-----------------------------------------------------------------
//-----------------------------------------------------------------
// void TimingDelay_Decrement(void)
//-----------------------------------------------------------------
// 
// Function: decrement the delay counter
// Parameters: none 
// Returns: none
// Global variables: none
// Calls: none
// Remarks: called from the interrupt handler
//					 SysTick uses the 72 MHz system clock
//
//-----------------------------------------------------------------
void TimingDelay_Decrement(void)
{
}
//-----------------------------------------------------------------
// void Delay_ns (unsigned char t)
//-----------------------------------------------------------------
//
// Function: delay with an ns time base
// Parameter: unsigned 8-bit integer
// Returns: none
// Global variables: none
// Calls: none
// Remarks:  
//
//Measured delays (SYSCLK = 72 MHz): 
//													count		delay				error
//				Delay_ns(1):       17       236ns				500ns
//				Delay_ns(2):	     26       361ns				550ns
//				Delay_ns(10)														1.625us
//
//-----------------------------------------------------------------
void Delay_ns (u8 t)
{
	do {
			;
	} while (--t); 
}

//-----------------------------------------------------------------
// void Delay_1us (unsigned char t)
//-----------------------------------------------------------------
// Function: delay with a 1 us time base
// Parameter: unsigned 8-bit integer
// Returns: none
// Global variables: none
// Calls: none
// Remarks: clock period: 1/72 MHz
//						target 1us: --> 72 clock cycles
//						--> check whether Delay_1us changes state by 72 cycles
//						--> adjusted repeatedly to reduce the error
/*
//i=7, measured delays (SYSCLK = 72 MHz): 
												count		   delay			  	error
		Delay_1us(1):	  	     70				 972ns				28ns		
		Delay_1us(2):	  	 	  131				1.819us				181ns
		Delay_1us(10):		    619			 8.5972us				1.4us
		Delay_1us(20):			 1229			 17.069us				2.9us
		Delay_1us(100): 	   6109				84.84us				15.16us
		
		i=4!!!					i=9				i=8
		1us: 1us				1.98us!		1.88us
		5us:3,22us			5.6us			5.16us	
		10us:6us				10.86us		9.89us
		50us:28.22us		52.5us		47.6us
		100us:					104.6us   95.4us
		200us:					209us			189.5
		500us:					522us 		478us
		Result: i=9, error +4.6%, 1us delay error too large
				 i=8, error -4.6%, 1us delay error too large
*/
//-----------------------------------------------------------------
void Delay_1us (u16 t)
{
	u8 i=0;
	
	do
	{
		i=8;											// i=7, t=0.986us, error 14ns
		do
		{
		} while (--i);	
	}while(--t);
}

//-----------------------------------------------------------------
// void Delay_2us (u16 t)
//-----------------------------------------------------------------
//
// Function: delay with a 2us time base
// Parameter: unsigned 8-bit integer
// Returns: none
// Global variables: none
// Calls: none
// Remarks:  
/*
		i=14, actual 3% below theory
		i=15, actual 3% above theory
		i=14,	theory: actual 		 i=15, actual			 i=13
					2us   2.36us					2.5us		 2.2
					4us	  4.24us				  4.5us		 4us
					6us   6.2us						6.6us		 5.8us
					8us   8.1us						8.6us		 7.6us
					10us	10us						10.6us	 9.4us
					20us  19.6us				  20.8us	 18.4us
					50us	49us					  52us		 45.2us
					100us	97us						103us		 90us
					200us 192us						204us		 180us
					400us	384us	 					408us		 360us
					500us	480us						510us    448us
					1ms	  950us         1.020ms		 890us
*/
//-----------------------------------------------------------------
void Delay_2us (u16 t)
{
	u8 i=0;
	
	do
	{
		i=15;																		// i=7, t=0.986us, error 14ns
		do
		{
		} while (--i);	
	}while(--t);
}

//-----------------------------------------------------------------
// void Delay_10us (u8 t)
//-----------------------------------------------------------------
//
// Function: delay with a 10us time base
// Parameter: unsigned 8-bit integer
// Returns: none
// Global variables: none
// Calls: none
// Remarks:  
/* 
//j=7, u=11, measured delays (SYSCLK = 72 MHz): 
												count						delay				error  actual
			Delay_10us(1):	      731  				10.153us		153ns 	10.45
			Delay_10us(2):	   	 1454 				20.194us		194ns		20.5
			Delay_10us(10):		   7238 			 100.527us		527ns		101.8
			Delay_10us(20):			14468			 	 200.944us 		944ns  	201.4
			Delay_10us(100): 	  72338				1004.694us		  4us		1.004ms
*/
//-----------------------------------------------------------------
void Delay_10us (u16 t)
{
	u16 i,j;
   
	do {
		j = 7;						// j=6,i=13,737,10.236us, error 236ns
		do {							// j=7,i=11,731,10.152us, error 152ns
			i = 11; 
			do {									 
       } while (--i);	
		} while (--j);		
	} while (--t); 
}	

//-----------------------------------------------------------------
// void Delay_250us (u8 t)
//-----------------------------------------------------------------
//
// Function: delay with a 250us time base
// Parameter: unsigned 8-bit integer
// Returns: none
// Global variables: none
// Calls: none
// Remarks:  
/* 
//j=66, u=30, measured delays (SYSCLK = 72 MHz): 
														count	    	delay				error	actual
			Delay_250us(1):	        18035		250.486us			486ns		251us
			Delay_250us(2):	   		  36062		500.861us			861ns		501us
			Delay_250us(10):	  	 180338		  2.504ms				4us		2500us
			Delay_250us(20):	   	 360698 	  5.009ms				9us	 	5.01ms
			Delay_250us(100):   	1803428		  25.047ms	 	 47us		25.05ms
*/
//-----------------------------------------------------------------
void Delay_250us (unsigned char t)
{
	unsigned char i,j;
   
	do {
		j = 66;						// j=66,i=30, 18035,250.486us
		do {
			i = 30;
			do {									
         } while (--i);	
		} while (--j);		
	} while (--t); 
}

//-----------------------------------------------------------------
// void Delay_882us (void)
//-----------------------------------------------------------------
//
// Function: 882us delay
// Parameters: none
// Returns: none
// Global variables: none
// Calls: none     
// Remarks: nominal 880us, error 2us, measured 882us
//-----------------------------------------------------------------
void Delay_882us (void)			  			
{	
	u16 i,j;   
	j = 101;						// j=101,i=88,63431,880.986us
	do {
		i = 88;
		do {									 
		} while (--i);	
	} while (--j);	
}

//-----------------------------------------------------------------
// void Delay_1ms (unsigned char t)
//-----------------------------------------------------------------
//
// Function: delay with a 1 ms time base
// Parameter: unsigned 8-bit integer
// Returns: none
// Global variables: none
// Calls: none
// Remarks: 
/* 			 
   software delay:
   j=119, u=67, measured delays (SYSCLK = 72 MHz): 
														count					delay			error
				Delay_1ms(1):	       72158				1.002ms		 	 2us	
				Delay_1ms(2):	   		 144304				2.004ms			 4us
				Delay_1ms(5):	     	 360752				5.010ms			10us
				Delay_1ms(10):	  	 721498			 10.020ms			20us		
				Delay_1ms(20):	   	1442989			 20.041ms			41us				
				Delay_1ms(40):	  	2885874			 40.082ms 		82us	
				Delay_1ms(100):   	7214936			100.207ms			207us	
*/
//-----------------------------------------------------------------
void Delay_1ms (__IO uint32_t t)
{
	u16 i,j;
   
	do {
		j = 119;	
		do {
			i = 67;																// 1.002278ms, error 2us
			do {} while (--i);										// 
		} while (--j);		
	} while (--t); 
}

//-----------------------------------------------------------------
// void Delay_5ms (unsigned char t)
//-----------------------------------------------------------------
//
// Function: delay with a 5ms time base
// Parameter: unsigned 8-bit integer
// Returns: none
// Global variables: none
// Calls: none
// Remarks:  
/* 
   j=625, u=63, measured delays (SYSCLK = 72 MHz): 
													  	count		  	delay			error
				Delay_5ms(1):	        360166			5.0023ms		 2us	
				Delay_5ms(2):	   			720324			10.004ms 		 4us
				Delay_5ms(5):	     		1800795			25.011ms		11us			
				Delay_5ms(10):	  		3601588			50.022ms		22us	
				Delay_5ms(20):	   		7203168		 100.044ms		44us	
				Delay_5ms(40):	  	 14406118		 200.084ms		84us
				Delay_5ms(100):   	 36015742		 500.218ms	 218us		
*/
//-----------------------------------------------------------------
void Delay_5ms (u16 t)
{
	u16 i,j;
   
	do {
		j = 625;	//j=625, u=63, error 2.30us
		do {
			i =63; 
			do {			
		   } while (--i);
		} while (--j);		
	} while (--t); 
}

//-----------------------------------------------------------------
// void Delay_50ms (u8 t)
//-----------------------------------------------------------------
//
// Function: delay with a 50ms time base
// Example: Delay_50ms(20) gives a 1 s delay
// Parameter: unsigned 8-bit integer
// Returns: none
// Global variables: none
// Calls: none
// Remarks:  
/* 
  j=1000, i=513, measured delays (SYSCLK = 72 MHz):
													cycles					delay			 error
			Delay_50ms(1):	    3599596	  		49.994ms			 6us
			Delay_50ms(2):	    7199150				99.988ms			12us
			Delay_50ms(5):	    17997911			249.970ms			30us
			Delay_50ms(10):	  	35995845			499.942ms			58us
			Delay_50ms(20):	   	71991715			999.885ms			115us
			Delay_50ms(40):	  	143983456		 1999.770ms			230us
			Delay_50ms(100):  	359958683		 4999.426ms		  574us
*/
//-----------------------------------------------------------------
void Delay_50ms (u8 t)
{
	u16 i,j;
   
	do {
		j = 1000;					// j=1000,i=513-->6us
		do {
			i = 513;
			do 
			{										
      } while (--i);
		} while (--j);		
	} while (--t); 
}

//-----------------------------------------------------------------
// void Delay(__IO uint32_t nCount)
//-----------------------------------------------------------------
// 
// Function: coarse delay
// Parameter: delay length 
// Returns: none
// Remarks: 
//   - __IO means volatile; it stops the compiler optimising the delay away
//				one system clock: 1/72 MHz = 13.89ns; 23 cycles: 319ns
/*
  	j=1000, i=513, measured delays (SYSCLK = 72 MHz):
										cycles					delay				 error		actual
			Delay(1):		    22						305ns								639ns
			Delay(2):		    29					  402ns								736ns
			Delay(5):		    50						694ns								1.028us
			Delay(10):	  	85				 1.1805us								1.514us
			Delay(20):	   155	 			 2.1527us								2.486us
			Delay(40):	   295				 4.0972us								4.4305us
			Delay(100):	   715				 9.9305us								10.26us
*/
//-----------------------------------------------------------------
void Delay(__IO uint32_t nCount)
{
  for(; nCount != 0; nCount--);// 23
}

//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------

