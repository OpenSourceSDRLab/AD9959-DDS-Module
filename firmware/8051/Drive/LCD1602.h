//-----------------------------------------------------------------
// Header for the HD44780 (KS0066U) character LCD routines
// Header file: LCD1602.h
// Author:    OpenSourceSDRLab
// Written:   2017.03.16
// Modified:
//-----------------------------------------------------------------

#ifndef __LCD1602_H__
#define __LCD1602_H__

#include <reg52.h>


//-----------------------------------------------------------------
// Data type macros
//-----------------------------------------------------------------
#define uchar unsigned char
#define uint unsigned int

//-----------------------------------------------------------------
// I/O definitions: LCD control and data lines
//-----------------------------------------------------------------

#define lcddat P0  

sbit lcden=P2^5;
sbit lcdrs=P1^0;  
sbit lcdrw=P1^1;


//-----------------------------------------------------------------
// External variable declarations
//-----------------------------------------------------------------


//-----------------------------------------------------------------
// External function declarations
//-----------------------------------------------------------------
extern void Delay_ms(uint z);
extern void LCDWrite_com(uchar com);
extern void LCDWrite_data(uchar date);
extern void LCDWrite_word(unsigned char *s);
// extern void LCD_Play(uchar add,uchar dat);
extern void LCD_Init(); 
// extern void LCD_PlayV(uchar add,uint dat);

#endif


//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------