#include "globalval.h"




void Net_Task(void * pvParameters);
void AD_Task(void * pvParameters);
void Uart_Task(void * pvParameters);
void AC_PEAK_Task(void * pvParameters);
void Batt_Task(void * pvParameters);
//static TimerHandle_t Swtmr1_Handle=NULL;

//static TimerHandle_t Swtmr2_Handle=NULL;
SemaphoreHandle_t gBmsTxMutex = NULL;   // BMS串口发送互斥信号量

//u8 *strDatatype=NULL;
//u8 *strVer=NULL;
//u8 *strCmd=NULL;


//const u8 Ver[] __attribute__((at(0x08002000))) = {"h52c0_v01"};



#ifdef __cplusplus
 extern "C"{
#endif

void HardFault_Handler(void)
{
	   __set_FAULTMASK(1);
	   NVIC_SystemReset();
	
}	
	 

#ifdef __cplusplus
 }
#endif



//u16 a,b,c=2000;
int main(void)
{ 
 

	
	 nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);//抢占优先级4个，响应优先级4个
	 Rtc_configuration();
	 dbg_periph_enable(DBG_FWDGT_HOLD);
   fwdgt_config(0xfff, FWDGT_PSC_DIV64);
   fwdgt_enable();
	
   InitData();
  
		gBmsTxMutex = xSemaphoreCreateMutex();
					
	   	
	       xTaskCreate(SCREEN_Task, (const char *)"OLED", 256, NULL, tskIDLE_PRIORITY + 6, NULL);
         xTaskCreate(CAN_Task, (const char *)"CAN", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY +5, NULL);
	       xTaskCreate(Uart_Task, (const char *)"Uart", 256, NULL, tskIDLE_PRIORITY + 4, NULL);
	       xTaskCreate(Net_Task, (const char *)"Net", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 3, NULL);
   		   xTaskCreate(Monitor_Task, (const char *)"MONITOR", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2, NULL);
		     xTaskCreate(PORT_Task, (const char *)"PORT", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1, NULL);
				 xTaskCreate(Batt_Task, (const char *)"Batt", 256, NULL, tskIDLE_PRIORITY + 5, NULL);

			   
         
		    vTaskStartScheduler();
	
     return 0;
}



















