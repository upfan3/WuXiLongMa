#include "powercan.h"



DateTimeF33 SetTime,paraTimeStamp[4]={{45,59,23,28,2,2019},{45,59,23,28,2,2019},{45,59,23,28,2,2019},{45,59,23,28,2,2019}};
//DcmFram1 gdcmData1[2];
//DcmFram2 gdcmData2[2];
u8 gDcmOnlineFlag[8]={0,0,0,0,0,0,0,0};
u8 gDcmStatus[8]={1,1,1,1,1,1,1,1};
u8 gparaFrameType[4]={0,0,0,0};
u8 isNewData[4]={0,0,0,0};
u8 stopSupplyflag[2]={0,0};
u8 userfuseflag[2]={0,0};

	u8  DTC;
  u8  CID1;
  u8  ADR;
	u16 CID2;
	u16 c_Uac[3];
u8 gDcmOnLineCount[8]={0,0,0,0,0,0,0,0};
u8 gAcmOnLineCount=0;
u8 gAcOnLineFlag=0;

//DcmParaSucc gDcmSuccess[4]={{0,0},{0,0},{0,0},{0,0}};

u8 CompareWith(u8* a,u8 *b,u8 len)
{  u8 result=1;
	    for(int i=0;i<len;i++)
	   {
			   if(a[i]!=b[i])
				 {
					 result=0;
					 break;
				 }
	   }
		 return result;
	
}


u8 GetTimeSec(DateTimeF33 *pTime,u32 * pseccount)
{
	 u16 t;
   u16 syear;
	 u8 smon, sday, hour,min,sec;
	
	syear=pTime->st_year;
	smon=pTime->st_mon;
	sday=pTime->st_day;
	hour=pTime->st_hour;
	min=pTime->st_min;
	sec=pTime->st_sec;
	
       *pseccount=0;

       if(syear<2000||syear>2099)return 1;//syear范围1970-2099，此处设置范围为2000-2099        

       for(t=2000;t<syear;t++) //把所有年份的秒钟相加

       {

              if(Is_Leap_Year(t)) *pseccount+=31622400;//闰年的秒钟数

              else *pseccount+=31536000;                    //平年的秒钟数

       }

       smon-=1;

       for(t=0;t<smon;t++)         //把前面月份的秒钟数相加

       {

              *pseccount+=(u32)mon_table[t]*86400;//月份秒钟数相加

              if(Is_Leap_Year(syear)&&t==1)*pseccount+=86400;//闰年2月份增加一天的秒钟数         

       }

       *pseccount+=(u32)(sday-1)*86400;//把前面日期的秒钟数相加 

       *pseccount+=(u32)hour*3600;//小时秒钟数

    *pseccount+=(u32)min*60;      //分钟秒钟数

       *pseccount+=sec;//最后的秒钟加上去

    
       return 0; 
	
	
}

/*****************************************************
pTime1与pTime2两个时间比较
若果其中有一个日期不在2000~2099，则返回-1
pTime1大于pTime2 返回1
pTime1小于pTime2 返回0
pTime1等于pTime2 返回2
*****************************************************/

s8 CompareTime(DateTimeF33 *pTime1,DateTimeF33 *pTime2)
{ u32 sec1,sec2;
	
	   if(GetTimeSec(pTime1,&sec1)!=0) return -1;
	   if(GetTimeSec(pTime2,&sec2)!=0) return -1;
	    
	    if(sec1>sec2) 
			{
				return 1;
			}
			else if(sec1<sec2)
			{
				 return 0;
			}
			else if(sec1==sec2)
			{
				return 2;
			}
	   
	  return -1;
}






//u8 actest;

u8 SyncInFlag=0;
u8 SyncPass[8]={0,0,0,0,0,0,0,0};
u8 SyncTimeOut=0;
u8 saveflag[8]={0,0,0,0,0,0,0,0};
//u8 countsave=0;
DateTimeF33 TmpTime;

//u8 saveaddr[4]={0,0,0,0};
void PowrCan:: DuleWiteData(CanBuf *prbuf)
{
	PCid *pPcid;
	u16 *pDCddata=NULL;
	u8 *pDC8data=NULL;
	
	     pPcid=(PCid *)(&prbuf->id);
	       DTC=pPcid->st_DTC;
				 CID1=pPcid->st_CID1;
				 CID2=pPcid->st_CID2;
	  
	         if(pPcid->st_ADR==0) return ;//0地址不合法
				 ADR=pPcid->st_ADR-1;
	
	
	       if(CID1==UPDATA){   //升级
					   ;//
				 }
				 else if(CID1==DEVICE_MESSAGE){//设备信息
					 
					    ;//
				 }
	       else if(CID1==REMOTE_CTRL){//遥控
					    if(DTC==MAIN_CTRL){//主控
							 ;//
						 }
							else if(DTC==DCM){//直流配电
								  if((CID2&0xfff)==0x080){//时间同步
									
										 DateTimeF33 TmpTime;
										  memcpy(&TmpTime,prbuf->data,5);
										  if(CompareTime(&TmpTime,&SetTime)==2)
											{

												       gDcmStatus[ADR]=0;//进入参数设置阶段
											}
											else
												{
													     
													        SyncTimeOut++;
																	 if( SyncTimeOut>10)//同步10次不成功就直接跳过
																 {
																				gDcmStatus[ADR]=0;//进入参数设置阶段
																	       SyncTimeOut=0;

																 }
																 else
																 {
																	    gDcmStatus[ADR]=1;//继续同步时间，直到成功 
																 }
												}
										
									}
							}
					 
					 
			
				 }
				 else if(CID1==DEVICE_PARA){//设备参数
					     if(DTC==MAIN_CTRL){}//主控
					else if(DTC==DCM){
						   if((CID2&0xfff)==0x050){//时间戳
								   
									/*	
										  memcpy(&TmpTime,prbuf->data,5);
								        u8 cpr=CompareTime(&paraTimeStamp[ADR],&TmpTime);//用时间戳比较，判定那个数据是最新的
								        if(cpr==1)
											{
												       gDcmStatus[ADR]=4;//发送数据帧设置参数（此时监控的参数比下电板的新）
												        isNewData[ADR]=0;//用远程帧取得数据后，以比较的方法处理
											}
											else if(cpr==0)
											{
													      gDcmStatus[ADR]=5;//发远程帧查询参数获取数据（此时监控的参数比下电板的旧）
													      isNewData[ADR]=1;//用远程帧取得数据后，以写入的方法处理
												       // paraTimeStamp[ADR]=TmpTime;
											}
										  else if(cpr==2)//时间戳相等，直接结束同步
											{
													gDcmStatus[ADR]=0;//成功设置所有8次参数
													SyncInFlag=0;//同步完成开放同步操作
													SyncPass[ADR]=0;
													gDcmSuccess[ADR].st_times=0; //清除成功标志
													gDcmSuccess[ADR].st_success=0;//清除成功标志
													SyncTimeOut=0;
											}
											*/
									
 
							 }
							 else if((CID2&0xfff)==0x080)
						 {
              u8 ch=prbuf->data[0]&0x3f;
									 if(ch== pdisDisPlayData[2])//接收数据是否请求分路数据
									 {

										      memcpy(&pdisDisPlayData[3],prbuf->data,8);
	 
									 }
								 
								 
						 }
							 else if((CID2&0xfff)==0x081)
							 {

								 
								              u8 ch=prbuf->data[0]&0x3f;
									 if(ch== pdisDisPlayData[2])//接收数据是否请求分路数据
									 {

	                      
										 
								(*(u16*)&pdisDisPlayData[11])=(( DCMParam1  *)prbuf->data)->st_stopDate.st_year;
								(*(u16*)&pdisDisPlayData[13])=(( DCMParam1  *)prbuf->data)->st_stopDate.st_mon;
								(*(u16*)&pdisDisPlayData[15])=(( DCMParam1  *)prbuf->data)->st_stopDate.st_day;
										 
										      memcpy(&pdisDisPlayData[17],&prbuf->data[4],4);//只取后4个字节
										 
									 }
								 
							 }
							  else if((CID2&0xfff)==0x082)
							 {   
								 					 
								 
								    u8 ch=prbuf->data[0]&0x3f;
									 if(ch== pdisDisPlayData[2])//接收数据是否请求分路数据
									 {

										    // memcpy(&pdisDisPlayData[19],prbuf->data,6);
										 
										     pdisDisPlayData[21]=prbuf->data[1];//使
										     pdisDisPlayData[22]=prbuf->data[3];//始时
										     pdisDisPlayData[23]=prbuf->data[2];//始分
										     pdisDisPlayData[24]=prbuf->data[5];//终时
										     pdisDisPlayData[25]=prbuf->data[4];//终分

									 }
								 
								 
								 
								 
							 }
							  else if((CID2&0xfff)==0x083)
							 {

								 
								  u8 ch=prbuf->data[0]&0x3f;
									 if(ch== pdisDisPlayData[2])//接收数据是否请求分路数据
									 {

										   //memcpy(&pdisDisPlayData[25],prbuf->data,6);
										     pdisDisPlayData[26]=prbuf->data[1];//油免
										     pdisDisPlayData[27]=prbuf->data[3];//始时
										     pdisDisPlayData[28]=prbuf->data[2];//始分
										     pdisDisPlayData[29]=prbuf->data[5];//终时
										     pdisDisPlayData[30]=prbuf->data[4];//终分
	 
									 }
								 
							 }
							 
					}
					 
					    ;//
				 }
	        else if(CID1==BASIC_DATA){//基本数据
					   if(DTC==MAIN_CTRL){//主控
							 ;//
						 }
						  else if(DTC==ACM){//交流配电单元


										 if((CID2&0xfff)==0x100){
											   gAcmOnLineCount=0;
											   gAcOnLineFlag=1;
											    int i=prbuf->data[0]&0x3f;
											    if(i==0)//a
													{
														 pgACmointor->st_Ia=*(u16 *)&prbuf->data[2];
														 pgACmointor->st_Pa=(*(u16 *)&prbuf->data[4]);
													}
													else if(i==1)//b
													{
														 pgACmointor->st_Ib=*(u16 *)&prbuf->data[2];
														 pgACmointor->st_Pb=(*(u16 *)&prbuf->data[4]);
													}
													else if(i==2)//c
													{
														 pgACmointor->st_Ic=*(u16 *)&prbuf->data[2];
														 pgACmointor->st_Pc=(*(u16 *)&prbuf->data[4]);
													}
										}
											else if((CID2&0xfff)==0x110){
												  gAcmOnLineCount=0;
												   gAcOnLineFlag=1;
											    int i=prbuf->data[0]&0x3f;
												
//												if(((prbuf->data[1])&0x20)!=0)
//												{
//													gSPD=0x20;
//												}
//												else
//												{
//													gSPD=0;
//												}
													if(i==0)//a
													{
														 pgACmointor->st_Ua=*(u16 *)&prbuf->data[2];
														if( pgACmointor->st_Ua>8000)
														 pgACmointor->st_Frq=*(u16 *)&prbuf->data[4];
													}
													else if(i==1)//b
													{
														 pgACmointor->st_Ub=*(u16 *)&prbuf->data[2];
														if( pgACmointor->st_Ub>8000)
														 pgACmointor->st_Frq=*(u16 *)&prbuf->data[4];
													}
													else if(i==2)//c
													{
														 pgACmointor->st_Uc=*(u16 *)&prbuf->data[2];
														if( pgACmointor->st_Uc>8000)
														 pgACmointor->st_Frq=*(u16 *)&prbuf->data[4];
													}
											
													if( (pgACmointor->st_Ua<80)&&(pgACmointor->st_Ub)<80&&(pgACmointor->st_Uc<80))
													{
														 pgACmointor->st_Frq=0;
													}
										}
											
										
							 ;//
						 }
							else if(DTC==DCM){//直流配电单元]
								
							
								
								if((CID2&0xfff)==0x100)
								{
									 
									 
									  gDcmOnlineFlag[ADR]=gDcmStatus[ADR];//更新执行状态
									  gDcmOnLineCount[ADR]=0;
									
									
									 
											int ch=0;
											ch=FindDTC05CH(ADR,prbuf->data[0]&0x3f);
											if(ch<2) return;//下电板的数据从2开始，少于则返回。0，1为本地分路
											
									   pDCddata=gDCdistribution.pst_I;
									   pDC8data=gDCdistribution.pst_status;
									

			             
			              
											 pDCddata[ch]=*(u16 *)&prbuf->data[2];//复制参数 USERCURRENT1[0]用以存放本地用户电流1
											// pDC8data[ch]=((prbuf->data[1]&0x07)|(prbuf->data[7]&0x80));//低3位为下状态,第8位为对应熔丝状态
											////////////////////用户下电告警写入记录1////////////////////////////////////////////
											//if(stopSupplyflag[0]==0)//产生下电告警
											if( (pDC8data[ch]&0x07)==0)
											{
												  if((prbuf->data[1]&0x07)!=0)
													{
														 addAlarm(USER_DOWN,ch,STOP_SUPPLY);
														//stopSupplyflag[0]=1;
														 pDC8data[ch]|=prbuf->data[1]&0x07;
													}
				
											}
											else if((pDC8data[ch]&0x07)!=0)//恢复下电告警
											{
												   if((prbuf->data[1]&0x07)==0)
													{
														minusAlarm(USER_DOWN,ch,STOP_SUPPLY); 
														//stopSupplyflag[0]=0;
														 pDC8data[ch]&=0xF8;
													}
											}
											
									   ///////////////////////用户熔丝告警写入记录1////////////////////////////////////
											//if(userfuseflag[0]==0)//产生熔丝告警
											if( (pDC8data[ch]&0x80)==0)
											{
												 if((prbuf->data[7]&0x80)!=0)
												 {
													 addAlarm(USER_BREAK,2*ADR+3,BREAK);
													  //userfuseflag[0]=1;
													 pDC8data[ch]|=prbuf->data[7]&0x80;
												 }
											}
											else if((pDC8data[ch]&0x80)!=0)//恢复熔丝告警
											{
												  if((prbuf->data[7]&0x80)==0)
												 {
   													  minusAlarm(USER_BREAK,2*ADR+3,BREAK);
													  //userfuseflag[0]=0;
													   pDC8data[ch]&=0x7F;;
												 }
											}
												
											

			            
									
								}
								else if((CID2&0xfff)==0x110)
								{
							  
  									  gDcmOnlineFlag[ADR]=gDcmStatus[ADR]; //更新执行状态
   									  gDcmOnLineCount[ADR]=0;																		
									 *((u16 *)(&gpSysData[USER_VOLTAGE]))=*(u16 *)&prbuf->data[2];
									
								}
								
								
								
								
								
								
							;//
								}
							else if(DTC==MRM){//整流模块
							 ;//
									}
							else if(DTC==WR){//风机模块
							 ;//
								}
							else if(DTC==SC){//光伏模块
							 ;//
								}
						 }
						 
	
	        else if(CID1==STATISTICS_DATA){//统计参数
						       if(DTC==DCM){//直流配电模块
										 u32	 *pDCddata32=NULL;	
										 
										   int ch=0;
									     ch=FindDTC05CH(ADR,prbuf->data[0]&0x3f);
								    	if(ch<2) return;//下电板的数据从2开始，少于则返回。0，1为本地分路
										 
										 
										 
										   
										    pDCddata32=gpEnergy_100Wh;
												memcpy((void *)&pDCddata32[ch],&prbuf->data[1],4);//0地址存放本地用户电量2
												gDcmOnLineCount[ADR]=0;
											

									 }
									else if(DTC==ACM){//交流瓶
										   u8 i=prbuf->data[0]&0x3f;
									     if(i==0)
											 {
												   memcpy((void *)&pgACmointor->st_energy1,&prbuf->data[1],4);
											 }
											 else if(i==1)
											 {
												   memcpy((void *)&pgACmointor->st_energy2,&prbuf->data[1],4);
											 }
											 else if(i==2)
											 {
												   memcpy((void *)&pgACmointor->st_energy3,&prbuf->data[1],4);
											 }
										
											 
											 pgACmointor->st_totalenergy=pgACmointor->st_energy1+pgACmointor->st_energy2+pgACmointor->st_energy3;
									}										

										 
									 
					    ;//
				 }
	        else if(CID1==DEBUG_DATA){//调试数据
					    ;//
				 }
	
}





extern  Item *pUSRMenu;
extern  Item *pACDMenu;
//extern u8 gSetUserSendflag;
extern u8 uaddr[2];
//extern u8 uch;
extern u8 typepoint;
extern u16 calValuI;


//extern u8 gGetDCEnergy;
u8 powerCanSendEnable=0;
u8 actimes=0;


u8 PowrCan:: CanPowerOnTick(CanBuf *prbuf,void *pScreen)
{
	   Screen * pCurrentScreen=(Screen *)pScreen;
      PCid *pPcid;
	
	     pPcid=(PCid *)(&prbuf->id);
	       DTC=pPcid->st_DTC;
	    
	   if(pPcid->st_ADR==0)return 0;//收到地址无效直接返口
			 
	       ADR=pPcid->st_ADR-1;
	
	  
	  if(DTC==DCM)
	  {
			
	    if(gDcmOnlineFlag[ADR]==0)//发送统计电量远程帧
			{
				  Item ** CurrentPpItem=pCurrentScreen->m_layer[pCurrentScreen->m_LayerCount].st_ppItem;
				if((CurrentPpItem==&pUSRMenu)||(gGetDCEnergy==1))//当前页面为用户配电单元 或需保存电量记录时 23:57
						 {
							   gGetDCEnergy=0;
								 pPcid->st_DTC=DCM;
								 pPcid->st_CID1=TOTAL;
								 pPcid->st_CID2=0x100;
								 pPcid->st_ADR=ADR+1;
					 
								 prbuf->rtr=1;//远程帧
								 memset(prbuf->data,0,8);
								powerCanSendEnable=1;

							 
						 }
						/* else if(gSetUserSendflag==0x01)//校准
						 { 
							 gSetUserSendflag=0;
						   
						   if(ADR==(uaddr[0]-1))
							 {  
								 
								  pPcid->st_DTC=DCM;
				          pPcid->st_CID1=DEVICE_PARA;
				          pPcid->st_CID2=0x020;//AD校准
				          pPcid->st_ADR=ADR+1;
				 
				          prbuf->rtr=0;//数据帧
								 
								  memset(prbuf->data,0,8);
								  prbuf->data[0]=typepoint<<7;//高低点
								  prbuf->data[1]=uaddr[1]+1;//AD通道
								  prbuf->data[2]=(u8)calValuI;//AD值低8位
								  prbuf->data[3]=((calValuI&0xff00)>>8);//AD值高8位
								 
								  powerCanSendEnable=1;
								 
							 }	 
					   }	 
						 else if(gAcFlag==0)//交流停电
						 {       //if(actimes==0) return 0;
							      //   actimes--;
								  pPcid->st_DTC=MAIN_CTRL;
				          pPcid->st_CID1=BASIC_FRAME;
				          pPcid->st_CID2=0x110;//AD校准
				          pPcid->st_ADR=ADR+1;
				 
				          prbuf->rtr=0;//数据帧
								 
								  memset(prbuf->data,0,8);
								  powerCanSendEnable=1;
							}
						 else if(gAcFlag==1)//交流有电
						 {
								   //if(actimes==0) return 0;
							       //  actimes--;
								  pPcid->st_DTC=MAIN_CTRL;
				          pPcid->st_CID1=BASIC_FRAME;
				          pPcid->st_CID2=0x110;//AD校准
				          pPcid->st_ADR=ADR+1;
				 
				          prbuf->rtr=0;//数据帧
								 
								  memset(prbuf->data,0,8);
								  prbuf->data[6]=0x80;
								  powerCanSendEnable=1;
						  }*/

					  return 0;
			}
    	if(gDcmOnlineFlag[ADR]==1)//发送时间同步帧
			{
				
				  if(SyncInFlag==0)
					{
						SyncInFlag=1;
						SyncPass[ADR]=1;
					}
					if(SyncPass[ADR]==0) return 0;
				
				 pPcid->st_DTC=MAIN_CTRL;
				 pPcid->st_CID1=REMOTE_CTRL;
				 pPcid->st_CID2=0x080;
				 pPcid->st_ADR=ADR+1;
				 prbuf->rtr=0;//数据帧
				
				 SetTime.st_year=gTimer.year;
				 SetTime.st_mon=gTimer.mon;
				 SetTime.st_day=gTimer.day;
				 SetTime.st_hour=gTimer.hour;
				 SetTime.st_min=gTimer.min;
				 SetTime.st_sec=gTimer.sec;
				
				 memcpy(prbuf->data,&SetTime,5);
				powerCanSendEnable=1;
				
				    
				     gDcmStatus[ADR]=2;
				return 0;
			}
			else if(gDcmOnlineFlag[ADR]==2)//发送远程帧，查询时间同步
			{
				
				 pPcid->st_DTC=MAIN_CTRL;
				 pPcid->st_CID1=REMOTE_CTRL;
				 pPcid->st_CID2=0x080;
				 pPcid->st_ADR=ADR+1;
				 
				 prbuf->rtr=1;//远程帧
				 memset(prbuf->data,0,8);
				// gDcmStatus[ADR]=1;
				powerCanSendEnable=1;
				gDcmOnlineFlag[ADR]=10;
	
				 return 0;
			}
			else if(gDcmOnlineFlag[ADR]==3)//发送参数遥控帧，，查询参数，时间戳
			{
				
				  
				
				   pPcid->st_DTC=DCM;
				 pPcid->st_CID1=DEVICE_PARA;
				 pPcid->st_CID2=0x050;//参数时间戳
				 pPcid->st_ADR=ADR+1;
				 
				 prbuf->rtr=1;//远程帧
				 memset(prbuf->data,0,8);
				powerCanSendEnable=1;
				gDcmOnlineFlag[ADR]=10;
				   return 0;
			}
			else if(gDcmOnlineFlag[ADR]==4)//发数参数据帧设置参数
			{
				
				
				
						
								pPcid->st_DTC=DCM;
						 pPcid->st_CID1=DEVICE_PARA;
						 pPcid->st_ADR=ADR+1;
						 prbuf->rtr=0;//数据帧
						 powerCanSendEnable=1;
				
								if(gparaFrameType[ADR]==0){//连续发送8帧
								 pPcid->st_CID2=0x080;
									
									
									
								 memcpy(prbuf->data,&pdisDisPlayData[3],8);//复制参数0
										gparaFrameType[ADR]++;
									return 1;
								}
								else if(gparaFrameType[ADR]==1)
								{
											pPcid->st_CID2=0x081;
									     DCMParam1 *ptmp=(DCMParam1 *)prbuf->data;
									          ptmp->st_branchType=pdisDisPlayData[3];//填入分路号
									          ptmp->st_stopDate.st_year=(*(u16*)&pdisDisPlayData[11]);//年
									          ptmp->st_stopDate.st_mon=(*(u16*)&pdisDisPlayData[13]);//月
									          ptmp->st_stopDate.st_day=(*(u16*)&pdisDisPlayData[15]);//日
									          ptmp->st_LDDelay=(*(u16*)&pdisDisPlayData[17]);//下电时长
									          ptmp->st_LDEnergy=(*(u16*)&pdisDisPlayData[19]);//下电电量
									
									     //memcpy(prbuf->data,&gDcParam1[ADR*2+2],8);//复制参数0
												gparaFrameType[ADR]++;
											return 1; 
								}
									else if(gparaFrameType[ADR]==2)
								{
											pPcid->st_CID2=0x082;
									    //memcpy(prbuf->data,&gDcParam2[ADR*2+2],6);//复制参数0
									
									     DCMParam2 *ptmp=(DCMParam2 *)prbuf->data;
									          ptmp->st_branchType=pdisDisPlayData[3];//填入分路号
									          ptmp->st_TimingDownElecEnable=pdisDisPlayData[21];// 定时使能
									          ptmp->st_TimingDownElecStarHour=pdisDisPlayData[22];//开时
									          ptmp->st_TimingDownElecStarMin=pdisDisPlayData[23];//开分
									          ptmp->st_TimingDownElecStopHour=pdisDisPlayData[24];//终时
									          ptmp->st_TimingDownElecStopMin=pdisDisPlayData[25];//终分
									
									
									
									
									
									
												gparaFrameType[ADR]++;
											return 1; 
								}
								else if(gparaFrameType[ADR]==3)
								{
											pPcid->st_CID2=0x083;
									    //memcpy(prbuf->data,&gDcParam3[ADR*2+2],6);//复制参数0
									
									     DCMParam3 *ptmp=(DCMParam3 *)prbuf->data;
									          ptmp->st_branchType=pdisDisPlayData[3];//填入分路号
									          ptmp->st_OilMachineExemption=pdisDisPlayData[26];
									          ptmp->st_ExemptionStarHour=pdisDisPlayData[27];
									          ptmp->st_ExemptionStarMin=pdisDisPlayData[28];
									          ptmp->st_ExemptionStopHour=pdisDisPlayData[29];
									          ptmp->st_ExemptionStopMin=pdisDisPlayData[30];
									
												gparaFrameType[ADR]=0;
									   gDcmStatus[ADR]=0;
											return 0; 
								}
								

			}
			else if(gDcmOnlineFlag[ADR]==5) //发送参数遥控帧，，查询参数
			{
				  
				   pPcid->st_DTC=DCM;
				   pPcid->st_CID1=DEVICE_PARA;
				    pPcid->st_CID2=0x080;//参数查询
				    pPcid->st_ADR=ADR+1;
				 
				    prbuf->rtr=1;//远程帧
				    memset(prbuf->data,0,8);
				   gDcmStatus[ADR]=0;
				   powerCanSendEnable=1;
				   gDcmOnlineFlag[ADR]=10;
				    return 0;
			}
		
	     
		  else if(gDcmOnlineFlag[ADR]==6)//校准分路用户电流
			{
//				   pPcid->st_DTC=DCM;
//				          pPcid->st_CID1=DEVICE_PARA;
//				          pPcid->st_CID2=0x020;//AD校准
//				          pPcid->st_ADR=ADR+1;
//				 
//				          prbuf->rtr=0;//数据帧
//								 
//								  memset(prbuf->data,0,8);
//								  prbuf->data[0]=typepoint<<7;//高低点
//								  prbuf->data[1]=uaddr[1]+1;//AD通道
//								  prbuf->data[2]=(u8)calValuI;//AD值低8位
//								  prbuf->data[3]=((calValuI&0xff00)>>8);//AD值高8位
//								 
//								  powerCanSendEnable=1;
			}
		
		}
	  else if(DTC==ACM)
		{
			 Item ** CurrentPpItem=pCurrentScreen->m_layer[pCurrentScreen->m_LayerCount].st_ppItem;
			 if((CurrentPpItem==&pACDMenu)||(gGetACEnergy==1)){ //查询交流信息时或需保存电量记录时 23:55
						    gGetACEnergy=0;
						    pPcid->st_DTC=ACM;
								pPcid->st_CID1=TOTAL;//统计电量远程帧
								pPcid->st_CID2=0x100;
								pPcid->st_ADR=1;
				 
								prbuf->rtr=1;//远程帧
								memset(prbuf->data,0,8);
						  powerCanSendEnable=1;
						 
					 }
			
		}
	
	
		
   
		return 0;
}




//对下电板进通道转换，转换出来的通道地址最小为2，最大为26。
u8 PowrCan:: FindDTC05CH(u8 _addr,u8 _branch)
{
	u8 ch=0;
	    if (_branch<1)return 0;
	   for(u8 i=0;i<_addr; i++)
	     {ch+=branch[i];}
			 return ch+_branch+1;
}
