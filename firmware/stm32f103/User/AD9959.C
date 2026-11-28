#include <stm32f10x.h>
#include "Delay.h"
#include "AD9959.h"


#define system_clk 500000000	 //AD9959 system clock set to 500 MHz

#define uchar unsigned char
#define uint unsigned int




//Subroutines ------------------------------------------------

void GPIO_AD9959_Configuration(void)  //I/O port configuration
{ 
	GPIO_InitTypeDef GPIO_InitStructure;

	// enable the I/O port clocks
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC |RCC_APB2Periph_GPIOA, ENABLE);  
	
  // C0-C2 are control lines, C3 is the data line, the rest stay low
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 |	GPIO_Pin_2 | GPIO_Pin_3 |	GPIO_Pin_4 | GPIO_Pin_5
								|	GPIO_Pin_6 | GPIO_Pin_7; 
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;		// push-pull output
	GPIO_Init(GPIOC, &GPIO_InitStructure); 
	
  //apart from the A4 reset line, the rest are low
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9  |	GPIO_Pin_10 | GPIO_Pin_11	
								| GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;	// push-pull output
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}



	void AD9959_Init(void)  //initialisation
{
	CS_1;
	SCLK_0;
	IO_update_0;
	PS0_0;
	PS1_0;
	PS2_0;
	PS3_0;
	
	SDIO0_0;
	SDIO1_0;
	SDIO2_0;
	SDIO3_0;
	
 	Reset_0;
 	Delay(6);
 	Reset_1;
 	Delay(100);
 	Reset_0;
}

//set the frequency tuning word
void WrFrequencyTuningWorddata(double f,uchar *ChannelFrequencyTuningWorddata)
{
	unsigned char z;
	
	long int y;
	double x;					
	x=4294967296.0/system_clk;	//frequency tuning word calculation
	f=f*x;                      
	y=(long int)f;				//type cast
	
	z=(uchar)(y>>24);     //cast the 8-bit part of the long integer to 8-bit char
	ChannelFrequencyTuningWorddata[0]=z;
	
	z=(uchar)(y>>16);
	ChannelFrequencyTuningWorddata[1]=z;
	
	z=(uchar)(y>>8);
	ChannelFrequencyTuningWorddata[2]=z;
	
	z=(uchar)(y>>0);
	ChannelFrequencyTuningWorddata[3]=z;
	
}

// update the data; the channel enable bits need no IO update
void IO_update(void)   
{
	IO_update_0;
	Delay(12);
	IO_update_1;
	Delay(24);
	IO_update_0;
}


//communication
void WriteToAD9959ViaSpi(uchar RegisterAddress, uchar NumberofRegisters, uchar *RegisterData,uchar temp) 
{
	uchar	ControlValue = 0;
	uchar		ValueToWrite = 0;
	uchar	RegisterIndex = 0;
	uchar	i = 0;

	//ControlValue is 8-bit data
	ControlValue = RegisterAddress;

	SCLK_0;
	CS_0;	 //bring CS low
	
	//write the control word
	for(i=0; i<8; i++)
	{
		SCLK_0;
		if(0x80 == (ControlValue & 0x80))
		{
			SDIO0_1;	  //Send one to SDIO0pin
		}
		else
		{
			SDIO0_0;	  //Send zero to SDIO0pin
		}
		SCLK_1;
		ControlValue <<= 1;	//Rotate data
	}
	SCLK_0;
	
	//write the data
	for (RegisterIndex=0; RegisterIndex<NumberofRegisters; RegisterIndex++)
	{
		ValueToWrite = RegisterData[RegisterIndex];
		for (i=0; i<8; i++)
		{
			SCLK_0;
			if(0x80 == (ValueToWrite & 0x80))
			{
				SDIO0_1;	  //Send one to SDIO0pin
			}
			else
			{
				SDIO0_0;	  //Send zero to SDIO0pin
			}
			SCLK_1;
			ValueToWrite <<= 1;	//Rotate data
		}
		SCLK_0;		
	}	
	if(temp==1)
	  {
	  IO_update();
	  }	
  CS_1;	//bring CS high again
}

//set the phase offset word
void WrPhaseOffsetTuningWorddata(double f,uchar *ChannelPhaseOffsetTuningWorddata)
{
	unsigned char z;
	
	long int y;
	double x;					
	x=16384.0/360;	//phase offset word calculation
	f=f*x;                      
	y=(long int)f;				//type cast
	
	z=(uchar)(y>>8);     //cast the 8-bit part of the long integer to 8-bit char
	ChannelPhaseOffsetTuningWorddata[0]=z;
	
	z=(uchar)(y>>0);
	ChannelPhaseOffsetTuningWorddata[1]=z;
	
// 	ChannelPhaseOffsetTuningWorddata[2]=0x00; // add these two lines at the next change, then adjust the array; if a phase sweep cannot cover 360 degrees,
// 	ChannelPhaseOffsetTuningWorddata[3]=0x00; // the cause may be the array allocation in this calculation
	
}

void WrAmplitudeTuningWorddata(double f,uchar *ChannelAmplitudeTuningWorddata) // rising and falling amplitude steps for amplitude sweep
																																								//note the calculation differs from the frequency one
{
	unsigned char z;
	
	unsigned long int y;
	double x;					
	x=1024.0/1024;	//amplitude word calculation
	f=f*x;                      
	y=(unsigned long int)f;				//type cast
	
	z=(uchar)(y>>2);     //cast the 8-bit part of the long integer to 8-bit char
	ChannelAmplitudeTuningWorddata[0]= z ;
	z=(uchar)(y<<6);		// take the low 2 bits
	ChannelAmplitudeTuningWorddata[1] = (z & 0xC0);
	ChannelAmplitudeTuningWorddata[2] = 0x00;
	ChannelAmplitudeTuningWorddata[3] = 0x00;

/* 
	z=(uchar)(y>>8);
	ChannelAmplitudeTuningWorddata[2]=z;
	
	z=(uchar)(y>>0);
	ChannelAmplitudeTuningWorddata[3]=z;
 */
}


void WrAmplitudeTuningWorddata1(double f,uchar *ChannelAmplitudeTuningWorddata,uchar *ASRAmplituteWordata) // set the output amplitude
																																								//note the calculation differs from the frequency one
{ 
	unsigned char z;
	
	unsigned long int y;
	double x;					
	x=1024.0/1024;	//amplitude word calculation
	f=f*x*2.1;                      
	y=(unsigned long int)f;				//type cast
	
	ASRAmplituteWordata[0] = ChannelAmplitudeTuningWorddata[0] ;
// 	ASRAmplituteWordata[1] = ChannelAmplitudeTuningWorddata[1] ;
// 	ASRAmplituteWordata[2] = ChannelAmplitudeTuningWorddata[2] ;
	
	
	z=(uchar)(y>>8);     //cast the 8-bit part of the long integer to 8-bit char
	ChannelAmplitudeTuningWorddata[1] = (ChannelAmplitudeTuningWorddata[1] & 0xfc );
	ASRAmplituteWordata[1] = (ChannelAmplitudeTuningWorddata[1] | z );
	z=(uchar)(y<<0);		
	ASRAmplituteWordata[2] = z;
	

}







