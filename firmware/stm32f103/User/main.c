//-----------------------------------------------------------------
// Description: 
//		STM32 program template for Keil uVision4
// Author:    OpenSourceSDRLab
// Start date: 2017-07
// End date:   2017-07
// Modified:
// Version:    V1.0
//   - V1.0: initial template
// Tools: STM32 core board, ST-Link/V2
// Notes: (1) The AD9959 has 3 modes: single-tone, modulation and linear sweep.
//          (2) Timer 1 generates 4 square waves of adjustable frequency (PE4, PE5, PE6, PE7) for single-tone and linear sweep modes; set the frequencies as needed.
//          (3) Timer 2 generates 4 synchronous square waves for modulation mode: f = 12000000/CCR4_Val (see _TIM_TimeBase_H for CCR4_Val); the four channel frequencies are always in a 2x ratio
//          (4) See the program below for the wiring of each mode.
//          (5) Wiring between the AD9959 and the STM32 board:
                    //Port C macros
/*
									 SCLK       PC0
									 CSB        PC1
									 IO_UP  		PC2
									 SD0        PC3
									 P0         PC4
									 P1         PC5
									 P2         PC6
									 P3         PC7

									//Port A macros
									 SD1        PA8
									 SD2        PA9
									 SD3        PA10
									 PW_D       PA11
									 RST	      PA12
*/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Includes
//-----------------------------------------------------------------
#include <stm32f10x.h>
#include <Delay.h>
#include "PeripheralInit.h"
#include "AD9959.h"
#include "AD9959_Outset.h"
#include "TIM_TimeBase.h"
#include "LED.h"
#include "key.h"
#include "CharLCD.h"

//-----------------------------------------------------------------
// Main program
//-----------------------------------------------------------------
int main(void)

{
	PeripheralInit();                               //initialisation
	GPIO_AD9959_Configuration();                    //initialise the AD9959 GPIOs
	WrCLcdC(0x06);
	WrCLcdC(0x01);						      // clear display
	while (1)
	{ 
		u8  Key_Count = 0;
// 		u8 Key_Value1 = 0,Key_Value2 = 0,Key_Value3 = 0,Key_Value4 = 0,Key_Value=0;
		u8 Key_Value1 = 0,Key_Value=0;
	
		Key_Value1=Key_Scan();
// 		Key_Value2=Key_Scan();
			WrCLcdC(0x01);	        				//clear the display
			Key_Value1=0;
			WriteString(1, 1,"   Select Mode      ");
			WriteString(2, 1,"k1:S k2:M k3:L   ");
			while (1)												
			{ 	
				Key_Value=Key_Scan();
    	  Delay_1ms(5);
			  while(Key_Value==1)                          		//K1: enter single-tone mode
		    { 
					Key_Value1=0;
					WriteString(1, 1,"SINGLE-TONE MODE      ");
					WriteString(2, 1,"Please press K1      ");
					while(1)
					{
						Key_Value1=0;
						Key_Value1=Key_Scan();
						if(Key_Value1==1)          //single-tone output, full scale by default, about 890 mV peak-to-peak, four channels at once
						{                          //f from 25 kHz to 200 MHz
							Key_Count ++;
							switch (Key_Count)
							{
								case  1 :	{                          				
														AD9959_Init();
									          AD9959_enablechannel0(); 				//enable channel 0
														AD9959_Setwavefrequency(1000000);     			
                            AD9959_enablechannel1(); 				//enable channel 1				
                            AD9959_Setwavefrequency(1000000);
                            AD9959_enablechannel2(); 				//enable channel 2
														AD9959_Setwavefrequency(1000000);     			
                            AD9959_enablechannel3(); 				//enable channel 3					
                            AD9959_Setwavefrequency(1000000);     																					
														WriteString(2, 1,"single frequency");
													} break;
								case  2	: {																					//output with adjustable phase
														AD9959_Init();
//									          AllChannl_init();
									          AD9959_enablechannel0(); 				//enable channel 0
														AD9959_Setwavephase(2000000,0);			   
                            AD9959_enablechannel1(); 				//enable channel 1
														AD9959_Setwavephase(2000000,90);		
                            AD9959_enablechannel2(); 				//enable channel 2
														AD9959_Setwavephase(2000000,0);			   
                            AD9959_enablechannel3(); 				//enable channel 3
														AD9959_Setwavephase(2000000,180);			    																		
														WriteString(2, 1,"  Phase custom  ");
													} break;
								case  3 : {
														AD9959_Init();												 //adjustable frequency with user-defined amplitude
									          //AllChannl_init();
									          AD9959_enablechannel0(); 				//enable channel 0
														AD9959_Setwaveamplitute(4000000,300);     				
									          AD9959_enablechannel1(); 				//enable channel 1
									          AD9959_Setwaveamplitute(4000000,300);     				
									          AD9959_enablechannel2(); 				//enable channel 2
														AD9959_Setwaveamplitute(4000000,300);     			
									          AD9959_enablechannel3(); 				//enable channel 3
									          AD9959_Setwaveamplitute(4000000,300);     				
														WriteString(2, 1,"    amplitute   ");
														Key_Count=0;
													} break;											
							}						
						}				
					}
		    }	
			  while(Key_Value==2)                           //K2: enter modulation mode
		    { 
					Key_Value1=0;
					WriteString(1, 1,"MODULA MODE k1:2");
					WriteString(2, 1," k2:4 k3:8 k4:16");
					while(1)
					{
						Key_Value1=0;
						Key_Value1=Key_Scan();
						if(Key_Value1==1)        //2-level (P0-PE4, P1-PE5, P2-PE6, P3-PE7), four channels at once
						{ 
							Key_Count ++;
							switch (Key_Count)
							{
								case  1 :	{                          //2-level FM output 
									          WriteString(1, 1,"MODULA MODE     ");
									          WriteString(2, 1,"      FM(2)       ");
														AD9959_Init();
									          AD9959_enablechannel0(); 				//enable channel 0    
														AD9959_SetFremodulation2(200000,500000);  
									          AD9959_enablechannel1(); 				//enable channel 1    
                            AD9959_SetFremodulation2(200000,500000);     													
														AD9959_enablechannel2(); 				//enable channel 2   
														AD9959_SetFremodulation2(200000,500000);  
									          AD9959_enablechannel3(); 				//enable channel 3   
                            AD9959_SetFremodulation2(200000,500000);  
													} break;
								case  2	: {														 //2-level PM output 
									          //a2:;
									          WriteString(1, 1,"MODULA MODE     ");
							           		WriteString(2, 1,"      PM(2)       ");
														AD9959_Init();
														AD9959_enablechannel0(); 				//enable channel 0   
									          AD9959_SetPhamodulation2(200000,180,90);			   //use a higher frequency, about 5 kHz 			
														AD9959_enablechannel1(); 				//enable channel 1    
														AD9959_SetPhamodulation2(200000,180,90);			   //use a higher frequency, about 5 kHz 				
                            AD9959_enablechannel2(); 				//enable channel 2    
									          AD9959_SetPhamodulation2(200000,180,90);			   //use a higher frequency, about 5 kHz 			
														AD9959_enablechannel3(); 				//enable channel 3   
														AD9959_SetPhamodulation2(200000,180,90);			   //use a higher frequency, about 5 kHz 															
													} break;
								case  3 : {																 //2-level AM output 
									          WriteString(1, 1,"MODULA MODE     ");
									          WriteString(2, 1,"      AM(2)       ");
														AD9959_Init();
									          AD9959_enablechannel0(); 			//enable channel 0   
														AD9959_SetAM2(50000000);     
                            AD9959_enablechannel1(); 			//enable channel 1   					
                            AD9959_SetAM2(50000000);     
									          AD9959_enablechannel2(); 			//enable channel 2    
														AD9959_SetAM2(50000000);     
                            AD9959_enablechannel3(); 			//enable channel 3    		
                            AD9959_SetAM2(50000000);     
                            Key_Count=0;									
													} break;																					
							}						
						}	
						if(Key_Value1==2)       //4-level (PA0-P0 PA1-P1 PA2-P2 PA3-P3), at most two channels: CH0+CH1 or CH2+CH3 here (comment out code to view the waveforms)
						{ 
							Key_Count ++;
							switch (Key_Count)
							{
								case  1 :	{               //4-level FM output  
									          WriteString(1, 1,"MODULA MODE     ");
									          WriteString(2, 1,"      FM(4)      ");
														AD9959_Init();
									          AD9959_enablechannel0(); 				//enable channel 0   
													  AD9959_SetFremodulation4(1000000,500000,250000,120000);  
                            AD9959_enablechannel1(); 				//enable channel 1   
													  AD9959_SetFremodulation4(1000000,500000,250000,120000);  
//                            AD9959_enablechannel2(); 				// enable channel 2  
//													  AD9959_SetFremodulation42(1000000,500000,250000,120000); 
//                            AD9959_enablechannel3(); 				// enable channel 3   
//													  AD9959_SetFremodulation42(1000000,500000,250000,120000);  																	
													} break;
								case  2	: {											//4-level PM output 
									          WriteString(1, 1,"MODULA MODE     ");
									          WriteString(2, 1,"      PM(4)     ");
														AD9959_Init();
									          AD9959_enablechannel0(); 			//enable channel 0   
												    AD9959_SetPhamodulation4(10000000,90,180,270,90);	        
									          AD9959_enablechannel1(); 				//enable channel 1   
												    AD9959_SetPhamodulation4(10000000,90,180,270,90);	       
//														AD9959_enablechannel2(); 			// enable channel 2   
//												    AD9959_SetPhamodulation42(10000000,90,180,270,90);	       
//									          AD9959_enablechannel3(); 				// enable channel 3   
//												    AD9959_SetPhamodulation42(10000000,90,180,270,90);	       								
													} break;
								case  3 : {												//4-level AM output 
									          WriteString(1, 1,"MODULA MODE     ");
							          		WriteString(2, 1,"      AM(4)     ");
														AD9959_Init();
									          AD9959_enablechannel0(); 				//enable channel 0   
													  AD9959_SetAM4(2000000);    				
									          AD9959_enablechannel1(); 			  //enable channel 1  
													  AD9959_SetAM4(2000000);    				
//									          AD9959_enablechannel2(); 				// enable channel 2   
//													  AD9959_SetAM42(2000000);    				 
//									          AD9959_enablechannel3(); 			  // enable channel 3   
//													  AD9959_SetAM42(2000000);    				
									          Key_Count=0;														
													} break;		              
							}						
						}	
						if(Key_Value1==3)         //8-level (PA0-P0 PA1-P1 PA2-P2), one channel: first output
						{ 
							Key_Count ++;
							switch (Key_Count)
							{
								case  1 :	{                   //8-level FM output 
									          WriteString(1, 1,"MODULA MODE     ");
									          WriteString(2, 1,"      FM(8)      ");
														AD9959_Init();
									          AD9959_enablechannel0(); 			//enable channel 0   
														AD9959_SetFremodulation80(8000000,4000000,2000000,1000000,500000,250000,120000,60000);
//                            AD9959_enablechannel1(); 				// enable channel 1  
//                            AD9959_SetFremodulation81(8000000,4000000,2000000,1000000,500000,250000,120000,60000); 
//                            AD9959_enablechannel2(); 				// enable channel 2   
//														AD9959_SetFremodulation82(8000000,4000000,2000000,1000000,500000,250000,120000,60000);
//                            AD9959_enablechannel3(); 				// enable channel 3   
//                            AD9959_SetFremodulation83(8000000,4000000,2000000,1000000,500000,250000,120000,60000); 							
                          } break;
								case  2	: {											//8-level PM output 
									          WriteString(1, 1,"MODULA MODE     ");
									          WriteString(2, 1,"      PM(8)     ");
														AD9959_Init();
									          AD9959_enablechannel0(); 				//enable channel 0   
													  AD9959_SetPhamodulation80(10000000,90,180,270,90,60,90,180,270);	     
//	                          AD9959_enablechannel1(); 			// enable channel 1   
//									          AD9959_SetPhamodulation81(10000000,90,180,270,90,60,90,180,270);	    
//                            AD9959_enablechannel2(); 				// enable channel 2   
//													  AD9959_SetPhamodulation82(10000000,90,180,270,90,60,90,180,270);	      
//	                          AD9959_enablechannel3(); 				// enable channel 3   
//									          AD9959_SetPhamodulation83(10000000,90,180,270,90,60,90,180,270);	     							
													} break;
								case  3 : {												//8-level AM output 
									          WriteString(1, 1,"MODULA MODE     ");
							          		WriteString(2, 1,"      AM(8)     ");
														AD9959_Init();
									          AD9959_enablechannel0(); 				//enable channel 0   
													  AD9959_SetAM80(2000000);    	                  										
//                            AD9959_enablechannel1(); 				// enable channel 1  	
//                            AD9959_SetAM81(2000000);    	                
//									          AD9959_enablechannel2(); 				// enable channel 2   
//													  AD9959_SetAM82(2000000);    	                 												
//                            AD9959_enablechannel3(); 			  // enable channel 3   
//                            AD9959_SetAM83(2000000);    	                 
                            Key_Count=0;																				
                          } break;																													
							}						
						}
       			if(Key_Value1==4)   //16-level (PA0-P0 PA1-P1 PA2-P2 PA3-P3), one channel: first output
						{ 
							Key_Count ++;
							switch (Key_Count)
							{
								case  1 :	{                          //16-level FM output 
									          WriteString(1, 1,"MODULA MODE     ");
									          WriteString(2, 1,"      FM(16)      ");
														AD9959_Init();
									          AD9959_enablechannel0(); 				//enable channel 0   
														AD9959_SetFremodulation160(8000000,6000000,5000000,4000000,2000000,1000000,800000,500000,250000,200000,120000,100000,80000,60000,30000,20000);
//									          AD9959_enablechannel1(); 				// enable channel 1  
//                            AD9959_SetFremodulation161(8000000,6000000,5000000,4000000,2000000,1000000,800000,500000,250000,200000,120000,100000,80000,60000,30000,20000);	
//                            AD9959_enablechannel2(); 				// enable channel 2   
//														AD9959_SetFremodulation162(8000000,6000000,5000000,4000000,2000000,1000000,800000,500000,250000,200000,120000,100000,80000,60000,30000,20000);
//									          AD9959_enablechannel3(); 				// enable channel 3   
//                            AD9959_SetFremodulation163(8000000,6000000,5000000,4000000,2000000,1000000,800000,500000,250000,200000,120000,100000,80000,60000,30000,20000);												
													} break;
								case  2	: {											//16-level PM output 
									          WriteString(1, 1,"MODULA MODE     ");
									          WriteString(2, 1,"      PM(16)     ");
														AD9959_Init();
													  AD9959_enablechannel0(); 				//enable channel 0   
									          AD9959_SetPhamodulation160(10000000,90,180,270,90,60,90,180,270,90,180,270,90,60,90,180,270);
//													  AD9959_enablechannel1(); 				// enable channel 1   
//									          AD9959_SetPhamodulation161(10000000,90,180,270,90,60,90,180,270,90,180,270,90,60,90,180,270);	
//                            AD9959_enablechannel2(); 				// enable channel 2   
//									          AD9959_SetPhamodulation162(10000000,90,180,270,90,60,90,180,270,90,180,270,90,60,90,180,270);
//													  AD9959_enablechannel3(); 				// enable channel 3   
//									          AD9959_SetPhamodulation163(10000000,90,180,270,90,60,90,180,270,90,180,270,90,60,90,180,270);								
                          } break;
								case  3 : {												//16-level AM output 
									          WriteString(1, 1,"MODULA MODE     ");
							          		WriteString(2, 1,"      AM(16)     ");
														AD9959_Init();
									          AD9959_enablechannel0(); 				//enable channel 0 
												    AD9959_SetAM160(2000000);    				
//                            AD9959_enablechannel1(); 				// enable channel 1   				 
//                            AD9959_SetAM161(2000000);    				
//									          AD9959_enablechannel2(); 				// enable channel 2   
//												    AD9959_SetAM162(2000000);    				
//                            AD9959_enablechannel3(); 			  // enable channel 3 			 
//                            AD9959_SetAM163(2000000);    				
                            Key_Count=0;													
                          } break;										
							}						
						}
						
					}
		    }
			  while(Key_Value==3) 											//K3: enter linear sweep mode (P0-PE4, P1-PE5, P2-PE6, P3-PE7), four channels at once; P0-P3 may also be wired to PA0-PA3
		    { 
					Key_Value1=0;
					WriteString(1, 1,"LINEAR SWEEP MODE      ");
					WriteString(2, 1,"Please press K1      ");
					while(1)
					{
						Key_Value1=0;
						Key_Value1=Key_Scan();
						if(Key_Value1==1)
						{ 
							Key_Count ++;
// 						WriteString(2, 1,"                 ");	
							switch (Key_Count)
							{
								case  1 :	{                         		 			   		 //frequency sweep mode
														AD9959_Init();
									          AD9959_enablechannel0(); 				//enable channel 0   
														AD9959_Frequency_Sweep(500000,50000000,100,100);    
                            AD9959_enablechannel1(); 				//enable channel 1   
                            AD9959_Frequency_Sweep(500000,50000000,100,100);  
                            AD9959_enablechannel2(); 				//enable channel 2   
														AD9959_Frequency_Sweep(500000,50000000,100,100);    
                            AD9959_enablechannel3(); 				//enable channel 3   
                            AD9959_Frequency_Sweep(500000,50000000,100,100);    									
														WriteString(2, 1,"Frequency Sweep ");
													} break;
								case  2	: {
														AD9959_Init();              						//phase sweep mode
									          AD9959_enablechannel0(); 				//enable channel 0   
														AD9959_Phase_Sweep(0,360,10,10,10000000);			
                            AD9959_enablechannel1(); 			  //enable channel 1   
														AD9959_Phase_Sweep(0,360,10,10,10000000);					
                            AD9959_enablechannel2(); 				//enable channel 2   
														AD9959_Phase_Sweep(0,360,10,10,10000000);			
                            AD9959_enablechannel3(); 				//enable channel 3   
														AD9959_Phase_Sweep(0,360,10,10,10000000);																
														WriteString(2, 1,"   Phase Sweep  ");
													} break;
								case  3 : {                                          //amplitude sweep mode
														AD9959_Init();
									          AD9959_enablechannel0(); 			  //enable channel 0   
														AD9959_Amplitute_Sweep(1023,10,10,1000000);  	
									          AD9959_enablechannel1(); 				//enable channel 1   
														AD9959_Amplitute_Sweep(1023,10,10,1000000); 	
                            AD9959_enablechannel2(); 				//enable channel 2   
														AD9959_Amplitute_Sweep(1023,10,10,1000000);  
									          AD9959_enablechannel3(); 				//enable channel 3   
														AD9959_Amplitute_Sweep(1023,10,10,1000000);  								
														WriteString(2, 1,"Amplitute Sweep ");
									          Key_Count=0;
													} break;												
							}			
						}
					}
		    }							
			}								
	}
}
//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------


