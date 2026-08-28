//#include "globalval.h"
#include "user.h"


u8 modelbusreqflag;
u8 getbranch[]={0x7E,0x98,0x04,0x20,0x53,0x05,0x00,0x20,0x0D };
u8 setbranch[10]={0x7E,0x98,0x05,0x23,0x00,0x00,0x00,0x00,0x00,0x0D};
u8 setbranchflag=0;


void Uart_Task(void * pvParameters)
{
		while (1)
	{
		
//上位机接口及测试用
	    pusart4->onRecvFrame((PTRFUN1)DuleWithData);

			pusart3->onRecvModulebus((PTRFUN1)DuleWithInverter);
			InvCmdPolling();
//		 FillGModbusRegTest();
//		Inv_SetTestData();
//				bool dataParseDoneFlag = pusartBatt->onRecvCommon((PTRFUN1)DuleWithDataBatteryCommon);
//				
//				BattCmdPollingCommon(dataParseDoneFlag);
//				calculateTotalData();
//			pusartBatt->onRecvModulebus((PTRFUN1)DuleWithBatt);
//			BatModbusCmdPolling();
//			calculateTotalData();
		vTaskDelay(300 / portTICK_RATE_MS);
	}
}

void Batt_Task(void * pvParameters)
{
		while (1)
	{
			pusartBatt->onRecvModulebus((PTRFUN1)DuleWithBatt);
			BatModbusCmdPolling();
//			calculateTotalData();
			vTaskDelay(200 / portTICK_RATE_MS);
	}
	
}

