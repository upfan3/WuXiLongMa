#include "canruleln.h"
#include "globalval.h"  

#define USE_OPT 0//定议是否使用光伏

// 夜间屏蔽时段（小时，24小时制）
#define PV_LOWV_SHIELD_START   18   // 18:00 开始屏蔽
#define PV_LOWV_SHIELD_END      8   // 次日 08:00 解除


u32 romveModuleMasklist;

u8 testaddr=0;

u32 MAlarm_Fan=0; //模块风扇告警
u32 MAlarm_V_H=0; //模块过压告警
u32 MAlarm_TempH=0;//模块过温告警
u16 gVac[7]={0,0,0,0,0,0,0};

u8 acOnlineTimer[3]={0xFF,0xFF,0xFF};
u32 ACsnbuf[30];	//整流模块序列号
u32 DCsnbuf[30];	//光伏模块序列号
extern u16 gsafedisV;
extern u8 gmoduleInputLowV;
CanRuleLn gCanRuleLn;
CanRuleLn* pcanruleln=&gCanRuleLn;

extern u32 reInitCount;
extern u8 canReSetTimes;
extern u8 canReSetMaxCount;

extern u8 gSetCurrent;

extern u32 gTotalOcrEnergy;
extern u32 gDayOcrEnergy;
extern u32 gMonOcrEnergy;
extern u32 gYearOcrEnergy;
extern u16 gOcrdiffV;  //光伏电压差

// 当前小时是否落在屏蔽区间内（支持跨零点）
static u8 PvLowVShieldNow(void)
{
    u8 h = (u8)gTimer.hour;

    if(PV_LOWV_SHIELD_START == PV_LOWV_SHIELD_END) return 0;          // 空区间
    if(PV_LOWV_SHIELD_START <  PV_LOWV_SHIELD_END)                     // 不跨零点，如 8~18
        return (u8)(h >= PV_LOWV_SHIELD_START && h < PV_LOWV_SHIELD_END);

    return (u8)(h >= PV_LOWV_SHIELD_START || h < PV_LOWV_SHIELD_END);  // 跨零点，如 18~8
}

CanRuleLn::CanRuleLn()
{
	 m_psn=NULL;
	  m_MoudleCount=0;
	  m_MoudleAccCount=0;
	  m_ModuleAddrlist=0;
	  m_ModuleAddrlistOK=0;
	  m_WaitTimer=WAIT_TIME;
	m_isCmd=0;
	m_setAddr=0;
	m_setCmd=-1;
  m_WaitResponse=0;
//	m_setPowerLimitFlag=0;
	  m_cmdlist[0]= CMD_GET_OUT_V;
	  m_cmdlist[1]= CMD_GET_OUT_I;
	  m_cmdlist[2]= CMD_GET_MODULE_STATUS;
	  m_cmdlist[3]= CMD_GET_AC_V;
	  m_cmdlist[4]= CMD_GET_AC_C;
	  m_cmdlist[5]= CMD_GET_AC_F;
	  m_cmdlist[6]= CMD_SET_OUT_VOLTAGE;
	  m_cmdlist[7]= CMD_SET_CURRENT_LIMIT;
	  m_cmdlist[8]= CMD_GET_PS;
	  m_cmdlist[9]= CMD_GET_AC_F;
		m_cmdlist[10]= CMD_GET_TMP;
    m_cmdlist[11]= CMD_GET_SN;
		m_cmdlist[12]=CMD_GET_INFO;
		
		m_cmdlist[13]=CMD_GET_POWER;
		m_cmdlist[14]=CMD_GET_ENERGY;
		
    m_cmdlist[15]= CMD_SET_ONOFF;
    m_cmdlist[16]= CMD_SET_LED_FLASH;
		
	  m_setData=0;
	  m_floatorequal=FLOAT_MOD;
	
	 m_vfloat=53500;//浮充电压
	 m_vequal=54500;//均充电压
     m_vtest=47500;//测试电压
	 m_Ilimit=75000;//整流模块限流电流
	 m_OCIlimit=55000;//光伏模块限流电流
   m_prol=2;
	 m_cmd=0;
	 
	 	m_ptotalBuf=(LeiNengSN *)pvPortMalloc (sizeof(LeiNengSN)*MODULE_NUM);
	 for(u8 i=0;i<MODULE_NUM;i++)
	 {
		 m_ptotalBuf[i].st_snH=0;
		 m_ptotalBuf[i].st_snL=0;
	 }
}


void CanRuleLn::reInit(void)
{
   	m_psn=NULL;
	  m_MoudleCount=0;
	  m_MoudleAccCount=0;
	  m_ModuleAddrlist=0;
	  m_ModuleAddrlistOK=0;
	  m_WaitTimer=WAIT_TIME;
   	m_isCmd=0;
	  m_setAddr=0;
	  m_setCmd=-1;
    m_WaitResponse=0;
	  m_prol=2;
    m_cmd=0;
	
   for(u8 i=0;i<MODULE_NUM;i++)
	 {
		 m_ptotalBuf[i].st_snH=0;
		 m_ptotalBuf[i].st_snL=0;
	 }
}


CanRuleLn::~CanRuleLn()
{ LeiNengSN *ptem=NULL;
	
	   while(m_psn!=NULL)
		 {
			 ptem=m_psn;
			 m_psn=ptem->st_pNext;
			 vPortFree(ptem);
		 }
	
}







LeiNengSN *  CanRuleLn::DeletSNList( LeiNengSN *psn)
{
		
	
	 if(psn->st_pPre!=NULL)//对当前模块序列号信息节点进行移除
		 { 
			 psn->st_pPre->st_pNext=psn->st_pNext;//将当前节点的前向节点的后向节点指针改为，当前节点的后向节点。
			
			if(psn->st_pNext!=NULL)//当前节点后向节点不为空
			 psn->st_pNext->st_pPre=psn->st_pPre; //将当前节点的后向节点的前向节点指针改为，当前节点的前向节点。
			 
		
			 LeiNengSN *pdel=psn;//暂存当前节点指节以用删除，释放内存
				psn=psn->st_pNext;//将当前节点指针，指向其后向节点
				//vPortFree(pdel);//释放当前模块序列号信息节点内存
			   pdel->st_snH=0;//（节点，设为未使用）序列号字段为空表示该节点未使用
			   pdel->st_snL=0;//（节点，设为未使用）序列号字段为空表示该节点未使用
				pdel=NULL;
		 }
		 else//若前向指针为空，则表示当前为第一个,因此需修改m_psn
		 {
			
			 m_psn=psn->st_pNext;//将当前节点的后向节点，传给首节点 
			 if(psn->st_pNext!=NULL)//当前节点后向节点不为空
			 psn->st_pNext->st_pPre=NULL;//将当前节点的后向节点的前向节点清空，作为首节点
			 
			// vPortFree(psn);
			  psn->st_snH=0;//（节点，设为未使用）序列号字段为空表示该节点未使用
			  psn->st_snL=0;//（节点，设为未使用）序列号字段为空表示该节点未使用
			
			 psn=m_psn;//将当前节点指针，指向首节点
		 }
		 return psn;

}


//u8 addrtmp=0;

LeiNengSN *CanRuleLn::ApplySNList(void)
{
	   for(u8 i=0;i<MODULE_NUM;i++)
	   {
			  if((m_ptotalBuf[i].st_snH==0)&&(m_ptotalBuf[i].st_snL==0))
				{
					 return &m_ptotalBuf[i];
				}
		 }
		 return 0;
		 
}

extern u32 limitIaddr;
u8 counterSn=0;
u8 CanRuleLn::DuleWithData(PCanBuf pCanbuf,DATABASE *pdatabase)
{
	LeiNengSN *pSn=m_psn;
   Lnid * pid=(Lnid *)&pCanbuf->id;
	 Lndata *plndat=(Lndata *)pCanbuf->data;



	  
	
	      if((((pid->st_protocol)==NORMAL)&&((pid->st_systemType)==ACDC))||
					 (((pid->st_protocol)==NORMAL)&&((pid->st_systemType)==DCDC))
				  )
				{
					if(plndat->st_mType==READ_SERIAL_RESPONSE)//读模块序列号响应
					{
							
							if((plndat->st_cmdType==0)&&(plndat->st_cmdData==0)) 
							{	
									counterSn++;
									return MENERROR ;//排除序列号为0的情况
								
							}
								
					     while(pSn!=NULL)
							 {	

								if((pSn->st_snH==plndat->st_cmdType)&& //收到模块广播序列号已存在
									 (pSn->st_snL==plndat->st_cmdData))
								   { 
										  u8 addr=pSn->st_addr;
										 
										    if(
															( ((((u32)1<<(addr-1))&m_ModuleAddrlist)!=0)&& //已分配模块地址
																((((u32)1<<(addr-1))&m_ModuleAddrlistOK)==0) //模块不响应地址分配指令
															)
												      ||(pid->st_sAddr==0xEF)//模块对应分配地址掉失,地址恢复为默认值EF
												  )
												      
												{
													  
																if(pid->st_sAddr==addr)//应对模块已成功分配，但监控收不到模块地址分配响应的情况
														 {
															 
															 m_ModuleAddrlistOK|=((u32)1<<(addr-1));//写入地址成功分配表对应位
															 romveModuleMasklist=m_ModuleAddrlistOK;
															 if(m_MoudleAccCount<m_MoudleCount)
							                 	m_MoudleAccCount++;//模块有效数加1						 
															 	 u8 *	pv8dat=((u8 *)pdatabase->GetDataAddr(ONOFF));
								                 pv8dat[addr-1]=0;//开机
															 
															 
														 }
													  else//模块地址分配失败，无响应返回
														{
															
															DeletSNList(pSn);
															 u8 *pv8dat_type=((u8 *)pdatabase->GetDataAddr(MODULETYPE));//将模块类型暂存OTHERS项中
						                   pv8dat_type[addr-1]=0;//将对应模块类型变为0，表示该模块无效
															 m_ModuleAddrlist&=~((u32)1<<(addr-1));//清除地址分配表对应位
															 if(m_MoudleCount>0)
															 m_MoudleCount--;//模块存活数减1
													
														}
													
												}

                           else if( ((((u32)1<<(addr-1))&m_ModuleAddrlist)!=0)&& //已分配模块地址
  													       ((((u32)1<<(addr-1))&m_ModuleAddrlistOK)!=0)//模块已响应地址分配指令
													       )
													 {     
														    pSn->st_onlinetimer=ONLINE_TIME;//侦测到有模块，复位时间计数												 
														    if(pid->st_sAddr!=addr)//模块已存信息已存在，获取模块ID地址与记录地址不致
																{
																	 
																  //地址设置打包
																  // pSn->st_onlinetimer=ONLINE_TIME;//侦测到有模块，复位时间计数
																	 pid->st_dAddr=BROADCAST;
																	 pid->st_sAddr=MONITOR_S;
																	 pid->st_Snl=0;
																	 pid->st_rev=0;
																	 
																	 plndat->st_mType=SET_MODULE_ADDR;
																	 plndat->st_mAddrandFrame= addr;//重新设置模块地址
																	 //序列号已在pCanbuf->data中不用再打包
																     return SET_ADDR ; 
																}
																
													 }
									      return MENERROR;
									 }//有相同序列号返回
									 
									 if(pSn->st_pNext!=NULL)
									 {
										 pSn= pSn->st_pNext;//指向序列号列表的下一项	
									 }
									 else
									 {        //找到最后节点
										 break;//当前节点的后前节点为空，则当前节点为最后点节，
									 }
							 }
						  if(pSn==NULL)//第一次检测到模块
							{
								//pSn=(LeiNengSN *)pvPortMalloc (sizeof(LeiNengSN));//伸请内存
							  pSn=ApplySNList();//伸请内存 静态
								if(pSn==NULL)return MENERROR;
								m_psn=pSn;
								pSn->st_pPre=NULL;
							}
								else
							{
								//pSn->st_pNext=(LeiNengSN *)pvPortMalloc (sizeof(LeiNengSN));//伸请内存
								pSn->st_pNext=ApplySNList();//伸请内存 静态
								if(pSn->st_pNext==NULL)return MENERROR;
								pSn->st_pNext->st_pPre=pSn;
								pSn=pSn->st_pNext;
								//testpoint=9;
							}
							 if(pSn!=NULL)
							 {
								   pSn->st_snH=plndat->st_cmdType;//存入序列号高16位
								   pSn->st_snL=plndat->st_cmdData;//存入序列号低32位
								   pSn->st_pNext=NULL;//将指向下一序号表项指针清空
								   pSn->st_onlinetimer=FIRST_ONLINE_TIME;
								 
								 
								 u8 i;
								 for(i=0;i<30;i++)
								 {  
									    if((((u32)1<<i)&m_ModuleAddrlist)==0)//找到未分配的地址
											{
														
												 if(m_MoudleCount<30)
												 {
												  pSn->st_addr=i+1;//设置地址
												  m_MoudleCount++; 
												  m_ModuleAddrlist|=((u32)1<<i);//将地址列表对应位置1，表示该位置已占用
													 
												//新增存储序列号，用于从小到大排序
												 if(pid->st_systemType==ACDC)
												 {
													 ACsnbuf[i]=pSn->st_snL;
													 DCsnbuf[i]=0;
												 }
												 else  if(pid->st_systemType==DCDC)
												 {
													 DCsnbuf[i]=pSn->st_snL;
													 ACsnbuf[i]=0;
												 }
												 else	//双向DCDC
												 {
													  ACsnbuf[i]=0;
													 DCsnbuf[i]=0;
												 }
													 
												  break;
												 }

											}
								 }
								 
								 if(i>=30)
								 return MENERROR;
								 
								 
								 {//地址设置打包
									 pid->st_dAddr=BROADCAST;
									 pid->st_sAddr=MONITOR_S;
								   pid->st_Snl=0;
								   pid->st_rev=0;
									 
									 plndat->st_mType=SET_MODULE_ADDR;
									 plndat->st_mAddrandFrame= pSn->st_addr;
									 //序列号已在pCanbuf->data中不用再打包
	 
									 
								 }
								 								 
							 }
							  return SET_ADDR ; 
							 
					}
					
					else if(plndat->st_mType==SET_DATA_RESPONSE)//设置模块数据据响应
					{  
						  if(bswap_16(plndat->st_cmdType)==CMD_SET_ADDR)
						  { testaddr=pid->st_sAddr-1;
														
								m_ModuleAddrlistOK|=((u32)1<<(bswap_32(plndat->st_cmdData)-1));//写入地址成功分配表对应位
								romveModuleMasklist=m_ModuleAddrlistOK;
				 
							//	testpoint=11;
								if(m_MoudleAccCount<m_MoudleCount)
								m_MoudleAccCount++;//模块有效数加1
								
								u8 *	pv8dat=((u8 *)pdatabase->GetDataAddr(ONOFF));
								pv8dat[testaddr]=0;//开机
								
					     }
//							else  if(bswap_16(plndat->st_cmdType)==CMD_SET_ONOFF)//设置模块开关机响应
//						  {
//								
//								  testaddr=pid->st_sAddr-1;
//								 if(testaddr>30) return RULEERROR;
//									if(pdatabase!=NULL)
//												{
//													
//													u8 *	pv8dat=((u8 *)pdatabase->GetDataAddr(ONOFF));
//													u32 tmpdat=bswap_32(plndat->st_cmdData);
//																			 
//																			
//																			pv8dat[testaddr]=(u8 )tmpdat;
//												}
//												
//									while(pSn!=NULL)//模块在线定时器复位
//											 {
//												 if(pid->st_sAddr==pSn->st_addr)
//												 {
//													 pSn->st_onlinetimer=ONLINE_TIME;
//													 break;
//												 }
//												 pSn=pSn->st_pNext;
//											 }			
//															    			
//								
//								
//					     }
							
							 return _NONE_;
					}
					else if(plndat->st_mType==READ_DATA_RESPONSE)//读模块数据据响应
					{   
						  reInitCount=0;
						  canReSetTimes=0;
						  canReSetMaxCount=1;
						
					    if(bswap_16(plndat->st_cmdType)==CMD_GET_OUT_V)//获得模块输出电压
						  {
								       testaddr=pid->st_sAddr-1;
								       if(testaddr>30) return RULEERROR;
												if(pdatabase!=NULL)
												{
													
												     u16 *pvdat=((u16 *)pdatabase->GetDataAddr(VOLTAGE));
													   u32 tmpdat=bswap_32(plndat->st_cmdData);
													  pvdat[testaddr]=(u16)(tmpdat/10);
													
												
												
												     u8 *pv8dat=((u8 *)pdatabase->GetDataAddr(MODULETYPE));//将模块类型暂存OTHERS项中
												      pv8dat[testaddr]=pid->st_systemType;//记录模块类型
												
												}
								
												while(pSn!=NULL)//模块在线定时器复位
											 {
												 if(pid->st_sAddr==pSn->st_addr)
												 {
													 pSn->st_onlinetimer=ONLINE_TIME;
													 break;
												 }
												 pSn=pSn->st_pNext;
											 }
											 
					     }
							else if(bswap_16(plndat->st_cmdType)==CMD_GET_OUT_I)//获得模块输出电流
							{//testpoint=21;
								       testaddr=pid->st_sAddr-1;
								       if(testaddr>30) return RULEERROR;
								        if(pdatabase!=NULL)
												{
													
												     u16 *pvdat=((u16 *)pdatabase->GetDataAddr(CURRENT));
													   s32 tmpdat=bswap_32(plndat->st_cmdData);
													   
													const u8 tmp = (gSetCurrent>100)? 100 : gSetCurrent;  
													pvdat[testaddr] = (tmpdat>0) ? (u16)(tmpdat/10)+tmp:(u16)(tmpdat/10);
													
												}
								
								       while(pSn!=NULL)//模块在线定时器复位
											 {
												 if(pid->st_sAddr==pSn->st_addr)
												 {
													 pSn->st_onlinetimer=ONLINE_TIME;
													 break;
												 }
												  pSn=pSn->st_pNext;
											 }
							}
							else if(bswap_16(plndat->st_cmdType)==CMD_GET_AC_V)//获得交流电压
							{//testpoint=22;
								       testaddr=pid->st_sAddr-1;
								       if(testaddr>30) return RULEERROR;
								       
								         if(pdatabase!=NULL)
												{
													
												     u16 *pvdat=((u16 *)pdatabase->GetDataAddr(VOLTAGE_AC));
													   u32 tmpdat=bswap_32(plndat->st_cmdData);
													       tmpdat=tmpdat/10;
													  pvdat[testaddr]=(u16)tmpdat;
													

													    u8 phaseaddr;
													    u8 *pv8dat=((u8 *)pdatabase->GetDataAddr(PHASEPOSITION));//获取物理地址
													    
													    u8 *pv8dat_type=((u8 *)pdatabase->GetDataAddr(MODULETYPE));//将模块类型暂存OTHERS项中
													
													if(pv8dat_type[testaddr]==ACDC)//只有在整流模块类形下，才读取交流信息。
													{

														
														     if(pv8dat[testaddr]>0)//物理地址存在
																{
																			phaseaddr=pv8dat[testaddr]%3;//物理地址存在的取物理地址 0默认为c
																		 if((u16)tmpdat<8000) 
																				tmpdat=0;
																			gVac[phaseaddr]=(u16)tmpdat;  //0 C 1A 2B
																			acOnlineTimer[phaseaddr]=0xFF;
																		 
													      }
																
													}
													
												}
								
								
								      while(pSn!=NULL)//模块在线定时器复位
											 {
												 if(pid->st_sAddr==pSn->st_addr)
												 {
													 pSn->st_onlinetimer=ONLINE_TIME;
													 break;
												 }
												  pSn=pSn->st_pNext;
											 }
							}
							else if(bswap_16(plndat->st_cmdType)==CMD_GET_AC_C)//获得交流电流
							{//testpoint=23;
                        testaddr=pid->st_sAddr-1;
								       if(testaddr>30) return RULEERROR;
								
								        if(pdatabase!=NULL)
												{
													
												     u16 *pvdat=((u16 *)pdatabase->GetDataAddr(CURRENT_AC));
													   u32 tmpdat=bswap_32(plndat->st_cmdData);
													      // tmpdat=tmpdat;
													   if((s32)tmpdat<25000)//单模块输入交流电流不超过25A
													  pvdat[testaddr]=(u16)tmpdat;
														 if((s32)tmpdat<0)// 负数设为0
													  pvdat[testaddr]=0;
													
												}
								
								
								        while(pSn!=NULL)//模块在线定时器复位
											 {
												 if(pid->st_sAddr==pSn->st_addr)
												 {
													 pSn->st_onlinetimer=ONLINE_TIME;
													 break;
												 }
												  pSn=pSn->st_pNext;
											 }
							} 
					
              else if(bswap_16(plndat->st_cmdType)==CMD_GET_MODULE_STATUS)//获得模块状态
							{//testpoint=24;
								
								        testaddr=pid->st_sAddr-1;
								       if(testaddr>30) return RULEERROR;
								         if(pdatabase!=NULL)
												{
													

												   u32 tmpdat=bswap_32(plndat->st_cmdData);

													
													 u8 *pv8dat=((u8 *)pdatabase->GetDataAddr(WRANNING));
													    if((tmpdat&0xF4F9FFFF)!=0)//有告警 
															{  
																pv8dat[testaddr]=1;//告警
//																if((((tmpdat>>17)&0x03)!=0)||(((tmpdat>>27)&0x01)!=0))//由限流引起的故障告警要取消掉
//																{
//																	pv8dat[testaddr]=0;//
//																}
																
															}
															else
																 pv8dat[testaddr]=0;//告警
															
															
															pv8dat=((u8 *)pdatabase->GetDataAddr(ONOFF));//开关状态
															         if(((tmpdat>>25)&0x01)!=0)//开关机状态
																			 {
																				  pv8dat[testaddr]=1;
																			 }
																			 else
																			 {
																				 pv8dat[testaddr]=0;
																			 }
															         if((((tmpdat>>5)&0x01)!=0)||(((tmpdat>>6)&0x01)!=0)||(((tmpdat>>29)&0x01)!=0))//风扇告警
																			 {	
                                         MAlarm_Fan=MAlarm_Fan|(1u<<testaddr);
																			 }
                                       else
																			 {
																		   MAlarm_Fan=MAlarm_Fan&~(1u<<testaddr);	 
																			 }
	
															         if((((tmpdat>>1)&0x01)!=0)||(((tmpdat>>3)&0x01)!=0)||(((tmpdat>>23)&0x01)!=0)||(((tmpdat>>26)&0x01)!=0))//过压告警
																			 {	
                                         MAlarm_V_H=MAlarm_V_H|(1u<<testaddr);
																			 }
                                       else
																			 {
																	      MAlarm_V_H=MAlarm_V_H&~(1u<<testaddr);		 
																			 }

															         if((((tmpdat>>7)&0x01)!=0)||(((tmpdat>>9)&0x01)!=0)||(((tmpdat>>10)&0x01)!=0)||(((tmpdat>>14)&0x01)!=0)||(((tmpdat>>19)&0x01)!=0)||(((tmpdat>>21)&0x01)!=0))//过温告警
																			 {	
                                         MAlarm_TempH=MAlarm_TempH|(1u<<testaddr);
																			 }
                                       else
																			 {
																          MAlarm_TempH=MAlarm_TempH&~(1u<<testaddr);			 
																			 }																					 
															pv8dat=((u8 *)pdatabase->GetDataAddr(LIMIT_CURR_STATUS));
															         if(((tmpdat>>17)&0x03)!=0)//限流
																			 {
																				 pv8dat[testaddr]=0;
																				// glimitflag=1;
																			 }
															         else
																       pv8dat[testaddr]=1;
													pv8dat=((u8 *)pdatabase->GetDataAddr(PHASEPOSITION));	
													u8 *ptype=((u8 *)pdatabase->GetDataAddr(MODULETYPE));   // ← 新增																			 
																				 
															         if((((u8)(tmpdat>>4))&0x01)!=0)//模块低压
																			 {
																				
																						//gmoduleInputLowV|=(u8)1<<testaddr;
																				    if( ( pv8dat[testaddr]%3==1))
																						{
																							  gmoduleInputLowV|=0x01;
																						}
																				    else if( ( pv8dat[testaddr]%3==2))
																						{
																							  gmoduleInputLowV|=0x02;
																						}
																						else if( ( pv8dat[testaddr]%3==0)&&( pv8dat[testaddr]!=0))
																						{
																							 gmoduleInputLowV|=0x04;
																						}
																							
																				 
																			 }
																			 else
																			 {
																				  // gmoduleInputLowV&=~((u8)1<<testaddr);
																				   if( ( pv8dat[testaddr]%3==1))
																						{
																							  gmoduleInputLowV&=0xFE;
																						}
																				    else if( ( pv8dat[testaddr]%3==2))
																						{
																							  gmoduleInputLowV&=0xFD;
																						}
																						else if( ( pv8dat[testaddr]%3==0)&&( pv8dat[testaddr]!=0))
																						{
																							 gmoduleInputLowV&=0xFB;
																						}
																			 }
															
																			if(ptype[testaddr]==DCDC || ptype[testaddr]==DCDC_OFF)  // 光伏：输入欠压告警
																			{
																					if(PvLowVShieldNow())
																					{
																							minusAlarm(MODULE,testaddr+1,LOW_VOLT);   // 夜间：清掉，不报
																					}
																					else if((((u8)(tmpdat>>4))&0x01)!=0)
																					{
																							addAlarm(MODULE,testaddr+1,LOW_VOLT);
																					}
																					else
																					{
																							minusAlarm(MODULE,testaddr+1,LOW_VOLT);
																					}
																			}

																			
													
													
												}
								      while(pSn!=NULL)//模块在线定时器复位
											 {
												 if(pid->st_sAddr==pSn->st_addr)
												 {
													 pSn->st_onlinetimer=ONLINE_TIME;
													 break;
												 }
												  pSn=pSn->st_pNext;
											 }
							}
               else if(bswap_16(plndat->st_cmdType)==CMD_GET_PS)//获得模块物理地址
							{//testpoint=25;
								        testaddr=pid->st_sAddr-1;
								       if(testaddr>30) return RULEERROR;
								     if(pdatabase!=NULL)
												{
													
												     u8 *pvdat=((u8 *)pdatabase->GetDataAddr(PHASEPOSITION));//模块状态取用4个字节长度存放
													   u32 tmpdat=bswap_32(plndat->st_cmdData);
													      // tmpdat=tmpdat;
													  pvdat[testaddr]=(u8)tmpdat;
													
												}
								    while(pSn!=NULL)//模块在线定时器复位
											 {
												 if(pid->st_sAddr==pSn->st_addr)
												 {
													 pSn->st_onlinetimer=ONLINE_TIME;
													 break;
												 }
												  pSn=pSn->st_pNext;
											 }
							}			
							else if(bswap_16(plndat->st_cmdType)==CMD_GET_AC_F)//获得模块频率
							{//testpoint=26;
								    testaddr=pid->st_sAddr-1;
								    if(testaddr>30) return RULEERROR;
								 if(pdatabase!=NULL)
									{

										u16 *pvdat=((u16 *)pdatabase->GetDataAddr(FREQUENCY));
													   u32 tmpdat=bswap_32(plndat->st_cmdData);
													  pvdat[testaddr]=(u16)tmpdat;
										       
										 u8 *pv8dat_type=((u8 *)pdatabase->GetDataAddr(MODULETYPE));//将模块类型暂存OTHERS项中
													
													if(pv8dat_type[testaddr]==ACDC)//只有在整流模块类形下，才读取交流信息。
													{
										        gVac[3]=(u16)tmpdat/10;
													}
										
										
										
									}
								    while(pSn!=NULL)//模块在线定时器复位
											 {
												 if(pid->st_sAddr==pSn->st_addr)
												 {
													 pSn->st_onlinetimer=ONLINE_TIME;
													 break;
												 }
												  pSn=pSn->st_pNext;
											 }
							}
							else if(bswap_16(plndat->st_cmdType)==CMD_GET_TMP)//获得模块温度
							{//testpoint=27;
								       testaddr=pid->st_sAddr-1;
								       if(testaddr>30) return RULEERROR;
								 if(pdatabase!=NULL)
									{
										u16 *pvdat=((u16 *)pdatabase->GetDataAddr(TEMP));
													   s32 tmpdat=bswap_32(plndat->st_cmdData);

													  pvdat[testaddr]=(s16)(tmpdat/10);
									}
									
									
									
									 //  testpoint=29;
									
								    while(pSn!=NULL)//模块在线定时器复位
											 {
												 if(pid->st_sAddr==pSn->st_addr)
												 {
													 pSn->st_onlinetimer=ONLINE_TIME;
													 break;
												 }
												  pSn=pSn->st_pNext;
											 }
											 
											// 	testpoint=30;
											 
							}
							
							 
				      else if(bswap_16(plndat->st_cmdType)==CMD_GET_INFO)//获得模块信息
							{
								    testaddr=pid->st_sAddr-1;
								       if(testaddr>30) return RULEERROR;
								
								      if(pdatabase!=NULL)
									{
										u8 *pvdat=((u8 *)pdatabase->GetDataAddr(MODULE_RATE_I));
													   u32 tmpdat=bswap_32(plndat->st_cmdData);
										         // testpoint=28;
										          
													  pvdat[testaddr]=(u8)(tmpdat>>16);
										   pvdat=((u8 *)pdatabase->GetDataAddr(MODULE_EFFICIEN));
										         pvdat[testaddr]=(u8)tmpdat;
										
									}
									
									
								
							}
							
							
							else if(bswap_16(plndat->st_cmdType)==CMD_GET_POWER)//获得模块功率
							{
								    testaddr=pid->st_sAddr-1;
								       if(testaddr>30) return RULEERROR;
								u8 *pv8dat_type=((u8 *)pdatabase->GetDataAddr(MODULETYPE));//模块类型
								      if(pdatabase!=NULL)
									{
										u32 *pvdat=((u32 *)pdatabase->GetDataAddr(POWER));
													   u32 tmpdat=bswap_32(plndat->st_cmdData);
								
										          
													  pvdat[testaddr]=tmpdat;
										  
										
									}
									
									
									 while(pSn!=NULL)//模块在线定时器复位
											 {
												 if(pid->st_sAddr==pSn->st_addr)
												 {
													 pSn->st_onlinetimer=ONLINE_TIME;
													 break;
												 }
												  pSn=pSn->st_pNext;
											 }
									
									
								
							}
							else if(bswap_16(plndat->st_cmdType)==CMD_GET_ENERGY)//获得模块电能
							{
								    testaddr=pid->st_sAddr-1;
								       if(testaddr>30) return RULEERROR;
								
								      if(pdatabase!=NULL)
									{
										u8 *pv8dat_type=((u8 *)pdatabase->GetDataAddr(MODULETYPE));//模块类型
										if(pv8dat_type[testaddr]==DCDC)//光伏时才统计总光伏电能
										{ 
										
														u32 *pvdat=((u32 *)pdatabase->GetDataAddr(ENERGY1));//OLD
														u32 *pvdat2=((u32 *)pdatabase->GetDataAddr(ENERGY2));//SUM
										 
													   u32 tmpdat=bswap_32(plndat->st_cmdData);//NEW
								               
										          if((tmpdat>=pvdat[testaddr])&&pvdat[testaddr]!=0)//新值大于旧值 pvdat[testaddr]!=0排除监控重启时，光伏电能非零时，重复计入初始值
															 {
																   pvdat2[testaddr]+=(tmpdat-pvdat[testaddr]); //单个光伏模块电能
																 
																   
																 
																 	
																				 gTotalOcrEnergy += (tmpdat-pvdat[testaddr]);//光伏总电能  
																           gDayOcrEnergy += (tmpdat-pvdat[testaddr]);//日
																           gMonOcrEnergy += (tmpdat-pvdat[testaddr]);//月
																          gYearOcrEnergy += (tmpdat-pvdat[testaddr]);//年
																 
																					 pvdat[testaddr]=tmpdat;
																						 bkp_data_write(BKP_DATA_16, *(u16 *)&gTotalOcrEnergy);
																						 bkp_data_write(BKP_DATA_17,*((u16 *)&gTotalOcrEnergy+1));
																		
																  
															 } 
															 else
															 {
																   pvdat[testaddr]=tmpdat;
															 }
										
										
										}
										          
													 
										  
										
									}
							}
							while(pSn!=NULL)//模块在线定时器复位
											 {
												 if(pid->st_sAddr==pSn->st_addr)
												 {
													 pSn->st_onlinetimer=ONLINE_TIME;
													 break;
												 }
												  pSn=pSn->st_pNext;
											 }




					}
				
					
					return RULEERROR;
				}	
  
				  return _NONE_;	
	          
}	

void  CanRuleLn::ModuleOnLineDetect(DATABASE *pdatabase)
{
	
	 LeiNengSN *psn=m_psn;    
      u8 addr;

	    while(psn!=NULL)
			{      addr=psn->st_addr;
				   if((((u32)1<<(addr-1))&m_ModuleAddrlistOK)!=0)//检测对应模块地址是否有效，若已在OK列表（m_ModuleAddrlistOK）登记（对应位置1）
					 {
  						 psn->st_onlinetimer--;        // 则进行存活倒计时(若收到模块序号广播，则存活倒计数复位)   
					 }	

					 //移除掉线模块的信息
					 if(psn->st_onlinetimer==(u16)0)//掉线超时
					 {
						 
						 u8 *pv8dat_type=((u8 *)pdatabase->GetDataAddr(MODULETYPE));//将模块类型暂存OTHERS项中
						 //将模块所有相位的的交流电压清零
						   u8 *pv8dat=((u8 *)pdatabase->GetDataAddr(PHASEPOSITION));//获取物理地址
						   
						 if(pv8dat_type[addr-1]==ACDC)//只有在整流模块类形下，才读取交流信息。
							{

										 if(pv8dat[addr-1]>0)//物理地址存在
										{
												u8	phaseaddr=pv8dat[addr-1]%3;//物理地址存在的取物理地址 0默认为c
													gVac[phaseaddr]=0;  
										}
										
										gVac[3]=0;
									pv8dat_type[addr-1]=ACDC_OFF;//将对应模块类型变为ACDC_OFF，表示该模块无效	
							}
							else
							{
								 pv8dat_type[addr-1]=DCDC_OFF;//将对应模块类型变为ACDC_OFF，表示该模块无效	
							}
						 
                 
						   u16 *pvdat=((u16 *)pdatabase->GetDataAddr(CURRENT_AC));
							      pvdat[addr-1]=0;
							      pvdat=((u16 *)pdatabase->GetDataAddr(VOLTAGE_AC));
						        pvdat[addr-1]=0;
							      pvdat=((u16 *)pdatabase->GetDataAddr(VOLTAGE));
							      pvdat[addr-1]=0;
							      pvdat=((u16 *)pdatabase->GetDataAddr(CURRENT));
							      pvdat[addr-1]=0;
							      pvdat=((u16 *)pdatabase->GetDataAddr(TEMP));
							      pvdat[addr-1]=0;
							
						  m_ModuleAddrlistOK&=~((u32)1<<(addr-1));//清除OK列表对应位
						  m_ModuleAddrlist&=~((u32)1<<(addr-1));//清除地址分配表对应位
						   if(m_MoudleCount>0)
						   m_MoudleCount--;//模块存活数减1
                psn=DeletSNList(psn);		 
					 }
					 else
					 {
						 psn=psn->st_pNext;
					 }
			}



  
	
	
}

u8 prol=ACDC;

bool  CanRuleLn::PollingModuleCmd(PCanBuf pCanbuf)
{
    //static	LeiNengSN *psn=m_psn;
	  Lnid * pid=(Lnid *)&pCanbuf->id;
		Lndata *plndat=(Lndata *)pCanbuf->data;  
	
	      

	      if(m_WaitTimer>0)
					m_WaitTimer--;//让出总线时间倒计时
				
		
			if((m_ModuleAddrlistOK!=0)&&(m_WaitTimer==0))
			{
	       
#ifdef USE_OPT				
					  prol++;
				   if(prol==OVER_DET)
					 {
#endif
						 prol=ACDC;
						 m_cmd++;
				     if(m_cmd==CMD_END)m_cmd=0;

#ifdef USE_OPT						 
					 }
#endif
					 

            m_WaitTimer=WAIT_REC_TIME;//所有指令轮询一轮后，等待一段时间，让出总线
				  {//设置打包

						 pid->st_protocol=NORMAL;
						 pid->st_systemType=prol;
						 pid->st_dAddr=BROADCAST;//addr+1;
						
			
						 pid->st_sAddr=MONITOR_S;
						 pid->st_Snl=0;
						 pid->st_rev=0;
						 
						 plndat->st_eType=NO_ERROR;
						 plndat->st_mType=READ_DATA;
						 plndat->st_mAddrandFrame=0;
						 plndat->st_cmdType=bswap_16((u16) m_cmdlist[m_cmd]);//数据储存以小端模式，需转为大端模式发送
						 plndat->st_cmdData=0;	 
						
						  //if(cmd==SET_OUT_VOLTAGE)
						    if(m_cmd==SET_OUT_VOLTAGE)
							{												
								plndat->st_mType=SET_DATA;
								if(m_floatorequal==(u8)FLOAT_MOD)
								{
									if(prol==DCDC)// m_vfloat+=500;
						      { 
										
										plndat->st_cmdData=bswap_32(m_vfloat+gOcrdiffV);//浮充电压
									}
									else
									{
										if(m_vfloat >Rec_Vol)m_vfloat=Rec_Vol;
										if(m_vfloat<47000)m_vfloat = 47000;
									
										plndat->st_cmdData = bswap_32(m_vfloat);
										
									}
											
								}
								else if(m_floatorequal==(u8)EQUAL_MOD)
								{
									if(prol==DCDC) //m_vequal+=500;
									{
										plndat->st_cmdData=bswap_32(m_vequal);	//均充电压	
									}
									else
									{
										u32 tmpV = m_vequal;                 
										if(tmpV > Rec_Vol) tmpV = Rec_Vol;
										if(tmpV < 47000) tmpV = 47000;
										plndat->st_cmdData = bswap_32(tmpV);//均充电压	
									}
								}
							  else if(m_floatorequal==(u8)TEST_MOD)
								{
									  
								  plndat->st_cmdData=bswap_32(m_vtest);	//测试电压	
								}
								else if(m_floatorequal==(u8)TEST_MOD2)
								{
									 
									 plndat->st_cmdData=bswap_32(48000);//休眠时，调低电压，检测电池		
								}
								else if(m_floatorequal==(u8)PEAK_MOD)//错峰峰值时，调低模块电压
								{
									
									
									if(prol==ACDC)
									{
									
									 plndat->st_cmdData=bswap_32(gsafedisV*10);	
									}
                  else if(prol==DCDC)
									{
										 
										 plndat->st_cmdData=bswap_32(gsafedisV*10);
									}										
								}
								
								
							}
						  
							 
							if(m_cmd==SET_CURRENT_LIMIT)
							{
								 if( setPowerLimitFlag==1) 
								  return false;
								 
									plndat->st_mType=SET_DATA;
								 if(prol==ACDC)
								 {
								    plndat->st_cmdData=bswap_32(m_Ilimit);	
									 
								 }
								 else if(prol==DCDC)
									 plndat->st_cmdData=bswap_32(m_OCIlimit);	 
							}
							
				  }
				
				

						 return true;
					
			}

				
	
	
			return false;
	
}



//当使用广播地地址时，可使用moduletype，确定模块类型，默认为整流模块
bool  CanRuleLn::SendCmd(PCanBuf pCanbuf,DATABASE *pdatabase,u8 moduletype)//模块地址从1开始
{
		 Lnid * pid=(Lnid *)&pCanbuf->id;
		Lndata *plndat=(Lndata *)pCanbuf->data;
	   u8 *pv8dat=((u8 *)pdatabase->GetDataAddr(MODULETYPE));//将模块类型暂存OTHERS项中
	       if(m_setAddr>0)
          m_prol=pv8dat[m_setAddr-1];
				 else
					m_prol=moduletype;//使用广播地址的情况
	     if(m_isCmd==0)return false;
	       if(m_isCmd<0)return false;
	        if(m_setAddr>0)
					{
					 
	          if((((u32)1<<(m_setAddr-1))&m_ModuleAddrlistOK)==0)
							  return false;
					}
					else
					{
						;
					}
				  {//设置打包

						 pid->st_protocol=NORMAL;
						 pid->st_systemType=m_prol;//ACDC;
						
						 pid->st_dAddr=m_setAddr;
						
			
						 pid->st_sAddr=MONITOR_S;
						 pid->st_Snl=0;
						 pid->st_rev=0;
						 
						 plndat->st_eType=NO_ERROR;
						 plndat->st_mType=SET_DATA;
						 plndat->st_mAddrandFrame=0;
						 plndat->st_cmdType=bswap_16((u16) m_cmdlist[m_setCmd]);//数据储存以小端模式，需转为大端模式发送	
						 plndat->st_cmdData=bswap_32(m_setData);
           		
						
						m_setAddr=0;
						m_setCmd=-1;
						m_isCmd=0;
						m_setData=0;
             				
				  }
	        return true;		
	
}	


void CanRuleLn::OnTick(PCanBuf pCanbuf,DATABASE *pdatabase)
{
	
}


void  CanRuleLn::SetModuleOnOff(u8 sn,u8 act)
{
	m_setAddr=sn;
	m_setCmd=SET_ONOFF;
	m_isCmd=1;
	m_setData=act;//开机
}

