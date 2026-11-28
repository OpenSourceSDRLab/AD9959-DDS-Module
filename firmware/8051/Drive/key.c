

#include "key.h"


uchar KEY_Scan()
{
	uchar i = 0;
	if(!KEY1 || !KEY2 || !KEY3 || !KEY4)     //a key is pressed
	{
		Delay_ms(10);
		if(!KEY1)
		{
			i = 1;
			while(!KEY1);						
		}
		
		if(!KEY2)
		{
			i = 2;
			while(!KEY2);				
		}
		
		if(!KEY3)
		{
			i = 3;
			while(!KEY3);	
		}
	
		if(!KEY4)
		{
			i = 4;
			while(!KEY4);	
		}		
	}
	return i;
}


//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------