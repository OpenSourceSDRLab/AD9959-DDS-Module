#include <stm32f10x.h>
#include "Delay.h"
#include "AD9959_Outset.h"
#include "AD9959.h"

//-------- Register address macros ---------------//
#define CSR 0x00               //Channel Select Register
#define FR1 0x01               //Function Register 1
#define FR2 0x02               //Function Register 2
#define CFR 0x03               //Channel Function Register
#define CFTW0 0x04             //Channel Frequency Tuning Word (32 bit)
#define CPOW0 0x05             //Channel Phase Offset Word (14 bit)
#define ACR 0x06               //Amplitude Control Register
#define SRR 0x07               //Linear Sweep Ramp Rate
#define RDW 0x08               //Linear sweep rising delta word
#define FDW 0x09               //Linear sweep falling delta word



#define uchar unsigned char
#define uint unsigned int



	void AD9959_enablechannel0(void)                    //enable channel 0
	{
		uchar ChannelSelectRegisterdata0[1] =  {0x10};   // channel select register, 3-wire transfer, MSB first
																				
	  WriteToAD9959ViaSpi(CSR,1,ChannelSelectRegisterdata0,0); 
	}
	
	void AD9959_enablechannel1(void)                   //enable channel 1
	{
		uchar ChannelSelectRegisterdata1[1] = {0x20};   // channel select register, 3-wire transfer, MSB first 
																								  // SDIO0 data input and SDIO2 data output
		WriteToAD9959ViaSpi(CSR,1,ChannelSelectRegisterdata1,0); 
	}
	void AD9959_enablechannel2(void)                   //enable channel 1
	{
		uchar ChannelSelectRegisterdata2[1] = {0x40};   // channel select register, 3-wire transfer, MSB first 
																								  // SDIO0 data input and SDIO2 data output
		WriteToAD9959ViaSpi(CSR,1,ChannelSelectRegisterdata2,0); 
	}
	void AD9959_enablechannel3(void)                   //enable channel 1
	{
		uchar ChannelSelectRegisterdata3[1] = {0x80};   // channel select register, 3-wire transfer, MSB first 
																									  // SDIO0 data input and SDIO2 data output
		WriteToAD9959ViaSpi(CSR,1,ChannelSelectRegisterdata3,0); 
	}
	
	
	
  void AD9959_Setwavefrequency (double f)  	                       //output a single frequency
 { 
	 uchar ChannelFrequencyTuningWord1data[4];  
   uchar ChannelFunctionRegisterdata[3] = {0x00,0x23,0x35};        //used in single-tone mode, selects the sine function
 	 uchar FunctionRegister1data[3] = {0xD0,0x00,0x00};  
	 
	 		
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register to select the sine/cosine function
																													         //(optional: output also works without writing this register)
																													         //bits 8 and 9 of the register set the output amplitude in four ranges
   WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord1data);   //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord1data,1); //write the frequency tuning word	
 }

  void AD9959_Setwavephase(double f,int p)													//output with programmable phase
 {
	 uchar ChannelPhaseOffsetTuningWorddata[2];
	 uchar ChannelFrequencyTuningWorddata[4];
	 
   uchar ChannelFunctionRegisterdata[3] = {0x00,0x23,0x35};        //used in single-tone mode, selects the sine function
   uchar FunctionRegister1data[3] = {0xD0,0x00,0x00};   
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	  //set function register
	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register to select the sine/cosine function
	 
	 WrPhaseOffsetTuningWorddata(p,ChannelPhaseOffsetTuningWorddata); //set the phase offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWorddata,0); //write the phase offset word
  
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWorddata);  	  //set the frequency tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWorddata,1);		//write the frequency tuning word
	 
	 
 }	
 
  void AD9959_Setwaveamplitute(double f,int a)                     //output with user-defined amplitude
 {
   uchar ChannelFrequencyTuningWorddata[4];
	 uchar ASRAmplituteWordata[3];
	 uchar AmplitudeControldata[3] = {0xff,0x17,0xff};               //set the output amplitude manually
	 uchar ChannelFunctionRegisterdata[3] = {0x00,0x23,0x35};        //used in single-tone mode, selects the sine function
	 
   uchar FunctionRegister1data[3] = {0xD0,0x00,0x00}; 
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register to select the sine/cosine function
	 WrAmplitudeTuningWorddata1(a,AmplitudeControldata,ASRAmplituteWordata) ;
	 WriteToAD9959ViaSpi(ACR,3,ASRAmplituteWordata,0);              //set the output amplitude control mode
	
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWorddata);   //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWorddata,1); //write the frequency tuning word
 }
 //set up 2-level modulation
 //////////////////////////////////////////////////////
  void AD9959_SetFremodulation2(double f1,double f2)
 {  
// 	 u8 a2 = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelFunctionRegisterdata[3] = {0x80,0x23,0x30};        //no RU/RD
	 uchar FunctionRegister1data[3] = {0xD0,0x00,0x00}; 

   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register 	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register

	   //set start frequency S0 (0x0A)

	 WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWord0data);   //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWord0data,0);  //write the frequency tuning word
	 	
	  //set end frequency E0 (0x04)

   WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWord1data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord1data,1);  //write the frequency tuning word

 }

  void AD9959_SetPhamodulation2(double f,int p1,int p2)              //p1 start phase, p2 end phase
 {
// 	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelPhaseOffsetTuningWord0data[2];
	 uchar ChannelPhaseOffsetTuningWord1data[2];
	 
	 uchar ChannelFunctionRegisterdata[3] = {0xc0,0x03,0x34};  					//enable phase modulation (continuous sweep may be enabled)
	 uchar AmplitudeControldata[3] = {0x00,0x03,0xff};									//used for 2-level modulation, maximum output by default
	 uchar FunctionRegister1data[3] = {0xD0,0x00,0x00}; 
// 	 uchar FunctionRegister1data[3] = {0xD0,0x54,0x00};    // select when amplitude RU/RD is needed with 2-level modulation
																																			//P0 modulates frequency, P2 controls amplitude RU/RD
// 	 uchar AmplitudeControldata[3] = {0xff,0x1f,0xff}; 	// enable RU/RD
		 
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 		  //set function register
	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);    			//set channel function register, starting phase modulation
//    WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0);    // only for amplitude RU/RD mode; FR1 must be changed too
	  //set the phase at address 0x05 (CPOW0)

	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWord0data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWord0data,0);	//write the phase offset word
	 //set the phase at address 0x0a (CW1)

	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWord1data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWord1data,0);		//write the phase offset word
	// f=2000000;    // set output frequency
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord1data);    	//convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord1data,1);		//write the frequency tuning word	
 }
 
  void AD9959_SetAM2(double f)
 { 
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelAmplitudeTuningWorddata[4]={0x1f,0x30,0x00,0x00}; //72mV
	 uchar ChannelFunctionRegisterdata[3] = {0x40,0x03,0x30};
	 uchar AmplitudeControldata[3]={0x00,0x03,0xff};  //500mV 
	 uchar FunctionRegister1data[3]={0xD0,0x00,0x00}; 
	
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0); 			 //set channel function register
	
	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0); 						 //set amplitude (S1)
   
   WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWorddata,0);	 // set amplitude (S2)
																																		//set output frequency
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);   	//write the frequency tuning word
   WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);
	 
 }
 
 /////////////////////////////////////////////////////////////////////
 
 //4-level modulation   CH0/1      
 //////////////////////////////////////////////////////////////////////
 void AD9959_SetFremodulation4(double f1,double f2,double f3,double f4)
 {
// 	 u8 a = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelFrequencyTuningWord2data[4];
	 uchar ChannelFrequencyTuningWord3data[4];
	 uchar ChannelFunctionRegisterdata[3] = {0x80,0x23,0x30};        //no RU/RD
	 uchar FunctionRegister1data[3] = {0xD0,0x01,0x00};  	 
  
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register


   WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWord0data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x04,4,ChannelFrequencyTuningWord0data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWord1data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWord1data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f3,ChannelFrequencyTuningWord2data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0B,4,ChannelFrequencyTuningWord2data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f4,ChannelFrequencyTuningWord3data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0C,4,ChannelFrequencyTuningWord3data,1);  //write the frequency tuning word
}
 void AD9959_SetPhamodulation4(double f,int p1,int p2,int p3,int p4)
 {
// 	 u8 b = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord1data[4];
	 uchar ChannelPhaseOffsetTuningWord2data[4];
	 uchar ChannelPhaseOffsetTuningWord3data[4];
	 
	 uchar ChannelFunctionRegisterdata[3] = {0xc0,0x03,0x30};  					//enable phase modulation (continuous sweep may be enabled)
	 uchar AmplitudeControldata[3] = {0x00,0x03,0xff};									//used for 4-level modulation, maximum output by default
	 uchar FunctionRegister1data[3] = {0xD0,0x01,0x00}; 

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 		  //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);    			//set channel function register, starting phase modulation
	 
	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWord0data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWord0data,1);	//write the phase offset word
	
	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWord1data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWord1data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p3,ChannelPhaseOffsetTuningWord2data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0b,4,ChannelPhaseOffsetTuningWord2data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p4,ChannelPhaseOffsetTuningWord3data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0c,4,ChannelPhaseOffsetTuningWord3data,1);		//write the phase offset word
	 f=200000;
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);    	//convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);		//write the frequency tuning word
 }
 void AD9959_SetAM4(double f)
 {
// 	 u8 cn = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar AmplitudeControldata[3]={0x00,0x03,0xff};
	 uchar ChannelAmplitudeTuningWord1data[4]={0xdf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord2data[4]={0x8f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord3data[4]={0x5f,0x30,0x00,0x00};
	 
   uchar ChannelFunctionRegisterdata[3] = {0x40,0x03,0x30};
	 uchar FunctionRegister1data[3]={0xD0,0x01,0x00};

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0); 			 //set channel function register

	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWord1data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0b,4,ChannelAmplitudeTuningWord2data,0);

	 WriteToAD9959ViaSpi(0x0c,4,ChannelAmplitudeTuningWord3data,0);
	 
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);   	//write the frequency tuning word
   WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);
}

/////////////////////////////////////////////////////////////////////////
//  4-level modulation CH2/3    
/////////////////////////////////////////////////////////////////////////

void AD9959_SetFremodulation42(double f1,double f2,double f3,double f4)
 {
// 	 u8 a = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelFrequencyTuningWord2data[4];
	 uchar ChannelFrequencyTuningWord3data[4];
	 uchar ChannelFunctionRegisterdata[3] = {0x80,0x23,0x30};        //no RU/RD
	 uchar FunctionRegister1data[3] = {0xD0,0x51,0x00};  	 
  
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register

   WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWord0data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x04,4,ChannelFrequencyTuningWord0data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWord1data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWord1data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f3,ChannelFrequencyTuningWord2data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0B,4,ChannelFrequencyTuningWord2data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f4,ChannelFrequencyTuningWord3data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0C,4,ChannelFrequencyTuningWord3data,1);  //write the frequency tuning word
 }
 void AD9959_SetPhamodulation42(double f,int p1,int p2,int p3,int p4)
 {
// 	 u8 b = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord1data[4];
	 uchar ChannelPhaseOffsetTuningWord2data[4];
	 uchar ChannelPhaseOffsetTuningWord3data[4];
	 
	 uchar ChannelFunctionRegisterdata[3] = {0xc0,0x03,0x30};  					//enable phase modulation (continuous sweep may be enabled)
	 uchar AmplitudeControldata[3] = {0x00,0x03,0xff};									//used for 4-level modulation, maximum output by default
	 uchar FunctionRegister1data[3] = {0xD0,0x51,0x00}; 

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 		  //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);    			//set channel function register, starting phase modulation

	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWord0data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWord0data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWord1data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWord1data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p3,ChannelPhaseOffsetTuningWord2data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0b,4,ChannelPhaseOffsetTuningWord2data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p4,ChannelPhaseOffsetTuningWord3data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0c,4,ChannelPhaseOffsetTuningWord3data,1);		//write the phase offset word
	 f=200000;
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);    	//convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);		//write the frequency tuning word
 }
 void AD9959_SetAM42(double f)
 {
// 	 u8 cn = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar AmplitudeControldata[3]={0x00,0x03,0xff};
	 uchar ChannelAmplitudeTuningWord1data[4]={0xdf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord2data[4]={0x8f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord3data[4]={0x5f,0x30,0x00,0x00};
	 
   uchar ChannelFunctionRegisterdata[3] = {0x40,0x03,0x30};
	 uchar FunctionRegister1data[3]={0xD0,0x51,0x00};

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0); 			 //set channel function register

	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWord1data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0b,4,ChannelAmplitudeTuningWord2data,0);

	 WriteToAD9959ViaSpi(0x0c,4,ChannelAmplitudeTuningWord3data,0);
	 
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);   	//write the frequency tuning word
   WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);
}

/////////////////////////////////////////////////////////////////////////
//  8-level modulation CH0  
/////////////////////////////////////////////////////////////////////////

void AD9959_SetFremodulation80(double f1,double f2,double f3,double f4,double f5,double f6,double f7,double f8)
{
// 	 u8 a = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelFrequencyTuningWord2data[4];
	 uchar ChannelFrequencyTuningWord3data[4];
	 uchar ChannelFrequencyTuningWord4data[4];
	 uchar ChannelFrequencyTuningWord5data[4];
	 uchar ChannelFrequencyTuningWord6data[4];
	 uchar ChannelFrequencyTuningWord7data[4];
	 uchar ChannelFunctionRegisterdata[3] = {0x80,0x23,0x30};        //no RU/RD
	 uchar FunctionRegister1data[3] = {0xD0,0xc2,0x00};  	 
 
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register

   WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWord0data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x04,4,ChannelFrequencyTuningWord0data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWord1data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWord1data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f3,ChannelFrequencyTuningWord2data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0B,4,ChannelFrequencyTuningWord2data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f4,ChannelFrequencyTuningWord3data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0C,4,ChannelFrequencyTuningWord3data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f5,ChannelFrequencyTuningWord4data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0D,4,ChannelFrequencyTuningWord4data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f6,ChannelFrequencyTuningWord5data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0E,4,ChannelFrequencyTuningWord5data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f7,ChannelFrequencyTuningWord6data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0F,4,ChannelFrequencyTuningWord6data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f8,ChannelFrequencyTuningWord7data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x10,4,ChannelFrequencyTuningWord7data,1);  //write the frequency tuning word
}
void AD9959_SetPhamodulation80(double f,int p1,int p2,int p3,int p4,int p5,int p6,int p7,int p8)
{
// 	 u8 b = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord1data[4];
	 uchar ChannelPhaseOffsetTuningWord2data[4];
	 uchar ChannelPhaseOffsetTuningWord3data[4];
	 uchar ChannelPhaseOffsetTuningWord4data[4];
	 uchar ChannelPhaseOffsetTuningWord5data[4];
	 uchar ChannelPhaseOffsetTuningWord6data[4];
	 uchar ChannelPhaseOffsetTuningWord7data[4];
	 
	 uchar ChannelFunctionRegisterdata[3] = {0xc0,0x03,0x30};  					//enable phase modulation (continuous sweep may be enabled)
	 uchar AmplitudeControldata[3] = {0x00,0x03,0xff};									//used for 8-level modulation, maximum output by default
	 uchar FunctionRegister1data[3] = {0xD0,0xc2,0x00}; 

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 		  //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);    			//set channel function register, starting phase modulation

	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWord0data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWord0data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWord1data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWord1data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p3,ChannelPhaseOffsetTuningWord2data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0b,4,ChannelPhaseOffsetTuningWord2data,1);	//write the phase offset word
	
	 WrPhaseOffsetTuningWorddata(p4,ChannelPhaseOffsetTuningWord3data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0c,4,ChannelPhaseOffsetTuningWord3data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p5,ChannelPhaseOffsetTuningWord4data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0d,4,ChannelPhaseOffsetTuningWord4data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p6,ChannelPhaseOffsetTuningWord5data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0e,4,ChannelPhaseOffsetTuningWord5data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p7,ChannelPhaseOffsetTuningWord6data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0f,4,ChannelPhaseOffsetTuningWord6data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p8,ChannelPhaseOffsetTuningWord7data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x10,4,ChannelPhaseOffsetTuningWord7data,1);		//write the phase offset word
	 f=200000;
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);    	//convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);		//write the frequency tuning word
}
void AD9959_SetAM80(double f)
{
// 	 u8 cn = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	
	 uchar AmplitudeControldata[3]={0x00,0x03,0xff};
	 uchar ChannelAmplitudeTuningWord1data[4]={0xdf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord2data[4]={0xbf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord3data[4]={0x9f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord4data[4]={0x7f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord5data[4]={0x5f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord6data[4]={0x3f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord7data[4]={0x1f,0x30,0x00,0x00};
	 
   uchar ChannelFunctionRegisterdata[3] = {0x40,0x03,0x30};
	 uchar FunctionRegister1data[3]={0xD0,0xc2,0x00};

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0); 			 //set channel function register

	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWord1data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0b,4,ChannelAmplitudeTuningWord2data,0);

	 WriteToAD9959ViaSpi(0x0c,4,ChannelAmplitudeTuningWord3data,0);

	 WriteToAD9959ViaSpi(0x0d,4,ChannelAmplitudeTuningWord4data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0e,4,ChannelAmplitudeTuningWord5data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0f,4,ChannelAmplitudeTuningWord6data,0);

	 WriteToAD9959ViaSpi(0x10,4,ChannelAmplitudeTuningWord7data,0);
	 
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);   	//write the frequency tuning word
   WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);
}
/////////////////////////////////////////////////////////////////////////
//  8-level modulation CH1
/////////////////////////////////////////////////////////////////////////

void AD9959_SetFremodulation81(double f1,double f2,double f3,double f4,double f5,double f6,double f7,double f8)
{
// 	 u8 a = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelFrequencyTuningWord2data[4];
	 uchar ChannelFrequencyTuningWord3data[4];
	 uchar ChannelFrequencyTuningWord4data[4];
	 uchar ChannelFrequencyTuningWord5data[4];
	 uchar ChannelFrequencyTuningWord6data[4];
	 uchar ChannelFrequencyTuningWord7data[4];
	 uchar ChannelFunctionRegisterdata[3] = {0x80,0x23,0x30};        //no RU/RD
	 uchar FunctionRegister1data[3] = {0xD0,0xd2,0x00};  	 
 
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register

   WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWord0data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x04,4,ChannelFrequencyTuningWord0data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWord1data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWord1data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f3,ChannelFrequencyTuningWord2data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0B,4,ChannelFrequencyTuningWord2data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f4,ChannelFrequencyTuningWord3data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0C,4,ChannelFrequencyTuningWord3data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f5,ChannelFrequencyTuningWord4data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0D,4,ChannelFrequencyTuningWord4data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f6,ChannelFrequencyTuningWord5data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0E,4,ChannelFrequencyTuningWord5data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f7,ChannelFrequencyTuningWord6data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0F,4,ChannelFrequencyTuningWord6data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f8,ChannelFrequencyTuningWord7data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x10,4,ChannelFrequencyTuningWord7data,1);  //write the frequency tuning word
}
void AD9959_SetPhamodulation81(double f,int p1,int p2,int p3,int p4,int p5,int p6,int p7,int p8)
{
// 	 u8 b = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord1data[4];
	 uchar ChannelPhaseOffsetTuningWord2data[4];
	 uchar ChannelPhaseOffsetTuningWord3data[4];
	 uchar ChannelPhaseOffsetTuningWord4data[4];
	 uchar ChannelPhaseOffsetTuningWord5data[4];
	 uchar ChannelPhaseOffsetTuningWord6data[4];
	 uchar ChannelPhaseOffsetTuningWord7data[4];
	 
	 uchar ChannelFunctionRegisterdata[3] = {0xc0,0x03,0x30};  					//enable phase modulation (continuous sweep may be enabled)
	 uchar AmplitudeControldata[3] = {0x00,0x03,0xff};									//used for 8-level modulation, maximum output by default
	 uchar FunctionRegister1data[3] = {0xD0,0xd2,0x00}; 

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 		  //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);    			//set channel function register, starting phase modulation

	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWord0data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWord0data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWord1data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWord1data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p3,ChannelPhaseOffsetTuningWord2data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0b,4,ChannelPhaseOffsetTuningWord2data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p4,ChannelPhaseOffsetTuningWord3data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0c,4,ChannelPhaseOffsetTuningWord3data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p5,ChannelPhaseOffsetTuningWord4data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0d,4,ChannelPhaseOffsetTuningWord4data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p6,ChannelPhaseOffsetTuningWord5data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0e,4,ChannelPhaseOffsetTuningWord5data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p7,ChannelPhaseOffsetTuningWord6data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0f,4,ChannelPhaseOffsetTuningWord6data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p8,ChannelPhaseOffsetTuningWord7data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x10,4,ChannelPhaseOffsetTuningWord7data,1);		//write the phase offset word
	 f=200000;
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);    	//convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);		//write the frequency tuning word
}
void AD9959_SetAM81(double f)
{
// 	 u8 cn = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	
	 uchar AmplitudeControldata[3]={0x00,0x03,0xff};
	 uchar ChannelAmplitudeTuningWord1data[4]={0xdf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord2data[4]={0xbf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord3data[4]={0x9f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord4data[4]={0x7f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord5data[4]={0x5f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord6data[4]={0x3f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord7data[4]={0x1f,0x30,0x00,0x00};
	 
   uchar ChannelFunctionRegisterdata[3] = {0x40,0x03,0x30};
	 uchar FunctionRegister1data[3]={0xD0,0xd2,0x00};

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0); 			 //set channel function register
	 
	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWord1data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0b,4,ChannelAmplitudeTuningWord2data,0);

	 WriteToAD9959ViaSpi(0x0c,4,ChannelAmplitudeTuningWord3data,0);

	 WriteToAD9959ViaSpi(0x0d,4,ChannelAmplitudeTuningWord4data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0e,4,ChannelAmplitudeTuningWord5data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0f,4,ChannelAmplitudeTuningWord6data,0);

	 WriteToAD9959ViaSpi(0x10,4,ChannelAmplitudeTuningWord7data,0);
	 
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);   	//write the frequency tuning word
   WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);
}
/////////////////////////////////////////////////////////////////////////
//  8-level modulation CH2    
/////////////////////////////////////////////////////////////////////////

void AD9959_SetFremodulation82(double f1,double f2,double f3,double f4,double f5,double f6,double f7,double f8)
{
// 	 u8 a = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelFrequencyTuningWord2data[4];
	 uchar ChannelFrequencyTuningWord3data[4];
	 uchar ChannelFrequencyTuningWord4data[4];
	 uchar ChannelFrequencyTuningWord5data[4];
	 uchar ChannelFrequencyTuningWord6data[4];
	 uchar ChannelFrequencyTuningWord7data[4];
	 uchar ChannelFunctionRegisterdata[3] = {0x80,0x23,0x30};        //no RU/RD
	 uchar FunctionRegister1data[3] = {0xD0,0xe2,0x00};  	 
 
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register

   WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWord0data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x04,4,ChannelFrequencyTuningWord0data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWord1data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWord1data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f3,ChannelFrequencyTuningWord2data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0B,4,ChannelFrequencyTuningWord2data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f4,ChannelFrequencyTuningWord3data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0C,4,ChannelFrequencyTuningWord3data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f5,ChannelFrequencyTuningWord4data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0D,4,ChannelFrequencyTuningWord4data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f6,ChannelFrequencyTuningWord5data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0E,4,ChannelFrequencyTuningWord5data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f7,ChannelFrequencyTuningWord6data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0F,4,ChannelFrequencyTuningWord6data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f8,ChannelFrequencyTuningWord7data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x10,4,ChannelFrequencyTuningWord7data,1);  //write the frequency tuning word
}
void AD9959_SetPhamodulation82(double f,int p1,int p2,int p3,int p4,int p5,int p6,int p7,int p8)
{
// 	 u8 b = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord1data[4];
	 uchar ChannelPhaseOffsetTuningWord2data[4];
	 uchar ChannelPhaseOffsetTuningWord3data[4];
	 uchar ChannelPhaseOffsetTuningWord4data[4];
	 uchar ChannelPhaseOffsetTuningWord5data[4];
	 uchar ChannelPhaseOffsetTuningWord6data[4];
	 uchar ChannelPhaseOffsetTuningWord7data[4];
	 
	 uchar ChannelFunctionRegisterdata[3] = {0xc0,0x03,0x30};  					//enable phase modulation (continuous sweep may be enabled)
	 uchar AmplitudeControldata[3] = {0x00,0x03,0xff};									//used for 8-level modulation, maximum output by default
	 uchar FunctionRegister1data[3] = {0xD0,0xe2,0x00}; 

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 		  //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);    			//set channel function register, starting phase modulation

	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWord0data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWord0data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWord1data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWord1data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p3,ChannelPhaseOffsetTuningWord2data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0b,4,ChannelPhaseOffsetTuningWord2data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p4,ChannelPhaseOffsetTuningWord3data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0c,4,ChannelPhaseOffsetTuningWord3data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p5,ChannelPhaseOffsetTuningWord4data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0d,4,ChannelPhaseOffsetTuningWord4data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p6,ChannelPhaseOffsetTuningWord5data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0e,4,ChannelPhaseOffsetTuningWord5data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p7,ChannelPhaseOffsetTuningWord6data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0f,4,ChannelPhaseOffsetTuningWord6data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p8,ChannelPhaseOffsetTuningWord7data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x10,4,ChannelPhaseOffsetTuningWord7data,1);		//write the phase offset word
	 f=200000;
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);    	//convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);		//write the frequency tuning word
}
void AD9959_SetAM82(double f)
{
// 	 u8 cn = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	
	 uchar AmplitudeControldata[3]={0x00,0x03,0xff};
	 uchar ChannelAmplitudeTuningWord1data[4]={0xdf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord2data[4]={0xbf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord3data[4]={0x9f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord4data[4]={0x7f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord5data[4]={0x5f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord6data[4]={0x3f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord7data[4]={0x1f,0x30,0x00,0x00};
	 
   uchar ChannelFunctionRegisterdata[3] = {0x40,0x03,0x30};
	 uchar FunctionRegister1data[3]={0xD0,0xe2,0x00};

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0); 			 //set channel function register

	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWord1data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0b,4,ChannelAmplitudeTuningWord2data,0);

	 WriteToAD9959ViaSpi(0x0c,4,ChannelAmplitudeTuningWord3data,0);

	 WriteToAD9959ViaSpi(0x0d,4,ChannelAmplitudeTuningWord4data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0e,4,ChannelAmplitudeTuningWord5data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0f,4,ChannelAmplitudeTuningWord6data,0);

	 WriteToAD9959ViaSpi(0x10,4,ChannelAmplitudeTuningWord7data,0);
	 
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);   	//write the frequency tuning word
   WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);
}

/////////////////////////////////////////////////////////////////////////
//  8-level modulation CH3    
/////////////////////////////////////////////////////////////////////////

void AD9959_SetFremodulation83(double f1,double f2,double f3,double f4,double f5,double f6,double f7,double f8)
{
// 	 u8 a = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelFrequencyTuningWord2data[4];
	 uchar ChannelFrequencyTuningWord3data[4];
	 uchar ChannelFrequencyTuningWord4data[4];
	 uchar ChannelFrequencyTuningWord5data[4];
	 uchar ChannelFrequencyTuningWord6data[4];
	 uchar ChannelFrequencyTuningWord7data[4];
	 uchar ChannelFunctionRegisterdata[3] = {0x80,0x23,0x30};        //no RU/RD
	 uchar FunctionRegister1data[3] = {0xD0,0xf2,0x00};  	 

   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register

   WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWord0data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x04,4,ChannelFrequencyTuningWord0data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWord1data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWord1data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f3,ChannelFrequencyTuningWord2data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0B,4,ChannelFrequencyTuningWord2data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f4,ChannelFrequencyTuningWord3data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0C,4,ChannelFrequencyTuningWord3data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f5,ChannelFrequencyTuningWord4data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0D,4,ChannelFrequencyTuningWord4data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f6,ChannelFrequencyTuningWord5data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0E,4,ChannelFrequencyTuningWord5data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f7,ChannelFrequencyTuningWord6data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0F,4,ChannelFrequencyTuningWord6data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f8,ChannelFrequencyTuningWord7data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x10,4,ChannelFrequencyTuningWord7data,1);  //write the frequency tuning word
}
void AD9959_SetPhamodulation83(double f,int p1,int p2,int p3,int p4,int p5,int p6,int p7,int p8)
{
// 	 u8 b = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord1data[4];
	 uchar ChannelPhaseOffsetTuningWord2data[4];
	 uchar ChannelPhaseOffsetTuningWord3data[4];
	 uchar ChannelPhaseOffsetTuningWord4data[4];
	 uchar ChannelPhaseOffsetTuningWord5data[4];
	 uchar ChannelPhaseOffsetTuningWord6data[4];
	 uchar ChannelPhaseOffsetTuningWord7data[4];
	 
	 uchar ChannelFunctionRegisterdata[3] = {0xc0,0x03,0x30};  					//enable phase modulation (continuous sweep may be enabled)
	 uchar AmplitudeControldata[3] = {0x00,0x03,0xff};									//used for 8-level modulation, maximum output by default
	 uchar FunctionRegister1data[3] = {0xD0,0xf2,0x00}; 

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 		  //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);    			//set channel function register, starting phase modulation

	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWord0data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWord0data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWord1data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWord1data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p3,ChannelPhaseOffsetTuningWord2data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0b,4,ChannelPhaseOffsetTuningWord2data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p4,ChannelPhaseOffsetTuningWord3data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0c,4,ChannelPhaseOffsetTuningWord3data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p5,ChannelPhaseOffsetTuningWord4data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0d,4,ChannelPhaseOffsetTuningWord4data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p6,ChannelPhaseOffsetTuningWord5data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0e,4,ChannelPhaseOffsetTuningWord5data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p7,ChannelPhaseOffsetTuningWord6data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0f,4,ChannelPhaseOffsetTuningWord6data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p8,ChannelPhaseOffsetTuningWord7data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x10,4,ChannelPhaseOffsetTuningWord7data,1);		//write the phase offset word
	 f=200000;
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);    	//convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);		//write the frequency tuning word
}
void AD9959_SetAM83(double f)
{
// 	 u8 cn = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	
	 uchar AmplitudeControldata[3]={0x00,0x03,0xff};
	 uchar ChannelAmplitudeTuningWord1data[4]={0xdf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord2data[4]={0xbf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord3data[4]={0x9f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord4data[4]={0x7f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord5data[4]={0x5f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord6data[4]={0x3f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord7data[4]={0x1f,0x30,0x00,0x00};
	 
   uchar ChannelFunctionRegisterdata[3] = {0x40,0x03,0x30};
	 uchar FunctionRegister1data[3]={0xD0,0xf2,0x00};

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0); 			 //set channel function register

	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWord1data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0b,4,ChannelAmplitudeTuningWord2data,0);

	 WriteToAD9959ViaSpi(0x0c,4,ChannelAmplitudeTuningWord3data,0);

	 WriteToAD9959ViaSpi(0x0d,4,ChannelAmplitudeTuningWord4data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0e,4,ChannelAmplitudeTuningWord5data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0f,4,ChannelAmplitudeTuningWord6data,0);

	 WriteToAD9959ViaSpi(0x10,4,ChannelAmplitudeTuningWord7data,0);
	 
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);   	//write the frequency tuning word
   WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);
}


/////////////////////////////////////////////////////////////////////////
//  16-level modulation CH0   
/////////////////////////////////////////////////////////////////////////
void AD9959_SetFremodulation160(double f1,double f2,double f3,double f4,double f5,double f6,double f7,double f8,double f9,double f10,double f11,double f12,double f13,double f14,double f15,double f16)
{
// 	 u8 a = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelFrequencyTuningWord2data[4];
	 uchar ChannelFrequencyTuningWord3data[4];
	 uchar ChannelFrequencyTuningWord4data[4];
	 uchar ChannelFrequencyTuningWord5data[4];
	 uchar ChannelFrequencyTuningWord6data[4];
	 uchar ChannelFrequencyTuningWord7data[4];
	 uchar ChannelFrequencyTuningWord8data[4];
	 uchar ChannelFrequencyTuningWord9data[4];
	 uchar ChannelFrequencyTuningWord10data[4];
	 uchar ChannelFrequencyTuningWord11data[4];
	 uchar ChannelFrequencyTuningWord12data[4];
	 uchar ChannelFrequencyTuningWord13data[4];
	 uchar ChannelFrequencyTuningWord14data[4];
	 uchar ChannelFrequencyTuningWord15data[4];
	 uchar ChannelFunctionRegisterdata[3] = {0x80,0x23,0x30};        //no RU/RD
	 uchar FunctionRegister1data[3] = {0xD0,0xc3,0x00};  	 
  
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register

   WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWord0data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x04,4,ChannelFrequencyTuningWord0data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWord1data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWord1data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f3,ChannelFrequencyTuningWord2data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0B,4,ChannelFrequencyTuningWord2data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f4,ChannelFrequencyTuningWord3data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0C,4,ChannelFrequencyTuningWord3data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f5,ChannelFrequencyTuningWord4data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0D,4,ChannelFrequencyTuningWord4data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f6,ChannelFrequencyTuningWord5data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0E,4,ChannelFrequencyTuningWord5data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f7,ChannelFrequencyTuningWord6data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0F,4,ChannelFrequencyTuningWord6data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f8,ChannelFrequencyTuningWord7data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x10,4,ChannelFrequencyTuningWord7data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f9,ChannelFrequencyTuningWord8data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x11,4,ChannelFrequencyTuningWord8data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f10,ChannelFrequencyTuningWord9data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x12,4,ChannelFrequencyTuningWord9data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f11,ChannelFrequencyTuningWord10data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x13,4,ChannelFrequencyTuningWord10data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f12,ChannelFrequencyTuningWord11data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x14,4,ChannelFrequencyTuningWord11data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f13,ChannelFrequencyTuningWord12data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x15,4,ChannelFrequencyTuningWord12data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f14,ChannelFrequencyTuningWord13data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x16,4,ChannelFrequencyTuningWord13data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f15,ChannelFrequencyTuningWord14data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x017,4,ChannelFrequencyTuningWord14data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f16,ChannelFrequencyTuningWord15data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x18,4,ChannelFrequencyTuningWord15data,1);  //write the frequency tuning word
}
void AD9959_SetPhamodulation160(double f,int p1,int p2,int p3,int p4,int p5,int p6,int p7,int p8,int p9,int p10,int p11,int p12,int p13,int p14,int p15,int p16)
{
// 	 u8 b = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord1data[4];
	 uchar ChannelPhaseOffsetTuningWord2data[4];
	 uchar ChannelPhaseOffsetTuningWord3data[4];
	 uchar ChannelPhaseOffsetTuningWord4data[4];
	 uchar ChannelPhaseOffsetTuningWord5data[4];
	 uchar ChannelPhaseOffsetTuningWord6data[4];
	 uchar ChannelPhaseOffsetTuningWord7data[4];
	 uchar ChannelPhaseOffsetTuningWord8data[4];
	 uchar ChannelPhaseOffsetTuningWord9data[4];
	 uchar ChannelPhaseOffsetTuningWord10data[4];
	 uchar ChannelPhaseOffsetTuningWord11data[4];
	 uchar ChannelPhaseOffsetTuningWord12data[4];
	 uchar ChannelPhaseOffsetTuningWord13data[4];
	 uchar ChannelPhaseOffsetTuningWord14data[4];
	 uchar ChannelPhaseOffsetTuningWord15data[4];
	 
	 uchar ChannelFunctionRegisterdata[3] = {0xc0,0x03,0x30};  					//enable phase modulation (continuous sweep may be enabled)
	 uchar AmplitudeControldata[3] = {0x00,0x03,0xff};									//used for 16-level modulation, maximum output by default
	 uchar FunctionRegister1data[3] = {0xD0,0xc3,0x00}; 

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 		  //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);    			//set channel function register, starting phase modulation

	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWord0data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWord0data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWord1data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWord1data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p3,ChannelPhaseOffsetTuningWord2data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0b,4,ChannelPhaseOffsetTuningWord2data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p4,ChannelPhaseOffsetTuningWord3data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0c,4,ChannelPhaseOffsetTuningWord3data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p5,ChannelPhaseOffsetTuningWord4data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0d,4,ChannelPhaseOffsetTuningWord4data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p6,ChannelPhaseOffsetTuningWord5data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0e,4,ChannelPhaseOffsetTuningWord5data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p7,ChannelPhaseOffsetTuningWord6data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0f,4,ChannelPhaseOffsetTuningWord6data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p8,ChannelPhaseOffsetTuningWord7data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x10,4,ChannelPhaseOffsetTuningWord7data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p9,ChannelPhaseOffsetTuningWord8data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x11,4,ChannelPhaseOffsetTuningWord8data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p10,ChannelPhaseOffsetTuningWord9data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x12,4,ChannelPhaseOffsetTuningWord9data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p11,ChannelPhaseOffsetTuningWord10data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x13,4,ChannelPhaseOffsetTuningWord10data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p12,ChannelPhaseOffsetTuningWord11data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x14,4,ChannelPhaseOffsetTuningWord11data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p13,ChannelPhaseOffsetTuningWord12data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x15,4,ChannelPhaseOffsetTuningWord12data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p14,ChannelPhaseOffsetTuningWord13data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x16,4,ChannelPhaseOffsetTuningWord13data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p15,ChannelPhaseOffsetTuningWord14data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x17,4,ChannelPhaseOffsetTuningWord14data,1);	//write the phase offset word
	
	 WrPhaseOffsetTuningWorddata(p16,ChannelPhaseOffsetTuningWord15data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x18,4,ChannelPhaseOffsetTuningWord15data,1);		//write the phase offset word
	 
	 f=200000;
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);    	//convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);		//write the frequency tuning word
}
void AD9959_SetAM160(double f)
{
// 	 u8 cn = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	
	 uchar AmplitudeControldata[3]={0x00,0x03,0xff};
	 uchar ChannelAmplitudeTuningWord1data[4]={0xef,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord2data[4]={0xdf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord3data[4]={0xcf,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord4data[4]={0xbf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord5data[4]={0xaf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord6data[4]={0x9f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord7data[4]={0x8f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord8data[4]={0x7f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord9data[4]={0x6f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord10data[4]={0x5f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord11data[4]={0x4f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord12data[4]={0x3f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord13data[4]={0x2f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord14data[4]={0x1f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord15data[4]={0x0f,0x30,0x00,0x00};
   uchar ChannelFunctionRegisterdata[3] = {0x40,0x03,0x30};
	 uchar FunctionRegister1data[3]={0xD0,0xc3,0x00};

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0); 			 //set channel function register

	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWord1data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0b,4,ChannelAmplitudeTuningWord2data,0);

	 WriteToAD9959ViaSpi(0x0c,4,ChannelAmplitudeTuningWord3data,0);

	 WriteToAD9959ViaSpi(0x0d,4,ChannelAmplitudeTuningWord4data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0e,4,ChannelAmplitudeTuningWord5data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0f,4,ChannelAmplitudeTuningWord6data,0);

	 WriteToAD9959ViaSpi(0x10,4,ChannelAmplitudeTuningWord7data,0);

	 WriteToAD9959ViaSpi(0x11,4,ChannelAmplitudeTuningWord8data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x12,4,ChannelAmplitudeTuningWord9data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x13,4,ChannelAmplitudeTuningWord10data,0);

	 WriteToAD9959ViaSpi(0x14,4,ChannelAmplitudeTuningWord11data,0);

	 WriteToAD9959ViaSpi(0x15,4,ChannelAmplitudeTuningWord12data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x16,4,ChannelAmplitudeTuningWord13data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x17,4,ChannelAmplitudeTuningWord14data,0);

	 WriteToAD9959ViaSpi(0x18,4,ChannelAmplitudeTuningWord15data,0);
	 
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);   	//write the frequency tuning word
   WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);
}
/////////////////////////////////////////////////////////////////////////
//  16-level modulation CH1  
/////////////////////////////////////////////////////////////////////////
void AD9959_SetFremodulation161(double f1,double f2,double f3,double f4,double f5,double f6,double f7,double f8,double f9,double f10,double f11,double f12,double f13,double f14,double f15,double f16)
{
// 	 u8 a = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelFrequencyTuningWord2data[4];
	 uchar ChannelFrequencyTuningWord3data[4];
	 uchar ChannelFrequencyTuningWord4data[4];
	 uchar ChannelFrequencyTuningWord5data[4];
	 uchar ChannelFrequencyTuningWord6data[4];
	 uchar ChannelFrequencyTuningWord7data[4];
	 uchar ChannelFrequencyTuningWord8data[4];
	 uchar ChannelFrequencyTuningWord9data[4];
	 uchar ChannelFrequencyTuningWord10data[4];
	 uchar ChannelFrequencyTuningWord11data[4];
	 uchar ChannelFrequencyTuningWord12data[4];
	 uchar ChannelFrequencyTuningWord13data[4];
	 uchar ChannelFrequencyTuningWord14data[4];
	 uchar ChannelFrequencyTuningWord15data[4];
	 uchar ChannelFunctionRegisterdata[3] = {0x80,0x23,0x30};        //no RU/RD
	 uchar FunctionRegister1data[3] = {0xD0,0xd3,0x00};  	 
 
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register

   WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWord0data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x04,4,ChannelFrequencyTuningWord0data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWord1data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWord1data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f3,ChannelFrequencyTuningWord2data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0B,4,ChannelFrequencyTuningWord2data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f4,ChannelFrequencyTuningWord3data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0C,4,ChannelFrequencyTuningWord3data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f5,ChannelFrequencyTuningWord4data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0D,4,ChannelFrequencyTuningWord4data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f6,ChannelFrequencyTuningWord5data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0E,4,ChannelFrequencyTuningWord5data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f7,ChannelFrequencyTuningWord6data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0F,4,ChannelFrequencyTuningWord6data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f8,ChannelFrequencyTuningWord7data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x10,4,ChannelFrequencyTuningWord7data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f9,ChannelFrequencyTuningWord8data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x11,4,ChannelFrequencyTuningWord8data,0);  //write the frequency tuning word
	 
	 WrFrequencyTuningWorddata(f10,ChannelFrequencyTuningWord9data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x12,4,ChannelFrequencyTuningWord9data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f11,ChannelFrequencyTuningWord10data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x13,4,ChannelFrequencyTuningWord10data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f12,ChannelFrequencyTuningWord11data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x14,4,ChannelFrequencyTuningWord11data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f13,ChannelFrequencyTuningWord12data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x15,4,ChannelFrequencyTuningWord12data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f14,ChannelFrequencyTuningWord13data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x16,4,ChannelFrequencyTuningWord13data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f15,ChannelFrequencyTuningWord14data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x017,4,ChannelFrequencyTuningWord14data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f16,ChannelFrequencyTuningWord15data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x18,4,ChannelFrequencyTuningWord15data,1);  //write the frequency tuning word
}
void AD9959_SetPhamodulation161(double f,int p1,int p2,int p3,int p4,int p5,int p6,int p7,int p8,int p9,int p10,int p11,int p12,int p13,int p14,int p15,int p16)
{
// 	 u8 b = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord1data[4];
	 uchar ChannelPhaseOffsetTuningWord2data[4];
	 uchar ChannelPhaseOffsetTuningWord3data[4];
	 uchar ChannelPhaseOffsetTuningWord4data[4];
	 uchar ChannelPhaseOffsetTuningWord5data[4];
	 uchar ChannelPhaseOffsetTuningWord6data[4];
	 uchar ChannelPhaseOffsetTuningWord7data[4];
	 uchar ChannelPhaseOffsetTuningWord8data[4];
	 uchar ChannelPhaseOffsetTuningWord9data[4];
	 uchar ChannelPhaseOffsetTuningWord10data[4];
	 uchar ChannelPhaseOffsetTuningWord11data[4];
	 uchar ChannelPhaseOffsetTuningWord12data[4];
	 uchar ChannelPhaseOffsetTuningWord13data[4];
	 uchar ChannelPhaseOffsetTuningWord14data[4];
	 uchar ChannelPhaseOffsetTuningWord15data[4];
	 
	 uchar ChannelFunctionRegisterdata[3] = {0xc0,0x03,0x30};  					//enable phase modulation (continuous sweep may be enabled)
	 uchar AmplitudeControldata[3] = {0x00,0x03,0xff};									//used for 16-level modulation, maximum output by default
	 uchar FunctionRegister1data[3] = {0xD0,0xd3,0x00}; 

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 		  //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);    			//set channel function register, starting phase modulation

	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWord0data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWord0data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWord1data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWord1data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p3,ChannelPhaseOffsetTuningWord2data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0b,4,ChannelPhaseOffsetTuningWord2data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p4,ChannelPhaseOffsetTuningWord3data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0c,4,ChannelPhaseOffsetTuningWord3data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p5,ChannelPhaseOffsetTuningWord4data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0d,4,ChannelPhaseOffsetTuningWord4data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p6,ChannelPhaseOffsetTuningWord5data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0e,4,ChannelPhaseOffsetTuningWord5data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p7,ChannelPhaseOffsetTuningWord6data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0f,4,ChannelPhaseOffsetTuningWord6data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p8,ChannelPhaseOffsetTuningWord7data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x10,4,ChannelPhaseOffsetTuningWord7data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p9,ChannelPhaseOffsetTuningWord8data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x11,4,ChannelPhaseOffsetTuningWord8data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p10,ChannelPhaseOffsetTuningWord9data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x12,4,ChannelPhaseOffsetTuningWord9data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p11,ChannelPhaseOffsetTuningWord10data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x13,4,ChannelPhaseOffsetTuningWord10data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p12,ChannelPhaseOffsetTuningWord11data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x14,4,ChannelPhaseOffsetTuningWord11data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p13,ChannelPhaseOffsetTuningWord12data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x15,4,ChannelPhaseOffsetTuningWord12data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p14,ChannelPhaseOffsetTuningWord13data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x16,4,ChannelPhaseOffsetTuningWord13data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p15,ChannelPhaseOffsetTuningWord14data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x17,4,ChannelPhaseOffsetTuningWord14data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p16,ChannelPhaseOffsetTuningWord15data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x18,4,ChannelPhaseOffsetTuningWord15data,1);		//write the phase offset word
	 
	 f=200000;
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);    	//convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);		//write the frequency tuning word
}
void AD9959_SetAM161(double f)
{
// 	 u8 cn = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	
	 uchar AmplitudeControldata[3]={0x00,0x03,0xff};
	 uchar ChannelAmplitudeTuningWord1data[4]={0xef,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord2data[4]={0xdf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord3data[4]={0xcf,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord4data[4]={0xbf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord5data[4]={0xaf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord6data[4]={0x9f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord7data[4]={0x8f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord8data[4]={0x7f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord9data[4]={0x6f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord10data[4]={0x5f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord11data[4]={0x4f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord12data[4]={0x3f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord13data[4]={0x2f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord14data[4]={0x1f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord15data[4]={0x0f,0x30,0x00,0x00};
   uchar ChannelFunctionRegisterdata[3] = {0x40,0x03,0x30};
	 uchar FunctionRegister1data[3]={0xD0,0xd3,0x00};

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0); 			 //set channel function register

	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWord1data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0b,4,ChannelAmplitudeTuningWord2data,0);

	 WriteToAD9959ViaSpi(0x0c,4,ChannelAmplitudeTuningWord3data,0);

	 WriteToAD9959ViaSpi(0x0d,4,ChannelAmplitudeTuningWord4data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0e,4,ChannelAmplitudeTuningWord5data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0f,4,ChannelAmplitudeTuningWord6data,0);

	 WriteToAD9959ViaSpi(0x10,4,ChannelAmplitudeTuningWord7data,0);

	 WriteToAD9959ViaSpi(0x11,4,ChannelAmplitudeTuningWord8data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x12,4,ChannelAmplitudeTuningWord9data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x13,4,ChannelAmplitudeTuningWord10data,0);

	 WriteToAD9959ViaSpi(0x14,4,ChannelAmplitudeTuningWord11data,0);

	 WriteToAD9959ViaSpi(0x15,4,ChannelAmplitudeTuningWord12data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x16,4,ChannelAmplitudeTuningWord13data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x17,4,ChannelAmplitudeTuningWord14data,0);

	 WriteToAD9959ViaSpi(0x18,4,ChannelAmplitudeTuningWord15data,0);
	 
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);   	//write the frequency tuning word
   WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);
}

/////////////////////////////////////////////////////////////////////////
//  16-level modulation CH2 
/////////////////////////////////////////////////////////////////////////
void AD9959_SetFremodulation162(double f1,double f2,double f3,double f4,double f5,double f6,double f7,double f8,double f9,double f10,double f11,double f12,double f13,double f14,double f15,double f16)
{
// 	 u8 a = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelFrequencyTuningWord2data[4];
	 uchar ChannelFrequencyTuningWord3data[4];
	 uchar ChannelFrequencyTuningWord4data[4];
	 uchar ChannelFrequencyTuningWord5data[4];
	 uchar ChannelFrequencyTuningWord6data[4];
	 uchar ChannelFrequencyTuningWord7data[4];
	 uchar ChannelFrequencyTuningWord8data[4];
	 uchar ChannelFrequencyTuningWord9data[4];
	 uchar ChannelFrequencyTuningWord10data[4];
	 uchar ChannelFrequencyTuningWord11data[4];
	 uchar ChannelFrequencyTuningWord12data[4];
	 uchar ChannelFrequencyTuningWord13data[4];
	 uchar ChannelFrequencyTuningWord14data[4];
	 uchar ChannelFrequencyTuningWord15data[4];
	 uchar ChannelFunctionRegisterdata[3] = {0x80,0x23,0x30};        //no RU/RD
	 uchar FunctionRegister1data[3] = {0xD0,0xe3,0x00};  	 
  
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register

   WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWord0data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x04,4,ChannelFrequencyTuningWord0data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWord1data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWord1data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f3,ChannelFrequencyTuningWord2data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0B,4,ChannelFrequencyTuningWord2data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f4,ChannelFrequencyTuningWord3data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0C,4,ChannelFrequencyTuningWord3data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f5,ChannelFrequencyTuningWord4data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0D,4,ChannelFrequencyTuningWord4data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f6,ChannelFrequencyTuningWord5data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0E,4,ChannelFrequencyTuningWord5data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f7,ChannelFrequencyTuningWord6data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0F,4,ChannelFrequencyTuningWord6data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f8,ChannelFrequencyTuningWord7data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x10,4,ChannelFrequencyTuningWord7data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f9,ChannelFrequencyTuningWord8data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x11,4,ChannelFrequencyTuningWord8data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f10,ChannelFrequencyTuningWord9data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x12,4,ChannelFrequencyTuningWord9data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f11,ChannelFrequencyTuningWord10data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x13,4,ChannelFrequencyTuningWord10data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f12,ChannelFrequencyTuningWord11data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x14,4,ChannelFrequencyTuningWord11data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f13,ChannelFrequencyTuningWord12data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x15,4,ChannelFrequencyTuningWord12data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f14,ChannelFrequencyTuningWord13data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x16,4,ChannelFrequencyTuningWord13data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f15,ChannelFrequencyTuningWord14data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x017,4,ChannelFrequencyTuningWord14data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f16,ChannelFrequencyTuningWord15data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x18,4,ChannelFrequencyTuningWord15data,1);  //write the frequency tuning word
}
void AD9959_SetPhamodulation162(double f,int p1,int p2,int p3,int p4,int p5,int p6,int p7,int p8,int p9,int p10,int p11,int p12,int p13,int p14,int p15,int p16)
{
// 	 u8 b = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord1data[4];
	 uchar ChannelPhaseOffsetTuningWord2data[4];
	 uchar ChannelPhaseOffsetTuningWord3data[4];
	 uchar ChannelPhaseOffsetTuningWord4data[4];
	 uchar ChannelPhaseOffsetTuningWord5data[4];
	 uchar ChannelPhaseOffsetTuningWord6data[4];
	 uchar ChannelPhaseOffsetTuningWord7data[4];
	 uchar ChannelPhaseOffsetTuningWord8data[4];
	 uchar ChannelPhaseOffsetTuningWord9data[4];
	 uchar ChannelPhaseOffsetTuningWord10data[4];
	 uchar ChannelPhaseOffsetTuningWord11data[4];
	 uchar ChannelPhaseOffsetTuningWord12data[4];
	 uchar ChannelPhaseOffsetTuningWord13data[4];
	 uchar ChannelPhaseOffsetTuningWord14data[4];
	 uchar ChannelPhaseOffsetTuningWord15data[4];
	 
	 uchar ChannelFunctionRegisterdata[3] = {0xc0,0x03,0x30};  					//enable phase modulation (continuous sweep may be enabled)
	 uchar AmplitudeControldata[3] = {0x00,0x03,0xff};									//used for 16-level modulation, maximum output by default
	 uchar FunctionRegister1data[3] = {0xD0,0xe3,0x00}; 

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 		  //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);    			//set channel function register, starting phase modulation

	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWord0data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWord0data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWord1data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWord1data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p3,ChannelPhaseOffsetTuningWord2data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0b,4,ChannelPhaseOffsetTuningWord2data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p4,ChannelPhaseOffsetTuningWord3data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0c,4,ChannelPhaseOffsetTuningWord3data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p5,ChannelPhaseOffsetTuningWord4data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0d,4,ChannelPhaseOffsetTuningWord4data,1);	//write the phase offset word
	
	 WrPhaseOffsetTuningWorddata(p6,ChannelPhaseOffsetTuningWord5data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0e,4,ChannelPhaseOffsetTuningWord5data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p7,ChannelPhaseOffsetTuningWord6data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0f,4,ChannelPhaseOffsetTuningWord6data,1);	//write the phase offset word
	
	 WrPhaseOffsetTuningWorddata(p8,ChannelPhaseOffsetTuningWord7data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x10,4,ChannelPhaseOffsetTuningWord7data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p9,ChannelPhaseOffsetTuningWord8data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x11,4,ChannelPhaseOffsetTuningWord8data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p10,ChannelPhaseOffsetTuningWord9data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x12,4,ChannelPhaseOffsetTuningWord9data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p11,ChannelPhaseOffsetTuningWord10data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x13,4,ChannelPhaseOffsetTuningWord10data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p12,ChannelPhaseOffsetTuningWord11data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x14,4,ChannelPhaseOffsetTuningWord11data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p13,ChannelPhaseOffsetTuningWord12data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x15,4,ChannelPhaseOffsetTuningWord12data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p14,ChannelPhaseOffsetTuningWord13data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x16,4,ChannelPhaseOffsetTuningWord13data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p15,ChannelPhaseOffsetTuningWord14data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x17,4,ChannelPhaseOffsetTuningWord14data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p16,ChannelPhaseOffsetTuningWord15data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x18,4,ChannelPhaseOffsetTuningWord15data,1);		//write the phase offset word
	 
	 f=200000;
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);    	//convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);		//write the frequency tuning word
}
void AD9959_SetAM162(double f)
{
// 	 u8 cn = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	
	 uchar AmplitudeControldata[3]={0x00,0x03,0xff};
	 uchar ChannelAmplitudeTuningWord1data[4]={0xef,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord2data[4]={0xdf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord3data[4]={0xcf,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord4data[4]={0xbf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord5data[4]={0xaf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord6data[4]={0x9f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord7data[4]={0x8f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord8data[4]={0x7f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord9data[4]={0x6f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord10data[4]={0x5f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord11data[4]={0x4f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord12data[4]={0x3f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord13data[4]={0x2f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord14data[4]={0x1f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord15data[4]={0x0f,0x30,0x00,0x00};
   uchar ChannelFunctionRegisterdata[3] = {0x40,0x03,0x30};
	 uchar FunctionRegister1data[3]={0xD0,0xe3,0x00};

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0); 			 //set channel function register

	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWord1data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0b,4,ChannelAmplitudeTuningWord2data,0);

	 WriteToAD9959ViaSpi(0x0c,4,ChannelAmplitudeTuningWord3data,0);

	 WriteToAD9959ViaSpi(0x0d,4,ChannelAmplitudeTuningWord4data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0e,4,ChannelAmplitudeTuningWord5data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0f,4,ChannelAmplitudeTuningWord6data,0);

	 WriteToAD9959ViaSpi(0x10,4,ChannelAmplitudeTuningWord7data,0);

	 WriteToAD9959ViaSpi(0x11,4,ChannelAmplitudeTuningWord8data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x12,4,ChannelAmplitudeTuningWord9data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x13,4,ChannelAmplitudeTuningWord10data,0);

	 WriteToAD9959ViaSpi(0x14,4,ChannelAmplitudeTuningWord11data,0);

	 WriteToAD9959ViaSpi(0x15,4,ChannelAmplitudeTuningWord12data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x16,4,ChannelAmplitudeTuningWord13data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x17,4,ChannelAmplitudeTuningWord14data,0);

	 WriteToAD9959ViaSpi(0x18,4,ChannelAmplitudeTuningWord15data,0);
	 
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);   	//write the frequency tuning word
   WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);
}




/////////////////////////////////////////////////////////////////////////
//  16-level modulation CH3   
/////////////////////////////////////////////////////////////////////////

void AD9959_SetFremodulation163(double f1,double f2,double f3,double f4,double f5,double f6,double f7,double f8,double f9,double f10,double f11,double f12,double f13,double f14,double f15,double f16)
{
// 	 u8 a = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelFrequencyTuningWord1data[4];
	 uchar ChannelFrequencyTuningWord2data[4];
	 uchar ChannelFrequencyTuningWord3data[4];
	 uchar ChannelFrequencyTuningWord4data[4];
	 uchar ChannelFrequencyTuningWord5data[4];
	 uchar ChannelFrequencyTuningWord6data[4];
	 uchar ChannelFrequencyTuningWord7data[4];
	 uchar ChannelFrequencyTuningWord8data[4];
	 uchar ChannelFrequencyTuningWord9data[4];
	 uchar ChannelFrequencyTuningWord10data[4];
	 uchar ChannelFrequencyTuningWord11data[4];
	 uchar ChannelFrequencyTuningWord12data[4];
	 uchar ChannelFrequencyTuningWord13data[4];
	 uchar ChannelFrequencyTuningWord14data[4];
	 uchar ChannelFrequencyTuningWord15data[4];
	 uchar ChannelFunctionRegisterdata[3] = {0x80,0x23,0x30};        //no RU/RD
	 uchar FunctionRegister1data[3] = {0xD0,0xf3,0x00};  	 
  
   WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register	 
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);       //set channel function register

   WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWord0data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x04,4,ChannelFrequencyTuningWord0data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWord1data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWord1data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f3,ChannelFrequencyTuningWord2data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0B,4,ChannelFrequencyTuningWord2data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f4,ChannelFrequencyTuningWord3data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0C,4,ChannelFrequencyTuningWord3data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f5,ChannelFrequencyTuningWord4data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0D,4,ChannelFrequencyTuningWord4data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f6,ChannelFrequencyTuningWord5data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0E,4,ChannelFrequencyTuningWord5data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f7,ChannelFrequencyTuningWord6data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x0F,4,ChannelFrequencyTuningWord6data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f8,ChannelFrequencyTuningWord7data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x10,4,ChannelFrequencyTuningWord7data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f9,ChannelFrequencyTuningWord8data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x11,4,ChannelFrequencyTuningWord8data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f10,ChannelFrequencyTuningWord9data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x12,4,ChannelFrequencyTuningWord9data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f11,ChannelFrequencyTuningWord10data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x13,4,ChannelFrequencyTuningWord10data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f12,ChannelFrequencyTuningWord11data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x14,4,ChannelFrequencyTuningWord11data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f13,ChannelFrequencyTuningWord12data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x15,4,ChannelFrequencyTuningWord12data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f14,ChannelFrequencyTuningWord13data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x16,4,ChannelFrequencyTuningWord13data,0);  //write the frequency tuning word

	 WrFrequencyTuningWorddata(f15,ChannelFrequencyTuningWord14data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x017,4,ChannelFrequencyTuningWord14data,0);  //write the frequency tuning word

   WrFrequencyTuningWorddata(f16,ChannelFrequencyTuningWord15data);    //convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(0x18,4,ChannelFrequencyTuningWord15data,1);  //write the frequency tuning word
}
void AD9959_SetPhamodulation163(double f,int p1,int p2,int p3,int p4,int p5,int p6,int p7,int p8,int p9,int p10,int p11,int p12,int p13,int p14,int p15,int p16)
{
// 	 u8 b = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord0data[4];
	 uchar ChannelPhaseOffsetTuningWord1data[4];
	 uchar ChannelPhaseOffsetTuningWord2data[4];
	 uchar ChannelPhaseOffsetTuningWord3data[4];
	 uchar ChannelPhaseOffsetTuningWord4data[4];
	 uchar ChannelPhaseOffsetTuningWord5data[4];
	 uchar ChannelPhaseOffsetTuningWord6data[4];
	 uchar ChannelPhaseOffsetTuningWord7data[4];
	 uchar ChannelPhaseOffsetTuningWord8data[4];
	 uchar ChannelPhaseOffsetTuningWord9data[4];
	 uchar ChannelPhaseOffsetTuningWord10data[4];
	 uchar ChannelPhaseOffsetTuningWord11data[4];
	 uchar ChannelPhaseOffsetTuningWord12data[4];
	 uchar ChannelPhaseOffsetTuningWord13data[4];
	 uchar ChannelPhaseOffsetTuningWord14data[4];
	 uchar ChannelPhaseOffsetTuningWord15data[4];
	 
	 uchar ChannelFunctionRegisterdata[3] = {0xc0,0x03,0x30};  					//enable phase modulation (continuous sweep may be enabled)
	 uchar AmplitudeControldata[3] = {0x00,0x03,0xff};									//used for 16-level modulation, maximum output by default
	 uchar FunctionRegister1data[3] = {0xD0,0xf3,0x00}; 

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 		  //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);    			//set channel function register, starting phase modulation

	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWord0data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWord0data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWord1data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWord1data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p3,ChannelPhaseOffsetTuningWord2data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0b,4,ChannelPhaseOffsetTuningWord2data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p4,ChannelPhaseOffsetTuningWord3data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0c,4,ChannelPhaseOffsetTuningWord3data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p5,ChannelPhaseOffsetTuningWord4data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0d,4,ChannelPhaseOffsetTuningWord4data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p6,ChannelPhaseOffsetTuningWord5data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0e,4,ChannelPhaseOffsetTuningWord5data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p7,ChannelPhaseOffsetTuningWord6data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x0f,4,ChannelPhaseOffsetTuningWord6data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p8,ChannelPhaseOffsetTuningWord7data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x10,4,ChannelPhaseOffsetTuningWord7data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p9,ChannelPhaseOffsetTuningWord8data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x11,4,ChannelPhaseOffsetTuningWord8data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p10,ChannelPhaseOffsetTuningWord9data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x12,4,ChannelPhaseOffsetTuningWord9data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p11,ChannelPhaseOffsetTuningWord10data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x13,4,ChannelPhaseOffsetTuningWord10data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p12,ChannelPhaseOffsetTuningWord11data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x14,4,ChannelPhaseOffsetTuningWord11data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p13,ChannelPhaseOffsetTuningWord12data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x15,4,ChannelPhaseOffsetTuningWord12data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p14,ChannelPhaseOffsetTuningWord13data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x16,4,ChannelPhaseOffsetTuningWord13data,1);		//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p15,ChannelPhaseOffsetTuningWord14data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x17,4,ChannelPhaseOffsetTuningWord14data,1);	//write the phase offset word

	 WrPhaseOffsetTuningWorddata(p16,ChannelPhaseOffsetTuningWord15data); //convert the decimal phase into the binary offset word
	 WriteToAD9959ViaSpi(0x18,4,ChannelPhaseOffsetTuningWord15data,1);		//write the phase offset word
	 
	 f=200000;
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);    	//convert the decimal frequency into the binary tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);		//write the frequency tuning word
}
void AD9959_SetAM163(double f)
{
// 	 u8 cn = 0;
	 uchar ChannelFrequencyTuningWord0data[4];
	
	 uchar AmplitudeControldata[3]={0x00,0x03,0xff};
	 uchar ChannelAmplitudeTuningWord1data[4]={0xef,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord2data[4]={0xdf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord3data[4]={0xcf,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord4data[4]={0xbf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord5data[4]={0xaf,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord6data[4]={0x9f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord7data[4]={0x8f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord8data[4]={0x7f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord9data[4]={0x6f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord10data[4]={0x5f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord11data[4]={0x4f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord12data[4]={0x3f,0x30,0x00,0x00};
	 uchar ChannelAmplitudeTuningWord13data[4]={0x2f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord14data[4]={0x1f,0x30,0x00,0x00};
   uchar ChannelAmplitudeTuningWord15data[4]={0x0f,0x30,0x00,0x00};
   uchar ChannelFunctionRegisterdata[3] = {0x40,0x03,0x30};
	 uchar FunctionRegister1data[3]={0xD0,0xf3,0x00};

	 WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	 //set function register
	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0); 			 //set channel function register

	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWord1data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0b,4,ChannelAmplitudeTuningWord2data,0);

	 WriteToAD9959ViaSpi(0x0c,4,ChannelAmplitudeTuningWord3data,0);

	 WriteToAD9959ViaSpi(0x0d,4,ChannelAmplitudeTuningWord4data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x0e,4,ChannelAmplitudeTuningWord5data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x0f,4,ChannelAmplitudeTuningWord6data,0);

	 WriteToAD9959ViaSpi(0x10,4,ChannelAmplitudeTuningWord7data,0);

	 WriteToAD9959ViaSpi(0x11,4,ChannelAmplitudeTuningWord8data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x12,4,ChannelAmplitudeTuningWord9data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x13,4,ChannelAmplitudeTuningWord10data,0);

	 WriteToAD9959ViaSpi(0x14,4,ChannelAmplitudeTuningWord11data,0);

	 WriteToAD9959ViaSpi(0x15,4,ChannelAmplitudeTuningWord12data,0); 						 //set amplitude (S1)

   WriteToAD9959ViaSpi(0x16,4,ChannelAmplitudeTuningWord13data,0);	 // set amplitude (S2)

	 WriteToAD9959ViaSpi(0x17,4,ChannelAmplitudeTuningWord14data,0);

	 WriteToAD9959ViaSpi(0x18,4,ChannelAmplitudeTuningWord15data,0);
	 
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data);   	//write the frequency tuning word
   WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);
}

/////////////////////////////////////////////////////////////////////////
 void AD9959_Frequency_Sweep(double f1,double f2,double a1,double a2) //f1 start frequency, f2 end frequency, a1 rising delta, a2 falling delta
{ 
	uchar ChannelFrequencyTuningWorddata1[4];
  uchar ChannelFrequencyTuningWorddata2[4];
  uchar ChannelFrequencyTuningWorddata3[4];
  uchar ChannelFrequencyTuningWorddata4[4];
	uchar FunctionRegister1data[3] = {0xD0,0x00,0x00};    							//selected by default   
	uchar ChannelFunctionRegisterdata[3] = {0x80,0x43,0x20};						//used in sweep mode; continuous sweep not enabled, no RU/RD
  uchar SweepRampRatedata[2] = {0xff,0xff};														//longest ramp step time by default
//uchar FunctionRegister1data[3] = {0xD0,0x04,0x00};    // enable if RU/RD is needed during a linear sweep 
// uchar AmplitudeControldata[3] = {0xff,0x1f,0xff};	// enable RU/RD
	
  WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);        		 	 	  //set function register
  WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);  					//  set channel function register
// 	WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,1); 	// only for amplitude RU/RD mode; FR1 must be changed too
// 	f=500000;    // set start frequency S0 (0x04)
  
	
	WrFrequencyTuningWorddata(f1,ChannelFrequencyTuningWorddata1);   		//write the frequency tuning word
	WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWorddata1,0);
// 	f=5000000; // set end frequency (0x0A)
 
  WrFrequencyTuningWorddata(f2,ChannelFrequencyTuningWorddata2);  	 //write the frequency tuning word
  WriteToAD9959ViaSpi(0x0A,4,ChannelFrequencyTuningWorddata2,0); 
// 	f=100;   // set rising delta
		
	WrFrequencyTuningWorddata(a1,ChannelFrequencyTuningWorddata3);   	 //write the frequency tuning word
	WriteToAD9959ViaSpi(RDW,4,ChannelFrequencyTuningWorddata3,0);
	
//   f=100;  // set falling delta
	WrFrequencyTuningWorddata(a2,ChannelFrequencyTuningWorddata4);   	 //write the frequency tuning word
	WriteToAD9959ViaSpi(FDW,4,ChannelFrequencyTuningWorddata4,0);
		
  WriteToAD9959ViaSpi(SRR,2,SweepRampRatedata,1);										 //set the step time	
 
}
 
 void AD9959_Phase_Sweep(int p1,int p2,int a1,int a2,double f)       //p1 start phase, p2 end phase, a1 rising delta, a2 falling delta
{
	uchar ChannelPhaseOffsetTuningWorddata1[2];
	uchar ChannelPhaseOffsetTuningWorddata2[2];
	uchar ChannelPhaseOffsetTuningWorddata3[2];
	uchar ChannelPhaseOffsetTuningWorddata4[2];
	uchar ChannelFrequencyTuningWord0data[4];
	
	uchar FunctionRegister1data[3] = {0xD0,0x00,0x00};   							 //selected by default   
	uchar ChannelFunctionRegisterdata[3] = {0xc0,0xC3,0x30};					 //used in phase sweep mode; continuous sweep not enabled, no RU/RD
  uchar SweepRampRatedata[2] = {0xff,0xff};													 //longest ramp step time by default
//uchar FunctionRegister1data[3] = {0xD0,0x04,0x00};    // enable if RU/RD is needed during a linear sweep 
// uchar AmplitudeControldata[3] = {0xff,0x1f,0xff};	// enable RU/RD

	WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         		 	 //set function register
 	 WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);				 //  set channel function register
// 	 WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,1); 	// only for amplitude RU/RD mode; FR1 must be changed too
// 	 p=0;// set start phase S0 (0x04); data type differs from the subroutine
	 WrPhaseOffsetTuningWorddata(p1,ChannelPhaseOffsetTuningWorddata1);
	 WriteToAD9959ViaSpi(CPOW0,2,ChannelPhaseOffsetTuningWorddata1,0);
//    p=360;// set end phase E0 (0x0A)
	 WrPhaseOffsetTuningWorddata(p2,ChannelPhaseOffsetTuningWorddata2);
	 WriteToAD9959ViaSpi(0x0a,4,ChannelPhaseOffsetTuningWorddata2,0);
//    p=10;// set rising delta
	 WrPhaseOffsetTuningWorddata(a1,ChannelPhaseOffsetTuningWorddata3);
	 WriteToAD9959ViaSpi(RDW,4,ChannelPhaseOffsetTuningWorddata3,0);
//    p=10;// set falling delta
	 WrPhaseOffsetTuningWorddata(a2,ChannelPhaseOffsetTuningWorddata4);
	 WriteToAD9959ViaSpi(FDW,4,ChannelPhaseOffsetTuningWorddata4,0);
	 WriteToAD9959ViaSpi(SRR,2,SweepRampRatedata,0);										//write the step time
// 	 f=400000;    // set output frequency
	 WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWord0data); 		  //write the frequency tuning word
	 WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWord0data,1);

}

void AD9959_Amplitute_Sweep(int a,int a1,int a2,double f)   					//a end amplitude, a1 rising delta, a2 falling delta, f output frequency
{
	uchar ChannelAmplitudeTuningWorddata1[4];
	uchar ChannelAmplitudeTuningWorddata2[4];
	uchar ChannelAmplitudeTuningWorddata3[4];
	uchar ChannelFrequencyTuningWorddata4[4];
	
	uchar FunctionRegister1data[3] = {0xD0,0x00,0x00};    						//selected by default   
	uchar ChannelFunctionRegisterdata[3] = {0x40,0x43,0x20};					//enable the amplitude sweep bit
  uchar AmplitudeControldata[3] = {0x00,0x0,0x3f};  								//enabled in amplitude sweep mode
  uchar SweepRampRatedata[2] = {0xff,0xff};													//longest ramp step time by default

  WriteToAD9959ViaSpi(FR1,3,FunctionRegister1data,0);         	 	  //set function register
	WriteToAD9959ViaSpi(CFR,3,ChannelFunctionRegisterdata,0);
	//write start amplitude S0
  WriteToAD9959ViaSpi(ACR,3,AmplitudeControldata,0);
	//write end amplitude E0
// 	a=1023; // rising delta; must be below 1024, maximum 1023
	WrAmplitudeTuningWorddata(a,ChannelAmplitudeTuningWorddata1);
  WriteToAD9959ViaSpi(0x0a,4,ChannelAmplitudeTuningWorddata1,0); 		//CTW0 address 0x04, output frequency 10 MHz
// 	a=10; // rising delta
	WrAmplitudeTuningWorddata(a1,ChannelAmplitudeTuningWorddata2);    //write the frequency tuning word
	WriteToAD9959ViaSpi(RDW,4,ChannelAmplitudeTuningWorddata2,0);
//   a=10;  // falling delta
	WrAmplitudeTuningWorddata(a2,ChannelAmplitudeTuningWorddata3);    //write the frequency tuning word
	WriteToAD9959ViaSpi(FDW,4,ChannelAmplitudeTuningWorddata3,0);
 	WriteToAD9959ViaSpi(SRR,2,SweepRampRatedata,0);										//write the step time
// 	f=400000;    
	WrFrequencyTuningWorddata(f,ChannelFrequencyTuningWorddata4);   	//write the frequency tuning word
  WriteToAD9959ViaSpi(CFTW0,4,ChannelFrequencyTuningWorddata4,1);
	
}


