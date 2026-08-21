#include "globalval.h"


extern u8 gtaskdetect1;
extern u8 batttestcount;
extern u16 battdeletectcount;
extern u16 gscreensleep;
extern u8 gled2onoff;
extern u8 ghadBattFlagStatus;
u8 aa[]={1,2,3,4,5,6};
u32 gtest1=0;
void Swtmr1_Callback(void *parameter)
{  static u8 startdelay=50;
	
	   
	      gtaskdetect1=0;
	      gtest1++;
	   if(startdelay>0)
	      startdelay--;
		   if(startdelay==0)
			 {
				 genableTimeFlag=1;
			 }

	
	  if(genableTimeCount>0)
			genableTimeCount--;//开机十秒内不读取AD值 

			if(((gbattDownMod==2)||(gbattDownMod==3))&&(ModuleOnlineMessage[1]==0))//模块数在线数为0
			{
				if(gbattDownCount>0)
					gbattDownCount--;
			}
			 else
		  {
			     gbattDownCount=gbattDownTime*60;
		  }
			
			
			if((gbattDownMod==1)&&(gpAlarmbit->bit_BATTDOWN_ALARM==1))
			{
				if(gbattDownDelay>0)
					gbattDownDelay--;
			}

		
 	  pMonitor->ChargeConversionAndSleepOnSec();
	  SpeakOnTick();
			
				if(gledtimer==1)
			 {gledtimer=0;}
				 else
			 {gledtimer=1;}
			 
		if(ghadBattFlagStatus==1)
		{				
			 if(batttestcount>0)
			 {
				   batttestcount--;
			 }
	  }
			 
	 if(battdeletectcount>0)
		{
				   battdeletectcount--;
		}
	  
		//gIO.setOnOff(WARN_LED);
		
		if(isUpDataTimeOut>0)
		{
			isUpDataTimeOut--;
		}
		if(isUpDataTimeOut==0)
		{
		
				ErrEscUpData();//清除标志位，释放分配的内存空间
			
		}
		
		if(gscreensleep>0)
		{
			gscreensleep--;
		}
		
		if(gled2onoff>0)
		{
			gled2onoff--;
		}
		
		DownElectronicOnTick();
		
	if(usart3ConnetTimeOut==0)
	{		
		pgh52c0->SaverUserEenergy();
	}
		
		if(delayPassWord>0)
			delayPassWord--;
		
		
		if(usart3ConnetTimeOut>1)
			usart3ConnetTimeOut--;
		
}
