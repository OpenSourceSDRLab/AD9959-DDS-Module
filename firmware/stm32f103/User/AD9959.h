#ifndef _AD9959_H
#define _AD9959_H

#define uchar unsigned char
#define uint unsigned int 


//AD9959 I/O control bus

//Port C macros
#define SCLK_1 (GPIO_SetBits(GPIOC,GPIO_Pin_0)) 
#define SCLK_0 (GPIO_ResetBits(GPIOC,GPIO_Pin_0)) 

#define CS_1 (GPIO_SetBits(GPIOC,GPIO_Pin_1))
#define CS_0 (GPIO_ResetBits(GPIOC,GPIO_Pin_1))

#define IO_update_1 (GPIO_SetBits(GPIOC,GPIO_Pin_2)) 
#define IO_update_0 (GPIO_ResetBits(GPIOC,GPIO_Pin_2)) 

#define SDIO0_1 (GPIO_SetBits(GPIOC,GPIO_Pin_3))
#define SDIO0_0 (GPIO_ResetBits(GPIOC,GPIO_Pin_3))

#define PS0_1 (GPIO_SetBits(GPIOC,GPIO_Pin_4)) 
#define PS0_0 (GPIO_ResetBits(GPIOC,GPIO_Pin_4)) 

#define PS1_1 (GPIO_SetBits(GPIOC,GPIO_Pin_5))
#define PS1_0 (GPIO_ResetBits(GPIOC,GPIO_Pin_5))

#define PS2_1 (GPIO_SetBits(GPIOC,GPIO_Pin_6))	
#define PS2_0 (GPIO_ResetBits(GPIOC,GPIO_Pin_6))	

#define PS3_1 (GPIO_SetBits(GPIOC,GPIO_Pin_7))
#define PS3_0 (GPIO_ResetBits(GPIOC,GPIO_Pin_7))

//Port A macros
#define SDIO1_1 (GPIO_SetBits(GPIOA,GPIO_Pin_8))
#define SDIO1_0 (GPIO_ResetBits(GPIOA,GPIO_Pin_8))

#define SDIO2_1  (GPIO_SetBits(GPIOA,GPIO_Pin_9))
#define SDIO2_0 (GPIO_ResetBits(GPIOA,GPIO_Pin_9))

#define SDIO3_1  (GPIO_SetBits(GPIOA,GPIO_Pin_10))		
#define SDIO3_0 (GPIO_ResetBits(GPIOA,GPIO_Pin_10))	

#define PWR_1  (GPIO_SetBits(GPIOA,GPIO_Pin_11))
#define PWR_0 (GPIO_ResetBits(GPIOA,GPIO_Pin_11))

#define Reset_1  (GPIO_SetBits(GPIOA,GPIO_Pin_12))
#define Reset_0 (GPIO_ResetBits(GPIOA,GPIO_Pin_12))


//-----------------------------------------------------------------
// External function declarations
//-----------------------------------------------------------------
extern void GPIO_AD9959_Configuration(void)  ;//I/O port configuration
extern void AD9959_Init(void);  //reset
extern void WrFrequencyTuningWorddata(double f,uchar *ChannelFrequencyTuningWorddata);
extern void IO_update(void)  ;
extern void WriteToAD9959ViaSpi(uchar RegisterAddress, uchar NumberofRegisters, uchar *RegisterData,uchar temp) ;
extern void WrPhaseOffsetTuningWorddata(double f,uchar *ChannelPhaseOffsetTuningWorddata);
extern void WrAmplitudeTuningWorddata(double f,uchar *ChannelAmplitudeTuningWorddata);//note the calculation differs from the frequency one
extern void WrAmplitudeTuningWorddata1(double f,uchar *ChannelAmplitudeTuningWorddata,uchar *ASRAmplituteWordata);

#endif
