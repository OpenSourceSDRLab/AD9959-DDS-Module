//-----------------------------------------------------------------
// Description:
//     HD44780 (KS0066U) character LCD module routines
// Author:    OpenSourceSDRLab
// Start date: 2014-02-01
// End date:   2014-02-02
// Modified:   2014-03-03
// Version:    V1.0.2
// History:
//	  -V1.0: (2014-02-02) basic LCD display functions
//	-V1.0.1: (2014-02-16) header no longer includes other headers
//	-V1.0.2: (2014-03-03) changed LCD I/O assignment
// Tools: STM32 core board, 1602 LCD, ST-Link/V2
// Notes:
//     (1) System clock used for debugging: Fsysclk = 72 MHz;
//     (2) LCD interface: indirect control;
//     (3) The LCD data lines (pins 14-11) and control lines can use any MCU I/O pins,
//        which makes the code portable; they have external pull-ups, so configure the pins as push-pull.
//     (4) LCD initialisation steps; select as required;
//     (5) Reading BF/AC and reading LCD data are rarely needed and are not implemented;
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Includes
//-----------------------------------------------------------------
#include <stm32f10x.h>
#include "Delay.h"
#include "CharLCD.h"

//-----------------------------------------------------------------
// LCD CGRAM data
//-----------------------------------------------------------------
// the character code is the CGROM address
u8 CGTab[64]={
	0x08,0x0F,0x12,0x0F,0x0A,0x1F,0x02,0x02,	//"year" character, code 00H or 08H
   0x0F,0x09,0x0F,0x09,0x0F,0x09,0x11,0x00,	//"month" character, code 01H or 09H
   0x1F,0x11,0x11,0x1F,0x11,0x11,0x1F,0x00,	//"day" character, code 02H or 0AH
   0x11,0x0A,0x04,0x1F,0x04,0x1F,0x04,0x00,	//"yen sign" character, code 03H or 0BH
   0x0E,0x00,0x1F,0x0A,0x0A,0x0A,0x13,0x00,	//"yuan" character, code 04H or 0CH
   0x18,0x18,0x07,0x08,0x08,0x08,0x07,0x00,	//"deg C" character, code 05H or 0DH
   0x0F,0x0F,0x0F,0x0A,0x0F,0x12,0x07,0x1F,	//"star (week)" character, code 06H or 0EH
   0x00,0x00,0x0E,0x00,0x00,0x1F,0x00,0x00 	//"two" character, code 07H or 0FH
	};
// 0x04,0x04,0x04,0x07,0x04,0x04,0x1f,0x00,	// "up" character
// 0x1f,0x04,0x04,0x06,0x05,0x04,0x04,0x00,	// "down" character, code 07H

//-----------------------------------------------------------------
// Data tables: demo data
//-----------------------------------------------------------------
u8 tab1[] = {
   0x57,0x65,0x6C,0x63,0x6F,0x6D,0x65,0x20,	// Welcome
   0x74,0x6F,0x20,				             			// to
   0x75,0x73,0x65,0x21,0x20                	// use!
	};	

u8 tab2[] = {
	0x4F,0x70,0x65,0x6E,0x53,0x6F,0x75,0x72,	// OpenSour
   0x63,0x65,0x53,0x44,0x52,0x20,0x20		// ceSDR
	};
u8 tabdy[] = {
   0x4D,0x44,0x44,0x2D,0x31,0x20,0x20,      // MDD-1
   0x03,0x33,0x35,0x38,0x2E,0x30,0x30,0x04,0x20,// 150.0 CNY
   0x32,0x30,0x31,0x34,0x00,0x32,0x01,0x30,0x37,0x02,0x20,
   0x54,0x3D,0x31,0x35,0x05                 // T=32C
	};

//-----------------------------------------------------------------
// Global variables: internal RAM
//-----------------------------------------------------------------
u8 lcdbuff;
u8 lcdbuff_1;

//-----------------------------------------------------------------
// Initialisation section
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// void LCM_Init (void)
//-----------------------------------------------------------------
//
// Function: initialise the LCD module
// Parameters: none
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);CG_Write()     
// Remarks: 
//     (1) See the HD44780 (KS0066) data sheet for the sequence
//     (2) A 5 V LCD module is driven by a 3.3 V STM32 and its interface has no
//        pull-ups, so the function-set command must be repeated (more than 4 times) before the module works
//-----------------------------------------------------------------
void LCM_Init (void)
{
	u8 i;
	
	Delay_50ms(10);									// wait for the LCD to settle		
	GPIO_LCM_Configuration();				// initialise the LCD I/O pins
	for (i=5; i>0; i--)
	{
		WrCLcdC(0x28);						   	// function set: 4-bit data interface, 2 lines, 5*7 font
	}
	WrCLcdC(0x01);						      // clear display
	WrCLcdC(0x06);						      // entry mode: AC increments after each read/write
	WrCLcdC(0x0F);						      // display control: on, cursor and blink shown
	WrCLcdC(0x0C);						      // display control: display on
	CG_Write();							      	// LCD custom characters
}

//-----------------------------------------------------------------
// void GPIO_LCM_Configuration(void)
//-----------------------------------------------------------------
//
// Function: configure the LCD I/O pins
// Parameters: none
// Returns: none
// Global variables: none
// Calls: RCC_APB2PeriphClockCmd();GPIO_Init();   
// Remarks: all pins configured as push-pull outputs
//			Name 	Pin		Name Pin
//			RS   	PD0			D4		PD4
//			RW		PD1			D5		PD5
//			E			PD2			D6		PD6
//										D7		PD7
//-----------------------------------------------------------------
void GPIO_LCM_Configuration(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	// enable clock
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);  
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);  
	// 									     	        RS		   		RW			  				    		 
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1
	//									D4						D5					D6						D7
								  | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6| GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	
	//																E
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}
//-----------------------------------------------------------------
// Function section
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// void WrCLcdC (u8 lcdcomm)
//-----------------------------------------------------------------
//
// Function: write an LCD instruction
// Parameter: LCD instruction
// Returns: none
// Global variable: lcdbuff: LCD command/data buffer, bit access allowed
// Calls: Wr_CodeData()     
// Remarks:
//-----------------------------------------------------------------
void WrCLcdC (u8 lcdcomm)
{
  lcdbuff = lcdcomm;
	lcdbuff_1 = lcdcomm;
	LCM_RS_clr;                             	// RS=0, RW=0, E=1-0: write enabled
	LCM_RW_clr;
	Wr_CodeData();                      			// write the LCD instruction                             
}

//-----------------------------------------------------------------
// void WrCLcdD (u8 lcddata)
//-----------------------------------------------------------------
//
// Function: write data to be displayed on the LCD
// Parameter: data to write
// Returns: none
// Global variable: lcdbuff: LCD command/data buffer, bit access allowed
// Calls: Wr_CodeData()     
// Remarks:	 RS=1, RW=0, E=1-0: write enabled
//-----------------------------------------------------------------
void WrCLcdD (u8 lcddata)
{
  lcdbuff = lcddata;
	lcdbuff_1 = lcddata;
	LCM_RS_set;                             
	LCM_RW_clr;	
	Wr_CodeData();
}

//-----------------------------------------------------------------
// void WriteString (u8 x, u8 y, u8 *s)
//-----------------------------------------------------------------
//
// Function: display a string at a given position
// Parameters: x: row, y: column, *s: string pointer
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8)     
// Remarks: x must be 1 or 2, y <= 16
//-----------------------------------------------------------------
void WriteString (u8 x, u8 y, u8 *s)          
{
	// set the DDRAM start address
  if (x == 1)
		WrCLcdC(0x80+y-0x01);										// line 1
	else 
		WrCLcdC(0xc0+y-0x01);										// line 2
	// display the string					      	
	for ( ; *s != '\0'; s ++)
	{
		WrCLcdD (*s);	
	}	
}


//-----------------------------------------------------------------
// void Wr_CodeData (void)
//-----------------------------------------------------------------
//
// Function: common part of the write routines
// Parameters: none 
// Returns: none
// Global variables: none
// Calls: none     
// Remarks:  
//-----------------------------------------------------------------
 void Wr_CodeData (void)
{	
	// write the high nibble
	GPIOD->ODR &= 0Xff0f;											// clear the data bits
	lcdbuff &= 0xf0;        									// clear the control bits
	GPIOD->ODR |= lcdbuff;
	GPIOA->ODR &= 0xfeff;
	Delay_ns(1);
	LCM_E_set;                            		// E high and low times must be at least 450 ns
	Delay_ns(1);															// do not leave too long a gap between two writes, or the display may be garbled
	LCM_E_clr;                            		// E high and low times must be at least 450 ns
	Delay_ns(1);
	// write the low nibble
	GPIOD->ODR &= 0xff0f;
	lcdbuff_1 &= 0x0f;
	lcdbuff_1 <<= 4;
	GPIOD->ODR |= lcdbuff_1;
	GPIOA->ODR &= 0xfeff;
	Delay_ns(1);
	LCM_E_set;                            	 
	Delay_ns(1);
	LCM_E_clr;                            	 
	Delay_1ms(5);
}

//-----------------------------------------------------------------
// void CG_Write (void)
//-----------------------------------------------------------------
//
// Function: load the custom characters into CGRAM
// Parameters: none
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8)     
// Remarks: 
//-----------------------------------------------------------------
void CG_Write (void)
{
	u8 i;

	WrCLcdC(0x40);						      					// set the CGRAM start address
	for (i=0; i<64; i++)                			// set up eight 5*8 characters
	{
		WrCLcdD(CGTab[i]);
	}
}

//-----------------------------------------------------------------
// void WrCLcd_char_num (u8 x, u8 y, u8 num)
//-----------------------------------------------------------------
//
// Function: display an unsigned char in decimal
// Parameters: x: row, y: column, num: unsigned char value
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8)     
// Remarks: left aligned; x must be 1 or 2, y <= 16
//-----------------------------------------------------------------
void WrCLcd_char_num (u8 x, u8 y, u8 num)
{
	u8  zc_flag;  														// leading-zero flag
	u8 i;
	u8 date_bufc[4] = {"    "};	 					  	// buffer array

	zc_flag = 0;  						     // '1' means a non-zero digit has already appeared

	// set the DDRAM start address
  if (x == 1)
		WrCLcdC(0x80+y-0x01);										// line 1
	else 
		WrCLcdC(0xc0+y-0x01);										// line 2
	// display the data	 								
	if (num != 0)
	{
		date_bufc[0] = ((num % 1000) / 100) + 48;// extract the highest digit
		date_bufc[1] = ((num % 100) / 10) + 48;
		date_bufc[2] = (num % 10) + 48;					// extract the lowest digit
	
		for (i = 0; i < 3; i ++)
		{
			if ((date_bufc[i] != '0') && (zc_flag == 0))
			{
				zc_flag = 1;
			}
			if (zc_flag == 1)
			{
				WrCLcdD(date_bufc[i]);
			}
		}
	}
	else 
	{
		WrCLcdD('0');
	}
}

//-----------------------------------------------------------------
// void WrCLcd_int_num (u8 x, u8 y, u16  num)
//-----------------------------------------------------------------
//
// Function: display an unsigned integer in decimal
// Parameters: x: row, y: column, u8_num: unsigned integer value
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8)     
// Remarks: left aligned; x must be 1 or 2, y <= 16
//-----------------------------------------------------------------
void WrCLcd_int_num (u8 x, u8 y, u16  num)
{
	u8   zi_flag;  														// leading-zero flag
	u8 i;
	u8 date_bufi[6] = {"      "};	 						// buffer array

	zi_flag = 0;  									// '1' means a non-zero digit has already appeared

	// set the DDRAM start address
  if (x == 1)
		WrCLcdC(0x80+y-0x01);										// line 1
	else 
		WrCLcdC(0xc0+y-0x01);										// line 2
	// display the data	 								
	if (num != 0)
	{
		date_bufi[0] = ((num % 100000) / 10000) + 48;
		date_bufi[1] = ((num % 10000) / 1000) + 48;		
		date_bufi[2] = ((num % 1000) / 100) + 48;			
		date_bufi[3] = ((num % 100) / 10) + 48;				
		date_bufi[4] =  (num % 10) + 48;							
	
		for (i = 0; i < 5; i ++)
		{
			if ((date_bufi[i] != '0') && (zi_flag == 0))
			{
				zi_flag = 1;
			}
			if (zi_flag == 1)
			{
				WrCLcdD(date_bufi[i]);
			}
		}
	}
	else 
	{
		WrCLcdD('0');
	}
}

//-----------------------------------------------------------------
// void WrCLcd_long_num (u8 x, u8 y, unsigned long num)
//-----------------------------------------------------------------
//
// Function: display an unsigned long in decimal
// Parameters: x: row, y: column, u8_num: unsigned long value
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8)     
// Remarks: left aligned; x must be 1 or 2, y <= 16
//-----------------------------------------------------------------
void WrCLcd_long_num (u8 x, u8 y, unsigned long num)
{	u8   zl_flag;  															// leading-zero flag
	u8 i;
	u8 date_bufl[11] = {"           "}; 				// buffer array

	zl_flag = 0;  									 // '1' means a non-zero digit has already appeared

	// set the DDRAM start address
  if (x == 1)
		WrCLcdC(0x80+y-0x01);											// line 1
	else 
		WrCLcdC(0xc0+y-0x01);											// line 2
	// display the data	 								
	if (num != 0)
	{
		date_bufl[0] = ((num % 10000000000) / 1000000000) + 48;	 
		date_bufl[1] = ((num % 1000000000) / 100000000) + 48;		 
		date_bufl[2] = ((num % 100000000) / 10000000) + 48;			 
		date_bufl[3] = ((num % 10000000) / 1000000) + 48;			 
		date_bufl[4] = ((num % 1000000) / 100000) + 48;				 
		date_bufl[5] = ((num % 100000) / 10000) + 48;					 
		date_bufl[6] = ((num % 10000) / 1000) + 48;						 
		date_bufl[7] = ((num % 1000) / 100) + 48;							 
		date_bufl[8] = ((num % 100) / 10) + 48;							 
		date_bufl[9] =  (num % 10) + 48;											 
	
		for (i = 0; i < 10; i ++)
		{
			if ((date_bufl[i] != '0') && (zl_flag == 0))
			{
				zl_flag = 1;
			}
			if (zl_flag == 1)
			{
				WrCLcdD(date_bufl[i]);
			}
		}
	}
	else 
	{
		WrCLcdD('0');
	}
}

//-----------------------------------------------------------------
// Application section
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// void Wr_In1 (void)
//-----------------------------------------------------------------
//
// Function: show "Welcome to use!" on line 1
// Parameters: none
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8)
// Remarks:
//----------------------------------------------------------------- 
void Wr_In1 (void)
{
	u8 i;
	// entry mode: AC increments after each read/write
	WrCLcdC(0x06);						   
	// set the DDRAM start address   
	WrCLcdC(0x80);						      
	for (i=0; i<15; i++)
	{
		WrCLcdD(tab1[i]);		
	}
}

//-----------------------------------------------------------------
// void Wr_In2 (void)
//-----------------------------------------------------------------
//
// Function: show the demo text on line 2
// Parameters: none
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8)
// Remarks:
//----------------------------------------------------------------- 
void Wr_In2 (void)
{
	u8 i;
	// entry mode: AC increments after each read/write
	WrCLcdC(0x06);					 
	// set the DDRAM start address	      
	WrCLcdC(0xc0);						     
	for (i=0; i<15; i++)
	{
		WrCLcdD(tab2[i]);
	}
}

//-----------------------------------------------------------------
// void CL_Enter (void)
//-----------------------------------------------------------------
//
// Function: shift the cursor left on line 1
// Parameters: none
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8);Delay_50ms(u8)
// Remarks:
//-----------------------------------------------------------------
void CL_Enter (void)
{
	u8 i;
	// entry mode: AC decrements, display fixed
	WrCLcdC(0x04);						         
	// start at the end of line 1
	WrCLcdC(0x8f);						   
	for (i=16; i>0; i--)
	{
		WrCLcdD(tab1[i-1]);
		Delay_50ms(2);
	}
}

//-----------------------------------------------------------------
// void CR_Enter (void)
//-----------------------------------------------------------------
//
// Function: shift the cursor right on line 2
// Parameters: none
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8);Delay_50ms(u8)
// Remarks:
//-----------------------------------------------------------------
void CR_Enter (void)
{
	u8 i;
	// entry mode: AC increments, display fixed
	WrCLcdC(0x06);						       
	// start at the beginning of line 2
	WrCLcdC(0xc0);						     
	for (i=0; i<15; i++)
	{
		WrCLcdD(tab2[i]);
		Delay_50ms(2);
	}
}

//-----------------------------------------------------------------
// void L_Enter (void)
//-----------------------------------------------------------------
//
// Function: shift the display left on line 1
// Parameters: none
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8);Delay_50ms(u8)
// Remarks:
//-----------------------------------------------------------------
void L_Enter (void)
{
	u8 i;
	// entry mode: AC increments, display shifts
	WrCLcdC(0x07);						      
	// start at the end of line 1
	WrCLcdC(0x8f);						      
	for (i=0; i<15; i++)
	{
		WrCLcdD(tab1[i]);
		Delay_50ms(5);
	}
}

//-----------------------------------------------------------------
// void R_Enter (void)
//-----------------------------------------------------------------
//
// Function: shift the display right on line 1
// Parameters: none
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8);Delay_50ms(u8)
// Remarks:
//-----------------------------------------------------------------
void R_Enter (void)
{
	u8 i;
	// entry mode: AC decrements, display shifts
	WrCLcdC(0x05);						      	
	// start at the end of line 1
	WrCLcdC(0x8f);						      					
	for (i=15; i>0; i--)
	{
		WrCLcdD(tab1[i]);
		Delay_50ms(5);
	}
}

//-----------------------------------------------------------------
// void CGWrite (void)
//-----------------------------------------------------------------
//
// Function: show product information
// Parameters: none
// Returns: none
// Global variables: none
// Calls: WrCLcdC(u8);WrCLcdD(u8)
// Remarks:
//-----------------------------------------------------------------
void CGWrite (void)
{
	u8 i;

	WrCLcdC(0x06);
	WrCLcdC(0x80);                      			// line 1
	for (i=0; i<16; i++)
	{
		WrCLcdD(tabdy[i]);		
	}
	WrCLcdC(0xc0);                      			// line 2
	for (i=16; i<32; i++)
	{
		WrCLcdD(tabdy[i]);		
	}
}

//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------


