#include "SetMenuitem.h"
extern u8   gsetEn;
extern u8 connetstatus;
extern u16 gVac[7];
 
 Item * pMainMenu=NULL;//主菜单页
 Item *pALARMMenu=NULL;//告警页
 Item *pSYSMenu;
 Item *pDCDMenu=NULL;//直流屏页
 Item *pSMRMenu=NULL;//整流模块页
 Item *pSCRMenu=NULL;//整流模块页
 Item *pACDMenu=NULL;//交流配电页
 Item *pUSRMenu=NULL;
 Item * pBattParaSetMenu=NULL;//电池参数页
 Item *pBattBootSetMenu;//电池均充页
 Item *pBattTestSetMenu=NULL;//电池测试页
 Item *pBattDownParaSetMenu=NULL;//电池下电设置
 Item * pUsrDownParaSetMenu=NULL;;//电池下电设置
 Item * pSetDIMenu=NULL;
 Item * pSetDOMenu=NULL;
 Item *pSavePowrSetMenu=NULL;//节能设置页
 Item *pSleepMenu=NULL;; //休眠参数页
 Item *pPeakShiftMenu=NULL;//错峰页
 Item *pPeakShaveMenu=NULL;//削峰页
 Item *pSysParaSetMenu=NULL;//系统参数设置页
 Item *pCalibrationMenu=NULL;//电流校准设置页
 Item *pBattCalibrationMenu=NULL;//电池电流校准设置页
 
	Item *pBATTERYData=NULL;//电池参数
 	 Item *pBatterySetMenu;//锂电设置界面
	 Item *pBattCellVMenu;// 锂电芯电压界面
	 Item *pBattTmpMenu;//锂电温度界面
 
 	Item *pINVMenu=NULL;//逆变器参数
 
 Item *pCalibrationVMenu=NULL;//压校准设置页
 Item *pUSRCalibrationMenu=NULL;//用户配电单元校准页
// Item * pRemoteCtrlMenu=NULL;//遥控页
 Item * pPeakTimeMenu=NULL;//错峰时段页
 Item *pAlarmParaSetMenu=NULL;//告警参数设置页
 Item *pTimeMenu=NULL;
  Item *pRECORDMenu=NULL;//事件记录页
      Item *pAlarmRecordMenu=NULL;//告警记录页
      Item *pPowrRecordMenu=NULL;//抄表记录页
			Item *pPowrRecord90Menu=NULL;//90天电量记录页
			Item *pBattRecordMenu=NULL;//90天电量记录页
       Item *pPASSWORD=NULL;
	Item * pFactorySettingMenu=NULL;
	Item * pSetPara=NULL;
	Item *pSYSINFO=NULL;
	Item *pCalibrationBroadMenu=NULL;//电流板电流校准
	Item *ptestVol=NULL;
/*	
	Item *pBranchDownParaMenu=NULL;//分路下电板参数设置页
	Item *pSetBranchParaMenu=NULL;//支路设置页
	Item *pSetBranchBroadMenu=NULL;//支路设置页
	Item *pSetBranchMenu=NULL;//分路选择设置
*/	
 
 Item * pdisPlayItem=NULL;
 u8 * pdisDisPlayData=NULL;
 u8 isSetModule=0;

// u8 typepoint=0;
//u16 calValuI=500;
u8 downModle=0;
u8 timeDownEnable;
s8 UserDownSetItem[3];
//s8 UserDownSetItem[3]={1,0,1};
u16 downVoltageLimit;
u16 downDelayTimeMin=225;
u8 starDownTime[2];
u8 stopDownTime[2];
u8 LocalInPutNb[2]={1,0};
u8 InitSOC=1;

s16 preAlarmCount=0;
s16 preBattTestCount=0;
s8 preDayCount=0;
u16 VerNB=100;

extern u8 gSetCurrent;

extern u32 gtest1;
extern u32 gtest2;
//extern u32 gtest3;
extern u16 gtimeCount100ms;
const u8 * onofflist[]={(const u8 *)"否",(const u8 *)"是",NULL,(const u8 *)"no",(const u8 *)"yes",NULL};
void *OnOffLis[]={onofflist};

const u8 *testLis[]={(const u8 *)"无",(const u8 *)"容量低",NULL,(const u8 *)" ",(const u8 *)"SOC LOW",NULL};
void *Test_Lis[]={testLis};
const u8 *battTestModLis[] = {(const u8 *)"时长",(const u8 *)"电压",(const u8 *)"放电电量",(const u8 *)"SOC",NULL,
                              (const u8 *)"Time",(const u8 *)"Volt",(const u8 *)"DisCh Cap",(const u8 *)"SOC",NULL};
void *BattTestModLis[]={battTestModLis};

/*************************************告警***************************************************/
const u8 * ALarmStatusFlag[]={(const u8 *)"告警",(const u8 *)"告警恢复",NULL,(const u8 *)"Alarm",(const u8 *)"Alarm recovery",NULL};
void * ALarmListStatus[]={ALarmStatusFlag};

const u8 * ALarmList[]={(const u8 *)"无",(const u8 *)"输出电压",(const u8 *)"电池SOC"
	                   ,(const u8 *)"A相电压",(const u8 *)"B相电压",(const u8 *)"C相电压"
										 ,(const u8 *)"A相电流",(const u8 *)"电池通信",(const u8 *)"电池单体电压"
										 ,(const u8 *)"交流频率"
										 ,(const u8 *)"缺A相" ,(const u8 *)"缺B相"  ,(const u8 *)"缺C相"    
	                   ,(const u8 *)"分路熔丝",(const u8 *)"分路",(const u8 *)"模块"
										 ,(const u8 *)"电池温度",(const u8 *)"本地分路"
										 ,(const u8 *)"电池下电",(const u8 *)"电池供电"
										
										 ,(const u8 *)"门禁",(const u8 *)"水浸",(const u8 *)"烟雾" ,(const u8 *)"防雷"
										 ,(const u8 *)"逆变器",(const u8 *)"环境温度"
										 ,(const u8 *)"市电输入",(const u8 *)"消防启动"
										 ,(const u8 *)"防雷开关"
										 ,(const u8 *)"电池熔丝",(const u8 *)"电池开关",(const u8 *)"熔丝(2)",(const u8 *)"无"//,(const u8 *)"交流输出"
                      ,NULL
										 ,(const u8 *)" ",(const u8 *)"OutputVolt",(const u8 *)"BattCurr"
	                   ,(const u8 *)"Volt A",(const u8 *)"Volt B",(const u8 *)"Volt C"
										 ,(const u8 *)"Curr A",(const u8 *)"Curr B",(const u8 *)"Curr C"
										 ,(const u8 *)"ACFreq"
										 ,(const u8 *)"Lack A" ,(const u8 *)"Lack B"  ,(const u8 *)"Lack C"    
	                   ,(const u8 *)"BranchFuse",(const u8 *)"Branch",(const u8 *)"Module"
										 ,(const u8 *)"Batt Temp",(const u8 *)"LLVD"
										 ,(const u8 *)"BLVD",(const u8 *)"BattSupply"
										
										 ,(const u8 *)"Door",(const u8 *)"Water",(const u8 *)"Smog" ,(const u8 *)"SPD"
										 ,(const u8 *)"INV",(const u8 *)"A/C"
										 ,(const u8 *)"ACInput",(const u8 *)"Fire Start"
										 ,(const u8 *)"SPD SW"
										 ,(const u8 *)"Batt Fuse",(const u8 *)"LoadFuse(1)",(const u8 *)"LoadFuse(2)",(const u8 *)" "//,(const u8 *)"交流输出"
                     ,NULL};

const u8 * ALarmnbList[]={(const u8 *)" ",(const u8 *)"1",(const u8 *)"2",(const u8 *)"3",(const u8 *)"4",										 
										      (const u8 *)"5",(const u8 *)"6",(const u8 *)"7",(const u8 *)"8",(const u8 *)"9",	
										      (const u8 *)"10",(const u8 *)"11",(const u8 *)"12",(const u8 *)"13",NULL,NULL	
										
};


const u8 * BehaviorList[]={(const u8 *)" ",(const u8 *)"过低",(const u8 *)"过高",(const u8 *)"异常",(const u8 *)"断开",(const u8 *)"下电"										 
										       ,(const u8 *)"故障", (const u8 *)"通信故障",(const u8 *)"停电",(const u8 *)"供电",(const u8 *)"低压",(const u8 *)"输入过高",
														 (const u8 *)"温度异常",NULL,
													 (const u8 *)" ",(const u8 *)" Low",(const u8 *)" High",(const u8 *)" Abnormal",(const u8 *)" OFF",(const u8 *)" Down"										 
										       ,(const u8 *)" Fault", (const u8 *)" COMMError",(const u8 *)" AC OFF",(const u8 *)" PowerSupply",
														(const u8 *)" InLow",(const u8 *)" InHigh",(const u8 *)"TempAbnormal",NULL};
										

void *AlarmMunklis[]={ALarmList,ALarmnbList,BehaviorList};


const u8 *removelist[]={(const u8 *)" ",(const u8 *)"清除",(const u8 *)"0K",NULL,(const u8 *)" ",(const u8 *)"Clear",(const u8 *)"0K",NULL};
void *RemoveList[]={removelist};

/*************************************工作模式***************************************************/
const u8 * Work_AC_Mode_Cur_List[]={(const u8 *)"    ",(const u8 *)"尖峰",(const u8 *)"高峰",(const u8 *)"平段",(const u8 *)"低谷",NULL,
	                                  (const u8 *)"    ",(const u8 *)"Peak",(const u8 *)"High",(const u8 *)"FlatSection",(const u8 *)"Valley",NULL};

const u8 *  workModList[]={(const u8 *)"浮充",(const u8 *)"均充",(const u8 *)"测试",(const u8 *)"放电"/*,(const u8 *)"停电"*/,NULL,
                           (const u8 *)"Float",(const u8 *)"Equal",(const u8 *)"Test",(const u8 *)"Discharge",/*(const u8 *)"Stop",*/NULL};
const u8 * workModList2[]={(const u8 *)"    ",(const u8 *)"削峰",NULL,(const u8 *)"    ",(const u8 *)"PeakClipping",NULL};
const u8 * workModList3[]={(const u8 *)"CL",(const u8 *)"  ",NULL,NULL};
const u8 * workModList4[]={(const u8 *)"  ",(const u8 *)"SL",NULL,NULL};
void *Worklis[]={workModList,Work_AC_Mode_Cur_List,workModList2,workModList3,workModList4};

const u8 * rangelist[]={(const u8 *)"/",(const u8 *)"100",(const u8 *)"200",(const u8 *)"300",(const u8 *)"400",(const u8 *)"500",
                                          (const u8 *)"600",(const u8 *)"700",(const u8 *)"800",(const u8 *)"900",(const u8 *)"1000",
                                          (const u8 *)"1100",(const u8 *)"1200",NULL,NULL};
void * RangeList[]={rangelist};

const u8 *  changemodlist[]={(const u8 *)"浮充",(const u8 *)"均充",(const u8 *)"测试",(const u8 *)"无",NULL,(const u8 *)"Float",(const u8 *)"Equal",(const u8 *)"Test",(const u8 *)" ",NULL};
              
void * ChangeModList[]={changemodlist};
 
const u8 * swlist[]={(const u8 *)"休眠",(const u8 *)"开机",(const u8 *)"关机",(const u8 *)"--",NULL,
	                   (const u8 *)"Sleep",(const u8 *)"on",(const u8 *)"off ",(const u8 *)"--",NULL};
const u8 * limtCurlist[]={(const u8 *)"限流",(const u8 *)"正常",(const u8 *)"故障",(const u8 *)"--",NULL,
	                         (const u8 *)"CL",(const u8 *)"Nor",(const u8 *)"Fau",(const u8 *)"--",NULL};
	
void *Workstatuslist[]={limtCurlist,swlist};

const u8 * swlist2[]={(const u8 *)"开机",(const u8 *)"关机",(const u8 *)"--",NULL,
	                    (const u8 *)"on",(const u8 *)"off ",(const u8 *)"--",NULL};

void *SwitchModule[]={ swlist2};

/***************************************错峰模式************************************************************************************/
const u8 * WorkACModeCurList[]={(const u8 *)"未定",(const u8 *)"尖峰",(const u8 *)"高峰",(const u8 *)"平段",(const u8 *)"低谷",NULL,
	                              (const u8 *)"Undefine",(const u8 *)"Peak",(const u8 *)"High",(const u8 *)"FlatSection",(const u8 *)"Valley",NULL};
void *ACWorkMode[] ={WorkACModeCurList};

/*************************************电池电流校准***************************************************/
const u8 * calibrationList[]={(const u8 *)"低点",(const u8 *)"高点",NULL,(const u8 *)"Low",(const u8 *)"High",NULL};
void *Calilis[]={calibrationList};

const u8 *phaselist[]={(const u8 *)"C相",(const u8 *)"A相",(const u8 *)"B相",NULL,(const u8 *)"Phase C",(const u8 *)"Phase A",(const u8 *)"Phase B",NULL};
void *PHlist[]={phaselist};

/***************************************电池下电模式************************************************************************************/
const u8 * battDownList[]={(const u8 *)"禁用",(const u8 *)"电压下电",(const u8 *)"时间下电",NULL,
	                         (const u8 *)"Disabled",(const u8 *)"Volt",(const u8 *)"Time",NULL};
	
void *BattDownLis[]={battDownList};

/***************************************远程本地下电模式************************************************************/
const u8 * userDownList[]={(const u8 *)"禁用下电",(const u8 *)"电压下电",(const u8 *)"时间下电"/*,(const u8 *)"电量下电",(const u8 *)"定时下电",(const u8 *)"免责下电"*/,(const u8 *)"手动下电",NULL,
	                         (const u8 *)"Disable",(const u8 *)"Volt",    (const u8 *)"Time",  /* (const u8 *)"Energy",*/   (const u8 *)"Manual",NULL };
void *userDownlis[]={userDownList};
 
/***************************************DI输入设置************************************************************/
const u8 * TriggerList[]={(const u8 *)"常开",(const u8 *)"常闭",(const u8 *)"禁用",NULL,(const u8 *)"NO",(const u8 *)"NC",(const u8 *)"Disable",NULL};

const u8 * ALarmStatusFlag2[]={(const u8 *)"未触发",(const u8 *)"已触发",NULL,(const u8 *)"NoTrigger",(const u8 *)"Trigger",NULL};
void *DiTriggerlist[]={TriggerList};

const u8 * ALarmList2[]={
										
										 (const u8 *)"门禁",(const u8 *)"水浸",(const u8 *)"烟雾" ,(const u8 *)"防雷"
										 ,(const u8 *)"风机",(const u8 *)"空调"
										 ,(const u8 *)"市电输入",(const u8 *)"消防启动"
										 ,(const u8 *)"防雷开关"
										 ,(const u8 *)"电池熔丝",(const u8 *)"电池开关",(const u8 *)"熔丝(2)",(const u8 *)"无"//,(const u8 *)"交流输出"
                     ,NULL
                      ,(const u8 *)"Door",(const u8 *)"Water",(const u8 *)"Smog" ,(const u8 *)"SPD"
										 ,(const u8 *)"FAN",(const u8 *)"A/C"
										 ,(const u8 *)"ACInput",(const u8 *)"Fire Start"
										 ,(const u8 *)"SPD SW"
										 ,(const u8 *)"Batt Fuse",(const u8 *)"LoadFuse(1)",(const u8 *)"LoadFuse(2)",(const u8 *)" "//,(const u8 *)"交流输出"
                     ,NULL};


void *DIsetlist[]={&ALarmList2};
void *ReLayerlist[]={ALarmnbList};
void *Behaviorlist[]={BehaviorList};
void *ALarmNblist[]={ALarmnbList};
void *AlarmStatuslist[]={ALarmnbList,ALarmStatusFlag2};

const u8 *outPutAlarmlist[]={(const u8 *)"无",(const u8 *)"输入故障告警",(const u8 *)"直流电压告警",(const u8 *)"模块故障告警",(const u8 *)"熔丝告警",(const u8 *)"环境告警",(const u8 *)"公共告警",
                             (const u8 *)"温度高告警",(const u8 *)"锂电池故障告警",(const u8 *)"启动加热",(const u8 *)"启动发电机",(const u8 *)"负载下电",(const u8 *)"电池下电",(const u8 *)"停电",
														 (const u8 *)"输出低压告警",(const u8 *)"门禁告警",(const u8 *)"烟雾告警",(const u8 *)"水浸告警",(const u8 *)"防雷器告警",NULL,
														 (const u8 *)" ",(const u8 *)"InputFault",(const u8 *)"OutputVolt",(const u8 *)"Module Fault",(const u8 *)"Fuse alarm",(const u8 *)"Environment",(const u8 *)"Public",
                             (const u8 *)"OverTemp",(const u8 *)"BattFault",(const u8 *)"StartHeating",(const u8 *)"StartEngine",(const u8 *)"LLVD",(const u8 *)"BLVD",(const u8 *)"AC_Stop",
                             (const u8 *)"LowOutVolit", (const u8 *)"Door",(const u8 *)"Smog",(const u8 *)"Water",(const u8 *)"SPD",NULL};

void *outAlarmList[]={outPutAlarmlist};														 
														 
														 
/***************************************三相单相***********************************************************/

const u8 *threeandonephlist[]={(const u8 *)"无",(const u8 *)"C相",(const u8 *)"B相",(const u8 *)"BC相",(const u8 *)"A相",(const u8 *)"AC相",(const u8 *)"AB相",(const u8 *)"ABC相",NULL
                              ,(const u8 *)"No Phase" ,(const u8 *)"Phase C",(const u8 *)"Phase B",(const u8 *)"Phase BC",(const u8 *)"Phase A",(const u8 *)"Phase AC",(const u8 *)"Phase AB",(const u8 *)"Phase ABC",NULL
};
void *ThreeAndOnephlist[]={threeandonephlist};

/***************************************用户配电校准***********************************************************/
const u8 *userAddrList[]={(const u8 *)"本地",(const u8 *)"1",(const u8 *)"2",(const u8 *)"3",(const u8 *)"4",NULL};
const u8 *userCHList[]={(const u8 *)"电池电流1",(const u8 *)"电池电流2",NULL,(const u8 *)"BattCurr1",(const u8 *)"BattCurr2",NULL};


void *UserList[]={userCHList};const u8 *userCHList2[]={(const u8 *)"用户电流1",(const u8 *)"用户电流2",NULL,(const u8 *)"UserCurr1",(const u8 *)"UserCurr2",NULL};

void *UserList2[]={&userCHList2};



const u8 *rangList[]={(const u8 *)"/",(const u8 *)"100",(const u8 *)"200",(const u8 *)"400",(const u8 *)"600",(const u8 *)"800",NULL,NULL};
void *RangList[]={rangList};

const u8 *PassWordList[]={(const u8 *)"0",(const u8 *)"1",(const u8 *)"2",(const u8 *)"3",(const u8 *)"4",										 
										      (const u8 *)"5",(const u8 *)"6",(const u8 *)"7",(const u8 *)"8",(const u8 *)"9",	
										      (const u8 *)"*",(const u8 *)"*",NULL,NULL	
										
};

const u8 * statuslist[]={(const u8 *)"无",(const u8 *)"预充",(const u8 *)"直充电",(const u8 *)"直放电",
                         (const u8 *)"BUCK充电",(const u8 *)"BOOST充电",(const u8 *)"BUCK放电",(const u8 *)"BOOST放电",(const u8 *)"待机",
                         (const u8 *)"告警",(const u8 *)"保护关机",(const u8 *)"故障关机",(const u8 *)"维护模式",
                         (const u8 *)"测试模式",(const u8 *)"休眠",(const u8 *)"异常",NULL};
void *StatuLis[]={statuslist};

void *PassList[]={PassWordList,PassWordList,PassWordList,PassWordList};



const u8 *langlList[]={(const u8 *)"中",(const u8 *)"En",NULL,NULL };

void *LANGList[]={langlList};

const u8 *protoclList[]={(const u8 *)"h52c0_F0",(const u8 *)"h52c0_F",NULL,NULL };
void *ProtoclList[]={protoclList};

void *Braodlist[]={PassWordList};
													
u8 *snlist[]={&gmSN[0]};
void * SNList[]={snlist,NULL,NULL};

u8 *ssnlist[]={&gsSN[0]};
void * SSNList[]={ssnlist,NULL,NULL};

u8 _sn=0;
u16 passWord=1234;

 void IintItemData(void)
 {
	   pdisPlayItem=(Item *)pvPortMalloc(sizeof(Item)*(20));
	   pdisDisPlayData=(u8 *)pvPortMalloc(sizeof(u8)*(30));
 }

 u8 SetScreenItem(Item *pItem,u8 *pContext=NULL,u8 *pContextEn=NULL,void * plink=NULL,u8 * pParalist=NULL,u8 CtrlType=0 )
{
static	Item *pset=NULL;
       if(pItem!=NULL)
			 {
				 pset=pItem;
			 }
			 if(pset==NULL) return 0;
			 
			 
			 
			 	 
			if((gsetEn==0)||(pContextEn==NULL))
			{			
				 pset->st_pContext=(u32)pContext;
			}
			else
			{
				 pset->st_pContext=(u32)pContextEn;
			}	 
			 
			 
			// pset->st_pContext=(u32)pContext;
			 pset->st_plink=plink;
			 pset->st_pParalist=pParalist;
			 pset->st_CtrlType=CtrlType;
			 pItem->dec=0;
			 pset++;
			 return 1;

	
	
}


void  SetScreenItemSelectFirst(Item *pItem)
{
	 pItem->dec=1;//设置进入界面后即为选择翻页
}


u8 setMenu(Item **ppItem)
{
	    if(ppItem==&pMainMenu)//菜单界面
		  {
							  pMainMenu=pdisPlayItem;
				 if(pMainMenu!=NULL)
				 { 
                     SetScreenItem(pMainMenu,   (u8 *)"设置"     ,( u8 *)"Set"             ,&passWord,(u8 *)(&pSetPara),NEXT_SCREEN);
					     			 SetScreenItem(NULL,        (u8 *)"实时告警"  ,(u8 *)"Alarm"           ,NULL,(u8 *)(&pALARMMenu),NEXT_SCREEN);//pSetPara
				             SetScreenItem(NULL,        (u8 *)"交流配电"  ,(u8 *)"AC Distribution" ,NULL,(u8 *)(&pACDMenu),NEXT_SCREEN);
				             SetScreenItem(NULL,        (u8 *)"整流模块"  ,(u8 *)"Rectifier Module",NULL,(u8 *)(&pSMRMenu),NEXT_SCREEN);
					           SetScreenItem(NULL,        (u8 *)"光伏模块"  ,(u8 *)"PV Module",NULL,(u8 *)(&pSCRMenu),NEXT_SCREEN);
										 SetScreenItem(NULL,        (u8 *)"逆变器"  ,(u8 *)"Inverter",NULL,(u8 *)(&pINVMenu),NEXT_SCREEN);
										 SetScreenItem(NULL,        (u8 *)"锂电信息"  ,(u8 *)"Batt Message",NULL,(u8 *)(&pBATTERYData),NEXT_SCREEN);		
					           SetScreenItem(NULL,        (u8 *)"用户配电"  ,(u8 *)"User Distribution",NULL,(u8 *)(&pUSRMenu),NEXT_SCREEN);
					           SetScreenItem(NULL,        (u8 *)"历史记录"  ,(u8 *)"History"          ,NULL,(u8 *)(&pRECORDMenu),NEXT_SCREEN);	
			 
					           SetScreenItem(NULL);//结束

					 return 1;
				 }
				 else
				 {
						return 0;
				 }			
	
			}
			else if(ppItem==&pSetPara)//设置界面
			{
				
					pSetPara=pdisPlayItem;
				if(pSetPara!=NULL)
				{
				   
				  SetScreenItem(pSetPara,   (u8 *)"参数设置" ,(u8 *)"Parameter Set" ,NULL,(u8 *)(&pSYSMenu),NEXT_SCREEN);
					SetScreenItem(NULL,       (u8 *)"工厂设置 ",(u8 *)"Factory Set ",NULL,(u8 *)(&pSysParaSetMenu),NEXT_SCREEN);//
					SetScreenItem(NULL,       (u8 *)"锂电设置 ",(u8 *)"Batt Set ",NULL,(u8 *)(&pBatterySetMenu),NEXT_SCREEN);//
					SetScreenItem(NULL,       (u8 *)"清除记录 ", (u8 *)"Clear Record ",NULL,(u8 *)(&pFactorySettingMenu),NEXT_SCREEN);
					SetScreenItem(NULL,       (u8 *)"系统信息 ", (u8 *)"Sys Information ",NULL,(u8 *)(&pSYSINFO),NEXT_SCREEN);
					SetScreenItem(NULL);//结束//14
					return 1;
			  }
			  else 
				   return 0;
			}
			
			else if(ppItem==&pSYSMenu)//参数设置界面
			{
				
					pSYSMenu=pdisPlayItem;
				if(pSYSMenu!=NULL)
				{
				   
		          SetScreenItem(pSYSMenu,(u8 *)"电池参数设置 ",(u8 *)"Batt parameter Set ",NULL,(u8 *)(&pBattParaSetMenu),NEXT_SCREEN);//
							SetScreenItem(NULL,    (u8 *)"电池均充设置 ",(u8 *)"Equal Set "         ,NULL,(u8 *)(&pBattBootSetMenu),NEXT_SCREEN);//
//							SetScreenItem(NULL,    (u8 *)"电池测试设置 ",(u8 *)"BattTestSet "       ,NULL,(u8 *)(&pBattTestSetMenu),NEXT_SCREEN);//
							SetScreenItem(NULL,    (u8 *)"节能参数设置 ",(u8 *)"SaveEnergy set "    ,NULL,(u8 *)(&pSavePowrSetMenu),NEXT_SCREEN);//
							SetScreenItem(NULL,    (u8 *)"告警参数设置 ",(u8 *)"AlarmParameterSet " ,NULL,(u8 *)(&pAlarmParaSetMenu),NEXT_SCREEN);//
							SetScreenItem(NULL,    (u8 *)"电池下电设置 ",(u8 *)"BLVD Set "          ,NULL,(u8 *)(&pBattDownParaSetMenu),NEXT_SCREEN);//
							SetScreenItem(NULL,    (u8 *)"分路下电设置 ",(u8 *)"LLVD Set "          ,NULL,(u8 *)(&pUsrDownParaSetMenu),NEXT_SCREEN);//
							SetScreenItem(NULL,    (u8 *)"输入告警设置 ",(u8 *)"InputAlarmSet"      ,NULL,(u8 *)(&pSetDIMenu),NEXT_SCREEN);
							SetScreenItem(NULL,    (u8 *)"输出告警设置 ",(u8 *)"OutputAlarm     "   ,NULL,(u8 *)(&pSetDOMenu),NEXT_SCREEN);
							SetScreenItem(NULL);//结束//14
					return 1;
			  }
			  else 
				   return 0;
			}
			else if(ppItem==&pSysParaSetMenu)//工厂设置界面
			{
				   pdisDisPlayData[0]=gGetEnergyDay;
				   pdisDisPlayData[1]=monitor_addr;
				   (*(u16*)&pdisDisPlayData[2])=gRateCurr;
				   (*(u16*)&pdisDisPlayData[4])=gdiverter;
				   pdisDisPlayData[6]=gbeeEnable;
				   pdisDisPlayData[7]=gSinglePhase;
				   pdisDisPlayData[8]=gcheckBatt;
			(*(u16*)&pdisDisPlayData[25])=ipPort;
				    pdisDisPlayData[27] = gprotocol;
				    pdisDisPlayData[28] = 0;
				    pdisDisPlayData[29] = gSetExternDo;
						(*(u16*)&pdisDisPlayData[30]) =gSetCurrent;
				
				   for(u8 i=0;i<4;i++)
					{
							pdisDisPlayData[9+i]=gIP[i];
							pdisDisPlayData[13+i]=gGW[i];
							pdisDisPlayData[17+i]=gMask[i];
							pdisDisPlayData[21+i]=gDNS[i];
						
					}
				
				
				 pSysParaSetMenu=pdisPlayItem;
				if(pSysParaSetMenu!=NULL)
				{
				   				
			   
					SetScreenItem(pSysParaSetMenu,    (u8 *)"时间设置 "           ,(u8 *)"TimeSet "           , NULL,(u8 *)(&pTimeMenu),NEXT_SCREEN);	
		      SetScreenItem(NULL,               (u8 *)"语言/Language     %l",    NULL                     , LANGList,&pdisDisPlayData[18],MODIFI_PARA);
//					SetScreenItem(NULL,               (u8 *)"模拟三相电压     ",    (u8 *)"VoltCalibration    " , NULL,(u8 *)(&ptestVol),NEXT_SCREEN);
					SetScreenItem(NULL,               (u8 *)"电压校准         "   ,(u8 *)"VoltCalibration    " , NULL,(u8 *)(&pCalibrationVMenu),NEXT_SCREEN);//
				//	SetScreenItem(NULL,               (u8 *)"电池电流校准     "   ,(u8 *)"BattCurrCalibration", NULL,(u8 *)(&pBattCalibrationMenu),NEXT_SCREEN);  
				  SetScreenItem(NULL,               (u8 *)"用户电流校准     "   ,(u8 *)"UserCurrCalibration", NULL,(u8 *)(&pCalibrationMenu)    ,NEXT_SCREEN);  
					SetScreenItem(NULL,               (u8 *)"电流板校准       "   ,(u8 *)"CurrBoardCalibration", NULL,(u8 *)(&pCalibrationBroadMenu),NEXT_SCREEN);
					SetScreenItem(NULL,               (u8 *)"模块电流补偿 %F.2A"   ,(u8 *)"ModCurCom %F.2A", &pdisDisPlayData[30],NULL,MODIFI_PARA|SCREEN_TWO_BYTE);
					SetScreenItem(NULL,               (u8 *)"抄表日       %D日", (u8 *)"Meter Date    %DDay", &pdisDisPlayData[0],NULL,MODIFI_PARA);       			 
					SetScreenItem(NULL,               (u8 *)"通信地址      %D",  (u8 *)"CommAddr      %D"   , &pdisDisPlayData[1],NULL,MODIFI_PARA);					
					SetScreenItem(NULL,               (u8 *)"模块限流点    %d%", (u8 *)"CurrLimit     %d%"  , &pdisDisPlayData[2],NULL,MODIFI_PARA|SCREEN_TWO_BYTE);
					SetScreenItem(NULL,               (u8 *)"分流器量程    %dA", (u8 *)"BranchRange   %dA"  , &pdisDisPlayData[4],NULL,MODIFI_PARA|SCREEN_TWO_BYTE);//
					SetScreenItem(NULL,               (u8 *)"禁用蜂鸣器    %l",  (u8 *)"DisableBuz    %l"   , OnOffLis,         &pdisDisPlayData[6],MODIFI_PARA);
					SetScreenItem(NULL,               (u8 *)"相位模式      %l",  (u8 *)"PhaseMode  %l"      , ThreeAndOnephlist,&pdisDisPlayData[7]     ,MODIFI_PARA);
					SetScreenItem(NULL,               (u8 *)"电池在线检测  %l",  (u8 *)"BattOnline    %l"   ,  OnOffLis,         &pdisDisPlayData[8],MODIFI_PARA);	
					SetScreenItem(NULL,               (u8 *)"Do测试        %l", (u8 *)"Do test        %l"   , OnOffLis,         &pdisDisPlayData[28],MODIFI_PARA);	
					SetScreenItem(NULL,               (u8 *)"IP Port      %d",     NULL                    , &pdisDisPlayData[25], NULL,MODIFI_PARA|SCREEN_TWO_BYTE);	
					SetScreenItem(NULL,               (u8 *)"IP:%D-%D-%D-%D" ,     NULL                    , &pdisDisPlayData[9], &gIP[0], MODIFI_PARA);	
					SetScreenItem(NULL,               (u8 *)"GW:%D-%D-%D-%D" ,     NULL                    , &pdisDisPlayData[13], &gGW[0], MODIFI_PARA);	
					SetScreenItem(NULL,               (u8 *)"SUB:%D-%D-%D-%D",     NULL                    , &pdisDisPlayData[17], &gMask[0], MODIFI_PARA);	
					SetScreenItem(NULL,               (u8 *)"DNS:%D-%D-%D-%D",     NULL                    , &pdisDisPlayData[21], &gDNS[0], MODIFI_PARA);	
					SetScreenItem(NULL,               (u8 *)"protocl     %l" ,     NULL                    , ProtoclList,&pdisDisPlayData[27],MODIFI_PARA);	
          SetScreenItem(NULL,               (u8 *)"net status   %D",		 NULL		                 , &connetstatus,NULL, NONE_DO);
					SetScreenItem(NULL,               (u8 *)"Extern Do    %l",		 NULL		                 , OnOffLis,         &pdisDisPlayData[29],MODIFI_PARA);
          SetScreenItem(NULL);//结束
					return 1; 
			  }
			  else 
				   return 0;
			
			}
			else if(ppItem==&pBatterySetMenu)
			{
					pBatterySetMenu=pdisPlayItem;

				if(pBatterySetMenu!=NULL)
				{
							SetScreenItem(pBatterySetMenu,(u8 *)"当前电池        %O/$O", (u8 *)"BattID  %O/$O", &battID, NULL, MODIFI_PARA);
		          SetScreenItem(NULL,(u8 *)"截止电压设置 %G.3V",(u8 *)"UV Vol Set %G.3V", &pdisDisPlayData[0], NULL,MODIFI_PARA|SCREEN_TWO_BYTE);//
							SetScreenItem(NULL,(u8 *)"恢复电压设置 %G.3V",(u8 *)"UVrecover Set %G.3V",&pdisDisPlayData[2], NULL,MODIFI_PARA|SCREEN_TWO_BYTE);//
							SetScreenItem(NULL,(u8 *)"SOC告警设置 %F.2%",(u8 *)"SOC warn Set %F.2%",&pdisDisPlayData[4], NULL,MODIFI_PARA|SCREEN_TWO_BYTE);//
							SetScreenItem(NULL,(u8 *)"电池截止SOC设置 %d%",(u8 *)"Batt Cutoff SOC %d%",&pdisDisPlayData[6], NULL,MODIFI_PARA|SCREEN_TWO_BYTE);//
					SetScreenItem(NULL);//结束
					return 1;
			  }
			  else 
				   return 0;
			}
//			else if(ppItem==&ptestVol)
//			{
//			(*(u16 *)&pdisDisPlayData[0])=200;
//			(*(u16 *)&pdisDisPlayData[2])=200;
//				 ptestVol=pdisPlayItem;
//				if(ptestVol!=NULL)
//				{
//			    SetScreenItem(ptestVol,           (u8 *)"A相电压    %F.2V", (u8 *)"H/W     V1.0",&pdisDisPlayData[0],NULL,MODIFI_PARA); 
//					SetScreenItem(NULL,           (u8 *)"C相电压      %F.2V", (u8 *)"H/W     V1.0",&pdisDisPlayData[2],NULL,MODIFI_PARA); 
//					SetScreenItem(NULL);//结束
//					return 1; 
//			  }
//			  else 
//				   return 0;
//			}
			
			else if(ppItem==&pSYSINFO)//监控信息界面
			{
				  for(u8 i=0;i<22;i++)
				{
					pdisDisPlayData[i]=0;
				}
				
				
				sprintf((char *)pdisDisPlayData,( const char *)"MAC:%x-%x-%x-%x-%x-%x",gMAC[0],gMAC[1],gMAC[2],gMAC[3],gMAC[4],gMAC[5]);
				
				 pSYSINFO=pdisPlayItem;
				if(pSYSINFO!=NULL)
				{
				   				
			    SetScreenItem(pSYSINFO,           (u8 *)"硬件版本 V1.0", (u8 *)"H/W     V1.0",NULL,NULL,NONE_DO);
					SetScreenItem(NULL,               (u8 *)"软件版本 V%F.2", (u8 *)"S/W     V%F.2",(u8*)&VerNB,NULL,NONE_DO|SCREEN_TWO_BYTE);
					SetScreenItem(NULL,               (u8 *)"字库版本 V%O.%O",(u8 *)"FontVer V%O.%O",(u8*)0x8040002,NULL,NONE_DO);
					SetScreenItem(NULL,               (u8 *)"C/SN:%l",    NULL,          SNList,         &_sn,                      0); 
          SetScreenItem(NULL,               (u8 *)"S/SN:%l",    NULL,          SSNList,         &_sn,                      0);
 					SetScreenItem(NULL,               pdisDisPlayData,    NULL,          0,         0,                      0); 
					SetScreenItem(NULL,               (u8 *)"WuXiGuangFu",    NULL,          0,         0,                      0); 
					SetScreenItem(NULL);//结束
					return 1; 
			  }
			  else 
				   return 0;
			
			}
			
			else if(ppItem==&pSavePowrSetMenu)//节能界面
			{
				
				 pSavePowrSetMenu=pdisPlayItem;
				if(pSavePowrSetMenu!=NULL)
				{
				   				
					SetScreenItem(pSavePowrSetMenu,(u8 *)"休眠         ",(u8 *)"Sleep         ", NULL,(u8*)(&pSleepMenu),NEXT_SCREEN);//
          SetScreenItem(NULL,            (u8 *)"错峰用电     ",(u8 *)"Stagger volt     ",  NULL,(u8*)(&pPeakShiftMenu),NEXT_SCREEN);//
//					SetScreenItem(NULL,            (u8 *)"市电削峰     ",(u8 *)"PeakClipping     ", NULL,(u8*)(&pPeakShaveMenu),NEXT_SCREEN);//
					SetScreenItem(NULL);//结束//14
					return 1;
			  }
			  else 
				   return 0;
			}
			else if(ppItem==&pALARMMenu)//告警界面
			{
//				   u8 *para8=(u8 *)tmpPara;
				    pdisDisPlayData[0]=0;
				    alarmCount[1]= alarmCount[0];
				   pALARMMenu=pdisPlayItem;
				   if(pALARMMenu!=NULL)
					 {
						  SetScreenItem(pALARMMenu,(u8 *)"告警数 :%O/$O" ,(u8 *)"Alarm number :%O/$O"   ,&alarmCount[1],NULL,MODIFI_PARA);
						  SetScreenItem(NULL, (u8 *)" %l%l%l"  , NULL  ,AlarmMunklis,alarmdisplay,0);
						  SetScreenItem(NULL, (u8 *)"%l" ,NULL  ,RemoveList,&pdisDisPlayData[0],MODIFI_PARA);
		          SetScreenItem(NULL);//结束
						  SetScreenItemSelectFirst(pALARMMenu);//设置为选择翻页
					 	 return 1;
			     }
			     else 
				   return 0;
				  
			}	
			else if(ppItem==&pDCDMenu)//直流配电界面（主界面）
		  {
                 
				   pdisDisPlayData[0]=gcourrentWorkStatus;
				   pdisDisPlayData[1]=ACRunMode;                  
				   pdisDisPlayData[2]=gPeakShaveOnoff;//削峰
				   pdisDisPlayData[3]=glimitflag;
				   pdisDisPlayData[4]=gsleepSucceedFlag;//休眠
						
				  *((u16*)&pdisDisPlayData[13])=0;
				 pDCDMenu=pdisPlayItem;
			 if(pDCDMenu!=NULL)
			 {
		
				  SetScreenItem(pDCDMenu,(u8 *)"%l  %l %l %l %l", NULL,     Worklis, pdisDisPlayData,NONE_DO); 
					SetScreenItem(NULL,   (u8 *)"直流电压    %F.2V",  (u8 *)"DCVolt    %F.2V",   &gpSysData[DCVOLTAGE], 0,SCREEN_TWO_BYTE);
					SetScreenItem(NULL,   (u8 *)"模块输出电流  %F.1A",  (u8 *)"ModuleCurr  %F.1A",    &gpSysData[LOADCURR],  0,SCREEN_TWO_BYTE);
          SetScreenItem(NULL,   (u8 *)"逆变器交流电流 %F.1A",  (u8 *)"InvACCurr  %F.1A",    (u8*)&pdisDisPlayData[6], 0,SCREEN_TWO_BYTE);
				 //					SetScreenItem(NULL,   (u8 *)"负载电流    %F.1A",  (u8 *)"LoadCurr   %F.1A",    &gpSysData[USER_CURR], 0,SCREEN_TWO_BYTE);
					SetScreenItem(NULL,   (u8 *)"电池总电流    %F.1A" ,  (u8 *)"BattCurr   %F.1A" ,   &gpSysData[TOTAL_BATTI],0,SCREEN_TWO_BYTE);//BATT_SOC
//			if(battGroud==1)
//			{	
//				SetScreenItem(NULL,   (u8 *)"电池电流    %F.1A" ,  (u8 *)"BattCurr   %F.1A" ,   &gpSysData[TOTAL_BATTI],0,SCREEN_TWO_BYTE);//BATT_SOC
//			}
//			else
//			{
//				SetScreenItem(NULL,   (u8 *)"电池电流1    %F.1A" ,  (u8 *)"BattCurr1   %F.1A" ,   &gpSysData[BATT_CURR1],0,SCREEN_TWO_BYTE);//BATT_SOC
//				SetScreenItem(NULL,   (u8 *)"电池电流2    %F.1A" ,  (u8 *)"BattCurr2   %F.1A" ,   &gpSysData[BATT_CURR2],0,SCREEN_TWO_BYTE);//BATT_SOC
//			}
//				 
//				 
//				 
//					SetScreenItem(NULL,   (u8 *)"电池SOC     %F.2%" ,(u8 *)"SOC        %F.2%",      &gpSysData[BATT_SOC],0,SCREEN_TWO_BYTE);//
//					SetScreenItem(NULL,   (u8 *)"放电电量    %F.1Ah" ,(u8 *)"Disch Cap  %F.1Ah",			  &pMonitor->m_vailDischarge,0,SCREEN_TWO_BYTE);
//				  SetScreenItem(NULL,   (u8 *)"后备时间    %F.1min",(u8 *)"BackupTime %F.1min",  	&pdisDisPlayData[13],0,SCREEN_TWO_BYTE);
   			  SetScreenItem(NULL,   (u8 *)"温度    %F.2℃" ,(u8 *)"Temp       %F.2℃",		  &gpSysData[ENV_TEMP],0,SCREEN_TWO_BYTE);//
//				  SetScreenItem(NULL,   (u8 *)"湿度         %D%"   ,(u8 *)"HUM        %D%",			    &gpSysData[HUMIDITY],0,SCREEN_TWO_BYTE);
					SetScreenItem(NULL);//结束
				 return 1;
			 }
			 else 
				 return 0;
		 }
			else if(ppItem==&pSMRMenu)//整流模块界面
			{
				  pSMRMenu=pdisPlayItem;
				  pdisDisPlayData[13]=0;//开关机电动标志，由第6条菜单触发
				for(u8 i=0;i<12;i++)
				{
					pdisDisPlayData[i]=0;

				}
				pdisDisPlayData[1]=2;
		

				  SetScreenItem(pSMRMenu,(u8 *)"当前模块        %O/$O",(u8 *)"CurrModule       %O/$O",  &ModuleOnlineMessage[4],0,MODIFI_PARA);
          SetScreenItem(NULL,    (u8 *)"工作状态  %l/%l"      ,(u8 *)"WorkStatus   %l/%l"    ,  Workstatuslist,&pdisDisPlayData[0],NONE_DO);	//0 1	
          SetScreenItem(NULL,    (u8 *)"输出 %F.2V  %F.2A"    ,(u8 *)"Out %F.2V  %F.2A",(u8*)&pdisDisPlayData[2],  NULL,SCREEN_TWO_BYTE);//2 3 4 5	
				  SetScreenItem(NULL,   (u8 *)"输入 %F.1V  %F.2A"     ,(u8 *)"In %F.1V  %F.2A",(u8*)&pdisDisPlayData[6],  NULL,SCREEN_TWO_BYTE);// 6 7 8 9	
				  SetScreenItem(NULL,   (u8 *)"温度     %F.2℃"       ,(u8 *)"Temp     %F.2℃",	(u8*)&pdisDisPlayData[10],0,SCREEN_TWO_BYTE);		
          SetScreenItem(NULL,   (u8 *)" %l"                   ,NULL                  ,        SwitchModule,&pdisDisPlayData[12],MODIFI_PARA);	//0 1	 extern u32 reInitCount;
				  SetScreenItem(NULL,   (u8 *)" %F.0"                  ,NULL                  ,      (u8*)&reInitCount,NULL,SCREEN_FOUR_BYTE);	
					SetScreenItem(NULL);//结束
				 SetScreenItemSelectFirst(pSMRMenu);//设置为选择翻页
			 	 return 1;

			
			}
      else if(ppItem==&pSCRMenu)//光伏模块界面
			{
				  pSCRMenu=pdisPlayItem;
				  pdisDisPlayData[13]=0;//开关机电动标志，由第6条菜单触发
				for(u8 i=0;i<12;i++)
				{
					pdisDisPlayData[i]=0;

				}
				pdisDisPlayData[1]=2;
		

				  SetScreenItem(pSCRMenu,(u8 *)"当前模块        %O/$O",(u8 *)"CurrModule       %O/$O",  &ModuleOnlineMessage[4],0,MODIFI_PARA);
          SetScreenItem(NULL,    (u8 *)"工作状态  %l/%l"      ,(u8 *)"WorkStatus   %l/%l"    ,  Workstatuslist,&pdisDisPlayData[0],NONE_DO);	//0 1	
          SetScreenItem(NULL,    (u8 *)"输出 %F.2V  %F.2A"    ,(u8 *)"Out %F.2V  %F.2A",(u8*)&pdisDisPlayData[2],  NULL,SCREEN_TWO_BYTE);//2 3 4 5	
				  SetScreenItem(NULL,   (u8 *)"输入 %F.1V  %F.2A"     ,(u8 *)"In %F.1V  %F.2A",(u8*)&pdisDisPlayData[6],  NULL,SCREEN_TWO_BYTE);// 6 7 8 9	
				  SetScreenItem(NULL,   (u8 *)"温度     %F.2℃"       ,(u8 *)"Temp     %F.2℃",	(u8*)&pdisDisPlayData[10],0,SCREEN_TWO_BYTE);		
          SetScreenItem(NULL,   (u8 *)" %l"                   ,NULL                  ,        SwitchModule,&pdisDisPlayData[12],MODIFI_PARA);	//0 1	 extern u32 reInitCount;
				  SetScreenItem(NULL,   (u8 *)" %F.0"                  ,NULL                  ,      (u8*)&reInitCount,NULL,SCREEN_FOUR_BYTE);	
					SetScreenItem(NULL);//结束
				 SetScreenItemSelectFirst(pSCRMenu);//设置为选择翻页
			 	 return 1;

			
			}
			else if(ppItem==&pACDMenu)//交流配电界面
		  {    
				

				 pACDMenu=pdisPlayItem;
			 if(pACDMenu!=NULL)
			 {

									 SetScreenItem(pACDMenu,(u8 *)"A相电压   %F.2V", (u8 *)"Volt A   %F.2V",   &pgACmointor->st_Ua,NULL,SCREEN_TWO_BYTE);
									 SetScreenItem(NULL,   (u8 *)"B相电压   %F.2V",  (u8 *)"Volt B   %F.2V",   &pgACmointor->st_Ub,NULL,SCREEN_TWO_BYTE);
									 SetScreenItem(NULL,   (u8 *)"C相电压   %F.2V",  (u8 *)"Volt C   %F.2V",   &pgACmointor->st_Uc,NULL,SCREEN_TWO_BYTE);
									 SetScreenItem(NULL,   (u8 *)"A相电流   %F.2A",  (u8 *)"Curr A   %F.2A",    &pgACmointor->st_Ia,NULL,SCREEN_TWO_BYTE);
									 SetScreenItem(NULL,   (u8 *)"B相电流   %F.2A",  (u8 *)"Curr B   %F.2A",  &pgACmointor->st_Ib,NULL,SCREEN_TWO_BYTE);
									 SetScreenItem(NULL,   (u8 *)"C相电流   %F.2A",  (u8 *)"Curr C   %F.2A", &pgACmointor->st_Ic,NULL,SCREEN_TWO_BYTE);
									 SetScreenItem(NULL,   (u8 *)"A相功率   %F.2KW", (u8 *)"Power A    %F.2KW",  &pgACmointor->st_Pa,NULL,SCREEN_TWO_BYTE);
									 SetScreenItem(NULL,   (u8 *)"B相功率   %F.2KW", (u8 *)"Power B    %F.2KW", &pgACmointor->st_Pb,NULL,SCREEN_TWO_BYTE);
									 SetScreenItem(NULL,   (u8 *)"C相功率   %F.2KW", (u8 *)"Power C    %F.2KW", &pgACmointor->st_Pc,NULL,SCREEN_TWO_BYTE);
									 

							 SetScreenItem(NULL,   (u8 *)"电能  %G.1KWH", (u8 *)"Energy %G.1KWH", &pgACmointor->st_totalenergy,NULL,SCREEN_FOUR_BYTE);
							 SetScreenItem(NULL,   (u8 *)"频率   %F.1Hz", (u8 *)"Freq   %F.1Hz" ,   &pgACmointor->st_Frq,NULL,SCREEN_TWO_BYTE);
               SetScreenItem(NULL);//结束     
				 return 1;
			 }
			  else 
				 return 0;
			 
		 }
			else if(ppItem==&pBATTERYData)//锂电池参数界面
			{
				battID[0]=1;
				//if(battID[0]==0 || battID[0]>battID[1]) battID[0]=1;   // keep last selected battery, do not force 1
				pBATTERYData=pdisPlayItem;
				
			
				
				if(pBATTERYData!=NULL)
				{
						SetScreenItem(pBATTERYData,(u8 *)"当前电池        %O/$O", (u8 *)"BattID  %O/$O", &battID, NULL, MODIFI_PARA);
//						SetScreenItem(NULL,(u8 *)"总线电压    %F.2V",      (u8 *)"Bus Volt  %F.2V",      &pdisDisPlayData[0],  NULL, SCREEN_TWO_BYTE);
						SetScreenItem(NULL,(u8 *)"在线时间    %d",      (u8 *)"Batt Volt %F.2V",      &pdisDisPlayData[22],  NULL, SCREEN_TWO_BYTE);
						SetScreenItem(NULL,(u8 *)"电池电压    %F.2V",      (u8 *)"Batt Volt %F.2V",      &pdisDisPlayData[2],  NULL, SCREEN_TWO_BYTE);
						SetScreenItem(NULL,(u8 *)"电池电流    %F.2A",      (u8 *)"Batt Curr %F.2A",      &pdisDisPlayData[4],  NULL, SCREEN_TWO_BYTE);
//						SetScreenItem(NULL,(u8 *)"Ibat        %F.2A",      (u8 *)"Ibat      %F.2A",      &pdisDisPlayData[32], NULL, SCREEN_TWO_BYTE);
//						SetScreenItem(NULL,(u8 *)"充放状态    %l",         (u8 *)"Charge/Dischg %l",       StatuLis,             NULL, MODIFI_PARA);
						SetScreenItem(NULL,(u8 *)"SOC         %F.2%",      (u8 *)"SOC       %F.2%",      &pdisDisPlayData[12], NULL, SCREEN_TWO_BYTE);
						SetScreenItem(NULL,(u8 *)"SOH         %F.2%",      (u8 *)"SOH       %F.2%",      &pdisDisPlayData[14], NULL, SCREEN_TWO_BYTE);					
						SetScreenItem(NULL,(u8 *)"电池温度    %F.1℃",        (u8 *)"Batt Temp %F.1℃",        &pdisDisPlayData[8],  (u8 *)(&pBattTmpMenu), NEXT_SCREEN|SCREEN_TWO_BYTE);

					
					//						SetScreenItem(NULL,(u8 *)"电池芯数    %D个",       (u8 *)"Cell Count  %D",         &pdisDisPlayData[10], NULL, MODIFI_PARA);

						
						SetScreenItem(NULL,(u8 *)"单体电压 %F.3-%F.3V",    (u8 *)"CellVolt %F.3-%F.3V",   &pdisDisPlayData[16], (u8 *)(&pBattCellVMenu), NEXT_SCREEN|SCREEN_TWO_BYTE);
//						SetScreenItem(NULL,(u8 *)"额定容量    %F.2AH",     (u8 *)"Rated Cap   %F.2AH",     &pdisDisPlayData[16],  NULL, SCREEN_TWO_BYTE);
//						SetScreenItem(NULL,(u8 *)"MOS充闭合   %l",          (u8 *)"MOS Charge %l",          OnOffLis,             NULL, MODIFI_PARA);
//						SetScreenItem(NULL,(u8 *)"MOS放闭合   %l",          (u8 *)"MOS Discharge %l",       OnOffLis,             NULL, MODIFI_PARA);
//						SetScreenItem(NULL,(u8 *)"放电电流    %F.2A",      (u8 *)"Discharge Curr %F.2A",   &pdisDisPlayData[22], NULL, SCREEN_TWO_BYTE);
						//SetScreenItem(NULL,(u8 *)"剩余时间      %dMIN",  (u8 *)"Remain Time %dMIN",    &pdisDisPlayData[24], NULL, SCREEN_TWO_BYTE);

						SetScreenItem(NULL);//结束
						SetScreenItemSelectFirst(pBATTERYData);//设置为选择翻页
						return 1;
				}
				else
				{
					return 0;
				}
			}
			else if(ppItem==&pINVMenu)//逆变器界面
			{
				pINVMenu=pdisPlayItem;
				for(u8 i=0;i<14;i++)
				{
					pdisDisPlayData[i]=0;
				}

				
				   if(pINVMenu!=NULL)
			 {
						SetScreenItem(pINVMenu,   (u8 *)"直流输入电压  %F.1V",(u8 *)"DC InVol    %F.1V",              &pdisDisPlayData[12],0,SCREEN_TWO_BYTE);
						SetScreenItem(NULL,    (u8 *)"交流输入电压   %F.1V",(u8 *)"AC InVol    %F.1V",              &pdisDisPlayData[0],0,SCREEN_TWO_BYTE);
						SetScreenItem(NULL,    (u8 *)"交流输入频率  %F.1Hz",    (u8 *)"InFreq  %F.1Hz", &pdisDisPlayData[2],0,SCREEN_TWO_BYTE); 
					  SetScreenItem(NULL,    (u8 *)"交流输出电压 %F.1V",     (u8 *)"OutVol %F.1V",   &pdisDisPlayData[4],0,SCREEN_TWO_BYTE); 
				    SetScreenItem(NULL,    (u8 *)"交流输出电流   %F.1A",     (u8 *)"OutCurr  %F.1A",   &pdisDisPlayData[6],0,SCREEN_TWO_BYTE); 	
						SetScreenItem(NULL,    (u8 *)"输出功率      %F.1kW",     (u8 *)"OutPower   %F.1kW",   &pdisDisPlayData[8],0,SCREEN_TWO_BYTE); 	
				    SetScreenItem(NULL,    (u8 *)"散热器温度   %F.1℃",     (u8 *)"HeatsinkTemp %F.1℃",   &pdisDisPlayData[10],0,SCREEN_TWO_BYTE); 	
						SetScreenItem(NULL);
				 		 return 1;
			 }
			  else 
				{
					return 0;
				}

			}
			

			else if(ppItem==&pUSRMenu)//用户单元界面
			{
				
				
				 *((u16 *)&pdisDisPlayData[0])=0;//计推算百分比用
	   
				 pdisDisPlayData[2]=1;//选择分路
				if(usart3ConnetTimeOut>0)
	     {
				 pdisDisPlayData[3]=4;// 分路总数
			 }
			 else if(usart3ConnetTimeOut==0)
			 { 
				  pdisDisPlayData[3]=2;// 分路总数
			 }
				
					*((u16 *)&pdisDisPlayData[4])=gDCdistribution.pst_I[0];
					*((u32 *)&pdisDisPlayData[6])=gDCdistribution.pst_enerqy[0];
					
					
					
				
			//	pdisDisPlayData[3]+=2;//加上本地2分路
				pUSRMenu=pdisPlayItem;
				   if(pUSRMenu!=NULL)
			 {
				 
				 
				 SetScreenItem(pUSRMenu,   (u8 *)"用户分路     %O/$D",(u8 *)"Branch     %O/$D",              &pdisDisPlayData[2],0,MODIFI_PARA);
				    SetScreenItem(NULL,    (u8 *)"电流  %F.1A",     (u8 *)"Curr    %F.1A",   &pdisDisPlayData[4],0,SCREEN_TWO_BYTE); 	
						SetScreenItem(NULL,    (u8 *)"电量  %G.1KWH",    (u8 *)"Energy  %G.1KWH", &pdisDisPlayData[6],0,SCREEN_FOUR_BYTE); 
					  SetScreenItem(NULL,    (u8 *)"百分比 %F.1%",     (u8 *)"PCT %F.1%",   &pdisDisPlayData[0],0,SCREEN_TWO_BYTE); 

				 	SetScreenItem(NULL);
				 SetScreenItemSelectFirst(pUSRMenu);
				 		 return 1;
			 }
			  else 
				 return 0;
			 }
		  else if(ppItem==&pBattParaSetMenu)//电池参数界面
			{


				
				
				
			   u16 *para16=(u16 *)pdisDisPlayData;
				 para16[0]=gSetfloatV;
				 para16[1]=gSetequalV;
				 para16[2]=gtmpFactor16;
			   para16[3]=gSetBattC;
         para16[4]=gSetBattLimitPerC;
				
				 para16[7]=Rec_Vol;
				
				 para16[13] = gOcrdiffV;//2627

				 u8 *para8=(u8 *)&para16[5];
				 para8[0]=pMonitor->m_workMode;
				 para8[1]=gtmpCompEn;
				 para8[2]=battGroud;
				  
			
		
				
				 pBattParaSetMenu=pdisPlayItem;
				if(pBattParaSetMenu!=NULL)
				{
				   
					SetScreenItem(pBattParaSetMenu,(u8 *)"手动工作模式 %l ",(u8 *)"Manual %l ",ChangeModList,&para8[0],MODIFI_PARA);//
					SetScreenItem(NULL,           (u8 *)"浮充电压      %F.2V ",(u8 *)"Float volt   %F.2V ",& para16[0],(u8*)&gSetfloatV,MODIFI_PARA|SCREEN_TWO_BYTE);//
					SetScreenItem(NULL,           (u8 *)"均充电压      %F.2V ",(u8 *)"Equal volt   %F.2V ",& para16[1],(u8*)&gSetequalV,MODIFI_PARA|SCREEN_TWO_BYTE);//
					SetScreenItem(NULL,           (u8 *)"整流上限电压 %G.3V",(u8 *)"Max REC volt %G.3V ",& para16[7],(u8*)&Rec_Vol,MODIFI_PARA|SCREEN_TWO_BYTE);//	
					SetScreenItem(NULL,           (u8 *)"光伏压差   %F.3V",(u8 *)"PV vol diff %F.3V ",& para16[13],(u8*)&gOcrdiffV,MODIFI_PARA|SCREEN_TWO_BYTE);//
					SetScreenItem(NULL,           (u8 *)"温度补偿使能  %l"    ,(u8 *)"TempCompEn  	 %l",OnOffLis,  &para8[1],MODIFI_PARA|SCREEN_TWO_BYTE);
         	SetScreenItem(NULL,           (u8 *)"温补系数      %dmV/℃",(u8 *)"Temp ratio   %dmV/℃",& para16[2],(u8*)&gtmpFactor16,MODIFI_PARA|SCREEN_TWO_BYTE);
					
					SetScreenItem(NULL,            (u8 *)"总电池容量   %dAh" ,(u8 *)"Batt Cap      %dAh" ,&para16[3],(u8 *)&gSetBattC,MODIFI_PARA);
					SetScreenItem(NULL            ,(u8 *)"总电池限流   %F.2C",(u8 *)"BattCurrLimit %F.2C",&para16[4],(u8 *)&gSetBattLimitPerC,MODIFI_PARA|SCREEN_TWO_BYTE);
					SetScreenItem(NULL,            (u8 *)"电池组数     %D"   ,(u8 *)"Batt NO.      %D"   ,& para8[2],&battGroud,MODIFI_PARA);
					SetScreenItem(NULL);//结束//14
					return 1;
			  }
			  else 
				   return 0;
			}
		 
		 
		  else if(ppItem==&pBattTestSetMenu)//电池测试界面
			{
				
				

				    pdisDisPlayData[0]=gtestPeriodEnable;
				    pdisDisPlayData[1]=gtestPeriod;
				    //pdisDisPlayData[2]=gtestTimeout;
				    (*(u16 *)(&pdisDisPlayData[10])) = gtestTimeout;
				    pdisDisPlayData[12] = BTC_Low;			
				
				    (*(u16 *)(&pdisDisPlayData[3]))=gtestV;
				    pdisDisPlayData[5]=gbattTestMod;
				
				 (*(u16 *)(&pdisDisPlayData[6]))= gBattDisCap;
         (*(u16 *)(&pdisDisPlayData[8]))= gBattDisSoc;
				
				 pBattTestSetMenu=pdisPlayItem;
				if(pBattTestSetMenu!=NULL)
				{
				   				
				   				
					SetScreenItem(pBattTestSetMenu,       (u8 *)"周期放电测试   %l " ,  (u8 *)"CycelTestEn   %l "   ,OnOffLis,&pdisDisPlayData[0],MODIFI_PARA);//
					SetScreenItem(NULL,                   (u8 *)"测试周期      %D天" ,  (u8 *)"TestCycle     %DDay" ,  & pdisDisPlayData[1],NULL,MODIFI_PARA);//
					SetScreenItem(NULL,                   (u8 *)"测试模式     %l"    ,  (u8 *)"TestMod    %l"    ,BattTestModLis,&pdisDisPlayData[5],MODIFI_PARA);
					SetScreenItem(NULL,                   (u8 *)"测试时长     %F.1小时",(u8 *)"TestTime      %F.1H"   , & pdisDisPlayData[10],NULL,MODIFI_PARA|SCREEN_TWO_BYTE);//
					SetScreenItem(NULL,                   (u8 *)"测试结束电压 %F.2V" ,  (u8 *)"TestEndVolt   %F.2V" , & pdisDisPlayData[3],(u8*)&gtestV,MODIFI_PARA|SCREEN_TWO_BYTE);//	
					SetScreenItem(NULL,                   (u8 *)"放电电量     %G.1AH",(u8 *)"Disch Cap     %G.1AH" , & pdisDisPlayData[6],(u8*)&gBattDisCap,MODIFI_PARA|SCREEN_TWO_BYTE);
					SetScreenItem(NULL,                   (u8 *)"剩余SOC      %F.2%" ,(u8 *)"SOC           %F.2%" , & pdisDisPlayData[8],(u8*)&gBattDisSoc,MODIFI_PARA|SCREEN_TWO_BYTE);
								
					SetScreenItem(NULL,                   (u8 *)"测试结果     %l" ,   (u8 *)"Test_results  %l" , Test_Lis,&pdisDisPlayData[12],SCREEN_TWO_BYTE);
					SetScreenItem(NULL,                   (u8 *)"清除告警     %l" ,   (u8 *)"ClearAlarm    %l "   ,OnOffLis,&pdisDisPlayData[13],MODIFI_PARA);//					
					SetScreenItem(NULL);//结束//14
					return 1;
			  }
			  else 
				   return 0;
			}
			else if(ppItem==&pBattBootSetMenu)//电池均充界面
			{
				
						

				   
				     pdisDisPlayData[0]=gAutoPeriod;
				     pdisDisPlayData[1]=gstartdelay;
				     pdisDisPlayData[2]=genddelay;
				
				    (*(u16 *)&pdisDisPlayData[3])=gSetStartBRI;
				    (*(u16 *)(&pdisDisPlayData[5]))=gSetEndBRI;
				      pdisDisPlayData[7]=gequalTimeMax;
				     pdisDisPlayData[9]=gAutoBootEnable;
		         pdisDisPlayData[10]=gbootBattCap;
				  pBattBootSetMenu=pdisPlayItem;
				if(pBattBootSetMenu!=NULL)
				{
				 
					
				  SetScreenItem(pBattBootSetMenu,(u8 *)"自动均充     %l ",   (u8 *)"AutoEqual    %l ",OnOffLis,&pdisDisPlayData[9],MODIFI_PARA);//遥控//19
					SetScreenItem(NULL,            (u8 *)"均充周期     %D天",  (u8 *)"Cycle        %DDay",&pdisDisPlayData[0],(u8 *)&gAutoPeriod,MODIFI_PARA);
					SetScreenItem(NULL,            (u8 *)"均充时长     %D小时",(u8 *)"Equal Time   %DH",& pdisDisPlayData[7],NULL,MODIFI_PARA);
					SetScreenItem(NULL,            (u8 *)"最小放电时长 %D分",  (u8 *)"MinDischTime %DMin", & pdisDisPlayData[10],NULL,MODIFI_PARA);
					SetScreenItem(NULL,            (u8 *)"均充启动系数 %F.2C" ,(u8 *)"StartFactor  %F.2C" ,& pdisDisPlayData[3],(u8 *)&gSetStartBRI,  MODIFI_PARA|SCREEN_TWO_BYTE);
					SetScreenItem(NULL,            (u8 *)"均充结束系数 %F.2C", (u8 *)"EndFactor    %F.2C", & pdisDisPlayData[5],(u8 *)&gSetEndBRI,  MODIFI_PARA|SCREEN_TWO_BYTE);
					SetScreenItem(NULL,            (u8 *)"均充启动延时 %D分",  (u8 *)"StartDelay   %Dmin",& pdisDisPlayData[1],(u8 *)&gstartdelay,MODIFI_PARA);
					SetScreenItem(NULL,            (u8 *)"均充结束延时 %D分",  (u8 *)"EndDelay   %Dmin",& pdisDisPlayData[2],(u8 *)&genddelay,MODIFI_PARA);			
					SetScreenItem(NULL);//结束//14
					return 1;
			  }
			  else 
				   return 0;
			}
				else if(ppItem==&pAlarmParaSetMenu)//告警参数设置界面
			{
								

				(*(u16 *)&pdisDisPlayData[0])=gInOwrVLimit;
				(*(u16 *)&pdisDisPlayData[2])=gInOverVLimit;      
				(*(u16 *)&pdisDisPlayData[4])=gInOverILimit;		 
        (*(u16 *)&pdisDisPlayData[6])=gOutOwrVLimit;
				(*(u16 *)&pdisDisPlayData[8])=gOutOverVLimit;
				(*(u16 *)&pdisDisPlayData[10])=gOverFLimit;
				(*(u16 *)&pdisDisPlayData[12])=gOwrFLimit;
				(*(u16 *)&pdisDisPlayData[14])=ghtemp;
				(*(u16 *)&pdisDisPlayData[16])=gltemp;
				(*(u16 *)&pdisDisPlayData[18])=goutPutOwrV;
				(*(u16 *)&pdisDisPlayData[20])=LowSOC;
				(*(u16 *)&pdisDisPlayData[22])=HighLoadCurr;
				(*(u16 *)&pdisDisPlayData[24])=BDIAlarmValue;	
				(*(u16 *)&pdisDisPlayData[26])=Over_ChargeCurrent;					
			 pAlarmParaSetMenu=pdisPlayItem;
				if(pAlarmParaSetMenu!=NULL)
				{
				   				
					  				
					SetScreenItem(pAlarmParaSetMenu ,   (u8 *)"输入欠压    %F.2V",  (u8 *)"Input V-L    %F.2V",&pdisDisPlayData[0],(u8*)&gInOwrVLimit,MODIFI_PARA|SCREEN_TWO_BYTE);
		                    SetScreenItem(NULL,   (u8 *)"输入过压    %F.2V",  (u8 *)"Input V-H    %F.2V",&pdisDisPlayData[2],(u8*)&gInOverVLimit,MODIFI_PARA|SCREEN_TWO_BYTE);
												SetScreenItem(NULL,   (u8 *)"输入过流    %F.2A",  (u8 *)"Input I-H    %F.2A",&pdisDisPlayData[4],(u8*)&gInOverILimit,MODIFI_PARA|SCREEN_TWO_BYTE);
												SetScreenItem(NULL,   (u8 *)"电池低压    %F.2V",  (u8 *)"BattVoltLow  %F.2V",&pdisDisPlayData[6],(u8*)&gOutOwrVLimit,MODIFI_PARA|SCREEN_TWO_BYTE);
												SetScreenItem(NULL,   (u8 *)"输出过压    %F.2V",  (u8 *)"Output V-H   %F.2V",&pdisDisPlayData[8],(u8*)&gOutOverVLimit,MODIFI_PARA|SCREEN_TWO_BYTE);
												SetScreenItem(NULL,   (u8 *)"输出欠压    %F.2V",  (u8 *)"Output V-L   %F.2V",&pdisDisPlayData[18],(u8*)&goutPutOwrV,MODIFI_PARA|SCREEN_TWO_BYTE);
												SetScreenItem(NULL,   (u8 *)"频率上限    %F.2Hz", (u8 *)"FreqHigh     %F.2Hz",&pdisDisPlayData[10],(u8*)&gOverFLimit,MODIFI_PARA|SCREEN_TWO_BYTE);
												SetScreenItem(NULL,   (u8 *)"频率下限    %F.2Hz", (u8 *)"FreqLow      %F.2Hz",&pdisDisPlayData[12],(u8*)&gOwrFLimit,MODIFI_PARA|SCREEN_TWO_BYTE);
												SetScreenItem(NULL,   (u8 *)"电池温度高  %F.2℃",     (u8 *)"Batt TH      %F.2℃",&pdisDisPlayData[14],(u8*)&ghtemp,MODIFI_PARA|SCREEN_TWO_BYTE);
												SetScreenItem(NULL,   (u8 *)"电池温度低  %F.2℃",     (u8 *)"Batt TL      %F.2℃",&pdisDisPlayData[16],(u8*)&gltemp,MODIFI_PARA|SCREEN_TWO_BYTE);
					
												SetScreenItem(NULL,   (u8 *)"电池SOC低   %F.2%",  (u8 *)"SOC_Low      %F.2%",&pdisDisPlayData[20],(u8*)&LowSOC,MODIFI_PARA|SCREEN_TWO_BYTE);
												SetScreenItem(NULL,   (u8 *)"负载电流高  %F.1A",  (u8 *)"LoadCurrHigh %F.1A",&pdisDisPlayData[22],(u8*)&HighLoadCurr,MODIFI_PARA|SCREEN_TWO_BYTE);		
												SetScreenItem(NULL,   (u8 *)"放电不平衡  %F.1A",(u8 *)"BDIAlarmValue %F.1A",&pdisDisPlayData[24],(u8*)&BDIAlarmValue,MODIFI_PARA|SCREEN_TWO_BYTE);	
												SetScreenItem(NULL,   (u8 *)"充电过流值  %F.1A",(u8 *)"Over_ChargeI  %F.1A",&pdisDisPlayData[26],(u8*)&Over_ChargeCurrent,MODIFI_PARA|SCREEN_TWO_BYTE);						
												SetScreenItem(NULL);//结束
					return 1;
			  }
			  else 
				   return 0;
			}
			
			 else if(ppItem==&pBattDownParaSetMenu)//电池下电参数设置界面
			{

								

				      pdisDisPlayData[0]=gbattDownMod;
              *((u16 *)(&pdisDisPlayData[1]))=gdownV;
				      *((u16 *)(&pdisDisPlayData[3]))=gbattDownTime;
				      *((u16 *)(&pdisDisPlayData[5]))=recoverbat;
						  pBattDownParaSetMenu=pdisPlayItem;
				if(pBattDownParaSetMenu!=NULL)
				{
				   				
				  SetScreenItem(pBattDownParaSetMenu ,   (u8 *)"%l",NULL,BattDownLis,&pdisDisPlayData[0],MODIFI_PARA);//gbattDownMod
		      SetScreenItem(NULL,   (u8 *)"下电电压  %F.2V" ,   (u8 *)"DownVolt  %F.2V" ,&pdisDisPlayData[1],(u8*)&gdownV,MODIFI_PARA|SCREEN_TWO_BYTE);
					SetScreenItem(NULL,   (u8 *)"恢复电压  %F.2V" ,   (u8 *)"Recovery  %F.2V" ,&pdisDisPlayData[5],(u8*)&recoverbat,MODIFI_PARA|SCREEN_TWO_BYTE);
          SetScreenItem(NULL,   (u8 *)"下电延迟  %d分钟",   (u8 *)"Delay     %dmin",&pdisDisPlayData[3], (u8*)&gbattDownTime,MODIFI_PARA);
          SetScreenItem(NULL);//结束
					return 1;
			  }
			  else 
				   return 0;
			}
			
		   	else if(ppItem==&pUsrDownParaSetMenu)//用户下电参数设置界面
			{   
				  pdisDisPlayData[0]=1;
				  u16 *precoverV=&recoverV1;
				  pdisDisPlayData[1]=gDcParam0[pdisDisPlayData[0]-1].st_downModle; 
				 (*(u16 *)(&pdisDisPlayData[2]))=gDcParam0[pdisDisPlayData[0]-1].st_LDVoltage;
				 (*(u16 *)(&pdisDisPlayData[4]))=gDcParam1[pdisDisPlayData[0]-1].st_LDDelay;
         (*(u16 *)(&pdisDisPlayData[6]))=gDcParam1[pdisDisPlayData[0]-1].st_LDEnergy;
				  pdisDisPlayData[8]=gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecEnable;
				   pdisDisPlayData[9]=gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStarHour;
				   pdisDisPlayData[10]=gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStarMin;
				    
				   pdisDisPlayData[11]=gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStopHour;
				   pdisDisPlayData[12]=gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStopMin;
				    (*(u16 *)(&pdisDisPlayData[13]))=precoverV[0];
				
				
				
				 pUsrDownParaSetMenu=pdisPlayItem;
				if(pUsrDownParaSetMenu!=NULL)
				{
				   				
					SetScreenItem(pUsrDownParaSetMenu ,   (u8 *)"配电分路    %D",          (u8 *)"Branch    %D",         &pdisDisPlayData[0],0,MODIFI_PARA);
					SetScreenItem(NULL,   (u8 *)"%l" ,                       NULL,                       userDownlis, &pdisDisPlayData[1] ,MODIFI_PARA);
					SetScreenItem(NULL,   (u8 *)"下电电压    %F.2V",       (u8 *)"DownVolt    %F.2V",&pdisDisPlayData[2],0,SCREEN_TWO_BYTE|MODIFI_PARA);
					SetScreenItem(NULL,   (u8 *)"恢复电压    %F.2V",       (u8 *)"Recovery    %F.2V",     &pdisDisPlayData[13],0,SCREEN_TWO_BYTE|MODIFI_PARA);
					SetScreenItem(NULL,   (u8 *)"下电时间    %F.1分钟",    (u8 *)"Delay    %F.1min",      &pdisDisPlayData[4],0,SCREEN_TWO_BYTE|MODIFI_PARA);
					
					
//					SetScreenItem(NULL,   (u8 *)"定时下电使能     %l",   OnOffLis, &pdisDisPlayData[8]/*timeDownEnable*/,MODIFI_PARA);
//					SetScreenItem(NULL,   (u8 *)"开始定时    %DH:%DM",     &pdisDisPlayData[9],0,MODIFI_PARA);
//					SetScreenItem(NULL,   (u8 *)"结束定时    %DH:%DM",    &pdisDisPlayData[11],0,MODIFI_PARA);
					

					
					 SetScreenItemSelectFirst(pUsrDownParaSetMenu);//设置为选择翻页
          SetScreenItem(NULL);//结束
					return 1;
			  }
			  else 
				   return 0;
			
			}	
			else if(ppItem==&pSetDIMenu)//DI设置页面
			{
 				        pdisDisPlayData[0]=gInPutAlarm[LocalInPutNb[0]-1].st_AlarmType;
  				      pdisDisPlayData[1]=gInPutAlarm[LocalInPutNb[0]-1].st_AlarmTrigger;
                pdisDisPlayData[2]=gInPutAlarm[LocalInPutNb[0]-1].st_InputNb;
                pdisDisPlayData[3]=gInPutAlarm[LocalInPutNb[0]-1].st_behavior;	
				   u16 diMask=1;
				       if((gDiInPutFlag&(diMask<<(LocalInPutNb[0]-1)))==0)
				             LocalInPutNb[1]=0;
							 else
				             LocalInPutNb[1]=1;
				   pSetDIMenu=pdisPlayItem;
				   if(pSetDIMenu!=NULL)
					 {
						 	 SetScreenItem(pSetDIMenu    , (u8 *)"DI:%l 告警:$l",  (u8 *)"DI:%l warn:$l", AlarmStatuslist,LocalInPutNb,MODIFI_PARA);//注DI序号从1开始，到12
						    SetScreenItem(NULL       , (u8 *)"告警类型    %l", (u8 *)"AlarmType  %l",  DIsetlist,&pdisDisPlayData[0],MODIFI_PARA);
						    SetScreenItem(NULL       , (u8 *)"触发型式    %l", (u8 *)"Trigger    %l", DiTriggerlist,&pdisDisPlayData[1],MODIFI_PARA);
						    SetScreenItem(NULL       , (u8 *)"告警号  %l",     (u8 *)"AlarmNO.   %l",ALarmNblist, &pdisDisPlayData[2],MODIFI_PARA);		  
				        SetScreenItem(NULL);//结束
						 SetScreenItemSelectFirst(pSetDIMenu);//设置为选择翻页
						return 1;
			  }
			  else 
				   return 0;
			}
			
			else if(ppItem==&pSetDOMenu)//DO设置页面
			{
				       pdisDisPlayData[0]=1;
              // pdisDisPlayData[1]=gInPutAlarm[0].st_behavior;	
				      pdisDisPlayData[1]=gDoType[0];
				   pSetDOMenu=pdisPlayItem;
				   if(pSetDOMenu!=NULL)
					 {
						SetScreenItem(pSetDOMenu    , (u8 *)"继电器:%D "  , (u8 *)"Relayer:%D "  ,&pdisDisPlayData[0],0,MODIFI_PARA);//注DI序号从1开始，到12
						    SetScreenItem(NULL       , (u8 *)"%l" ,                   NULL       ,outAlarmList,&pdisDisPlayData[1],MODIFI_PARA);
				        SetScreenItem(NULL);//结束
						return 1;
			  }
			  else 
				   return 0;
			}
			else if(ppItem==&pSleepMenu)//休眠参数界面  
			{
				

				      pdisDisPlayData[0]=gSleepOnoff;
				      pdisDisPlayData[1]=sleepWait;
				      pdisDisPlayData[2]=gsleepMinCount;
				      pdisDisPlayData[3]=gsleepLoadRate;
				      pdisDisPlayData[4]=gsleepWakeupLoadRate;
				      pdisDisPlayData[5]=gsleepTurnPeriod;
//							pdisDisPlayData[6]=gsleepBattTestTime;
				     *((u16 *)(&pdisDisPlayData[7]))=gsleepBattTestPeriod;
				
				  pSleepMenu=pdisPlayItem;
					if(pSleepMenu!=NULL)
				{
				   
          SetScreenItem(pSleepMenu,(u8 *)"使能          %l" ,   (u8 *)"SleepEn        %l" , OnOffLis,&pdisDisPlayData[0],MODIFI_PARA);//	
          SetScreenItem(NULL,      (u8 *)"休眠暂停      %l"  ,  (u8 *)"StopSleep      %l"  ,OnOffLis,&pdisDisPlayData[1],MODIFI_PARA);						
					SetScreenItem(NULL,      (u8 *)"基数          %D" ,   (u8 *)"MinModule      %D" , &pdisDisPlayData[2],(u8*)&gsleepMinCount,MODIFI_PARA);
					SetScreenItem(NULL,      (u8 *)"休眠带载率    %D%" ,   (u8 *)"StartLoadRate  %D%" , &pdisDisPlayData[3],(u8*)&gsleepLoadRate,MODIFI_PARA);
					SetScreenItem(NULL,      (u8 *)"唤醒带载率    %D%" ,   (u8 *)"ExitLoadRate   %D%" ,&pdisDisPlayData[4],(u8*)&gsleepWakeupLoadRate,MODIFI_PARA);				
					SetScreenItem(NULL,      (u8 *)"轮换周期      %D小时" ,(u8 *)"RotationCycle  %DH" ,  &pdisDisPlayData[5],(u8*)&gsleepTurnPeriod,MODIFI_PARA);
					SetScreenItem(NULL,      (u8 *)"测试周期      %d秒" ,  (u8 *)"Test Cycle     %ds" ,&pdisDisPlayData[7],(u8*)&gsleepBattTestPeriod,MODIFI_PARA);
          SetScreenItem(NULL);//结束
					return 1;
			  }
			  else 
				   return 0;
			}
			else if(ppItem==&pPeakShiftMenu)//错峰界面
			{
							
				pdisDisPlayData[0]=gWorkShiftMode;
				*((u16 *)(&pdisDisPlayData[1]))=gsafedisV;
				*((u16 *)(&pdisDisPlayData[3]))=gdisDeep;
				*((u16 *)(&pdisDisPlayData[5]))=gSetBattLimitPerCTrough;
				*((u16 *)(&pdisDisPlayData[7]))=gSetBattLimitPerCPeak;
				*((u16 *)(&pdisDisPlayData[9]))=gSetBattLimitPerCSpike;
				*((u16 *)(&pdisDisPlayData[11]))=gSetBattLimitPerCNormal;
				
				  pPeakShiftMenu=pdisPlayItem;
				if(pPeakShiftMenu!=NULL)
				{
					
					

				   				
					SetScreenItem(pPeakShiftMenu,   (u8 *)"错峰使能   %l" ,(u8 *)"Stagger Peak   %l" ,OnOffLis, &pdisDisPlayData[0],MODIFI_PARA);
		      SetScreenItem(NULL,   (u8 *)"安全放电电压  %F.2V"     ,(u8 *)"Safe volt   %F.2V"     , &pdisDisPlayData[1],(u8*)&gsafedisV ,MODIFI_PARA|SCREEN_TWO_BYTE);
          SetScreenItem(NULL,   (u8 *)"电池放电深度  %F.2%"     ,(u8 *)"Dis Depth   %F.2%"     ,  &pdisDisPlayData[3],(u8*)&gdisDeep,MODIFI_PARA|SCREEN_TWO_BYTE);
					SetScreenItem(NULL,   (u8 *)"时段设置"                ,(u8 *)"TimeSet"                ,NULL,(u8*)(&pPeakTimeMenu),NEXT_SCREEN);
					SetScreenItem(NULL   ,(u8 *)"低谷限流系数 %F.2C"      ,(u8 *)"ValleyLimit %F.2C",& pdisDisPlayData[5],(u8 *)&gSetBattLimitPerCTrough,MODIFI_PARA|SCREEN_TWO_BYTE);
					SetScreenItem(NULL   ,(u8 *)"高峰限流系数 %F.2C"      ,(u8 *)"HighLimit   %F.2C",& pdisDisPlayData[7],(u8 *)&gSetBattLimitPerCPeak,MODIFI_PARA|SCREEN_TWO_BYTE);
					SetScreenItem(NULL   ,(u8 *)"尖峰限流系数 %F.2C"      ,(u8 *)"PeakLimit   %F.2C",& pdisDisPlayData[9],(u8 *)&gSetBattLimitPerCSpike,MODIFI_PARA|SCREEN_TWO_BYTE);
					SetScreenItem(NULL   ,(u8 *)"正常限流系数 %F.2C"      ,(u8 *)"NormalLimit %F.2C",& pdisDisPlayData[11],(u8 *)&gSetBattLimitPerCNormal,MODIFI_PARA|SCREEN_TWO_BYTE);     
          SetScreenItem(NULL);//结束
					return 1;
			  }
			  else 
				   return 0;
			}
				else if(ppItem==&pPeakTimeMenu)//错峰时段界面
			{

        pdisDisPlayData[0]=setPeakKey0;
				pdisDisPlayData[1]=setPeakKey1;
				pPeakTimeMenu=pdisPlayItem;
				if(pPeakTimeMenu!=NULL)
				{
				  
					SetScreenItem(pPeakTimeMenu ,   (u8 *)"当前时段       %O/%O" 	,(u8 *)"Time interval  %O/%O" 	,pdisDisPlayData, NULL,MODIFI_PARA);
					SetScreenItem(NULL,   (u8 *)"日期段  %O/%O-$O/$O"              ,(u8 *)"Date     %O/%O-$O/$O"    ,&pdisDisPlayData[2],NULL,MODIFI_PARA);
					SetScreenItem(NULL,   (u8 *)"时间段  %O:%O-$O:$O"              ,(u8 *)"Time     %O:%O-$O:$O"    ,&pdisDisPlayData[6],NULL,MODIFI_PARA);
          SetScreenItem(NULL,   (u8 *)"模式  %l"                         ,(u8 *)"Model    %l"             ,ACWorkMode, &pdisDisPlayData[10],MODIFI_PARA);
          SetScreenItem(NULL);//结束
					SetScreenItemSelectFirst(pPeakTimeMenu);//设置为选择翻页
					return 1;
			  }
			  else 
				   return 0;
			}	
			else if(ppItem==&pPeakShaveMenu)//削峰界面
			{
				
								

								 
								 pdisDisPlayData[0]=gPeakShaveOnoff;
								 	*((u16 *)(&pdisDisPlayData[1]))=gPeakShavePowerSpike;
									*((u16 *)(&pdisDisPlayData[3]))=gPeakShavePowerPeak;
									*((u16 *)(&pdisDisPlayData[5]))=gPeakShavePowerNormal;
									*((u16 *)(&pdisDisPlayData[7]))=gPeakShavePowerTrough;
								  *((u16 *)(&pdisDisPlayData[9]))=gAcRateP;
									pdisDisPlayData[11]=gAcPhase;
									
								 
						 pPeakShaveMenu=pdisPlayItem;
				
				if(pPeakShaveMenu!=NULL)
				{
				   				
					          SetScreenItem(pPeakShaveMenu ,   (u8 *)"启用             %l"     , (u8 *)"Enable      %l"     ,OnOffLis,& pdisDisPlayData[0],MODIFI_PARA);
		                SetScreenItem(NULL,   (u8 *)"尖峰限功率  %F.2Kw"    , (u8 *)"PeakPower   %F.2Kw"    ,&pdisDisPlayData[1],(u8*)&gPeakShavePowerSpike ,MODIFI_PARA|SCREEN_TWO_BYTE);//尖峰时段交流限功率值
                    SetScreenItem(NULL,   (u8 *)"高峰限功率  %F.2Kw"    , (u8 *)"HighPower   %F.2Kw"    ,&pdisDisPlayData[3],(u8*)&gPeakShavePowerPeak ,MODIFI_PARA|SCREEN_TWO_BYTE);//高峰时段交流限功率值
					          SetScreenItem(NULL,   (u8 *)"平段限功率  %F.2Kw"    , (u8 *)"NormalPower %F.2Kw"    ,&pdisDisPlayData[5],(u8*)&gPeakShavePowerNormal ,MODIFI_PARA|SCREEN_TWO_BYTE);//平段时段交流限功率值
					          SetScreenItem(NULL,   (u8 *)"低谷限功率  %F.2Kw"    , (u8 *)"ValleyPower %F.2Kw"    ,&pdisDisPlayData[7],(u8*)&gPeakShavePowerTrough ,MODIFI_PARA|SCREEN_TWO_BYTE);//低谷时段交流限功率值
					          SetScreenItem(NULL,   (u8 *)"空调功率    %F.2Kw"    , (u8 *)"A/C POWER   %F.2Kw"     ,&pdisDisPlayData[9],(u8*)&gAcRateP ,MODIFI_PARA|SCREEN_TWO_BYTE);//空调额定功率
					          SetScreenItem(NULL,   (u8 *)"空调相位    %l"        , (u8 *)"A/C phase   %l"        , PHlist,&pdisDisPlayData[11] ,MODIFI_PARA);//空调交流相位

          SetScreenItem(NULL);//结束
					return 1;
			  }
			  else 
				   return 0;
			}
	else if(ppItem==&pCalibrationMenu)//电流校准界面
			{


							pdisDisPlayData[3]=0;//校准通道 
							*((u16 *)(&pdisDisPlayData[4]))=*((s16 *)&gpSysData[BATT_CURR1]);
							 pdisDisPlayData[6]=0;//使能通道 
							 pdisDisPlayData[7]=0xFF;//ch 
								*((u16 *)(&pdisDisPlayData[8]))=10000;
						    *((u16 *)(&pdisDisPlayData[10]))=10;
						 pCalibrationMenu=pdisPlayItem;
						if(pCalibrationMenu!=NULL)
						{
											
							 SetScreenItem(pCalibrationMenu ,(u8 *)"%l"                ,NULL,UserList2    , &pdisDisPlayData[3],MODIFI_PARA);
							SetScreenItem(NULL              ,(u8 *)"模块电流: %F.1A",(u8 *)"RefCurr: %F.1A", &gpSysData[LOADCURR],0,SCREEN_TWO_BYTE);
							 SetScreenItem(NULL             ,(u8 *)"校准电流: %F.1A",(u8 *)"CalCurr: %F.1A",&pdisDisPlayData[4],0,SCREEN_TWO_BYTE);//
							 SetScreenItem(NULL             ,(u8 *)"量程    : %l"   ,(u8 *)"Range  : %l"   ,RangList,&pdisDisPlayData[0],MODIFI_PARA);
							 SetScreenItem(NULL             ,(u8 *)"零点    : %d"   ,(u8 *)"Zero   : %d"   ,&pdisDisPlayData[8],NULL,MODIFI_PARA|SCREEN_TWO_BYTE);
               SetScreenItem(NULL,   (u8 *)"置零:  %l",         (u8 *)"Zero:        %l",OnOffLis,&pdisDisPlayData[2],MODIFI_PARA);								
							 SetScreenItem(NULL             ,(u8 *)"%F.3V/%F.3V"   ,NULL,   &pdisDisPlayData[10]  ,NULL,SCREEN_TWO_BYTE);
							 SetScreenItem(NULL);//结束
								SetScreenItemSelectFirst(pCalibrationMenu);//设置为选择翻页
							return 1;
						}
						else 
							 return 0;


			}
			else if(ppItem==&pCalibrationVMenu)//电压校准界面
			{
				
				    pdisDisPlayData[0]=0;//进入设校准界面，设置为低点
				    *((u16 *)(&pdisDisPlayData[1]))=5000;//设置初始校准值
				
				 pCalibrationVMenu=pdisPlayItem;
				if(pCalibrationVMenu!=NULL)
				{
				   				
				
				
					 SetScreenItem(pCalibrationVMenu ,(u8 *)"校准电压: %F.2V",(u8 *)"Volt: %F.2V",&gpSysData[DCVOLTAGE],0,SCREEN_TWO_BYTE);
		                 // SetScreenItem(NULL,   (u8 *)"参考点: %l",     (u8 *)"RefPoint: %l",Calilis,&pdisDisPlayData[0],MODIFI_PARA);
                      SetScreenItem(NULL,   (u8 *)"校准值: %F.2V",  (u8 *)"Valu: %F.2V",&pdisDisPlayData[1],NULL,MODIFI_PARA|SCREEN_TWO_BYTE);
           SetScreenItem(NULL);//结束
					return 1;
			  }
			  else 
				   return 0;
			
			}
			else if(ppItem==&pCalibrationBroadMenu)//电池电流校准界面
			{
				    

						for(u8 i=0; i<10;i++)
						{
								pdisDisPlayData[i] = 0;
						}
						
						 pdisDisPlayData[0] = 1;
						 pCalibrationBroadMenu=pdisPlayItem;
						if(pCalibrationBroadMenu!=NULL)
						{
								SetScreenItem(pCalibrationBroadMenu ,(u8 *)"%D",(u8 *)"%D", &pdisDisPlayData[0], NULL,MODIFI_PARA);
								SetScreenItem(NULL   ,(u8 *)"校准电流: %F.1A",(u8 *)"CalibrationCurr: %F.1A",&pdisDisPlayData[2],0,SCREEN_TWO_BYTE);	
								SetScreenItem(NULL   ,(u8 *)"高点电流: %F.1A",  (u8 *)"HighPointCurr: %F.1A",&pdisDisPlayData[4],0,SCREEN_TWO_BYTE|MODIFI_PARA);					
								SetScreenItem(NULL   ,(u8 *)"低点电流: %F.1A",   (u8 *)"LowPointCurr: %F.1A",&pdisDisPlayData[6],0,SCREEN_TWO_BYTE|MODIFI_PARA);	
								SetScreenItem(NULL);//结束
								SetScreenItemSelectFirst(pCalibrationMenu);//设置为选择翻页
							return 1;
						}
						else 
							 return 0;
			
			}		
			else if(ppItem==&pBattCalibrationMenu)//电池电流校准
			{
						 pBattCalibrationMenu=pdisPlayItem;
				
				
				      pdisDisPlayData[0]=0;	
							*(u16 *)&pdisDisPlayData[1]=gk[0];
							pdisDisPlayData[3]=0;
							pdisDisPlayData[4]=0;
						  pdisDisPlayData[5]=0;
				      pdisDisPlayData[6]=0;
				      pdisDisPlayData[7]=0;
				      pdisDisPlayData[8]=0;
						  pdisDisPlayData[9]=0;
				      pdisDisPlayData[10]=0;
				       pdisDisPlayData[11]=0;
				       pdisDisPlayData[12]=0;
							
							if(pBattCalibrationMenu!=NULL)
							{
												
							
								SetScreenItem(pBattCalibrationMenu ,(u8 *)"%l",       NULL,         UserList, &pdisDisPlayData[3],MODIFI_PARA);
								 SetScreenItem(NULL,   (u8 *)"分流器量程: %l",    (u8 *)"BranchRange: %l",RangeList,&pdisDisPlayData[4],MODIFI_PARA);
								 SetScreenItem(NULL   ,(u8 *)"校准电流:  %F.1A",  (u8 *)"Curr:        %F.1A",&pdisDisPlayData[5],0,SCREEN_TWO_BYTE);//
								 SetScreenItem(NULL,   (u8 *)"模块电流:  %F.1A",  (u8 *)"RefCurr:     %F.1A",        &gpSysData[LOADCURR],0,SCREEN_TWO_BYTE);
								 SetScreenItem(NULL,   (u8 *)"增益:  %F.2",       (u8 *)"Gain:        %F.2",&pdisDisPlayData[1],NULL,MODIFI_PARA|SCREEN_TWO_BYTE);
								 SetScreenItem(NULL,   (u8 *)"零点:  %l",         (u8 *)"Zero:        %l",OnOffLis,&pdisDisPlayData[0],MODIFI_PARA);	
                 SetScreenItem(NULL,   (u8 *)"%F.3V/%F.3V",            NULL,          &pdisDisPlayData[7],NULL,SCREEN_TWO_BYTE|NONE_DO);	
                 SetScreenItem(NULL,   (u8 *)"实测电流:  %F.1A",  (u8 *)"RealCurr:    %F.1A", &pdisDisPlayData[11],NULL,MODIFI_PARA|SCREEN_TWO_BYTE);								
								 SetScreenItem(NULL);//结束
								return 1;
							}
							else 
								 return 0;

				
			}
		   else if(ppItem==&pTimeMenu)//时间设置界面
			{
				
				 pTimeMenu=pdisPlayItem;
				if(pTimeMenu!=NULL)
				{
				   				
					SetScreenItem(pTimeMenu ,   (u8 *)"%d年%d月%d日 ",(u8 *)"%d-%d-%d ",pdisDisPlayData,NULL,MODIFI_PARA);
		      SetScreenItem(NULL,         (u8 *)"%d时%d分%d秒 ",(u8 *)"%d:%d:%d ",&pdisDisPlayData[6],NULL,MODIFI_PARA);
          SetScreenItem(NULL);//结束
					return 1;
			  }
			  else 
				   return 0;
			
			}
				else if(ppItem==&pRECORDMenu)//事件记录界面
			{
				
				pRECORDMenu=pdisPlayItem;
				if(pRECORDMenu!=NULL)
				{
					

					  SetScreenItem(pRECORDMenu,   (u8 *)"告警记录 ",    (u8 *)"WarnRecord ",NULL,(u8 *)(&pAlarmRecordMenu),NEXT_SCREEN);//0
		        SetScreenItem(NULL,   (u8 *)"抄表记录 ",    (u8 *)"MeteRecord ",NULL,(u8 *)(&pPowrRecordMenu),NEXT_SCREEN);//1 
					  SetScreenItem(NULL,   (u8 *)"电池测试记录 ",(u8 *)"BattTestRecord",NULL,(u8 *)(&pBattRecordMenu),NEXT_SCREEN);
					 
		        SetScreenItem(NULL);//结束//2
					return 1;
			  }
			  else 
				   return 0;
			}
			else if(ppItem==&pAlarmRecordMenu)//告警事件记录界面
			{
				
				pAlarmRecordMenu=pdisPlayItem;
				if(pAlarmRecordMenu!=NULL)
				{
				   u16 *para16=(u16 *)pdisDisPlayData;
					 u16 *recordTime=&para16[2];
					 u8 *alarmRecordType=(u8 *)&recordTime[6];
					
					
					
					 preAlarmCount=-1;
					  para16[0]=1;//设置进入告警记录界面时都指向第一条

    				para16[1]=galarmRecordMax;//
					
					for(u8 i=0;i<6;i++)//12byte
					 recordTime[i]=0;
					
						for(u8 i=0;i<4;i++)
					 alarmRecordType[i]=0;//4byte
						
					
						SetScreenItem(pAlarmRecordMenu,(u8 *)"当前记录    %o/$o",(u8 *)"CurrRecord     %o/$o",para16,NULL,MODIFI_PARA);//3告警记录条目控制
  		      SetScreenItem(NULL,(u8 *)"%d/%d/%d %d:%d:%d",            NULL,                       recordTime,NULL,0);//4告警记录日期时间
					  SetScreenItem(NULL,(u8 *)"%l",                           NULL,                       ALarmListStatus,&alarmRecordType[3],0);//告警状态
					  SetScreenItem(NULL,(u8 *)"%l%l%l",                       NULL,                       AlarmMunklis,alarmRecordType,0);//告警记录
			      SetScreenItem(NULL);//结束//6
						SetScreenItemSelectFirst(pAlarmRecordMenu);//设置为选择翻页
					return 1;
			  }
			  else 
				   return 0;
			}
      else if(ppItem==&pPowrRecordMenu)//抄表事件记录界面
			{


				
				 u16 *para16=(u16 *)pdisDisPlayData;
				  para16[0]=1;
				  para16[1]=genergyDateRecordMax;
				
				preDayCount=-1;
				
				
				pPowrRecordMenu=pdisPlayItem;
				if(pPowrRecordMenu!=NULL)
				{
				   
					SetScreenItem(pPowrRecordMenu,(u8 *)"当前记录     %o/$o",(u8 *)"CurrRecord      %o/$o",&para16[0],NULL,MODIFI_PARA);//7记录条目控制0123
					SetScreenItem(NULL,(u8 *)"%d/%D/%D %D:%D:%D",              NULL,                       &pdisDisPlayData[4],NULL,0);//记录日期时间 456789A
					SetScreenItem(NULL,(u8 *)"总电量: %G.1KWH",              (u8 *)"Energy: %G.1KWH",      &pdisDisPlayData[11],NULL,SCREEN_FOUR_BYTE);//9交流电能11 12 13 14
					/*
//					SetScreenItem(NULL,(u8 *)"电量1: %F.1KWH",&pdisDisPlayData[15],NULL,SCREEN_FOUR_BYTE);//10用户1电能 15 16 17 18
//					SetScreenItem(NULL,(u8 *)"百分比： %F.1%",&pdisDisPlayData[19],NULL,SCREEN_FOUR_BYTE);//19 20 21 22
//					SetScreenItem(NULL,(u8 *)"电量2: %F.1KWH",&pdisDisPlayData[23],NULL,SCREEN_FOUR_BYTE);//11用户2电能 //23 24 25 26
//					SetScreenItem(NULL,(u8 *)"百分比： %F.1%",&pdisDisPlayData[27],NULL,SCREEN_FOUR_BYTE);		//27 28 29 30
					*/
					SetScreenItem(NULL);//结束//14
					SetScreenItemSelectFirst(pPowrRecordMenu);//设置为选择翻页
					return 1;
			  }
			  else 
				   return 0;
			}
				else if(ppItem==&pBattRecordMenu)//电池测试记录界面
			{

				
				 u16 *para16=(u16 *)pdisDisPlayData;
				  para16[0]=1;
				  para16[1]=gdisBattRecordMax;
				
				preBattTestCount=-1;
				
				pBattRecordMenu=pdisPlayItem;
				if(pBattRecordMenu!=NULL)
				{
				   
					SetScreenItem(pBattRecordMenu,(u8 *)"当前记录     %o/$o",(u8 *)"record %o/$o",&para16[0],NULL,MODIFI_PARA);//7记录条目控制
					SetScreenItem(NULL,(u8 *)"S:%d/%D/%D %D:%D:%D"         ,(u8 *)"S:%d/%D/%D %D:%D:%D",&pdisDisPlayData[4],NULL,0);//8记录日期时间
					SetScreenItem(NULL,(u8 *)"E:%d/%D/%D %D:%D:%D"         ,(u8 *)"E:%d/%D/%D %D:%D:%D",&pdisDisPlayData[11],NULL,0);//8记录日期时间
					SetScreenItem(NULL,   (u8 *)"放电电量     %F.1Ah"       ,(u8 *)"Disch Cap   %F.1Ah",		&pdisDisPlayData[18],0,SCREEN_TWO_BYTE);
					SetScreenItem(NULL);//结束//14
					SetScreenItemSelectFirst(pBattRecordMenu);//设置为选择翻页
					return 1;
			  }
			  else 
				   return 0;
			}
			 else if(ppItem==&pPASSWORD)//密码
			{
				  
				   pPASSWORD=pdisPlayItem;
				   if(pPASSWORD!=NULL)
					 {

             SetScreenItem(pPASSWORD,         (u8*)"密码: %x%x%x%x",(u8*)"PASSWORD: %x%x%x%x",PassList,passwordshow,MODIFI_PARA);					 
				     SetScreenItem(NULL);//结束
						 
						     return 1;
			     }
			  else 
				   return 0;
			}//Item *pFactorySettingMenu
			 else if(ppItem==&pFactorySettingMenu)//恢复出厂设置
			{
				  
				   pFactorySettingMenu=pdisPlayItem;
				
				    	pdisDisPlayData[0]=0;
				      pdisDisPlayData[1]=0;
				      pdisDisPlayData[2]=0;
				      pdisDisPlayData[3]=0;
				      pdisDisPlayData[4]=0;
				      pdisDisPlayData[5]=0;
				
				   if(pFactorySettingMenu!=NULL)
					 {

						 SetScreenItem(pFactorySettingMenu,  (u8 *)"恢复出厂设置     %l",   (u8 *)"Factory Reset    %l", OnOffLis, &pdisDisPlayData[0],MODIFI_PARA);					 
						  SetScreenItem(NULL,                 (u8 *)"清除告警记录     %l",   (u8 *)"ClearAlarms     %l", OnOffLis, &pdisDisPlayData[1],MODIFI_PARA);//1 
   					  SetScreenItem(NULL,                 (u8 *)"电量信息清除     %l",   (u8 *)"ClearPowerInfo  %l", OnOffLis, &pdisDisPlayData[2],MODIFI_PARA);
   						SetScreenItem(NULL,                 (u8 *)"抄表记录清除     %l",   (u8 *)"ClearMeterInfo  %l", OnOffLis, &pdisDisPlayData[3],MODIFI_PARA);
						 	SetScreenItem(NULL,                 (u8 *)"光伏电量清除     %l",   (u8 *)"ClearPVEnergy   %l", OnOffLis, &pdisDisPlayData[7],MODIFI_PARA);
  						SetScreenItem(NULL,                 (u8 *)"电池测试记录清除  %l",  (u8 *)"Battery Test    %l",OnOffLis, &pdisDisPlayData[5],MODIFI_PARA);					 
  						SetScreenItem(NULL);//结束
						     return 1;
			     }
			  else 
				   return 0;
			}
   /*  
			else if(ppItem==&pBranchDownParaMenu)
			{
				  
				   pBranchDownParaMenu=pdisPlayItem;
				  pdisDisPlayData[25]=0; //记录被选中的分路号 从1开始
				  pdisDisPlayData[24]=0;// 分路总数
				   for(u8 i=0;i<8;i++)//统计分路总数
					{
						 pdisDisPlayData[24]+=branch[i];
					}
				
				  
				   for(u8 i=0;i<24;i++) 	
				     pdisDisPlayData[i]=i+1;
				     
				
				   if(pBranchDownParaMenu!=NULL)
					 {


						 
						 

						 SetScreenItem(pBranchDownParaMenu,  (u8 *)"分路配电设置    共%D路",    &pdisDisPlayData[24], (u8 *)&pSetBranchBroadMenu,NEXT_SCREEN);
						  if(pdisDisPlayData[24]>0)
						 {
								
								 for(u8 i=0;i< pdisDisPlayData[24];i++)
								 {
									 SetScreenItem(NULL,  (u8 *)"分路下电%D",   &pdisDisPlayData[i], (u8 *)(&pSetBranchParaMenu),NEXT_SCREEN);	
								 }
					    }
						 
						 
  						SetScreenItem(NULL);//结束
						     return 1;
			     }
			  else 
				   return 0;
			}
			else if(ppItem==&pSetBranchBroadMenu)
			{
				  
				   pSetBranchBroadMenu=pdisPlayItem;
				    	pdisDisPlayData[0]=1;
				      pdisDisPlayData[1]=0;
				   if(pSetBranchBroadMenu!=NULL)
					 {


						 
						 SetScreenItem(pSetBranchBroadMenu,  (u8 *)"配电：%l",  Braodlist,&pdisDisPlayData[0],MODIFI_PARA); 
						 SetScreenItem(NULL               ,  (u8 *)"分路数：  %l",    Braodlist,&pdisDisPlayData[1],MODIFI_PARA); 
						 
						 
  						SetScreenItem(NULL);//结束
						     return 1;
			     }
			  else 
				   return 0;
			}
			else if(ppItem==&pSetBranchParaMenu)
			{
				  
				   pSetBranchParaMenu=pdisPlayItem;
				    pdisDisPlayData[0]=branch[0];//累计分路数
				    pdisDisPlayData[1]=0;//板号
				    pdisDisPlayData[2]=0;//分路号
				   for(u8 i=0;i<8;i++)
				  {
						if(pdisDisPlayData[25]> pdisDisPlayData[0])//当查找分路数大于当前累计分路数时
						{
							 pdisDisPlayData[0]+=branch[i+1];//累计下一分路的分路数
						}
						else
						{
							  pdisDisPlayData[1]=i+1;////当查找分路数小于等于当前累计分路数时,记录当前分路板号（板号从0开始）
							  
							 pdisDisPlayData[2]=branch[i]+pdisDisPlayData[25]-pdisDisPlayData[0];
							
							break;
							
						}
				  }
				
					     gDcmStatus[ pdisDisPlayData[1]-1]=5;//发送参数查询帧
					
					
					DCMParam0 *pDCMParam0=	(DCMParam0 *)&pdisDisPlayData[3];


					for(u8 i=3;i<32;i++)
					{
						pdisDisPlayData[i]=0;
					}
					
				   if(pSetBranchParaMenu!=NULL)
					 {


						 
							SetScreenItem(pSetBranchParaMenu,  (u8 *)"%D/%D",   &pdisDisPlayData[1], 0,NONE_DO); 
								 
								 
							SetScreenItem(NULL ,  (u8 *)"止于 %d年%d月%d日"    ,    &pdisDisPlayData[11],NULL,MODIFI_PARA);
							SetScreenItem(NULL,   (u8 *)"下电电压      %F.2V" ,    &pDCMParam0->st_LDVoltage ,0,SCREEN_TWO_BYTE|MODIFI_PARA);
							SetScreenItem(NULL,   (u8 *)"下电时间   %F.1分钟" ,     &pdisDisPlayData[17],0,SCREEN_TWO_BYTE|MODIFI_PARA);
							SetScreenItem(NULL,   (u8 *)"下电电量      %dKWH" ,     &pdisDisPlayData[19],0,MODIFI_PARA);	 
							SetScreenItem(NULL,   (u8 *)"定时下电使能     %l" ,   OnOffLis,  & pdisDisPlayData[21],MODIFI_PARA);
							SetScreenItem(NULL,   (u8 *)"开始定时    %DH:%DM" ,     &pdisDisPlayData[22],0,MODIFI_PARA);
							SetScreenItem(NULL,   (u8 *)"结束定时    %DH:%DM" ,     &pdisDisPlayData[24],0,MODIFI_PARA);	
							SetScreenItem(NULL,   (u8 *)"油机免责         %l" ,    OnOffLis,&pdisDisPlayData[26],MODIFI_PARA);	 
							SetScreenItem(NULL,   (u8 *)"开始免责    %DH:%DM" ,  &pdisDisPlayData[27],0,MODIFI_PARA);
							SetScreenItem(NULL,   (u8 *)"结束免责    %DH:%DM" ,  &pdisDisPlayData[29],0,MODIFI_PARA);
						  SetScreenItem(NULL,   (u8 *)"SetOK           %l"  ,  OnOffLis,&pdisDisPlayData[31],MODIFI_PARA);

						 
						 
						 
						
						 
						 
  						SetScreenItem(NULL);//结束
						     return 1;
			     }
			  else 
				   return 0;
			}
			
			
			
			
			
			
			
		*/
			return 0;//
}






void OnTickSetPara(Screen *pCurrentScreen)
{
	   Item ** CurrentPpItem=pCurrentScreen->m_layer[pCurrentScreen->m_LayerCount].st_ppItem;
	
	             if(CurrentPpItem==&pDCDMenu)//模块开关机
							{
								 
								  SetDCDMenu(pCurrentScreen);
							}

	            else if(CurrentPpItem==&pSMRMenu)//模块开关机
							{
								 
								
								  setSMRONOFF(pCurrentScreen);
								  isSetModule=0x11;
							}
							else if(CurrentPpItem==&pSCRMenu)//光伏开关机
							{
								   setSMRONOFF(pCurrentScreen);
								  isSetModule=0x21;
							}
							else if(CurrentPpItem==&pBattBootSetMenu)//均充设置
							{
								SetBootMenu(pCurrentScreen);
							}
							else if(CurrentPpItem==&pBattTestSetMenu)//电池测试设置
							{
								SetBattTestMenu(pCurrentScreen);
							}
							else if(CurrentPpItem==&pBattDownParaSetMenu)//电池下电参数设置
							{
								SetBattDownPara(pCurrentScreen);//
							}	
               else if(CurrentPpItem==&pUSRMenu)//（分路电流）配电单元百分比计算
							{
								  SetUSRPara(pCurrentScreen);
							}
							 else if(CurrentPpItem==&pSleepMenu)//休眠界面动作
							{
								  SetSleepPara(pCurrentScreen);
							}
								else if(CurrentPpItem==&pPeakShiftMenu)//错峰参数界面动作 
							{
								 SetPeakShiftPara(pCurrentScreen);
							}
							else if(CurrentPpItem==&pPeakTimeMenu)//错峰时段设置 
							{
								 SetPeakPara(pCurrentScreen);
							}
							else if(CurrentPpItem==&pPeakShaveMenu)//削峰参数界面动作 
							{
								 SetPeakShavePara(pCurrentScreen);
							}					
             else if(CurrentPpItem==&pCalibrationMenu)//校准用户电流界面动作
							{
								  SetCalibrationBattI(pCurrentScreen);//用户电流校准
							}
							else if(CurrentPpItem==&pCalibrationVMenu)//校准电池电压界面动作
							{
								  SetCalibrationBattV(pCurrentScreen);//校准电压 
							}				
	             else if(CurrentPpItem==&pBattCalibrationMenu)//校准电池电流界面动作
							{
								 SetBttCalibration(pCurrentScreen);
							}
							else if(CurrentPpItem==&pALARMMenu)
							{
								  ShowALARM(pCurrentScreen);//告警
							}
							else if(CurrentPpItem==&pSetDIMenu)
							{
								  setDiPara(pCurrentScreen);//DI设置界面
							}
							else if(CurrentPpItem==&pSetDOMenu)
							{
								  setDoPara(pCurrentScreen);//DI设置界面
							}
							else if(CurrentPpItem==&pUsrDownParaSetMenu)
							{
								SetUserDownPara(pCurrentScreen);
							}
							else if(CurrentPpItem==&pTimeMenu)//时间界面动作
							{
								 SetTimePara(pCurrentScreen);
							}
							else if(CurrentPpItem==&pAlarmParaSetMenu)//告警考数设置
							{
								SetAlarmPara(pCurrentScreen);
							}
							else if(CurrentPpItem==&pSysParaSetMenu)//系统参数设置
							{
								SetOter(pCurrentScreen);
							}
							else if(CurrentPpItem==&pBattParaSetMenu)//电池参数设置
							{
								SetBattParaSetMenu(pCurrentScreen);
							}
							else if(CurrentPpItem==&pAlarmRecordMenu)//告警记录
							{
								
								GetAlarmRecordMenu(pCurrentScreen);
							}
							else if(CurrentPpItem==&pPowrRecordMenu)//电参记录
							{
								GetEenergyRecordMenu(pCurrentScreen);
							}
								else if(CurrentPpItem==&pBattRecordMenu)//电测试试设置
							{
								GetBattTestRecordMenu(pCurrentScreen);
							}
							 else if(CurrentPpItem==&pPASSWORD)//密码设置
							{
								 
								  ComparaPassWord(pCurrentScreen);
							}
								else if(CurrentPpItem==&pFactorySettingMenu)//愎恢默认参数
							{
								FactorySettingPara(pCurrentScreen);
							}
							else if(CurrentPpItem==&pCalibrationBroadMenu)//电池电流校准界面
							{
								  SetCalibrationBroadMenu(pCurrentScreen);
							}
							else if(CurrentPpItem==&pBATTERYData )	//锂电数据信息	
							{
								
								Update_BattData(pCurrentScreen);//更新锂电信息	
							}
							else if(CurrentPpItem==&pINVMenu)//更新逆变器信息
							{
								InvData(pCurrentScreen);
							}
							else if(CurrentPpItem==&pBatterySetMenu)//锂电信息设置
							{
								SetBattData(pCurrentScreen);
							}
							
//							else if(CurrentPpItem==&ptestVol)
//							{
//									SetVoltest(pCurrentScreen);
//							}
					
							
					
//							if(saveE1D3==1)
//							{
//								SaveE1D3();
//							}
//							else if(saveE2D3==1)
//							{
//								SaveE2D3();
//							}
//							else if(save40D7==1)
//							{
//								Save40D7();
//							}
//							else if(setCalibrationI==1)
//							{
//								 SetCalibrationI();
//								setCalibrationI=0;
//							}
//							else if(setCalibrationV==1)
//							{
//								SetCalibrationV();
//								setCalibrationV=0;
//							}								


}