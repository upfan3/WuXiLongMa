#include "SetMenuitem.h"
#include "Staggeredpeak.h"



u8 setPeakKey0=1;
u8 setPeakKey1=1;

extern u16 gVac[7];


// 门禁 水浸 烟雾 防雷 风机 空调 市电输入 油机输入 防雷开关 电池熔丝 负载熔丝1 负载熔丝2
u8 bitAlarmTypeList[12]={0,0,0,0,0,0,0,0,0,0,0,0};//输入告警DI 分警表 ，表中不同元素表示不同告警（顺序如上）。元素中各位表示同一种告警的序号（1表示该号告安警存在，0表示不存在），同一类告警最多有8个序号
extern u8 LocalInPutNb[2];

extern u8 downModle;
extern u8 timeDownEnable;
extern s8 UserDownSetItem[3];


extern u8 starDownTime[2];
extern u8 stopDownTime[2];

extern u16 passWord;

extern u16 battdeletectcount;
extern s16 preAlarmCount;
extern s16 preDayCount;
extern s16 preBattTestCount;
extern Item *pSysParaSetMenu;

extern u8 gTestDo;
extern u8 gSetCurrent;


s16 RecordOrderNumToGetAddr(RecordInfo * pRecord,u16 ReLen)
{
	s16 getaddr;
	     if(*( pRecord->_pOrder)==0) *( pRecord->_pOrder)=1;//强制指向第一第记录
	     if(*( pRecord->_pOrder)>*( pRecord->_pReMax))*( pRecord->_pOrder)=*( pRecord->_pReMax);
	
	
	      *( pRecord->_pOrder+1)=*( pRecord->_pReMax);
	
	       getaddr=*( pRecord->_pReTotal)-*( pRecord->_pOrder);
	
	        if(getaddr<0)
					{
						if(*( pRecord->_pReMax)<ReLen)
							{
								getaddr=0;	
								*( pRecord->_pOrder)=*( pRecord->_pReTotal);
							}
							else
							{
								getaddr=*( pRecord->_pReMax)+getaddr;
							}
						
					}
	
	
	         return getaddr;
	
}






u8 CheckParaBoundary(u16 *para,s16 l,s16 h)
{
	
	   if(*(s16 *)para>h){ *(s16 *)para=h;  return 1;}//上限 
	   if(*(s16 *)para<l){ *(s16 *)para=l;   return 2;}//下限
     return 0;
}

u8 CheckParaBoundaryU16(u16 *para,u16 l,u16 h)
{
	
	   if(*(u16 *)para>h){ *(u16 *)para=h;  return 1;}//上限 
	   if(*(u16 *)para<l){ *(u16 *)para=l;  return 1;}//下限 
		  return 0;
}


u8 CheckParaBoundary8(u8 *para,u8 l,u8 h)
{
	
	   if(*para>h){ *para=h;  return 1;}//上限 
	   if(*para<l){ *para=l;   return 2;}//下限
     return 0;
}


void  SetDCDMenu(Screen * pCurrentScreen)//直流屏更新
{
	         pdisDisPlayData[0]=gcourrentWorkStatus;
	          if(gWorkShiftMode==1)
				       pdisDisPlayData[1]=ACRunMode; 
						else if(gWorkShiftMode==0)
							 pdisDisPlayData[1]=0; 
				   pdisDisPlayData[2]=gPeakShaveOnoff;//削峰
				   pdisDisPlayData[3]=glimitflag;
				   pdisDisPlayData[4]=gsleepSucceedFlag;//休眠
						
							float *paraf=(float *)&pdisDisPlayData[5];
						   paraf[1]	=(float)(*(u16*)&gpSysData[USER_CURR])/10;
						   paraf[2]=60*(float)(*(u16*)&gpSysData[BATT_SOC])/10000*gSetBattC/paraf[1];
						u16 * buckt= (u16 *)(&pdisDisPlayData[13]);
						    if(paraf[2]<1440)
								 buckt[0]=paraf[2]*10;
							 else
								 buckt[0]=14400; 
}



void setSMRONOFF(Screen *pCurrentScreen)//设置模块开关机
{
	   //消除由于第一行产生意外产生的确认标志
	  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&ModuleOnlineMessage[4])&&(genterflag==1))
		{
			                         genterflag=0;
		}
	  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[12])&&(genterflag==1))
		{
			                         genterflag=0;
			
                                pdisDisPlayData[13]=1;//开关机电动标志，由第6条菜单触发
			                     
		}
		
}

void SetBootMenu(Screen * pCurrentScreen)//均充设置
{
	

	 if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[9])&&(genterflag==1))
		{    
			   
			   
			        
			                        
									gAutoBootEnable=pdisDisPlayData[9];
										 pgh52c0->savePara(&gAutoBootEnable);
								 
									genterflag=0;
							
		}
	 else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[0])
		{
			             CheckParaBoundary8(& pdisDisPlayData[0],1,185);             
			 
			             if(genterflag==1)
									{
											pMonitor->m_Autobootcount=86400*gAutoPeriod;
												 pgh52c0->savePara(&gAutoPeriod);
												genterflag=0;
									}
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[7])
		{
			        CheckParaBoundary8(&pdisDisPlayData[7],1,18);
                
			       if(genterflag==1)
						 {
							  gequalTimeMax=pdisDisPlayData[7];
								pgh52c0->savePara(&gequalTimeMax);
					 
							  genterflag=0;
						 }
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8 *)&gSetStartBRI)
		{
			        CheckParaBoundary((u16 *)&pdisDisPlayData[3],0,100);	
			       if(genterflag==1)
						 {
			        
			      						
			         pgh52c0->savePara(&gSetStartBRI);
			         genterflag=0;
						 }
		}
			else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8 *)&gSetEndBRI)
		{
			       
	              CheckParaBoundary((u16 *)&pdisDisPlayData[5],0,100);
			          if(genterflag==1)
								 {
										 pgh52c0->savePara(&gSetEndBRI);
										 genterflag=0;
								 }
		}
			else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8 *)&gstartdelay)
		{
			
			           CheckParaBoundary8(&pdisDisPlayData[1],0,180);
			          if(genterflag==1)
								{
			             gstartdelay=pdisDisPlayData[1];
			              pgh52c0->savePara(&gstartdelay);
			 
			             genterflag=0;
							  }
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8 *)&genddelay)
		{
			          CheckParaBoundary8(&pdisDisPlayData[2],0,180);
			          if(genterflag==1)
								{
			             genddelay=pdisDisPlayData[2];
			             pgh52c0->savePara(&genddelay);
			 
			             genterflag=0;
								}
		}
			else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[10])
		{
			
			       CheckParaBoundary8(&pdisDisPlayData[10],10,120);
			          if(genterflag==1)
								{
									gbootBattCap=pdisDisPlayData[10];
									pgh52c0->savePara(&gbootBattCap);
								}
			 
			    genterflag=0;
		}
		  if(pCurrentScreen->m_EnterStatus!=3)
			{
				  
				  pdisDisPlayData[0]=gAutoPeriod;
				     pdisDisPlayData[1]=gstartdelay;
				     pdisDisPlayData[2]=genddelay;
				
				    (*(u16 *)&pdisDisPlayData[3])=gSetStartBRI;
				    (*(u16 *)(&pdisDisPlayData[5]))=gSetEndBRI;
				      pdisDisPlayData[7]=gequalTimeMax;
				     pdisDisPlayData[9]=gAutoBootEnable;
		         pdisDisPlayData[10]=gbootBattCap;
			}
		
}

void SetBattTestMenu(Screen * pCurrentScreen)//电池测试设置
{
	         
	        
	          
	
	   if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[0])&&(genterflag==1))
		{
			                        
			    gtestPeriodEnable=pdisDisPlayData[0];
			
			   pgh52c0->savePara(&gtestPeriodEnable);
			    genterflag=0;
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[1])
		{
			            CheckParaBoundary8(& pdisDisPlayData[1],1,185);               
			      if(genterflag==1)
						{
								gtestPeriod=pdisDisPlayData[1];
								 pMonitor->m_testPeriodCount=gtestPeriod*86400;
								 pgh52c0->savePara(&gtestPeriod);
								genterflag=0;
						}
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[10])
		{
			        CheckParaBoundary((u16 *)&pdisDisPlayData[10],1,180);
			   if(genterflag==1)
				 {
							 gtestTimeout=pdisDisPlayData[10];
							pgh52c0->savePara(&gtestTimeout);
							genterflag=0;
				 }
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[3])
		{
			    
//			   CheckParaBoundary((u16 *)&pdisDisPlayData[3],4800,5000);
			  if(genterflag==1)
				{
			    pgh52c0->savePara(&gtestV);
			    genterflag=0;
				}
		}
	 if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[5])&&(genterflag==1))
		{
			                        
			    gbattTestMod=pdisDisPlayData[5];
			
			   pgh52c0->savePara(&gbattTestMod);
			    genterflag=0;
		}
	  else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[6])
		{
			    
			   CheckParaBoundaryU16((u16 *)&pdisDisPlayData[6],0,50000);
			  if(genterflag==1)
				{
			    pgh52c0->savePara(&gBattDisCap);
			    genterflag=0;
				}
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[8])
		{
			    
			   CheckParaBoundary((u16 *)&pdisDisPlayData[8],0,10000);
			  if(genterflag==1)
				{
			    pgh52c0->savePara(&gBattDisSoc);
			    genterflag=0;
				}
		}
	   else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[14])&&(genterflag==1))
		{
			
			
		}
	   else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[13])&&(genterflag==1))
		{
			if(pdisDisPlayData[13]==1)
			{
			pdisDisPlayData[13]=0;
			BTC_Low = 0;//清除告警
			}
			    genterflag=0;			
		}			       	
	



		
		
		
		
		if(pCurrentScreen->m_EnterStatus!=3)
			{
				 pdisDisPlayData[0]=gtestPeriodEnable;
				 pdisDisPlayData[1]=gtestPeriod;
				// pdisDisPlayData[2]=gtestTimeout;
				  (*(u16 *)(&pdisDisPlayData[10])) = gtestTimeout;
				 (*(u16 *)(&pdisDisPlayData[3]))=gtestV;
				
				  pdisDisPlayData[5]=gbattTestMod;
				 (*(u16 *)(&pdisDisPlayData[6]))= gBattDisCap;
         (*(u16 *)(&pdisDisPlayData[8]))= gBattDisSoc;
				
				
				
				
			}
	
}



void SetBattDownPara(Screen *pCurrentScreen)//电池下电参数设置
{
	
	       
	       
	       
	   if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[0])&&(genterflag==1))
		{
			                        
											gbattDownMod=pdisDisPlayData[0];
											pgh52c0->savePara(&gbattDownMod);
											genterflag=0;
		}
		else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gdownV)
		{
			                  CheckParaBoundary((u16 *)&pdisDisPlayData[1],3800,recoverbat-50);       
			                  if(genterflag==1)
												{
														pgh52c0->savePara(&gdownV);
														genterflag=0;
												}
		}
		else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&recoverbat)
		{
			                     CheckParaBoundary((u16 *)&pdisDisPlayData[5],gdownV+50,5400);    
														 if(genterflag==1)
														 {
															pgh52c0->savePara(&recoverbat);
															genterflag=0;
														 }
		}	
		else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gbattDownTime)
		{
			                         CheckParaBoundary((u16 *)&pdisDisPlayData[3],1,1440);
																if(genterflag==1)
																{
																	pgh52c0->savePara(&gbattDownTime);
																	genterflag=0;
																}
				}
		
		  if(pCurrentScreen->m_EnterStatus!=3)
			{
				  pdisDisPlayData[0]=gbattDownMod;
          *((u16 *)(&pdisDisPlayData[1]))=gdownV;
				  *((u16 *)(&pdisDisPlayData[3]))=gbattDownTime;
				  *((u16 *)(&pdisDisPlayData[5]))=recoverbat;
			}
}





void SetUserDownPara(Screen *pCurrentScreen)//设置用户下电
{
	 u16 *precoverV=&recoverV1;
	 
	       
	      
	       
	        
	      
				if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[1])&&( genterflag==1))
				{
					
					                      	gDcParam0[pdisDisPlayData[0]-1].st_downModle=pdisDisPlayData[1];  
					
					                        pgh52c0->savePara((u16 *)&gDcParam0[pdisDisPlayData[0]-1]+0);//指向st_downModle位置
					   genterflag=0;                     
	
				}
				else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[2])
				{
					
					                          CheckParaBoundary((u16 *)&pdisDisPlayData[2],4000, precoverV[pdisDisPlayData[0]-1]-50);
					                   if( genterflag==1)
														 {
					                      	gDcParam0[pdisDisPlayData[0]-1].st_LDVoltage=(*(u16 *)(&pdisDisPlayData[2]));
                                  pgh52c0->savePara((u16 *)&gDcParam0[pdisDisPlayData[0]-1]+3);		//指st_LDVoltage位置			
					                       genterflag=0; 
														 }															 
	
				}
					else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[4])
				{
					
					                      	 CheckParaBoundary((u16 *)&pdisDisPlayData[4],10,14400);
					
					                     if( genterflag==1)
															 {
					                        gDcParam1[pdisDisPlayData[0]-1].st_LDDelay=(*(u16 *)(&pdisDisPlayData[4]));  
					                         pgh52c0->savePara((u16 *)&gDcParam1[pdisDisPlayData[0]-1]+2);	//指st_LDDelay位置		
					                        
	                                 genterflag=0;
															 }
				}
					else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[6])&&( genterflag==1))
				{
					
					                      	gDcParam1[pdisDisPlayData[0]-1].st_LDEnergy=(*(u16 *)(&pdisDisPlayData[6])); 
                                   pgh52c0->savePara((u16 *)&gDcParam1[pdisDisPlayData[0]-1]+3);	//指st_LDEnergy位置							
					                        
	             genterflag=0;
				}
         else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[8])&&( genterflag==1))
				{
					
					                      	gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecEnable=pdisDisPlayData[8];
                                  pgh52c0->savePara(&gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecEnable);					
					   genterflag=0;                     
	
				}
	       	else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[9])
				{
					                         if((pdisDisPlayData[9]>23)&&(pdisDisPlayData[9]<128)) pdisDisPlayData[9]=23;
					                         if(pdisDisPlayData[10]>59&&(pdisDisPlayData[10]<128)) pdisDisPlayData[10]=59;
					                         if(pdisDisPlayData[9]>128)pdisDisPlayData[9]=0;
					                         if(pdisDisPlayData[10]>128)pdisDisPlayData[10]=0;
					
					                    if(genterflag==1)
															{
					                      	gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStarHour=pdisDisPlayData[9];  
					                        gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStarMin=pdisDisPlayData[10]; 
					                          pgh52c0->savePara(&gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStarHour);	
					                          pgh52c0->savePara(&gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStarMin);	
					                        
	                                genterflag=0;
															}
				}
			
				else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[11])
				{
					
					                         if((pdisDisPlayData[11]>23)&&(pdisDisPlayData[11]<128)) pdisDisPlayData[11]=23;
					                         if(pdisDisPlayData[12]>59&&(pdisDisPlayData[12]<128)) pdisDisPlayData[12]=59;
					                         if(pdisDisPlayData[11]>128)pdisDisPlayData[11]=0;
					                         if(pdisDisPlayData[12]>128)pdisDisPlayData[12]=0;
					
					                   if(genterflag==1)
														 {
					                      	gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStopHour=pdisDisPlayData[11]; 
                                  gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStopMin=pdisDisPlayData[12];			
                                   pgh52c0->savePara(&gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStopHour);	
					                         pgh52c0->savePara(&gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStopMin);						
					                        
	                                genterflag=0;
														 }
				}
					else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[13])
				{
					
					             CheckParaBoundary((u16 *)&pdisDisPlayData[13],gDcParam0[pdisDisPlayData[0]-1].st_LDVoltage+50,5400);
					              
					                    if( genterflag==1)
															{        
					                                precoverV[pdisDisPlayData[0]-1]=(*(u16 *)(&pdisDisPlayData[13]));
					                             pgh52c0->savePara(&precoverV[pdisDisPlayData[0]-1]);
					
					
									
					                        
	                                  genterflag=0;
															}
				}
				
				
				
				
           if((pCurrentScreen->m_EnterStatus!=3)||//在非设置参数时可赋值
					(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[0])&&(pCurrentScreen->m_EnterStatus==3)))//在设置参数,且参数为模块号时可赋值
				{
					              if(pdisDisPlayData[0]>4) pdisDisPlayData[0]=1;
					              if(pdisDisPlayData[0]==0) pdisDisPlayData[0]=4;
					            
											pdisDisPlayData[1]=gDcParam0[pdisDisPlayData[0]-1].st_downModle; 
										 (*(u16 *)(&pdisDisPlayData[2]))=gDcParam0[pdisDisPlayData[0]-1].st_LDVoltage;
										 (*(u16 *)(&pdisDisPlayData[4]))=gDcParam1[pdisDisPlayData[0]-1].st_LDDelay;
										 (*(u16 *)(&pdisDisPlayData[6]))=gDcParam1[pdisDisPlayData[0]-1].st_LDEnergy;
					           (*(u16 *)(&pdisDisPlayData[13]))=precoverV[pdisDisPlayData[0]-1];
											pdisDisPlayData[8]=gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecEnable;
											pdisDisPlayData[9]=gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStarHour;
											pdisDisPlayData[10]=gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStarMin;
												
											pdisDisPlayData[11]=gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStopHour;
											pdisDisPlayData[12]=gDcParam2[pdisDisPlayData[0]-1].st_TimingDownElecStopMin;
					
					


             genterflag=0;

				}
				

}

void SetSleepPara(Screen *pCurrentScreen)//休眠参数
{

	             
						   if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[0]) &&(genterflag==1))
							 {
							     genterflag=0;
								   gSleepOnoff=pdisDisPlayData[0];						 
								    pgh52c0->savePara(&gSleepOnoff);
								 
							 }
							 
							else  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[1])&&(genterflag==1)) 
							 {
							      genterflag=0;
								   sleepWait=pdisDisPlayData[1];
								  
								 
							 }
							 	else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gsleepMinCount)
							 {
								 
								       CheckParaBoundary8(&pdisDisPlayData[2],1,30);
								 
												 if(genterflag==1)
												 {
														 genterflag=0;
														 pgh52c0->savePara(&gsleepMinCount);
												 }
								  
								 
							 }
							 	else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gsleepLoadRate)
							 {
							         CheckParaBoundary8(&pdisDisPlayData[3],10,70);
								 
												 if(genterflag==1)
											  {
								            genterflag=0;
								            pgh52c0->savePara(&gsleepLoadRate);
												}
								  
								 
							 }
							 else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gsleepWakeupLoadRate)
							 {       CheckParaBoundary8(&pdisDisPlayData[4],15,90);
								 
												 if(genterflag==1)
											  {
							             genterflag=0;
								           pgh52c0->savePara(&gsleepWakeupLoadRate);
												}
								  
								 
							 }
							 	else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gsleepTurnPeriod)
							 {
								
								 
								       CheckParaBoundary8(&pdisDisPlayData[5],1,72);
								 
												 if(genterflag==1)
											  {
														 genterflag=0;
														
															 pMonitor->m_sleepTurnPeriodCount=gsleepTurnPeriod*TURN_TIME;
														
														 pgh52c0->savePara(&gsleepTurnPeriod);
											}
							 }
//							 else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gsleepBattTestTime)
//							 {
//								         CheckParaBoundary8(&pdisDisPlayData[6],1,180);
//								 
//												 if(genterflag==1)
//											  {
//							                genterflag=0;
//								               pgh52c0->savePara(&gsleepBattTestTime);
//												}
//								 
//							 }
							 else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gsleepBattTestPeriod) 
							 {
							              CheckParaBoundary((u16*)&pdisDisPlayData[7],60,3000);
								 
												   if(genterflag==1)
											     {
								              genterflag=0;
								              pgh52c0->savePara(&gsleepBattTestPeriod);
													 }
								 
							 }
							 
							 
							 if(pCurrentScreen->m_EnterStatus!=3)
								{
									  pdisDisPlayData[0]=gSleepOnoff;
										pdisDisPlayData[1]=sleepWait;
										pdisDisPlayData[2]=gsleepMinCount;
										pdisDisPlayData[3]=gsleepLoadRate;
										pdisDisPlayData[4]=gsleepWakeupLoadRate;
										pdisDisPlayData[5]=gsleepTurnPeriod;
										//pdisDisPlayData[6]=gsleepBattTestTime;
									 *((u16 *)(&pdisDisPlayData[7]))=gsleepBattTestPeriod;
								}
	
}


void SetPeakShiftPara(Screen *pCurrentScreen)//错峰设置
{
	   if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[0]) &&(genterflag==1))
							 {
							     genterflag=0;
								   gWorkShiftMode=pdisDisPlayData[0];
								  pgh52c0->savePara(&gWorkShiftMode);
							 }
		else	if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gsafedisV) 
							 {
								                CheckParaBoundary((u16 *)&pdisDisPlayData[1],4200,5200); 
								                 if(genterflag==1)
																 {
																		 genterflag=0;
																		
																		pgh52c0->savePara(&gsafedisV);
																 }
							 }
		else	if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gdisDeep)
							 {
																 CheckParaBoundary((u16 *)&pdisDisPlayData[3],0,10000); 
								               if(genterflag==1)
															 {
                 								 genterflag=0;
																
																pgh52c0->savePara(&gdisDeep);
															 }
							 }		
     else	if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gSetBattLimitPerCTrough) 
							 {
								                 CheckParaBoundary((u16 *)&pdisDisPlayData[5],0,500);
								                 if(genterflag==1)
																 {
																   genterflag=0;
																
																   pgh52c0->savePara(&gSetBattLimitPerCTrough);
																 }
							 }
    else	if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gSetBattLimitPerCPeak)
							 {
								                   CheckParaBoundary((u16 *)&pdisDisPlayData[7],-100,100);
								                    if(genterflag==1)
																  {
																	   genterflag=0;
																	
																	   pgh52c0->savePara(&gSetBattLimitPerCPeak);
																		
																	}
							 }	
    else	if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gSetBattLimitPerCSpike)
							 {
								                  CheckParaBoundary((u16 *)&pdisDisPlayData[9],-500,100);
								                 if(genterflag==1)
																  {
																		 genterflag=0;
																		
																		pgh52c0->savePara(&gSetBattLimitPerCSpike);
																	}
							 }		
    else	if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gSetBattLimitPerCNormal) 
							 {
								                    CheckParaBoundary((u16 *)&pdisDisPlayData[11],0,100);
								                    if(genterflag==1)
																  {
																				 genterflag=0;
																				
																				pgh52c0->savePara(&gSetBattLimitPerCNormal);
																	}
							 }	
                if(pCurrentScreen->m_EnterStatus!=3)
								{
									 pdisDisPlayData[0]=gWorkShiftMode;
									*((u16 *)(&pdisDisPlayData[1]))=gsafedisV;
									*((u16 *)(&pdisDisPlayData[3]))=gdisDeep;
									*((u16 *)(&pdisDisPlayData[5]))=gSetBattLimitPerCTrough;
									*((u16 *)(&pdisDisPlayData[7]))=gSetBattLimitPerCPeak;
									*((u16 *)(&pdisDisPlayData[9]))=gSetBattLimitPerCSpike;
									*((u16 *)(&pdisDisPlayData[11]))=gSetBattLimitPerCNormal;
								}									
							 	
}

void SetPeakPara(Screen *pCurrentScreen)//错峰时段设置
{ 
	
	
							     if(pdisDisPlayData[0]>5)   pdisDisPlayData[0]=1;//取1~5
									 if(pdisDisPlayData[1]>12)  pdisDisPlayData[1]=1;//取1~12
									 if(pdisDisPlayData[0]==0)  pdisDisPlayData[0]=5;//取1~5
									 if(pdisDisPlayData[1]==0)  pdisDisPlayData[1]=12;//取1~12
	
	                   
	
	                 
	
	
	                 setPeakKey0=pdisDisPlayData[0];
                   setPeakKey1=pdisDisPlayData[1];
							 
								 if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[2])
								{
									
									                      if (pdisDisPlayData[2]>12) pdisDisPlayData[2]=12;
																				if (pdisDisPlayData[2]==0) pdisDisPlayData[2]=1;
																		
																				if (pdisDisPlayData[3]>31) pdisDisPlayData[3]=31;
																				if (pdisDisPlayData[3]==0) pdisDisPlayData[3]=1;
//									                       SetSPeakData(pdisDisPlayData[0]-1,pdisDisPlayData[2],pdisDisPlayData[3]);
//									                        u16 tmp16=gsPeakTimeInteval[pdisDisPlayData[0]-1].st_yday;
//							                             YeardayToDate(tmp16,&pdisDisPlayData[2],0);
									                    
									                       if(genterflag==1)
																				 {
																					 
																					 genterflag=0;					                    
																					 SetSPeakData(pdisDisPlayData[0]-1,pdisDisPlayData[2],pdisDisPlayData[3]);							   
																					 pgh52c0->savePara(&gsPeakTimeInteval[pdisDisPlayData[0]-1].st_yday);
																				 }
								}
								
								 if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[6])&&(genterflag==1))
								{
									
									                     if ((pdisDisPlayData[6]>24)&&(pdisDisPlayData[6]<128)) pdisDisPlayData[6]=23;
																			 if (pdisDisPlayData[6]>128) pdisDisPlayData[6]=0;
																		
																			 if ((pdisDisPlayData[7]>59)&&(pdisDisPlayData[6]<128)) pdisDisPlayData[7]=59;
																			 if (pdisDisPlayData[7]>128) pdisDisPlayData[7]=0;
									
									                     SetIimeInteval(pdisDisPlayData[0]-1,pdisDisPlayData[1]-1,pdisDisPlayData[6],pdisDisPlayData[7]);
									
									                      if(genterflag==1)
																				 {
																					 genterflag=0;
																				 
																				   pgh52c0->savePara(&gsPeakTimeInteval[pdisDisPlayData[0]-1].st_time[pdisDisPlayData[1]-1]);
																				 }

								}
								
								 if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[10])&&(genterflag==1))
								{

								        genterflag=0;
									     SetSpeakFlag(pdisDisPlayData[0]-1,pdisDisPlayData[1]-1,(SpeakFlag)pdisDisPlayData[10]);
									     pgh52c0->savePara(&gSpeakFlag[(pdisDisPlayData[0]-1)*6+(pdisDisPlayData[1]-1)/2]);
									    
								}
								 else if((pCurrentScreen->m_EnterStatus!=3)||((pCurrentScreen->m_EnterStatus==3)&&(pCurrentScreen->m_coursItem==0)))
					       {
             
						 u8 tmp8=pdisDisPlayData[0];
						 
						 u16 tmp16=gsPeakTimeInteval[tmp8-1].st_yday;
							 YeardayToDate(tmp16,&pdisDisPlayData[2],0);
				
								if(tmp8==5)tmp8=0;
								tmp16=gsPeakTimeInteval[tmp8].st_yday;//取下一个日期
								 tmp16--;//取前一天
							 if( YeardayToDate(tmp16,&pdisDisPlayData[4],0)!=1)//处理日期为0的问题（若日期为0，则认为是前一年的最后一天）
							 {
								 pdisDisPlayData[4]=12;
								 pdisDisPlayData[5]=31;
							 }
				
								 tmp8=pdisDisPlayData[1];
							 tmp16=gsPeakTimeInteval[pdisDisPlayData[0]-1].st_time[tmp8-1];
								GetTimeInMin(tmp16, &pdisDisPlayData[6],0);
									 if(tmp8==12)tmp8=0; 
								tmp16=gsPeakTimeInteval[pdisDisPlayData[0]-1].st_time[tmp8];//取下一个时间点
										tmp16--;//取前一分钟 
							 if( GetTimeInMin(tmp16, &pdisDisPlayData[8],0)!=1) //处理分钟数为0时减1的问题
							 {
								 pdisDisPlayData[8]=23;
								 pdisDisPlayData[9]=59;
							 }
							 
								 pdisDisPlayData[10]=GetSpeakFlag(pdisDisPlayData[0]-1,pdisDisPlayData[1]-1);
						
						
			         }
								
								
								
}

void SetPeakShavePara(Screen *pCurrentScreen)//削峰设置
{
	   if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[0])&&(genterflag==1))
		{
			                        
			    gPeakShaveOnoff=pdisDisPlayData[0];
			      pgh52c0->savePara(&gPeakShaveOnoff);
			    genterflag=0;
		}
			else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gPeakShavePowerSpike)
		{
			             CheckParaBoundary((u16 *)&pdisDisPlayData[1],0,20000);               
			         if(genterflag==1)
							 {
									pgh52c0->savePara(&gPeakShavePowerSpike);
									genterflag=0;//
							 }
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gPeakShavePowerPeak)
		{
			               CheckParaBoundary((u16 *)&pdisDisPlayData[3],0,20000);              
			            if(genterflag==1)
									{
										pgh52c0->savePara(&gPeakShavePowerPeak);
										genterflag=0;//
									}
		}
			else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gPeakShavePowerNormal)
		{
			            CheckParaBoundary((u16 *)&pdisDisPlayData[5],0,20000);              
			           if(genterflag==1)
								 {
									pgh52c0->savePara(&gPeakShavePowerNormal);
									genterflag=0;//
								 }
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gPeakShavePowerTrough)
		{
			               CheckParaBoundary((u16 *)&pdisDisPlayData[7],0,20000);           
			             if(genterflag==1)
									 {
										pgh52c0->savePara(&gPeakShavePowerTrough);
										genterflag=0;//
									 }
		}
		else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[11])&&(genterflag==1))
		{
			                        
			    gAcPhase=pdisDisPlayData[11];
			      pgh52c0->savePara(&gAcPhase);
			    genterflag=0;//
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gAcRateP)
		{
			                        
			           CheckParaBoundary((u16 *)&pdisDisPlayData[9],0,2000); 
                  if(genterflag==1)		
                  {										
											pgh52c0->savePara(&gAcRateP);
											genterflag=0;//
									}
		}
		
		           if(pCurrentScreen->m_EnterStatus!=3)
								{
									pdisDisPlayData[0]=gPeakShaveOnoff;
								 	*((u16 *)(&pdisDisPlayData[1]))=gPeakShavePowerSpike;
									*((u16 *)(&pdisDisPlayData[3]))=gPeakShavePowerPeak;
									*((u16 *)(&pdisDisPlayData[5]))=gPeakShavePowerNormal;
									*((u16 *)(&pdisDisPlayData[7]))=gPeakShavePowerTrough;
								  *((u16 *)(&pdisDisPlayData[9]))=gAcRateP;
									pdisDisPlayData[11]=gAcPhase;
								}
		
}
void SetCalibrationBattV(Screen *pCurrentScreen)//校准电池电压
{
	
	if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[0])&&(genterflag==1)) 
	{
		 genterflag=0;
	}
	if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[1])&&(genterflag==1)) //当确认输入时将值写入
					{ genterflag=0;
						

						
														 gyh[3]=*((u16 *)(&pdisDisPlayData[1]));
														 gxh[3]=adData[3][10];	
													   gyl[3]=0;
														 gxl[3]=0;	
														 						
														 pgh52c0->SaveAdcData();
				 
											

					}			
}



void SetCalibrationBattI(Screen *pCurrentScreen)//用户电流校准
{
	  u8 ch=pdisDisPlayData[7];
    u8 _rang[]={0,1,2,4,6,8};
	 
   if(pdisDisPlayData[3]==0)
	 { 
			*((u16 *)(&pdisDisPlayData[4]))=*((s16 *)&gpSysData[USER_CURR1]);
		  *((u16 *)(&pdisDisPlayData[10]))=adData[0][10]*0.805;//显示当采样电压
		  *((u16 *)(&pdisDisPlayData[12]))=gxl[0]*0.805;
	 }
	 else if(pdisDisPlayData[3]==1)
	 {
		 
			*((u16 *)(&pdisDisPlayData[4]))=*((s16 *)&gpSysData[USER_CURR2]);
		  *((u16 *)(&pdisDisPlayData[10]))=adData[1][10]*0.805;//显示当采样电压
		  *((u16 *)(&pdisDisPlayData[12]))=gxl[1]*0.805;
   }
	 
	 
   if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[0])&&(genterflag==1)) //当确认输入时将值写入
   {
		    genterflag=0;
		 

					 if(pdisDisPlayData[3]==0)
					 { 
						 gxh[0]=_rang[pdisDisPlayData[0]];//量程
					 }
					 else if(pdisDisPlayData[3]==1)
					 {
						 gxh[1]=_rang[pdisDisPlayData[0]];//量程
					 } 
					 
					  pgh52c0->SaveAdcData();
	 }
	  
	 else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[8])&&( genterflag==1)) //当确认输入时将值写入
   {
					
						  genterflag=0;
					    pgh52c0->SaveAdcData();//设置零点保存
					
	 }
	 else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8 *)&pdisDisPlayData[2])&&(genterflag==1))
	 {
		       if(pdisDisPlayData[3]==0)
					 { 
							
							 gxl[0]=adData[0][10];//显示当采样电压
						  *((u16 *)(&pdisDisPlayData[8]))=gxl[0];//置零点
						 
					 }
					 else if(pdisDisPlayData[3]==1)
					 {
							 gxl[1]=adData[1][10];//显示当采样电压
						  *((u16 *)(&pdisDisPlayData[8]))=gxl[1];//置零点
					 }
					 
					 pdisDisPlayData[2]=0;
					 genterflag=0;
					  pgh52c0->SaveAdcData();
	 }
   else //自动刷新显示
	 {
	
		 
		    
		  if(pCurrentScreen->m_EnterStatus !=3 )//处于不可编辑状态
				{
					 if(pdisDisPlayData[3]==0)
					 { 
						 *((u16 *)(&pdisDisPlayData[8]))=gxl[0];//零点
							 u8 i=0;
							 for(i=0;i<6;i++)
							 {
									if(gxh[0]==_rang[i]) //查找,实际量程转换显示程量
									 break;
							 }
							 if(i==6) i=0;
							 pdisDisPlayData[0]=i;//显示量程
						 
						 
					 }
					 else if(pdisDisPlayData[3]==1)
					 {
						 *((u16 *)(&pdisDisPlayData[8]))=gxl[1];//零点
							 u8 i=0;
							 for(i=0;i<6;i++)  //查找,实际量程转换显示程量
							 {
									if(gxh[1]==_rang[i])
									 break;
							 }
							 if(i==6) i=0;
							 pdisDisPlayData[0]=i;//显示量程				 
						 
					 } 	
				 }	
				
        if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[8])&&(pCurrentScreen->m_EnterStatus ==3 ))//处于可编辑状态
				{
					 
						if(pdisDisPlayData[3]==0)
					 { 
						 gxl[0]=*((u16 *)(&pdisDisPlayData[8]));//刷新零点
					 }
					 else if(pdisDisPlayData[3]==1)
					 {
						 gxl[1]=*((u16 *)(&pdisDisPlayData[8]));//刷新零点
					 } 
				}				
		 
		
	 }		 
 
}






void  ShowALARM(Screen *pCurrentScreen)//告警显示
{
			//u8 *para8=(u8 *)tmpPara;
								
								
									
									 if(alarmCount[1]==101 )alarmCount[1]=100;
	                 if(alarmCount[1]>alarmCount[2]) alarmCount[1]=1;
	                  if(alarmCount[1]==0) alarmCount[1]=alarmCount[2];
	
								if(alarmCount[1]!=0)
								{
									 alarmdisplay[0]= ((WarnStruct*)&palarmtable[ alarmCount[1]-1])->wtype;
								   alarmdisplay[1]= ((WarnStruct*)&palarmtable[ alarmCount[1]-1])->nb;
								   alarmdisplay[2]= ((WarnStruct*)&palarmtable[ alarmCount[1]-1])->behavior;
									
									if(alarmdisplay[0]==MODULE)
									{
										  pdisDisPlayData[0]=1;
									}
									else
									{
											pdisDisPlayData[0]=0;
									}
									
									
									
								}
								else
								{
									alarmdisplay[0]=0;
								   alarmdisplay[1]=0;
								   alarmdisplay[2]=0;
								}
				
      if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==pdisDisPlayData)&&(genterflag==1)) //光标在“清除行"，可进行清除操作
				{
								 								
								if(genterflag==1)
		          { genterflag=0;
								    if(pdisDisPlayData[0]==1)
										{
											 pdisDisPlayData[0]=0;
											if(alarmdisplay[0]==MODULE)
											 removeModule(alarmdisplay[1]);
										}
								
							}
				}

								
								
}



void setDiPara(Screen *pCurrentScreen)//DI设置
{
	  if(LocalInPutNb[0]>12) LocalInPutNb[0]=1;
	      if(LocalInPutNb[0]<1) LocalInPutNb[0]=12;
	      if(pdisDisPlayData[2]>5) pdisDisPlayData[2]=1;
	
	      u16 diMask=1;
				if((gDiInPutFlag&(diMask<<(LocalInPutNb[0]-1)))==0)//之前未发生该告警,才充许修改
				{  LocalInPutNb[1]=0;}
				 else
				{	 LocalInPutNb[1]=1;} 
			
			
		
		 
		 
		 if(genterflag==1)//修改状态
		 {  
			       
				     gInPutAlarm[LocalInPutNb[0]-1].st_AlarmTrigger=pdisDisPlayData[1];
			      if(LocalInPutNb[1]==0)//之前未发生该告警,才充许修改
						{
							 
							
						
							
							if((bitAlarmTypeList[pdisDisPlayData[0]]==0xFF)||pdisDisPlayData[0]>11)//该告警类型数据已达最大值，不能该置
							{
								pdisDisPlayData[0]=0x0C;
								genterflag=0;
								return ;//返回不进行操作
							}
							
							
							bitAlarmTypeList[gInPutAlarm[LocalInPutNb[0]-1].st_AlarmType]&=(~((u8)1<< (gInPutAlarm[LocalInPutNb[0]-1].st_InputNb%8)));//将原对应告警位置清零
						
							
							
							
							
							 gInPutAlarm[LocalInPutNb[0]-1].st_AlarmType=pdisDisPlayData[0];
							
							u8 i;
							for( i=0;i<8;i++)
							{
								if(((1<<i)&bitAlarmTypeList[pdisDisPlayData[0]])==0)
								{
									break;
								}
							}
							
							
                gInPutAlarm[LocalInPutNb[0]-1].st_InputNb=i;
							  gInPutAlarm[LocalInPutNb[0]-1].st_behavior=pdisDisPlayData[3];
							  bitAlarmTypeList[gInPutAlarm[LocalInPutNb[0]-1].st_AlarmType]|=1<<(gInPutAlarm[LocalInPutNb[0]-1].st_InputNb%8);
							
						
							    pgh52c0->savePara(&gInPutAlarm[LocalInPutNb[0]-1]);
               pdisDisPlayData[2]=gInPutAlarm[LocalInPutNb[0]-1].st_InputNb;
							
						}
         genterflag=0;   
		 }
		 
		  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==LocalInPutNb)||(pCurrentScreen->m_EnterStatus!=3))
			 {
								pdisDisPlayData[0]=gInPutAlarm[LocalInPutNb[0]-1].st_AlarmType;
								pdisDisPlayData[1]=gInPutAlarm[LocalInPutNb[0]-1].st_AlarmTrigger;
								pdisDisPlayData[2]=gInPutAlarm[LocalInPutNb[0]-1].st_InputNb;
								pdisDisPlayData[3]=gInPutAlarm[LocalInPutNb[0]-1].st_behavior;				
			 }
}

void setDoPara(Screen *pCurrentScreen)//DO设置
{
	
	          if(pdisDisPlayData[0]==0)pdisDisPlayData[0]=9;
	           if(pdisDisPlayData[0]>9)pdisDisPlayData[0]=1;
	
	        
	             
	         if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[1]) //光标在“清除行"，可进行清除操作
					 {
						 
						 if(genterflag==1)
						 {
	           // gInPutAlarm[pdisDisPlayData[0]-1].st_behavior=pdisDisPlayData[1];
							//  pgh52c0->savePara(&gInPutAlarm[pdisDisPlayData[0]-1]); 
						  gDoType[pdisDisPlayData[0]-1]=pdisDisPlayData[1];
						  pgh52c0->savePara(&gDoType[pdisDisPlayData[0]-1]);
	            genterflag=0;
						 }
					 }
					  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[0])||(pCurrentScreen->m_EnterStatus!=3))
						{
							//pdisDisPlayData[1]=gInPutAlarm[pdisDisPlayData[0]-1].st_behavior;	
							pdisDisPlayData[1]=gDoType[pdisDisPlayData[0]-1];
						}
}





void SetTimePara(Screen *pCurrentScreen)//时间设置
{
	 
		       

									 if(genterflag==0)
										 {
											 if(pCurrentScreen->m_EnterStatus!=3)//处于非编辑状态时
											{						
												*((u16 *)(&pdisDisPlayData[0]))=gTimer.year;
												*((u16 *)(&pdisDisPlayData[2]))=gTimer.mon;
												*((u16 *)(&pdisDisPlayData[4]))=gTimer.day;
											
												*((u16 *)(&pdisDisPlayData[6]))=gTimer.hour;
												*((u16 *)(&pdisDisPlayData[8]))=gTimer.min;
												*((u16 *)(&pdisDisPlayData[10]))=gTimer.sec;
											}
											else
											{
										    if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[0])
												{
												     CheckParaBoundary((u16 *)&pdisDisPlayData[0],2021,3000);
												     CheckParaBoundary((u16 *)&pdisDisPlayData[2],1,12);
												     CheckParaBoundary((u16 *)&pdisDisPlayData[4],1,31);
												}
												else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[6])
												{
												     CheckParaBoundary((u16 *)&pdisDisPlayData[6],0,23);
												     CheckParaBoundary((u16 *)&pdisDisPlayData[8],0,59);
												     CheckParaBoundary((u16 *)&pdisDisPlayData[10],0,59);
												}
												
												     
												
											}
											
											
											
											
											
											
									  }
								else{
								
								   RTC_Set( *((u16 *)(&pdisDisPlayData[0])),
														*((u16 *)(&pdisDisPlayData[2])),
														*((u16 *)(&pdisDisPlayData[4])),
														*((u16 *)(&pdisDisPlayData[6])), 
														*((u16 *)(&pdisDisPlayData[8])), 
														*((u16 *)(&pdisDisPlayData[10]))
									         );
									 genterflag=0;
								  }
}

void SetAlarmPara(Screen *pCurrentScreen)//告警设置
{
	
	   if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gInOwrVLimit)
		{
			         CheckParaBoundary((u16 *)&pdisDisPlayData[0],14000,20000);                
			         if(genterflag==1)
							 {
								pgh52c0->savePara(&gInOwrVLimit);
								genterflag=0;//
							 }
		}
		else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gInOverVLimit)
		{
			          CheckParaBoundary((u16 *)&pdisDisPlayData[2],26000,31000);               
			          if(genterflag==1)
							 {
									pgh52c0->savePara(&gInOverVLimit);
									genterflag=0;//
							 }
		}
		else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gInOverILimit)
		{
			                        
			           CheckParaBoundary((u16 *)&pdisDisPlayData[4],0,30000);
			           if(genterflag==1)
								 {
										pgh52c0->savePara(&gInOverILimit);
										genterflag=0;//
								 }
		}
		else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gOutOwrVLimit)//电池低压
		{
			            CheckParaBoundary((u16 *)&pdisDisPlayData[6],4200,5300);            
			             if(genterflag==1)
								 {   
										pgh52c0->savePara(&gOutOwrVLimit);
										genterflag=0;//
								 }
		}
		else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&goutPutOwrV)//输出欠压
		{
			            CheckParaBoundary((u16 *)&pdisDisPlayData[18],4200,5300);            
			             if(genterflag==1)
								 {   
										pgh52c0->savePara(&goutPutOwrV);
										genterflag=0;//
								 }
		}
			else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gOutOverVLimit)//输出过压
		{
			              CheckParaBoundary((u16 *)&pdisDisPlayData[8],5600,6100);           
			              if(genterflag==1)
								   {  
												pgh52c0->savePara(&gOutOverVLimit);
												genterflag=0;//
									 }
		}
		else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gOverFLimit)
		{
			               CheckParaBoundary((u16 *)&pdisDisPlayData[10],5000,7000);          
											if(genterflag==1)
										 {      
											pgh52c0->savePara(&gOverFLimit);
											genterflag=0;//
										 }
		}
		else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gOwrFLimit)
		{
			                    CheckParaBoundary((u16 *)&pdisDisPlayData[12],4000,5000);     
			                   	if(genterflag==1)
										 { 
												pgh52c0->savePara(&gOwrFLimit);
												genterflag=0;//
										 }
		}
			else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&ghtemp)
		{
			                     CheckParaBoundary((u16 *)&pdisDisPlayData[14],3000,9000);     
												if(genterflag==1)
												{ 
													pgh52c0->savePara(&ghtemp);
													genterflag=0;//
												 }
		}
		else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gltemp)
		{
			                     CheckParaBoundary((u16 *)&pdisDisPlayData[16],-3000,2000);    
													if(genterflag==1)
														{ 
															pgh52c0->savePara(&gltemp);
															genterflag=0;//
														}
		}
				else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&LowSOC)//电池剩余容量低
		{
			                     CheckParaBoundary((u16 *)&pdisDisPlayData[20],0,10000);    
													if(genterflag==1)
														{ 
															pgh52c0->savePara(&LowSOC);
															genterflag=0;//
														}
		}
				else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&HighLoadCurr)//负载电流过高
		{   
													if(genterflag==1)
														{ 
															pgh52c0->savePara(&HighLoadCurr);
															genterflag=0;//
														}
		}
				else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&BDIAlarmValue)//电池放电不平衡度
		{  
													if(genterflag==1)
														{ 
															pgh52c0->savePara(&BDIAlarmValue);
															genterflag=0;//
														}
		}
				else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&Over_ChargeCurrent) //电池充电过流值
		{ 
													if(genterflag==1)
														{ 
															pgh52c0->savePara(&Over_ChargeCurrent);
															genterflag=0;//
														}
		}
		           if(pCurrentScreen->m_EnterStatus!=3)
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
								}
}	

void SetOter(Screen *pCurrentScreen)//工厂设置
{
	
	 if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[0])
		{
								CheckParaBoundary8(&pdisDisPlayData[0],1,28);                   
									if(genterflag==1)
									{
										 gGetEnergyDay=pdisDisPlayData[0];
										pgh52c0->savePara(&gGetEnergyDay);
										genterflag=0;//
									}
		}
	   else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[1])
		{
			           CheckParaBoundary8(&pdisDisPlayData[1],1,128);                
			           if(genterflag==1)
								 {
									 monitor_addr=pdisDisPlayData[1];
									pgh52c0->savePara(&monitor_addr);
									genterflag=0;//
								 }
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[2])
    {
			          CheckParaBoundary((u16*)&pdisDisPlayData[2],10 ,150);//超限时回写显存
			     if(genterflag==1)
					 {
						    gRateCurr=pdisDisPlayData[2];
           			pgh52c0->savePara(&gRateCurr);
			           genterflag=0;
					 }
		}
			else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[4])
    {
			        CheckParaBoundary((u16*)&pdisDisPlayData[4],50 ,3000);//超限时回写显存
			         if(genterflag==1)
							 {
									//gdiverter=pdisDisPlayData[4];
								  gdiverter=(*(u16*)&pdisDisPlayData[4]);
									pgh52c0->savePara(&gdiverter);
									 genterflag=0;
							 }
		}
			else  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[6])&&(genterflag==1))
		{
			                       
			                  gbeeEnable=pdisDisPlayData[6];
												pgh52c0->savePara(&gbeeEnable);
												genterflag=0;//
		}

				  else  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[7])&&(genterflag==1))
		{
			                        
										 gSinglePhase=pdisDisPlayData[7];
											pgh52c0->savePara(&gSinglePhase);
											genterflag=0;//
		}
		
		 else  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[8])&&(genterflag==1))
		{
			                        
			       gcheckBatt=pdisDisPlayData[8];
			      pgh52c0->savePara(&gcheckBatt);
			      battdeletectcount=0;
			      genterflag=0;//
		}
		else  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[9])&&(genterflag==1))
		{
			           
                              pgh52c0->writeI2C(SYS_INFO_START+40,gIP,4);
			                          gnetwork.OsRest();
			
			                        genterflag=0;
		}
		else  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[13])&&(genterflag==1))
		{
			           
                              pgh52c0->writeI2C(SYS_INFO_START+44,gGW,4);
			                          gnetwork.OsRest();
			
			                        genterflag=0;
		}
		
		else  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[17])&&(genterflag==1))
		{
			           
                              pgh52c0->writeI2C(SYS_INFO_START+48,gMask,4);
			                          gnetwork.OsRest();
			
			                        genterflag=0;
		}
		else  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[18])&&(genterflag==1))
		{
			         
								 gsetEn=pdisDisPlayData[18];
								 pgh52c0->savePara(&gsetEn);
				           genterflag=0;//
			           setMenu(&pSysParaSetMenu);
								
							    
														
			     
		}
		else  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[27])&&(genterflag==1))
		{
			         
								 gprotocol=pdisDisPlayData[27];
								 pgh52c0->savePara(&gprotocol);
				           genterflag=0;//
			         
								
		}
		else  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[21])&&(genterflag==1))
		{
			           
                              pgh52c0->writeI2C(SYS_INFO_START+52,gDNS,4);
			                          gnetwork.OsRest();
			
			                        genterflag=0;
		}
		else  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[25])&&(genterflag==1))
		{
			           
                              ipPort=(*(u16*)&pdisDisPlayData[25]);
									            pgh52c0->savePara(&ipPort);
			                        gnetwork.OsRest();
			
			                        genterflag=0;
		}
			else  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[28])
		{
			       gTestDo=1;  

        		u8 doChNum = 6;
			if(gSetExternDo == 0)  //未使用扩展Do
			{
					doChNum = 6;
			}
			else if(gSetExternDo == 1)//使用扩展Do
			{
				 doChNum = 9;
			}
				


			
			   for(u8 i=0;i<doChNum;i++)			
				{
				   //gInPutAlarm[i].st_behavior=0;
					
				  if(pdisDisPlayData[28]==1)
					{
						//动作继电器
						 pgh52c0->setdo(13-i);//output13对应于实际硬件的 端口1     output8 对应于实际硬件的 端口5 
						
					}
					else if(pdisDisPlayData[28]==0)
					{
						//关闭继电器
						 pgh52c0->clrdo(13-i);
					  
					}
					
					
				}
			
     			genterflag=0;//
		}
		else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[29])&&(genterflag==1))
		{
			           gSetExternDo=pdisDisPlayData[29];
								 pgh52c0->savePara(&gSetExternDo);
				         genterflag=0;//
		}
		
		else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[30])&&(genterflag==1))
		{
					CheckParaBoundary8(&pdisDisPlayData[30],0,100); 
					gSetCurrent=(*(u16*)&pdisDisPlayData[30]);
					pgh52c0->savePara(&gSetCurrent);
					genterflag=0;
		}
	  

		if(pCurrentScreen->m_EnterStatus!=3)
		{
			     pdisDisPlayData[0]=gGetEnergyDay;
				   pdisDisPlayData[1]=monitor_addr;
				   (*(u16*)&pdisDisPlayData[2])=gRateCurr;
				   (*(u16*)&pdisDisPlayData[4])=gdiverter;
				   pdisDisPlayData[6]=gbeeEnable;
				   pdisDisPlayData[7]=gSinglePhase;
				   pdisDisPlayData[8]=gcheckBatt;
			     (*(u16*)&pdisDisPlayData[25])=ipPort;
			    pdisDisPlayData[27]=gprotocol;
				(*(u16*)&pdisDisPlayData[30])=gSetCurrent;
			    gTestDo=0;
			 
			     for(u8 i=0;i<4;i++)
			  {
				    pdisDisPlayData[9+i]=gIP[i];
					  pdisDisPlayData[13+i]=gGW[i];
					  pdisDisPlayData[17+i]=gMask[i];
					  pdisDisPlayData[21+i]=gDNS[i];
					
				}
			   
			
		}
		
		
		
}

void SetBattParaSetMenu(Screen *pCurrentScreen)//电池参数设置
{
	    u16 *para16=(u16 *)pdisDisPlayData;

		 u8 *para8=(u8 *)&para16[5];

	   if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&para8[0])&&(genterflag==1))
		{
			       
			                        pMonitor->m_workMode=para8[0];
			                         genterflag=0;
		}
		
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8 *)&gSetfloatV)
		{
			                      u16 vmax = Rec_Vol / 10;              // 整流电压上限: mV → 0.01V
			                      if(vmax > (u16)(gSetequalV - 10))     // 同时保住 浮充 < 均充
			                          vmax = (u16)(gSetequalV - 10);
			                      if(vmax < 4000) vmax = 4000;          // 防呆，别让上限低于下限

			                      CheckParaBoundary(&para16[0], 4000, (s16)vmax);  //浮充电压限制
														
			
			                 if(genterflag==1)
											 {
												 
			                      pgh52c0->savePara(&gSetfloatV);
			                         genterflag=0;
											 }
		}
			else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8 *)&gSetequalV)
		{
			                       CheckParaBoundary(&para16[1],gSetfloatV+10 ,5900); //均充电压限制   
			                    if(genterflag==1)
													 {
																pgh52c0->savePara(&gSetequalV);
																	 genterflag=0;
													 }
		}
		else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&para8[1])&&(genterflag==1))
		{
			                   
			                        gtmpCompEn=para8[1];
			                      pgh52c0->savePara(&gtmpCompEn);
			                         genterflag=0;
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8 *)&gtmpFactor16)
    {
			         
			                                  CheckParaBoundary(&para16[2],0,500);//温度系数限制
			                                 if(genterflag==1)
													            {
																				pgh52c0->savePara(&gtmpFactor16);
																				 genterflag=0;
																			}
		}
	  else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gSetBattC)
		{
			                                  CheckParaBoundary(&para16[3],0 ,10000);//电池容量限制
			                                 if(genterflag==1)
													            {
																				pgh52c0->savePara(&gSetBattC);
																				pbattCap->ReSetCap();//重置SOC为百分一百,清空放电总时长
																				genterflag=0;//
																			}
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gSetBattLimitPerC)
		{
			                                CheckParaBoundary(&para16[4],0 ,100);//限流系数限制
			                               if(genterflag==1)
													          {
																			pgh52c0->savePara(&gSetBattLimitPerC);
																			genterflag=0;//
																		}
		}
		
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&battGroud)
		{
			                         
			                      CheckParaBoundary8(&para8[2],1 ,2);//限流系数限制
			                               if(genterflag==1)
																		 {
																				pgh52c0->savePara(&battGroud);
																				genterflag=0;//
																		 }
		}
		
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&gOcrdiffV)
		{
			             CheckParaBoundary(&para16[13],0 ,8000);//光伏电压差
			      if(genterflag==1)
						{
							  pgh52c0->savePara(&gOcrdiffV);
								genterflag=0;									
																		
						}
		}
		
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&Rec_Vol)//整流浮充电压
		{
			             CheckParaBoundaryU16(&para16[7],47000 ,56000);//
			      if(genterflag==1)
						{
														  // 让已有设定不超过新的整流电压
							  if(gSetfloatV > Rec_Vol/10)
							  {
							      gSetfloatV = Rec_Vol/10;
							      pgh52c0->savePara(&gSetfloatV);
							  }
//							  if(gSetequalV > Rec_Vol/10)
//							  {
//							      gSetequalV = Rec_Vol/10;
//							      pgh52c0->savePara(&gSetequalV);
//							  }
							  pgh52c0->savePara(&Rec_Vol);
								genterflag=0;									
																		
						}
		}
		
		 if(pCurrentScreen->m_EnterStatus!=3)
			{
				
				
				 para16[0]=gSetfloatV;
				 para16[1]=gSetequalV;
				 para16[2]=gtmpFactor16;
			   para16[3]=gSetBattC;
         para16[4]=gSetBattLimitPerC;
				 para16[7]=Rec_Vol;
				 para16[13]=gOcrdiffV;
				
				 para8[0]=pMonitor->m_workMode;
				 para8[1]=gtmpCompEn;
				 para8[2]=battGroud;
				
				
			}
		
		
		
		
		
		
}


void GetAlarmRecordMenu(Screen *pCurrentScreen)//获取告警记录
{
	
	uTIME tTimer;
	 u16 *para16=(u16 *)pdisDisPlayData;
					 u16 *recordTime=&para16[2];
					 u8 *alarmRecordType=(u8 *)&recordTime[6];
		s16 getaddr=0;			
					
				RecordInfo Record={ &recordAlarmCount,&galarmRecordMax,&para16[0]};	
					
					getaddr=RecordOrderNumToGetAddr(&Record,ALARM_RECORD_LEN);	

	         if(recordAlarmCount==0) //记录为空
						{
							   alarmRecordType[0]=0;
							   alarmRecordType[1]=0;
						     alarmRecordType[2]=0;
							   alarmRecordType[3]=0;
						    return;//记录为零时不作任何操作

						}
						
						
						
				
						
						 
						    if(preAlarmCount!=getaddr)
								{
							    pgh52c0->readI2C(ALARM_DATA_STAR+12*getaddr,(u8 *)&tTimer,6);//非第一次记录，读取存储记录数
							     recordTime[0]=tTimer.year;
							     recordTime[1]=tTimer.mon;
							     recordTime[2]=tTimer.day;
							     recordTime[3]=tTimer.hour;
							     recordTime[4]=tTimer.min;
							     recordTime[5]=tTimer.sec;
							    
							    u16 tmpalarmRecord=0;
							   pgh52c0->readI2C(ALARM_DATA_STAR+6+12*getaddr,(u8 *)&tmpalarmRecord,2);//非第一次记录，读取存储记录数

							    preAlarmCount=getaddr;
								 
								     alarmRecordType[0]=((WarnStruct *)&tmpalarmRecord)->wtype;
									   alarmRecordType[1]=((WarnStruct *)&tmpalarmRecord)->nb;
									   alarmRecordType[2]=((WarnStruct *)&tmpalarmRecord)->behavior;
								     alarmRecordType[3]=((WarnStruct *)&tmpalarmRecord)->wstatus;
								 
								     if(alarmRecordType[0]>=MAX_TYPE)  alarmRecordType[0]=0;
								     if(alarmRecordType[1]>=14)  alarmRecordType[1]=0;
								     if(alarmRecordType[2]>=MAX_BEH)  alarmRecordType[2]=0;
								     if(alarmRecordType[3]>1)  alarmRecordType[3]=0;
						 }
						
						
	
					
					
}

void GetEenergyRecordMenu(Screen *pCurrentScreen)//获取电量记录
{ 
		

	  u16 *para16=(u16 *)pdisDisPlayData;
		s16 getaddr=0;	
				
					
				  RecordInfo Record={ &EnergyDataWriteConunt,&genergyDateRecordMax,&para16[0]};	
					
					getaddr=RecordOrderNumToGetAddr(&Record,ENERGY_DATE_RECORD_LEN);
	
					if(EnergyDataWriteConunt==0)
					{
						for(u8 i=0;i<27;i++)
						{
							pdisDisPlayData[4+i]=0;
						}
						return;
					}
				
				
				
	
	
			   if(preDayCount!=getaddr)
				 {
					 uTIME tTimer;
					    pgh52c0->readI2C(ENERGY_DATA_STAR+50*getaddr,(u8 *)&tTimer,6);
					 
					   *((u16 *)&pdisDisPlayData[4])=tTimer.year;
					   pdisDisPlayData[6]=tTimer.mon;
					   pdisDisPlayData[7]=tTimer.day;
					   pdisDisPlayData[8]=tTimer.hour;
					   pdisDisPlayData[9]=tTimer.min;
					   pdisDisPlayData[10]=tTimer.sec;
					   
					   pgh52c0->readI2C(ENERGY_DATA_STAR+6+50*getaddr,(u8*)&pdisDisPlayData[11],4);
					   pgh52c0->readI2C(ENERGY_DATA_STAR+10+50*getaddr,(u8*)&pdisDisPlayData[15],4);
					   pgh52c0->readI2C(ENERGY_DATA_STAR+14+50*getaddr,(u8*)&pdisDisPlayData[23],4);
					 
					 //设算百分比
					 if(*((u32 *) &pdisDisPlayData[15])>4000000)
					  *((u32 *) &pdisDisPlayData[19])= *((u32 *) &pdisDisPlayData[15])/(((*((u32 *) &pdisDisPlayData[15]))+(*((u32 *) &pdisDisPlayData[23])))/1000);
				 else
						*((u32 *) &pdisDisPlayData[19])= (*((u32 *) &pdisDisPlayData[15])*1000)/((*((u32 *) &pdisDisPlayData[15]))+(*((u32 *) &pdisDisPlayData[23])));
					 
					 
					  if(*((u32 *) &pdisDisPlayData[23])>4000000)
					  *((u32 *) &pdisDisPlayData[27])= *((u32 *) &pdisDisPlayData[23])/(((*((u32 *) &pdisDisPlayData[15]))+(*((u32 *) &pdisDisPlayData[23])))/1000); 
					   else
					  *((u32 *) &pdisDisPlayData[27])= (*((u32 *) &pdisDisPlayData[23])*1000)/((*((u32 *) &pdisDisPlayData[15]))+(*((u32 *) &pdisDisPlayData[23])));
					 
					 preDayCount=getaddr;
					 
					 
				 }

	  
	
	
}

void GetBattTestRecordMenu(Screen *pCurrentScreen)//获取电池测试记录
{
	 

	  u16 *para16=(u16 *)pdisDisPlayData;
		s16 getaddr=0;			
					
	
	         
	
	
	
	
	
	
				RecordInfo Record={ &gbattTestCount,&gdisBattRecordMax,&para16[0]};	
	
	     	getaddr=RecordOrderNumToGetAddr(&Record,DIS_BATT_RECORD_LEN);
				
				  if(gbattTestCount==0)
						 {
							 for(u8 i=0;i<16;i++)
							 {
								 pdisDisPlayData[4+i]=0;
							 }
							  return;
						 }
				
				
	          if(preBattTestCount!=getaddr)
						{
						    uTIME tmpTime;
	              u16 flag=0;        
//	                 pgh52c0->readI2C(BATT_TEST_DATA_FLAG,(u8 *)&flag,2);
//	                 if(flag!=0xA5A5) return;
						
						       pgh52c0->readI2C(BATT_TEST_DATA_STAR+0 +getaddr*14,(u8 *)&tmpTime,6);
							
										*((u16 *)&pdisDisPlayData[4])=tmpTime.year;
															pdisDisPlayData[6]=tmpTime.mon;
															pdisDisPlayData[7]=tmpTime.day;
															pdisDisPlayData[8]=tmpTime.hour;
															pdisDisPlayData[9]=tmpTime.min;
															 pdisDisPlayData[10]=tmpTime.sec;
							
							    pgh52c0->readI2C(BATT_TEST_DATA_STAR +6+getaddr*14,(u8 *)&tmpTime,6);
							
										*((u16 *)&pdisDisPlayData[11])=tmpTime.year;
															pdisDisPlayData[13]=tmpTime.mon;
															pdisDisPlayData[14]=tmpTime.day;
															pdisDisPlayData[15]=tmpTime.hour;
															pdisDisPlayData[16]=tmpTime.min;
															pdisDisPlayData[17]=tmpTime.sec;
															
															
									pgh52c0->readI2C(BATT_TEST_DATA_STAR +12+getaddr*14,(u8 *)&	pdisDisPlayData[18],2);				


						   preBattTestCount=getaddr;
						}
						
	
	
	
	
	
	
	
	
}


 

void ComparaPassWord(Screen * pCurrentScreen)
{
	    if(passwordshow[0]>9&&passwordshow[0]<11) passwordshow[0]=0;
	    if(passwordshow[1]>9&&passwordshow[1]<11) passwordshow[1]=0;
	    if(passwordshow[2]>9&&passwordshow[2]<11) passwordshow[2]=0;
	    if(passwordshow[3]>9&&passwordshow[3]<11) passwordshow[3]=0;
	
	    if(genterflag==1)//修改状态
		 { 
			 u16 PassWord=0;
			     PassWord=password[0]*1000+password[1]*100+password[2]*10+password[3];
			     if(PassWord==passWord)
					 {
						 delayPassWord=180;
						 if(passWordToChange!=NULL)
						 {
							 if( setMenu(passWordToChange)!=0)
							 {
								 pCurrentScreen->m_layer[ pCurrentScreen->m_LayerCount].st_ppItem=passWordToChange;//保存本次更新屏的指针地址

								 pCurrentScreen->reSet(*passWordToChange,0);//切换到下一层指针
							 }
						 }
					 }
			 
			
			 
			 genterflag=0;
		 }
}




void FactorySettingPara(Screen *pCurrentScreen)//工厂设置（恢复默认参数，删除告警记录）
{
	
	
	 if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[0])&&(genterflag==1))
	 {
		 //恢复默认值
		 if(pdisDisPlayData[0]==1)
		 {
			 u16 _flag=0;
			 pgh52c0->writeI2C(SYS_PARA_FLAG, (u8 *)&_flag, 2);
		 }
		 pdisDisPlayData[0]=0;
		 genterflag=0;
	 }
	 else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[1])&&(genterflag==1))
	 {
		 //清告警记录
		 if(pdisDisPlayData[1]==1)
		 {   
			   u16 _flag=0;
			  pgh52c0->writeI2C(ALARM_DATA_FlAG,(u8 *)&_flag,2);//读取记录位置
				recordAlarmCount=0;
			  galarmRecordMax=0; 
			  pgh52c0->savePara(&galarmRecordMax);
		 }
		 pdisDisPlayData[1]=0;
		 genterflag=0;
	 }
	 else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[2])&&(genterflag==1))
	 {
		 if(usart3ConnetTimeOut>0)
		 {
				 if(pdisDisPlayData[2]==1)
				 {  
						for(u8 i=0;i<4;i++)
						 {
								gDCdistribution.pst_enerqy[i]=0;
						 }
						 
						 u16 tmpCRC=0;
						 u16 *ptmp= (u16*)(&gDCdistribution.pst_enerqy[0]);
							pgh52c0->writeI2C(USE_ENERGY_CRC,(u8 *)&tmpCRC,2);
							pgh52c0->writeI2C(USE_ENERGY_DATA,(u8 *)ptmp,16);		
				 }
				 pdisDisPlayData[2]=0;
	  }
		else if(usart3ConnetTimeOut==0)
		{
			  if(pdisDisPlayData[2]==1)
				 {  
						gpEnergy_100Wh[0]=0;
						gpEnergy_100Wh[1]=0;
						pgh52c0->SaverUserEenergy();
					 pdisDisPlayData[2]=0;
				 }
			
		}
		 genterflag=0;
	 }
	 else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[3])&&(genterflag==1))
	 {
		 
		 if(pdisDisPlayData[3]==1)
		 {
			  
			   u16 _flag=0;
			  pgh52c0->writeI2C(ENERGY_DATA_FLAG,(u8 *)&_flag,2);//读取记录位置
				EnergyDataWriteConunt=0;
			  genergyDateRecordMax=0; 
			  pgh52c0->savePara(&genergyDateRecordMax);
		 }
		 pdisDisPlayData[3]=0;
		 genterflag=0;
	 }
	 else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[4])&&(genterflag==1))
	 {
		 
		 if(pdisDisPlayData[4]==1)
		 {
			 
		 }
		 pdisDisPlayData[4]=0;
		 genterflag=0;
	 }
	 else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[5])&&(genterflag==1))
	 {
		 
		 if(pdisDisPlayData[5]==1)
		 {
			  u16 _flag=0;
			  pgh52c0->writeI2C(BATT_TEST_DATA_FLAG,(u8 *)&_flag,2);//读取记录位置
			 
				gbattTestCount=0;
			  gdisBattRecordMax=0; 
			  pgh52c0->savePara(&gdisBattRecordMax);
		 }
		 pdisDisPlayData[5]=0;
		 genterflag=0;
	 }
	

   else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[7])&&(genterflag==1))
	 {
		   if(pdisDisPlayData[7]==1)
			 {
				   gTotalOcrEnergy=0;
           gDayOcrEnergy=0;
           gMonOcrEnergy=0;
           gYearOcrEnergy=0;
				 
				 		 bkp_data_write(BKP_DATA_16, *(u16 *)&gTotalOcrEnergy);
						 bkp_data_write(BKP_DATA_17,*((u16 *)&gTotalOcrEnergy+1));
				 
				    
				 
				 
				    u8  tmpdata[5]={0,0,0,0,0};
							for(u8 i=0;i<31;i++)
						pgh52c0->writeI2C2(OCR_ENERGY+24*5+i*5,tmpdata,5);//写入日时记录   31日  保存当前月与日电量
								
							
						for(u8 i=0;i<12;i++)	       
					 pgh52c0->writeI2C2(OCR_ENERGY+24*5+31*5+i*5,tmpdata,5);//写入月记录   12月    保存当前年与月电量
							
							
							for(u8 i=0;i<3;i++)       
					pgh52c0->writeI2C2(OCR_ENERGY+24*5+31*5+12*5+(gTimer.year%3)*5,(u8 *)&tmpdata,5);//写入年记录  3年  保存当前年与年电量
				 
			 }
		   
       pdisDisPlayData[7]=0;
		   genterflag=0;
	 }

}

void SetBranchDownParaMenu(Screen *pCurrentScreen)
{
	for(u8 i=0;i<24;i++)
	{
			if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[i])
			{
				   pdisDisPlayData[25]=pdisDisPlayData[i];    
			}
  }
}




void SetBranchBroadMenu(Screen *pCurrentScreen)
{
	
	      	if(pdisDisPlayData[0]<1) pdisDisPlayData[0]=8;
	        if(pdisDisPlayData[0]>8) pdisDisPlayData[0]=1;
	          
          if(pdisDisPlayData[1]>3&&pdisDisPlayData[1]<10) pdisDisPlayData[1]=0;
	        if(pdisDisPlayData[1]>10)pdisDisPlayData[1]=3;
	
	
	            if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&pdisDisPlayData[1])
							{
								        if(genterflag==1)//修改状态
		                    {
													  branch[pdisDisPlayData[0]-1]=pdisDisPlayData[1];
													
													  pgh52c0->savePara(& branch[pdisDisPlayData[0]-1]);
													
													 genterflag=0;
												}
								
							}
							
							if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==(u8*)&pdisDisPlayData[0])||(pCurrentScreen->m_EnterStatus!=3))
			 {
										  pdisDisPlayData[1]=branch[pdisDisPlayData[0]-1];
			 }
	
	
}





void SetBranchParaMenu(Screen *pCurrentScreen)
{
	    if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[31])
			{
				      if(genterflag==1)
								{
									  if(pdisDisPlayData[31]==1)
										{
											  gDcmStatus[ pdisDisPlayData[1]-1]=4;
											  pdisDisPlayData[31]=0;
										}
									  genterflag=0;
								}
			}
	
}
void SetUSRPara(Screen *pCurrentScreen)
{
	
 
	u32 totalEng=0;
	if(usart3ConnetTimeOut>0)
	{
	     if (pdisDisPlayData[2]==0) pdisDisPlayData[2]=4;
	     if (pdisDisPlayData[2]>4) pdisDisPlayData[2]=1;
	
	       for(u8 i=0;i<4;i++)
	       totalEng+=gDCdistribution.pst_enerqy[i];
	
	   if(gDCdistribution.pst_enerqy[pdisDisPlayData[2]-1]<4294967)
	   *((u16 *)&pdisDisPlayData[0])=gDCdistribution.pst_enerqy[pdisDisPlayData[2]-1]*1000/totalEng;
		 else
		 *((u16 *)&pdisDisPlayData[0])=gDCdistribution.pst_enerqy[pdisDisPlayData[2]-1]/(totalEng/1000);
		 
		 
		 	*((u16 *)&pdisDisPlayData[4])=gDCdistribution.pst_I[pdisDisPlayData[2]-1];
			*((u32 *)&pdisDisPlayData[6])=gDCdistribution.pst_enerqy[pdisDisPlayData[2]-1];
	 }
	else if(usart3ConnetTimeOut==0)
	{
		  if (pdisDisPlayData[2]==0) pdisDisPlayData[2]=2;
	    if (pdisDisPlayData[2]>2) pdisDisPlayData[2]=1;
	
		 
		 
	       for(u8 i=0;i<2;i++)
	       totalEng+=gDCdistribution.pst_enerqy[4+i];
	
	    if(gDCdistribution.pst_enerqy[4+pdisDisPlayData[2]-1]<4294967)
	   *((u16 *)&pdisDisPlayData[0])=gDCdistribution.pst_enerqy[4+pdisDisPlayData[2]-1]*1000/totalEng;
		 else
		 *((u16 *)&pdisDisPlayData[0])=gDCdistribution.pst_enerqy[4+pdisDisPlayData[2]-1]/(totalEng/1000);
		 
		 
		 	*((u16 *)&pdisDisPlayData[4])=gDCdistribution.pst_I[4+pdisDisPlayData[2]-1];
			*((u32 *)&pdisDisPlayData[6])=gDCdistribution.pst_enerqy[4+pdisDisPlayData[2]-1];
		 
	}
	
}

void SetBttCalibration(Screen *pCurrentScreen)//校准电池电流
{
	  
		 if(pdisDisPlayData[3]==0) 
		{
			*((u16 *)(&pdisDisPlayData[5]))=*((u16*)(&gpSysData[BATT_CURR1]));
			

			
			   *((u16 *)(&pdisDisPlayData[7]))=adData[2][10]*0.805;//
			   *((u16 *)(&pdisDisPlayData[9]))=gxl[2]*0.805;//
			
		}
		else if(pdisDisPlayData[3]==1) 
		{
			*((u16 *)(&pdisDisPlayData[5]))=*((u16*)(&gpSysData[BATT_CURR2]));
			

			  		   *((u16 *)(&pdisDisPlayData[7]))=adData[4][10]*0.805;//
			         *((u16 *)(&pdisDisPlayData[9]))=gxl[4]*0.805;//
		}
		
		
		
	
	  if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[0])//设置零点
		{
			        if(genterflag==1)
									{
										
										
										if(pdisDisPlayData[0]==1)
										{
										  if(pdisDisPlayData[3]==0) 
											{
										    gxl[2]=adData[2][10];
											 
											}
											else if (pdisDisPlayData[3]==1) 
											{
										    gxl[4]=adData[4][10];
											
											}
											pdisDisPlayData[0]=0;
										}
											pgh52c0->SaveAdcData();
										 	genterflag=0;
									}
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[1])//增益设置
		{
			            if(genterflag==1)
									{
										
										 
										
									u8 ch=2;
										
										if(pdisDisPlayData[3]==1)
										{
											ch=4;
										}
										
										
										 gyl[ch]=pdisDisPlayData[1];//增益设置
										 pgh52c0->SaveAdcData();//writeI2C(AD_PARA+8+ch*12,(u8 *)&gyl[ch],2);
										
										genterflag=0;//
										
									}
			
			
			
			
			
		}
	  else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_pParalist==&pdisDisPlayData[4])//量程设置
		{
							                 
									if(genterflag==1)
									{
									
											
												u8 ch=2;
										
												if(pdisDisPlayData[3]==1)
												{
													ch=4;
												}
										    
												 gyh[ch]=pdisDisPlayData[4];//量程的100倍计算到增益中
			                   pgh52c0->SaveAdcData();//writeI2C(AD_PARA+2+ch*12,(u8 *)&gyh[ch],2);
										
										
										genterflag=0;//
									}
		}
		else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[11])//实测电流
		{
							                 
									if(genterflag==1)
									{
										 
																	
										
										if(pdisDisPlayData[3]==0)
										{
											 gxl[2]=pgh52c0->setIvalue(*(s16 *)&pdisDisPlayData[11],2);
											// pgh52c0->writeI2C(AD_PARA+10+2*12,(u8 *)&gxl[2], 4);
										}
										else if(pdisDisPlayData[3]==1)
										{
											gxl[4]=pgh52c0->setIvalue(*(s16 *)&pdisDisPlayData[11],4);
										  //pgh52c0->writeI2C(AD_PARA+10+4*12,(u8 *)&gxl[4], 4);
										}
										 pgh52c0->SaveAdcData();
										genterflag=0;//
									}
		}
		else
		{
			  u8 ch=2;
										
				if(pdisDisPlayData[3]==1)
				{
					ch=4;
				}
			  pdisDisPlayData[4]=gyh[ch];
			
			  pdisDisPlayData[1]=gyl[ch];
		}
	
	
	
	
}





void SetCalibrationBroadMenu(Screen *pCurrentScreen)
{
	
	       if(pdisDisPlayData[0]<1) pdisDisPlayData[0] = 4;
				 if(pdisDisPlayData[0]>4) pdisDisPlayData[0] = 1;
	  
       *(u16 *)&pdisDisPlayData[2] = gDCdistribution.pst_I[pdisDisPlayData[0]-1];

  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[0])&&(genterflag==1)) 
			{
				 genterflag=0;
			}
			else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[4])&&(genterflag==1)) 
			{
				 genterflag=0;
				
				     
				
				      setbranch[4] = pdisDisPlayData[0]-1;
				      setbranch[5] = 1;
				      setbranch[6] =  ((*(u16 *)&pdisDisPlayData[4]/1000)<<4)|((*(u16 *)&pdisDisPlayData[4]%1000)/100);
				      setbranch[7] = (((*(u16 *)&pdisDisPlayData[4]%100)/10)<<4)|(*(u16 *)&pdisDisPlayData[4]%10);
				
				       setbranch[8] = 0;
				
				      for(u8 i=1;i<8;i++)
							{
								  setbranch[8] +=  setbranch[i];
							}
				      
							setbranch[8] = (( setbranch[8]%100/10 )<<4)|( setbranch[8]%10);
							
							setbranchflag = 1;
				
				
			}
			else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[6])&&(genterflag==1)) 
			{
				 genterflag=0;
				
				 
				   
				      setbranch[4] = pdisDisPlayData[0]-1;
				      setbranch[5] = 0;
				      setbranch[6] =  ((*(u16 *)&pdisDisPlayData[6]/1000)<<4)|((*(u16 *)&pdisDisPlayData[6]%1000)/100);
				      setbranch[7] = (((*(u16 *)&pdisDisPlayData[6]%100)/10)<<4)|(*(u16 *)&pdisDisPlayData[6]%10);
				
				       setbranch[8] = 0;
				
				      for(u8 i=1;i<8;i++)
							{
								  setbranch[8] +=  setbranch[i];
							}
				      
							setbranch[8] = (( setbranch[8]%100/10 )<<4)|( setbranch[8]%10);
							
							setbranchflag = 1;
				

			}
			

}

void Update_BattData(Screen *pCurrentScreen)
{
	if(battID[0]>battID[1]||battID[0]==0)
	{
		battID[0]=1;
	}
	
	if(batt[battID[0]-1].MOS_Charg==0x55&&batt[battID[0]-1].B_Status!=2)
	{
			(*(u16 *)&pdisDisPlayData[18])=0;	//MOS充状态
	}
	else if(batt[battID[0]-1].MOS_Charg==1||batt[battID[0]-1].B_Status==2)
	{
		(*(u16 *)&pdisDisPlayData[18])=1;	//MOS充状态
	}
	
	if(batt[battID[0]-1].MOS_DisCharg==0x55)
	{
			(*(u16 *)&pdisDisPlayData[20])=0;	//MOS充状态
	}
	else if(batt[battID[0]-1].MOS_DisCharg==1)
	{
		(*(u16 *)&pdisDisPlayData[20])=1;	//MOS充状态
	}
	

    pdisDisPlayData[26]=batt[battID[0]-1].B_Status;
    if(batt[battID[0]-1].B_Status>14) pdisDisPlayData[26]=15;
		

	
	//锂电信息更新
	(*(u16 *)&pdisDisPlayData[0])=batt[battID[0]-1].Vbus;		//总线电压
	(*(u16 *)&pdisDisPlayData[2])=batt[battID[0]-1].Vbat;		//电池电压
	(*(u16 *)&pdisDisPlayData[4])=batt[battID[0]-1].Ibus;		//充放电流
	(*(u16 *)&pdisDisPlayData[6])=batt[battID[0]-1].B_Status;	//充放状态
	(*(u16 *)&pdisDisPlayData[8])=batt[battID[0]-1].CellTempMax;		//电池温度 
	(*(u16 *)&pdisDisPlayData[10])=batt[battID[0]-1].Cell_Num;	//电池芯数
	(*(u16 *)&pdisDisPlayData[12])=batt[battID[0]-1].B_SOC* 100;		//SOC
	(*(u16 *)&pdisDisPlayData[14])=batt[battID[0]-1].B_SOH* 100;		//SOH
//	(*(u16 *)&pdisDisPlayData[16])=batt[battID[0]-1].B_capacity;	//额定容量
//	(*(u16 *)&pdisDisPlayData[22])=batt[battID[0]-1].Set_BattA;//放电电流
//	(*(u16 *)&pdisDisPlayData[24])=batt[battID[0]-1].Last_Time;//剩余时间
	(*(u16 *)&pdisDisPlayData[16])=batt[battID[0]-1].CellVMin;//最小单体电压
	(*(u16 *)&pdisDisPlayData[18])=batt[battID[0]-1].CellVMax;//最大单体电压
	(*(u16 *)&pdisDisPlayData[20])=batt[battID[0]-1].Ibat;		//充放电流
	
	(*(u16 *)&pdisDisPlayData[22])=batt[battID[0]-1].Nexttime;		//充放电流
	//(*(u16 *)&pdisDisPlayData[34])=	batt[battID[0]-1].batteryCycleCount;//电池循环次数

	
}


void InvData(Screen *pCurrentScreen)
{
				*((u16 *)&pdisDisPlayData[0])=inv.Vac_in;
				*((u16 *)&pdisDisPlayData[2])=inv.Freq_in;
				*((u16 *)&pdisDisPlayData[4])=inv.Vac_out;
				*((u16 *)&pdisDisPlayData[6])=inv.Iac_out;
				*((u16 *)&pdisDisPlayData[8])=inv.P_out;
				*((u16 *)&pdisDisPlayData[10])=inv.Temp;
				*((u16 *)&pdisDisPlayData[12])=inv.Vdc_in;
}

void SetBattData(Screen *pCurrentScreen)
{
	if(battID[0]>battID[1]||battID[0]==0)
	{
		battID[0]=1;
	}
	
	 if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[0])
	 {
		 if(genterflag==1)
		 {
				genterflag=0;
				u16 vol = *((u16 *)&pdisDisPlayData[0]);
			for(u8 i=1; i<=LI_BATTERY_NUM; i++)
			{
				if(batt[i-1].Nexttime == 0) continue;         // 先判掉线
				if(BmsWriteMultiRegAck(i, 0x0045, 1, &vol) == BMS_WR_OK)
					batt[i-1].Batt_UV_protuct = vol;          // 写成功才更新缓存
			}

		 }
		 
	 }
	 else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[2])
	 {
		 if(genterflag==1)
		 {
				genterflag=0;
				u16 vol = *((u16 *)&pdisDisPlayData[2]);
			for(u8 i=1; i<=LI_BATTERY_NUM; i++)
			{
				if(batt[i-1].Nexttime == 0) continue;
				if(BmsWriteMultiRegAck(i, 0x0046, 1, &vol) == BMS_WR_OK)   // ← 0x0046
					batt[i-1].Batt_UV_recover = vol;
			}
		 }
		 
	 }
	 else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[4])
	 {
		 if(genterflag==1)
		 {
				genterflag=0;
				u16 vol = *((u16 *)&pdisDisPlayData[4]);   // 屏上 ×100 量纲
				u16 val = vol / 100;                        // BMS 侧 UINT8 0~100
			for(u8 i=1; i<=LI_BATTERY_NUM; i++)
			{
				if(batt[i-1].Nexttime == 0) continue;
				if(BmsWriteMultiRegAck(i, 0x0070, 1, &val) == BMS_WR_OK)
					batt[i-1].B_SOC_Set = vol;
			}
		 }
		 
	 }
	 else if((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[6])
	 {
		 if(genterflag==1)
		 {
				genterflag=0;
				CheckParaBoundary8(&pdisDisPlayData[6],95,100); 
				pvSocBattSet=*((u16 *)&pdisDisPlayData[6]);
				pgh52c0->savePara(&pvSocBattSet);
		 }
		 
	 }

	 	if(pCurrentScreen->m_EnterStatus != 3)
	{
		*((u16 *)&pdisDisPlayData[0]) = batt[battID[0]-1].Batt_UV_protuct;
		*((u16 *)&pdisDisPlayData[2]) = batt[battID[0]-1].Batt_UV_recover;
		*((u16 *)&pdisDisPlayData[4]) = batt[battID[0]-1].B_SOC_Set;
		*((u16 *)&pdisDisPlayData[6]) = pvSocBattSet;
	}
}

//void SetVoltest(Screen *pCurrentScreen)
//{
//	  if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[0])&&(genterflag==1)) 
//			{
//				 genterflag=0;
//				 gVac[1]=(*(u16 *)&pdisDisPlayData[0]);
//				 acOnlineTimer[1]=0xFF;
//			}
//		else if(((pCurrentScreen->m_pItem[pCurrentScreen->m_head+pCurrentScreen->m_coursItem]).st_plink==&pdisDisPlayData[2])&&(genterflag==1)) 	
//		{
//				 genterflag=0;
//				 gVac[0]=(*(u16 *)&pdisDisPlayData[2]);
//				 acOnlineTimer[0]=0xFF;
//		}
//}




