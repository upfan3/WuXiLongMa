#include "battery.h"
#include "globalval.h"

#define  BATT_ONLINE_DELAT 90

#define BATTCOMM_SOI 0x7E
#define BATTCOMM_EOI 0x0D
#define BATTCOMM_VER 0x20
#define BATT_MAX_NUM LI_BATTERY_NUM
#define BATTERY_START_ADDR 1
#define SINGLE_HEX_FRAME_LENGTH 400   //原来64

//u8 battMap[LI_BATTERY_NUM];
u8 onlineNum=6,checkflag=1,pronlineNum=4;
u8 battID[2]={0,onlineNum};//电池模块数列表   0:第n个电池   1:总锂电模块数
u8 recvBattCount[2]={0,0};


u32 totalBattdisCap = 0;
u32 prtotalBattdisCap = 0;
s16 totalBattI = 0;  //0.1A
u32 totalSOC = 10000;
u32 totalSOH = 0;

BattCapacity gbattCap;
BattCapacity *pbattCap=&gbattCap;


BattCapacity::BattCapacity()
{
}

/**************************************************************************************
	1.函数：Init
	2.功能：初始化成员变员
	3.变量说明：
	4.返回值：代表当前状态+异常
****************************************************************************************/


void BattCapacity::Init()
{


SOC = 10000;					//电池剩余容量 0.01%
LastChargeState = 0;
reSetCap=0;
TotalDisChagerTime=0;	
LastDisChagerTime=0;
BattCurrentLast = 0;	//上一轮容量计算时的电池电流 0.1A
	
u16 tmpCap,tmpCap2;	
	tmpCap=bkp_data_read(BKP_DATA_0 );
	tmpCap2=bkp_data_read(BKP_DATA_1 );
	tmpCap2=~tmpCap2;
	
	if((tmpCap == tmpCap2)&&(tmpCap<=10000))
  {
		 Capacity =(int64_t)gSetBattC*3600; //注为计算百分比方便少乘
		 CapacityNow =(int64_t)tmpCap*Capacity;
	}
	else
	{//Capacity =(int64_t)gSetBattC *10*3600*1000 ;//gSetBattC Ah= gSetBattC *10(0.1Ah) = gSetBattC * 10 *3600 (0.1As) = gSetBattC * 10 *3600 *1000 (0.1Ams)
      Capacity =(int64_t)gSetBattC*3600; //注为计算百分比方便少乘10000
		  CapacityNow = Capacity*10000;		//算法属性：当前保有电量 (0.1Ams) 
	}
	


TimeStamp1 = 0;	//时间属性：时间戳，单位：ms
IntervalTime = 0;	//时间属性：记录主控函数被调用时间间隔，单位：ms
}


BattCapacity::~BattCapacity()
{
}

void BattCapacity::SaveSOC(u16 tmpSOC)
{

	bkp_data_write(BKP_DATA_0,tmpSOC);//在备份寄存，设置标志位
	bkp_data_write(BKP_DATA_1,~tmpSOC);//在备份寄存器，保存总包数  
	
}

/**************************************************************************************
	1.函数：Control
	2.功能：主控制函数，供系统定时/不定时访问
	3.变量说明：
	4.返回值：代表当前状态+异常
****************************************************************************************/
char BattCapacity::Update(u16 DCVolt, s16 BatCurr, u32 TimeStamp)
{
	u8 CurrChargeState;
	
  if(	reSetCap==1)
	{  
		  reSetCap=0;
		 //Capacity =(int64_t)gSetBattC *10*3600*1000 ;//gSetBattC Ah= gSetBattC *10(0.1Ah) = gSetBattC * 10 *3600 (0.1As) = gSetBattC * 10 *3600 *1000 (0.1Ams)
		 Capacity =(int64_t)gSetBattC*3600; //注为计算百分比方便少乘10000
     CapacityNow = Capacity *10000;		//算法属性：当前保有电量 (0.1Ams)
	}
  	
	if (TimeStamp >= TimeStamp1)
	{
		IntervalTime = TimeStamp - TimeStamp1;	//读取时间戳
		TimeStamp1 = TimeStamp;
	}
	else//处理计数器溢出
	{
	
		 IntervalTime = 0xFFFFFFFF- TimeStamp1+TimeStamp+1;
		 TimeStamp1 = TimeStamp;
	}
	
	   CapacityNow +=(s32) ((BatCurr + BattCurrentLast) / 2 * IntervalTime);
			if(CapacityNow<0) CapacityNow=0;
	    if((CapacityNow/10000)>Capacity) CapacityNow=Capacity*10000;
	    //SaveCapacity();
			//SOC = CapacityNow/(Capacity/10000);
       SOC = CapacityNow/Capacity;//Capacity少乘10000
	     SaveSOC(SOC);
	  if(BatCurr>0)
		{CurrChargeState=BATT_IN;}//充电状态
	  else
		{CurrChargeState=BATT_OUT;}//放电状态
	  
           if(CurrChargeState==BATT_OUT)//当前为放电状态
					 {						
								LastDisChagerTime+=IntervalTime;//单位为ms，累加单次放电时长
					 }
					 else if(CurrChargeState==BATT_IN)//当前为充电状态
					 {
						    if(LastChargeState==BATT_OUT)//上一统计为充电状态
								{
									if(LastDisChagerTime>=300000)//若上次放电时长大于等于5分钟
									{ 
									  TotalDisChagerTime+=LastDisChagerTime;//累加总放电时长
									}
									   LastDisChagerTime=0;
								}
					 }
					 
	         
	  BattCurrentLast=BatCurr;
		LastChargeState=CurrChargeState;


}


/*******************普通锂电***************************/

void BattCapacity::ClearTotatleDisChagerTime(void)
{
	   LastDisChagerTime=0;
	   TotalDisChagerTime=0;
}

void BattCapacity::ReSetCap(void)
{
	  reSetCap=1;
	  ClearTotatleDisChagerTime();
}


//计算ydt1363校验码
u16 CalChecksum(u8* asciiData, u16 dataLength) 
{
    u16 sum = 0;
    
    // 遍历每个十六进制字节 跳过SOI
    for (u16 i = 0; i < dataLength; i++) 
		{        
        sum += asciiData[i];	// ASCII字符累加
    }
    // 取反加1
    sum = ~sum + 1;
    
    return sum;
}

u8 AsciiToHex(u8 c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0;
}

static bool IsValidHexAscii(u8 c)
{
    return ((c >= '0' && c <= '9') || 
            (c >= 'A' && c <= 'F') || 
            (c >= 'a' && c <= 'f'));
}

u8 AsciiToByte(u8 high, u8 low)
{
    return (AsciiToHex(high) << 4) | AsciiToHex(low);
}

//将两字节数据交换高低字节
u16 swapTwoBytes(u16 value) 
{
    // 将低字节移到高字节位置，将高字节移到低字节位置
    return ((value & 0xFF) << 8) | ((value & 0xFF00) >> 8);
}

//计算ydt1363长度校验
u16 CalLength(u16 lenId)
{
    // 初始化总和为 0
    u8 sum = 0;
    // 提取 LENID 的每 4 位并相加
    for (u8 i = 0; i < 16; i += 4) {
        sum += (lenId >> i) & 0x0F;
    }
    // 计算模 16 的余数
    u8 remainder = sum % 16;
    // 对余数取反加 1
    u8 result = ~remainder + 1;
    // 组合 LCHKSUM 和 LENID 得到 LENGTH
    u16 length = (result << 12) | lenId;

    return length;
}

//HEX数据帧转为ASCII
void HexFrameToAscii(u8 *frame, u8 hexValue, u8* startPos) 
{
    u8 i = 2;
    u8 tmp;
		u8* output = &frame[*startPos];
    while (i--) {
        tmp = (hexValue >> (4 * i)) & 0x0F; // 提取高4位或低4位
        if (tmp < 10) {
            *output = tmp + '0'; // ASCII码0-9
        } else {
            *output = tmp + 'A' - 10; // ASCII码A-F
        }
        output++; // 移动指针到下一个位置
    }
		
		*startPos += 2;
}

u16 count_CRC(u8*addr,int num) 
{ 
		u16 crc = 0xFFFF; 
		int i;
		while(num--) 
		{
			crc^=*addr++; 
			for(i=0;i<8;i++) 
			{
				if(crc&1) 
				{
					crc>>=1; 
					crc^=0xA001;
				} 
				else 
				{ 
					crc>>=1;
				}
			} 
		} 
	return crc;
}

void detcetBattData(void)
{
	Battery emptyBatt = {0};
	u8 battcount = 0;
	
	for(u8 i=0;i<LI_BATTERY_NUM;i++)
	{
		if(memcmp(&batt[i], &emptyBatt, sizeof(Battery))== 0||batt[i].Nexttime==0)
		{
			battcount++;
		}

	}
	
	if(battcount==LI_BATTERY_NUM)
	{
//			SoftReset();
	}
	
	

}

void detectBatteryOnline(void)
{
	static u8 checkcount=60;
	u8 onlineCount = 0;
	    for(u8 i=0;i<LI_BATTERY_NUM;i++)
			{
				
				   if(batt[i].Nexttime>1)
					 {
				     batt[i].Nexttime--;  
						batt[i].BattWarning &= ~BATT_COM_BROKEN;
						onlineCount++;
					 }

           else if(batt[i].Nexttime == 1)
					 {
							memset( &batt[i].Vbus ,0, sizeof(Battery));
					 }

					if(batt[i].Nexttime==0)
					{
						batt[i].BattWarning |= BATT_COM_BROKEN;
					}
					 
			}
			
//			onlineNum = onlineCount;
//			battID[1] = onlineNum;
//			pronlineNum = onlineCount;
			
			// battMap
//			{
//				u8 idx = 0;
//				for(u8 i=0; i<LI_BATTERY_NUM; i++)
//				{
//					if(batt[i].Nexttime > 0)
//					{
//						battMap[idx++] = i;
//						battEverOnline[i] = 1;
//					}
//				}
//			}
//				
//				
//				if((totalBattdisCap>prtotalBattdisCap)&&(prtotalBattdisCap>0)) //若最新一次放电电量大于前一次放电电量，且前一次放电电量大于0
//						{
//							u8 tmpdiscap=0;
//							
//								tmpdiscap = totalBattdisCap - prtotalBattdisCap ;
//								 
//								 currdiscap  =currdiscap + tmpdiscap;  //累计本次放电电量
//								 prtotalBattdisCap =  totalBattdisCap ;//更新上一次放电电量
//							
//						}
//						else
//						{ 
//								 prtotalBattdisCap =  totalBattdisCap ;//更新上一次放电电量
//						}
			
			
}




void SetBattWarning(void)
{
	   AlarmType WarnType[12]={ 
			                        ENVTEMP         ,ENVTEMP           ,BATT_CELL_VOLT   ,
		                          BATT_CELL_VOLT  ,BATTSUPPLY_ALARM  ,BATTSUPPLY_ALARM ,
		                          BATTDOWN_ALARM  ,BATTDOWN_ALARM    ,BATTDOWN_ALARM   ,  
		                          BATTSOC         ,BATTDOWN_ALARM    ,BATT_COM
		                        };
 AlarmBehavior Behavior[12]={ HIGH_    ,LOW_      ,HIGH_    , 
	                            LOW_     ,HIGH_     ,LOW_     ,
	                            SHORT    ,OVER_DHG  ,OVER_CHG , 
	                            LOW_     ,VOLT_DIFF_OVER 			,BROKEN
                             };
		       u32 WarnCode[12]={ 
						                  ENVTEMP_TEMP_HIGH  ,ENVTEMP_TEMP_LOW ,BATT_CELL_VOLT_HIGH ,
					                    BATT_CELL_VOLT_LOW ,BATT_VOLT_HIGH   ,BATT_VOLT_LOW       ,
					                    BATT_SHORT         ,BATT_OVER_DHG    ,BATT_OVER_CHG       ,
					                    BATT_SOC_LOW       ,BATT_VOLT_DIFF_OVER,BATT_COM_BROKEN
					                  };
			
			 static u8 prBattTempHigh[LI_BATTERY_NUM]={0};
		   static u8 prBattTempLow[LI_BATTERY_NUM]={0};
			 for(u8 i=0;i<LI_BATTERY_NUM;i++)
			{
				     for(u8 j=0;j<12;j++)
						{
							   if((batt[i].prBattWarning & WarnCode[j] ) == 0)
							{
							
								 if((batt[i].BattWarning & WarnCode[j] ) == WarnCode[j])
								 {
									   addAlarm(WarnType[j],i+1,Behavior[j]);
									   batt[i].prBattWarning|= WarnCode[j] ;
								 }
								 else if((batt[i].BattWarning & WarnCode[j] ) == 0)
								 {
									   minusAlarm(WarnType[j],i+1,Behavior[j]);
									   batt[i].prBattWarning &= ~(WarnCode[j]);
								 }
							} 
							else if((batt[i].prBattWarning & WarnCode[j]) == WarnCode[j])
							{
								  if((batt[i].BattWarning & WarnCode[j]) == 0)
								 {
									   minusAlarm(WarnType[j],i+1,Behavior[j]);
									   batt[i].prBattWarning &= ~(WarnCode[j]);
								 }
							}
						}
						
							 if(batt[i].Nexttime==0)
							 {
								 if((batt[i].BattWarning & BATT_COM_BROKEN ) == BATT_COM_BROKEN) 
								 {
									   addAlarm(BATT_COM,i+1,BROKEN);
											batt[i].prBattWarning|= BATT_COM_BROKEN;
								 }
							 }
							 else
							 {
									if((batt[i].BattWarning & BATT_DHG_TEMP_HIGH) == 0)
									{
									   minusAlarm(BATT_COM,i+1,BROKEN);
									 batt[i].prBattWarning &= ~BATT_COM_BROKEN;
									}
							 }
						
							if(prBattTempHigh[i] == 0)
							{
								 if(
									   ((batt[i].BattWarning & BATT_DHG_TEMP_HIGH ) == BATT_DHG_TEMP_HIGH) ||
							       ((batt[i].BattWarning & BATT_CHG_TEMP_HIGH ) == BATT_CHG_TEMP_HIGH) 
							     )
								 {
									   addAlarm(BATT_TEMP,i+1,HIGH_);
									   prBattTempHigh[i] = 1;
										batt[i].prBattWarning|= BATT_TEMP_HIGH;
								 }
							} 
							else if(prBattTempHigh[i] == 1)
							{
								  if(
										     ((batt[i].BattWarning & BATT_DHG_TEMP_HIGH) == 0) &&
									       ((batt[i].BattWarning & BATT_CHG_TEMP_HIGH) == 0) 
								    )
								 {
									   minusAlarm(BATT_TEMP,i+1,HIGH_);
									   prBattTempHigh[i] = 0;
									 batt[i].prBattWarning &= ~BATT_TEMP_HIGH;
								 }
							}
							
							if(prBattTempLow[i] == 0)
							{
								 if(
									   ((batt[i].BattWarning & BATT_DHG_TEMP_LOW ) == BATT_DHG_TEMP_LOW) ||
							       ((batt[i].BattWarning & BATT_CHG_TEMP_LOW ) == BATT_CHG_TEMP_LOW) 
							     )
								 {
									   addAlarm(BATT_TEMP,i+1,LOW_);
									   prBattTempLow[i] = 1;
									 batt[i].prBattWarning|= BATT_TEMP_LOW;
								 }
							} 
							else if(prBattTempLow[i] == 1)
							{
								  if(
										     ((batt[i].BattWarning & BATT_DHG_TEMP_LOW) == 0) &&
									       ((batt[i].BattWarning & BATT_CHG_TEMP_LOW) == 0) 
								    )
								 {
									   minusAlarm(BATT_TEMP,i+1,LOW_);
									   prBattTempLow[i] = 0;
											batt[i].prBattWarning &= ~BATT_TEMP_LOW;
								 }
							}
			}
}


void calculateTotalData(void)
{ //static u8 vailbat = 0;
	  		   if(recvBattCount[0] >= onlineNum)  //轮询完所有模块后，计算总值
					 {
				     totalBattI=0;
					   totalSOC = 0;
             totalSOH = 0;
					  // vagBatVolt = 0;
						 u8 vailbatCount = 0;
						 u32 temVolt = 0;
							  for(u8 i=0;i<onlineNum;i++)
							 {
							   totalBattI  = totalBattI + batt[i].Ibus/10;
								 
								 totalSOC = totalSOC + ((batt[i].B_SOC*batt[i].B_SOH)/100)*(batt[i].B_capacity/100);
								 
								 totalSOH  = totalSOH + ((batt[i].B_SOH*batt[i].B_capacity)/10000);
								 
							   if(batt[i].Vbat>0){
								 temVolt = temVolt + batt[i].Vbat;
							    vailbatCount++;}
								 
							 }
							 
							 
							  totalSOC=totalSOC/totalSOH;
							 
//							  if(vailbatCount>0)
//								{
//									  vagBatVolt =  temVolt/vailbatCount;
//								}
							 
							 
							  recvBattCount[0]=0;
							 
					  }
				
}

u8 ydtSendData[30] = {0};
u16 cycleFrameNumber = 0;
//打包轮询指令 infoLength HEX字节数  info 16进制数据
s8 PackBattCmdPolling(u8 addr, u8 cid1, u8 cid2, u16 infoLength, const u8* info)
{
	#define SINGLE_ASCII_FRAME_LENGTH 128
	// 计算实际需要的帧长度
    u8 cidCount = ((cid1 == 0) ? 0 : 1) + ((cid2 == 0) ? 0 : 1);
    u16 requiredSize = 1 + 1 + 1 + cidCount + 2 + infoLength + 2 + 1;
    
		//最好保证满足一帧的最大长度
    if (requiredSize > SINGLE_ASCII_FRAME_LENGTH)
		{
        return -1; // 缓冲区过小
    }

    u8 pos = 0;
		
    // 起始字节SOI
		ydtSendData[pos++] = BATTCOMM_SOI;
    // 协议版本VER
		HexFrameToAscii(ydtSendData,BATTCOMM_VER,&pos);
		
    // 目标地址ADDR
		HexFrameToAscii(ydtSendData,addr,&pos);
    
    // 添加有效CID
    if (cid1 != 0) 
			HexFrameToAscii(ydtSendData,cid1,&pos);
		
    if (cid2 != 0) 
			HexFrameToAscii(ydtSendData,cid2,&pos);
		
		cycleFrameNumber = cid1 << 8 | cid2;
    
    // 数据长度LENGTH
		if(infoLength == NULL || info == NULL)
		{
			HexFrameToAscii(ydtSendData,0,&pos);
			HexFrameToAscii(ydtSendData,0,&pos);
		}
		else
		{
			u16 resLength = CalLength(infoLength * 2);
			u8 highByteLength = (u8)(resLength >> 8);
			
			HexFrameToAscii(ydtSendData,highByteLength,&pos);
			
			HexFrameToAscii(ydtSendData,(u8)resLength,&pos);
			
			for(u8 i = 0; i < infoLength; i++)
			{
				HexFrameToAscii(ydtSendData,info[i],&pos);
			}
			
			
			// 数据字段INFO
			//memcpy(&ydtSendData[pos], info, infoLength);
			//pos += infoLength;
		}
    
    // 计算校验和CHKSUM (包含INFO的所有字节)
    u16 checksum = CalChecksum(&ydtSendData[1], pos - 1);
		u8 highByteChecksum = (u8)(checksum >> 8);
		HexFrameToAscii(ydtSendData,highByteChecksum,&pos);
		HexFrameToAscii(ydtSendData,(u8)checksum,&pos);
    
    // 结束字节EOI
    ydtSendData[pos++] = BATTCOMM_EOI;
		return pos;
}


void AsciiFrameToHex(u8* asciiData, u16 asciiDataLength, u8* hexData, u16 hexDataMaxLength, u16* vailHexDataNum)
{
    // 初始化有效计数为0，避免未定义值
    *vailHexDataNum = 0;
    u16 index = 0;

    // 指针合法性检查：避免空指针访问崩溃
    if (asciiData == NULL || hexData == NULL || vailHexDataNum == NULL)
        return;

    // 遍历ASCII数据，每2个字符转换为1个HEX字节
    for (u16 i = 0; i < asciiDataLength; i += 2)
    {
        // 关键修复1：判断是否有完整的2个字符，避免数组越界（处理奇数长度输入）
        if (i + 1 >= asciiDataLength)
            break;

        // 关键修复2：判断输出缓冲区是否已满，避免溢出
        if (index >= hexDataMaxLength)
            break;

        // 关键修复3：AsciiToByte参数传值错误（原传索引i/i+1，应传对应ASCII字符）
        u8 highByte = asciiData[i];    // 高4位对应的ASCII字符
        u8 lowByte = asciiData[i + 1]; // 低4位对应的ASCII字符

        // 新增：ASCII字符合法性检查（仅允许0-9、A-F、a-f）
        if (!IsValidHexAscii(highByte) || !IsValidHexAscii(lowByte))
            continue; // 跳过非法字符组，不生成错误HEX

        // 转换并存储HEX字节
        hexData[index] = AsciiToByte(highByte, lowByte);
        index++; // 仅转换成功后，索引才递增
    }

    // 返回实际有效转换的HEX字节数
    *vailHexDataNum = index;
}

void setPara(u8 addr,u16 setData,u8 common_type)
{
	u8 arrayTmp[3] = {0};
	
	arrayTmp[0] = common_type; //62对应充电限流
	
	u8 ctrsSate = setData >> 8;
	arrayTmp[1] = ctrsSate;
	
	ctrsSate = setData;
	arrayTmp[2] = ctrsSate;

	u8 byteNum = 0;
	byteNum = PackBattCmdPolling(addr,0x4A,0x49,3,arrayTmp);
	pusartBatt->SendDataEx(ydtSendData,byteNum);
}



u8 ydtQueryCmd[3] = {0x42,0x44,0x47}; 
//u8 test[2] = {0x63,0x12};
void BattCmdPollingCommon(bool parseDoneFlag)
{
	static u8 timeoutCount = 3;
	if(parseDoneFlag == false)
	{
		timeoutCount--;
		
		if(timeoutCount > 0)
		{
			return;
		}
	}
	
	timeoutCount = 3;
		
	
	//setChargeMos(1,MOS_ON);
	
	u8 byteNum = 0;
	u8 cmdMaxNum = (sizeof(ydtQueryCmd) / sizeof(ydtQueryCmd[0])) - 1;
	static u8 battNum = BATTERY_START_ADDR;
	static u8 cmdNum = 0;

	//byteNum = PackBattCmdPolling(battNum,0x4A,0x47,NULL,NULL);
	byteNum = PackBattCmdPolling(battNum,0x4A,ydtQueryCmd[cmdNum],NULL,NULL);
	if(ydtQueryCmd[cmdNum] == 0x42)
		recvBattCount[0]++;
//	byteNum = PackBattCmdPolling(battNum,0x4A,ydtQueryCmd[cmdNum],2,test);
//	pusartBatt->SendDataEx(ydtSendData,byteNum);
	pusartBatt->SendDataEx(ydtSendData,byteNum);
	
	if(battNum >= BATT_MAX_NUM)
	{
		battNum = BATTERY_START_ADDR;
		cmdNum++;
		if(cmdNum > cmdMaxNum)
			cmdNum = 0;
	}
	else
	{
		battNum++;
	}
}

u16 preRemainCapSum = 0;
void updateRemainCap()
{
	u16 remainCapSum = 0;
	
	for(u8 i = 0; i < BATT_MAX_NUM; i++)
	{
		remainCapSum += batt[i].remainCap;
	}
	
	if(preRemainCapSum == 0)
	{
		preRemainCapSum = remainCapSum;
		return;
	}
	
	s16 diff = preRemainCapSum - remainCapSum;
	
	if(diff < 0)
	{
		preRemainCapSum = remainCapSum;
		return;
	}
	
	totalBattdisCap = diff / 100;
	
	
	
}

void parseBatteryData(u16 cycleFrameNumber, u8 address, u8* hexFrame, u16 hexDataLength)
{
	u8 vCellNum = 0, tmpNum = 0;
	
	batt[address - 1].Nexttime = BATT_ONLINE_DELAT;//超时计数重置
	
	if(cycleFrameNumber == 0x4A42)
	{
		//更新数据
//		recvBattCount[0]++;
		
		TelemetryDataStruct* telemetryData = (TelemetryDataStruct*)hexFrame;
		
		batt[address - 1].Cell_Num = telemetryData->cellCount;
		batt[address - 1].remainCap = swapTwoBytes(telemetryData->batteryRemainingCapacity);
		
		u16 cellVMax = 0,cellVMin = 0;
		
		for(u8 i = 0; i < 16; i++)
		{
			u16 cellVolValue = swapTwoBytes(telemetryData->cellVoltage[i]);
			
			batt[address - 1].CellV[i] = cellVolValue;
			
			if(cellVMax == 0)
				cellVMax = cellVolValue;
			
			if(cellVMin == 0)
				cellVMin = cellVolValue;
			
			if(cellVolValue > cellVMax)
				cellVMax = cellVolValue;
			else if(cellVolValue < cellVMin)
				cellVMin = cellVolValue;
		}
		
		batt[address - 1].CellVMax = cellVMax;
		batt[address - 1].CellVMin = cellVMin;
		
		
		u16 cellTempMax = 0, cellTempMin = 0;
		
		for(u8 j = 0; j < 4; j++)
		{
			s16 rawTemp = (s16)swapTwoBytes(telemetryData->coreTemp[j]);
			s16 cellTmpValue = rawTemp - 2731;//协议偏差值
			batt[address-1].CellTemp[j] = cellTmpValue;
			
			if(j == 0)
			{
				cellTempMax = cellTmpValue;
				cellTempMin = cellTmpValue;
			}
			
			if(cellTmpValue > cellTempMax)
				cellTempMax = cellTmpValue;
			else if(cellTmpValue < cellTempMin)
				cellTempMin = cellTmpValue;
			
		}
		
		batt[address - 1].CellTempMax = cellTempMax;
		batt[address - 1].CellTempMin = cellTempMin;
		
		batt[address - 1].Ibus = swapTwoBytes(telemetryData->batteryCurrent);
		batt[address - 1].Vbat = swapTwoBytes(telemetryData->batteryTotalVoltage);
		
		batt[address - 1].B_capacity = swapTwoBytes(telemetryData->batteryTotalCapacity);
		batt[address - 1].B_SOC = swapTwoBytes(telemetryData->soc) * 100;
		batt[address - 1].B_SOH = swapTwoBytes(telemetryData->soh) * 100;
		
		updateRemainCap();
	}
	else if(cycleFrameNumber == 0x4A44)
	{
		u16 battWarn = 0;
		u8 vCellNum = 0, tCellNum =0;
		u8 index = 3 + 16 + 1 + 4 + 6;	//电压事件代码
		
		u8 volEventCode = hexFrame[index];	//电压事件代码
		
		if((volEventCode & 0x01) == 1)
		{
			battWarn |= (1 << 0);	//单体过压告警
		}
		else if(((volEventCode >> 2) & 0x01) == 1)
		{
			battWarn |= (1 << 1);	//单体欠压告警
		}
		else if(((volEventCode >> 4) & 0x01) == 1)
		{
			battWarn |= (1 << 2);	//总体过压告警
		}
		else if(((volEventCode >> 6) & 0x01) == 1)
		{
			battWarn |= (1 << 3);	//总体欠压告警
		}
		
		u16 tmpEventCode = hexFrame[index + 1];	//温度事件代码
		
		if((tmpEventCode & 0x01) == 1)
		{
			battWarn |= (1 << 6);	//电池充过温告警
		}
		else if(((tmpEventCode >> 2) & 0x01) == 1)
		{
			battWarn |= (1 << 7);	//电池充欠温告警
		}
		else if(((tmpEventCode >> 8) & 0x01) == 1)
		{
			battWarn |= (1 << 8);	//环境高温告警
		}
		else if(((tmpEventCode >> 10) & 0x01) == 1)
		{
			battWarn |= (1 << 9);	//环境低温告警
		}
		else if(((tmpEventCode >> 4) & 0x01) == 1)
		{
			battWarn |= (1 << 13);	//放电过温告警
		}
		else if(((tmpEventCode >> 6) & 0x01) == 1)
		{
			battWarn |= (1 << 14);	//放电低温告警
		}
		 

		
		u8 currentEventCode = hexFrame[index + 3];	//电流事件代码
		
		if((currentEventCode & 0x01) == 1)
		{
			battWarn |= (1 << 4);	//充过流告警
		}
		else if(((currentEventCode >> 2) & 0x01) == 1)
		{
			battWarn |= (1 << 5);	//放过流告警
		}
		else if(((currentEventCode >> 5) & 0x01) == 1)
		{
			battWarn |= (1 << 15);	//短路保护
		}
		
		u8 mosTmpAlarmState = hexFrame[index - 5];	//MOS温度告警状态
		
		if(mosTmpAlarmState == HIGH_ALARM)
		{
			battWarn |= (1 << 10);	//MOS过温告警
		}
		
		u8 socAlarmState = hexFrame[index + 3];
		
		if(socAlarmState == 1)
		{
			battWarn |= (1 << 11);	//SOC告警
		}
		
		u8 fetEventCode = hexFrame[index + 5];	//读取充电MOS状态
		
		if(((fetEventCode >> 1) & 0x01) == 1)
		{
			batt[address - 1].MOS_Charg = 1;
		}
		else
		{
			batt[address - 1].MOS_Charg = 0x55;
		}
		
		if((fetEventCode & 0x01) == 1)
		{
			batt[address - 1].MOS_DisCharg = 1;
		}
		else
		{
			batt[address - 1].MOS_DisCharg = 0x55;
		}
		
		u8 sysStatusCode = hexFrame[index + 6];
		
		//待机
		if((sysStatusCode & 0x01) == 0 && ((sysStatusCode & 0x02) == 0))
			batt[address - 1].B_Status = 8;
		
		//直通放电
		if((sysStatusCode & 0x01) != 0 && ((sysStatusCode & 0x02) == 0))
			batt[address - 1].B_Status = 3;
		
		//直通充电
		if((sysStatusCode & 0x01) == 0 && ((sysStatusCode & 0x02) != 0))
			batt[address - 1].B_Status = 2;
		
		batt[address - 1].BattWarning = battWarn;
		
	}
//	else if(cycleFrameNumber == 0x4A47)
//	{
//		u8 index = 1 + 2*7 + 1 + 2*12 + 2*27 + 2*13;
//		u16 chargeClrValue = hexFrame[index] << 8;
//		chargeClrValue |= hexFrame[index + 1];
//		batt[address - 1].Set_Batt_ChargA = chargeClrValue / 10;
//	}
//	
//	batt[address - 1].Set_BattV = gsetbatt.Set_BattV;
}

void *DuleWithDataBatteryCommon(u8 *recData,u16 *dataLength)
{
	u16 dataLen = *dataLength;
	
	if(dataLen < 1)
		return NULL;
	
	//校验帧头 帧尾
	if (recData[0] != BATTCOMM_SOI || recData[dataLen - 1] != BATTCOMM_EOI)  
		return NULL;

	// 解析基本字段
    u8 version = AsciiToByte(recData[1], recData[2]);
    u8 address = AsciiToByte(recData[3], recData[4]);
    u8 rtn = AsciiToByte(recData[7], recData[8]);
    
    // 校验版本、地址和RTN
    if (version != BATTCOMM_VER || 
        address < BATTERY_START_ADDR || 
        address > BATT_MAX_NUM ||
        rtn != 0) {
        return NULL;
    }
	
	u16 recCRC = AsciiToByte(recData[dataLen - 3], recData[dataLen - 2]);
	recCRC |= AsciiToByte(recData[dataLen - 5], recData[dataLen - 4]) << 8;
		
	u16 calCRC = CalChecksum(&recData[1],dataLen - 6);
	
	if(recCRC != calCRC)
		return NULL;

	//获取数据长度
	u16 tmpLen = (AsciiToByte(recData[9], recData[10]) << 8) | AsciiToByte(recData[11], recData[12]);
	tmpLen &= 0x0FFF; 
	
	//将ASCII码数据长度转为HEX数据长度
	u16 hexDataLength = 0;
	u8 hexFrame[SINGLE_HEX_FRAME_LENGTH] = {0};
	
	//将数据段转为HEX
	AsciiFrameToHex(&recData[13], tmpLen, hexFrame, SINGLE_HEX_FRAME_LENGTH, &hexDataLength);
	
	parseBatteryData(cycleFrameNumber, address, hexFrame, hexDataLength);
	
//	Batt_Modbus_RTU(cycleFrameNumber, address, hexFrame, hexDataLength);
	
	cycleFrameNumber = 0;
}
const u8 BattModbusCmdPoing[][5] = 
{
   {0x03, 0x00, 0xF9, 0x00, 0x49},  // 一次获取全部实时数据（73个寄存器）
   {0x03, 0x00, 0x32, 0x00, 0x24},  // 告警延时 + 告警恢复延时（0x0032~0x0055，共36个寄存器）
   {0x03, 0x00, 0x5A, 0x00, 0x64},  // （0x005A~0x00BD，共100个寄存器）
   {0x03, 0x00, 0xCD, 0x00, 0x07},  // 均衡/其他参数（0x00CD~0x00D3，共7个寄存器）
//	 {0x46, 0x07, 0xCF, 0x00, 0x01},//  读取历史记录（需要指定记录索引，此处以第1条为例）
};

u16 gModbusReg[ MB_BATT_BASE*LI_BATTERY_NUM];
static u8  gModbusSlaveAddr = 1;
u8 battSend[8]= {0};
u8 BattNextFlag = 0;
void GetBattCmd(u8 addr, u8 cmd)
{
    u16 tmp_crc = 0;

    // 构建Modbus RTU帧
    // 帧格式: [地址][功能码][起始地址高][起始地址低][数据个数高][数据个数低][CRC低][CRC高]
    battSend[0] = addr;                    // 逆变器地址
    battSend[1] = BattModbusCmdPoing[cmd][0]; // 功能码 (0x03)
    battSend[2] = BattModbusCmdPoing[cmd][1]; // 起始地址高字节
    battSend[3] = BattModbusCmdPoing[cmd][2]; // 起始地址低字节
    battSend[4] = BattModbusCmdPoing[cmd][3]; // 数据个数高字节
    battSend[5] = BattModbusCmdPoing[cmd][4]; // 数据个数低字节

    // 计算CRC校验 (对前6个字节)
    tmp_crc = count_CRC(battSend, 6);
    battSend[6] = tmp_crc & 0x00ff;        // CRC低字节 (低位在前)
    battSend[7] = tmp_crc >> 8;            // CRC高字节 (高位在后)

    // 发送8字节的Modbus RTU命令
    pusartBatt->SendDataEx(battSend, 8);
}

void BatModbusCmdPolling(void)
{
    static u8 battAddr = BATTERY_START_ADDR;  // 电池地址 1~6
    static u8 cmd = 0;                         // 命令索引 0~5
    u8 cmdMaxNum = sizeof(BattModbusCmdPoing) / sizeof(BattModbusCmdPoing[0]);

    GetBattCmd(battAddr, cmd);   // 发送Modbus RTU命令
    BattNextFlag = cmd;          // 记录当前命令，DuleWithBatt接收时使用

    cmd++;
    if(cmd >= cmdMaxNum)
    {
        cmd = 0;
        battAddr++;
        if(battAddr > LI_BATTERY_NUM)   // 6个电池轮完一圈，回到第1个
        {
            battAddr = BATTERY_START_ADDR;
        }
    }
}

void DuleWithBatt(u8 *pdat, u16 *plen)
{
    u8 slaveAddr = pdat[0];      // 从机地址 (1~6，对应6个电池)
    u8 funcCode  = pdat[1];      // 功能码
    u8 byteCount = pdat[2];      // 数据字节数

    // 地址有效性检查
    if (slaveAddr < 1 || slaveAddr > LI_BATTERY_NUM)
        return;

    // 只处理0x03（读保持寄存器）应答
    if (funcCode != 0x03)
        return;

    // 计算该电池在 gModbusReg 中的基地址
    // 6个电池，每个占 MB_BATT_BASE(0x120) 个寄存器空间
    u16 baseAddr = (slaveAddr - 1) * MB_BATT_BASE;
    
    //获取本次应答的起始寄存器地址
    u16 startReg = (BattModbusCmdPoing[BattNextFlag][1] << 8) 
                 | BattModbusCmdPoing[BattNextFlag][2];
    
    u8 dataStartIndex = 3;   // 数据从 pdat[3] 开始（地址+功能码+字节数=3字节头）

    // 字节流 → 16位寄存器值，写入 gModbusReg 对应位置
    for(u8 i = 0; i < (byteCount / 2); i++)
    {
        gModbusReg[baseAddr + startReg + i] = 
            (pdat[dataStartIndex + (i * 2)] << 8) | pdat[dataStartIndex + (i * 2) + 1];
    }
		
		
		
}




//void Batt_Modbus_RTU(u16 cycleFrameNumber, u8 address, u8* hexFrame, u16 hexDataLength)
//{
//    if (address < 1 || address > LI_BATTERY_NUM || hexDataLength == 0)
//        return;

//    u16* pReg = &gModbusReg[(address - 1) * MB_BATT_BASE];
//	
//	if(cycleFrameNumber == 0x4A42)
//	{
//		TelemetryDataStruct* battData = (TelemetryDataStruct*)hexFrame;
//		
//        pReg[MB_42H + 0x00] = (u16)battData->dataFlag;
//        pReg[MB_42H + 0x01] = (u16)battData->packGroupPosition;
//        pReg[MB_42H + 0x02] = (u16)battData->cellCount;

//        for (u8 i = 0; i < 16; i++)
//            pReg[MB_42H + 0x03 + i] = swapTwoBytes(battData->cellVoltage[i]);

//        pReg[MB_42H + 0x13] = (u16)battData->coreTempCount;

//        for (u8 i = 0; i < 4; i++)
//            pReg[MB_42H + 0x14 + i] = swapTwoBytes(battData->coreTemp[i]);

//        pReg[MB_42H + 0x18] = swapTwoBytes(battData->ambientTemp);
//        pReg[MB_42H + 0x19] = swapTwoBytes(battData->mosTemp);
//        pReg[MB_42H + 0x1A] = swapTwoBytes(battData->batteryCurrent);
//        pReg[MB_42H + 0x1B] = swapTwoBytes(battData->batteryTotalVoltage);
//        pReg[MB_42H + 0x1C] = swapTwoBytes(battData->batteryRemainingCapacity);
//        pReg[MB_42H + 0x1D] = swapTwoBytes(battData->batteryTotalCapacity);
//        pReg[MB_42H + 0x1E] = swapTwoBytes(battData->batteryCycleCount);
//        pReg[MB_42H + 0x1F] = (u16)battData->customTelemetryCount;
//        pReg[MB_42H + 0x20] = swapTwoBytes(battData->soc);
//        pReg[MB_42H + 0x21] = swapTwoBytes(battData->soh);
//        pReg[MB_42H + 0x22] = swapTwoBytes(battData->reserved);
//		
//	}
//    // ==================== 44H: 遥信 (34字节) ====================
//    else if (cycleFrameNumber == 0x4A44) 
//			 {
//        TelemetrySignalStruct* battWarn = (TelemetrySignalStruct*)hexFrame;

//        pReg[MB_44H + 0x00] = (u16)battWarn->dataFlag;
//        pReg[MB_44H + 0x01] = (u16)battWarn->packGroupPosition;
//        pReg[MB_44H + 0x02] = (u16)battWarn->cellCount;
//			
//        for (u8 i = 0; i < 16; i++)
//				{
//            pReg[MB_44H + 0x03 + i] = (u16)battWarn->cellVoltageAlarm[i];
//				}
//				
//        pReg[MB_44H + 0x13] = (u16)battWarn->coreTempCount;
//				
//        for (u8 i = 0; i < 4; i++)

//				{
//            pReg[MB_44H + 0x14 + i] = (u16)battWarn->coreTempAlarm[i];
//				}

//        pReg[MB_44H + 0x18] = (u16)battWarn->ambientTempAlarm;
//        pReg[MB_44H + 0x19] = (u16)battWarn->mosTempAlarm;
//        pReg[MB_44H + 0x1A] = (u16)battWarn->chargeDischargeCurrentAlarm;
//        pReg[MB_44H + 0x1B] = (u16)battWarn->totalVoltageAlarm;
//        pReg[MB_44H + 0x1C] = (u16)battWarn->customAlarmCount;
//        pReg[MB_44H + 0x1D] = (u16)battWarn->balanceEventCode;
//        pReg[MB_44H + 0x1E] = (u16)battWarn->voltageEventCode;
//        pReg[MB_44H + 0x1F] = swapTwoBytes(battWarn->temperatureEventCode);
//        pReg[MB_44H + 0x20] = (u16)battWarn->currentEventCode;
//        pReg[MB_44H + 0x21] = (u16)battWarn->socAlarm;
//        pReg[MB_44H + 0x22] = (u16)battWarn->fetStatusCode;
//        pReg[MB_44H + 0x23] = (u16)battWarn->systemStatusCode;
//        pReg[MB_44H + 0x24] = (u16)(battWarn->balanceStatusCode & 0xFFFF);
//        pReg[MB_44H + 0x25] = (u16)((battWarn->balanceStatusCode >> 16) & 0xFFFF);
//        pReg[MB_44H + 0x26] = (u16)battWarn->reserved;
//    }

//    // ==================== 47H: 遥调 (179字节 INFO) ====================
//    else if (cycleFrameNumber == 0x4A47) {
//        u16 p = 0;  // hexFrame 字节偏移

//        // 电池组信息
//        pReg[MB_47H + 0x00] = (u16)hexFrame[p++];                    // packGroupPosition u8
//        // 单体电压参数 (8个u16)
//        pReg[MB_47H + 0x01] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // cellHighVoltageAlarm
//        pReg[MB_47H + 0x02] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // cellHighVoltageRecover
//        pReg[MB_47H + 0x03] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // cellLowVoltageRecover
//        pReg[MB_47H + 0x04] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // cellLowVoltageAlarm
//        pReg[MB_47H + 0x05] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // cellOverVoltageProtect
//        pReg[MB_47H + 0x06] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // cellOverVoltageRecover
//        pReg[MB_47H + 0x07] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // cellUnderVoltageRecover
//        pReg[MB_47H + 0x08] = (u16)hexFrame[p++];                    // customParamCount u8 (64)
//        pReg[MB_47H + 0x09] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // cellUnderVoltageProtect

//        // 压差参数 (2个u16)
//        pReg[MB_47H + 0x0A] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // cellFailVoltageDiff
//        pReg[MB_47H + 0x0B] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // failRecoverVoltageDiff

//        // 总压参数 (9个u16)  偏移 0x0C ~ 0x14
//        pReg[MB_47H + 0x0C] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // totalHighVoltageAlarm
//        pReg[MB_47H + 0x0D] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // totalHighVoltageRecover
//        pReg[MB_47H + 0x0E] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // totalLowVoltageRecover
//        pReg[MB_47H + 0x0F] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // totalLowVoltageAlarm
//        pReg[MB_47H + 0x10] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // totalOverVoltageProtect
//        pReg[MB_47H + 0x11] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // totalOverVoltageRecover
//        pReg[MB_47H + 0x12] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // totalUnderVoltageRecover
//        pReg[MB_47H + 0x13] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // totalUnderVoltageProtect
//        pReg[MB_47H + 0x14] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // seriesCellCount

//        // 充电温度参数 (8个u16)  偏移 0x15 ~ 0x1C
//        pReg[MB_47H + 0x15] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x16] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x17] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x18] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x19] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x1A] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x1B] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x1C] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;

//        // 放电温度参数 (8个u16)  偏移 0x1D ~ 0x24
//        pReg[MB_47H + 0x1D] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x1E] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x1F] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x20] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x21] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x22] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x23] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x24] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;

//        // 加热参数 (2个u16)  偏移 0x25 ~ 0x26
//        pReg[MB_47H + 0x25] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // cellHeatStart
//        pReg[MB_47H + 0x26] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // cellHeatStop

//        // 环境温度参数 (7个u16)  偏移 0x27 ~ 0x2D
//        pReg[MB_47H + 0x27] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x28] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x29] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x2A] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x2B] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x2C] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x2D] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;

//        // 功率温度恢复  偏移 0x2E
//        pReg[MB_47H + 0x2E] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // powerOverTempRecover

//        // 电流参数 (8个u16)  偏移 0x2F ~ 0x36
//        pReg[MB_47H + 0x2F] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x30] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x31] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x32] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x33] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x34] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x35] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x36] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;

//        // 短路保护参数 (7个u16)  偏移 0x37 ~ 0x3D
//        pReg[MB_47H + 0x37] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x38] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x39] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x3A] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x3B] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x3C] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x3D] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;

//        // 容量/SOC参数 (5个u16)  偏移 0x3E ~ 0x42
//        pReg[MB_47H + 0x3E] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x3F] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x40] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x41] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x42] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;

//        // 均衡参数 (6个u16)  偏移 0x43 ~ 0x48
//        pReg[MB_47H + 0x43] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x44] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x45] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x46] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x47] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;
//        pReg[MB_47H + 0x48] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2;

//        // 功能开关 (1 u8 + 1 u16 + 4 u8)  偏移 0x49 ~ 0x4E
//        pReg[MB_47H + 0x49] = (u16)hexFrame[p++];                    // voltageFunctionSwitch u8
//        pReg[MB_47H + 0x4A] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // temperatureFunctionSwitch u16
//        pReg[MB_47H + 0x4B] = (u16)hexFrame[p++];                    // currentFunctionSwitch u8
//        pReg[MB_47H + 0x4C] = (u16)hexFrame[p++];                    // capacityFunctionSwitch u8
//        pReg[MB_47H + 0x4D] = (u16)hexFrame[p++];                    // balanceFunctionSwitch u8
//        pReg[MB_47H + 0x4E] = (u16)hexFrame[p++];                    // indicatorFunctionSwitch u8

//        // otherParam[10]  偏移 0x4F ~ 0x58
//        for (u8 i = 0; i < 10; i++)
//            pReg[MB_47H + 0x4F + i] = (u16)hexFrame[p++];

//        // 自定义开关数量  偏移 0x59
//        pReg[MB_47H + 0x59] = hexFrame[p]<<8 | hexFrame[p+1]; p+=2; // customSwitchCount u16
//    }

//	
//}

// ---- Modbus RTU 帧处理（收到平台请求后调用） ----
// recv: 平台发来的帧, recvLen: 帧字节数, send: 输出缓冲区
// 返回: 响应帧字节数, 0=不应答
//u16 ModbusRTU_HandleFrame(u8* recv, u16 recvLen, u8* send)
//{
//    if (recvLen < 4) return 0;

//    // CRC校验 (Modbus RTU CRC是小端序: 低字节在前)
//    u16 rCRC = recv[recvLen - 1] << 8 | recv[recvLen - 2];
//    if (count_CRC(recv, recvLen - 2) != rCRC) return 0;

//    u8 addr = recv[0], func = recv[1];
////    if (addr != gModbusSlaveAddr) return 0;

//    u16 maxReg = LI_BATTERY_NUM * MB_BATT_BASE;

//    // ---- 03H 读寄存器 ----
//    if (func == 0x03 || func == 0x04)
//		{
//        u16 start = recv[2] << 8 | recv[3];   // 起始地址 大端
//        u16 count = recv[4] << 8 | recv[5];   // 寄存器数量 大端

//        if (count == 0 || count > 123 || start >= maxReg || start + count > maxReg)
//				{
//            send[0] = addr; send[1] = func | 0x80; send[2] = 0x02;  // 异常: 非法地址
//            u16 crc = count_CRC(send, 3);
//            send[3] = crc & 0xFF; send[4] = crc >> 8;
//            return 5;
//        }

//        u8 n = count * 2;                     // 数据字节数
//        send[0] = addr; send[1] = func; send[2] = n;
//				for (u16 i = 0; i < count; i++)
//				{
//						u16 v;
//						u16 regAddr = start + i;

//						// 先判断逆变器寄存器（拦截特定地址）
//						if (regAddr == MB_INV_WAR || (regAddr >= MB_INV_AI_START && regAddr <= MB_INV_AI_END))
//						{
//								v = Inv_ReadReg(regAddr);
//						}
////						else
////						{
////								v = gModbusReg[regAddr];  // 电池区域
////						}

//						send[3 + i*2]     = v >> 8;
//						send[3 + i*2 + 1] = v & 0xFF;
//				}

//        u16 total = 3 + n;
//        u16 crc = count_CRC(send, total);
//        send[total] = crc & 0xFF; send[total+1] = crc >> 8;
//        return total + 2;
//    }

//    // ---- 06H 写单个寄存器 ----
//		if (func == 0x06)
//		{
//				u16 reg = recv[2] << 8 | recv[3];
//				u16 val = recv[4] << 8 | recv[5];

//				// 范围校验
//				if (reg >= maxReg)
//				{
//						// 异常响应...
//				}

//				// 1. 写入缓存
//				gModbusReg[reg] = val;

//				// 2. 判断是否落在某块电池的47H区域内
//				u16 battBase = reg / MB_BATT_BASE;           // 电池索引(0~5)
//				u16 offsetInBatt = reg % MB_BATT_BASE;        // 电池内偏移

//				if (offsetInBatt >= MB_47H && offsetInBatt <= MB_47H + 0x59)
//				{
//						// 3. 落在47H区域，下发BMS
//						u8 bmsAddr = battBase + 1;                // BMS地址(1~6)
//						u16 offset47H = offsetInBatt - MB_47H;    // 47H内偏移(0x00~0x59)
//						u8 commandType = (u8)(offset47H + 1);     // 协议参数序号(1~81)

//						setPara(bmsAddr, val, commandType);
//				}

//				// 4. 原样返回
//				for (u8 i = 0; i < recvLen; i++) send[i] = recv[i];
//				return recvLen;
//		}


//    // 不支持的功能码
//    send[0] = addr; send[1] = func | 0x80; send[2] = 0x01;
//    u16 crc = count_CRC(send, 3);
//    send[3] = crc & 0xFF; send[4] = crc >> 8;
//    return 5;
//}
