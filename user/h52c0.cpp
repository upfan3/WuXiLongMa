#include "h52c0.h"
#include "globalval.h"
#include <math.h>

u16 gyh[6]={0    ,0    ,2     ,5350  ,2     ,0   };//0：用户1高点电流，1：用户2高点电流 ,2：分流器1量程       ，3：电压高点     ,4：分流器2量程       ,温度传感器高点
u16 gyl[6]={0    ,0    ,102   ,0     ,102   ,0   };//0：用户1低点电流，1：用户2低点电流 ,2：分流器1增益       ，3：电压低点     ,4：分流器2增益       ,温度传感器低点
u32 gxh[6]={0    ,0    ,0     ,3146  ,0     ,0   };//0：用户1量程    ，1：用户2量程     ,2：未使用           ，3：电压高点采样 ，4：未使用           ，温度传感器高点采样
u32 gxl[6]={10000,10000,2342  ,0     ,2377  ,0   };//0：用户1零点    ，1：用户2零点     ,2：分流器1电流取样点 ，3：电压低点采样 ，4：分流器1电流取样点 ，温度传感器低点采样

u16 adData[5][11]={
	0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0
};

u8 adcount[5]={0,0,0,0,0};

u8 saveOcrEenergyFlag=0;
u8 saveOcrEenergyClrFlag=0;

h52c0 gh52c0;
h52c0 *pgh52c0=&gh52c0;
u8 saveEnergyOnSaveFlag=0;

h52c0::h52c0(void)
{ 
	  m_do._doData=0;
		m_di._diData=0;
	
	  m_pdata8head=&gAutoBootEnable;//单字节首地址
    m_pdata16head=&gSetfloatV;//双字节首地址
    m_pdatatail=&EndParaData;	//参数结束地址
	
	
	m_lenth16=(u32)m_pdata8head-(u32)m_pdata16head;
  m_lenth8=(u32)m_pdatatail-(u32)m_pdata8head;
	
	
//	m_paraAddr=SYS_PARA_FLAG;
	
}


void h52c0::Init(void)
{ u8 i,adflag[2]={0};
	 // pgh52c0=this;
		
	
	  //LED2_ON//电源指示灯
	 readI2C(AD_PARA, adflag, 2);
	 
	//if(*((u16 *)adflag)==0xa5a5)
  if(	GetandSetADCDataCRC(NULL)==1)
	{
		 for(i=0;i<6;i++)
			{
			 readI2C(AD_PARA+2+i*12, (u8 *)&gyh[i], 2);//m_yh[i]=5100;
			 readI2C(AD_PARA+4+i*12, (u8 *)&gxh[i], 4);//m_xh[i]=2553;
			 readI2C(AD_PARA+8+i*12, (u8 *)&gyl[i], 2);//m_yl[i]=0;
			 readI2C(AD_PARA+10+i*12, (u8 *)&gxl[i], 4);//m_xl[i]=1649;

			}
		
	}

}



s8 h52c0::GetandSetADCDataCRC(u16 *crc)
{
	 u8 temp[74];
	
	    for(u8 i=0;i<74;i++)
	     temp[i]=0;
			 readI2C(AD_PARA, temp,74); 
	
	
	u16 regcrc=0xFFFF;
			for( u8 i=2;i<74;i++)
			{
				regcrc=regcrc^(u16)temp[i];
				for(u8 j=0;j<8;j++)
				{
					   if((regcrc&0x0001)==0x0001)
						 {
							  regcrc=regcrc>>1;
							 regcrc=regcrc^0xA001;
					
							
						 }
             else
						 {
							 regcrc=regcrc>>1;
						 }
						 
							
				}	
			}
			
			if(crc!=NULL)
			*crc=regcrc;
			
			if(regcrc==*(u16 *)&temp[0])
			{
				return 1;
			}
			else
			{
			
				return -1;
			}
	
	
	
}


void h52c0::SaveAdcData(void)
{
	for(u8 i=0;i<6;i++)
			{
				 writeI2C(AD_PARA+2+i*12, (u8 *)&gyh[i], 2);//m_yh[i]=5100;
				 writeI2C(AD_PARA+4+i*12, (u8 *)&gxh[i], 4);//m_xh[i]=2553;
				 writeI2C(AD_PARA+8+i*12, (u8 *)&gyl[i], 2);//m_yl[i]=0;
				 writeI2C(AD_PARA+10+i*12, (u8 *)&gxl[i], 4);//m_xl[i]=1649;

			}
			u16 crctmp=0;
			GetandSetADCDataCRC(&crctmp);
			writeI2C(AD_PARA,(u8 *)&crctmp,2);
			
}

h52c0::~h52c0(void)
{
}

void h52c0:: setdo(u8 _No)
{u16 tmp=1;
	m_do._doData=m_do._doData|(tmp<<_No);
}
void h52c0:: clrdo(u8 _No)
{
	u16 tmp=1;
	m_do._doData=m_do._doData&(~(tmp<<_No));

}

void h52c0:: portOntick(void)
{  
	
	  	   
	   if(m_do._doBit.output0)
      {
			    m_io.set(OC9,ON);  //用户1下电
		  }
	    else
			{
				   m_io.set(OC9,OFF);//用户1下电
			}
					
			if(m_do._doBit.output1)
			{
			    m_io.set(OC10,ON);//用户2下电
		  }
	    else
			{
				   m_io.set(OC10,OFF);//用户2下电
  		}		
				if(m_do._doBit.output2)
     {
			    m_io.set(OC11,ON);//电池下电
		  }
	    else
			{
				   m_io.set(OC11,OFF);//电池下电
			}
			

  
			
		
			
     if(m_do._doBit.output5)
		  {
			    m_io.set(OC6,ON);
		  }
	    else
			{
				   m_io.set(OC6,OFF);
			}

				 if(m_do._doBit.output6)
			{
			    m_io.set(OC7,ON);
		  }
	    else
			{
				   m_io.set(OC7,OFF);
			}
			
			    	if(m_do._doBit.output7)
      {
			    m_io.set(OC8,ON);
		  }
	    else
			{
				   m_io.set(OC8,OFF);
			}
			
			
				if(m_do._doBit.output8)
				{
						m_io.set(Relayer0,ON);
				}
				else
				{
						 m_io.set(Relayer0,OFF);
				}	

		
				if(m_do._doBit.output9)
				{
						m_io.set(Relayer1,ON);
				}
				else
				{
						 m_io.set(Relayer1,OFF);
				}	
	
		
				if(m_do._doBit.output10)
			  {
						m_io.set(Relayer2,ON);
				}
				else
				{
						 m_io.set(Relayer2,OFF);
				}	

			
				if(m_do._doBit.output11)
				{
						m_io.set(Relayer3,ON);
				}
				else
				{
						 m_io.set(Relayer3,OFF);
				}	
	
		
				if(m_do._doBit.output12)
			  {
						m_io.set(Relayer4,ON);
				}
				else
				{
						 m_io.set(Relayer4,OFF);
				}	
	
	
				if(m_do._doBit.output13)
				{
						m_io.set(Relayer5,ON);
				}
				else
				{
						 m_io.set(Relayer5,OFF);
				}	
	

		

			if(	m_io.get(READ_DI0)==Bit_SET)
			{
				m_di._diBit.input0=1;
			}
			else{
				m_di._diBit.input0=0;
			}
						
			if(	m_io.get(READ_DI1)==Bit_SET)
			{
				m_di._diBit.input1=1;
			}
			else{
				m_di._diBit.input1=0;
			}
			
			if(	m_io.get(READ_DI2)==Bit_SET)
			{
				m_di._diBit.input2=1;
			}
			else{
				m_di._diBit.input2=0;
			}
			
			if(	m_io.get(READ_DI3)==Bit_SET)
			{
				m_di._diBit.input3=1;
			}
			else{
				m_di._diBit.input3=0;
			}
			
			if(	m_io.get(READ_DI4)==Bit_SET)
			{
				m_di._diBit.input4=1;
			}
			else{
				m_di._diBit.input4=0;
			}
						
			if(	m_io.get(READ_DI5)==Bit_SET)
			{
				m_di._diBit.input5=1;
			}
			else{
				m_di._diBit.input5=0;
			}
			
			if(	m_io.get(READ_DI6)==Bit_SET)
			{
				m_di._diBit.input6=1;
			}
			else{
				m_di._diBit.input6=0;
			}
	
			if(	m_io.get(READ_DI7)==Bit_SET)
			{
				m_di._diBit.input7=1;
			}
			else{
				m_di._diBit.input7=0;
			}
			
			if(	m_io.get(READ_DI8)==Bit_SET)
			{
				m_di._diBit.input8=1;
			}
			else{
				m_di._diBit.input8=0;
			}
			
			if(	m_io.get(READ_DI9)==Bit_SET)
			{
				m_di._diBit.input9=1;
			}
			else{
				m_di._diBit.input9=0;
			}
			
			if(	m_io.get(READ_DI10)==Bit_SET)
			{
				m_di._diBit.input10=1;
			}
			else{
				m_di._diBit.input10=0;
			}
	
			if(	m_io.get(READ_DI11)==Bit_SET)
			{
				m_di._diBit.input11=1;
			}
			else{
				m_di._diBit.input11=0;
			}
			
			
			m_io.scankey(0);//按键扫描
}





void bubbleSort(u16 *arr, u8 n) {
    u8 i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                u16 temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}


void getDataFromBubbleSort(u8 ch,u16 *outdat)
{
	   u16 tmpAD[10]={0,0,0,0,0,0,0,0,0,0};
		 
       if(adcount[ch]>=10) adcount[ch]=0;
	      adData[ch][adcount[ch]++]= Yout[ch];
		 
	     memcpy(tmpAD,&adData[ch][0],20);
	
	      bubbleSort(tmpAD, 10);
	
	        *outdat =0;
	       for(u8 i=2;i<8;i++)     //去头去尾,取中间6个平均值
					{
						   *outdat+=tmpAD[i];
					}
				 
      *outdat/=6;					
	    
}








float b1;
float k;

void h52c0:: ad_calibration(u8 ch)
{
	

	 if(ch==0)//传感器电流1
	{ 
		    


    getDataFromBubbleSort(0,&adData[0][10]);
		
		
		m_result[0]= adData[0][10]-gxl[0];//零点
		m_result[0]=m_result[0]*0.805;
		s32 tmpresult=m_result[0]*5*0.25*gxh[0];//量程
		m_result[0]=tmpresult;
		

		
  }
	else if(ch==1)//传感器电流2
	{
		  

    getDataFromBubbleSort(1,&adData[1][10]);		
		
		m_result[1]= adData[1][10]-gxl[1];
		m_result[1]=m_result[1]*0.805;
		s32 tmpresult=m_result[1]*5*0.25*gxh[1];  //从传感器端到CPU端为5：1（mV）     传感器为 100/4000(mV)=0.0245 放大10倍取0.25 以使结果放大10倍以 0.1A 显示
		m_result[1]=tmpresult;
		
		
		
	}
	else if(ch==2)
	{
		
      getDataFromBubbleSort(2,&adData[2][10]);
		  m_result[2]=(s32)((s32)(adData[2][10]-gxl[2])*80.5664*gyh[2]/104.8284);
	}
	else if(ch==3)
	{

		
		
		  if(gxh[3]!=0)
		  k=(float)(*((s16 *)&gyh[3]))/(float)gxh[3];
			b1=*((s16*)&gyh[3])-k*gxh[3];
			
      getDataFromBubbleSort(3,&adData[3][10]);
			m_result[3]=adData[3][10] *k+b1;
			
	}
  else if(ch==4)
	{
		    
      getDataFromBubbleSort(4,&adData[4][10]);
		  m_result[4]=(s32)((s32)(adData[4][10]-gxl[4])*80.5664*gyh[4]/104.8284);
	}
  else if(ch==5)
	{
		m_result[5]=Yout[5];
	}
  else if(ch==6)
	{
		 float ftmp,ftmp2;//,ln,A;
													
															ftmp=(float)3.38* Yout[6] /4096;	
		
                                               ftmp=(float)log(0.47*ftmp/(3.38-ftmp));//0.47  上拉电阻为4.7K,温度传感器基准电阻为10K 4700/10000=0.47
	                                             ftmp=(float)298.15*ftmp/3950;
                                                 ftmp=(float)(25-273.15*ftmp)/(ftmp+1);
															
															    if(ftmp>-30)
																	{
																		*((s16 *)(&gpSysData[ENV_TEMP]))=ftmp*100;
																	}
																	else
																	{
																		*((s16 *)(&gpSysData[ENV_TEMP]))=2500;
																	}
	}






	
	
}





u32 h52c0::setIvalue(s16 valuI,u8 ch)
{
		u8 range=0;

	   range=gyh[ch];
	float tmpf=0.805664*range*100/104.8284;

	 u16 totalData = 0;

	
	u32 tmpu32=(adData[ch][10]-(float)valuI/tmpf);
	
	;
	return tmpu32;
}

u8 ghumi;//湿度值 



u32 W100ms[2]={0,0};


void h52c0::GetUserEnergy(void)
{
	if(*((s16 *)&gpSysData[USER_CURR1])>=0)
	gDCdistribution.pst_I[4]= *((s16 *)&gpSysData[USER_CURR1]);
	if(*((s16 *)&gpSysData[USER_CURR2])>=0)
  gDCdistribution.pst_I[5]= *((s16 *)&gpSysData[USER_CURR2]);

	for(u8 i=0;i<2;i++)
	{
		if(gDCdistribution.pst_I[4+i]==0) continue;//若该通道处于禁用状态，不计算电量，直接跳过
		W100ms[i]+=( *((s16 *)&gpSysData[DCVOLTAGE])*gDCdistribution.pst_I[4+i]/1000);
		
		  gpEnergy_100Wh[i]+=W100ms[i]/3600000;    //累计满36000 W100ms  WH加1   1WH=36000W100ms=>100WH=100*36000W100ms
		  W100ms[i]=W100ms[i]%3600000;	
	}
}



void h52c0::  GetAdc(void)
{
	

	
	//padc->ReadADResult();
	for(u8 i=0;i<7;i++)
	ad_calibration(i);
	
	
	if(genableTimeCount>0) return ;
	

	


	

	
	

	
	if((m_result[2]<(gyh[2]*5))&&(m_result[2]>(gyh[2]*5)*-1))// 限制电池电流，在 正负0.5%分流器量程下清零
	          	m_result[2]=0;

	if((m_result[4]<(gyh[4]*5))&&(m_result[4]>(gyh[4]*5)*-1))// 限制电池电流，在 正负0.5%分流器量程下清零
	          	m_result[4]=0;
	
	//湿度传感器数据换算
	      *((s16 *)&gpSysData[USER_CURR1])=m_result[0]; //获取本地用户电流（传感器1 AD0）
	      *((s16 *)&gpSysData[USER_CURR2])=m_result[1]; //获取本地用户电流（传感器2 AD1） 
	      *((s16 *)&gpSysData[BATT_CURR1])=m_result[2];//	分流器1电流AD2			
				*((s16 *)&gpSysData[DCVOLTAGE])=m_result[3]; //获取本地母线电压（ AD3）
				*((s16 *)&gpSysData[BATT_CURR2])=m_result[4]; //分流器2电流AD4
        //*((s16 *)&gpSysData[HUMIDITY])=(m_result[5]-885)/27+43;
	       *((s16 *)&gpSysData[HUMIDITY])=(m_result[5]-1446)*0.805/0.4/33;
     
	       if( *((s16 *)&gpSysData[HUMIDITY])>100) 
					*((s16 *)&gpSysData[HUMIDITY])=99;
         else if( *((s16 *)&gpSysData[HUMIDITY])<0)
				 {
					 *((s16 *)&gpSysData[HUMIDITY])=0;
				 }

//        *((s16 *)&gpSysData[TOTAL_BATTI])=m_result[2];
//	      //if(battGroud==2)//若选择两个电池组，则把电池2电流也加到总电池电流中
//				*((s16 *)&gpSysData[TOTAL_BATTI])+=m_result[4];

//   
}


void h52c0::readI2C(u16 nAddr, u8* pDat, u16 nLen)
{
		taskENTER_CRITICAL();
	   gEprom.ReadString(nAddr, pDat,  nLen);	
	  taskEXIT_CRITICAL();
}




void h52c0::writeI2C(u16 nAddr, u8* pDat, u16 nLen)
{
		taskENTER_CRITICAL();
	   gEprom.WriteString(nAddr, pDat,  nLen);	
	  taskEXIT_CRITICAL();
}


void h52c0::readI2C2(u16 nAddr, u8* pDat, u16 nLen)
{
		taskENTER_CRITICAL();
	   gEprom1.ReadString(nAddr, pDat,  nLen);	
	  taskEXIT_CRITICAL();
}




void h52c0::writeI2C2(u16 nAddr, u8* pDat, u16 nLen)
{
		taskENTER_CRITICAL();
	   gEprom1.WriteString(nAddr, pDat,  nLen);	
	  taskEXIT_CRITICAL();
}




/*
1，先读取记录标记，若标记存在，则读取最后记录位置，若记录不存在，则以0为读录起始位置，并设置记录标记
2，设置记录信息，最大条数 _pReMax，最总条数_pReTotal 均为当前记录位置加1
3，最大条数 _pReMax 只增加到ReLen，就不再增加，并将该值写入储存器
4，返回记录信息的最后一条的位置
*/

u16 h52c0::SaveRecordInfo(u16 BaseAddr,void * pRecord,u16 ReLen)
{
	RecordInfo  *pRecInfo=(RecordInfo *)pRecord;
	u16 flag,count=0;
	  	readI2C(BaseAddr,(u8 *)&flag,2);
										if(flag!=0xA5A5)
										{   flag=0xA5A5;
												 writeI2C(BaseAddr,(u8 *)&flag,2);//作第一次记录标记
										}
										else
										{
												 readI2C(BaseAddr+2,(u8 *)&count,2);//非第一次记录，读取存储记录数
										}
	
										
							 
										        if(*(pRecInfo->_pReMax)<ReLen)
														 {
															 
					                      *(pRecInfo->_pReMax)=count+1;
															 if(*(pRecInfo->_pReMax)==ReLen)
															 {
																 savePara(pRecInfo->_pReMax);
															 }
														 }
					                  
														 *(pRecInfo->_pReTotal)=count+1;
														 
														 return count;
}


void h52c0::savePara(void *paddr)
{ u16 offset;
	u8 datatype;
	     if(paddr<m_pdata16head) return;//参数地址无效
	     if(paddr>m_pdatatail)  return;//参数地址无效
       if(paddr>=m_pdata16head)//保存双字节数据
	     {
				   datatype=2;//双字节类型
				   offset=(u32)paddr-(u32)m_pdata16head;//计算偏移量
				   writeI2C(SYS_PARA+offset,(u8 *)paddr, datatype);
				 
			 }
	     else//保单字节数据
			 {
				    datatype=1;//单字节类型
				    offset=(u32)paddr-(u32)m_pdata8head;//计算偏移量
				    writeI2C(SYS_PARA+m_lenth16+offset, (u8 *)paddr, datatype);
			 }
	
	
	
}



void h52c0::InitPara(void)
{
	u16 _flag,_len8,_len16;
	readI2C(SYS_PARA_FLAG,(u8 *)&_flag,2);
	   if(_flag!=PARA_FLAG)
		 {
			    writeI2C(SYS_PARA, (u8 *)m_pdata16head, m_lenth8+m_lenth16);
			    _flag=PARA_FLAG;
			    writeI2C(SYS_PARA_FLAG, (u8 *)&_flag, 2);
			    writeI2C(SYS_PARA_LEN8, (u8 *)&m_lenth8, 2);
			    writeI2C(SYS_PARA_LEN16, (u8 *)&m_lenth16, 2);
		 }
		 else
		 {
			   readI2C(SYS_PARA_LEN8,(u8 *)&_len8,2);//读出单字节保存长度
			   readI2C(SYS_PARA_LEN16,(u8 *)&_len16,2);//读出双字节保存长度
			  if((_len8==m_lenth8)&&(_len16==m_lenth16))//参数储存空间未发生变化
				{
			      readI2C(SYS_PARA,(u8 *)m_pdata16head,m_lenth8+m_lenth16);//加载I2C中的参数
				}
			  else//参数储存空间已发生变化
				{
					
					u16 tmplen8;
				  u16 tmplen16;
					
					if(_len16<m_lenth16)
					{tmplen16=_len16;}
					else
					{tmplen16=m_lenth16;}
					
					
					if(_len8<m_lenth8)
				  {tmplen8=_len8;}
					else
					{tmplen8=m_lenth8;}
					
					readI2C(SYS_PARA,(u8 *)m_pdata16head,tmplen16);//读取原双字节参数
					readI2C(SYS_PARA+_len16,(u8 *)m_pdata8head,tmplen8);//读取原单字节参数
					

            //双字节在前，解决单字节，奇数时增量时，单字节长度有可能不增加的问题。
            if(_len16<m_lenth16)//只处理增加的变量，减少变量不处理
						{

							  writeI2C(SYS_PARA+_len16,(u8 *)m_pdata16head+_len16,m_lenth16-_len16);//将增加变量回写到I2C	
							  writeI2C(SYS_PARA+m_lenth16,(u8 *)m_pdata8head,_len8);//将取原单字节参数写到I2C
							  writeI2C(SYS_PARA_LEN16, (u8 *)&m_lenth16, 2);
						}
						else if(_len16>m_lenth16)//处理减少变量
						{
							writeI2C(SYS_PARA_LEN16, (u8 *)&m_lenth16, 2);//回写正确参数长度
							writeI2C(SYS_PARA+m_lenth16,(u8 *)m_pdata8head,_len8);
							
							
						}

            
					  if(_len8<m_lenth8)//只处理增加的变量，减少变量不处理
						{
							 writeI2C(SYS_PARA+m_lenth16+_len8    //基地址+新双字节长+单字节原有长度
							             ,(u8 *)m_pdata16head+m_lenth16+_len8//基地址+新双字节长+单节原有长度
							                   ,m_lenth8-_len8);//将增加变量回写到I2C			
                writeI2C(SYS_PARA_LEN8, (u8 *)&m_lenth8, 2);							
						}
						else if(_len8>m_lenth8)//参数长度错误，（可能引起其它内存内间被改写，更正长度以免出错）
						{
							writeI2C(SYS_PARA_LEN8, (u8 *)&m_lenth8, 2);//回写正确参数长度
						}

						
						
				}
		 }
        for(u8 i=0;i<12;i++)//初始化告警号列表（同一类输入告警信息列表）
		 {
		     bitAlarmTypeList[gInPutAlarm[i].st_AlarmType]|=1<<(gInPutAlarm[i].st_InputNb%8);
		 
		 }
		 
		 
	 //初始化告警记录长度信息
        pgh52c0->readI2C(ALARM_DATA_FlAG,(u8 *)&_flag,2);//读取记录位置
				if(_flag==0xA5A5)
				{ 
					pgh52c0->readI2C(ALARM_DATA_LEN,(u8 *)&recordAlarmCount,2);//读取最后一条告警记录位置
			 
					//recordAlarmCount++;//加1换算成当前记录数 如位置0，有一条记录，最后位置1，有两条记录
					if(galarmRecordMax<ALARM_RECORD_LEN)
					galarmRecordMax=recordAlarmCount;
					
					
					
				}
		//初始化抄表记录长度信息	
				
    readI2C(ENERGY_DATA_FLAG,(u8 *)&_flag,2);
					if(_flag==0xA5A5)
					{
						readI2C(ENERGY_DATA_LEN,	(u8 *)&EnergyDataWriteConunt,1);//读出抄表记录指针
						//EnergyDataWriteConunt++;//加1换算成当前记录数 如位置0，有一条记录，最后位置1，有两条记录
						if(genergyDateRecordMax<ENERGY_DATE_RECORD_LEN)
					    genergyDateRecordMax=EnergyDataWriteConunt;
						
					}
					
		//初始化电池测试记录长度
				readI2C(BATT_TEST_DATA_FLAG,(u8 *)&_flag,2);			
				if(_flag==0xA5A5)
					{
						readI2C(BATT_TEST_DATA_LEN,	(u8 *)&gbattTestCount,1);//读出抄表记录指针
						//gbattTestCount++;//加1换算成当前记录数 如位置0，有一条记录，最后位置1，有两条记录
						if(gdisBattRecordMax<DIS_BATT_RECORD_LEN)
					    gdisBattRecordMax=gbattTestCount;
						
					}
					
					
					//用户电量
					 u16 *ptmp= (u16*)(&gpEnergy_100Wh[0]); 
				 ptmp[0]=bkp_data_read(BKP_DATA_11);
				 ptmp[1]=bkp_data_read(BKP_DATA_12);
	 
	    
         	ptmp= (u16*)(&gpEnergy_100Wh[1]);
	        ptmp[0]=bkp_data_read(BKP_DATA_13);
	        ptmp[1]=bkp_data_read(BKP_DATA_14);
					
			//初始序列号信息
			readI2C(SYS_INFO_FLAG,(u8 *)&_flag,2);		
			if(_flag==0xA5A5)
			{
				   	readI2C(SYS_INFO_START,gmSN,56);
			}	
      else
			{
				  _flag=0xA5A5;
				 	writeI2C(SYS_INFO_FLAG,(u8 *)&_flag,2);
				 	writeI2C(SYS_INFO_START,gmSN,56);
			
			}				
					

   //初始化光伏电能
    	//获取光伏总电能	
				*(u16*)&gTotalOcrEnergy	=bkp_data_read(BKP_DATA_16);
				*((u16*)&gTotalOcrEnergy+1)	=bkp_data_read(BKP_DATA_17);	
				
//				scrImax=50;
//        scrNmax=20;
//			u32 tmpMaxEnergy=scrImax*55*scrNmax*6;
		u32 tmpMaxEnergy=50*55*20*6;
				
			u8 tmpdata[5]={0,0,0,0,0};
							       
							 readI2C2(OCR_ENERGY+24*5+(gTimer.day-1)*5,tmpdata,5);//读日时记录   31日  保存当前月与日电量
							 gDayOcrEnergy = *(u32 *)&tmpdata[1];
			
			         if(gTimer.mon!=tmpdata[0]) gDayOcrEnergy=0;//读出来的月份不为当前月,将初始值清0
			         
			         if(gDayOcrEnergy>tmpMaxEnergy) gDayOcrEnergy=tmpMaxEnergy/2;
							
			        
			
						for(u8 i=0;i<gTimer.day;i++)
							 {
								   readI2C2(OCR_ENERGY+24*5+(i)*5,tmpdata,5);
								   if(( *(u32 *)&tmpdata[1]<tmpMaxEnergy)&&(tmpdata[0]==gTimer.mon))//且等于当前月份
								   gMonOcrEnergy	+= *(u32 *)&tmpdata[1];
								 
							 }	//获取从1号到当日的前一日的电能累加值作为月电量上电的数据	
							 					
							        
							 readI2C2(OCR_ENERGY+24*5+31*5+12*5+(gTimer.year%3)*5,(u8 *)&tmpdata,5);//读年记录  3年  保存当前年与年电量
					     gYearOcrEnergy = *(u32 *)&tmpdata[1];
							 
							 
	  GetUseEnergy();

}

s16 h52c0::GetOffSet(void * paddr)
{
	   if(paddr<m_pdata16head) return -1;//参数地址无效
	    if(paddr>m_pdatatail)  return -1;//参数地址无效
	
	      return (u32)paddr-(u32)m_pdata16head;//计算偏移量
	
}




void h52c0::SaverUserEenergy(void)
{
	 u16 *ptmp= (u16*)(&gpEnergy_100Wh[0]); 
	 bkp_data_write(BKP_DATA_11,ptmp[0]);
	 bkp_data_write(BKP_DATA_12,ptmp[1]);
	 
	    
    	ptmp= (u16*)(&gpEnergy_100Wh[1]);
	   bkp_data_write(BKP_DATA_13,ptmp[0]);
	   bkp_data_write(BKP_DATA_14,ptmp[1]);
}


 void h52c0::SaveEnergyOnTick(void)
 {
	 
	  u16 count;
	
	
	    if(gtestSaveFlag==1)//电池测试记录共10条
			{u16 flag=0;
				  gtestSaveFlag=0;

				     
				     	RecordInfo Record={ &gbattTestCount,&gdisBattRecordMax,NULL};	
							
							 count=pgh52c0->SaveRecordInfo(BATT_TEST_DATA_FLAG,&Record,DIS_BATT_RECORD_LEN);
							  
							  writeI2C(BATT_TEST_DATA_STAR +0+count*14,(u8 *)&gtestStarTimer,6);
							  writeI2C(BATT_TEST_DATA_STAR +6+count*14,(u8 *)&gtestStopTimer,6);
							  writeI2C(BATT_TEST_DATA_STAR +12+count*14,(u8 *)&pMonitor->m_saveDischarge,2);
							     count++;
							   if(count>=DIS_BATT_RECORD_LEN)
									  count=0;
							  writeI2C(BATT_TEST_DATA_LEN,(u8 *)&count,2);
							
							
			}
	
	
	
	
	
	
	
	
	
	
			if((gTimer.min==53)&&(gTimer.hour ==23))
			{
				 gGetACEnergy=1;//去获取交流电量
			}



			     if(gTimer.day==gGetEnergyDay)//抄表日电量保存
			     {
						 
						 
						 if((gTimer.min==56)&&(gTimer.hour ==23))
							{		
								saveEnergyOnSaveFlag=1;
							}
	
						 
						 if((gTimer.min==57)&&(gTimer.hour ==23))
						 {
							 
							 if(saveEnergyOnSaveFlag==1)
							 {  
								 saveEnergyOnSaveFlag=0;


								  RecordInfo Record={  &EnergyDataWriteConunt,&genergyDateRecordMax,NULL};	
							
							    count=pgh52c0->SaveRecordInfo(ENERGY_DATA_FLAG,&Record,ENERGY_DATE_RECORD_LEN);
								 
								 
												 writeI2C(ENERGY_DATA_STAR+0+50*count,(u8 *)&gTimer,6);//写入当前时间 6byte
												 writeI2C(ENERGY_DATA_STAR+6+50*count,(u8 *)&pgACmointor->st_totalenergy,4);//写入交流电能 4byte 
												 writeI2C(ENERGY_DATA_STAR+10+50*count,(u8 *)&gpEnergy_100Wh[0],8);//预留10个用户电量记录空间，目前只用两个 40byte
							
																		count++;
																		if(count>=48) //总空间占用为50*48=2400byte
																		{
																			count=0;//总共存48个月	
																		}
																	 writeI2C(ENERGY_DATA_LEN,	(u8 *)&count,2);
																
								}
																		
																
	
	
           }
				}
 
	
	

//	if((gTimer.Bits.min==58)&&(gTimer.Bits.hour ==23))
//	{		
//		saveEnergyOnSaveFlag=1;
//	}
	
	
	/*
	 if((gTimer.Bits.min==59)&&(gTimer.Bits.hour ==23))
	 {
		   if(saveEnergyOnSaveFlag==1)
			 {
				  saveEnergyOnSaveFlag=0;
				 u16 flag=0;
				 
				 readI2C2(0,(u8 *)&flag,2);
				 if(flag!=0x5A5A)
				 { 
					 flag=0x5A5A;
				   writeI2C2(ENERGY_90DAY_DATA_START,(u8 *)&flag,2);
				 }
				 
				 writeI2C2(ENERGY_90DAY_DATA+EnergyWriteConunt*48+0,(u8 *)&gTimer,4);//写入存诸时间
				 writeI2C2(ENERGY_90DAY_DATA+EnergyWriteConunt*48+4,(u8 *)&pgACmointor->st_totalenergy,4);//写入用户电量
				 writeI2C2(ENERGY_90DAY_DATA+EnergyWriteConunt*48+8,(u8 *)&gpEnergy_100Wh[0],40);
				 
				   EnergyWriteConunt++;
				 if(EnergyWriteConunt==90)  //每天存入24条，共存保存最
				 {
					 EnergyWriteConunt=0;
				 }
				 
		        writeI2C2(ENERGY_90DAY_DATA_START+2,(u8 *)&EnergyWriteConunt,2);//写入位置
         
				    
			 }
	 }
	 */
	 
	 //光伏电能统计，56分设置标志，57执行
			
		   if(gTimer.min==56)
			{		
				saveOcrEenergyFlag=1;
			}
			
			
			if(gTimer.min==57)
			{
				  if(saveOcrEenergyFlag==1)
					{
						  saveOcrEenergyFlag=0;
						 u8 tmpdata[5];  //0：存放 年/月/日 1~4存放电量
						
						
						if((gTimer.hour==12)||(gTimer.hour==16)||(gTimer.hour==23))//每天的12时，16时，及23时保存电能数据
						{
							       tmpdata[0]=gTimer.mon;
							        *(u32 *)&tmpdata[1]=gDayOcrEnergy;
							 writeI2C2(OCR_ENERGY+24*5+(gTimer.day-1)*5,tmpdata,5);//写入日时记录   31日  保存当前月与日电量
								
							
							        tmpdata[0]=gTimer.year-2000;
							        *(u32 *)&tmpdata[1]=gMonOcrEnergy;
							 writeI2C2(OCR_ENERGY+24*5+31*5+(gTimer.mon-1)*5,tmpdata,5);//写入月记录   12年    保存当前年与月电量
							
							
							        tmpdata[0]=gTimer.year-2000;
							        *(u32 *)&tmpdata[1]=gYearOcrEnergy;
							 writeI2C2(OCR_ENERGY+24*5+31*5+12*5+(gTimer.year%3)*5,(u8 *)&tmpdata,5);//写入年记录  3年  保存当前年与年电量
						}
	
					}
		
			}
			
			
//光伏电能清零		
		if((gTimer.hour==23)&&(gTimer.min==59))  //59分设标志，0点执行
		{
			saveOcrEenergyClrFlag=1;//设置清除记录标志
		}
		

			  
			
			if(gTimer.hour==0)//0时
			{
				if(saveOcrEenergyClrFlag==1)//保证0时只写入一次，防止重复执行写入操作
		   {

					saveOcrEenergyClrFlag=0;
					
					u8 tmpdata[5];  //0：存放 年/月/日 1~4存放电量
					if(gTimer.min==0)//0分
					{
							if(gTimer.sec==0)//0秒
							{
									 
										gDayOcrEnergy=0;//日清零
										 tmpdata[0]=gTimer.mon;
										*(u32 *)&tmpdata[1]=gDayOcrEnergy;
									 writeI2C2(OCR_ENERGY+24*5+(gTimer.day-1)*5,tmpdata,5);//写入日时记录   31日  保存当前月与日电量
								
								 if(gTimer.day==1) 
								 {  gMonOcrEnergy=0;//月清零
									 
										 tmpdata[0]=gTimer.year-2000;
										 *(u32 *)&tmpdata[1]=gMonOcrEnergy;
										 writeI2C2(OCR_ENERGY+24*5+31*5+(gTimer.mon-1)*5,tmpdata,5);//写入月记录   12年    保存当前年与月电量
									 
										if(gTimer.mon==1)
										{ 
											 gYearOcrEnergy=0;//年清零
											 tmpdata[0]=gTimer.year-2000;
											 *(u32 *)&tmpdata[1]=gYearOcrEnergy;
											 writeI2C2(OCR_ENERGY+24*5+31*5+12*5+(gTimer.year%3)*5,(u8 *)&tmpdata,5);//写入年记录  3年  保存当前年与年电量
										}
								 }
									
							}
					}
				}
			}			
	 
 }

