#include "globalval.h"
#include "cydt1363.h"
#include "core_cm3.h"


const u8 Ver[]="h52c0_v01";
//*************************工作参数**********************************


//双字节参数
u16 gSetfloatV=5520;           //浮充电压        54V
u16 gSetequalV=5700;           //均充电压        56.4V
u16 gtestV=4900;               //放电测试电压    48V
u16 gSetBattLimitPerC=10;      //电池限流系数    0.1
u16 gSetBattC=200;             //电池容量        300AH
u16 gSetStartBRI=5;            //均充启动系数     0.05C 
u16 gSetEndBRI=1;              //均充结束系数          0.01C
u16 gstartdelay=1;             //均充启动延时      1
u16 genddelay=1;               //均充结束延时      1
u16 gInOwrVLimit=18000;        //输入欠压告警值      180V
u16 gInOverVLimit=26000;       //输入过压告警值      250V
u16 gInOverILimit=30000;         //输入过流告警值      300A
u16 gOutOwrVLimit=5000;        //输出欠压告警值      50V
u16 gOutOverVLimit=5900;       //输出过压告警值      59V
u16 gOverFLimit=5200;          //频率过高告警值      52Hz
u16 gOwrFLimit=4050;           //频率过低告警值      40.5Hz
u16 ghtemp=6000;               //高温告警            55
u16 gltemp=1000;               //低温告警            10
u16 gdownV=4320;               //电池下电电压值      43.2V
u16 gbattDownTime=1440;          //交流停电电池下电延时单位为分钟           60秒 
u16 gsleepStartDelay=1;        //休眠启动延迟           1  分钟 
u16 gsleepBattTestPeriod=1800;    //休眠电池测试周期     30 分钟 
u16 gRateCurr=110;              //模块限流点
u16 gsafedisV=4900;           //错峰安全放电电压      48V
u16 gdisDeep=6000;               //错峰安全放电深度     60%
u16 gSetBattLimitPerCTrough=20;   //谷时电池限流系数    0.20
u16 gSetBattLimitPerCPeak=0xffE2;     //峰时电池限流系数    -30 -0.3
u16 gSetBattLimitPerCNormal=10;     //平时电池限流系数    0.1
u16 gSetBattLimitPerCSpike=0xffCE;     //尖峰时电池限流系数    -50 -0.5
u16 gPeakShavePowerSpike=3000;   //尖峰功率  23.33KW
u16 gPeakShavePowerPeak=3000;    //高峰功率  23.33KW
u16 gPeakShavePowerNormal=3000;   //平段功率  23.33KW
u16 gPeakShavePowerTrough=3000;   //低谷功率  23.33KW
u16 gSetILimitCs=200; //0.1A  尖峰时段限流
u16 gSetILimitCp=200; //0.1A  高峰时段限流
u16 gSetILimitCn=200; //0.1A  平时段限流
u16 gSetILimitCt=200; //0.1A  谷时段限流
//u16 gAcRateI=200;    //0.1空调额定电流
u16 gAcRateP=500;    //0.01KW 5KW空调额定功率
u16 gOcrdiffV = 4000; //4V  //光伏电压差
u16 gtmpFactor16=52;  //两字节温度保偿  

InputAlarm gInPutAlarm[13]={
	{0,0,0,1},//门禁 常开 告警号 无
	{1,0,0,2},//水浸 常开 告警号 无
	{2,0,0,3},//烟雾 常开 告警号 无
	{3,0,0,4},//防雷 常开 告警号 无
	{4,0,0,5},//风机 常开 告警号 无
	{5,0,0,6},//空调 常开 告警号 无
	{6,0,0,0},//市电输入 常开 告警号 无
	{7,0,0,7},//消防 常开 告警号 无
	{1,0,0,0},//防雷开关 常开 告警号 无
	{9,0,0,0},//电池熔丝 常开 告警号 无
	{10,0,0,0},//负载熔丝1 常开 告警号 无
	{11,0,0,0},//负载熔丝2 常开 告警号 无
	{3, 0,0,0},//负载熔丝2 常开 告警号 无
};
SPeakTimeInteval gsPeakTimeInteval[5]={
	 31,60,120,180,240,300,360,420,480,540,600,660,720,
	 90,60,120,180,240,300,360,420,480,540,600,660,720,
	180,60,120,180,240,300,360,420,480,540,600,660,720,
	270,60,120,180,240,300,360,420,480,540,600,660,720,
	300,60,120,180,240,300,360,420,480,540,600,660,720,
	
};

DCMParam0 gDcParam0[5]={{0,1,1,789,123,4700},{0,2,1,698,123,4700},{0,2,1,789,123,4350},{0,4,1,698,123,4452},{0,5,1,789,123,4350}};//,{2,1,0,698,123,4452},{1,0,1,789,123,5350},{2,1,2,698,123,5452},{2,1,2,698,123,5452},{2,1,2,698,123,5452}};
DCMParam1 gDcParam1[5]={{1,{3,9,2020},14400,1000},{2,{4,10,2019},14400,2000},{1,{3,9,2020},14400,1000},{2,{4,10,2019},14400,2000},{1,{3,9,2020},30,1000}};//,{2,{4,10,2019},30,2000},{1,{3,9,2020},30,1000},{2,{4,10,2019},30,2000},{2,{4,10,2019},30,2000},{2,{4,10,2019},30,2000}};
u16 galarmRecordMax=0;
u16 genergyDateRecordMax=0;
u16 gdisBattRecordMax=0;
u16 gdiverter=200;//电池分流量程、
u16 recoverV1=5000;	
u16 recoverV2=5000;	
u16 recoverV3=5000;	
u16 recoverV4=5000;		
u16 ipPort=5210;	
u16 recoverbat=5000;	
u16 goutPutOwrV=4800;


u16 gk[4]={102,102,102,102};
u16 gBattDisCap = 100 ; //电池测试放电电量10Ah
u16 gBattDisSoc = 1000 ;//电池测试放电剩余容量10%
u16 LowSOC =2000;//电池剩余容量低
u16 HighLoadCurr = 9000;//负载电流过高 默认值900A
u16 BDIAlarmValue = 1000;//电池放电不平衡度 默认值100A
u16 Over_ChargeCurrent = 5000; //电池充电过流值 默认值500A
u16 Rec_Vol=51000;//整流模块设置电压
u16 pvSocBattSet =95;//电池SOC


//在此处以上增加双字节参数
	
//单字节参数
u8  gAutoBootEnable=1;       //自动均充使能      禁能
u8  gtestPeriodEnable=0;     //周期放电测试使能   禁能
u8  gbeeEnable=0;               //蜂鸣器使能     使能
u8  gSleepOnoff=0;             //休眠使能        禁能  
u8  gWorkShiftMode=0;        //错峰使能          禁能
u8  gPeakShaveOnoff=0;         //削峰使能        禁能
u8  gSinglePhase;             //单相使能
u8  gtmpCompEn=0;            //温度补偿使能
u8  gGetEnergyDay=1;           //抄表日          每月4日
u8  gbattDownMod=1;             //下电模式       无下电
u8  gsleepMinCount=1;          //休眠基数        1个
u8  gsleepLoadRate=40;         //模块休眠带载率  45%
u8  gsleepWakeupLoadRate=90;   //唤醒带载率      85%
u8  gsleepBattTestTime=1;      //休眠测试时长    默认为0分钟，若为0分钟最小有30秒
u8  gsleepTurnPeriod=2;        //轮换时长            2小时 
u8  gAutoPeriod=182;         //均充周期         180 天2592000 s
u8  gtestPeriod=182;       //周期放电天  180天 2592000 s
u8  gsetEn=0;
u8  gAcPhase=1;       //空调相位  1 A  2 B  0C
u8  gtmpFactor=52;   //mV/度
u8 gequalTimeMax=12;        //均充最大时长12小时
u8 gtestTimeout=120;          //测试时长          12小时 以0.1小时为单位
u8 gSpeakFlag[30]=
{
	0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,
	0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,
	0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,

};//60个错峰时段的错峰标志

DCMParam2 gDcParam2[5]={{1,0,0,0,0,0},{2,0,0,0,0,0},{1,0,0,1,0,2},{2,0,0,1,0,2},{1,0,0,1,0,2}};
DCMParam3 gDcParam3[5]={{1,1,0,0,0,0},{2,2,0,0,0,0},{1,1,1,1,1,1},{2,2,2,2,2,2},{1,1,1,1,1,1}};
u8 battGroud=1;

//ChEnable chenble={1,1,1,1,1,1,1,1};	
u8 gbattTestMod = 0;
u8 monitor_addr=1;
u8 gcheckBatt=0;//电池在线检测位
u8 gbootBattCap=30;//85%
u8 branch[8]={0,0,0,0,0,0,0,0};
//u8 range[4]={2,0,0,0};
u8 gprotocol=0;
u8 gDoType[9]={1,2,3,7,8,15,4,5,6};//Do1~Do6告警类型
u8 gSetExternDo = 0;
u8 gSetCurrent = 0;
//在此处以上增加单字节参数
u8 EndParaData=0xFF;









u8 *userName=NULL;
u8 gcourrentWorkStatus;
u8 genableTimeCount=1;
u8 *gpSysData=NULL;
DATABASE  *pModuledata=NULL;

u8 *NCspace=NULL;
u8 glimitflag=1;
u8 gAcFlag=1;       //交流有电标志
SpeakFlag ACRunMode=RUNNULL;//错峰模式
u8 gsleepSucceedFlag=0;
u8 genableTimeFlag=0;
u8 sleepWait=0;
u8 gSPD=0xFF; //0无防雷告警，0x20有防雷告警，0xFF交流配电不在线，防雷标习无效
u16 gMaxModuleCurr=750;

u8 gmoduleInputLowV;
u32  gWarnbit=0;
//u32 gtmpsleepTurnPeriod=0;
//u32 gtmpAutoPeriod;     //自动均充周期 单位为s
ACdistribution * pgACmointor=NULL;
DCdistribution gDCdistribution;
u32 * gpEnergy_100Wh=NULL;
u16 *gpEnergy_pre;
u8 gGetACEnergy;
u8 gGetDCEnergy;
u16 * palarmtable=NULL;
u16  gbattDownCount;
u16  EnergyDataWriteConunt=0;
u8  gbattDownDelay=30;
u8 gtestSaveFlag;
u16 gbattTestCount;
u8 *updatamem=NULL;
u8 *pwarnRecored=NULL;

u8 delayPassWord=0;
u8 gmSN[17]={"123456789ABCDEF"};
u8 gsSN[17]={"123456789ABCDEF"};
u8 gMAC[6]={66,43,64,65,64,67};
u8 gIP[4]={192,168,12,112};
u8 gGW[4]={192,168,1,1};
u8 gMask[4]={255,255,255,0};
u8 gDNS[4]={114,114,114,114};
u8 gCustom[17]={"123456789ABCDEF"};

extern Queue<CanBuf> gCan2SendBuf2;

uTIME gtestStarTimer ,gtestStopTimer ;//保存测试起止时间 结束时间

u8 send1363buf[2048];

u32 gTotalOcrEnergy=0;
u32 gDayOcrEnergy=0;
u32 gMonOcrEnergy=0;
u32 gYearOcrEnergy=0;
	
Battery batt[LI_BATTERY_NUM];
Inverter_t inv;

void InitData()
{
	
	  
   	pdisPlayItem=(Item *)pvPortMalloc(sizeof(Item)*(32));
	  pdisDisPlayData=(u8 *)pvPortMalloc(sizeof(u8)*(32));
	  gpSysData=(u8 *)pvPortMalloc(sizeof(u8)*(58));
	  pgACmointor=(ACdistribution *)pvPortMalloc(sizeof(ACdistribution));


	  palarmtable=(u16 *)pvPortMalloc(202);	//暂存100个告警值
	  memset(palarmtable,0,202);


	 dNew(pModuledata,DATABASE,REC_MODULE,30);
   pModuledata->Append(VOLTAGE);//模块输出电压
	 pModuledata->Append(CURRENT);//模块输出电流
   pModuledata->Append(VOLTAGE_AC);//输块输入电压
   pModuledata->Append(CURRENT_AC);//输块输入电流 
	 pModuledata->Append(PHASEPOSITION);//物理地址
	 pModuledata->Append(LIMITCURRENT);//限流值 
	 pModuledata->Append(FREQUENCY);//交流频率
	 pModuledata->Append(WRANNING);//告警
	 pModuledata->Append(ONOFF);//开关状态
	 pModuledata->Append(LIMIT_CURR_STATUS);//限流状态
   pModuledata->Append(TEMP);//温度	 
	 pModuledata->Append(MODULETYPE);//模块类型	
	 pModuledata->Append(MODULE_RATE_I);//模块额定电流
	 pModuledata->Append(MODULE_EFFICIEN);//模块效率
	  pModuledata->Append(POWER);//功率
	 pModuledata->Append(ENERGY1);//功率
	 pModuledata->Append(ENERGY2);//功率
	 
	 
	 NCspace=(u8 *)pvPortMalloc(sizeof(u8)*(8));
  



   pwarnRecored=(u8 *)pvPortMalloc(sizeof(u8)*20);
	 
	 for(u8 i=0;i<20;i++)
	 { 
		  pwarnRecored[i]=0;
	 }
	 
	 
	 
	 gDCdistribution.pst_I=(u16 *)pvPortMalloc(sizeof(u16)*8);
	 gDCdistribution.pst_status=(u8 *)pvPortMalloc(sizeof(u8)*8);
   gDCdistribution.pst_enerqy=(u32 *)pvPortMalloc(sizeof(u32)*8);  
 
	
	gpEnergy_100Wh=&gDCdistribution.pst_enerqy[4];

	   
	  pgh52c0->InitPara();
		
		
		
		pcan2->SetCanFilterAndFIFO1buf(&gCan2SendBuf2);
		pScreen->SetScreenFun((PTRFUN)setMenu);//绑定显示函数处更理函数
		pScreen->SetKey(&pgh52c0->m_io.m_vkey);//绑定按键
	  pModule->SetPara((u16*)(&gpSysData[RECT_CURR]),&glimitflag,&isSetModule,pdisDisPlayData);//绑定模块参数
 
	  pMonitor->Init();
		pgh52c0->Init();
		pbattCap->Init();
		
		gnetwork.Init();//网络初始化
		ptcp->Init();
		
	  gOled.Init();//OLED初始化
	  pScreen->SetOled(&gOled);    //绑定显示OLED
		TIM1_Init();
		//TIM0_Init();
		
		com1363.Init(send1363buf);
	
}




void SoftReset(void)
{
	
	__set_FAULTMASK(1);
	NVIC_SystemReset();
	
}
