

#include "powercan.h"
#include "globalval.h"
u32 gAcStopTime[4]={5,5,5,5};
u8 ticktimeDelay[4]={20,20,20,20};
u8 ticktimeAC[4]={0,0,0,0};
u8 delayDownFlag[4]={0,0.0,0};
extern u16 gVac[7];

u8 acdelay=140;
void DownElectronicOnTick(void) //每秒调用1次
{
	for(u8 i=0;i<4;i++)
	{
		   if(
				     (gAcFlag==0)                                                //当前是交流停电 
			    && (gDcParam0[i].st_downModle == LD_STOP_V_TIM)                //当前分路处于时间下电模式
		     )
			 
			   {

				 
				     if(gAcStopTime[i]>0)
							gAcStopTime[i]--;
				 
			   }
				 else
				 {
							gAcStopTime[i]=gDcParam1[i].st_LDDelay*6;
				 }
			 
			
			if(
				        (*((u16 *)&gpSysData[DCVOLTAGE])<gDcParam0[i].st_LDVoltage)//当前总线电压少于该分路设定的下电电压
				    && (gDcParam0[i].st_downModle == LD_VOL)                       //当前分路处于电压下电模式
			  )
			{
				 if(ticktimeDelay[i]>0)
				  ticktimeDelay[i]--;
			}
			else if(	
				        (*((u16 *)&gpSysData[DCVOLTAGE])>5800)//当前总线电压高于该分路设定的过压下电电压
				    && (gDcParam0[i].st_downModle == LD_OVER_V)                     //当前分路处于过压下电模式
			  )
			{
				 if(ticktimeDelay[i]>0)
				  ticktimeDelay[i]--;
			}
			
			else
			{
				  ticktimeDelay[i]=20;//重置延时计数
			}
			
			
			
			 if((gVac[0]==0)&&(gVac[1]==0)&&(gVac[2]==0))
			{
				if(acdelay>0)
					acdelay--;
			}
			else
			{
				 acdelay=140;
			}
		
			
			
			
			
			
	}
					
}


void ADMonlineDetect(void)
{
	if(gAcmOnLineCount<250)
				      gAcmOnLineCount++;
           if(gAcmOnLineCount==249)
					 {//交流模块掉失

						 
						 gAcOnLineFlag=0;//
					 
					  }	 
					 
	for(int i=0;i<3;i++)
	{
			if(acOnlineTimer[i]>0)
			{
				acOnlineTimer[i]--;
			}
			else if(acOnlineTimer[i]==0)//计数超时,模块不在线
			{
				gVac[i] = 0;  //将对应相位电压清零
			}
	
	}
						
	
}





void DownElectronicDetectAC(void)
{
    if(gAcOnLineFlag==0)
		{
			  
			    pgACmointor->st_Ua=gVac[1];
         pgACmointor->st_Ub=gVac[2];
			   pgACmointor->st_Uc=gVac[0];
			    
			   pgACmointor->st_Frq=gVac[3];//用模频率替代交流单元测试的C相

			
			
			    pgACmointor->st_Ia=*(u16 *)&gpSysData[INA_CURR];
			     
			    pgACmointor->st_Ib=*(u16 *)&gpSysData[INB_CURR];
				
					pgACmointor->st_Ic=*(u16 *)&gpSysData[INC_CURR];
					
					
					
				 pgACmointor->st_Pa=0;	
			   pgACmointor->st_Pb=0;
				 pgACmointor->st_Pc=0;
				
				pgACmointor->st_totalenergy=0;;
				
				
				 if(
				        (gVac[0]==0)&&(gVac[1]==0)&&(gVac[2]==0)
						  )
						{
							 if(gAcFlag==1){	
                   gAcFlag=0;
							}

						}
						else if(
						          (gVac[0]>16000)||(gVac[1]>16000)||(gVac[2]>16000)
							     )
						{
							  if(gAcFlag==0)
								{
							    gAcFlag=1;							
								}
						}
					
			
			
			
		}
		else 
		{
		
		
						if(
									((pgACmointor->st_Ua<5000)&& (pgACmointor->st_Ub<5000)&&(pgACmointor->st_Uc<5000)&&(gSinglePhase==0))||////交流停电
									((pgACmointor->st_Ua<5000)&&(gSinglePhase==1))//单相
							)
							 {
									
									
								 
								 if(gAcFlag==1){
//												gAcStopTime[0]=gDcParam1[0].st_LDDelay*6;//gDcParam1[n].st_LDDelay单位为0.1min 为6秒
//									      gAcStopTime[1]=gDcParam1[1].st_LDDelay*6;
//								        gAcStopTime[2]=gDcParam1[2].st_LDDelay*6;//gDcParam1[n].st_LDDelay单位为0.1min 为6秒
//									      gAcStopTime[3]=gDcParam1[3].st_LDDelay*6;
				
                     gAcFlag=0;
									}
								 
									
									 
									
									
								
								 
								}
								else//交流有电
								{
									
									if(gAcFlag==0)
									
									gAcFlag=1;
									
								}
		}

	   
	


       *((s16 *)&gpSysData[PHA_VOLTAGE])=pgACmointor->st_Ua;
		   *((s16 *)&gpSysData[PHB_VOLTAGE])=pgACmointor->st_Ub;
		   *((s16 *)&gpSysData[PHC_VOLTAGE])=pgACmointor->st_Uc;
       *((s16 *)&gpSysData[FREQ])=pgACmointor->st_Frq;

}
void setRelay(u8 ch,u8 act)
{
	       if(ch==1)
	        pgh52c0->m_do._doBit.output0=act;//   b0-OC9 
				 else if(ch==2)
					pgh52c0->m_do._doBit.output1=act;//   b1-OC10 
				 else if(ch==3)
				  pgh52c0->m_do._doBit.output5=act;//   b1-OC6
				 else if(ch==4)
   				pgh52c0->m_do._doBit.output6=act;//   b1-OC7
}
void DownElectronicCtrl(void)
{  u8  i;
	 u16 *precoverV=&recoverV1;
	 u8  *pDC8data=gDCdistribution.pst_status;
   if(genableTimeFlag==0)return;
		u8 tmp=1;
	 u8 downChNum = 4;
	if(gSetExternDo == 0)  //未使用扩展Do
	{
		  downChNum = 4;
	}
	else if(gSetExternDo == 1)//使用扩展Do
	{
		 downChNum = 2;
	}
	 for(i=0;i<downChNum;i++)
	{
		


			 switch( gDcParam0[i].st_downModle)
			 {
				 
				 case LD_NONE:
				 {      
					     pDC8data[i]&=0xFE;
				       if( (locdDownFlag&tmp)!=0)
							 {
							   setRelay(i+1,0);// 接上接触器，恢复供电
								 minusAlarm(MONITOR_BRANCH,i+1,DOWNELE);
								 locdDownFlag&=~tmp;
							 }
							 
				    
				     
				     break;
				}
				 case LD_VOL:
				 {
					             if(((*((u16 *)&gpSysData[DCVOLTAGE])<gDcParam0[i].st_LDVoltage))&&(ticktimeDelay[i]==0))
											 {
												      if((locdDownFlag&tmp)==0)//下电操作
																{
																	  locdDownFlag|=tmp;	
																	   setRelay(i+1,1);// 断开接触器，下电操作  
																		addAlarm(MONITOR_BRANCH,i+1,DOWNELE);
																	  pDC8data[i]|=0x01;
																}
				 
											 }
											 
											 
											 	 if(*((u16 *)&gpSysData[DCVOLTAGE])>precoverV[i])
												 {
															 if( (locdDownFlag&tmp)!=0)
																{
																		locdDownFlag&=~tmp;
																			setRelay(i+1,0);// 接上接触器，恢复供电
																		 minusAlarm(MONITOR_BRANCH,i+1,DOWNELE);
																			pDC8data[i]&=0xFE;
																}
												 }
											
											 
											 
						break;					 
				 }
				 case LD_STOP_V_TIM:
         {
					            
											 if((((gAcFlag==0)&&( gAcStopTime[i]==0)&&(gDcParam0[i].st_downModle==LD_STOP_V_TIM)))||   //时间下电
												                                             (*((u16 *)&gpSysData[DCVOLTAGE])<4320))     //母线电压于少43.2V
											 {
												        if((locdDownFlag&tmp)==0)//下电操作
																{
																	  locdDownFlag|=tmp;	
																	   setRelay(i+1,1);// 断开接触器，下电操作  
																		 addAlarm(MONITOR_BRANCH,i+1,DOWNELE);
																	    pDC8data[i]|=0x01;
																}
															
															
																
											 }

											  if((gAcFlag==1)&&(*((u16 *)&gpSysData[DCVOLTAGE])>precoverV[i]))
												{
													   if( (locdDownFlag&tmp)!=0)
															{
																   locdDownFlag&=~tmp;													
																   setRelay(i+1,0);// 接上接触器，恢复供电	  
																   minusAlarm(MONITOR_BRANCH,i+1,DOWNELE);
																   pDC8data[i]&=0xFE;
															}
												}
												
											 
												

					 
					 break;
				 }	
				 case LD_STOP_POWER: 
				 {            
            				  	pDC8data[i]&=0xFE;
				               if((locdDownFlag&tmp)==0)
														 {
																setRelay(i+1,1);// 断开接触器，下电操作  
																addAlarm(MONITOR_BRANCH,i+1,DOWNELE);
															  locdDownFlag|=tmp;
														 }
														 
				       break;
					}
				 
				 case LD_OVER_V:
				 {
						//过压下电：母线电压高于设定阈值(58.00V)且经20s确认后，断开接触器下电
						if(((*((u16 *)&gpSysData[DCVOLTAGE])>5800))&&(ticktimeDelay[i]==0))
						{
								if((locdDownFlag&tmp)==0)//下电操作
											{
													locdDownFlag|=tmp;	
													setRelay(i+1,1);// 断开接触器，下电操作  
													addAlarm(MONITOR_BRANCH,i+1,DOWNELE);
													pDC8data[i]|=0x01;
											}
						}
						//电压回落到恢复电压以下，恢复供电
						if(*((u16 *)&gpSysData[DCVOLTAGE])<5700)
						{
									if( (locdDownFlag&tmp)!=0)
											{
													locdDownFlag&=~tmp;
													setRelay(i+1,0);// 接上接触器，恢复供电
													minusAlarm(MONITOR_BRANCH,i+1,DOWNELE);
													pDC8data[i]&=0xFE;
											}
						}
					 
							break;
				 }
					
				 default:break;
														 
			 }
			 tmp<<=1;
			 
			
			 
	}
	
}
