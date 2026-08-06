#include "globalval.h"
extern u8 netdatbuf[2048];

//recv code
#define  PACK_LENTH  4 //包数据长度
#define  ADRR_FLAG   0  //单无标识
#define  FUNTION_CODE 1 //功能码
#define  START_REG 2  //起始寄存器
#define  REG_COUNT 4 //读取寄存器数目

//send code
#define  ERR_CODE  8 //错误码
#define  DATA_LEN  8 //数据字节长度
#define  DATA_START 9//数据起始位


//————————————————————————————————
//大小端格式转换
//------------------------------------------------------------
u16 LittleToBig(u16 dat,u8 single=0)
{ u8 sdat[2]={0,0};
    if(single==0)
		{
	    sdat[0]=dat>>8;
		}
	   sdat[1]=(u8)dat;
	
	return *((u16 *)&sdat[0]);
}
//————————————————————————————————
//读取modbus 寄存器中的数据
//------------------------------------------------------------
u16 ModbusGetData( u8 * pdat)
{
	   return ((pdat[0]<<8)| pdat[1]);
}

//————————————————————————————————
//读取 功能码 3 4数据返回
//gdat ：数据首地址
//pdat ：请求数据地址 
//plen ：包长度指针 用以返回包长
//max_count ：可访问的最大寄存器数目
//single    ：默认 0 按双字节处理，1 按单字节处理
//------------------------------------------------------------
u8 *SetModbusData(u16 *gdat,u8*pdat,u16 *plen,u16 max_count,u8 single=0)
{
	static u8 rtuSendBuf[256];
	

	u16  getDataStarReg=ModbusGetData(&pdat[START_REG]);//起始寄存器
	u16  getDataCount=ModbusGetData(&pdat[REG_COUNT]);//读取寄存器数目
	
		    // 2. 错误检查
    u16 maxaddr = getDataStarReg + getDataCount - 1;
    if(maxaddr >= max_count)  // 请求超出范围
    {
        // 生成错误响应 (RTU格式)
        rtuSendBuf[0] = pdat[0];                    // 设备地址
        rtuSendBuf[1] = pdat[2] | 0x80;            // 功能码 + 错误标志
        rtuSendBuf[2] = 0x02;                      // 错误码：非法地址
        
        // 计算CRC
        u16 crc = count_CRC(rtuSendBuf, 3);
        rtuSendBuf[3] = crc & 0xFF;                // CRC低字节
        rtuSendBuf[4] = (crc >> 8) & 0xFF;         // CRC高字节
        
        *plen = 5;  // RTU响应长度固定为5字节
        return rtuSendBuf;
    }


		
    // 3. 正常响应打包
    u8 datlen = getDataCount * 2;  // 数据字节数
		
    // 构建RTU响应帧
    rtuSendBuf[0] = pdat[ADRR_FLAG];          // 设备地址（从请求中获取）
    rtuSendBuf[1] = pdat[FUNTION_CODE];          // 功能码
    rtuSendBuf[2] = datlen;          // 数据字节数
    
    // 填充数据
    u16 dataStartPos = 3;  // 数据开始位置
    u8 *pdat8 = NULL;
    
    if(single == 1) {
        pdat8 = (u8 *)gdat;  // 8位数据
    }
    
    for(u16 i = 0; i < getDataCount; i++)
    {
        u16 value;
        if(single == 0) {
            value = gdat[getDataStarReg + i];  // 16位数据
        } else {
            value = pdat8[getDataStarReg + i]; // 8位数据
        }
        
        // Modbus RTU 大端序（高字节在前）
        rtuSendBuf[dataStartPos + i*2] = (value >> 8) & 0xFF;     // 高字节
        rtuSendBuf[dataStartPos + i*2 + 1] = value & 0xFF;       // 低字节
    }
    
    // 4. 计算总长度和CRC
    u16 totalLen = 3 + datlen;  // 地址+功能码+数据长度+数据
    
    // 计算CRC（从地址到数据结束）
    u16 crc = count_CRC(rtuSendBuf, totalLen);
    rtuSendBuf[totalLen] = crc & 0xFF;          // CRC低字节
    rtuSendBuf[totalLen + 1] = (crc >> 8) & 0xFF;  // CRC高字节
    
    *plen = totalLen + 2;  // 加上CRC的2字节
    return rtuSendBuf;
}
//————————————————————————————————
//读取 功能码 3 4数据返回
//gdat ：数据首地址  无效
//pdat ：请求数据地址
//plen ：包长度指针 用以返回包长
//max_count ：可访问的最大寄存器数目
//module_type:模块类型    ACDC  DCDC
//------------------------------------------------------------
u8 *SetModbusModuleData(u16 *gdat, u8 *pdat, u16 *plen, u16 max_count, u8 module_type)
{
    static u8 rtuSendBuf[256];
    
    // 解析RTU请求 (注意：RTU中地址在[0]，功能码在[1]，起始地址在[2-3]，数量在[4-5])
    u16 getDataStarReg = ModbusGetData(&pdat[START_REG]);  // 起始寄存器
    u16 getDataCount = ModbusGetData(&pdat[REG_COUNT]);    // 读取寄存器数目
    
    // 错误检查：寄存器范围、对齐（5的倍数）、数量限制
    u16 maxaddr = getDataStarReg + getDataCount - 1;
    if((maxaddr >= max_count) || (getDataStarReg % 5 != 0) || (getDataCount % 5 != 0) || (getDataCount > 150))
    {
        // 生成错误响应 (RTU格式)
        rtuSendBuf[0] = pdat[ADRR_FLAG];                    // 设备地址
        rtuSendBuf[1] = pdat[FUNTION_CODE] | 0x80;            // 功能码 + 错误标志
        rtuSendBuf[2] = 0x02;                      // 错误码：非法地址
        
        // 计算CRC
        u16 crc = count_CRC(rtuSendBuf, 3);
        rtuSendBuf[3] = crc & 0xFF;                // CRC低字节
        rtuSendBuf[4] = (crc >> 8) & 0xFF;         // CRC高字节
        
        *plen = 5;  // RTU响应长度固定为5字节
        return rtuSendBuf;
    }
    
    // 正常响应打包
    u8 datlen = getDataCount * 2;  // 数据字节数
    
    // 构建RTU响应帧
    rtuSendBuf[0] = pdat[0];          // 设备地址
    rtuSendBuf[1] = pdat[1];          // 功能码
    rtuSendBuf[2] = datlen;           // 数据字节数
    
    // 数据开始位置
    u16 dataStartPos = 3;
    
    // 获取模块类型数组
    u8 *moduletype = ((u8*)pModuledata->GetDataAddr(MODULETYPE));
    u8 moduleStart = 0;
    u8 moduleCount = 0;
    u8 i = 0;
    
    // 遍历模块，查找匹配类型
    for(i = 0; i < ModuleOnlineMessage[2]; i++)
    {
        if((moduletype[i] == module_type) || (moduletype[i] == (u8)(~module_type)))
        {
            moduleStart++;
            // 从起始寄存器位置开始写数据
            if(moduleStart >= ((getDataStarReg / 5) + 1))
            {
                // 获取各数据指针
                gdat = ((u16 *)pModuledata->GetDataAddr(VOLTAGE_AC));
                u16 voltageAC = gdat[i];
                
                gdat = ((u16 *)pModuledata->GetDataAddr(CURRENT_AC));
                u16 currentAC = gdat[i] / 10;
                
                gdat = ((u16 *)pModuledata->GetDataAddr(VOLTAGE));
                u16 voltage = gdat[i];
                
                gdat = ((u16 *)pModuledata->GetDataAddr(CURRENT));
                u16 current = gdat[i];
                
                gdat = ((u16 *)pModuledata->GetDataAddr(TEMP));
                u16 temp = gdat[i];
                
                // 写入RTU响应数据（大端序：高字节在前）
                u16 offset = dataStartPos + moduleCount * 10;  // 每个模块5个寄存器 = 10字节
                
                // 寄存器0: 电压AC
                rtuSendBuf[offset + 0] = (voltageAC >> 8) & 0xFF;
                rtuSendBuf[offset + 1] = voltageAC & 0xFF;
                
                // 寄存器1: 电流AC
                rtuSendBuf[offset + 2] = (currentAC >> 8) & 0xFF;
                rtuSendBuf[offset + 3] = currentAC & 0xFF;
                
                // 寄存器2: 电压
                rtuSendBuf[offset + 4] = (voltage >> 8) & 0xFF;
                rtuSendBuf[offset + 5] = voltage & 0xFF;
                
                // 寄存器3: 电流
                rtuSendBuf[offset + 6] = (current >> 8) & 0xFF;
                rtuSendBuf[offset + 7] = current & 0xFF;
                
                // 寄存器4: 温度
                rtuSendBuf[offset + 8] = (temp >> 8) & 0xFF;
                rtuSendBuf[offset + 9] = temp & 0xFF;
                
                moduleCount++;
            }
            
            // 如果已经收集完所有模块数据，跳出
            if(moduleCount == (getDataCount / 5))
            {
                break;
            }
        }
    }
    
    // 如果没找到任何匹配模块
    if((i == ModuleOnlineMessage[2]) && (moduleCount == 0))
    {
        // 生成错误响应 (RTU格式)
        rtuSendBuf[0] = pdat[0];                    // 设备地址
        rtuSendBuf[1] = pdat[1] | 0x80;            // 功能码 + 错误标志
        rtuSendBuf[2] = 0x04;                      // 错误码：从站设备故障
        
        // 计算CRC
        u16 crc = count_CRC(rtuSendBuf, 3);
        rtuSendBuf[3] = crc & 0xFF;                // CRC低字节
        rtuSendBuf[4] = (crc >> 8) & 0xFF;         // CRC高字节
        
        *plen = 5;
        return rtuSendBuf;
    }
    else
    {
        // 剩余未找到模块的数据位置清零
        for(i = moduleCount; i < (getDataCount / 5); i++)
        {
            u16 offset = dataStartPos + i * 10;
            for(u8 j = 0; j < 10; j++)
            {
                rtuSendBuf[offset + j] = 0;
            }
        }
    }
    
    // 计算总长度和CRC
    u16 totalLen = 3 + datlen;  // 地址+功能码+数据长度+数据
    
    // 计算CRC（从地址到数据结束）
    u16 crc = count_CRC(rtuSendBuf, totalLen);
    rtuSendBuf[totalLen] = crc & 0xFF;          // CRC低字节
    rtuSendBuf[totalLen + 1] = (crc >> 8) & 0xFF;  // CRC高字节
    
    *plen = totalLen + 2;  // 加上CRC的2字节
    return rtuSendBuf;
}
//------------------------------------------------------------
//Modbus 写数据
//fun ：功能码
//-------------------------------------------------------------
void GetDataFromModbus(u16 *gdat, u8 *pdat, u16 *plen, u16 max_count, u8 single=0)
{
		static u8 rtuSendBuf[50];  // ? 定义静态缓冲区
    // RTU请求解析：地址在[0]，功能码在[1]，起始地址在[2-3]，数据在[4-5]
    u16 getDataStarReg = ModbusGetData(&pdat[START_REG]);  // 起始寄存器
    u16 valData = ModbusGetData(&pdat[REG_COUNT]);         // 获取数据值
    
    // 错误检查：起始寄存器是否超出范围
    if(getDataStarReg >= max_count)
    {
        // 生成RTU错误响应（注意：这里使用静态缓冲区，但函数是void返回）
        // 如果需要返回错误响应，需要修改函数签名或使用全局缓冲区
        // 这里假设使用全局的rtuSendBuf
        
        // 错误响应：地址 + 功能码|0x80 + 错误码 + CRC
        rtuSendBuf[0] = pdat[0];                    // 设备地址
        rtuSendBuf[1] = pdat[1] | 0x80;            // 功能码 + 错误标志
        rtuSendBuf[2] = 0x02;                      // 错误码：非法地址
        
        // 计算CRC
        u16 crc = count_CRC(rtuSendBuf, 3);
        rtuSendBuf[3] = crc & 0xFF;                // CRC低字节
        rtuSendBuf[4] = (crc >> 8) & 0xFF;         // CRC高字节
        
        *plen = 5;  // RTU响应长度固定为5字节
        return;
    }
    
    // 正常处理数据
    u8 *pdat8 = NULL;
    
    if(single == 1)  // 设置单字节
    {
        pdat8 = (u8 *)gdat;
        pdat8[getDataStarReg] = (u8)valData;
        pgh52c0->savePara(&pdat8[getDataStarReg]);
    }
    else  // 设置双字节
    {
        gdat[getDataStarReg] = valData;
        pgh52c0->savePara(&gdat[getDataStarReg]);
    }
    
    // 构建RTU正常响应（写操作通常返回原请求帧作为响应）
    // 对于写单个寄存器(0x06)或写单个线圈(0x05)，响应就是请求本身
    // 对于写多个寄存器(0x10)，响应格式不同
    
    // 这里假设是写单个寄存器(0x06)或写单个线圈(0x05)
    // 直接返回请求帧作为响应（需要加CRC）
    u8 funcCode = pdat[1];
    
    if(funcCode == 0x06 )  // 写单个寄存器/线圈
    {
        // 复制请求数据（地址+功能码+起始地址+数据）
        for(u8 i = 0; i < 6; i++) {
            rtuSendBuf[i] = pdat[i];
        }
        
        // 计算CRC（前6字节）
        u16 crc = count_CRC(rtuSendBuf, 6);
        rtuSendBuf[6] = crc & 0xFF;
        rtuSendBuf[7] = (crc >> 8) & 0xFF;
        
        *plen = 8;  // 6字节数据 + 2字节CRC
    }
    else if(funcCode == 0x10)  // 写多个寄存器
    {
        // 响应格式：地址 + 功能码 + 起始地址 + 寄存器数量
        rtuSendBuf[0] = pdat[ADRR_FLAG];          // 地址
        rtuSendBuf[1] = pdat[FUNTION_CODE];          // 功能码
        rtuSendBuf[2] = pdat[2];          // 起始地址高字节
        rtuSendBuf[3] = pdat[3];          // 起始地址低字节
        rtuSendBuf[4] = pdat[4];          // 寄存器数量高字节
        rtuSendBuf[5] = pdat[5];          // 寄存器数量低字节
        
        // 计算CRC（前6字节）
        u16 crc = count_CRC(rtuSendBuf, 6);
        rtuSendBuf[6] = crc & 0xFF;
        rtuSendBuf[7] = (crc >> 8) & 0xFF;
        
        *plen = 8;  // 6字节数据 + 2字节CRC
    }
    else
    {
        // 不支持的功能码，返回错误
        rtuSendBuf[0] = pdat[0];                    // 设备地址
        rtuSendBuf[1] = pdat[1] | 0x80;            // 功能码 + 错误标志
        rtuSendBuf[2] = 0x01;                      // 错误码：非法功能
        
        u16 crc = count_CRC(rtuSendBuf, 3);
        rtuSendBuf[3] = crc & 0xFF;
        rtuSendBuf[4] = (crc >> 8) & 0xFF;
        
        *plen = 5;
    }
}
//————————————————————————————————
//读取 Modbus 数据包解释
//------------------------------------------------------------
u8 * ModbusDulewithData(u8 *pdat,u16 *plen)
{
	u8  Naddr=pdat[ADRR_FLAG]; //单元标识
	u8  FuntionCode=pdat[FUNTION_CODE];//功能码
	
	u16  getDataStarReg=ModbusGetData(&pdat[START_REG]);//起始寄存器
	u16  getDataCount=ModbusGetData(&pdat[REG_COUNT]);//读取寄存器数目
	 u8 *psend=NULL; 
	
//	    if(datlen>0)//长度
//			{
				
//				   if(Naddr==1)//单元标识
//					 {
						   if(FuntionCode==1)
							 {
							 }
							 else if(FuntionCode==2)
							 {
							 }
							 else if(FuntionCode==3)//读保持寄存器，读参数
							 {
								   if(getDataStarReg<30)//22个寄存器有效 单字节参数
										{
											  psend=SetModbusData((u16 *)&gAutoBootEnable,pdat,plen,22,1);
										}
										else if((getDataStarReg>=30)&&(getDataStarReg<100))//52个寄存器有效 单字节参数
										{
											   getDataStarReg=getDataStarReg-30;
											    *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											     psend=SetModbusData((u16 *)&gSetfloatV,pdat,plen,52);
											
										}
										else if((getDataStarReg>=100)&&(getDataStarReg<170))// 70个寄存器 65个寄存器有效，错峰时段
										{
											  getDataStarReg=getDataStarReg-100;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											     psend=SetModbusData((u16 *)&gsPeakTimeInteval,pdat,plen,65);
										}
										else if((getDataStarReg>=170)&&(getDataStarReg<200))//模块 30个寄存器 错峰类型
										{
											  getDataStarReg=getDataStarReg-170;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											     psend=SetModbusData((u16 *)&gSpeakFlag,pdat,plen,30,1);
										}
										else if((getDataStarReg>=200)&&(getDataStarReg<240))//模块 30个寄存器 下电控制参数0，1（定时，免责）
										{
											  getDataStarReg=getDataStarReg-200;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											     psend=SetModbusData((u16 *)&gDcParam0,pdat,plen,40);
										}

										else if((getDataStarReg>=240)&&(getDataStarReg<270))//模块 30个寄存器  下电控制参数2（定时，免责）
										{
											  getDataStarReg=getDataStarReg-240;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											     psend=SetModbusData((u16 *)&gDcParam2,pdat,plen,30,1);
										}
										else if((getDataStarReg>=350)&&(getDataStarReg<560))//电池参数一 210个寄存器
										{
												u8 battNum = Naddr;
												if(battNum >= 1 && battNum <= LI_BATTERY_NUM)
												{
														u16 offset = (battNum - 1) * MB_BATT_BASE + BATT_INBUT_BASE;
														getDataStarReg -= 350;
														*((u16 *)&pdat[START_REG]) = LittleToBig(getDataStarReg);
														psend = SetModbusData((u16 *)&gModbusReg[offset], pdat, plen, 210);
												}
										}
										else if((getDataStarReg>=560)&&(getDataStarReg<1220))//电池参数二数据 110个寄存器
										{
												u8 battNum = Naddr;
												if(battNum >= 1 && battNum <= LI_BATTERY_NUM)
												{
														u16 offset = (battNum - 1) * MB_BATT_BASE + BATT_INBUT_BASE;
														getDataStarReg -= 560;
														*((u16 *)&pdat[START_REG]) = LittleToBig(getDataStarReg);
														psend = SetModbusData((u16 *)&gModbusReg[offset], pdat, plen, 660);
												}
										}
										
										
							 }
							 else if(FuntionCode==4)//l输入寄存器，读实时数据
							 {
								 
								    if(getDataStarReg<30)// 直流瓶 //100个寄器
										{
											  psend=SetModbusData((u16 *)gpSysData,pdat,plen,24);
										}
										else if((getDataStarReg>=30)&&(getDataStarReg<40))//模块 10个寄存器 告警内容
										{
												getDataStarReg=getDataStarReg-30;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											  
											   psend=SetModbusData((u16 *)pwarnRecored,pdat,plen,10);
											
										}
										else if((getDataStarReg>=40)&&(getDataStarReg<50))
										{   u16 tmp16[6];
											  //u32 tes1=0x12345678;
											
										    tmp16[0]=*((u16*)&gTotalOcrEnergy+1);
											  tmp16[1]=*((u16*)&gTotalOcrEnergy);
											  
											  tmp16[2]=*((u16*)&gDayOcrEnergy+1);
											  tmp16[3]=*((u16*)&gDayOcrEnergy);
											
											  tmp16[4]=*((u16*)&gMonOcrEnergy+1);
											  tmp16[5]=*((u16*)&gMonOcrEnergy);
											
											
											  getDataStarReg=getDataStarReg-40;
											  *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											
											 psend=SetModbusData(tmp16,pdat,plen,30);
										}
										else if((getDataStarReg>=100)&&(getDataStarReg<130))//模块 30个寄存器 模块类型
										{
												getDataStarReg=getDataStarReg-100;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											
											   u8 *pvdat=((u8 *)pModuledata->GetDataAddr(MODULETYPE));//
											   psend=SetModbusData((u16 *)pvdat,pdat,plen,30,1);
											
										}
										else if((getDataStarReg>=130)&&(getDataStarReg<160))//电池 30个寄器 模块电流
										{
											 	getDataStarReg=getDataStarReg-130;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											   u16 *pvdat=((u16 *)pModuledata->GetDataAddr(CURRENT));//
											    psend=SetModbusData(pvdat,pdat,plen,30);
										}
										else if((getDataStarReg>=160)&&(getDataStarReg<190))//电池 30个寄器 模块输入电压
										{
											 	getDataStarReg=getDataStarReg-160;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											   u16 *pvdat=((u16 *)pModuledata->GetDataAddr(VOLTAGE_AC));//
											    psend=SetModbusData(pvdat,pdat,plen,30);
										}
										else if((getDataStarReg>=190)&&(getDataStarReg<220))//电池 30个寄器 物理地址
										{
											  getDataStarReg=getDataStarReg-190;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											   u8 *pvdat=((u8 *)pModuledata->GetDataAddr(PHASEPOSITION));//
											    psend=SetModbusData((u16 *)pvdat,pdat,plen,30,1);
										}
										
										
							      else if((getDataStarReg>=220)&&(getDataStarReg<370))//整流模块数据
										{
											
											           getDataStarReg=getDataStarReg-220;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											  
											          psend=SetModbusModuleData(NULL,pdat,plen,150,ACDC);
										 }
										 else if((getDataStarReg>=370)&&(getDataStarReg<520))//光伏模块数据
										{
											        getDataStarReg=getDataStarReg-370;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											  
											          psend=SetModbusModuleData(NULL,pdat,plen,150,DCDC);
										 }
										 else if((getDataStarReg>=660)&&(getDataStarReg<720))//逆变器数据
										{
											        getDataStarReg=getDataStarReg-660;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											  
											          psend=SetModbusData((u16 *)&inv,pdat,plen,60);
										 }
										 else if((getDataStarReg>=720)&&(getDataStarReg<1158))//电池数据
										{
											u8 battNum = Naddr;
											if(battNum >= 1 && battNum <= LI_BATTERY_NUM)
											{
													u16 offset = (battNum - 1) * MB_BATT_BASE;
													getDataStarReg -= 720;
													*((u16 *)&pdat[START_REG]) = LittleToBig(getDataStarReg);
													psend = SetModbusData((u16 *)&gModbusReg[offset], pdat, plen, 438);
											}
										 }
										 else if((getDataStarReg>=70)&&(getDataStarReg<80))//逆变器告警数据
										{
											        getDataStarReg=getDataStarReg-70;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											  
											          psend=SetModbusData((u16 *)&inv.DI_status,pdat,plen,10);
										 }
							 
							 
							 
							 }
							 else if(FuntionCode==5)
							 {
							 }
							 else if(FuntionCode==6)//写保持寄存器，设置参数
							 {    
								    	     

     								 for(u8 i=0;i<12;i++)    //复制成功返回的内容
											{
												netdatbuf[i]=pdat[i];
											}
														
	                    *plen=12;
								      psend=netdatbuf;
								 
								 
								    if(getDataStarReg<30)//22个寄存器有效 单字节参数
										{
											  GetDataFromModbus((u16 *)&gAutoBootEnable,pdat,plen,22,1);
										}
									  else if((getDataStarReg>=30)&&(getDataStarReg<100))//52个寄存器有效 单字节参数
										{
											   getDataStarReg=getDataStarReg-30;
											    *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											    GetDataFromModbus((u16 *)&gSetfloatV,pdat,plen,22);

											
										}
										else if((getDataStarReg>=200)&&(getDataStarReg<240))//模块 30个寄存器 下电控制参数0，1
										{
											  getDataStarReg=getDataStarReg-200;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											    GetDataFromModbus((u16 *)&gDcParam0,pdat,plen,40);
										}

										else if((getDataStarReg>=240)&&(getDataStarReg<270))//模块 30个寄存器  下电控制参数2（定时）
										{
											  getDataStarReg=getDataStarReg-240;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											   GetDataFromModbus((u16 *)&gDcParam2,pdat,plen,40,1);
										}
										else if((getDataStarReg>=350)&&(getDataStarReg<560))// 电池参数一写入 210个寄存器
										{
												u8 battNum = Naddr;
												if(battNum >= 1 && battNum <= LI_BATTERY_NUM)
												{
														u16 offset = (battNum - 1) * MB_BATT_BASE + BATT_INBUT_BASE;
														getDataStarReg -= 350;
														*((u16 *)&pdat[START_REG]) = LittleToBig(getDataStarReg);
														GetDataFromModbus((u16 *)&gModbusReg[offset], pdat, plen, 210);
												}
										}
										else if((getDataStarReg>=560)&&(getDataStarReg<1220))// 电池参数二写入 660个寄存器
										{
												u8 battNum = Naddr;
												if(battNum >= 1 && battNum <= LI_BATTERY_NUM)
												{
														u16 offset = (battNum - 1) * MB_BATT_BASE + BATT_PARA_BASE;
														getDataStarReg -= 560;
														*((u16 *)&pdat[START_REG]) = LittleToBig(getDataStarReg);
														GetDataFromModbus((u16 *)&gModbusReg[offset], pdat, plen, 660);
												}
										}
								
										
							 }
							 else if(FuntionCode==15)
							 {
							 }
							 else if(FuntionCode==16)
							 {
							 }
//					 }
//			}
	
	return psend;
}
