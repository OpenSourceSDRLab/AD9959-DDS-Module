//-----------------------------------------------------------------
// Description:
//     AD9959 DDS module
// Author:    OpenSourceSDRLab
// Start date: 2017-07-3
// End date:   2017-0-
// Modified:
// Version:    V1.0 
// Tools:      8051 development board;
//					 1602 character LCD module (LCM); push-button module
// Notes: (1) The LCD1602 shows the selected AD9959 operating mode
//				   (2) The program is larger than 8 KB
//           (3) PW_D tied to ground
// 							 AD9959_P0		-> P2^7;//
// 							 AD9959_P1		-> P2^6;
// 							 AD9959_P2 		-> P2^4;//
// 							 AD9959_P3 	  -> P2^2;
// 							 AD9959_IO_UD -> P2^1;//
// 							 AD9959_NC	  -> P2^0;
// 							 AD9959_SCLK  -> P1^2;//
// 							 AD9959_CS 		-> P1^3;
// 							 AD9959_SD0 	-> P1^4;//
// 							 AD9959_SD1 	-> P1^5;
// 							 AD9959_SD2 	-> P1^6;//
// 							 AD9959_SD3		-> P1^7;
// 							 AD9959_RST 	-> P3^2;//
//           (5) System clock used for debugging: Fsysclk = 11.0592 MHz.
//           (6) Key functions:
//           			First press: K1 selects channels (default: all four, CH1, CH2, CH3, CH4)
//           			Second press: K1 single-tone mode; K2 modulation mode; K3 sweep mode;
//           			Single-tone mode: K1 cycles frequency, phase, amplitude
//           			Modulation mode: K1 cycles 2FSK, 2PSK, 2ASK (default: CH1, CH2, CH3, CH4)
//           								  K2 cycles 4FSK, 4PSK, 4ASK (default: two channels, CH3 and CH4)
//           								  K3 cycles 8FSK, 8PSK, 8ASK (default: CH3)
//           								  K4 cycles 16FSK, 16PSK, 16ASK (default: CH3)
//           			Sweep mode: K1 cycles frequency, phase and amplitude sweeps
//-----------------------------------------------------------------





//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <reg52.h>
#include "LCD1602.h"
// #include "delay.h"
#include "ad9959.h"
#include "key.h"

//-----------------------------------------------------------------------------
// Global variables
//-----------------------------------------------------------------------------
uchar num,tt;

//-----------------------------------------------------------------
// Function declarations
//-----------------------------------------------------------------
void TIME_Init();



//-----------------------------------------------------------------------------
// Bit definitions
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------
// Main program
//-----------------------------------------------------------------
void main()
{
	uchar  Key_Count = 0;
	uchar Key_Value1 = 0,Key_Value2 = 0,Key_Value3 = 0,Key_Value4 = 0,Key_Value=0;
	LCD_Init();
	TIME_Init();
	LCDWrite_com(0x80);
	LCDWrite_word("AD9959_DDS CH1-4");
	LCDWrite_com(0x80+0x40);
	LCDWrite_word(" K1: continue   ");
	while(1)
	{
		Key_Value1=KEY_Scan();
		while (Key_Value1==1)
		{ 
			LCDWrite_com(0x80);
			LCDWrite_word("   Choose CH1   ");
			LCDWrite_com(0x80+0x40);
			LCDWrite_word("K1:S K2:M K3:SW ");
			while (1)												
			{ 	
				Delay_ms(5);
				Key_Value=KEY_Scan();
			  while(Key_Value==1)                          		//K1: enter single-tone mode
		    { 
					LCDWrite_com(0x80);
					LCDWrite_word("SINGLE-TONE MODE");
					LCDWrite_com(0x80+0x40);
					LCDWrite_word("K1: Choose F,P,A");
					while(1)
					{
						Key_Value1=KEY_Scan();
						if(Key_Value1==1)          //single-tone output, full scale by default, about 890 mV peak-to-peak, four channels at once
						{                          //f from 25 kHz to 200 MHz
							Key_Count ++;
							switch (Key_Count)
							{
								case  1 :	{                          				
														AD9959_Init();
									          AD9959_ENCH1(); 				//enable channel 1
														AD9959_SetFre(200000);     			
														AD9959_ENCH2(); 				//enable channel 2				
														AD9959_SetFre(200000);
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SetFre(200000);     			
														AD9959_ENCH4(); 				//enable channel 4				
														AD9959_SetFre(200000);
														LCDWrite_com(0x80+0x40);
														LCDWrite_word("single frequency");
													} break;
													
								case  2	: {																					//output with adjustable phase
														AD9959_Init();
									          AD9959_ENCH1(); 				//enable channel 1
														AD9959_SetPha(100000000,0);     			
														AD9959_ENCH2(); 				//enable channel 2
														AD9959_SetPha(100000000,90);	
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SetPha(100000000,0);     			
														AD9959_ENCH4(); 				//enable channel 4				
														AD9959_SetPha(100000000,90);
														LCDWrite_com(0x80+0x40);
														LCDWrite_word("  Phase custom  ");
													} break;
													
								case  3 : {																						//output with adjustable amplitude
														AD9959_Init();
									          AD9959_ENCH1(); 				//enable channel 1
														AD9959_SetAmp(100000000,300);     			
														AD9959_ENCH2(); 				//enable channel 2				
														AD9959_SetAmp(100000000,600);     				//maximum output 430 mV
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SetAmp(100000000,300);     			
														AD9959_ENCH4(); 				//enable channel 4				
														AD9959_SetAmp(100000000,600);     				//maximum output 430 mV
														LCDWrite_com(0x80+0x40);
														LCDWrite_word("    amplitute   ");
														Key_Count=0;
													} break;											
							}						
						}				
					}
		    }	
			  while(Key_Value==2)                           //K2: enter modulation mode
		    { 
					LCDWrite_com(0x80);
					LCDWrite_word("MODULA MODE k1:2");
					LCDWrite_com(0x80+0x40);
					LCDWrite_word(" k2:4 k3:8 k4:16");
					while(1)
					{
						Key_Value1=KEY_Scan();
						if(Key_Value1==1)        //2-level, four channels at once // level (0/1) on P0 selects one of 2 frequencies on CH1 // P1 does the same for CH2
						{ 																					    //P2 does the same for CH3 // P3 does the same for CH4
							Key_Count ++;
							switch (Key_Count)
							{
								case  1 :	{                          //2-level FM output 
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
									          LCDWrite_word("      FM(2)     ");
														AD9959_Init();
									          AD9959_ENCH1(); 				//enable channel 0							
														AD9959_SetFreMod2(100000000,30000000);     	
														AD9959_ENCH2(); 				//enable channel 1							
														AD9959_SetFreMod2(100000000,60000000);     			//maximum output 430 mV 
														AD9959_ENCH3(); 				//enable channel 0							
														AD9959_SetFreMod2(100000000,30000000);     			
														AD9959_ENCH4(); 				//enable channel 1							
														AD9959_SetFreMod2(100000000,60000000);     			//maximum output 430 mV 
													} break;
								case  2	: {														 //2-level PM output 
									          //a2:;
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
							           		LCDWrite_word("      PM(2)     ");
														AD9959_Init();
									          AD9959_ENCH1(); 				//enable channel 1
														AD9959_SetPhaMod2(100000000,0,180);     			
														AD9959_ENCH2(); 				//enable channel 2				
														AD9959_SetPhaMod2(100000000,0,180);     				//maximum output 430 mV 	
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SetPhaMod2(100000000,0,180);     			
														AD9959_ENCH4(); 				//enable channel 4				
														AD9959_SetPhaMod2(100000000,0,180); 
													} break;
								case  3 : {																 //2-level AM output 
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
									          LCDWrite_word("      AM(2)     ");
														AD9959_Init();
									          AD9959_ENCH1(); 				//enable channel 1
														AD9959_SetAmpMod2(100000000,300,500);     			
														AD9959_ENCH2(); 				//enable channel 2				
														AD9959_SetAmpMod2(100000000,100,600);     				//maximum output 430 mV   
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SetAmpMod2(100000000,300,500);     			
														AD9959_ENCH4(); 				//enable channel 4			
														AD9959_SetAmpMod2(100000000,100,600);     	
                            Key_Count=0;									
													} break;																					
							}						
						}	
						if(Key_Value1==2)       //4-level, at most two channels; CH3 and CH4 here (comment out code to view the waveforms)
						{ 											//// select CH3 and CH4 for 4-level modulation (change FR1[14:12] to pick channels); P0,P1 control CH3; P2,P3 control CH4
							Key_Count ++;
							switch (Key_Count)
							{
								case  1 :	{ //4-level FM output  
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
									          LCDWrite_word("      FM(4)     ");
														AD9959_Init();
// 									          AD9959_ENCH1(); 				//enable channel 1		
// 														AD9959_SetFreMod4(100000000,50000000,10000000,5000000);     			
// 														AD9959_ENCH2(); 				//enable channel 2				
// 														AD9959_SetFreMod4(1000000,5000000,10000000,50000000);  		
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SetFreMod4(100000000,50000000,10000000,5000000);     			
														AD9959_ENCH4(); 				//enable channel 4				
														AD9959_SetFreMod4(1000000,5000000,10000000,50000000);  	
													} break;
								case  2	: {											//4-level PM output 
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
									          LCDWrite_word("      PM(4)     ");
														AD9959_Init();
// 									          AD9959_ENCH1(); 				//enable channel 1
// 														AD9959_SetPhaMod4(100000000,0,90,180,270);     			
// 														AD9959_ENCH2(); 				//enable channel 2				
// 														AD9959_SetPhaMod4(100000000,270,180,90,0); 	 
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SetPhaMod4(100000000,0,90,180,270);     			
														AD9959_ENCH4(); 				//enable channel 4				
														AD9959_SetPhaMod4(100000000,270,180,90,0); 	
													} break;
								case  3 : {												//4-level AM output 
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
							          		LCDWrite_word("      AM(4)     ");
														AD9959_Init();
// 									          AD9959_ENCH1(); 				//enable channel 1
// 														AD9959_SetAmpMod4(100000000,100,200,300,500);     			
// 														AD9959_ENCH2(); 				//enable channel 2				
// 														AD9959_SetAmpMod4(100000000,600,500,400,300);  				
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SetAmpMod4(100000000,100,200,300,500);     			
														AD9959_ENCH4(); 				//enable channel 4				
														AD9959_SetAmpMod4(100000000,600,500,400,300);  	
									          Key_Count=0;														
													} break;		              
							}						
						}	
						if(Key_Value1==3)         //8-level, one channel; CH3 here // select CH3 (change FR1[14:12]) for 8-level modulation, controlled by P0,P1,P2
						{ 
							Key_Count ++;
							switch (Key_Count)
							{
								case  1 :	{  //8-level FM output 	
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
									          LCDWrite_word("      FM(8)      ");
														AD9959_Init();
// 									          AD9959_ENCH1(); 				//enable channel 1
// 														AD9959_SetFreMod8();     			
// 														AD9959_ENCH2(); 				//enable channel 2				
// 														AD9959_SetFreMod8();  
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SetFreMod8();     			
// 														AD9959_ENCH4(); 				//enable channel 4				
// 														AD9959_SetFreMod8();  
                         } break;
													
								case  2	: {											//8-level PM output 
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
									          LCDWrite_word("      PM(8)     ");
														AD9959_Init();
// 									          AD9959_ENCH1(); 				//enable channel 1
// 														AD9959_SetPhaMod8(5000000);     			
// 														AD9959_ENCH2(); 				//enable channel 2				
// 														AD9959_SetPhaMod8(1000000);  
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SetPhaMod8(5000000);     			
// 														AD9959_ENCH4(); 				//enable channel 4			
// 														AD9959_SetPhaMod8(1000000);
													} break;
								case  3 : {												//8-level AM output 
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
							          		LCDWrite_word("      AM(8)     ");
														AD9959_Init();
// 									          AD9959_ENCH1(); 				//enable channel 1
// 														AD9959_SetAmpMod8(5000000);     			
// 														AD9959_ENCH2(); 				//enable channel 2				
// 														AD9959_SetAmpMod8(1000000);     
														AD9959_ENCH3(); 				//enable channel 3 
														AD9959_SetAmpMod8(5000000);     			
// 														AD9959_ENCH4(); 				//enable channel 4				
// 														AD9959_SetAmpMod8(1000000); 
                            Key_Count=0;																				
                          } break;																													
							}						
						}
       			if(Key_Value1==4)   //16-level, one channel; CH3 here
						{ 
							Key_Count ++;
							switch (Key_Count)
							{
								case  1 :	{     //16-level FM output 
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
									          LCDWrite_word("      FM(16)    ");
														AD9959_Init();
// 									          AD9959_ENCH1(); 				//enable channel 1
// 														AD9959_SetFreMod16();     				
// 														AD9959_ENCH2(); 				//enable channel 2			
// 														AD9959_SetFreMod16();	          
														AD9959_ENCH3(); 				//enable channel 3 
														AD9959_SetFreMod16();     			  	
// 														AD9959_ENCH4(); 				//enable channel 4			
// 														AD9959_SetFreMod16();			
													} break;
								case  2	: {											//16-level PM output 
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
									          LCDWrite_word("      PM(16)    ");
														AD9959_Init();
// 									          AD9959_ENCH1(); 				//enable channel 1
// 														AD9959_SetPhaMod16(5000000);    			
// 														AD9959_ENCH2(); 				//enable channel 2				
// 														AD9959_SetPhaMod16(1000000);    
														AD9959_ENCH3(); 				//enable channel 3 
														AD9959_SetPhaMod16(5000000);     			
// 														AD9959_ENCH4(); 				//enable channel 4				
// 														AD9959_SetPhaMod16(1000000);     
													} break;
								case  3 : {												//16-level AM output 
														LCDWrite_com(0x80);
									          LCDWrite_word("MODULA MODE     ");
														LCDWrite_com(0x80+0x40);
							          		LCDWrite_word("      AM(16)    ");
														AD9959_Init();
// 									          AD9959_ENCH1(); 				//enable channel 1
// 														AD9959_SetAmpMod16(5000000);    			
// 														AD9959_ENCH2(); 				//enable channel 2				
// 														AD9959_SetAmpMod16(1000000);    
														AD9959_ENCH3(); 				//enable channel 3 
														AD9959_SetAmpMod16(5000000);     			
// 														AD9959_ENCH4(); 				//enable channel 4				
// 														AD9959_SetAmpMod16(1000000); 
                            Key_Count=0;													
                          } break;										
							}						
						}
						
					}
		    }
			  while(Key_Value==3) 											//K3: enter linear sweep mode, four channels at once  
		    { 
					LCDWrite_com(0x80);
					LCDWrite_word("   SWEEP MODE   ");
					LCDWrite_com(0x80+0x40);
					LCDWrite_word("K1: Choose F,P,A");
					while(1)
					{
						Key_Value1=KEY_Scan();
						if(Key_Value1==1)
						{ 
							Key_Count ++;
							switch (Key_Count)
							{
								case  1 :	{                         		 			   		 //frequency sweep mode
 														AD9959_Init();  
									          AD9959_ENCH1(); 				//enable channel 1
														AD9959_SweepFre(100000,50000000,100,100);     			
														AD9959_ENCH2(); 				//enable channel 2				
														AD9959_SweepFre(100000,50000000,100,100);
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SweepFre(100000,50000000,100,100);     			
														AD9959_ENCH4(); 				//enable channel 4				
														AD9959_SweepFre(100000,50000000,100,100);
														LCDWrite_com(0x80+0x40);
														LCDWrite_word("Frequency Sweep ");
													} break;
								case  2	: {
 														AD9959_Init();  
									          AD9959_ENCH1(); 				//enable channel 1
														AD9959_SweepPha(500000,0,350,10,10);     			
														AD9959_ENCH2(); 				//enable channel 2				
														AD9959_SweepPha(500000,0,350,10,10);	
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SweepPha(500000,0,350,10,10);     			
														AD9959_ENCH4(); 				//enable channel 4				
														AD9959_SweepPha(500000,0,350,10,10);	
														LCDWrite_com(0x80+0x40);
														LCDWrite_word("   Phase Sweep  ");
													} break;
								case  3 : {                                          //amplitude sweep mode 
 														AD9959_Init();  
									          AD9959_ENCH1(); 				//enable channel 1
														AD9959_SweepAmp(5000000,10,1023,5,5);     			
														AD9959_ENCH2(); 				//enable channel 2				
														AD9959_SweepAmp(500000,100,1023,10,10);  	
														AD9959_ENCH3(); 				//enable channel 3
														AD9959_SweepAmp(5000000,10,1023,5,5);     			
														AD9959_ENCH4(); 				//enable channel 4				
														AD9959_SweepAmp(500000,100,1023,10,10); 
														LCDWrite_com(0x80+0x40);
														LCDWrite_word("Amplitute Sweep ");
									          Key_Count=0;
													} break;												
							}			
						}
					}
		    }							
			}			
		 }
	 }	
 }		
		
//-----------------------------------------------------------------
// void TIME_Init()
//-----------------------------------------------------------------
//
// Function: initialise timer 0
// Parameters: none
// Returns: none
// Global variables: none
// Calls: none   
// Remarks: 
//     
//-----------------------------------------------------------------		
void TIME_Init()
{
	TMOD=0x01;//set timer 0 to mode 1
	TH0=(65536-50000)/256;
	TL0=(65536-50000)%256;
	EA=1;//enable global interrupts
	ET0=1;//enable the timer 0 interrupt
	TR0=1;//start timer 0
}


//-----------------------------------------------------------------
// void time0() interrupt 1
//-----------------------------------------------------------------
//
// Function: timer 0 interrupt service routine
// Parameters: none
// Returns: none
// Global variables: none
// Calls: none   
// Remarks: 
//     
//-----------------------------------------------------------------	
void time0() interrupt 1
{
	TH0=(65536-50000)/256;
	TL0=(65536-50000)%256;			//reload value (50 ms)
	tt++;
	if(tt == 20)		//1 s elapsed (the period can be changed)
	{
		tt = 0;
		num++;
	}
	if(num > 15)
		num = 0;
	else
	{
		AD9959_P0 = (bit) ((num&0x08)>>3);     //with a 1 s period, the P0 level toggles every 1 s
		AD9959_P1 = (bit) ((num&0x04)>>2);     //with a 1 s period, the P1 level toggles every 2 s
		AD9959_P2 = (bit) ((num&0x02)>>1);     //with a 1 s period, the P2 level toggles every 4 s
		AD9959_P3 = (bit) ((num&0x01)>>0);     //with a 1 s period, the P3 level toggles every 8 s
	}
}

//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------	
	