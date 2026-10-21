#include "globalval.h"
extern u8 resetCount;
u8 gtaskdetect1;
u8 gtaskdetect2;
extern u8  specilCount2;
u8 delayalarm=0;
void PORT_Task(void * pvParameters)
{
	  while(1)
	{
		
//		DownElectronicCtrl();
	  pgh52c0->portOntick();
		pgh52c0->SaveEnergyOnTick();
		DownElectronicDetectAC();
		OutVDownOnTick();
		
		
		delayalarm++;
		
		if(delayalarm>50)// 每隔 2s 检查一次告警信息
		{
			  delayalarm=0;
			  OnTickAlarm();
		}
			
		BeeAndLed();
		
		if((gtaskdetect1<250)&&(gtaskdetect2<250))
		{
				gtaskdetect1++;
				//gtaskdetect2++;
				
				fwdgt_counter_reload();
		}
		
		if(resetCount>5)
		{
			  resetCount=0;
			  SoftReset();
		}
		
		if(specilCount2>10)
		{
			 specilCount2=0;
			 gOled.initSPI();
			 gOled.Init();//OLED初始化
		}
		
		
		 vTaskDelay(40 / portTICK_RATE_MS);	
		
	}
}

