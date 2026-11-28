//-----------------------------------------------------------------
// Header for the HD44780 (KS0066U) character LCD routines
// Header file: CharLCD.h
// Author:    OpenSourceSDRLab
// Start date: 2014-02-2 
// End date:   2014-02-2 
// Modified:   2014-03-03
// Version:    V1.0.2
// History:
//	  -V1.0: (2014-02-02) basic LCD display functions
//	-V1.0.1: (2014-02-16) header no longer includes other headers
//	-V1.0.2: (2014-03-03) changed LCD I/O assignment
//-----------------------------------------------------------------

#ifndef _CHARLCD_H
#define _CHARLCD_H

//----------------------------------------------------------------
// I/O operations
//-----------------------------------------------------------------
#define LCM_RS_set (GPIO_SetBits(GPIOD,GPIO_Pin_0))            
#define LCM_RS_clr (GPIO_ResetBits(GPIOD,GPIO_Pin_0))            
#define LCM_RW_set (GPIO_SetBits(GPIOD,GPIO_Pin_1))           
#define LCM_RW_clr (GPIO_ResetBits(GPIOD,GPIO_Pin_1))           
#define LCM_E_set	 (GPIO_SetBits(GPIOA,GPIO_Pin_8))         
#define LCM_E_clr	 (GPIO_ResetBits(GPIOA,GPIO_Pin_8))          

//-----------------------------------------------------------------
// External function declarations
//-----------------------------------------------------------------
extern void GPIO_LCM_Configuration(void);
extern void LCM_Init (void);								// LCD initialisation, select steps as required
extern void WrCLcdC (u8 lcdcomm);						// write an LCD instruction
extern void WrCLcdD (u8 lcddata);						// write LCD display data
extern void WriteString (u8 x, u8 y, u8 *s);// display a string at a given position
extern void CG_Write (void);           			// load custom characters into CGRAM
extern void Wr_CodeData (void);            	// common part of the write routines
// display an unsigned char in decimal
extern void WrCLcd_char_num (u8 x, u8 y, u8 num);	
// display an unsigned integer in decimal
extern void WrCLcd_int_num (u8 x, u8 y, u16  num);
// display an unsigned long in decimal
extern void WrCLcd_long_num (u8 x, u8 y, unsigned long num);
extern void Wr_In1 (void);						   		// line 1 display
extern void Wr_In2 (void);						   		// line 2 display
extern void CL_Enter (void);					   		// shift cursor left on line 1
extern void CR_Enter (void);					   		// shift cursor right on line 2
extern void L_Enter (void);					      	// shift display left on line 1
extern void R_Enter (void);					      	// shift display right on line 2
extern void CGWrite (void);					      	// show product information

#endif

//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------
