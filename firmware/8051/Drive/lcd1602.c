

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include "LCD1602.h"


//-----------------------------------------------------------------
// Initialisation section
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// void LCD_Init (void)
//-----------------------------------------------------------------
//
// Function: initialise the LCD module
// Parameters: none
// Returns: none
// Global variables: none
// Calls: LCDWrite_com(uchar)    
// Remarks: 
//     (1) See the HD44780 (KS0066) data sheet for the sequence
//-----------------------------------------------------------------
void LCD_Init()
{
	lcden=0;
	LCDWrite_com(0x38);
	LCDWrite_com(0x0c);
	LCDWrite_com(0x06);
	LCDWrite_com(0x01);
	LCDWrite_com(0x80);	  //set the 1602 cursor to the first position of line 1
}


//-----------------------------------------------------------------
// Function section
//-----------------------------------------------------------------

//-----------------------------------------------------------------------------
// void Delay_ms(uint z)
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
void Delay_ms(uint z)
{
	uint x,y;
	for(x=z;x>0;x--)
		for(y=110;y>0;y--);
}


//-----------------------------------------------------------------
// void LCDWrite_com(uchar com)
//-----------------------------------------------------------------
//
// Function: write an LCD instruction
// Parameter: LCD instruction
// Returns: none
// Global variables: none
// Calls: delay(uint z)     
// Remarks:
//-----------------------------------------------------------------             
void LCDWrite_com(uchar com)
{
	lcdrs=0;
	lcdrw=0;
	lcddat=com;
	Delay_ms(5);
	lcden=1;
	Delay_ms(5);
	lcden=0;
}



//-----------------------------------------------------------------
// void LCDWrite_data(uchar date)
//-----------------------------------------------------------------
//
// Function: write data to be displayed on the LCD
// Parameter: data to write
// Returns: none
// Global variables: none
// Calls: void Delay_ms()     
// Remarks:
//-----------------------------------------------------------------
void LCDWrite_data(uchar date)
{	
	lcdrs=1;
	lcdrw=0;
	lcddat=date;
	Delay_ms(5);
	lcden=1;
	Delay_ms(5);
	lcden=0;
}


//-----------------------------------------------------------------
// LCDWrite_word(unsigned char *s)
//-----------------------------------------------------------------
//
// Function: write a string to the LCD
// Parameter: string to write
// Returns: none
// Global variables: none
// Calls: LCDWrite_data()     
// Remarks:
//-----------------------------------------------------------------
void LCDWrite_word(unsigned char *s)
{
	while(*s>0)
	{
		LCDWrite_data(*s);
		s++;
	}
}

//-----------------------------------------------------------------
// LCD_Play(uchar add,uchar time)
//-----------------------------------------------------------------
//
// Function: write data to be displayed on the LCD
// Parameter: add: write position, dat: data to write
// Returns: none
// Global variables: none
// Calls: LCDWrite_data();LCDWrite_com()     
// Remarks:
//-----------------------------------------------------------------
// void LCD_Play(uchar add,uchar dat)	 // address, data to display
// {
// 	uchar shi,ge;		
// 	shi=dat / 10 + 48;
// 	ge=dat%10 + 48;
// 	LCDWrite_com(0x80+add);
// 	if(shi != '0')
// 	{
// 		LCDWrite_data(shi);
// 	}
// 	else
// 	{
// 		LCDWrite_data(' ');
// 	}
// 	LCDWrite_com(0x80+add+1);
// 	LCDWrite_data(ge);
// }


//-----------------------------------------------------------------
// LCD_PlayV(uchar add,uint time)
//-----------------------------------------------------------------
//
// Function: display an unsigned integer on the LCD
// Parameter: add: write position, dat: data to write
// Returns: none
// Global variables: none
// Calls: LCDWrite_data();LCDWrite_com()     
// Remarks:
//-----------------------------------------------------------------
// void LCD_PlayV(uchar add,uint dat)
// {
// 	uchar i;
// 	uchar wei[5];
// 	wei[0] = (dat/10000)+48;						// ten thousands
// 	wei[1] = ((dat%10000)/1000)+48;			// thousands
// 	wei[2] = ((dat%1000)/100)+48;				// hundreds
// 	wei[3] = ((dat%100)/10)+48;					// tens
// 	wei[4] = (dat%10)+48;							// units
// 	LCDWrite_com(0x80+add);
// 	for(i=0; i<5; i++)
// 	{
// 		LCDWrite_data(wei[i]);
// 	}

// }

//-----------------------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------------------