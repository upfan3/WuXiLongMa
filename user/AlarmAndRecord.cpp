//告警历史记录
#include"globalval.h"

u16 gDiInPutFlag=0;
Alarmbit * gpAlarmbit=(Alarmbit *)&gWarnbit;

u16 recordAlarmCount=0;// 第一个表示当显示告警记示位置，第二个表示E2ROM中，告警最大记示数
u8 alarmdisplay[3]={0,0,0};	
u8 alarmCount[]={0,0,0};	
u8 outAlarm[18]={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};


u8 acAlarmV[8],AlarmVolitage,ACstopflag,mod,galram=0,downflag,battbreak,locdDownFlag;
u32  moduleBreakFlag=0 ,modulecomm=0,moduleCommBreakFlag=0;

u8 gledtimer;
u8 ation[]={ NO,UNNOMAL,UNNOMAL,BROKEN,BROKEN,BROKEN,BREAK,BREAK,BREAK,BREAK,BREAK,BREAK};
u8 shift[]={ 28,26,27,20,22,23,21,22,19,29,30,31};

extern u8 gAcOnLineFlag;
extern u8 usart3ConnetTimeOut;
u8 ctrl_bee=0;
u8 gTestDo=0;

void removeModule(u8 nb)//从1号开始
{
	u8 i, beh[2]={COMM_BROKEN,BROKEN};
	
	//清除告警显示
	 u16 Altype;
	
	for(u8 j=0;j<2;j++){
		
		((WarnStruct *)&Altype)->wtype=MODULE;
	   ((WarnStruct *)&Altype)->wstatus=0;
	  ((WarnStruct *)&Altype)->nb=nb;
	  ((WarnStruct *)&Altype)->behavior=beh[j];//查找模块故障及通信故障
	 
	 i=0;
	  for(i=0;i<alarmCount[0];i++)
	{
		    if(palarmtable[i]==Altype)
				
		     break;
	}
	  
	
	
	
	
	
	     if(i!=alarmCount[0]) //找到模块故障或通信故障
			 {
				for(;i<alarmCount[0];i++)
				{ 
						palarmtable[i]= palarmtable[i+1];
				}
				
					 alarmCount[2]--;
					 alarmCount[0]--;
						 alarmCount[1]=alarmCount[2];
			}
			 
			
		}		
			
			
			
		romveModuleMasklist&=(~((u32)1<<(nb-1)));	//设置屏敝位，忽略该位对应的告警
			
}

void minusAlarm(AlarmType type,u8 nb,AlarmBehavior behavior,u8 no_record)
{ u8 i ;
	
	
	 u16 Altype;
		((WarnStruct *)&Altype)->wtype=type;
	   ((WarnStruct *)&Altype)->wstatus=0;
	  ((WarnStruct *)&Altype)->nb=nb;
	  ((WarnStruct *)&Altype)->behavior=behavior;
	 // palarmtable[alarmCount[0]]=Altype;
	
	  for(i=0;i<alarmCount[0];i++)
	{
		    if(palarmtable[i]==Altype)
				
		     break;
	}
	  
	
	
	
	
	
	     if(i==alarmCount[0]) return ;//没有要去掉的告警
	
	for(;i<alarmCount[0];i++)
	{ 
		  palarmtable[i]= palarmtable[i+1];
	}
	
	   alarmCount[2]--;
	   alarmCount[0]--;
	     alarmCount[1]=alarmCount[2];
	
	if(no_record == 0)
	{	
    	u16 count=0;
	          
	
	            ((WarnStruct *)&Altype)->wstatus=1;//设置告警恢复标志
	
	
	
	     u8 tmpSave[12];
					    *((uTIME*)&tmpSave[0])=gTimer;//保存时间
							*((u16 *)&tmpSave[6])=Altype;//保存告警信息
							*((u32 *)&tmpSave[8])=0;//addIndexForAlarm(type,count);////取得索引并对上一条“同类型”记录的后前索引写入当前记录的位置
	        	RecordInfo Record={ &recordAlarmCount,&galarmRecordMax,NULL};	
	
	        count=pgh52c0->SaveRecordInfo(ALARM_DATA_FlAG,&Record,ALARM_RECORD_LEN);
	                pgh52c0->writeI2C(ALARM_DATA_STAR+12*count,tmpSave,12);
	                count++;//指向下一条记录位置（可看作当前记录数）

					        if(count>=ALARM_RECORD_LEN) count=0;
														 
														 
															
	             pgh52c0->writeI2C(ALARM_DATA_LEN,(u8 *)&count,2);//写入存储记录数
	
	
	}
	
}

	void addAlarm(AlarmType type,u8 nb,AlarmBehavior behavior)
{  u16 count=0;
	 u8 i;
	
	  u16 Altype;
		((WarnStruct *)&Altype)->wtype=type;
	   ((WarnStruct *)&Altype)->wstatus=0;
	  ((WarnStruct *)&Altype)->nb=nb;
	  ((WarnStruct *)&Altype)->behavior=behavior;
	
		  for(i=0;i<alarmCount[2] && i<100;i++)
	  {
		    if(palarmtable[i]==Altype)
		    {
			      return;
		    }
	  }
	
	  palarmtable[alarmCount[0]]=Altype;
	 alarmCount[0]++;
	if(alarmCount[0]>99)
	   alarmCount[0]=0;
	 if( alarmCount[2]<100)
	  alarmCount[2]++;
	 alarmCount[1]= alarmCount[2];
	 
	           u8 tmpSave[12];
					    *((uTIME*)&tmpSave[0])=gTimer;//保存时间
							*((u16 *)&tmpSave[6])=Altype;//保存告警信息
							*((u32 *)&tmpSave[8])=0;//addIndexForAlarm(type,count);////取得索引并对上一条“同类型”记录的后前索引写入当前记录的位置
	        	RecordInfo Record={ &recordAlarmCount,&galarmRecordMax,NULL};	
	
	               count=pgh52c0->SaveRecordInfo(ALARM_DATA_FlAG,&Record,ALARM_RECORD_LEN);
	                pgh52c0->writeI2C(ALARM_DATA_STAR+12*count,tmpSave,12);
	                count++;//指向下一条记录位置（可看作当前记录数）
	 

					                  if(count>=ALARM_RECORD_LEN) count=0;
																	
															
	             pgh52c0->writeI2C(ALARM_DATA_LEN,(u8 *)&count,2);//写入存储记录数
					    
					      
	 
	 
	 
}


void ledFlash(u8 ledflsah)
{
	

       if((ledflsah&0x01)==0x01)
			 {
				   if(gledtimer==1)
					 {
						 
						 pgh52c0->m_io.set(WARN_LED,LED_ON);
					 }
					 else
					 {
						
						 pgh52c0->m_io.set(WARN_LED,LED_OFF);
					 }
			 }
			 else
			 {
				  
				  pgh52c0->m_io.set(WARN_LED,LED_OFF);
			 }

			  if((ledflsah&0x02)==0x02)
			 {
				   if(gledtimer==1)
					 {
							if(gbeeEnable==0)
							{ 
									pgh52c0->m_io.set(BEE,BEE_ON );
							}
						
					 }
					 else
					 {
						
						  pgh52c0->m_io.set(BEE,BEE_OFF );
					 }
			 }
			 else
			 {
				   
				   pgh52c0->m_io.set(BEE,BEE_OFF );
			 }

				
}



void OnTickAlarm(void)
{ 
	
	
	 if(genableTimeFlag==0)return;
	
		
		{//DI输入告警 包括 门禁 水浸 烟雾 防雷 风机 空调 市电输入 油机输入 防雷开关 电池熔丝 负载熔丝1 负载熔丝2
			   for(u8 i=0;i<12;i++)
			{ 
				u16 diMask=1;
				u8   distatus=0;
				u8* pDC8data=gDCdistribution.pst_status;//(u8 *)gpDCdistribution->GetDataAddr(WRANNING);
				 if((pgh52c0->m_di._diData&(diMask<<i))!=0)
				 {
					    distatus=1;
				 }
				 

				 
				 if(gInPutAlarm[i].st_AlarmTrigger==2)//不产生告警
				 {
					   if((gDiInPutFlag&(diMask<<i))!=0)//之前已发生该告警
							 {
					        minusAlarm((AlarmType)(gInPutAlarm[i].st_AlarmType+20),gInPutAlarm[i].st_InputNb,(AlarmBehavior)ation[gInPutAlarm[i].st_AlarmType]);
								 
								   
								         gWarnbit&=~((u32)1<<shift[gInPutAlarm[i].st_AlarmType]);
								    gDiInPutFlag&=~(diMask<<i);//清除告警标志		 
							 }
							 continue;
				 
				 }
				 
				 
				 if(distatus==gInPutAlarm[i].st_AlarmTrigger)
				 {  
					 
					    if((gDiInPutFlag&(diMask<<i))==0)//之前未发生该告警
							 {

									
									
									  addAlarm((AlarmType)(gInPutAlarm[i].st_AlarmType+20),gInPutAlarm[i].st_InputNb,(AlarmBehavior)ation[gInPutAlarm[i].st_AlarmType]);
								 
								   // gWarnbit|=((u32)1<<(gInPutAlarm[i].st_AlarmType+20));//设置告警标志
								      gWarnbit|=(u32)1<<shift[gInPutAlarm[i].st_AlarmType];//设置告警标志
								 
								    gDiInPutFlag|=(diMask<<i);//设置告警标志
								 
		
									   if((gInPutAlarm[i].st_AlarmType+20)==LOAD_FUSE1)//设置配电1熔丝告警
										 {
											 // tuserfues[0]=1;
											  pDC8data[0]|=0x80;
										 }
										 
										 if((gInPutAlarm[i].st_AlarmType+20)==LOAD_FUSE2)//设置配电2熔丝告警
										 {
											  //tuserfues[1]=1;
											  pDC8data[1]|=0x80;
										 }
										 
			
										  if((gInPutAlarm[i].st_AlarmType+20)==ACINPUT)//设置配电2熔丝告警
										 {
											  //tuserfues[1]=1;
											  acAlarmV[6]=5;
										 }
										 
										  if((gInPutAlarm[i].st_AlarmType+20)==SPDSW)//设置配电2熔丝告警
										 {
											  //tuserfues[1]=1;
											  acAlarmV[4]=5;
										 }
										 
									
							 }
				 }
				 else
				 {
					    
					    
					      if((gDiInPutFlag&(diMask<<i))!=0)//之前已发生该告警
							 {
					        minusAlarm((AlarmType)(gInPutAlarm[i].st_AlarmType+20),gInPutAlarm[i].st_InputNb,(AlarmBehavior)ation[gInPutAlarm[i].st_AlarmType]);
								 
								     //gWarnbit&=~((u32)1<<(gInPutAlarm[i].st_AlarmType+20));//清除告警标志
								         gWarnbit&=~((u32)1<<shift[gInPutAlarm[i].st_AlarmType]);
								    gDiInPutFlag&=~(diMask<<i);//清除告警标志
								 
										 
										 if((gInPutAlarm[i].st_AlarmType+20)==LOAD_FUSE1)//设置配电1熔丝告警
										 {
											 // tuserfues[0]=0;
											 pDC8data[0]&=0x7F;
										 }
										 
										if((gInPutAlarm[i].st_AlarmType+20==LOAD_FUSE2))//设置配电2熔丝告警
										 {
											  //tuserfues[1]=0;
											  pDC8data[1]&=0x7F;
										 }
										 
										  if((gInPutAlarm[i].st_AlarmType+20)==ACINPUT)//设置配电2熔丝告警
										 {
											  //tuserfues[1]=1;
											  acAlarmV[6]=0;
										 }
										 
										 if((gInPutAlarm[i].st_AlarmType+20)==SPDSW)//设置配电2熔丝告警
										 {
											  //tuserfues[1]=1;
											  acAlarmV[4]=0;
										 }
										 
							 }
				 }
	
			}
		}		

      






		
		

		
		
		{//直流母线电压（电池电压）    
					 AlarmVolitage=0;
					 if(*((u16 *)&gpSysData[DCVOLTAGE])>gOutOverVLimit)//过压
					 {
						if(gpAlarmbit->bit_OVER_V==0) 
						addAlarm(OUT_V,0,HIGH_);
						 gpAlarmbit->bit_OVER_V=1;
						
						AlarmVolitage=2;
					 }
					 else
					 {
							if(gpAlarmbit->bit_OVER_V==1) 
						minusAlarm(OUT_V,0,HIGH_);
							gpAlarmbit->bit_OVER_V=0;

					 }
					 
					 
		}	
	
 
     		{//三相交流输入告警			 
					 
						 acAlarmV[0]=0;
						 acAlarmV[1]=0;
						 acAlarmV[2]=0;
			       acAlarmV[3]=0;
			
					 if(pgACmointor->st_Ua>gInOverVLimit)//A相过压
					 {
						if(gpAlarmbit->bit_IN_OVER_VA==0) 
						 addAlarm(IN_VA,0,HIGH_);
						 gpAlarmbit->bit_IN_OVER_VA=1;
							 acAlarmV[0]=2;
					 }
					 else  if(pgACmointor->st_Ua<(gInOverVLimit-200))//A相过压恢复
					 {
						 if(gpAlarmbit->bit_IN_OVER_VA==1) 
							 minusAlarm(IN_VA,0,HIGH_);
							gpAlarmbit->bit_IN_OVER_VA=0;
						 
					 }
					 
					 	 if(pgACmointor->st_Ia>gInOverILimit)//A相过流
					 {
						if(gpAlarmbit->bit_IN_OVER_IA==0) 
						 addAlarm(IN_IA,0,HIGH_);
						 gpAlarmbit->bit_IN_OVER_IA=1;
					 }
					 else
					 {
							if(gpAlarmbit->bit_IN_OVER_IA==1) 
								minusAlarm(IN_IA,0,HIGH_);
							gpAlarmbit->bit_IN_OVER_IA=0;
					 }
					 
			
					 
					 

               	if(pgACmointor->st_Ub>gInOverVLimit)//B相过压
							 {
								if(gpAlarmbit->bit_IN_OVER_VB==0) 
								 addAlarm(IN_VB,0,HIGH_);
								 gpAlarmbit->bit_IN_OVER_VB=1;
									acAlarmV[1]=2;
							 }
							 else if(pgACmointor->st_Ub<(gInOverVLimit-200))//B相过压恢复
							 {
								 if(gpAlarmbit->bit_IN_OVER_VB==1) 
									 minusAlarm(IN_VB,0,HIGH_);
									gpAlarmbit->bit_IN_OVER_VB=0;
							
								
							 }
							 

//							 if(pgACmointor->st_Ib>gInOverILimit)//B相过流
//							 {
//								if(gpAlarmbit->bit_IN_OVER_IB==0) 
//								 addAlarm(IN_IB,0,HIGH_);
//								 gpAlarmbit->bit_IN_OVER_IB=1;
//							 }
//							 else 
//							 {
//									if(gpAlarmbit->bit_IN_OVER_IB==1) 
//										minusAlarm(IN_IB,0,HIGH_);
//									gpAlarmbit->bit_IN_OVER_IB=0;
//							 }
							 
							 
							 		 if(pgACmointor->st_Uc>gInOverVLimit)//C相过压
							 {
								if(gpAlarmbit->bit_IN_OVER_VC==0) 
								 addAlarm(IN_VC,0,HIGH_);
								 gpAlarmbit->bit_IN_OVER_VC=1;
								 acAlarmV[2]=2;
							 }
							 else if(pgACmointor->st_Uc<(gInOverVLimit-200))//C相过压恢复
							 {
								 if(gpAlarmbit->bit_IN_OVER_VC==1) 
									 minusAlarm(IN_VC,0,HIGH_);
									gpAlarmbit->bit_IN_OVER_VC=0;
							
							 }
							 
							 
//							 if(pgACmointor->st_Ic>gInOverILimit)//C相过流
//							 {
//								if(gpAlarmbit->bit_IN_OVER_IC==0) 
//								 addAlarm(IN_IC,0,HIGH_);
//								 gpAlarmbit->bit_IN_OVER_IC=1;
//							 }
//							 else
//							 {
//									 if(gpAlarmbit->bit_IN_OVER_IC==1) 
//										minusAlarm(IN_IC,0,HIGH_);
//									gpAlarmbit->bit_IN_OVER_IC=0;
//							 }

							 
							 		 
							if(pgACmointor->st_Frq>gOverFLimit/10)//频率过高
							 {
//								if(gpAlarmbit->bit_OVER_FRQ==0) 
////								 addAlarm(FRQ,0,HIGH_);
//								 gpAlarmbit->bit_OVER_FRQ=1;
								 acAlarmV[3]=2;
							 }
							 else if(pgACmointor->st_Frq<(gOverFLimit/10-5))
							 {
									if(gpAlarmbit->bit_OVER_FRQ==1) 
										minusAlarm(FRQ,0,HIGH_);
									gpAlarmbit->bit_OVER_FRQ=0;
									acAlarmV[3]=0;
							 }


							
               if(gAcFlag == 0)
							 {
											 //三相交流停电状态
											 if(ACstopflag==0)
											 {
													ACstopflag=1;
														acAlarmV[7]=0xE0;//交流停电
														 mod=2;//电池供电
														 addAlarm(ACINPUT,0,STOP_SUPPLY);
												    outAlarm[12]=1;
												}
								
											 if(*((u16 *)&gpSysData[DCVOLTAGE])<gOutOwrVLimit)//电池欠压
													 {
//															 if(gpAlarmbit->bit_OWR_V==0) 
//															 addAlarm(BATTSUPPLY_ALARM,0,LOW_VOLT);
//															gpAlarmbit->bit_OWR_V=1;
//															 AlarmVolitage=1;
													 }	
													 else if(*((u16 *)&gpSysData[DCVOLTAGE])>(gOutOwrVLimit+10))
													 {
															 if(gpAlarmbit->bit_OWR_V==1) 
																 minusAlarm(BATTSUPPLY_ALARM,0,LOW_VOLT);
															 gpAlarmbit->bit_OWR_V=0;
														
													 }
											 
											 
									 // if(*((u16 *)&gpSysData[DCVOLTAGE])>goutPutOwrV)//输出欠压恢复
											{
													 if(gpAlarmbit->bit_OWR_V2==1) 
														 minusAlarm(OUT_V,0,LOW_VOLT,1);
													 gpAlarmbit->bit_OWR_V2=0;
												
											 }	 
											 
											 
								       if(gpAlarmbit->bit_OWR_PHA==1) 
													 {			
																minusAlarm(OWR_PHA,0,NO,1);
																gpAlarmbit->bit_OWR_PHA=0;
													 }
												 
												 
												  if(gpAlarmbit->bit_IN_OWR_VA==1) 
													{			
      													minusAlarm(IN_VA,0,LOW_,1);
															  gpAlarmbit->bit_IN_OWR_VA=0;
													}
											 
											 
											    if(gpAlarmbit->bit_OWR_PHB==1) 
													 {			
																 minusAlarm(OWR_PHB,0,NO,1);
																gpAlarmbit->bit_OWR_PHB=0;
													 }
												 
												 
												  if(gpAlarmbit->bit_IN_OWR_VB==1) 
													{			
      													minusAlarm(IN_VB,0,LOW_,1);
															gpAlarmbit->bit_IN_OWR_VB=0;
													}
											 
											 
											     if(gpAlarmbit->bit_OWR_PHC==1) 
													 {			
																 minusAlarm(OWR_PHC,0,NO,1);
																gpAlarmbit->bit_OWR_PHC=0;
													 }
												 
												 
												  if(gpAlarmbit->bit_IN_OWR_VC==1) 
													{			
      													minusAlarm(IN_VC,0,LOW_,1);
															gpAlarmbit->bit_IN_OWR_VC=0;
													}
											 
											    if(gpAlarmbit->bit_OWR_FRQ==1) 
													{
																	minusAlarm(FRQ,0,LOW_,1);
																	gpAlarmbit->bit_OWR_FRQ=0;
																	acAlarmV[3]=0;
													}
											 
											 
											 
											 
											 
											 
											 
		
									
							 }
							 else//三相交流非停电状态
							 { 
											 if(ACstopflag==1) 
											{  
													ACstopflag=0;
													minusAlarm(ACINPUT,0,STOP_SUPPLY);
													acAlarmV[7]=0;
													mod=0;
												  outAlarm[12]=0;
											}
											
									     
									
									
									    // if(*((u16 *)&gpSysData[DCVOLTAGE])>gOutOwrVLimit)//电池低压恢复
											 {
													 if(gpAlarmbit->bit_OWR_V==1) 
														 minusAlarm(BATTSUPPLY_ALARM,0,LOW_VOLT,1);
													 gpAlarmbit->bit_OWR_V=0;
												
											 }
											 
											 
											 
														if(*((u16 *)&gpSysData[DCVOLTAGE])<goutPutOwrV)//输出欠压
													 {
															 if(gpAlarmbit->bit_OWR_V2==0) 
															 addAlarm(OUT_V,0,LOW_VOLT);
															gpAlarmbit->bit_OWR_V2=1;
															 AlarmVolitage=1;
													 }
													 else if(*((u16 *)&gpSysData[DCVOLTAGE])>(goutPutOwrV+10))
													 {
															 if(gpAlarmbit->bit_OWR_V2==1) 
																 minusAlarm(OUT_V,0,LOW_VOLT);
															 gpAlarmbit->bit_OWR_V2=0;
														
													 }	
													 
											
                    if((gSinglePhase & 0x07) != 0)	
										{											
													 if(pgACmointor->st_Frq<gOwrFLimit/10)//频率过低
															 {
																if(gpAlarmbit->bit_OWR_FRQ==0) 
																 addAlarm(FRQ,0,LOW_);
																 gpAlarmbit->bit_OWR_FRQ=1;
																 acAlarmV[3]=1;
															 }
															 else  if(pgACmointor->st_Frq>=(gOwrFLimit/10+5))
															 {
																	if(gpAlarmbit->bit_OWR_FRQ==1) 
																	minusAlarm(FRQ,0,LOW_);
																	gpAlarmbit->bit_OWR_FRQ=0;
																	 acAlarmV[3]=0;
															 }		
											
									     
									  }
										else
										{
											
											  if(gpAlarmbit->bit_OWR_FRQ==1) 
												{
																	minusAlarm(FRQ,0,LOW_,1);
																	gpAlarmbit->bit_OWR_FRQ=0;
																	 acAlarmV[3]=0;
												}
										}
										
										 if( (gSinglePhase & 0x04) == 0x04)  //A相缺相及欠压告警
										 {
											 
															 if(pgACmointor->st_Ua<5000)
															 {
																if(gpAlarmbit->bit_OWR_PHA==0) 
																 addAlarm(OWR_PHA,0,NO);
																 gpAlarmbit->bit_OWR_PHA=1;
																	acAlarmV[0]=3;
															 }
															 else
															 {
																 if(gpAlarmbit->bit_OWR_PHA==1) 
																	 minusAlarm(OWR_PHA,0,NO);
																	gpAlarmbit->bit_OWR_PHA=0;

															 }
														 
															 
															 if((pgACmointor->st_Ua<gInOwrVLimit)&& (pgACmointor->st_Ua>=5000))//A相欠压//在对应相位不缺相时，才能产生欠压告警
																 {
																	if(gpAlarmbit->bit_IN_OWR_VA==0) 
																		 addAlarm(IN_VA,0,LOW_);
																		 gpAlarmbit->bit_IN_OWR_VA=1;
																		acAlarmV[0]=1;
																 }
																 else if(pgACmointor->st_Ua>(gInOwrVLimit+200))
																 {
																	 if(gpAlarmbit->bit_IN_OWR_VA==1) 
																		minusAlarm(IN_VA,0,LOW_);
																		gpAlarmbit->bit_IN_OWR_VA=0;


																 } 
											 }
										 else
										 {
													 if(gpAlarmbit->bit_OWR_PHA==1) 
													 {			
																 minusAlarm(OWR_PHA,0,NO,1);
																gpAlarmbit->bit_OWR_PHA=0;
													 }
												 
												 
												  if(gpAlarmbit->bit_IN_OWR_VA==1) 
													{			
      													minusAlarm(IN_VA,0,LOW_,1);
															gpAlarmbit->bit_IN_OWR_VA=0;
													}
												 
												 
												 
												 
											 }
											 
										 
										 
										 if( (gSinglePhase & 0x02) == 0x02)  //B相缺相及欠压告警
										 {
										 
														if(pgACmointor->st_Ub<5000)
														 {
															if(gpAlarmbit->bit_OWR_PHB==0) 
															 addAlarm(OWR_PHB,0,NO);
															 gpAlarmbit->bit_OWR_PHB=1;
																acAlarmV[1]=3;
														 }
														 else
														 {
															 if(gpAlarmbit->bit_OWR_PHB==1) 
																	minusAlarm(OWR_PHB,0,NO);
																gpAlarmbit->bit_OWR_PHB=0;
														
														 }
														 
														 
															if((pgACmointor->st_Ub<gInOwrVLimit)&&(pgACmointor->st_Ub>=5000))//B相欠压，在对应相位不缺相时，才能产生欠压告警
															 {
																if(gpAlarmbit->bit_IN_OWR_VB==0) 
																 addAlarm(IN_VB,0,LOW_);
																 gpAlarmbit->bit_IN_OWR_VB=1;
																	acAlarmV[1]=1;
															 }
															 else if(pgACmointor->st_Ub>(gInOwrVLimit+200))
															 {
																 if(gpAlarmbit->bit_IN_OWR_VB==1) 
																	 minusAlarm(IN_VB,0,LOW_);
																	gpAlarmbit->bit_IN_OWR_VB=0;
																 
															 }
															 
												}
										 else
										 {
											 
											     if(gpAlarmbit->bit_OWR_PHB==1) 
													 {			
																 minusAlarm(OWR_PHB,0,NO,1);
																gpAlarmbit->bit_OWR_PHB=0;
													 }
												 
												 
												  if(gpAlarmbit->bit_IN_OWR_VB==1) 
													{			
      													minusAlarm(IN_VB,0,LOW_,1);
															gpAlarmbit->bit_IN_OWR_VB=0;
													}
										 }
											 
										 
										 
										 
										
                     if( (gSinglePhase & 0x01) == 0x01)  //C相缺相及欠压告警
										 {
																if(pgACmointor->st_Uc<5000)
														 {

															if(gpAlarmbit->bit_OWR_PHC==0) 
															 addAlarm(OWR_PHC,0,NO);
															 gpAlarmbit->bit_OWR_PHC=1;
																acAlarmV[2]=3;
														 }
														 else
														 {
																if(gpAlarmbit->bit_OWR_PHC==1) 
																	minusAlarm(OWR_PHC,0,NO);		 
																	gpAlarmbit->bit_OWR_PHC=0;										
																
														 }
														 
															if((pgACmointor->st_Uc<gInOwrVLimit)&&(pgACmointor->st_Uc>=5000))//C相欠压，在对应相位不缺相时，才能产生欠压告警
															{
																if(gpAlarmbit->bit_IN_OWR_VC==0) 
																 addAlarm(IN_VC,0,LOW_);
																 gpAlarmbit->bit_IN_OWR_VC=1;
																	acAlarmV[2]=1;
															}
															else if(pgACmointor->st_Uc>(gInOwrVLimit+200))
														 {
																 if(gpAlarmbit->bit_IN_OWR_VC==1) 
																	 minusAlarm(IN_VC,0,LOW_);
																	gpAlarmbit->bit_IN_OWR_VC=0;
																	
															}	
													
				
										 }											 							
							       else
										 {
											   if(gpAlarmbit->bit_OWR_PHC==1) 
													 {			
																 minusAlarm(OWR_PHC,0,NO,1);
																gpAlarmbit->bit_OWR_PHC=0;
													 }
												 
												 
												  if(gpAlarmbit->bit_IN_OWR_VC==1) 
													{			
      													minusAlarm(IN_VC,0,LOW_,1);
															gpAlarmbit->bit_IN_OWR_VC=0;
													}
										 }

							 }
							 
						 			 


								


							 
								 
			
				

		
		}			 
		//			 
				

		{//模块告警							 
					u8 * moduleAlarm=(u8 *)pModuledata->GetDataAddr(WRANNING); 
					u8 * moduleph=	(u8 *)pModuledata->GetDataAddr(PHASEPOSITION);				 
												  u32  tmp=1;
			
			   if(ACstopflag==0){//只有不停电时，才产生模块告警
					 for(u8 i=0;i<ModuleOnlineMessage[2];i++)
					    {  
								
								   if((moduleph[i]%3==0x01)&&((gmoduleInputLowV&0x01)==0x01))
									 {
										   tmp<<=1;
										   continue;//跳过相应相位缺相的模块产生告警
									 }
									 
									  if((moduleph[i]%3==0x02)&&((gmoduleInputLowV&0x02)==0x02))
									 {
										   tmp<<=1;
										   continue;//跳过相应相位缺相的模块产生告警
									 }
								
								
								  	  if((moduleph[i]%3==0)&&(moduleph[i]!=0)&&((gmoduleInputLowV&0x04)==0x04))
									 {
										   tmp<<=1;
										   continue;//跳过相应相位缺相的模块产生告警
									 }
								
								
								
								  if(moduleAlarm[i]==1)//模块故障
									{
										 if((moduleBreakFlag&tmp)==0)
											 addAlarm(MODULE,i+1,BROKEN);
										    moduleBreakFlag|=tmp;
									}
									else            
									{
										    if((moduleBreakFlag&tmp)!=0)
												minusAlarm(MODULE,i+1,BROKEN);//模块故障恢复
										 	moduleBreakFlag&=~tmp;
									}
								
								
								  if((pModule->m_ModuleCommStatus&tmp)==0)//通信断开
									{
										   if((moduleCommBreakFlag&tmp)==0)
										    addAlarm(MODULE,i+1,COMM_BROKEN);
									   	moduleCommBreakFlag|=tmp;
									}
									else//通信连接上
									{
										  if((moduleCommBreakFlag&tmp)!=0)
												minusAlarm(MODULE,i+1,COMM_BROKEN);//通信故障恢复
										 	moduleCommBreakFlag&=~tmp;
									}
								   tmp<<=1;
							}	
						}							
				}	
		//
				
		{//电池温度告警
			 
												 if(*((s16 *)(&gpSysData[ENV_TEMP]))>ghtemp)
												 {
															if(gpAlarmbit->bit_BATT_HTEMP==0)
															{addAlarm(BATT_TEMP,0,HIGH_);
																 galram=2;//过高
															}
																	gpAlarmbit->bit_BATT_HTEMP=1;
															  
												 }
												 else
												 {
															 if(gpAlarmbit->bit_BATT_HTEMP==1)
															 {minusAlarm(BATT_TEMP,0,HIGH_);
																  galram=0;//正常
															 }
													 
																gpAlarmbit->bit_BATT_HTEMP=0;
															
												 }										 
												 
												 if(*((s16 *)(&gpSysData[ENV_TEMP]))<((s16)gltemp)&&(*((s16 *)(&gpSysData[ENV_TEMP]))>-2900))
												 {
															if(gpAlarmbit->bit_BATT_LTEMP==0)
															{
																	addAlarm(BATT_TEMP,0,LOW_);
																  galram=1;//过低
															}
																	gpAlarmbit->bit_BATT_LTEMP=1;
															   
												 }
												 else
												 {
																 if(gpAlarmbit->bit_BATT_LTEMP==1)
																 {
																	  minusAlarm(BATT_TEMP,0,LOW_);
																	 galram=0;//正常
																 }
																gpAlarmbit->bit_BATT_LTEMP=0;
																 
												 }			

		}	
		//
												 
		{//电池电流告警										 
												//if((*((s16 *)(&gpSysData[TOTAL_BATTI]))<-15)||(ModuleOnlineMessage[1]==0))
												if(*((s16 *)(&gpSysData[TOTAL_BATTI]))<-15)//||(ModuleOnlineMessage[1]==0))
												 {
//													 if(gpAlarmbit->bit_BATTSUPPLY_ALARM==0)
//																	addAlarm(BATTSUPPLY_ALARM,0,NO);
//																	gpAlarmbit->bit_BATTSUPPLY_ALARM=1;
												 }
												 else
												 {
													if(gpAlarmbit->bit_BATTSUPPLY_ALARM==1)
																	minusAlarm(BATTSUPPLY_ALARM,0,NO);
													 
																	gpAlarmbit->bit_BATTSUPPLY_ALARM=0;
												 }
												 
												 
		}										 
		//									 
																					 
		{//电池下电及告警
			

						 if(gbattDownMod==1)	
							{					 
								if(*((u16 *)&gpSysData[DCVOLTAGE])<gdownV)
								{
									 
									downflag=0x80;
									 if(gpAlarmbit->bit_BATTDOWN_ALARM ==0)
									 {  
//										 addAlarm(BATTDOWN_ALARM,0,NO);
//											 gpAlarmbit->bit_BATTDOWN_ALARM=1; 
											//gsecondtimer2=0;
									 }
									 if(gbattDownDelay==0)
										pgh52c0->m_do._doBit.output2=1;//DO b2对于应OC11 电池下电
									 
									 
								}
								else
								{  if(*((u16 *)&gpSysData[DCVOLTAGE])>(recoverbat))
											{
												 pgh52c0->m_do._doBit.output2=0;//DO对于应DO11
												downflag=0;
												
												 if(gpAlarmbit->bit_BATTDOWN_ALARM ==1)
												 {
													 minusAlarm(BATTDOWN_ALARM,0,NO);
													 gbattDownDelay=30;
												 }
												gpAlarmbit->bit_BATTDOWN_ALARM=0; 
											}
								}
							}
							else if(gbattDownMod==2)
							{
										if(gbattDownCount==0)
											{
													pgh52c0->m_do._doBit.output2=1;//DO b2对于应DO11 电池下电
													downflag=0x80;
//													 if(gpAlarmbit->bit_BATTDOWN_ALARM ==0)
//														 addAlarm(BATTDOWN_ALARM,0,NO);
//														 gpAlarmbit->bit_BATTDOWN_ALARM=1; 
//												 
												
											}
											else
											{
													 pgh52c0->m_do._doBit.output2=0;//DO b2对于应DO11
													downflag=0;
													if(gpAlarmbit->bit_BATTDOWN_ALARM ==1)
													 minusAlarm(BATTDOWN_ALARM,0,NO);
													gpAlarmbit->bit_BATTDOWN_ALARM=0; 
											}
														
									
							}
					
							else
							{
									pgh52c0->m_do._doBit.output2=0;//DO b2对于应DO10
									downflag=0;
								
									if(gpAlarmbit->bit_BATTDOWN_ALARM ==1)
									 minusAlarm(BATTDOWN_ALARM,0,NO);
								 gpAlarmbit->bit_BATTDOWN_ALARM=0; 
								
							}		
							
//							if(*((u16 *)&gpSysData[DCVOLTAGE])>5800)//固定过压下电阈值58.00V
//							{
//								downflag=0x80;
//								 if(gpAlarmbit->bit_BATTDOWN_ALARM ==0)
//								 {  
//									 addAlarm(BATTDOWN_ALARM,0,NO);
//										 gpAlarmbit->bit_BATTDOWN_ALARM=1; 
//								 }
//								 if(gbattDownDelay==0)
//									pgh52c0->m_do._doBit.output2=1;//DO b2对于应OC11 电池下电
//							}
//							else
//							{
//								if(*((u16 *)&gpSysData[DCVOLTAGE])<5700)//固定过压恢复电压57.00V
//										{
//											 pgh52c0->m_do._doBit.output2=0;//DO对于应DO11
//											downflag=0;
//											 if(gpAlarmbit->bit_BATTDOWN_ALARM ==1)
//											 {
//												 minusAlarm(BATTDOWN_ALARM,0,NO);
//												 gbattDownDelay=30;
//											 }
//											gpAlarmbit->bit_BATTDOWN_ALARM=0; 
//										}
//							}

              //电池供电故障
             if(ghadbattflag==0)	
						 {
									 if(battbreak==0)		
									 {									 
											addAlarm(BATTSUPPLY_ALARM,0,BROKEN);
											battbreak=1;
									 }
								    	 
						 }
            else
						{
									 if(battbreak==1)		
									 {									 
										 minusAlarm(BATTSUPPLY_ALARM,0,BROKEN);
										 battbreak=0;
									 }
						}							
												 
												 
		}										 
		//										 
		{
			SetBattWarning();//锂电告警
		}										

		{
			SetInvWarning();//逆变器告警
		}
		

		if((gWarnbit&0x007fffE0)!=0)//检查输入告警
		        outAlarm[0]=1;
				else 
					  outAlarm[0]=0;
				
				  if((gWarnbit&0x00000007)!=0)//检查输出电压告警
		        outAlarm[1]=1;
				else
					  outAlarm[1]=0;
				
							if(((moduleBreakFlag&romveModuleMasklist)|(moduleCommBreakFlag&romveModuleMasklist))!=0)//模块告警
					{
						outAlarm[2]=1;
					}
					else
					{
							outAlarm[2]=0;
					}
				
		 	//模块告警：按模块类型拆分为整流/光伏两路DO
//					{
//						u32 moduleFaultMask=((moduleBreakFlag|moduleCommBreakFlag)&romveModuleMasklist);
//						u32 acdcMask=0,dcdcMask=0;
//						u8 * moduleType=(u8 *)pModuledata->GetDataAddr(MODULETYPE);
//						
//						for(u8 i=0;i<ModuleOnlineMessage[2];i++)
//						{
//							if((moduleType[i]==ACDC)||(moduleType[i]==ACDC_OFF))
//								acdcMask|=((u32)1<<i);			//整流模块位
//							else if((moduleType[i]==DCDC)||(moduleType[i]==DCDC_OFF))
//								dcdcMask|=((u32)1<<i);			//光伏模块位
//						}
//						
//						if((moduleFaultMask&acdcMask)!=0)		//整流模块告警
//							outAlarm[2]=1;
//						else
//							outAlarm[2]=0;
//						
//						if((moduleFaultMask&dcdcMask)!=0)		//光伏模块告警
//							outAlarm[18]=1;
//						else
//							outAlarm[18]=0;
//					}

					
				 if((gWarnbit&0xE0000000)!=0)//熔丝告警
		        outAlarm[3]=1;
				else
					  outAlarm[3]=0;
				
				  if((gWarnbit&0x0f800000)!=0)//环境
		        outAlarm[4]=1;
				else
					  outAlarm[4]=0;
				
		//温度高告警（MPPT、逆变器与PACK任一温度高）  
				{  
					u8 tempHighFlag = 0;  
 
					// 1. MPPT/模块高温  
					if(MAlarm_TempH != 0)  
					{  
						tempHighFlag = 1;  
						
					}  

  
					// 2. 逆变器高温 (DI_status bit9)  
					if(inv.Alarm_Temp)  
						tempHighFlag = 1;  
  
					// 3. PACK高温 (BattWarning bits  
					for(u8 i = 0; i < LI_BATTERY_NUM; i++)  
					{  
						if((batt[i].BattWarning & 0x5300) != 0)  
						{  
							tempHighFlag = 1;  
							break;  
						}  
					}  
  
					outAlarm[6] = tempHighFlag;  
				}
				//锂电池故障告警
				{
					u8 battFaultFlag = 0;
					for(u8 i = 0; i < LI_BATTERY_NUM; i++)
					{
						if((batt[i].B_Status & 0x37) != 0)
						{
							addAlarm(BATTSUPPLY_ALARM,i+1,BROKEN);
							battFaultFlag = 1;
							break;
						}
						else
						{
							minusAlarm(BATTSUPPLY_ALARM,i+1,BROKEN);
						}
					}
					outAlarm[7] = battFaultFlag;
				}
				if(locdDownFlag!=0)//负载下电
				{
					outAlarm[10]=1;
				}
				else
				{
					outAlarm[10]=0;
				}
				 if((gWarnbit&0x00000008)!=0)//电池下电
				 {
					outAlarm[11]=1;
				}
				else
				{
					outAlarm[11]=0;
				}
					
         if((gWarnbit&0x00000006)!=0)//输出电低告警
		    outAlarm[13]=1;
				else
				outAlarm[13]=0;

       if((gWarnbit&0x10000000)!=0)//门禁告警
		    outAlarm[14]=1;
				else
				outAlarm[14]=0;

			 if((gWarnbit&0x08000000)!=0)//烟雾告警
		    outAlarm[15]=1;
				else
				outAlarm[15]=0;
				
				if((gWarnbit&0x04000000)!=0)//水浸告警
		    outAlarm[16]=1;
				else
				outAlarm[16]=0;
  
        if((gWarnbit&0x00100000)!=0)//防雷告警
		    outAlarm[17]=1;
				else
				outAlarm[17]=0;
				
				//公共告警
					if(			
					    (gWarnbit!=0)||   //其它所有告警
					    (outAlarm[2]!=0)||//模块告警
					    (outAlarm[10]!=0)||	//下电告警
							(outAlarm[7]!=0)	//电池故障告警
						)
				{
					outAlarm[5]=1;
				}
				else
				{
					outAlarm[5]=0;
				}
				
				u8 doChNum = 6;
				if(gSetExternDo == 0)  //未使用扩展Do
				{
						doChNum = 6;
				}
				else if(gSetExternDo == 1)//使用扩展Do
				{
					 doChNum = 9;
				}
				
				
				
			  if(gTestDo==0)
				{
					for(u8 i=0;i<doChNum;i++)			
					{
							// if( gInPutAlarm[i].st_behavior>0)
							if(gDoType[i]>0)
							{
								//if(outAlarm[gInPutAlarm[i].st_behavior-1]!=0)
								if(outAlarm[gDoType[i]-1]!=0)
								{
									//动作继电器
									 pgh52c0->setdo(13-i);//output13对应于实际硬件的 端口1     output8 对应于实际硬件的 端口5 
								}
								else
								{
									//关闭继电器
									 pgh52c0->clrdo(13-i);
								}
							}
							else
							{
								//关闭继电器
									 pgh52c0->clrdo(13-i);
							}
				}
			}
				

					
}

void BeeAndLed(void)
{
		 static u8 prBattWarnFlag=0;      //  上一次的电池告警汇总标志
		 static u8 prInvWarnFlag=0;        // 
		 if((gWarnbit!=*((u32 *)&pwarnRecored[0]))||((moduleBreakFlag&romveModuleMasklist)!=*((u32 *)&pwarnRecored[4]))||
							        ((moduleCommBreakFlag&romveModuleMasklist)!=*((u32 *)&pwarnRecored[8]))||
						                                       (gDiInPutFlag!=*((u16 *)&pwarnRecored[12]))||
						                                        (ACstopflag!=pwarnRecored[14])||
						                                        (locdDownFlag!=pwarnRecored[15])||
						                                        (battbreak!=pwarnRecored[16])||
																										(gBattWarnFlag!=prBattWarnFlag)||  
		                                                (gInvWarnFlag!=prInvWarnFlag))   
							  {

									     
										
									
									
									 if((gWarnbit!=0)||((moduleBreakFlag&romveModuleMasklist)!=0)||
							        ((moduleCommBreakFlag&romveModuleMasklist)!=0)||
						                                       (gDiInPutFlag!=0)||
						                                        (ACstopflag!=0)||
						                                        (locdDownFlag!=0)||
						                                        (battbreak!=0)	||	 
																								   	(gBattWarnFlag!=0)||
																										(gInvWarnFlag!=0))     
									
									 {
										  ctrl_bee=3;
									 }
									 else
							     {

									    ctrl_bee=0;
								   }		



                    *((u32 *)&pwarnRecored[0])=gWarnbit;
										*((u32 *)&pwarnRecored[4])=(moduleBreakFlag&romveModuleMasklist);
										*((u32 *)&pwarnRecored[8])=(moduleCommBreakFlag&romveModuleMasklist);
										*((u16 *)&pwarnRecored[12])=gDiInPutFlag;
									
                    pwarnRecored[14]=ACstopflag;
									  pwarnRecored[15]=locdDownFlag;
									  pwarnRecored[16]=battbreak;
										prBattWarnFlag=gBattWarnFlag;   
									  prInvWarnFlag=gInvWarnFlag;

									 
									
								}		
							  
                   ledFlash(ctrl_bee);		
}







