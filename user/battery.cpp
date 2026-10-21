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
u8 onlineNum=4,checkflag=1,pronlineNum=4;
u8 battID[2]={1,onlineNum};//电池模块数列表   0:第n个电池   1:总锂电模块数
u8 recvBattCount[2]={0,0};


u32 totalBattdisCap = 0;
u32 prtotalBattdisCap = 0;
s16 totalBattI = 0;  //0.1A
s16 gTestBattI = 0;  //【调试】假电池电流(0.1A)=10.5A，非0时替代实际总电流，0=关闭
                       //  取值 105 的原因: m_starEualI=100(10.0A) 要大于它才转均充;
                       //  与 gSetLimitI=100 偏差仅 5 < 死区 8, 不会干扰调压。
                       //  ★ 测试完成后请改回 0 ★
u32 totalSOC = 10000;
u32 totalSOH = 0;
u8 gBattWarnFlag = 0;   // 锂电(BMS)告警汇总: 任一节电池有告警=1, 全部恢复=0



static u8 battIRecv[LI_BATTERY_NUM] = {0};   // 各电池电流数据是否已收到
static s32 gBattCurSum = 0;                  // 本轮(cmd0)逐节累加的电流和(0.1A)
volatile u8 battTxBusy = 0;   // BMS串口发送忙标志：防止Uart_Task轮询截断写帧

// ===== 平台写BMS结果状态(E) =====
volatile u8 gBmsWrBusy  = 0;  // 1=平台写转发进行中(Batt_Task暂停消费BMS应答)
volatile u8 gBmsWrResult = 0; // 最近一次平台写结果: 0=成功 1=参数/锁错 2=BMS异常 3=超时
volatile u8 gBmsWrErrCode= 0; // BMS返回的异常码(0x90帧内的code)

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
	u8 onlineCount = 0;
void detectBatteryOnline(void)
{
	static u8 checkcount=60;
	u8 cnt = 0;			// 本轮扫描到的在线电池数(局部累加)

	    for(u8 i=0;i<LI_BATTERY_NUM;i++)
			{
				
				   if(batt[i].Nexttime>1)
					 {
				     batt[i].Nexttime--;  
//						batt[i].BattWarning &= ~BATT_COM_BROKEN;
						cnt++;
					 }

					else if(batt[i].Nexttime == 1)
					{
							memset(&batt[i], 0, sizeof(Battery));                                   // 清本地结构
//							memset(&gModbusReg[i * MB_BATT_BASE], 0, MB_BATT_BASE * sizeof(u16));   // 清该电池寄存器区
					}


					if(batt[i].Nexttime==0)
					{
//						batt[i].BattWarning |= BATT_COM_BROKEN;
					}
					 
			}
			
	onlineCount = cnt;			// 循环结束统一发布, 避免其他任务读到中间态 0
	if(onlineCount==0)
	{
		synflag=0;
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
	   AlarmType WarnType[11]={ 
			                        ENVTEMP         ,ENVTEMP           ,BATT_CELL_VOLT   ,
		                          BATT_CELL_VOLT  ,BATTSUPPLY_ALARM  ,BATTSUPPLY_ALARM ,
		                          BATTDOWN_ALARM    ,BATTDOWN_ALARM   ,  
		                          BATTSOC         ,BATTDOWN_ALARM    ,BATT_COM
		                        };
 AlarmBehavior Behavior[11]={ HIGH_    ,LOW_      ,HIGH_    , 
	                            LOW_     ,HIGH_     ,LOW_     ,
	                            OVER_DHG  ,OVER_CHG , 
	                            LOW_     ,VOLT_DIFF_OVER 			,BROKEN
                             };
		       u32 WarnCode[11]={ 
						                  ENVTEMP_TEMP_HIGH  ,ENVTEMP_TEMP_LOW ,BATT_CELL_VOLT_HIGH ,
					                    BATT_CELL_VOLT_LOW ,BATT_VOLT_HIGH   ,BATT_VOLT_LOW       ,
					                    BATT_OVER_DHG    ,BATT_OVER_CHG       ,
					                    BATT_SOC_LOW       ,BATT_VOLT_DIFF_OVER,BATT_COM_BROKEN
					                  };
			
			 static u8 prBattTempHigh[LI_BATTERY_NUM]={0};
		   static u8 prBattTempLow[LI_BATTERY_NUM]={0};
			 for(u8 i=0;i<LI_BATTERY_NUM;i++)
			{
				     for(u8 j=0;j<11;j++)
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

//						 if(batt[i].Nexttime==0)
//							 {
//								 if(((batt[i].BattWarning & BATT_COM_BROKEN ) == BATT_COM_BROKEN))
//								 {
//									   addAlarm(BATT_COM,i+1,BROKEN);
//											batt[i].prBattWarning|= BATT_COM_BROKEN;
//								 }
//							 }
//							 else
//							 {
//									if((batt[i].BattWarning & BATT_COM_BROKEN) == 0)
//									{
//									   minusAlarm(BATT_COM,i+1,BROKEN);
//									 batt[i].prBattWarning &= ~BATT_COM_BROKEN;
//									}
//							 }
						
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
			
			    gBattWarnFlag = 0;
    for(u8 i=0;i<LI_BATTERY_NUM;i++)
    {
					if((batt[i].Nexttime!=0) && (batt[i].prBattWarning!=0))
					{
							gBattWarnFlag = 1;
							break;
					}
    }
}

bool synflag = 0;
void calculateTotalData(void)
{ //static u8 vailbat = 0;

						recvBattCount[0] = 0;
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
							 
							  *((s16 *)&gpSysData[TOTAL_BATTI]) += totalBattI;
							  totalSOC=totalSOC/totalSOH;
							 
//							  if(vailbatCount>0)
//								{
//									  vagBatVolt =  temVolt/vailbatCount;
//								}
							 
							 
							 
					  
				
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
   {0x03, 0x00, 0x00, 0x00, 0x28},  // 一次获取全部实时数据（37个寄存器））
   {0x03, 0x00, 0x3C, 0x00, 0x37},  // 参数（0x003C~0x0072，共55个寄存器）
   {0x03, 0x00, 0x96, 0x00, 0x1E},  // 版本 SN码	
};

u16 gModbusReg[ MB_BATT_BASE*LI_BATTERY_NUM];
static u8  gModbusSlaveAddr = 1;
u8 battSend[8]= {0};
u8 BattNextFlag = 0;
void GetBattCmd(u8 addr, u8 cmd)
{
    u16 tmp_crc = 0;
    battSend[0] = addr;
    battSend[1] = BattModbusCmdPoing[cmd][0];
    battSend[2] = BattModbusCmdPoing[cmd][1];
    battSend[3] = BattModbusCmdPoing[cmd][2];
    battSend[4] = BattModbusCmdPoing[cmd][3];
    battSend[5] = BattModbusCmdPoing[cmd][4];
    tmp_crc = count_CRC(battSend, 6);
    battSend[6] = tmp_crc & 0x00ff;
    battSend[7] = tmp_crc >> 8;

    if(gBmsTxMutex == NULL) return;
    if(xSemaphoreTake(gBmsTxMutex, 0) != pdTRUE)   // 非阻塞，拿不到就跳过本轮轮询
        return;
    pusartBatt->SendDataEx(battSend, 8);
    u16 guard = 0;
    while(!pusartBatt->IsTxEmpty()) {              // 等读帧发完再释放锁
        if(++guard >= 20000) break;
    }
    vTaskDelay(pdMS_TO_TICKS(3));
    xSemaphoreGive(gBmsTxMutex);
}



void BatModbusCmdPolling(void)
{
    static u8 battAddr = BATTERY_START_ADDR;
    static u8 cmd = 0;

    GetBattCmd(battAddr, cmd);
    BattNextFlag = cmd;

    battAddr++;
    if(battAddr > LI_BATTERY_NUM)        // 6个电池都发完
    {
        if(cmd == 0)     // ← 在 cmd++ 之前判断：当前刚发完 cmd=0 的6个电池
        {
            // 本轮(cmd=0)收到的电流已在 DuleWithBatt 中逐节累加到 gBattCurSum，这里只做发布
            totalBattI = (s16)gBattCurSum;
//					  if(onlineCount>0)
            synflag = 1;
            gBattCurSum = 0;               // 清零，开始下一轮累加
            for(u8 k = 0; k < LI_BATTERY_NUM; k++)
                battIRecv[k] = 0;          // 清除本轮接收标记，下一轮重新逐节累加
        }

        battAddr = BATTERY_START_ADDR;
        cmd++;
        if(cmd >= 3) cmd = 0;
    }
}



void DuleWithBatt(u8 *pdat, u16 *plen)
{
	
	if(gBmsWrBusy) return;      // 平台/菜单写帧期间，不消费接收

    u8 slaveAddr = pdat[0];
    u8 funcCode  = pdat[1];
    u8 byteCount = pdat[2];

    if (slaveAddr < 1 || slaveAddr > LI_BATTERY_NUM)
        return;
    if (funcCode != 0x03 && funcCode != 0x04)
        return;

    u16 baseAddr = (slaveAddr - 1) * MB_BATT_BASE;

    // ★ 用真实帧长推算寄存器个数, 不再依赖应答帧里的 byteCount
    u16 frameLen = (plen != NULL) ? *plen : (u16)(5 + byteCount);
    if(frameLen < 5) return;
    u16 regCount = (u16)((frameLen - 5) / 2);

    // 按寄存器个数区间识别命令(区间不重叠)
    u16 storeOff;
    if      (regCount >= 35 && regCount <= 48) storeOff = 0;    // cmd=0 实时数据(约40)
    else if (regCount >= 49 && regCount <= 70) storeOff = 40;   // cmd=1 参数(约55)
    else if (regCount >= 20 && regCount <= 34) storeOff = 110;  // cmd=2 版本SN(约30)
    else return;                               // 无法识别, 丢弃

    if((u32)(storeOff + regCount) > MB_BATT_BASE) return;       // 越界保护

    u8 dataStartIndex = 3;
    for(u16 i = 0; i < regCount; i++)
        gModbusReg[baseAddr + storeOff + i] =
            (pdat[dataStartIndex + (i * 2)] << 8) | pdat[dataStartIndex + (i * 2) + 1];

    batt[slaveAddr - 1].Nexttime = BATT_ONLINE_DELAT;

    // ★ 只要本次是实时数据应答, 就无条件提取 batt[]（原来的 if(BattNextFlag==0) 删掉）
    if(storeOff == 0)
    {
        u16 *p = &gModbusReg[baseAddr];  // 指向该电池数据区起始 (offset 0)

        // ---- 组压 (PACE 0x0001, 10mV) ----
        batt[slaveAddr - 1].Vbat = p[1];

        // ---- 充放电电流 (PACE 0x0000, INT16, 10mA) ----
        batt[slaveAddr - 1].Ibus = (s16)p[0];

        // ---- SOC / SOH (PACE 0x0002~0x0003, %) ----
        batt[slaveAddr - 1].B_SOC = (u8)p[2];
        batt[slaveAddr - 1].B_SOH = (u8)p[3];

        // ---- 告警/保护状态 (PACE 0x0009~0x000A) ----
			{
				u16 paceWarn = p[9];
				u32 warn = 0;
				if(paceWarn & (1 << 0))  warn |= BATT_CELL_VOLT_HIGH;  // 单体过压
				if(paceWarn & (1 << 1))  warn |= BATT_CELL_VOLT_LOW;   // 单体欠压	
				if(paceWarn & (1 << 2))  warn |= BATT_VOLT_HIGH;       // 组过压
				if(paceWarn & (1 << 3))  warn |= BATT_VOLT_LOW;        // 组欠压3
				
				if(paceWarn & (1 << 4))  warn |= BATT_OVER_CHG;        // 充电过流
				if(paceWarn & (1 << 5))  warn |= BATT_OVER_DHG;        // 放电过流
				if(paceWarn & (1 << 8))  warn |= BATT_CHG_TEMP_HIGH;   // 充电高温(电芯)
				if(paceWarn & (1 << 9))  warn |= BATT_DHG_TEMP_HIGH;   // 放电高温(电芯)
				if(paceWarn & (1 << 10)) warn |= BATT_CHG_TEMP_LOW;    // 充电低温(电芯)
				if(paceWarn & (1 << 11)) warn |= BATT_DHG_TEMP_LOW;    // 放电低温(电芯)
				if(paceWarn & (1 << 12)) warn |= ENVTEMP_TEMP_HIGH;    // 环境高温
				if(paceWarn & (1 << 13)) warn |= ENVTEMP_TEMP_LOW;     // 环境低温
				if(paceWarn & (1 << 14)) warn |= BATT_MOS_TEMP_HIGH;   // MOSFET高温
				if(paceWarn & (1 << 15)) warn |= BATT_SOC_LOW;         // SOC低
				batt[slaveAddr - 1].BattWarning = warn;
			}
			
				batt[slaveAddr - 1].B_Status  = p[11];//电池状态/故障


        // ---- 单体电压 16 节 (PACE 0x000F~0x001E, mV) ----
        for(u8 i = 0; i < 16; i++)
        {
            batt[slaveAddr - 1].CellV[i] = p[15 + i];
        }
	
        // ---- 单体温度 4 路 (PACE 0x001F~0x0022, INT16, 0.1℃) ----
        // PACE 温度是有符号 INT16，负温按0处理
        for(u8 i = 0; i < 4; i++)
        {
            s16 rawTemp = (s16)p[31 + i];
            batt[slaveAddr - 1].CellTemp[i] = (rawTemp > 0) ? (u16)rawTemp : 0;
        }

        // ---- 计算最高/最低单体电压 ----
        // PACE 协议不提供预计算值，由 H52C0 自行计算
        {
            u16 vMax = 0, vMin = 0xFFFF;
            for(u8 i = 0; i < 16; i++)
            {
                u16 v = batt[slaveAddr - 1].CellV[i];
                if(v > vMax) vMax = v;
                if(v > 0 && v < vMin) vMin = v;  // 排除未接入电芯(0)
            }
            batt[slaveAddr - 1].CellVMax = vMax;
            batt[slaveAddr - 1].CellVMin = (vMin == 0xFFFF) ? 0 : vMin;
        }

        // ---- 计算最高/最低温度 ----
        {
            u16 tMax = 0, tMin = 0xFFFF;
            for(u8 i = 0; i < 4; i++)
            {
                u16 t = batt[slaveAddr - 1].CellTemp[i];
                if(t > tMax) tMax = t;
                if(t > 0 && t < tMin) tMin = t;
            }
            batt[slaveAddr - 1].CellTempMax = tMax;
            batt[slaveAddr - 1].CellTempMin = (tMin == 0xFFFF) ? 0 : tMin;
        }
				
				if(battIRecv[slaveAddr - 1] == 0)   // 本轮首收 → 累加进本轮临时和
				    gBattCurSum += batt[slaveAddr - 1].Ibus / 10;
				battIRecv[slaveAddr - 1] = 1;   // 标记该电池电流已收到（仅cmd=0实时数据更新Ibus时标记）
				
    }
		
	  if(storeOff==40)
		{
				// 用 storeOff(=37) 指向参数区起点
				u16 *para = &gModbusReg[baseAddr + storeOff];
				
				// PACE 0x0045: Pack UV protection (电池组欠压保护, mV)
				batt[slaveAddr - 1].Batt_UV_protuct = para[9];
				
				// PACE 0x0046: Pack UV release protection (电池组欠压恢复, mV)  
				batt[slaveAddr - 1].Batt_UV_recover  = para[10];
			
				batt[slaveAddr - 1].B_SOC_Set = (u8)para[52] * 100;   // PACE 0~100 → ×100 配合 %F.2%(÷100)
		}
		
		
}

void BmsWriteSingleReg(u8 addr, u16 reg, u16 val)  
{  
    u8 frame[8];  
    u16 crc;  
  
    frame[0] = addr;                    // 从机地址  
    frame[1] = 0x06;                    // 功能码 06H  
    frame[2] = (reg >> 8) & 0xFF;       // 寄存器地址高字节  
    frame[3] = reg & 0xFF;              // 寄存器地址低字节  
    frame[4] = (val >> 8) & 0xFF;       // 数据高字节  
    frame[5] = val & 0xFF;              // 数据低字节  
  
    crc = count_CRC(frame, 6);  
    frame[6] = crc & 0xFF;              // CRC 低字节  
    frame[7] = crc >> 8;                // CRC 高字节  
  
    pusartBatt->SendDataEx(frame, 8);  
}

void BmsWriteMultiReg(u8 addr, u16 startReg, u8 count, u16 *vals)
{
    if(count == 0 || count > 123) return;
    u8 frame[255];
    u16 crc;
    frame[0] = addr;
    frame[1] = 0x10;
    frame[2] = (startReg >> 8) & 0xFF;
    frame[3] = startReg & 0xFF;
    frame[4] = (count >> 8) & 0xFF;
    frame[5] = count & 0xFF;
    frame[6] = count * 2;
    for(u8 i = 0; i < count; i++) {
        frame[7 + i*2]     = (vals[i] >> 8) & 0xFF;
        frame[7 + i*2 + 1] = vals[i] & 0xFF;
    }
    u16 len = 7 + count*2;
    crc = count_CRC(frame, len);
    frame[len]     = crc & 0xFF;
    frame[len + 1] = crc >> 8;

    // 获取BMS串口互斥锁：平台写帧与轮询读帧互斥
    if(gBmsTxMutex == NULL) return;
    if(xSemaphoreTake(gBmsTxMutex, pdMS_TO_TICKS(100)) != pdTRUE)
        return;                          // 拿不到锁（100ms超时）就放弃本次写

    pusartBatt->SendDataEx(frame, len + 2);
    u16 guard = 0;
    while(!pusartBatt->IsTxEmpty()) {    // 等写帧完整发出
        if(++guard >= 20000) break;
    }
    vTaskDelay(pdMS_TO_TICKS(6));        // 末字节移位 + 485切接收 + 帧间静默

    xSemaphoreGive(gBmsTxMutex);         // 释放锁
}

// 发送 10H 写帧并同步等待 BMS 应答(最多300ms)。
// 返回结果写入 gBmsWrResult: 0=成功 1=参数/锁错 2=BMS异常(带gBmsWrErrCode) 3=超时无应答
// 只在任务上下文调用(Uart_Task 平台写路径)。
u8 BmsWriteMultiRegAck(u8 addr, u16 startReg, u8 count, u16 *vals)
{
    gBmsWrResult = BMS_WR_ERR_LOCK;
    gBmsWrErrCode = 0;
    if(count == 0 || count > 123) return BMS_WR_ERR_LOCK;

    u8 frame[255];
    u16 crc;
    frame[0] = addr;
    frame[1] = 0x10;
    frame[2] = (startReg >> 8) & 0xFF;
    frame[3] = startReg & 0xFF;
    frame[4] = (count >> 8) & 0xFF;
    frame[5] = count & 0xFF;
    frame[6] = count * 2;
    for(u8 i = 0; i < count; i++) {
        frame[7 + i*2]     = (vals[i] >> 8) & 0xFF;
        frame[7 + i*2 + 1] = vals[i] & 0xFF;
    }
    u16 len = 7 + count*2;
    crc = count_CRC(frame, len);
    frame[len]     = crc & 0xFF;
    frame[len + 1] = crc >> 8;

    if(gBmsTxMutex == NULL) return BMS_WR_ERR_LOCK;
    gBmsWrBusy = 1;                                   // 通知Batt_Task暂停消费BMS应答/轮询
    if(xSemaphoreTake(gBmsTxMutex, pdMS_TO_TICKS(100)) != pdTRUE)
    {
        gBmsWrBusy = 0;
        return BMS_WR_ERR_LOCK;                       // 拿不到锁(100ms超时)
    }

    pusartBatt->ClearRxBuf();                         // 清空旧残留，只留本帧应答
    pusartBatt->SendDataEx(frame, len + 2);
    u16 guard = 0;
    while(!pusartBatt->IsTxEmpty()) {
        if(++guard >= 20000) break;
    }
    vTaskDelay(pdMS_TO_TICKS(8));                     // 末字节移位+485切接收+BMS处理

    // ---- 等待应答: 目标addr + 0x10(8B) 或 0x90(5B) ----
    u8  rbuf[16];
    u16 rn = 0;
    u8  done = 0;
    u32 t0 = xTaskGetTickCount();
    while((xTaskGetTickCount() - t0) < pdMS_TO_TICKS(100))
    {
        while(pusartBatt->GetRxSize() > 0 && rn < sizeof(rbuf))
        {
            u8 b;
            if(pusartBatt->GetRxByte(b)) rbuf[rn++] = b;
        }
        if(rn > 0 && rbuf[0] != addr)                 // 非本从站应答/噪声 → 丢弃首字节
        {
            for(u16 k = 1; k < rn; k++) rbuf[k-1] = rbuf[k];
            rn--;
            continue;
        }
        if(rn >= 2)
        {
            u8 fc = rbuf[1];
            u16 need = 0, calc = 0;
            if(fc == 0x10) need = 8;                  // 正常写应答
            else if(fc == 0x90) need = 5;             // 异常应答
            else                                      // 其它(如轮询残留03/04) → 丢弃首字节
            {
                for(u16 k = 1; k < rn; k++) rbuf[k-1] = rbuf[k];
                rn--;
                continue;
            }
            if(rn >= need)
            {
                calc = count_CRC(rbuf, need - 2);
                u16 rc = (u16)rbuf[need-2] | ((u16)rbuf[need-1] << 8);
                if(calc == rc)
                {
                    if(fc == 0x10) { gBmsWrResult = BMS_WR_OK; }
                    else           { gBmsWrResult = BMS_WR_ERR_EXC; gBmsWrErrCode = rbuf[2]; }
                    done = 1;
                    break;
                }
                else                                  // CRC错 → 丢弃首字节继续
                {
                    for(u16 k = 1; k < rn; k++) rbuf[k-1] = rbuf[k];
                    rn--;
                }
            }
        }
        vTaskDelay(pdMS_TO_TICKS(2));
    }
    if(!done) gBmsWrResult = BMS_WR_TIMEOUT;

    xSemaphoreGive(gBmsTxMutex);
    gBmsWrBusy = 0;
    return gBmsWrResult;
}



#define BATT_PARA_RANGE 100 //平台每电池参数数量 55参数1 + 15预留 + 30SN码
#define BATT_PARA1      55    //电池参数1部分 SN码之前的参数
#define BATT_RESERVED   15    //参数1与SN码之间的预留区
u8 ForwardPlatformWriteToBms(u16 platformStart, u16 *vals, u16 count)
{
    gBmsWrResult = BMS_WR_ERR_LOCK;      // 默认失败
    if(count == 0) return BMS_WR_ERR_LOCK;
    // 平台电池参数区: 60000 起，每电池 100 个 (55参数1 + 15预留 + 30SN码)，6 电池共 600
    if(platformStart < 60000 || (u32)(platformStart + count) > 60600) return BMS_WR_ERR_LOCK;

    // ---- 批量: 按 电池号/段 边界拆分, 每段一条 10H ----
    static u16 batch[85];
    u8  battNum = 0, seg = 0xFF;
    u16 bmsStart = 0;
    u8  batchCnt = 0;

    for(u16 i = 0; i < count; i++)
    {
        u16 off    = (platformStart + i) - 60000;
        u8  bNum   = off / 100 + 1;
        u16 subOff = off % 100;
        if(bNum < 1 || bNum > LI_BATTERY_NUM || subOff >= BATT_PARA_RANGE) return BMS_WR_ERR_LOCK;
        u8  s; u16 bReg;
        if(subOff < BATT_PARA1)                        { s = 0; bReg = 0x003C + subOff; }                          // 段1 参数
        else if(subOff < BATT_PARA1 + BATT_RESERVED)   { s = 1; bReg = 0x0073 + (subOff - BATT_PARA1); }            // 预留区
        else                                           { s = 2; bReg = 0x0096 + (subOff - BATT_PARA1 - BATT_RESERVED); } // SN码

        if(bNum != battNum || s != seg)            // 电池/段切换 → 先发上一批
        {
            if(batchCnt > 0) 
						{
                u8 r = BmsWriteMultiRegAck(battNum, bmsStart, batchCnt, batch);   // 同步等BMS应答
                if(r != BMS_WR_OK) return r;       // 该段失败，立即终止
                batchCnt = 0;
            }
            battNum = bNum; seg = s; bmsStart = bReg;
        }
        batch[batchCnt++] = vals[i];
    }
    if(batchCnt > 0)
    {
        u8 r = BmsWriteMultiRegAck(battNum, bmsStart, batchCnt, batch);           // 同步等BMS应答
        if(r != BMS_WR_OK) return r;
    }
    return BMS_WR_OK;
}
// 测试用：给 gModbusReg 填充已知值，方便验证传输
// PACE 协议布局：每电池 122 个有效寄存器 + 未使用区填 0xFFFF
// 值编码：电池号×1000 + 区域号×100 + 区域内偏移
//   区域0(数据): offset 0~39   → batt1: 1000~1039
//   区域1(参数1): offset 40~94  → batt1: 1100~1154
//   区域2(参数2): offset 110~139 → batt1: 1200~1229 (95~109 预留)
void FillGModbusRegTest(void)
{
    for (u8 bat = 0; bat < LI_BATTERY_NUM; bat++)
    {
        u16 base = bat * MB_BATT_BASE;

        // 未使用区填 0xFFFF
        for (u16 reg = 0; reg < MB_BATT_BASE; reg++)
        {
            gModbusReg[base + reg] = 0xFFFF;
        }

        // 电池数据 (cmd=0, 40个, offset 0~39)
        for (u16 i = 0; i < 40; i++)
        {
            gModbusReg[base + 0 + i] = (bat + 1) * 1000 + 0 * 100 + i;
        }

        // 参数段1 (cmd=1, 55个, offset 40~94)
        for (u16 i = 0; i < 55; i++)
        {
            gModbusReg[base + 40 + i] = (bat + 1) * 1000 + 1 * 100 + i;
        }

        // 参数段2 (cmd=2, 30个, offset 110~139, 95~109 预留)
        for (u16 i = 0; i < 30; i++)
        {
            gModbusReg[base + 110 + i] = (bat + 1) * 1000 + 2 * 100 + i;
        }
    }
}
