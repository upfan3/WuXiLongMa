#include "globalval.h"
//#include "ydt1363.h"
#include "cydt1363.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
//const u8 strDevice[]="H52C0\0";

#define FONT_DATA_BASE 0x08040000

#define INVERT_ADDR 0x1B   //逆变器地址
u16 invModbusData[60];     //逆变器Modbus传输数据
u16 invDiData[10];   	     // 逆变器DI状态
u8 gInvWarnFlag = 0;    // 逆变器告警汇总: 任一逆变器告警=1, 全部恢复=0


extern u16 FONT_LEN;//读取汉字长度

extern u32 ASC2_1206;//ASCII字模起始位置 固定为偏地址后8个字节
extern u32 FONT_1206;//汉字模起始位置 //总共95个ascii码，每个占9个字节 再加上8字节信息码
extern u32 FONT_TXT;//起始位置第4个字节，指定了汉字内码的偏移地址
extern u8 send1363buf[2048];



const char updatahead[]="MNC-EN";
const char CurrVer[]="0.0";
const char updataOK[]="{\"reply\":\"OK\"}";
const char updataErr[]="{\"reply\":\"ERROR\",\"type\":";
const char updataCRCErr[]="\"CheckSum Error\"}";
const char updataLen[]="\"Length Error\"}";
const char updataPacketErr[]="\"Current Packet Error\"}";
const char updataCmdErr[]="\"Command Error\"}";

// 逆变器协议只支持功能码03（读数据）
const u8 InverterCmdPoing[][5] = 
{
    {0x03, 0x00, 0x00, 0x00, 0x08},  // GET_INV_AI_DATA: 读取寄存器0~7，共8个模拟量
    {0x03, 0x00, 0x08, 0x00, 0x01},  // GET_INV_DI_DATA: 读取寄存器8，1个开关量
    {0x03, 0x13, 0x88, 0x00, 0x02},  // GET_INV_VERSION: 读取寄存器5000~5001，共2个版本号
};



u8 isTieta=0;
u8 UpdateFlag=0;
u16 PackNum;
u16 packlen=0;
u8 upDataErrCount=0;
u8 isUnlockFlash=0;
u8 isUpDataTimeOut=10;

u8 *strDatatype=NULL;
u8 *strVer=NULL;
u8 *strCmd=NULL;

u8 usart3ConnetTimeOut=0;
u8 Next_flag=0;
u8 tmpSend[8];  // 用于发送逆变器命令的缓冲区，长度8字节

u32 updataflashaddr;
s8 getInfodata(u8 *str)
{  u8 *tmphead=NULL;
	   tmphead = (u8 *)strstr((const char *)str,"H52C0");
	  if(tmphead==NULL) return -1;//不是本监控型号
      tmphead = (u8 *)strstr((const char *)str,"Data_Type");

	                    strtok(( char *)tmphead ,":\"");//Data_Type
	  strDatatype=(u8 *)strtok(NULL ,":\", ");////Data_Type内容
	                    strtok(NULL ,":\", ");//Ver
	       strVer=(u8 *)strtok(NULL ,":\", ");//Ver内容
	                    strtok(NULL ,":\", ");//Command
	       strCmd=(u8 *)strtok(NULL ,":\", ");//Command内容
	
	      return 0;
	
}
	
s8 CheckCrc16(u8 *addr,u32 num,u8 *pcrc)
{
	unsigned short CRC_Temp = 0xFFFF; 
    u8 i;
    //u16 num=1043;
    
    while (num--) 
    {
      CRC_Temp ^= *addr++; 
      for (i = 0; i < 8; i++) 
      { 
          if (CRC_Temp & 1) 
          { 
              CRC_Temp >>= 1; 
              CRC_Temp ^= 0xA001; 
          } 
          else
          { 
              CRC_Temp >>= 1; 
          } 
       } 
     } 
    
		 if(CRC_Temp==*((u16 *)pcrc))
		 {
			   return 0;
			 
		 }
		 else
		 {
			   *((u16 *)pcrc)=CRC_Temp;
			   return -1;
		 }
 
		 
		 
		 
		 

}

void SaveDataToFlash(u16 num,u8 *pdata)
{ 
	 
	   //fmc_unlock();
	if(updataflashaddr>=0x8080000)//超过512K
	{
	   if((num-1)%4==0)//每4K擦除一次
	   {
			  fmc_page_erase(updataflashaddr+((num-1)*1024));
		 }
	}
	else 
	{
		  if((num-1)%2==0)//每2K擦除一次
	   {
			  fmc_page_erase(updataflashaddr+((num-1)*1024));
		 }
	}
		 
		 for( u16 i=0;i<256;i++)
		 {
			 fmc_word_program((updataflashaddr+((num-1)*1024)+i*4),*((u32 *)pdata+i));
		 }
		 
	
}


u8 * ReplyUpData(u8 cmd, u8* asw,u16 * _plen)
{ u8 *psend=NULL,tt_size,_lenth,tt_size1=0;
	   *_plen=0;
	     if(asw==NULL)//返回0K
			 {
				  if((cmd==UPDATE_INIT)||(cmd==UPDATE_DOING))
					{tt_size=strlen(updataOK);
						_lenth=19+tt_size+3;
//				    psend=(u8*)pvPortMalloc(_lenth);//获取空间					
//						if(psend==NULL) return 0;
						psend=send1363buf;//数据发送缓冲
					 memset(psend,0,_lenth);	//清零
					 memcpy(psend,updatahead,6);//写入头
					 memcpy(&psend[19],updataOK,tt_size);//回复 "reply":"Ok"
						
						
					}
				 
			 }
			 else//返回Error
			 {
				 
				   tt_size=strlen(updataErr);
				   tt_size1=strlen((const char *)asw);
						_lenth=19+tt_size+tt_size1+3;
//				   psend=(u8*)pvPortMalloc(_lenth);//获取空间
//				   if(psend==NULL) return 0;
				   psend=send1363buf;//数据发送缓冲
					 memset(psend,0,_lenth);	//清零
					 memcpy(psend,updatahead,6);//写入头
					 memcpy(&psend[19],updataErr,tt_size);//回复 "reply":"ERROR"
				   strcat((char *)&psend[19],(const char *)asw);//写入错误类型
				 
				 
				 
				 
			 }
	
	
	
	    *((u16*)&psend[6])=1;//填充版本号
				psend[8]=cmd;//命令
			*((u16*)&psend[9])=_lenth;//长度
			  CheckCrc16(psend,_lenth-3,&psend[19+tt_size+tt_size1]);//设算校验和，_lenth-3扣除两字节CRC及0D，校验和数据回写到&psend[19+tt_size+tt_size1]
		  *((u16*)&psend[_lenth-1])=0x0D;
	    *_plen=_lenth;//数据长度
			 return psend;
}






void ErrEscUpData(void)
{
	
	if(UpdateFlag>0)
	{
	   if(isUnlockFlash==1)
		{
				fmc_lock();//上锁flash
		}


		UpdateFlag=0;
	}
}




u8 * UpDateFlash(u8 *pdat,u16 * _plen,u8 ch)
{
	u8 *psend=NULL;
	UpDateInfo *upInfo;
	upInfo=(UpDateInfo *)&pdat[7];//由于字节对齐，要取命令字段的前一个字节

	isUpDataTimeOut=10;//升级通信超时
	if(upInfo->upcmd==UPDATE_INIT)//dat的内存空间由外部函数释放
	{
		u8 *pdata=&pdat[19];

		   if(getInfodata(pdata)==-1)return 0;//型号不对结束升级
		
			 if(strDatatype==NULL) return 0;//无效类型结束升级
		   if(strcmp((const char *)strDatatype,"Code")==0)
			 {
				 updataflashaddr=0x8080000;//程序备份空间
			 }
			 else if(strcmp((const char *)strDatatype,"HTML")==0)
			 {
				 updataflashaddr=0x8045000;//网页空间
			 }
		    else if(strcmp((const char *)strDatatype,"Font")==0)
			 {
				 updataflashaddr=0x8040000;//字库空间,若20K
			 }
			 else
			 {
				  return 0;//无效类型结束升级
			 }
			if(strVer==NULL) return 0;//无效版本号结束升级
			 
      if(strcmp((const char *)strVer,CurrVer)<=0)	return 0;	//若升级版本少于等于当前版本，结束本次升级
			 
				if(strCmd==NULL) return 0;   //无效命令号结束升级 
			 if(strcmp((const char *)strCmd,"Upgrade")==0)
			 {
				      UpdateFlag=ch;//1;//将通信设置为升级模式（数字节结束一帧），非升级模式为0D结束一帧


						  packlen=1046;//设置接收包长为1046
				     psend= ReplyUpData(UPDATE_INIT, NULL, _plen);//回复 "reply":"Ok"
				      upDataErrCount=0;//超时清零
				      PackNum=1;//数据包序号初始化
				     fmc_unlock();//解锁flash
			
				 
				     
			 }	
       else
			 {
				 
				      
				       psend= ReplyUpData(UPDATE_INIT, (u8 *)updataCmdErr, _plen);//类型,校验错误 回复 "reply":"ERROR","Command Error"
				    //无效命令号结束升级 
			 }				 
				 
			 
		
		
		
		
		
	}
	else if((upInfo->upcmd==UPDATE_START)&&(UpdateFlag>0))
	{
	}
	else if((upInfo->upcmd==UPDATE_DOING)&&(UpdateFlag>0))
	{
		
		    if(CheckCrc16(&pdat[19],1024,&pdat[1043])==0)//升级帧每帧长度为1045
				{
					
					    if(PackNum==upInfo->cpcount)//目标包正确
							{
								   
								   SaveDataToFlash(PackNum,&pdat[19]);
                    isUnlockFlash=1;//已经开始升级，已解锁flash,并擦除改写部分flash
								    psend= ReplyUpData(UPDATE_DOING, NULL, _plen);//回复 "reply":"Ok"
								    upDataErrCount=0;//超时清零
								 
										if(upInfo->tpcount==PackNum)//若当前包为最后一包，更改接收包长为22
										{
											 packlen=22;//校验包长为22
										}	
								    PackNum++;
							}
							else//目标包不正确
							{
                     upDataErrCount++;
								    if(upDataErrCount>10)//错误数超限
										{
											     ErrEscUpData();
											     psend[0]='\0';
													
										}
										else//未超限，则正常返回
										{
								       psend=     ReplyUpData(UPDATE_DOING, (u8 *)updataPacketErr, _plen);//类型,校验错误 回复 "reply":"ERROR","Current Packet Error"
										}
							}
					
					
				}
				else
				{
                     upDataErrCount++;
								    if(upDataErrCount>10)//错误数超限
										{
											    ErrEscUpData();
											    psend[0]='\0';
													
										}
										else//未超限，则正常返回
										{
					            psend=  ReplyUpData(UPDATE_INIT, (u8 *)updataCRCErr, _plen);//类型,校验错误 回复 "reply":"ERROR","CheckSum Error"
										}
				}
		
	}
	else if((upInfo->upcmd==UPDATE_STOP)&&(UpdateFlag>0))
	{
		if((PackNum-1)==upInfo->tpcount)//目标总包数正确  (（PackNum-1）:因为最后一包PackNum多加一）
				{
					   
					 if(CheckCrc16((u8 *)updataflashaddr,(PackNum-1)*1024,&pdat[19])==0)//升级帧每帧长度为1045
					 {
					    fmc_lock();//上锁flash

						 UpdateFlag=0;
						 if(updataflashaddr==0x8080000)//执行区的升级才重启
						 {
						    bkp_data_write(BKP_DATA_20,0x5A5A);//在备份寄存，设置标志位
								bkp_data_write(BKP_DATA_21,upInfo->tpcount);//在备份寄存器，保存总包数  
							 SoftReset();//重启CPU
						 }
						 else if(updataflashaddr==0x8040000)//字库
						 {
							//#define FONT_DATA_BASE 0x08040000
									FONT_LEN=*(u16 *)FONT_DATA_BASE;//读取汉字长度

									ASC2_1206=FONT_DATA_BASE+8;//ASCII字模起始位置 固定为偏地址后8个字节
									FONT_1206=FONT_DATA_BASE+8+95*9;//汉字模起始位置 //总共95个ascii码，每个占9个字节 再加上8字节信息码
									FONT_TXT=FONT_DATA_BASE+(*((u16 *)FONT_DATA_BASE+3));//起始位置第4个字节，指定了汉字内码的偏移地址
							 
						 }

					 }
				}
				
		
	}
	else if(upInfo->upcmd==UPDATE_ERR)
	{
            
		                upDataErrCount++;
								    if(upDataErrCount>10)//错误数超限
										{
											    ErrEscUpData();
											     psend[0]='\0';
													
										}//未超时，则正常返回错误
										else
										{
		                     psend= ReplyUpData(UPDATE_INIT, (u8 *)updataLen, _plen);//类型,长度错误   回复 "reply":"ERROR","Length Error"
										}

		
	}
	
	return psend;
}


void * DuleWithData(u8 *pdat,u16 *plen)
{

	u8 *psend;
	
	if(UpdateFlag==1)
	{
		psend= UpDateFlash(pdat,plen,1);
		return psend;
		
	}	
	else if(pdat[0]==0x7E)
	{
		if(com1363.Get1363Data(pdat)==0)
			return com1363.m_senddata;//返回错误信息(长度或校验错误）
		com1363.DuleWith1363Data();
		  return com1363.m_senddata;//返回打包信息
	}
	else if((pdat[0]=='M')&&(pdat[1]=='N')&&(pdat[2]=='C')&&(pdat[3]=='-')&&(pdat[4]=='E')&&(pdat[5]=='N'))
	{
		if(UpdateFlag==0)//未执行升级时才执行
		{
			psend=UpDateFlash(pdat,plen,1);
			return psend;
		}
		else
		{
				psend[0]='\0';//使数据长度为0
				return psend;
		}
	}
	else
		{
			psend= ModbusDulewithData(pdat, plen);
			return psend;
		}

	return 0;
}

static u8 hextobcd(u8 val)
{
    val=val%100;
    return (val/10*16+val%10);
}
static u8 bcdtohex(u8 val)
{
    return val/16*10+val%16;
}



void * DuleWithBranch(u8 *pdat,u8 *psend)
{
	u8 sum=0;
	for(u8 i=1;i<12;i++)
	{
		  sum+=pdat[i];
	}
	
	 sum=hextobcd(sum);
	
	
	if(sum==pdat[12])
	{
		
		    gDCdistribution.pst_I[0]=(bcdtohex(pdat[4])*100)+bcdtohex(pdat[5]);
		    gDCdistribution.pst_I[1]=(bcdtohex(pdat[6])*100)+bcdtohex(pdat[7]);
		    gDCdistribution.pst_I[2]=(bcdtohex(pdat[8])*100)+bcdtohex(pdat[9]);
		    gDCdistribution.pst_I[3]=(bcdtohex(pdat[10])*100)+bcdtohex(pdat[11]);
		
		    usart3ConnetTimeOut=5;//重置超时计数
		 
	}
	
	
	return NULL;
	
}
u32 Ws[4]={0,0,0,0};//mW
u16 mWs[4]={0,0,0,0};//保存上一计算周期的mWS电能
void reSetBranch(void)
{ static u16 count=0;
	 if(usart3ConnetTimeOut==1)
	 {
		    gDCdistribution.pst_I[0]=0;
		    gDCdistribution.pst_I[1]=0;
		    gDCdistribution.pst_I[2]=0;
		    gDCdistribution.pst_I[3]=0;
		 
		    count=0;
	 }
	 else if(usart3ConnetTimeOut>1)//电流检测板在线，计算电能
	 {
		      for(u8 i=0;i<4;i++)
		   {
				    Ws[i]+=((*((s16 *)&gpSysData[DCVOLTAGE]))*gDCdistribution.pst_I[i])/1000;   
				    mWs[i]+=((*((s16 *)&gpSysData[DCVOLTAGE]))*gDCdistribution.pst_I[i])%1000;

				 
				    Ws[i]+=mWs[i]/1000;
				    mWs[i]=mWs[i]%1000;
				 
				 
				    gDCdistribution.pst_enerqy[i]+=Ws[i]/360000;//单位取0.1KWH  100WH
				    Ws[i]=Ws[i]%360000;
				 
				 
		   }
			 
			 
			 count++;
			 if(count>=360)//每6分钟保全一次电量数据
			 {     count=0;
				    u16 tmpCRC=0;
				    u16 *ptmp= (u16*)(&gDCdistribution.pst_enerqy[0]);
				    CheckCrc16((u8 *)ptmp,16,(u8 *)&tmpCRC);
				 
				    pgh52c0->writeI2C(USE_ENERGY_CRC,(u8 *)&tmpCRC,2);
				    pgh52c0->writeI2C(USE_ENERGY_DATA,(u8 *)ptmp,16);		
				 
				   
				 
				 
			 }
			 
			 
			 
			 
	 }
}

void GetUseEnergy(void)
{
	    u16 tmpCRC=0;
	    u16 *ptmp= (u16*)(&gDCdistribution.pst_enerqy[0]);
	 
	

	    pgh52c0->readI2C(USE_ENERGY_CRC,(u8 *)&tmpCRC,2);
	    pgh52c0->readI2C(USE_ENERGY_DATA,(u8 *)ptmp,16);
	
	    if( CheckCrc16((u8 *)ptmp,16,(u8 *)&tmpCRC)==-1) //校验失败
			{
				    for(u8 i=0; i<4 ;i++)
						{
							 gDCdistribution.pst_enerqy[i] = 0;
						} 
			}
	
	
	
}

void *DuleWithInverter(u8 *pdat, u16 *plen)
{
    u8 slaveAddr = pdat[0];      // 从机地址
    u8 funcCode  = pdat[1];      // 功能码 (应为0x03)
    u8 byteCount = pdat[2];      // 字节数 COUNT

    // 数据起始索引 (跳过地址、功能码、字节数)
    u8 dataStartIndex = 3;       // 第一个数据从pdat[3]开始
    u8 Data_i = 0;
    u16 Inverter_buf[8];         // 存放解析出的16位寄存器值

    // 解析数据：将字节数组转换为16位寄存器值
    for(u8 i = 0; i < (byteCount / 2); i++)
    {
        Inverter_buf[Data_i] = (pdat[dataStartIndex + (i * 2)] << 8) | pdat[dataStartIndex + (i * 2) + 1];
        Data_i++;
    }
    Data_i = 0;

    // 根据Next_flag解析不同的寄存器组
    if(Next_flag == GET_INV_AI_DATA)  // 读取模拟量 (寄存器0~7)
    {
        inv.Vdc_in    = Inverter_buf[0];  // 直流输入电压 (0.1V) 
        inv.Vac_in    = Inverter_buf[1];  // 交流输入电压 (0.1V)
        inv.Freq_in   = Inverter_buf[2];  // 交流输入频率 (0.1Hz)
        inv.Vac_out   = Inverter_buf[3];  // 交流输出电压 (0.1V)
        inv.Iac_out   = Inverter_buf[4];  // 交流输出电流 (0.1A)
        inv.P_out     = Inverter_buf[5];  // 输出功率 (0.1KW)
        inv.Load_rate = Inverter_buf[6];  // 输出负载率 (0.1%)
        inv.Temp      = Inverter_buf[7];  // 内部散热器温度 (0.1℃)
    }	
    else if(Next_flag == GET_INV_DI_DATA)  // 读取开关量状态 (寄存器8)
    {
        inv.DI_status = Inverter_buf[0];  // 16位开关量状态

        // 解析各个状态位
        inv.PowerSupplyMode = (inv.DI_status >> 0) & 0x01;  // bit0: 主供方式
        inv.WorkState       = (inv.DI_status >> 1) & 0x01;  // bit1: 工作状态
        inv.LoadState       = (inv.DI_status >> 2) & 0x01;  // bit2: 负载状态
        inv.Alarm_AC_Over   = (inv.DI_status >> 3) & 0x01;  // bit3: 交流输入过高告警
        inv.Alarm_AC_Low    = (inv.DI_status >> 4) & 0x01;  // bit4: 交流输入过低告警
        inv.Alarm_DC_Over   = (inv.DI_status >> 5) & 0x01;  // bit5: 直流输入过高告警
        inv.Alarm_DC_Low    = (inv.DI_status >> 6) & 0x01;  // bit6: 直流输入过低告警
        inv.Inv_State       = (inv.DI_status >> 7) & 0x01;  // bit7: 逆变器状态
        inv.Inv_RunState    = (inv.DI_status >> 8) & 0x01;  // bit8: 逆变运行状态
        inv.Alarm_Temp      = (inv.DI_status >> 9) & 0x01;  // bit9: 温度告警
    }
    else if(Next_flag == GET_INV_VERSION)  // 读取版本号 (寄存器5000~5001)
    {
        inv.VersionHigh = Inverter_buf[0];  // 高位版本
        inv.VersionHigh  = Inverter_buf[1];  // 低位版本
    }
		u8 idx = slaveAddr - 0x01-0x1A;   // 从站地址01~0A → 台号0~9（1#~10#）
		if(idx < 10)
		{
				PackInvData(idx, &inv);  // 把当前这台的6个量写入对应位置
				PackInvDi(idx, &inv);
		}

		
    return NULL;
}


// 发送逆变器读取命令
// addr: 逆变器地址 (0x0 ~ 0x0F)
// cmd: 命令索引 (对应InverterCmdPoing数组)
void GetInverterCmd(u8 addr, u8 cmd)
{
    u16 tmp_crc = 0;

    // 构建Modbus RTU帧
    // 帧格式: [地址][功能码][起始地址高][起始地址低][数据个数高][数据个数低][CRC低][CRC高]
    tmpSend[0] = addr;                    // 逆变器地址
    tmpSend[1] = InverterCmdPoing[cmd][0]; // 功能码 (0x03)
    tmpSend[2] = InverterCmdPoing[cmd][1]; // 起始地址高字节
    tmpSend[3] = InverterCmdPoing[cmd][2]; // 起始地址低字节
    tmpSend[4] = InverterCmdPoing[cmd][3]; // 数据个数高字节
    tmpSend[5] = InverterCmdPoing[cmd][4]; // 数据个数低字节

    // 计算CRC校验 (对前6个字节)
    tmp_crc = count_CRC(tmpSend, 6);
    tmpSend[6] = tmp_crc & 0x00ff;        // CRC低字节 (低位在前)
    tmpSend[7] = tmp_crc >> 8;            // CRC高字节 (高位在后)

    // 发送8字节的Modbus RTU命令
    pusart3->SendDataEx(tmpSend, 8);
}

// 逆变器数据轮询函数
void InvCmdPolling(void)
{
    static s8 addr = 0;   // 当前轮询的逆变器地址
    static s8 cmd = 0;    // 当前轮询的命令索引

    // 处理轮询命令
    // 发送读取命令，根据Next_flag解析不同寄存器组的数据
    GetInverterCmd(INVERT_ADDR, cmd);
    Next_flag = cmd;  // 将命令索引作为Next_flag，用于解析函数判断

		cmd++;
		if(cmd >= sizeof(InverterCmdPoing) / sizeof(InverterCmdPoing[0]))
		{
				cmd = 0;
		}
    
}

u16 Inv_ReadReg(u16 regAddr)
{
    if (regAddr == MB_INV_WAR)
    {
        return inv.DI_status;
    }
    else if (regAddr >= MB_INV_AI_START && regAddr <= MB_INV_AI_END)
    {
        switch (regAddr - MB_INV_AI_START)  // offset 0~7
        {
            case 0:  return inv.Vdc_in;
            case 1:  return inv.Vac_in;
            case 2:  return inv.Freq_in;
            case 3:  return inv.Vac_out;
            case 4:  return inv.Iac_out;
            case 5:  return inv.P_out;
            case 6:  return inv.Load_rate;
            case 7:  return inv.Temp;
            default: return 0;
        }
    }
    return 0;
}

void PackInvData(u16 idx, const Inverter_t *pInv)
{
    if(idx >= 10) return;
    u16 *p = &invModbusData[idx * 6];       // 1#=0, 2#=6, ... 10#=54
    p[0] = pInv->Vac_out;   // 交流输出电压
    p[1] = pInv->Iac_out;   // 交流输出电流
    p[2] = pInv->P_out;     // 输出功率
    p[3] = pInv->Vdc_in;    // 直流输入电压
		p[4] = pInv->Freq_in;   // 输入频率
    p[5] = pInv->Temp;      // 内部散热器温度

}

void PackInvDi(u16 idx, const Inverter_t *pInv)
{
    if(idx >= 10) return;
    invDiData[idx] = (u16)((pInv->DI_status & 0x03FF) << 5);   // 每台只存16位告警字
}

void SetInvWarning(void)
{
    // 逆变器告警: 位定义对应 Inverter_t 解析出的状态位
    #define INV_DC_LOW_BIT     0x0001   // inv.Alarm_DC_Low  直流输入过低
    #define INV_DC_OVER_BIT    0x0002   // inv.Alarm_DC_Over 直流输入过高
    #define INV_STATE_BIT      0x0004   // inv.Inv_State     逆变器告警
    #define INV_TEMP_BIT       0x0008   // inv.Alarm_Temp    温度高

    AlarmType WarnType[4]={ INV, INV, INV, INV };
    AlarmBehavior Behavior[4]={ LOW_VOLT, INPUT_HIGH, UNNOMAL, TEMP_UNNOMAL };
    u32 WarnCode[4]={ INV_DC_LOW_BIT, INV_DC_OVER_BIT, INV_STATE_BIT, INV_TEMP_BIT };

    // 当前逆变器告警状态位
    u32 InvWarning = 0;
    if(inv.Alarm_DC_Low)  InvWarning |= INV_DC_LOW_BIT;
    if(inv.Alarm_DC_Over) InvWarning |= INV_DC_OVER_BIT;
    if(inv.Inv_State)     InvWarning |= INV_STATE_BIT;
    if(inv.Alarm_Temp)    InvWarning |= INV_TEMP_BIT;

    // 上次状态（边沿检测），与电池 prBattWarning 同角色
    static u32 prInvWarning = 0;

    for(u8 j=0;j<4;j++)
    {
        // 上次无该告警 → 本次有 → 上报
        if((prInvWarning & WarnCode[j]) == 0)
        {
            if((InvWarning & WarnCode[j]) == WarnCode[j])
            {
                addAlarm(WarnType[j], 0, Behavior[j]);
                prInvWarning |= WarnCode[j];
            }
        }
        // 上次有该告警 → 本次无 → 消除
        else
        {
            if((InvWarning & WarnCode[j]) == 0)
            {
                minusAlarm(WarnType[j], 0, Behavior[j]);
                prInvWarning &= ~WarnCode[j];
            }
        }
    }
		    // 汇总: 任一逆变器告警生效中
    gInvWarnFlag = (prInvWarning != 0) ? 1 : 0;

		
}


