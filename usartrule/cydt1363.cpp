#include "cydt1363.h"
#include "Staggeredpeak.h"
//扩展参数定义
/*  模拟量  */
u16 L_Voltage_A;  //A线电压
u16 L_Voltage_B;  //B线电压
u16 L_Voltage_C;  //C线电压
u16 SRC;          //系统额定容量
u16 RMSC;         //整流模块额定容量
u8 Overall_Load;  //整机负载百分比
u8 CE;            //转换效率

/*  告警量  */
u8 BCO_Alarm;     //电池充电过流告警
u8 BDI_Alarm;     //电池放电不平衡告警
u8 BTC_Low;       //电池总容量过低告警
u8 SOC_Low;       //电池剩余容量过低告警
u8 LCO_Alarm;     //负载电流过高告警 
u8 DC_Com_Int;    //直流屏通讯中断告警
u8 MM_Fault;      //监控模块故障告警

extern u32 MAlarm_Fan; //模块风扇告警
extern u32 MAlarm_V_H; //模块高压告警
//extern u32 MAlarm_TempH;//模块过温告警
CYDT1363 com1363; 

CYDT1363::CYDT1363(void)
{
}

CYDT1363::~CYDT1363(void)
{
}
/***********************************************************/
// Ascii码转16进制数
// op:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:0转换失败,1转换成功
/***********************************************************/
u8 CYDT1363::AsciitoHex(u8 *op, u8 *pdat) // Ascii码转16进制数
{
	u8 i = 2, tmp;
	if (*pdat < 0x30 || *pdat > 0x46)
		return 0;
	if (*(pdat + 1) < 0x30 || *(pdat + 1) > 0x46)
		return 0;
	*op = 0;
	while (i--)
	{
		if (*pdat < 0x40)
		{
			tmp = *pdat - 0x30;
		}
		if (*pdat > 0x40)
		{
			tmp = *pdat - 0x37;
		}
		pdat++;

		*op = *op | (tmp << (i * 4));
	}
	return 1;
}

/***********************************************************/
// Ascii码转半字节十六进制数
// op:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:0转换失败,1转换成功
/***********************************************************/
u8 CYDT1363::AsciitoHexOneByte(u8 *op, u8 *pdat) // Ascii码转半字节十六进制数
{
	if (*pdat < 0x30 || *pdat > 0x46)
		return 0;
	if (*pdat < 0x40)
	{
		*op = *pdat - 0x30;
	}
	if (*pdat > 0x40)
	{
		*op = *pdat - 0x37;
	}
	return 1;
}

/***********************************************************/
// Ascii码转两字节16进制数
// op:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:0转换失败,1转换成功
/***********************************************************/
u8 CYDT1363::AsciitoHex16(u16 *op, u8 *pdat) // 16位ASCii码转为16进制码
{
	u8 i = 4, tmp;
	if (*pdat < 0x30 || *pdat > 0x46)
		return 0;
	if (*(pdat + 1) < 0x30 || *(pdat + 1) > 0x46)
		return 0;
	if (*(pdat + 2) < 0x30 || *(pdat + 2) > 0x46)
		return 0;
	if (*(pdat + 3) < 0x30 || *(pdat + 3) > 0x46)
		return 0;
	u16 result = 0;
	while (i--)
	{
		if (*pdat < 0x40)
		{
			tmp = *pdat - 0x30;
		}
		if (*pdat > 0x40)
		{
			tmp = *pdat - 0x37;
		}
		pdat++;

		result = result | (tmp << (i * 4));
	}
	*op = result;
	return 1;
}

/***********************************************************/
// Ascii码转4字节浮点数（小端模式）
// op32:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:0转换失败,1转换成功
/***********************************************************/
u8 CYDT1363::AsciitoHex32L(u32 *op32, u8 *pdat) // Ascii码转4字节浮点数（小端模式）
{
	if (*pdat < 0x30 || *pdat > 0x46)
		return 0;
	if (*(pdat + 1) < 0x30 || *(pdat + 1) > 0x46)
		return 0;
	if (*(pdat + 2) < 0x30 || *(pdat + 2) > 0x46)
		return 0;
	if (*(pdat + 3) < 0x30 || *(pdat + 3) > 0x46)
		return 0;
	if (*(pdat + 4) < 0x30 || *(pdat + 4) > 0x46)
		return 0;
	if (*(pdat + 5) < 0x30 || *(pdat + 5) > 0x46)
		return 0;
	if (*(pdat + 6) < 0x30 || *(pdat + 6) > 0x46)
		return 0;
	if (*(pdat + 7) < 0x30 || *(pdat + 7) > 0x46)
		return 0;

	u32 tmp32 = 0;

	AsciitoHex(((u8 *)&tmp32 + 3), &pdat[6]);
	AsciitoHex(((u8 *)&tmp32 + 2), &pdat[4]);
	AsciitoHex(((u8 *)&tmp32 + 1), &pdat[2]);
	AsciitoHex(((u8 *)&tmp32 + 0), &pdat[0]);

	*op32 = tmp32;

	return 1;
}

/***********************************************************/
// 16进制数码转两字节Ascii码
// op:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:无
// 注：转换结果为两字节，注意偏移量为2
/***********************************************************/
void CYDT1363::HextoAscii(u8 *op, u8 dat) // 16进制码A转为ASCii码
{
	u8 i = 2, tmp;

	while (i--)
	{
		tmp = (dat >> (4 * i)) & 0x0f;
		if (tmp < 10)
		{
			*op = tmp + 0x30;
		}
		else
		{
			*op = tmp + 0x37;
		}
		op++;
	}
}
/***********************************************************/
// 设置单字节数据到1363发送缓冲区
// dat:待转换数据
// def:默认取1,正常发送,非1发送0x20
// 返回:无
// 注：转换结果为两字节，注意偏移量为2
/***********************************************************/
void CYDT1363::SetOneByteData(u8 dat, u8 def) // 设置单字节数据
{
	if (def == 1)
	{
		HextoAscii(&m_senddata[13 + m_sdatlen], dat);
	}
	else
	{
		m_senddata[13 + m_sdatlen] = 0x20;
		m_senddata[13 + m_sdatlen + 1] = 0x20;
	}
	m_sdatlen += 2;
}
/***********************************************************/
// 设置双字节数据到1363发送缓冲区（大端模式）
// dat:待转换数据
// def:默认取1,正常发送,非1发送0x20
// 返回:无
// 注：转换结果为两字节，注意偏移量为4
/***********************************************************/
void CYDT1363::SetTowByeteData(u16 dat, u8 def)
{

	SetOneByteData(*((u8 *)&dat + 1), def);
	SetOneByteData(*((u8 *)&dat), def);
}
/***********************************************************/
// 设置双字节数据到1363发送缓冲区（小端模式）
// dat:待转换数据
// def:默认取1,正常发送,非1发送0x20
// 返回:无
// 注：转换结果为两字节，注意偏移量为4
/***********************************************************/
void CYDT1363::SetTowByeteDataL(u16 dat, u8 def)
{

	SetOneByteData(*((u8 *)&dat), def);
	SetOneByteData(*((u8 *)&dat + 1), def);
}
/***********************************************************/
// 设置4字节数据(浮点数)到1363发送缓冲区
// dat:待转换数据（浮点数）
// def:默认取1,正常发送,非1发送0x20
// 返回:无
// 注：转换结果为8字节，注意偏移量为8
/***********************************************************/
void CYDT1363::SetFourByteData(float dat, u8 def) // 设置4字节数据（浮点数）
{

	for (u8 j = 0; j < 4; j++)
	{
		SetOneByteData(*((u8 *)&dat + j), def);
	}
}
/***********************************************************/
// 设置开关量单字节到1363发送缓冲区
// dat:为logic非零时的发送值，
// logic：为非零时，发送值为dat,为0时发送值为0
// def:默认取1,正常发送,非1发送0x20
// 注：转换结果为2字节，注意偏移量为2
/***********************************************************/
void CYDT1363::SetOneByteSwitchStatus(u8 dat, u32 logic, u8 def) // 设置开关量单字节到1363发送缓冲区
{
	if (def == 1)
	{
		if (logic != 0)
		{
			HextoAscii(&m_senddata[13 + m_sdatlen], dat);
		}
		else
		{
			HextoAscii(&m_senddata[13 + m_sdatlen], 0);
		}
	}
	else
	{
		m_senddata[13 + m_sdatlen] = 0x20;
		m_senddata[13 + m_sdatlen + 1] = 0x20;
	}

	m_sdatlen += 2;
}

void CYDT1363::SetFourByteU32Data(u32 dat, u8 def) // 设置4字节数据 大端发送
{

	//	for(u8 j=3;j>=0;j--)
	//		{
	//			SetOneByteData(*((u8 *)&dat+j),def);
	//
	//		}

	for (u8 j = 0; j < 4; j++)
	{
		SetOneByteData(*((u8 *)&dat + (3 - j)), def);
	}
}

/***********************************************************/
// 无效响应返回
// rtn:异常的rtn值
/***********************************************************/
void CYDT1363::ReturnVailData(u8 rtn) // 无效响应
{
	m_rtn = rtn;
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

/***********************************************************/
// 获取数据长度
// op:接收数据缓冲区
// pdat:待转换数据缓冲区
// 返回:0获取失败,1获取成功
/************************************************************/
u8 CYDT1363::Getdatalen(u16 *op, u8 *pdat) // 获取数据长度
{

	u8 lensum[4];
	// lensum=pdat[9];
	AsciitoHexOneByte(&lensum[0], &pdat[0]);
	AsciitoHexOneByte(&lensum[1], &pdat[1]);
	AsciitoHexOneByte(&lensum[2], &pdat[2]);
	AsciitoHexOneByte(&lensum[3], &pdat[3]);

	if (((lensum[0] + lensum[1] + lensum[2] + lensum[3]) & 0x0F) != 0)
		return 0;

	u16 result = 0;
	AsciitoHex16(&result, &pdat[0]);

	*op = result & 0x0FFF;

	return 1;
}

/***********************************************************/
// 设置数据长度到1363发送缓冲区
// datlen:待设置长度
// 返回:无
/************************************************************/
void CYDT1363::SetDataLen(u16 datlen) // 设置数据长度到1363发送缓冲区
{
	u8 L1 = 0, L2 = 0, L3 = 0, LCHKSUM = 0, tmp = 0;
	u16 tmpdat = 0;

	L1 = (u8)(datlen >> 8) & 0x0F;
	L2 = (((u8)datlen) & 0xF0) >> 4;
	L3 = (u8)datlen & 0x0F;
	LCHKSUM = ~((L1 + L2 + L3) % 16) + 1;
	LCHKSUM <<= 4;
	tmpdat = (LCHKSUM << 8) | datlen;

	tmp = (tmpdat & 0xff00) >> 8;
	HextoAscii(&m_senddata[9], tmp); // Len1
	tmp = (u8)tmpdat;
	HextoAscii(&m_senddata[11], tmp); // Len2
}

/***********************************************************/
// 设置发送缓冲区指针 设置版本号
// pdat:发送缓冲区指针
/************************************************************/
void CYDT1363::Init(u8 *pdat) // 初始化
{
	m_senddata = pdat;
	m_dataflag = 0;
	m_MyVer = 0x22;
	m_BigVer = 0;
	m_warnCount[0] = 0;
	m_warnCount[1] = 0;
}
/***********************************************************/
// 设置版本号
// pdat:0 H52c0_F,1 H52C0_F0 2 TA2.0(铁塔2.0）
// 返回：无
/************************************************************/
void CYDT1363::SetVersion(u8 dat) // 设置协议版本
{

	if (dat == 0)
	{
		m_MyVer = 0x22;
		m_BigVer = 0;
	}
	else if (dat == 1)
	{
		m_MyVer = 0x22;
		m_BigVer = 1;
	}
	else if (dat == 2)
	{
		m_MyVer = 0x12;
		m_BigVer = 2;
	}
}

/***********************************************************/
// 最终打包1363数据
// 返回：无
/************************************************************/
void CYDT1363::Set1363Packet(void) // 最终打包1363数据
{
	u16 tmp_sum = 0;

	m_senddata[0] = 0x7E;
	HextoAscii(&m_senddata[1], m_MyVer);
	HextoAscii(&m_senddata[3], monitor_addr);
	HextoAscii(&m_senddata[5], m_cid1);
	HextoAscii(&m_senddata[7], m_rtn);

	for (u16 i = 1; i < m_sdatlen + 13; i++)
	{
		tmp_sum += m_senddata[i];
	}

	tmp_sum = ~(tmp_sum % 65536) + 1;

	u8 tmp = (tmp_sum & 0xff00) >> 8;
	HextoAscii(&m_senddata[m_sdatlen + 13], tmp); // Len1
	tmp = (u8)tmp_sum;
	HextoAscii(&m_senddata[m_sdatlen + 15], tmp); // Len2

	m_senddata[m_sdatlen + 17] = 0x0D;
	m_senddata[m_sdatlen + 18] = '\0';
}

/***********************************************************/
// 获得1363请求
// pdat:待转换数据缓冲区
// 返回:0获取失败（长度错误,校验错误）,
// 1获取成功（取得 CID1，CID2,版本号,设置参数指针等信息）
/************************************************************/
u8 CYDT1363::Get1363Data(u8 *pdat) // 获得1363设求
{

	m_senddata[0] = '\0'; // 清空发送内容
	m_sdatlen = 0;		  // 清空发送数数据长度
	m_rtn = 0;			  // 复位rtn

	// 取得基本数据信息
	AsciitoHex(&m_cid2, &pdat[7]); // CID2
	AsciitoHex(&m_cid1, &pdat[5]); // CID1
	AsciitoHex(&m_addr, &pdat[3]); // 地址
	AsciitoHex(&m_ver, &pdat[1]);  // 版本号

	if (Getdatalen(&m_datlen, &pdat[9]) == 0) // 验证数据长度是否正常
	{
		m_rtn = 3; // 长度错误
		SetDataLen(m_sdatlen);
		Set1363Packet();
		return 0;
	}

	u16 tmp_sum = 0;

	AsciitoHex16(&tmp_sum, &pdat[m_datlen + 13]); // 获取数据校验和

	for (u16 i = 1; i < m_datlen + 13; i++) // 计算数据校验和
	{
		tmp_sum += pdat[i];
	}

	if (tmp_sum != 0) // 验证校验和是否正确
	{
		m_rtn = 2; // 校验和错误
		SetDataLen(m_sdatlen);
		Set1363Packet();
		return 0;
	}

	///////////////////////////获取接收数据////////////////////////////////

	m_recvdata = &pdat[13];

	return 1;
}

/***********************************************************/
// 1363协议打包处理
// 返回：无
/************************************************************/
void CYDT1363::DuleWith1363Data(void) // 1363协议打包处理
{
	if (m_cid2 == 0x4f) // 请求版本号
	{

		m_rtn = 0;
		SetDataLen(m_sdatlen);
		Set1363Packet();
	}
	else if (m_cid2 == 0x50) // 请求设备地址
	{
		m_rtn = 0;
		SetDataLen(m_sdatlen);
		Set1363Packet();
	}
	else if (m_ver == 0x22) // 检查版本号
	{
		m_MyVer = 0x22;
		if (m_addr == monitor_addr) // 检查通信地址 若通信地址不正确时不返回数据
		{
			// 其它指令
			if (m_BigVer == 0) // 最新版协议F
			{
				if (m_cid2 == 0x41) // 模拟量指令
				{
					if (m_cid1 == 0x40)
					{
						set4041F(); // 交流瓶
					}
					else if (m_cid1 == 0x41)
					{
						set4141F(); // 整流模块
					}
					else if (m_cid1 == 0x42)
					{
						set4241F(); // 直流瓶
					}
					else if (m_cid1 == 0x43)
					{
						set4341F(); // 光伏模块
					}
					else if (m_cid1 == 0xE1)
					{
						setE141F(); // 系统
					}
					else if (m_cid1 == 0xE2)
					{
						setE241F(); // 配电分路
					}
					else if (m_cid1 == 0xE3)
					{
						setE341F(); // 扩展参数
					}					
					else
					{
						m_rtn = 4;
						SetDataLen(m_sdatlen);
						Set1363Packet();
					}
				}
				else if (m_cid2 == 0x43) // 状态指令
				{
					if (m_cid1 == 0x40)
					{
						set4043F(); // 交流瓶
					}
					else if (m_cid1 == 0x41)
					{
						set4143F(); // 整流模块
					}
					else if (m_cid1 == 0x42)
					{
						set4243F(); // 直流瓶
					}
					else if (m_cid1 == 0xE1)
					{
						setE143F(); // 系统
					}
					else if (m_cid1 == 0xE3)
					{
						setE343F(); // 扩展参数
					}
					else
					{
						m_rtn = 4;
						SetDataLen(m_sdatlen);
						Set1363Packet();
					}
				}
				else if (m_cid2 == 0x44) // 告警指令
				{
					if (m_cid1 == 0x40)
					{
						set4044F(); // 交流瓶
					}
					else if (m_cid1 == 0x41)
					{
						set4144F(); // 整流模块
					}
					else if (m_cid1 == 0x42)
					{
						set4244F(); // 直流瓶
					}
					else if (m_cid1 == 0x43)
					{
						set4344F(); // 光伏模块
					}
					else if (m_cid1 == 0xE1)
					{
						setE144F(); // 系统
					}
					else if (m_cid1 == 0xE2)
					{
						setE244F(); // 配电分路
					}
					else if (m_cid1 == 0xE3)
					{
						setE344F(); // 扩展参数
					}
					else
					{
						m_rtn = 4;
						SetDataLen(m_sdatlen);
						Set1363Packet();
					}
				}
				else if (m_cid2 == 0x45) // 遥控指令
				{
					if (m_cid1 == 0x41)
					{
						set4145F(); // 整流模块
					}
					else if (m_cid1 == 0x42)
					{
						set4345F(); // 直流瓶
					}
					else if (m_cid1 == 0xE1)
					{
						setE145F(); // 系统
					}
					else if (m_cid1 == 0xE3)
					{
						setE345F(); // 扩展参数
					}					
				}
				else if (m_cid2 == 0x46) // 获取参数
				{
					if (m_cid1 == 0x40)
					{
						set4046F(); // 交流瓶
					}
					else if (m_cid1 == 0x41)
					{
						set4146F(); // 整流模块
					}
					else if (m_cid1 == 0x42)
					{
						set4246F(); // 直流瓶
					}
					else if (m_cid1 == 0xE1)
					{
						setE146F(); // 系统
					}
					else if (m_cid1 == 0xE2)
					{
						setE246F(); // 配电分路
					}
					else if (m_cid1 == 0xE3)
					{
						setE346F(); // 扩展参数
					}
					else
					{
						m_rtn = 4;
						SetDataLen(m_sdatlen);
						Set1363Packet();
					}
				}
				else if (m_cid2 == 0x48) // 设置参数
				{
					if (m_cid1 == 0x40)
					{
						set4048F(); // 交流瓶
					}
					else if (m_cid1 == 0x41)
					{
						set4148F(); // 整流模块
					}
					else if (m_cid1 == 0x42)
					{
						set4248F(); // 直流瓶
					}
					else if (m_cid1 == 0xE1)
					{
						setE148F(); // 系统
					}
					else if (m_cid1 == 0xE2)
					{
						setE248F(); // 直流瓶
					}
					else if (m_cid1 == 0xE3)
					{
						setE348F(); // 直流瓶
					}
				}
				else if (m_cid2 == 0x4D) // 获取设备时间
				{
					setXX4DF();
				}
				else if (m_cid2 == 0x4E) // 设置设备时间
				{
					setXX4EF();
				}
				else if (m_cid2 == 0x51) // 厂家信息
				{
					setXX51F();
				}
				else if (m_cid2 == 0xD2) // 扩展参数
				{
					if (m_cid1 == 0x40)
					{
						set40D2F();
					}
					else if (m_cid1 == 0xE1)
					{
						setE1D2();
					}
					else
					{
						m_rtn = 4;
						SetDataLen(m_sdatlen);
						Set1363Packet();
					}
				}
				else if (m_cid2 == 0xD4) // 获取告警记录
				{

					setXXD4F();
				}
				else if (m_cid2 == 0xD5) // 设备信息
				{
					if (m_cid1 == 0xE1)
					{
						setE1D5F();
					}
					else
					{
						m_rtn = 4;
						SetDataLen(m_sdatlen);
						Set1363Packet();
					}
				}
				else if (m_cid2 == 0xD6) // 获取时刻表
				{
					if (m_cid1 == 0x40)
					{
						set40D6F();
					}
				}
				else if (m_cid2 == 0xD7) // 设置时刻表
				{
					if (m_cid1 == 0x40)
					{
						set40D7F();
					}
				}
				else if (m_cid2 == 0xD8) // 校准电流，电压
				{

					setXXD8F();
				}
				else if (m_cid2 == 0xDD) // 设备信息设置
				{
					setXXDDF();
				}
				else // 无效CID2
				{
					m_rtn = 4;
					SetDataLen(m_sdatlen);
					Set1363Packet();
				}
			}
			//				  else if(m_BigVer==1)//初版协议F0
			//				  {
			//				 }
			//				  else if(m_BigVer==2)//铁塔协议2.0
			//				  {
			//				 }
		}
	}
	else if (m_ver == 0x12)
	{
		m_MyVer = 0x12;
		if (m_addr == monitor_addr) // 检查通信地址 若通信地址不正确时不返回数据
		{

			if (m_cid2 == 0x41) // 模拟量指令
			{
				if (m_cid1 == 0x40)
				{
					set4041(); // 交流瓶
				}
				else if (m_cid1 == 0x41)
				{
					set4141(); // 整流模块
				}
				else if (m_cid1 == 0x42)
				{
					set4241(); // 直流瓶
				}
				else if (m_cid1 == 0x43)
				{
					set4341(); // 光伏模块
					//                                                                 }else if(m_cid1==0xE1){ setE141();//系统
				}
				else if (m_cid1 == 0xE2)
				{
					setE241(); // 配电分路
				}
				//									 else if(m_cid1==0x4A)
				//									 {
				//										 set4A41();//锂电
				//									 }
				else // 无效CID2
				{
					m_rtn = 4;
					SetDataLen(m_sdatlen);
					Set1363Packet();
				}
			}
			else if (m_cid2 == 0x43) // 状态指令
			{
				if (m_cid1 == 0x40)
				{
					set4043(); // 交流瓶
				}
				else if (m_cid1 == 0x41)
				{
					set4143(); // 整流模块
				}
				else if (m_cid1 == 0x43)
				{
					set4343(); // 整流模块
				}
				//									 else if(m_cid1==0x4A)
				//									 {
				//										 set4A43();//锂电模块
				//									 }
				else // 无效CID2
				{
					m_rtn = 4;
					SetDataLen(m_sdatlen);
					Set1363Packet();
				}
			}
			else if (m_cid2 == 0x44) // 告警指令
			{
				if (m_cid1 == 0x40)
				{
					set4044(); // 交流瓶
				}
				else if (m_cid1 == 0x41)
				{
					set4144(); // 整流模块
				}
				else if (m_cid1 == 0x42)
				{
					set4244(); // 直流瓶
				}
				else if (m_cid1 == 0x43)
				{
					set4344(); // 光伏模块
				}
				//									else if(m_cid1==0xE1)
				//									{
				//										setE144();//系统
				//									 }
				else if (m_cid1 == 0xE2)
				{
					setE244(); // 配电分路
				}
				//									else if(m_cid1==0x4A)
				//									{
				//										set4A44();//锂电池
				//									}
				else // 无效CID2
				{
					m_rtn = 4;
					SetDataLen(m_sdatlen);
					Set1363Packet();
				}
			}
			else if (m_cid2 == 0x45) // 遥控指令
			{
				if (m_cid1 == 0x41)
				{
					set4145F(); // 整流模块
				}
				else if (m_cid1 == 0x43)
				{
					set4345F(); // 直流屏
				}
				else // 无效CID2
				{
					m_rtn = 4;
					SetDataLen(m_sdatlen);
					Set1363Packet();
				}
			}
			else if (m_cid2 == 0x46) // 获取参数
			{
				if (m_cid1 == 0x40)
				{
					set4046(); // 交流屏
					//                                                                 }else if(m_cid1==0x41){  set4146();//整流模块
				}
				else if (m_cid1 == 0x42)
				{
					set4246(); // 直流瓶
					//                                                                 }else if(m_cid1==0xE1){  setE146();//系统
				}
				else if (m_cid1 == 0xE2)
				{
					setE246(); // 配电分路
				}
				//									  else if(m_cid1==0x4A)
				//									 {
				//										 set4A46();//锂电
				//
				//									 }
				else // 无效CID2
				{
					m_rtn = 4;
					SetDataLen(m_sdatlen);
					Set1363Packet();
				}
			}
			else if (m_cid2 == 0x48) // 设置参数
			{
				if (m_cid1 == 0x40)
				{
					set4048(); // 交流瓶
				}
				else if (m_cid1 == 0x42)
				{
					set4248F(); // 直流屏
				}
				else if (m_cid1 == 0xE2)
				{
					setE248F(); // 用户下电参数
				}
				else // 无效CID2
				{
					m_rtn = 4;
					SetDataLen(m_sdatlen);
					Set1363Packet();
				}
			}
			else if (m_cid2 == 0x80)
			{
				set4280();
			}
			else if (m_cid2 == 0xA0)
			{
				setE1A0();
			}
			else if (m_cid2 == 0xA1)
			{
				setE1A1();
			}

			else if(m_cid2==0xA3)//获取配电单元参数
			{
				setE2A3();
			}
			else if(m_cid2==0xA4)
			{
				setE2A4();
			}
			else if(m_cid2==0xA5)
			{
				setE2A5();
			}
			//
			//							else if(m_cid2==0xA6)
			//							{
			//									setE2A6();
			//							}
			else if (m_cid2 == 0xA7)
			{
				set42A7();
			}
			else if (m_cid2 == 0xA8)
			{
				set42A8();
			}
			else if (m_cid2 == 0xA9)
			{
				set42A9();
			}
			else if (m_cid2 == 0xAA)
			{
				set42AA();
			}
			else if (m_cid2 == 0xAB)
			{
				set42AB();
			}
			//							else if(m_cid2==0xAC)
			//							{
			//									setE2AC();
			//							}
			//							else if(m_cid2==0xAD)
			//							{
			//									setE2AD();
			//							}

			else if (m_cid2 == 0x4D) // 获取设备时间
			{
				setXX4DF();
			}
			else if (m_cid2 == 0x4E) // 设置设备时间
			{
				setXX4EF();
			}
			else if (m_cid2 == 0x51) // 厂家信息
			{
				setXX51();
			}
			else if (m_cid2 == 0xD4) // 获取告警记录
			{

				setXXD4F();
			}
			else if (m_cid2 == 0xD8) // 校准电流，电压
			{

				setXXD8F();
			}
			else if (m_cid2 == 0xDD) // 设备信息设置
			{
				setXXDD();
			}
			else // 无效CID2
			{
				m_rtn = 4;
				SetDataLen(m_sdatlen);
				Set1363Packet();
			}
		}
	}
	else
	{
		m_rtn = 1; // rtn=1;版本号不对
		SetDataLen(m_sdatlen);
		Set1363Packet();
	}
}

///////////////////////////////////////////////////////////////////////////////////////////
////////////////获取模拟数据////////////////////////////////////////////////////////////////
void CYDT1363::set4041F(void)
{
	u8 command_group = 0;

	SetOneByteData(m_dataflag); // dataflag

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
		SetOneByteData(1); // 交流瓶数

	SetOneByteData(1); // 输入路数

	SetFourByteData((float)pgACmointor->st_Ua / 100); // A相电压
	SetFourByteData((float)pgACmointor->st_Ub / 100); // B相电压
	SetFourByteData((float)pgACmointor->st_Uc / 100); // C相电压
	SetFourByteData((float)pgACmointor->st_Frq / 10); // 频率

	SetOneByteData(4);										  // 自定义数
	SetFourByteData((float)pgACmointor->st_totalenergy / 10); // 市电电能
	SetFourByteData(0, 0x20);								  // 油机电能
	SetFourByteData(0, 0x20);								  // 输入功率
	SetFourByteData(0, 0x20);								  // 燃料余量

	SetFourByteData((float)pgACmointor->st_Ia / 100); // A相电流
	SetFourByteData((float)pgACmointor->st_Ib / 100); // B相电流
	SetFourByteData((float)pgACmointor->st_Ic / 100); // C相电流

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4141F(void)
{
	u8 tmplen = 0, moduleNum = 0;

	u16 *moduleCurr = (u16 *)pModuledata->GetDataAddr(CURRENT);
	s16 *moduleTemp = ((s16 *)pModuledata->GetDataAddr(TEMP));
	u16 *moduleAC = ((u16 *)pModuledata->GetDataAddr(VOLTAGE_AC));
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));

	SetOneByteData(m_dataflag);										 // dataflag
	SetFourByteData((float)(*((s16 *)&gpSysData[DCVOLTAGE])) / 100); // 直流电压

	tmplen = m_sdatlen; // 暂存模块数位置
	SetOneByteData(0);	// 临时写入模块数

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if (moduletype[i] == ACDC)
		{
			SetFourByteData((float)moduleCurr[i] / 100); // 输出电流
			SetOneByteData(2);							 // 自定义数
			SetFourByteData((float)moduleTemp[i] / 100); // 模块温度
			SetFourByteData((float)moduleAC[i] / 100);	 // 输出电流
			moduleNum++;
		}
	}

	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实模块数

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4241F(void)
{
	u8 command_group = 0;

	SetOneByteData(m_dataflag); // dataflag

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
		SetOneByteData(1); // 直流瓶数

	SetFourByteData((float)(*((s16 *)&gpSysData[DCVOLTAGE])) / 100); // 直流电压
	SetFourByteData((float)(*((s16 *)&gpSysData[USER_CURR])) / 10);	 // 负载总电流

	SetOneByteData(2);												 // 电池路数
	SetFourByteData((float)(*((s16 *)&gpSysData[BATT_CURR1])) / 10); // 电池1电流
	SetFourByteData((float)(*((s16 *)&gpSysData[BATT_CURR2])) / 10); // 电池2电流
	SetOneByteData(0);												 // 负载分路数0

	SetOneByteData(13);												 // F:自定P=12+Q Q=1 F0:自定P=12+Q+N Q=1 N=0
	SetFourByteData((float)(*((s16 *)&gpSysData[DCVOLTAGE])) / 100); // 电池电压

	float bkTime = 60 * (float)(*(u16 *)&gpSysData[BATT_SOC]) / 10000;
	bkTime = bkTime * gSetBattC;
	bkTime = bkTime / (float)(*((s16 *)&gpSysData[USER_CURR])) / 10;

	if (bkTime > 1440)
		bkTime = 1440;

	SetFourByteData(bkTime);													  // 电池后备时间
	SetFourByteData(((float)(*(u16 *)&gpSysData[BATT_SOC])) / 10000 * gSetBattC); // 电池剩余容量Ah
	SetFourByteData(1);															  // 电池温度数Q
	SetFourByteData((float)*((s16 *)(&gpSysData[ENV_TEMP])) / 100);				  // 电池温度

	if (gprotocol == 0) // h52c0_F0
	{
		SetFourByteData(0);												 // 分路数取0
		SetFourByteData((float)(*((s16 *)&gpSysData[RECT_CURR])) / 10);	 // 整流器电流
		SetFourByteData((float)(*((s16 *)&gpSysData[SOLAR_CURR])) / 10); // 光伏电流
		SetFourByteData(0, 0x20);										 // 风机电流
		SetFourByteData(0, 0x20);										 // 燃料电池电流
		SetFourByteData(0, 0x20);										 // 光伏发电量
		SetFourByteData(0, 0x20);										 // 风机发电量
		SetFourByteData(0, 0x20);										 // 燃料电池发电量
	}
	else // h52c0_F
	{
		SetFourByteData((float)(*((s16 *)&gpSysData[RECT_CURR])) / 10);	 // 整流器电流
		SetFourByteData((float)(*((s16 *)&gpSysData[SOLAR_CURR])) / 10); // 光伏电流
		SetFourByteData(0, 0x20);										 // 风机电流
		SetFourByteData(0, 0x20);										 // 燃料电池电流
		SetFourByteData(0, 0x20);										 // 光伏发电量
		SetFourByteData(0, 0x20);										 // 风机发电量
		SetFourByteData(0, 0x20);										 // 燃料电池发电量
		SetFourByteData(0, 0x20);										 // 负载总用电量
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4341F(void)
{
	u8 tmplen = 0, moduleNum = 0;

	u16 *moduleVotl = ((u16 *)pModuledata->GetDataAddr(VOLTAGE));
	u16 *moduleCurr = (u16 *)pModuledata->GetDataAddr(CURRENT);
	s16 *moduleTemp = ((s16 *)pModuledata->GetDataAddr(TEMP));
	u16 *moduleAC = ((u16 *)pModuledata->GetDataAddr(VOLTAGE_AC));
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));

	SetOneByteData(m_dataflag); // dataflag

	tmplen = m_sdatlen; // 暂存模块数位置
	SetOneByteData(0);	// 临时写入模块数

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if (moduletype[i] == DCDC)
		{
			SetFourByteData((float)moduleVotl[i] / 100); // 直流电压
			SetFourByteData((float)moduleCurr[i] / 100); // 输出电流
			SetOneByteData(2);							 // 自定义数
			SetFourByteData((float)moduleTemp[i] / 100); // 模块温度
			SetFourByteData((float)moduleAC[i] / 100);	 // 输出电流
			moduleNum++;
		}
	}

	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实模块数

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE141F(void)
{
	SetOneByteData(m_dataflag);										   // dataflag
	SetFourByteData((float)(*((s16 *)&gpSysData[ENV_TEMP])) / 100);	   // 环境温度
	SetFourByteData((float)(*((s16 *)&gpSysData[HUMIDITY])));		   // 相对湿度
	SetFourByteData((float)pModule->m_smrCount * gMaxModuleCurr / 10); // 整流模块总容量
	SetFourByteData((float)pModule->m_scrCount * gMaxModuleCurr / 10); // 光伏模块总容量
	SetFourByteData(gSetBattC);										   // 电池总容量
	SetFourByteData((float)(*((s16 *)&gpSysData[BATT_SOC])) / 100);	   // SOC
	SetFourByteData(100);											   // SOH
	SetFourByteData(0);												   // 电池连续放电时间 min
	SetFourByteData(100);											   // 市电连续供电时间 s
	SetFourByteData(0, 0x20);										   // 油机连续供电时间 min
	SetFourByteData(0, 0x20);										   // 光伏连续供电时间 min

	if (gprotocol != 0) // h52c0_F
	{
		SetFourByteData(0, 0x20); // 尖峰累计用电量
		SetFourByteData(0, 0x20); // 高峰累计用电量
		SetFourByteData(0, 0x20); // 平时累计用电量
		SetFourByteData(0, 0x20); // 低谷累计用电量
		SetFourByteData(0, 0x20); // 尖峰累计电费
		SetFourByteData(0, 0x20); // 高峰累计电费
		SetFourByteData(0, 0x20); // 平时累计电费
		SetFourByteData(0, 0x20); // 低谷累计电费
		SetFourByteData(0, 0x20); // 累计收益
		SetFourByteData(0, 0x20); // PUE
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE241F(void)
{
	u8 command_group = 0;

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
	{
		SetOneByteData(m_dataflag); // dataflag
		if (usart3ConnetTimeOut > 0)
		{
			SetOneByteData(4); // 4个用户分路
			for (u8 i = 0; i < 4; i++)
			{
				SetFourByteData((float)gDCdistribution.pst_I[i] / 10);		// 租户电流//SetFourByteData(0);//用户电流
				SetOneByteData(1);											// 自定义数
				SetFourByteData((float)gDCdistribution.pst_enerqy[i] / 10); // 租户电能SetFourByteData(0);//累计用电量
			}
		}
		else if (usart3ConnetTimeOut == 0)
		{
			SetOneByteData(2); // 4个用户分路
			for (u8 i = 0; i < 2; i++)
			{
				SetFourByteData((float)gDCdistribution.pst_I[4 + i] / 10);		// 租户电流//SetFourByteData(0);//用户电流
				SetOneByteData(1);												// 自定义数
				SetFourByteData((float)gDCdistribution.pst_enerqy[4 + i] / 10); // 租户电能SetFourByteData(0);//累计用电量
			}
		}
	}
	else if ((command_group > 0) && (command_group <= 4)) // command_group有效取值 1--4（返回单分路）
	{
		if (usart3ConnetTimeOut > 0)
		{
			SetOneByteData(m_dataflag);													// dataflag
			SetFourByteData((float)gDCdistribution.pst_I[command_group - 1] / 10);		// 租户电流// SetFourByteData(0);//用户电流
			SetOneByteData(1);															// 自定义数
			SetFourByteData((float)gDCdistribution.pst_enerqy[command_group - 1] / 10); // 租户电能// SetFourByteData(0);//累计用电量
		}
		else if ((usart3ConnetTimeOut == 0) && (command_group <= 2))
		{
			SetOneByteData(m_dataflag);														// dataflag
			SetFourByteData((float)gDCdistribution.pst_I[4 + command_group - 1] / 10);		// 租户电流// SetFourByteData(0);//用户电流
			SetOneByteData(1);																// 自定义数
			SetFourByteData((float)gDCdistribution.pst_enerqy[4 + command_group - 1] / 10); // 租户电能// SetFourByteData(0);//累计用电量
		}
		else // 不在请读求范围内
		{
			m_rtn = 6;
		}
	}
	else // 不在请读求范围内
	{
		m_rtn = 6;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE341F(void)
{
	SetOneByteData(m_dataflag);										   // dataflag	
	L_Voltage_A=pgACmointor->st_Ua*1732/1000;
	L_Voltage_B=pgACmointor->st_Ub*1732/1000;
	L_Voltage_C=pgACmointor->st_Uc*1732/1000;	
	u8 *prateI = ((u8 *)pModuledata->GetDataAddr(MODULE_RATE_I));	
	u32 *P_pdata =((u32 *)pModuledata->GetDataAddr(POWER));	
	SRC=*prateI*ModuleOnlineMessage[2];
	RMSC=*prateI;
	Overall_Load=*((u16 *)&gpSysData[USER_CURR])*10/SRC;//整机负载百分比
	uint32_t P_data=0;
	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
	 P_data+=P_pdata[i]/10;	//100倍
	}	
	CE=*((u16 *)&gpSysData[DCVOLTAGE])*(*((u16 *)&gpSysData[LOADCURR]))*10/P_data;
	SetFourByteData((float)L_Voltage_A / 100); // A相电压
	SetFourByteData((float)L_Voltage_B / 100); // B相电压
	SetFourByteData((float)L_Voltage_C / 100); // C相电压	
	
		SetFourByteData((float)SRC);             //系统额定容量
		SetFourByteData((float)RMSC);	           //整流模块额定容量
		SetFourByteData((float)Overall_Load);	   //整机负载百分比
		SetFourByteData((float)CE);	             //转换效率	
	SetDataLen(m_sdatlen);
	Set1363Packet();	
}
///////////////////获取状态量///////////////////////////////////////////////////////////////
void CYDT1363::set4043F(void)
{
	u8 command_group = 0;

	SetOneByteData(m_dataflag); // dataflag

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
		SetOneByteData(1); // 交流瓶数

	SetOneByteData(1); // 输出开关数
	// SetOneByteData(0);//开关M状态
	SetOneByteSwitchStatus(1, acAlarmV[6]); // 交流输输开关状态
	SetOneByteData(1);						// 自定义P=1
	SetOneByteData(mod);					// 供电方式

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4143F(void)
{

	u8 *moduleOnoff = (u8 *)pModuledata->GetDataAddr(ONOFF);
	u8 *modulelimitcurr = (u8 *)pModuledata->GetDataAddr(LIMIT_CURR_STATUS);
	u8 *moduleph = (u8 *)pModuledata->GetDataAddr(PHASEPOSITION);
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));
	u8 tmplen = 0, moduleNum = 0;

	SetOneByteData(m_dataflag); // dataflag
	tmplen = m_sdatlen;			// 暂存模块数位置
	SetOneByteData(0);			// 临时写入模块数

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if (moduletype[i] == ACDC)
		{
			SetOneByteData(moduleOnoff[i]);		 // 模块开关机
			SetOneByteData(modulelimitcurr[i]);	 // 模块限流态
			SetOneByteData(gcourrentWorkStatus); // 模块充电状态
			SetOneByteData(1);					 // 自定义P=1
			// SetOneByteData(1,0x20);//模块防盗

			u8 phtmp = 0;
			if (moduleph[i] > 0)
			{
				phtmp = moduleph[i] % 3;
				if (phtmp == 0)
					phtmp = 3;
			}

			SetOneByteData(phtmp); // 模块相位
			moduleNum++;
		}
	}

	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实模块数

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4243F(void)
{
	u8 shavestatus = 0;

	if (gWorkShiftMode == 1)
	{
		if (ACRunMode == RUNNULL)
		{
			shavestatus = 0x00;
		}
		else if (ACRunMode == TroughMode) // 谷
		{
			shavestatus = 0x01;
		}
		else if (ACRunMode == NormalMode)
		{
			shavestatus = 0x02;
		}
		else if (ACRunMode == PeakMode)
		{
			shavestatus = 0x03;
		}

		else if (ACRunMode == SpikeMode)
		{
			shavestatus = 0x04;
		}
	}

	SetOneByteData(m_dataflag);			 // dataflag
	SetOneByteData(gcourrentWorkStatus); // 充电状态
	SetOneByteData(gSleepOnoff);		 // 节能状态
	SetOneByteData(gPeakShaveOnoff);	 // 削峰状态
	SetOneByteData(shavestatus);		 // 错峰时段

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set4343F(void)
{

	u8 *moduleOnoff = (u8 *)pModuledata->GetDataAddr(ONOFF);
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));
	u8 tmplen = 0, moduleNum = 0;

	SetOneByteData(m_dataflag); // dataflag
	tmplen = m_sdatlen;			// 暂存模块数位置
	SetOneByteData(0);			// 临时写入模块数

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if (moduletype[i] == DCDC)
		{
			SetOneByteData(moduleOnoff[i]); // 模块开关机
			SetOneByteData(0);				// 自定义P=0

			moduleNum++;
		}
	}

	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实模块数

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE143F(void)
{
	u8 dat[8];

	SetOneByteData(m_dataflag); // dataflag
	SetOneByteData(8);			// 数字输入数M
	for (u8 i = 0; i < 8; i++)
	{
		dat[i] = ((((u8)(pgh52c0->m_di._diData)) ^ 0xff) >> i) & 0x01;
		SetOneByteData(dat[i]); // 数字输入状态
	}
	if (gprotocol != 0) // h52c0_F
	{
		SetOneByteData(0); // 油箱数N=0
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE343F(void)
{
		SetOneByteData(m_dataflag); // dataflag
    SetOneByteData(gtmpCompEn); //温度补偿使能
		SetDataLen(m_sdatlen);
	  Set1363Packet();
}
///////////////////获取告警量///////////////////////////////////////////////////////////////
void CYDT1363::set4044F(void)
{
	u8 command_group = 0;

	SetOneByteData(m_dataflag); // dataflag

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
		SetOneByteData(1); // 交流瓶数

	SetOneByteData(1);									   // 输入路数
	SetOneByteSwitchStatus(acAlarmV[0], 1);				   // A相电压
	SetOneByteSwitchStatus(acAlarmV[1], 1);				   // B相电压
	SetOneByteSwitchStatus(acAlarmV[2], 1);				   // C相电压
	SetOneByteSwitchStatus(acAlarmV[3], 1);				   // 频率告警
	SetOneByteData(1);									   // 熔丝数
	SetOneByteSwitchStatus(acAlarmV[4], 1);				   // 熔丝1告警
	SetOneByteSwitchStatus(0xE1, (gWarnbit & 0x00100000)); // 防雷
	SetOneByteData(3);									   // 自定义数P=3
	SetOneByteSwitchStatus(acAlarmV[6], 1);				   // 交流主开关
	SetOneByteSwitchStatus(acAlarmV[7], 1);				   // 交流停电
	SetOneByteData(0);									   // 油机告警
	SetOneByteData(0);									   // A相电流告警
	SetOneByteData(0);									   // B相电流告警
	SetOneByteData(0);									   // C相电流告警

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4144F(void)
{
	u8 tmplen = 0, moduleNum = 0;
	u8 *moduleAlarm = (u8 *)pModuledata->GetDataAddr(WRANNING);
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));

	SetOneByteData(m_dataflag); // dataflag
	tmplen = m_sdatlen;			// 暂存模块数位置
	SetOneByteData(0);			// 临时写入模块数

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if (moduletype[i] == ACDC)
		{
			SetOneByteSwitchStatus(moduleAlarm[i], 1); // 模块故障

			if (gprotocol == 0) // h52c0_F0
			{
				SetOneByteData(1); // 自定义数
				SetOneByteData(0); // 通信故障
			}
			else // h52c0_F
			{
				SetOneByteData(2);		 // 自定义数
				SetOneByteData(0);		 // 通信故障
				SetOneByteData(1, 0x20); // 模块防盗
			}

			moduleNum++;
		}
	}

	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实模块数

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4244F(void)
{
	u8 command_group = 0;

	SetOneByteData(m_dataflag); // dataflag

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
		SetOneByteData(1); // 直流瓶数

	SetOneByteSwitchStatus(AlarmVolitage, 1);			   // 模块故障
	SetOneByteData(1);									   // 电池熔丝数
	SetOneByteSwitchStatus(0x03, (gWarnbit & 0x20000000)); // 电池熔丝
	SetOneByteData(0);									   // 负载熔丝数
	SetOneByteData(0);									   // 绝缘告警

	if (gprotocol == 0) // h52c0_F0
	{
		SetOneByteData(4);									   // 自定义P=3+N+R N=0 R=1
		SetOneByteSwitchStatus(0x80, (gWarnbit & 0x00000008)); // 电池下电
		SetOneByteData(1);									   // 电池温度数 R=1
		u8 battTmp = 0;
		if ((gWarnbit & 0x01000000) != 0) // 电池温度低
		{
			battTmp = 0x1;
		}
		else if ((gWarnbit & 0x02000000) != 0) // 电池温度高
		{
			battTmp = 0x02;
		}
		SetOneByteSwitchStatus(battTmp, 1); // 电池温度告警
		SetOneByteData(0);					// 分路下电数
	}
	else // h52c0_F
	{
		SetOneByteData(3);									   // 自定义P=2+N N=1
		SetOneByteSwitchStatus(0x80, (gWarnbit & 0x00000008)); // 电池下电
		SetOneByteData(1);									   // 电池温度数
		u8 battTmp = 0;
		if ((gWarnbit & 0x01000000) != 0) // 电池温度低
		{
			battTmp = 0x1;
		}
		else if ((gWarnbit & 0x02000000) != 0) // 电池温度高
		{
			battTmp = 0x02;
		}
		SetOneByteSwitchStatus(battTmp, 1); // 电池温度告警
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4344F(void)
{
	u8 tmplen = 0, moduleNum = 0;
	u8 *moduleAlarm = (u8 *)pModuledata->GetDataAddr(WRANNING);
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));

	SetOneByteData(m_dataflag); // dataflag
	tmplen = m_sdatlen;			// 暂存模块数位置
	SetOneByteData(0);			// 临时写入模块数

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if (moduletype[i] == DCDC)
		{
			SetOneByteSwitchStatus(moduleAlarm[i], 1); // 模块故障

			if (gprotocol == 0) // h52c0_F0
			{
				SetOneByteData(1); // 自定义数
				SetOneByteData(0); // 通信故障
			}
			else // h52c0_F
			{
				SetOneByteData(2);		 // 自定义数
				SetOneByteData(0);		 // 通信故障
				SetOneByteData(1, 0x20); // 模块防盗
			}
			moduleNum++;
		}
	}

	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实模块数

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE144F(void)
{
	SetOneByteData(m_dataflag); // dataflag
	u8 envTmp = 0;
	if ((gWarnbit & 0x01000000) != 0) // 环境温度告警
	{
		envTmp = 0x1;
	}
	else if ((gWarnbit & 0x02000000) != 0) // 环境温度高
	{
		envTmp = 0x02;
	}
	SetOneByteSwitchStatus(envTmp, 1);					   // 环境温度告警
	SetOneByteData(0);									   // 相对湿度告警
	SetOneByteSwitchStatus(0x01, (gWarnbit & 0x10000000)); // 门禁告警
	SetOneByteSwitchStatus(0x01, (gWarnbit & 0x08000000)); // 烟雾告警
	SetOneByteSwitchStatus(0x01, (gWarnbit & 0x04000000)); // 水浸告警
	if (gprotocol != 0)									   // h52c0_F
	{
		SetOneByteData(0); // 油箱数M=0
	}
	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE244F(void)
{
	u8 command_group = 0;

	u8 *pDC8data = gDCdistribution.pst_status;

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
	{

		SetOneByteData(m_dataflag); // dataflag

		u8 downChNum = 4;
		if (gSetExternDo == 0) // 未使用扩展Do
		{
			downChNum = 4;
		}
		else if (gSetExternDo == 1) // 使用扩展Do
		{
			downChNum = 2;
		}

		SetOneByteData(downChNum); // 2个用户分路
		for (u8 i = 0; i < downChNum; i++)
		{
			SetOneByteSwitchStatus(0x80, (pDC8data[i] & 0x00000001)); // 下电告警
			SetOneByteSwitchStatus(0x03, (pDC8data[i] & 0x00000080)); // 断路器告警
			if (gprotocol == 0)										  // h52c0_F0
			{

				SetOneByteData(0); // 自定义数
			}
		}
	}
	else if ((command_group > 0) && (command_group <= 4)) // command_group有效取值 1--4（返回单分路）
	{
		SetOneByteData(m_dataflag);												  // dataflag
		SetOneByteSwitchStatus(0x80, (pDC8data[command_group - 1] & 0x00000001)); // 下电告警
		SetOneByteSwitchStatus(0x03, (pDC8data[command_group - 1] & 0x00000080)); // 断路器告警
		if (gprotocol == 0)														  // h52c0_F0
		{

			SetOneByteData(0); // 自定义数
		}
	}
	else // 不在请读求范围内
	{
		m_rtn = 6;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE344F(void)
{
	u8 tmplen = 0, moduleNum = 0;
	SetOneByteData(m_dataflag); // dataflag
 // 电池充电过流告警
  if(*((s16 *)&gpSysData[TOTAL_BATTI])>Over_ChargeCurrent)
		BCO_Alarm = 1;
	else
		BCO_Alarm = 0;
 //电池放电不平衡告警	
  if(battGroud==1)
	{		
    BDI_Alarm=0;	
	}
	else
	{
		s16 Batt_Current1=*((s16 *)&gpSysData[BATT_CURR1]);
		s16 Batt_Current2=*((s16 *)&gpSysData[BATT_CURR2]);
	  if(((Batt_Current2-Batt_Current1)>BDIAlarmValue||(Batt_Current1-Batt_Current2)>BDIAlarmValue)&&Batt_Current2<0&&Batt_Current1<0)
			BDI_Alarm=1;
		else
			BDI_Alarm=0;
	}
//电池剩余容量低	
	if((*((u16 *)&gpSysData[BATT_SOC]))<LowSOC)
		SOC_Low=1;
	else
		SOC_Low=0;
//负载电流过高
if((*((s16 *)&gpSysData[USER_CURR]))>HighLoadCurr)
	LCO_Alarm=1;
else 
	LCO_Alarm=0;

	SetOneByteSwitchStatus(BCO_Alarm, 1);			 // 电池充电过流告警
	SetOneByteSwitchStatus(BDI_Alarm, 1);			 //电池放电不平衡告警
	SetOneByteSwitchStatus(BTC_Low, 1);        //电池总容量过低告警
	SetOneByteSwitchStatus(SOC_Low, 1);			   //电池剩余容量过低告警
	SetOneByteSwitchStatus(LCO_Alarm, 1);			 //负载电流过高告警		
	SetOneByteData(0);		 // 直流屏通讯中断告警
	SetOneByteData(0);	   //监控模块故障告警
	SetOneByteData(0);		 //市电切换失败故障告警
	SetOneByteData(0);	   //交流屏通讯中断告警

	tmplen = m_sdatlen;			// 暂存模块数位置
	SetOneByteData(0);			// 临时写入模块数
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));
	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if (moduletype[i] == ACDC)
		{
        SetOneByteSwitchStatus((MAlarm_Fan>>i)&1u,1);  //模块风扇告警
        SetOneByteSwitchStatus((MAlarm_V_H>>i)&1u,1);	 //模块过压告警		
        SetOneByteSwitchStatus((MAlarm_TempH>>i)&1u,1);//模块过温告警
			moduleNum++;
		}
	}
	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实模块数

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
///////////////////获取参数///////////////////////////////////////////////////////////////
void CYDT1363::set4046F(void)
{
	SetFourByteData((float)gInOverVLimit / 100); // 电压告警上限
	SetFourByteData((float)gInOwrVLimit / 100);	 // 电压告警下限
	SetFourByteData((float)gInOverILimit / 100); // 电流告警上限
	SetFourByteData((float)gOverFLimit / 100);	 // 频率上限
	SetFourByteData((float)gOwrFLimit / 100);	 // 频率下限
	SetOneByteData(5);							 // 自定义数P=5
	SetFourByteData(0, 0x20);					 // 油机额定功率
	SetFourByteData(0, 0x20);					 // 燃料余量下限
	SetFourByteData(0, 0x20);					 // 燃料箱额定容量
	SetFourByteData(0, 0x20);					 // 发电机启动时间
	SetFourByteData(0, 0x20);					 // 发电机关闭时间

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4146F(void)
{
	SetFourByteData((float)gMaxModuleCurr / 10);  // 电压告警上限
	SetFourByteData((float)gsleepLoadRate);		  // 休眠负载率
	SetFourByteData((float)gsleepWakeupLoadRate); // 唤醒负载率
	SetFourByteData(47);						  // 退出休眠电压
	SetFourByteData(gsleepStartDelay);			  // 退出休眠电压
	if (gprotocol != 0)							  // h52c0_F
	{
		SetFourByteData(90); // 最佳负载率
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4246F(void)
{
	SetFourByteData((float)gOutOverVLimit / 100);	   // 电压告警上限
	SetFourByteData((float)gOutOwrVLimit / 100);	   // 电压告警下限
	SetOneByteData(23);								   // 自定义P=22+Q Q=1
	SetFourByteData(1);								   // 电池组数量 Q
	SetFourByteData((float)gSetBattC);				   // 电池容量
	SetFourByteData((float)gSetfloatV / 100);		   // 浮充电压
	SetFourByteData((float)gSetBattLimitPerC / 100);   // 充电限流系数
	SetFourByteData((float)ghtemp / 100);			   // 电池温度上限
	SetFourByteData((float)(*(s16 *)(&gltemp)) / 100); // 电池温度下限
	SetFourByteData((float)gSleepOnoff);			   // 休眠节能功能
	SetFourByteData((float)gsleepMinCount);			   // 最少开机模块数
	SetFourByteData((float)gsleepTurnPeriod / 24);	   // 模块轮换周期 天
	SetFourByteData((float)gsleepBattTestTime);		   // 电池检测持续时间(分钟)
	SetFourByteData((float)gbattDownMod);			   // 电池下电模式
	if (gbattDownMod == 0)
	{
		SetFourByteData(0); // 下电禁止
	}
	else
	{
		SetFourByteData(1);
		; // 下电使能
	}
	SetFourByteData((float)gdownV / 100);	   // 电池下电电压
	SetFourByteData((float)gbattDownTime);	   // 电池下电时间
	SetFourByteData((float)gAutoBootEnable);   // 周期均充功能
	SetFourByteData((float)gSetequalV / 100);  // 均充电压
	SetFourByteData((float)gAutoPeriod);	   // 均充周期
	SetFourByteData((float)gtestPeriodEnable); // 周期测试功能
	SetFourByteData((float)gtestV / 100);	   // 测试终止电压
	SetFourByteData((float)gtestPeriod);	   // 电池测试周期
	SetFourByteData((float)gtestTimeout / 10); // 测试终止时间
	SetFourByteData(0, 0x20);				   // 电池备电模式  不支持
	if (gprotocol != 0)						   // h52c0_F
	{
		SetFourByteData(1, 0x20); // 负载下电模式  不支持
	}
	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE146F(void)
{
	SetFourByteData((float)ghtemp / 100);			   // 环境温度上限
	SetFourByteData((float)(*(s16 *)(&gltemp)) / 100); // 环境温度下限
	SetFourByteData(0, 0x20);						   // 相对湿度上限
	SetFourByteData(0, 0x20);						   // 相对湿度下限
	SetFourByteData(9600);							   // 串口波特率
	SetFourByteData(monitor_addr);					   // 设备地址
	SetFourByteData(ipPort);						   // 透传端口
	SetFourByteData(0, 0x20);						   // Modbus端口
	SetFourByteData(1 - gbeeEnable);				   // 告警声禁止
	SetFourByteData(gGetEnergyDay);					   // 自动抄表日
	SetFourByteData(0, 0x20);						   // 自动抄表时间
	SetFourByteData(0, 0x20);						   // 动控制维持时间
							  // IPv4地址
	SetOneByteData(gIP[0]);
	SetOneByteData(gIP[1]);
	SetOneByteData(gIP[2]);
	SetOneByteData(gIP[3]);
	// 子网掩码
	SetOneByteData(gMask[0]);
	SetOneByteData(gMask[1]);
	SetOneByteData(gMask[2]);
	SetOneByteData(gMask[3]);
	// 默认网关
	SetOneByteData(gGW[0]);
	SetOneByteData(gGW[1]);
	SetOneByteData(gGW[2]);
	SetOneByteData(gGW[3]);
	SetFourByteData(0, 0x20); // 主DNS
	SetFourByteData(0, 0x20); // 备用DNS
	for (u8 i = 0; i < 20; i++)
	{
		SetOneByteData(1, 0x20); // 业主名称
	}

	for (u8 i = 0; i < 20; i++)
	{
		SetOneByteData(1, 0x20); // 资产编号
	}

	for (u8 i = 0; i < 20; i++)
	{
		SetOneByteData(1, 0x20); // 站点名称
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::setE246F(void)
{
	u8 command_group = 0;
	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
	{
		u8 downChNum = 4;
		if (gSetExternDo == 0) // 未使用扩展Do
		{
			downChNum = 4;
		}
		else if (gSetExternDo == 1) // 使用扩展Do
		{
			downChNum = 2;
		}

		SetOneByteData(downChNum); // 2个用户分路
		for (u8 i = 0; i < downChNum; i++)
		{
			if (gDcParam0[i].st_downModle > 0)
			{
				SetFourByteData(1); // 允许下电
			}
			else
			{
				SetFourByteData(0); // 禁止下电
			}

			SetFourByteData((float)gDcParam1[i].st_LDDelay / 10);	 // 下电时间
			SetFourByteData((float)gDcParam0[i].st_LDVoltage / 100); // 下电电压
			SetOneByteData(2);										 // 自定义数P=2
			SetFourByteData(0);										 // 保留
			SetFourByteData(0);										 // 保留
		}
	}
	else if ((command_group >= 1) && (command_group <= 4)) // command_group有效取值 1--2（返回单分路）
	{
		if (gDcParam0[command_group - 1].st_downModle > 0)
		{
			SetFourByteData(1); // 允许下电
		}
		else
		{
			SetFourByteData(0); // 禁止下电
		}

		SetFourByteData((float)gDcParam1[command_group - 1].st_LDDelay / 10);	 // 下电时间
		SetFourByteData((float)gDcParam0[command_group - 1].st_LDVoltage / 100); // 下电电压
		SetOneByteData(2);														 // 自定义数P=2
		SetFourByteData(0);														 // 保留
		SetFourByteData(0);														 // 保留
	}
	else // 不在请读求范围内
	{
		m_rtn = 6;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE346F(void)
{
	SetFourByteData((float)gtmpFactor16); //温度补偿系数
	SetDataLen(m_sdatlen);
	Set1363Packet();	
}
///////////////////设置参数///////////////////////////////////////////////////////////////
void CYDT1363::set4048F(void)
{
	u32 cmd_dat = 0;
	u8 cmd_type = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex32L(&cmd_dat, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	};

	if (cmd_type == 0x80) // 交流电压高阀值
	{
		gInOverVLimit = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gInOverVLimit);
	}
	else if (cmd_type == 0x81) // 交流电压低阀值
	{
		gInOwrVLimit = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gInOwrVLimit);
	}
	else if (cmd_type == 0x82) // 交流电流高阀值
	{
		gInOverILimit = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gInOverILimit);
	}
	else if (cmd_type == 0x83) // 交流频率高阀值
	{
		gOverFLimit = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gOverFLimit);
	}
	else if (cmd_type == 0x84) // 交流频率低阀值
	{
		gOwrFLimit = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gOwrFLimit);
	}
	else if (cmd_type == 0xA0) // 油机额定功率（保留）
	{
	}
	else if (cmd_type == 0xD0) // 燃料余量下限
	{
	}
	else if (cmd_type == 0xD1) // 燃料箱额定容量
	{
	}
	else if (cmd_type == 0xD2) // 发电机启动时间
	{
	}
	else if (cmd_type == 0xD3) // 发电机关闭时间
	{
	}
	else // 无效命令
	{
		m_rtn = 5;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4148F(void)
{
	u32 cmd_dat = 0;
	u8 cmd_type = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex32L(&cmd_dat, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	};

	if (cmd_type == 0x80) // 模块限流值
	{
		gMaxModuleCurr = *((float *)&cmd_dat) * 10;
		pgh52c0->savePara(&gMaxModuleCurr);
	}
	else if (cmd_type == 0x81) // 进入休眠负载率
	{
		gsleepLoadRate = *((float *)&cmd_dat);
		pgh52c0->savePara(&gsleepLoadRate);
	}
	else if (cmd_type == 0x82) // 退出休眠负载率
	{
		gsleepWakeupLoadRate = *((float *)&cmd_dat);
		pgh52c0->savePara(&gsleepLoadRate);
	}
	else if (cmd_type == 0x83) // 退出休眠电压
	{
	}
	else if (cmd_type == 0x84) // 启动休眠延迟
	{
		gsleepStartDelay = *((float *)&cmd_dat);
	}
	else // 无效命令
	{
		m_rtn = 5;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4248F(void)
{
	u32 cmd_dat = 0;
	u8 cmd_type = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex32L(&cmd_dat, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	}

	if (cmd_type == 0x80) // 直流电压高阀值
	{
		gOutOverVLimit = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gOutOverVLimit);
	}
	else if (cmd_type == 0x81) // 直流电压低阀值
	{
		gOutOwrVLimit = *((float *)&cmd_dat) * 100;
		goutPutOwrV = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gOutOwrVLimit); // 电池电压低
		pgh52c0->savePara(&goutPutOwrV);   // 电池电压低
	}
	else if (cmd_type == 0xA0) // 电池组1容量
	{
		gSetBattC = *((float *)&cmd_dat);
		pgh52c0->savePara(&gSetBattC);
		pbattCap->ReSetCap();
	}
	else if (cmd_type == 0xA8) // 浮充电压
	{
		gSetfloatV = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gSetfloatV);
	}
	else if (cmd_type == 0xA9) // 电池充电系数
	{
		gSetBattLimitPerC = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gSetBattLimitPerC);
	}
	else if (cmd_type == 0xAA) // 电流温度高
	{
		ghtemp = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&ghtemp);
	}
	else if (cmd_type == 0xAB) // 电流温度低
	{
		*((s16 *)&gltemp) = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gltemp);
	}
	else if (cmd_type == 0xAE) // 节能
	{
		gSleepOnoff = (u8)(*((float *)&cmd_dat));
		pgh52c0->savePara(&gSleepOnoff);
	}
	else if (cmd_type == 0xAF) // 最小开机数
	{
		gsleepMinCount = (u8)(*((float *)&cmd_dat));
		pgh52c0->savePara(&gsleepMinCount);
	}
	else if (cmd_type == 0xB0) // 轮换周期
	{

		gsleepTurnPeriod = (*((float *)&cmd_dat)) * 24;
		pMonitor->m_sleepTurnPeriodCount = gsleepTurnPeriod * TURN_TIME;
		pgh52c0->savePara(&gsleepTurnPeriod);
	}
	else if (cmd_type == 0xB1) // 电池测试时长
	{
		gsleepBattTestTime = (u16)(*((float *)&cmd_dat));
		pgh52c0->savePara(&gsleepBattTestTime);
	}
	else if (cmd_type == 0xB2) // 下电模式
	{
		gbattDownMod = (u8)(*((float *)&cmd_dat));
		pgh52c0->savePara(&gbattDownMod);
	}
	else if (cmd_type == 0xB3) // 下电使能
	{
	}
	else if (cmd_type == 0xB4) // 下电电压
	{
		gdownV = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gdownV);
	}
	else if (cmd_type == 0xB5) // 下电时间
	{
		gbattDownTime = (u16)(*((float *)&cmd_dat));
		pgh52c0->savePara(&gbattDownTime);
	}
	else if (cmd_type == 0xB6) // 周期均充使能
	{
		gAutoBootEnable = (u8)(*((float *)&cmd_dat));
		pgh52c0->savePara(&gAutoBootEnable);
	}
	else if (cmd_type == 0xB7) // 均充电压
	{
		gSetequalV = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gSetequalV);
	}
	else if (cmd_type == 0xB8) // 均充周期
	{
		gAutoPeriod = *((float *)&cmd_dat);
		pMonitor->m_Autobootcount = 86400 * gAutoPeriod;
		pgh52c0->savePara(&gAutoPeriod);
	}
	else if (cmd_type == 0xB9) // 电池周期测试使能
	{
		gtestPeriodEnable = (u8)(*((float *)&cmd_dat));
		pgh52c0->savePara(&gtestPeriodEnable);
	}
	else if (cmd_type == 0xBA) // 测试终止电压
	{
		gtestV = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gtestV);
	}

	else if (cmd_type == 0xBB) // 测试周期
	{
		gtestPeriod = (*((float *)&cmd_dat));
		pgh52c0->savePara(&gtestPeriod);
	}
	else if (cmd_type == 0xBC) // 测试终止时间
	{
		gtestTimeout = *((float *)&cmd_dat) * 10; // 页面以小时表示，因些"*60",变为分钟
		pgh52c0->savePara(&gtestTimeout);
	}
	else if (cmd_type == 0xBD) // 电池备电模式
	{
		//								    gSinglePhase =1- (u8)(*((float*)&cmd_dat));
		//
		//								     pgh52c0->savePara(&gSinglePhase);
	}
	else if (cmd_type == 0xBE) // 负载下电模式
	{
	}
	else // 无效命令
	{
		m_rtn = 5;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE148F(void)
{
	u32 cmd_dat = 0;
	u8 cmd_type = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex32L(&cmd_dat, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	}

	if (cmd_type == 0xA0) // 串口波特率
	{
	}
	else if (cmd_type == 0xA1) // 设备地址
	{
	}
	else if (cmd_type == 0xA2) // 1363透传端口
	{
		ipPort = (*((float *)&cmd_dat));
		pgh52c0->savePara(&ipPort);
	}
	else if (cmd_type == 0xA4) // 告警蜂鸣器
	{
		gbeeEnable = (u8)(*((float *)&cmd_dat));
		pgh52c0->savePara(&gbeeEnable);
	}
	else if (cmd_type == 0xA5) // 自动抄表日期
	{
		gGetEnergyDay = (u8)(*((float *)&cmd_dat));
		pgh52c0->savePara(&gGetEnergyDay);
	}
	else if (cmd_type == 0xA8) // IPv4地址
	{
		u8 tmp8 = 0;
		if (AsciitoHex(&tmp8, &m_recvdata[2]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gIP[0] = tmp8;
		if (AsciitoHex(&tmp8, &m_recvdata[4]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gIP[1] = tmp8;
		if (AsciitoHex(&tmp8, &m_recvdata[6]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gIP[2] = tmp8;
		if (AsciitoHex(&tmp8, &m_recvdata[8]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gIP[3] = tmp8;

		gnetwork.OsRest();
	}
	else if (cmd_type == 0xA9) // 子网掩码
	{
		u8 tmp8 = 0;
		if (AsciitoHex(&tmp8, &m_recvdata[2]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gMask[0] = tmp8;
		if (AsciitoHex(&tmp8, &m_recvdata[4]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gMask[1] = tmp8;
		if (AsciitoHex(&tmp8, &m_recvdata[6]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gMask[2] = tmp8;
		if (AsciitoHex(&tmp8, &m_recvdata[8]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gMask[3] = tmp8;

		gnetwork.OsRest();
	}
	else if (cmd_type == 0xAA) // 默认网关
	{
		u8 tmp8 = 0;
		if (AsciitoHex(&tmp8, &m_recvdata[2]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gGW[0] = tmp8;
		if (AsciitoHex(&tmp8, &m_recvdata[4]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gGW[1] = tmp8;
		if (AsciitoHex(&tmp8, &m_recvdata[6]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gGW[2] = tmp8;
		if (AsciitoHex(&tmp8, &m_recvdata[8]) == 0)
		{
			ReturnVailData(6);
			return;
		} // 无效命令;
		gGW[3] = tmp8;

		gnetwork.OsRest();
	}
	else // 无效命令
	{
		m_rtn = 5;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE248F(void)
{
	u32 cmd_dat = 0;
	u8 cmd_type = 0;
	u8 command_group = 0;

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex(&cmd_type, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex32L(&cmd_dat, &m_recvdata[4]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;

	if ((command_group >= 1) && (command_group <= 4)) // command_group有效取值 1--2（返回单分路）
	{

		if (cmd_type == 0x80) // 铁塔A协议 通道号2453 本地下电1使能
		{

			gDcParam0[command_group - 1].st_downModle = (u8)(*((float *)&cmd_dat)); // 设置下电使能   0，禁能，>0使能
			pgh52c0->savePara((u16 *)&gDcParam0[command_group - 1] + 0);			// 指向st_downModle位置//写入E2ROM
		}
		else if (cmd_type == 0x81)
		{

			downDelayTimeMin = (u16)(*((float *)&cmd_dat) * 10);
			gDcParam1[command_group - 1].st_LDDelay = downDelayTimeMin;	 // 设置下电时间
			pgh52c0->savePara((u16 *)&gDcParam1[command_group - 1] + 2); // 指st_LDDelay位置	//写入E2ROM
		}
		else if (cmd_type == 0x82)
		{

			downVoltageLimit = *((float *)&cmd_dat) * 100;

			gDcParam0[command_group - 1].st_LDVoltage = downVoltageLimit; // 设置下电电压
			pgh52c0->savePara((u16 *)&gDcParam0[command_group - 1] + 3);  // 指st_LDVoltage位置		//写入E2ROM
		}
		else // 无效命令
		{
			m_rtn = 5;
		}
	}
	else // 无效数据
	{
		m_rtn = 6;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE348F(void)
{
	u32 cmd_dat = 0;
	u8 cmd_type = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex32L(&cmd_dat, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	}
	
	if (cmd_type == 0x80) // 温度补偿系数
	{
		gtmpFactor16= (u16)(*((float *)&cmd_dat));
		pgh52c0->savePara(&gtmpFactor16);
	}
	else
			m_rtn = 6;
	SetDataLen(m_sdatlen);
	Set1363Packet();	
}
////////////////////遥控/////////////////////////////////////////////
void CYDT1363::set4145F(void)
{

	u8 cmd_type = 0;
	u8 cmd_id = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex(&cmd_id, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;

	if (cmd_type == 0x10) // 转均充
	{
		pMonitor->m_workMode = EQUAL_MOD;
	}
	else if (cmd_type == 0x1F) // 转浮充
	{
		pMonitor->m_workMode = FLOAT_MOD;
	}
	else if (cmd_type == 0x11) // 转测试
	{
		pMonitor->m_workMode = TEST_MOD;
	}
	else if (cmd_type == 0x20) // 开机
	{

		if ((cmd_id > ModuleOnlineMessage[2]) || (cmd_id == 0))
		{
			m_rtn = 6;
		}
		else
		{
			pcanruleln->SetModuleOnOff(cmd_id, 0);
		}
	}
	else if (cmd_type == 0x2F) // 关机
	{
		if ((cmd_id > ModuleOnlineMessage[2]) || (cmd_id == 0))
		{
			m_rtn = 6;
		}
		else
		{
			pcanruleln->SetModuleOnOff(cmd_id, 1);
		}
	}
	else
	{
		m_rtn = 6;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4345F(void)
{
	u8 cmd_type = 0;
	u8 cmd_id = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex(&cmd_id, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;

	if (cmd_type == 0x10) // 开机
	{

		if ((cmd_id > ModuleOnlineMessage[2]) || (cmd_id == 0))
		{
			m_rtn = 6;
		}
		else
		{
			pcanruleln->SetModuleOnOff(cmd_id, 0);
		}
	}
	else if (cmd_type == 0x1F) // 关机
	{
		if ((cmd_id > ModuleOnlineMessage[2]) || (cmd_id == 0))
		{
			m_rtn = 6;
		}
		else
		{
			pcanruleln->SetModuleOnOff(cmd_id, 1);
		}
	}
	else
	{
		m_rtn = 6;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE145F(void)
{
	u8 cmd_type = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;

	if (cmd_type == 0xF0)
	{
		SoftReset(); // 复位系统
	}
	else
	{
		m_rtn = 6;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE345F(void)
{
	u8 cmd_type = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (cmd_type == 0x10)
	{
	gtmpCompEn =1;
	pgh52c0->savePara(&gtmpCompEn);	//温度补偿开启
	}	
	else if(cmd_type == 0x1F)
	{
	gtmpCompEn =0;
	pgh52c0->savePara(&gtmpCompEn);		//温度补偿关闭
	}
	else if(cmd_type == 0x20)
	{
			BTC_Low = 0;//清除告警		
	}
	else
	{
		m_rtn = 6;
	}
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

////////////////////获取扩展参数/////////////////////////////////////

void CYDT1363::set40D2F(void)
{
	SetTowByeteData(gSetBattLimitPerCSpike);  // 尖峰充电系数
	SetTowByeteData(gSetBattLimitPerCPeak);	  // 高峰充电系数
	SetTowByeteData(gSetBattLimitPerCNormal); // 平时充电系数
	SetTowByeteData(gSetBattLimitPerCTrough); // 低谷充电系数
	SetTowByeteData(6000, 0x20);			  // 尖峰电价
	SetTowByeteData(6000, 0x20);			  // 高峰电价
	SetTowByeteData(6000, 0x20);			  // 平段电价
	SetTowByeteData(6000, 0x20);			  // 低谷电价
	SetTowByeteData(0, 0x20);				  // 电池充电模式
	SetTowByeteData(gsafedisV);				  // 峰期终止电压
	SetTowByeteData(gsafedisV);				  // 平时终止电压
	SetTowByeteData(gdisDeep);				  // 错峰保留电量
	SetTowByeteData(0, 0x20);				  // 削峰功能
	SetTowByeteData(1);						  // 削峰配置
	SetTowByeteData(180, 0x20);				  // 市电总限功率
	SetTowByeteData(60, 0x20);				  // 市电A相限功率
	SetTowByeteData(60, 0x20);				  // 市电B相限功率
	SetTowByeteData(60, 0x20);				  // 市电C相限功率
	SetTowByeteData(1500, 0x20);			  // 市电A相限流值
	SetTowByeteData(1500, 0x20);			  // 市电B相限流值
	SetTowByeteData(1500, 0x20);			  // 市电C相限流值
	SetTowByeteData(1500, 0x20);			  // 油机A相限流值
	SetTowByeteData(1500, 0x20);			  // 油机B相限流值
	SetTowByeteData(1500, 0x20);			  // 油机C相限流值
	SetTowByeteData(22000);					  // 额定相电压
	SetTowByeteData(100, 0x20);				  // 交流降额系数
	SetTowByeteData(0, 0x20);				  // 削峰下电
	SetTowByeteData(3000, 0x20);			  // 削峰保留电量

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

/////////////////////////其它////////////////////////////////////////////
void CYDT1363::setXXD4F(void) // 获取告警事件记录
{
	u8 cmd_type = 0;
	u8 tmpwarn[12];

	s16 getaddr = 0;
	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;

	if (cmd_type == 0)
	{
		m_warnCount[0] = 0; // 取第一条
	}
	else if (cmd_type == 1)
	{
		m_warnCount[0]++; // 取下一条
	}
	else if (cmd_type == 2)
	{
		if (m_warnCount[0] > 0)
			m_warnCount[0]--; // 取上一条
	}

	RecordInfo Record = {&recordAlarmCount, &galarmRecordMax, &m_warnCount[0]};
	getaddr = RecordOrderNumToGetAddr(&Record, ALARM_RECORD_LEN);
	tmpwarn[0] = 0;

	if (m_warnCount[0] == m_warnCount[1]) // 最后一条
	{
		tmpwarn[0] = 1;
		m_warnCount[0]--;
	}

	pgh52c0->readI2C(ALARM_DATA_STAR + 12 * getaddr, &tmpwarn[6], 6); // 获取当记录时间

	tmpwarn[1] = ((uTIME *)(&tmpwarn[6]))->mon;
	tmpwarn[2] = ((uTIME *)(&tmpwarn[6]))->day;
	tmpwarn[3] = ((uTIME *)(&tmpwarn[6]))->hour;
	tmpwarn[4] = ((uTIME *)(&tmpwarn[6]))->min;
	tmpwarn[5] = ((uTIME *)(&tmpwarn[6]))->sec;

	pgh52c0->readI2C(ALARM_DATA_STAR + 6 + 12 * getaddr, &tmpwarn[6], 2); // 获取告警数据

	SetOneByteData(tmpwarn[0]);
	SetTowByeteData(((uTIME *)(&tmpwarn[6]))->year);
	for (u8 i = 1; i < 8; i++)
	{
		SetOneByteData(tmpwarn[i]);
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE1D5F(void) // 获取设备信息
{
	u16 tmp16 = 5350;
	SetOneByteData(*(((u8 *)&tmp16) + 1)); // 标称输出电压
	SetOneByteData(*((u8 *)&tmp16));

	tmp16 = (pModule->m_smrCount + pModule->m_scrCount) * gMaxModuleCurr;

	SetOneByteData(*(((u8 *)&tmp16) + 1)); // 系统额定电流
	SetOneByteData(*((u8 *)&tmp16));
	SetOneByteData(0, 0x20);	 // 保留
	SetOneByteData(0, 0x20);	 // 保留
	SetOneByteData(VerNB / 100); // 主版本
	SetOneByteData(VerNB % 100); // 次版本

	// 系统型号
	u8 sysName[] = {"MER048-600"};
	for (u8 i = 0; i < 10; i++)
	{
		SetOneByteData(sysName[i]);
	}
	for (u8 i = 0; i < 6; i++)
	{
		SetOneByteData(0x20);
	}

	// 监控模块版本号
	for (u8 i = 0; i < 16; i++)
	{
		SetOneByteData(gmSN[i]);
	}

	// 系统序列号
	for (u8 i = 0; i < 16; i++)
	{
		SetOneByteData(gsSN[i]);
	}

	// MAC地址
	for (u8 i = 0; i < 6; i++)
	{
		SetOneByteData(gMAC[i]);
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set40D6F(void) // 获取时刻表
{
	u16 tmp16 = 0;
	u8 tmp8 = 0;
	SetOneByteData(5); // 时间表数量5
	for (u8 i = 0; i < 5; i++)
	{

		YeardayToDate(gsPeakTimeInteval[i].st_yday, (u8 *)&tmp16, 1);
		SetTowByeteData(tmp16); // 时刻表生效日期

		for (u8 j = 1; j < 12; j++) // 时段2~12
		{
			GetTimeInMin(gsPeakTimeInteval[i].st_time[j], (u8 *)&tmp16, 1);
			SetTowByeteData(tmp16);
		}

		for (u8 j = 0; j < 12; j++) // 时段类型1~12
		{
			tmp8 = GetSpeakFlag(i, j);
			SetOneByteData(tmp8);
		}
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set40D7F(void) // 设置时刻表
{
	u8 tmp1, tmp2, tmp3;
	AsciitoHex(&tmp1, &m_recvdata[0]); // 时刻表编号
	tmp1 = tmp1 - 1;

	AsciitoHex(&tmp2, &m_recvdata[2]);
	AsciitoHex(&tmp3, &m_recvdata[4]);

	SetSPeakData(tmp1, tmp2, tmp3); // 设置大段日期
	SetIimeInteval(tmp1, 0, 0, 0);	// 第一个时段默认为0时0分

	for (u8 i = 0; i < 11; i++)
	{

		AsciitoHex(&tmp2, &m_recvdata[6 + 4 * i]);
		AsciitoHex(&tmp3, &m_recvdata[6 + 4 * i + 2]);

		SetIimeIntevalEx(tmp1, i + 1, tmp2, tmp3);
	}

	for (u8 i = 0; i < 12; i++)
	{

		AsciitoHex(&tmp2, &m_recvdata[50 + 2 * i]);

		SetSpeakFlag(tmp1, i, (SpeakFlag)tmp2);
	}

	u16 offset = pgh52c0->GetOffSet(gsPeakTimeInteval);
	pgh52c0->writeI2C(SYS_PARA + offset + tmp1 * 26, (u8 *)&gsPeakTimeInteval[0] + tmp1 * 26, 26); // 读取错峰参数到内存
	offset = pgh52c0->GetOffSet(gSpeakFlag);
	pgh52c0->writeI2C(SYS_PARA + offset + tmp1 * 6, (u8 *)&gSpeakFlag[0] + tmp1 * 6, 6); // 读取错峰参数到内存

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setXXD8F(void) // 模拟量校准
{
	u8 cmd_type = 0;
	u8 cmd_ch = 0;
	u32 cmd_dat = 0;
	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex(&cmd_ch, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex32L(&cmd_dat, &m_recvdata[4]) == 0)
	{
		ReturnVailData(6);
		return;
	}
	if (cmd_type == 0) // 电压
	{
		gyh[3] = *((float *)&cmd_dat) * 100;
		gxh[3] = adData[3][10];
		gyl[3] = 0;
		gxl[3] = 0;

		pgh52c0->SaveAdcData();
	}
	else if (cmd_type == 1) // 电流
	{

		if (cmd_ch == 1) // 通道2 电池电流1
		{
			gxl[2] = pgh52c0->setIvalue(*((float *)&cmd_dat) * 10, 2);

			pgh52c0->SaveAdcData();
		}
		else if (cmd_ch == 2) // 通道4 电池电流2
		{

			gxl[4] = pgh52c0->setIvalue(*((float *)&cmd_dat) * 10, 4);
			pgh52c0->SaveAdcData();
		}
		else if (cmd_ch == 3) // 用户电流1 置0点
		{

			gxl[0] = adData[0][10]; // 显示当采样电压
			pgh52c0->SaveAdcData();
		}
		else if (cmd_ch == 4) // 用户电流2 置0点
		{
			gxl[1] = adData[1][10]; // 显示当采样电压
			pgh52c0->SaveAdcData();
		}
		else if (cmd_ch == 21) // 通道2 分流器值
		{
			gyh[2] = *((float *)&cmd_dat) / 100;
			pgh52c0->SaveAdcData();
		}
		else if (cmd_ch == 22) // 通道4 分流器值
		{
			gyh[4] = *((float *)&cmd_dat) / 100;
			pgh52c0->SaveAdcData();
		}
		else if (cmd_ch == 23) // 用户1 量程
		{
			gxh[0] = *((float *)&cmd_dat) / 100;
			pgh52c0->SaveAdcData();
		}
		else if (cmd_ch == 24) // 用户2 量程
		{
			gxh[1] = *((float *)&cmd_dat) / 100;
			pgh52c0->SaveAdcData();
		}
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::setXX4DF(void) // 获取设备时间
{

	SetOneByteData(*(((u8 *)&gTimer.year) + 1)); // 年
	SetOneByteData(*((u8 *)&gTimer.year));
	SetOneByteData(gTimer.mon);
	SetOneByteData(gTimer.day);
	SetOneByteData(gTimer.hour);
	SetOneByteData(gTimer.min);
	SetOneByteData(gTimer.sec);

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::setXX4EF(void) // 设置设备时间
{
	u8 Mon = 0;
	u8 Day = 0;
	u8 Hour = 0;
	u8 Min = 0;
	u8 Sec = 0;
	u16 Year = 0;

	if (AsciitoHex16(&Year, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	}
	if (AsciitoHex(&Mon, &m_recvdata[4]) == 0)
	{
		ReturnVailData(6);
		return;
	}
	if (AsciitoHex(&Day, &m_recvdata[6]) == 0)
	{
		ReturnVailData(6);
		return;
	}
	if (AsciitoHex(&Hour, &m_recvdata[8]) == 0)
	{
		ReturnVailData(6);
		return;
	}
	if (AsciitoHex(&Min, &m_recvdata[10]) == 0)
	{
		ReturnVailData(6);
		return;
	}
	if (AsciitoHex(&Sec, &m_recvdata[12]) == 0)
	{
		ReturnVailData(6);
		return;
	}

	RTC_Set(Year, Mon, Day, Hour, Min, Sec);

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::setXXDDF(void) // 设置设备信息
{
	u8 cmd_type = 0;
	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;

	if (cmd_type == 0x80)
	{
		for (u8 i = 0; i < 16; i++)
		{
			AsciitoHex(&gmSN[i], &m_recvdata[(i + 1) * 2]);
		}
		gmSN[16] = 0;
		pgh52c0->writeI2C(SYS_INFO_START, gmSN, 17);
	}
	else if (cmd_type == 0x81)
	{
		for (u8 i = 0; i < 16; i++)
		{

			AsciitoHex(&gsSN[i], &m_recvdata[(i + 1) * 2]);
		}
		gsSN[16] = 0;
		pgh52c0->writeI2C(SYS_INFO_START + 17, gsSN, 17);
	}
	else if (cmd_type == 0x82)
	{
		for (u8 i = 0; i < 6; i++)
		{

			AsciitoHex(&gMAC[i], &m_recvdata[(i + 1) * 2]);
		}

		pgh52c0->writeI2C(SYS_INFO_START + 34, gMAC, 6);
	}
	else
	{
		m_rtn = 6;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setXX51F(void) // 工厂信息
{
	u8 moduleSn[10];
	u8 factory[20];
	u8 sysName[11];

	for (u8 i = 0; i < 10; i++)
	{
		moduleSn[i] = 0x20;
		sysName[i] = 0x20;
	}

	for (u8 i = 0; i < 20; i++)
	{
		moduleSn[i] = 0x20;
		factory[i] = 0x20;
	}
	sprintf((char *)moduleSn, (const char *)"H52C0");

	sprintf((char *)factory, (const char *)"Mentech");
	// sprintf((char *)factory,(const char *)"ZTKD");

	sprintf((char *)sysName, (const char *)"MEC048-600");

	for (u8 i = 0; i < 10; i++) // 1、	采集器名称
	{
		SetOneByteData(moduleSn[i]);
	}
	SetOneByteData(VerNB / 100); // 主版本
	SetOneByteData(VerNB % 100); // 次版本

	for (u8 i = 0; i < 20; i++) // 厂家名
	{
		SetOneByteData(factory[i]);
	}

	for (u8 i = 0; i < 10; i++) // 系统
	{
		SetOneByteData(sysName[i]);
	}

	u16 t_year = 2023;

	SetOneByteData(*(((u8 *)&t_year) + 1)); // 年
	SetOneByteData(*((u8 *)&t_year));

	SetOneByteData(7);	// 月
	SetOneByteData(25); // 日

	for (u8 i = 0; i < 17; i++) // 产品序列号
	{
		SetOneByteData(gsSN[i]);
	}
	SetOneByteData(0x20);
	SetOneByteData(0x20);
	SetOneByteData(0x20);

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::setE1D2(void)
{
	// DI输入告警 包括 门禁 水浸 烟雾 防雷 风机 空调 市电输入 油机输入 防雷开关 电池熔丝 负载熔丝1 负载熔丝2
	u8 Dilist[] = {4, 6, 5, 3, 12, 11, 7, 9, 3, 2, 1, 1};

	SetOneByteData(1); // 直流电压通道数 1
	SetOneByteData(1); // 系统母线电压

	SetOneByteData(6); // 通流电流通道数 6
	SetOneByteData(1); // 电流电流1
	SetOneByteData(1); // 电流电流2
	SetOneByteData(2); // 负载分路电流1
	SetOneByteData(2); // 负载分路电流2
	SetOneByteData(2); // 负载分路电流3
	SetOneByteData(2); // 负载分路电流4

	SetOneByteData(12); // 数字输入
	SetOneByteData(Dilist[gInPutAlarm[0].st_AlarmType]);
	SetOneByteData(Dilist[gInPutAlarm[1].st_AlarmType]);
	SetOneByteData(Dilist[gInPutAlarm[2].st_AlarmType]);
	SetOneByteData(Dilist[gInPutAlarm[3].st_AlarmType]);

	SetOneByteData(Dilist[gInPutAlarm[4].st_AlarmType]);
	SetOneByteData(Dilist[gInPutAlarm[5].st_AlarmType]);
	SetOneByteData(Dilist[gInPutAlarm[6].st_AlarmType]);
	SetOneByteData(Dilist[gInPutAlarm[7].st_AlarmType]);

	SetOneByteData(Dilist[gInPutAlarm[8].st_AlarmType]);
	SetOneByteData(Dilist[gInPutAlarm[9].st_AlarmType]);
	SetOneByteData(Dilist[gInPutAlarm[10].st_AlarmType]);
	SetOneByteData(Dilist[gInPutAlarm[11].st_AlarmType]);

	u8 doChNum = 6;
	if (gSetExternDo == 0) // 未使用扩展Do
	{
		doChNum = 6;
	}
	else if (gSetExternDo == 1) // 使用扩展Do
	{
		doChNum = 9;
	}

	SetOneByteData(doChNum); // 数字输出数
	SetOneByteData(gDoType[0]);
	SetOneByteData(gDoType[1]);
	SetOneByteData(gDoType[2]);
	SetOneByteData(gDoType[3]);
	SetOneByteData(gDoType[4]);
	SetOneByteData(gDoType[5]);

	if (gSetExternDo == 1)
	{
		SetOneByteData(gDoType[6]);
		SetOneByteData(gDoType[7]);
		SetOneByteData(gDoType[8]);
	}

	SetOneByteData(1); // 温度数
	SetOneByteData(1); // 电池温度

	SetOneByteData(0); // 负载监控板 数

	SetOneByteData(3); // 整流模块类型
	SetOneByteData(3); // 光伏模块类型
	SetOneByteData(0); // 风机模块类型
	SetOneByteData(0); // 燃料电池类型

	if (gprotocol == 0) // h52c0_F0
	{
		SetOneByteData(0); // 管理平台
	}
	else
	{
		SetOneByteData(0);	  // 收益估算模式
		SetOneByteData(0);	  // 模块防盗功能
		SetTowByeteData(100); // 数据上报周期

		u8 webaddr[30];
		for (u8 i = 0; i < 30; i++)
		{
			webaddr[i] = 0x20;
		}
		sprintf((char *)webaddr, (const char *)"www.mentech.cn");

		for (u8 i = 0; i < 30; i++)
		{
			SetOneByteData(webaddr[i]);
		}
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

// 铁塔V1.2协议

void CYDT1363::set4041(void) // 交流瓶获取模拟量量化数据
{
	u8 command_group = 0;
	SetOneByteData(m_dataflag);
	/////////////////////////交流配电遥测数据/////////////////////////////////////////////////////

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
		SetOneByteData(1);									  // 交流屏数量 M=1
	SetOneByteData(1);										  // 本屏交流配电数量 N=1
	SetFourByteData((float)pgACmointor->st_Ua / 100);		  // A相电压
	SetFourByteData((float)pgACmointor->st_Ub / 100);		  // B相电压
	SetFourByteData((float)pgACmointor->st_Uc / 100);		  // C相电压
	SetFourByteData((float)pgACmointor->st_Frq / 10);		  // 频率
	SetOneByteData(1);										  // 铁塔自定义字段数量 a =1
	SetFourByteData((float)pgACmointor->st_totalenergy / 10); // 市电电能
	SetOneByteData(0);										  // 厂家自定义字段数量 b=0
	SetFourByteData((float)pgACmointor->st_Ia / 100);		  // A相电流
	SetFourByteData((float)pgACmointor->st_Ib / 100);		  // B相电流
	SetFourByteData((float)pgACmointor->st_Ic / 100);		  // C相电流

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set4141(void) // 整流模块获取模拟量量化数据
{
	//////////////////////////整流模块遥测数据////////////////////////////////////////////////////

	u16 moduleNum = 0;
	u16 tmplen = 0;
	u16 *moduleCurr = (u16 *)pModuledata->GetDataAddr(CURRENT);
	//  u16 *moduleCurr=testI;
	s16 *moduleTemp = ((s16 *)pModuledata->GetDataAddr(TEMP));
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));
	u8 *prateI = ((u8 *)pModuledata->GetDataAddr(MODULE_RATE_I));

	SetOneByteData(m_dataflag);
	SetFourByteData((float)(*((s16 *)&gpSysData[DCVOLTAGE])) / 100); // 直流电压

	tmplen = m_sdatlen; // 暂存模块数位置
	SetOneByteData(0);	// 临时写入整流模块数量 M

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if ((moduletype[i] == ACDC) || (moduletype[i] == 0x0F))
		{
			moduleNum++;
			// SetOneByteData(i+1);//整流模块编号
			SetFourByteData((float)moduleCurr[i] / 100); // 输出电流
			// SetOneByteData(2);//自定义数
			SetOneByteData(1); // 自定义数

			SetFourByteData((float)moduleTemp[i] / 100); // 模块温度
			// SetFourByteData((float)prateI[i]);//整流模块额定输出容量
			SetOneByteData(0); // 厂家自定义字段数量 b = 0
		}
	}
	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实整流模块数量 M

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set4341(void) // 光伏模块获取模拟量量化数据
{
	//////////////////////////整流模块遥测数据////////////////////////////////////////////////////

	u16 moduleNum = 0;
	u16 tmplen = 0;
	u16 *moduleCurr = (u16 *)pModuledata->GetDataAddr(CURRENT);
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));

	SetOneByteData(m_dataflag);

	tmplen = m_sdatlen; // 暂存模块数位置
	SetOneByteData(0);	// 临时写入整流模块数量 M

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if ((moduletype[i] == DCDC) || (moduletype[i] == 0x0E))
		{
			moduleNum++;
			SetFourByteData((float)(*((s16 *)&gpSysData[DCVOLTAGE])) / 100); // 输出电压
			SetFourByteData((float)moduleCurr[i] / 100);					 // 输出电流
			SetOneByteData(0);												 // 铁塔自定义字段数量 a = 0
			SetOneByteData(0);												 // 厂家自定义字段数量 b = 0
		}
	}
	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实整流模块数量 M

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set4241(void) // 直流瓶获取模拟量量化数据
{
	u8 command_group = 0;
	///////////////////////////直流配电遥测内容/////////////////////////////////////////////////////////
	SetOneByteData(m_dataflag);

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
		SetOneByteData(1); // 直流屏数量 M＝ 1表105

	SetFourByteData((float)(*((s16 *)&gpSysData[DCVOLTAGE])) / 100); // 直流电压//表106
	SetFourByteData((float)(*((s16 *)&gpSysData[USER_CURR])) / 10);	 // 负载总电流
	/*
											if(gbattGroud==0)//非智能开关，电池分路
											 {
							 SetOneByteData(6);//电池路数
												   SetFourByteData((float)(*((s16 *)&gpSysData[BATT_CURR5]))/10); //电池1电流(铅酸单元)
									 SetFourByteData((float)(*((s16 *)&gpSysData[BATT_CURR6]))/10); //电池2电流(铅酸单元)
									   SetFourByteData((float)(*((s16 *)&gpSysData[BATT_CURR1]))/10); //电池1电流（传感器1 AD0）
									 SetFourByteData((float)(*((s16 *)&gpSysData[BATT_CURR2]))/10); //电池2电流 (传感器1 AD1)
												   SetFourByteData((float)(*((s16 *)&gpSysData[BATT_CURR3]))/10); //电池1电流（分流器1 AD2）
									 SetFourByteData((float)(*((s16 *)&gpSysData[BATT_CURR4]))/10); //电池2电流（分流器2 AD4）
											 }
											 else if(gbattGroud>0)//智能开关电池分路
											 {
												 u8 tmpBattCount=0;

													tmpBattCount=gbattGroud;

													if(gbattGroud>6) tmpBattCount=6;

													  SetOneByteData(tmpBattCount);

													 for(u8 i=0;i<6;i++)
												 {
														 if(pgBattBranch[i]!=NULL)
														 {
														 SetFourByteData((float)(*((s16 *)pgBattBranch[i]))/10);//分路电池电流
														 }
												 }

											 }

											 float tmpI=((float)(*((s16 *)&gpSysData[LOADCURR]))/10-(float)(*((s16 *)&gpSysData[TOTAL_BATTI]))/10-(float)totalUserI/10);
											 if(tmpI<0)tmpI=0;
											SetOneByteData(1);//监测直流分路数量 N
											  SetFourByteData(tmpI); //铁塔自定义分路（非智能开关）
		*/

	SetOneByteData(2);												 // 电池路数
	SetFourByteData((float)(*((s16 *)&gpSysData[BATT_CURR1])) / 10); // 电池1电流
	SetFourByteData((float)(*((s16 *)&gpSysData[BATT_CURR2])) / 10); // 电池2电流
	SetOneByteData(0);												 // 负载分路数0

	SetOneByteData(4 + battGroud);									 // 铁塔自定义字段数量 a=3+1+m m=1
	SetFourByteData((float)(*((s16 *)&gpSysData[DCVOLTAGE])) / 100); // 电池电压

	float bkTime = 60 * (float)(*(u16 *)&gpSysData[BATT_SOC]) / 10000;
	bkTime = bkTime * gSetBattC;
	if (gpSysData[USER_CURR] > 0)
	{
		bkTime = bkTime / ((float)(*((s16 *)&gpSysData[USER_CURR])) / 10);
	}
	else
	{
		bkTime = 1441;
	}

	if (bkTime > 1440)
		bkTime = 1440;

	SetFourByteData(bkTime);														 // 电池后备时间
	SetFourByteData(((float)(*(u16 *)&gpSysData[BATT_SOC])) / 100 /*00*gSetBattC*/); // 电池剩余容量Ah
	SetFourByteData(battGroud);														 // 电池温度数Q
	for (u8 i = 0; i < battGroud; i++)
		SetFourByteData(((float)*((s16 *)(&gpSysData[ENV_TEMP]))) / 100); // 电池温度
	SetOneByteData(0);													  // 厂家自定义字段数量 b = 0

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE241(void) // 租户获取模拟量量化数据
{
	u8 command_group = 0;
	///////////////////////////////租户部分的遥测内容//////////////////////////////////////////////////////////////////

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
	{
		SetOneByteData(m_dataflag);
		if (usart3ConnetTimeOut > 0)
		{
			SetOneByteData(4); // 租户数量 M
			for (u8 i = 0; i < 4; i++)
			{
				SetFourByteData((float)gDCdistribution.pst_I[i] / 10);		// 租户电流
				SetOneByteData(1);											// 铁塔自定义字段数量
				SetFourByteData((float)gDCdistribution.pst_enerqy[i] / 10); // 租户电能
				SetOneByteData(0);											// 厂家自定义字段数量
			}
		}
		else if (usart3ConnetTimeOut == 0)
		{
			SetOneByteData(2); // 租户数量 M
			for (u8 i = 0; i < 2; i++)
			{
				SetFourByteData((float)gDCdistribution.pst_I[4 + i] / 10);		// 租户电流
				SetOneByteData(1);												// 铁塔自定义字段数量
				SetFourByteData((float)gDCdistribution.pst_enerqy[4 + i] / 10); // 租户电能
				SetOneByteData(0);												// 厂家自定义字段数量
			}
		}
	}
	else if ((command_group <= 4) && (command_group > 0))
	{

		if (usart3ConnetTimeOut > 0)
		{
			SetOneByteData(m_dataflag);
			SetFourByteData((float)gDCdistribution.pst_I[command_group - 1] / 10);		// 租户电流
			SetOneByteData(1);															// 铁塔自定义字段数量
			SetFourByteData((float)gDCdistribution.pst_enerqy[command_group - 1] / 10); // 租户电能
			SetOneByteData(0);															// 厂家自定义字段数量
		}
		else if ((usart3ConnetTimeOut == 0) & (command_group <= 2))
		{
			SetOneByteData(m_dataflag);
			SetFourByteData((float)gDCdistribution.pst_I[4 + command_group - 1] / 10);		// 租户电流
			SetOneByteData(1);																// 铁塔自定义字段数量
			SetFourByteData((float)gDCdistribution.pst_enerqy[4 + command_group - 1] / 10); // 租户电能
			SetOneByteData(0);																// 厂家自定义字段数量
		}
		else
		{
			ReturnVailData(6);
			return;
		}
	}
	else
	{
		ReturnVailData(6);
		return;
	}

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

/////////////////获取状态量数据///////////////////////////////////////////

void CYDT1363::set4043(void) // 交流瓶获取开关输入状态
{
	u8 command_group = 0;

	SetOneByteData(m_dataflag);
	/////////////////////////交流配运行状态/////////////////////////////////////////////////////
	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
		SetOneByteData(1); // 交流屏数量 M=1

	SetOneByteData(1);	 // 监测的输出开关数量 N
	SetOneByteData(2);	 // 交流输出空开状态   未配置
	SetOneByteData(1);	 // 铁塔自定义字段数量 a
	SetOneByteData(mod); // 自定义字节（系统供电方式）
	SetOneByteData(0);	 // 厂家自定义字段数量 b

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set4143(void) // 整流模块获取开关输入状态
{

	//////////////////////////整流模运行状态////////////////////////////////////////////////////
	SetOneByteData(m_dataflag);
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));
	u8 *moduleonoff = ((u8 *)pModuledata->GetDataAddr(ONOFF));
	u8 *modulelimitcurr = (u8 *)pModuledata->GetDataAddr(LIMIT_CURR_STATUS);

	u16 moduleNum = 0;
	u16 tmplen = 0;
	tmplen = m_sdatlen; // 暂存模块数位置
	SetOneByteData(0);	// 临时写入整流模块数量 M

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if ((moduletype[i] == ACDC) || (moduletype[i] == 0x0F))
		{
			moduleNum++;
			SetOneByteData(moduleonoff[i]);		// 关机
			SetOneByteData(modulelimitcurr[i]); // 限流

			SetOneByteData(gcourrentWorkStatus); // 充电状态

			SetOneByteData(1); // 铁塔自定义字段数量 a

			//																	if(genableTP==1)//模块防盗
			//                                  {SetOneByteData(0);}//开启
			//                                 else
			//																	{SetOneByteData(1);}//未开启
			SetOneByteData(1); ////模块防盗
			SetOneByteData(0); // 厂家自定义字段数量 b
		}
	}
	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实整流模块数量 M

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set4343(void) // 整流模块获取开关输入状态
{

	//////////////////////////整流模运行状态////////////////////////////////////////////////////
	SetOneByteData(m_dataflag);
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));
	u8 *moduleonoff = ((u8 *)pModuledata->GetDataAddr(ONOFF));
	u8 *modulelimitcurr = (u8 *)pModuledata->GetDataAddr(LIMIT_CURR_STATUS);

	u16 moduleNum = 0;
	u16 tmplen = 0;
	tmplen = m_sdatlen; // 暂存模块数位置
	SetOneByteData(0);	// 临时写入整流模块数量 M

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if ((moduletype[i] == DCDC) || (moduletype[i] == 0x0E))
		{
			moduleNum++;

			SetOneByteData(0);				// 工作状态
			SetOneByteData(moduleonoff[i]); // 关机

			SetOneByteData(0); // 铁塔自定义字段数量 a
			SetOneByteData(0); // 厂家自定义字段数量 b
		}
	}
	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实整流模块数量 M

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set4280(void) // 直流屏获取输入状态
{
	u8 command_group = 0;

	SetOneByteData(m_dataflag); // dataflag

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
		SetOneByteData(1); // 直流屏数量 M=1
	/////////////////////////直流屏的状态状态/////////////////////////////////////////////////////
	SetOneByteData(gcourrentWorkStatus); // 充电状态
	SetOneByteData(gSleepOnoff);		 // 节能状态
	SetOneByteData(1);					 // 铁塔自定义字段数量 a
	SetOneByteData(gPeakShaveOnoff);	 // 削峰状态
	SetOneByteData(0);					 // 厂家自定义字段数量 b
	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

/////////////////获取告警量数据///////////////////////////////////////////
void CYDT1363::set4044(void) // 交流屏获取告警量
{
	u8 command_group = 0;
	SetOneByteData(m_dataflag);

	/////////////////////////////交流配电告警/////////////////////////////////////////////////////

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
		SetOneByteData(1); // 交流屏数量 M=1

	SetOneByteData(1);			 // 本屏交流配电数量 N
	SetOneByteData(acAlarmV[0]); // 输入线/相电压 L1 L2/ L1
	SetOneByteData(acAlarmV[1]); // 输入线/相电压 L2 L3/ L2
	SetOneByteData(acAlarmV[2]); // 输入线/相电压 L3 L1/ L3
	SetOneByteData(acAlarmV[3]); // 输入频率
	SetOneByteData(1);			 // 监测熔丝/开关数量
	// SetOneByteData(GetWarnInPut(LOAD_FUSE2,0x05));//交流输出熔丝/空开断
	SetOneByteSwitchStatus(acAlarmV[4], 1); // 熔丝1告警
	// SetOneByteData(GetWarnInPut(SPD,0xE1));//交流防雷器异常
	SetOneByteSwitchStatus(0xE1, (gWarnbit & 0x00100000)); // 防雷
	SetOneByteData(2);									   // 铁塔自定义字段数量 a=2
	// SetOneByteData(GetWarnInPut(ACINPUT,0x05));//交流输入主空开/熔丝断
	SetOneByteSwitchStatus(acAlarmV[6], 1); // 交流主开关
	SetOneByteData(acAlarmV[7]);			// 交流停电
	SetOneByteData(0);						// 厂家自定义字段数量 b=0
	SetOneByteData(0);						// 输出电流 L1
	SetOneByteData(0);						// 输出电流 L2
	SetOneByteData(0);						// 输出电流 L3

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set4144(void) // 整流模块获取告警量
{
	SetOneByteData(m_dataflag);
	///////////////////////////////整流模块告警内容///////////////////////////////////////////////////////////////////////////////

	u16 moduleNum = 0;
	u16 tmplen = 0;
	u8 *pModuleWRANNING = (u8 *)pModuledata->GetDataAddr(WRANNING);
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));

	tmplen = m_sdatlen; // 暂存模块数位置
	SetOneByteData(0);	// 临时写入整流模块数量 M

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if ((moduletype[i] == ACDC) || (moduletype[i] == 0x0F))
		{
			moduleNum++;
			SetOneByteData(pModuleWRANNING[i] & 0x01); // 整流模块故障
			SetOneByteData(2);						   // 铁塔自定义字段数量 a

			if (moduletype[i] == 0x0F) // 整流模块通讯断
			{
				SetOneByteData(1); // 通讯断
			}
			else
			{
				SetOneByteData(0); // 正常
			}

			if (((pModuleWRANNING[i] & 0xf0) >> 4) > 1) // 整流模块未鉴权告警 0：未绑定，1：已绑定,2：锁定
			{
				SetOneByteData(1); // 鉴权失败
			}
			else
			{
				SetOneByteData(0); // 鉴权成功
			}

			SetOneByteData(0); // 厂家自定义字段数量 b
		}
	}
	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实整流模块数量 M

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set4244(void) // 直流瓶获取告警量
{
	u8 command_group = 0;
	u8 *pDC8data = gDCdistribution.pst_status;
	SetOneByteData(m_dataflag);

	///////////////////////////////直流配电告警内容///////////////////////////////////////////////////////////////////////////////

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
		SetOneByteData(1);								   // 直流配电屏数量 M
	SetOneByteSwitchStatus(AlarmVolitage, 1);			   // 过压欠压告警
	SetOneByteData(1);									   // 电池熔丝数
	SetOneByteSwitchStatus(0x03, (gWarnbit & 0x20000000)); // 电池熔丝
	SetOneByteData(2);									   // 直流负载回路数
	SetOneByteSwitchStatus(0x03, (pDC8data[0] & 0x00000080)); // 配电单元负载分路断告警
	SetOneByteSwitchStatus(0x03, (pDC8data[1] & 0x00000080)); // 配电单元负载分路断告警
	SetOneByteData(0);									   // 绝缘告警（未用项）
	SetOneByteData(3);									   // 自定义P=2+N N=1
	SetOneByteSwitchStatus(0x80, (gWarnbit & 0x00000008)); // 电池下电
	SetOneByteData(1);									   // 电池温度数
	u8 battTmp = 0;
	if ((gWarnbit & 0x01000000) != 0) // 电池温度低
	{
		battTmp = 0x1;
	}
	else if ((gWarnbit & 0x02000000) != 0) // 电池温度高
	{
		battTmp = 0x02;
	}
	SetOneByteSwitchStatus(battTmp, 1); // 电池温度告警
	SetOneByteData(0);					// a 厂家自定义字段数量 b=0

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::setE244(void) // 租户获取告警量
{
	u8 command_group = 0;
	u8 *pDC8data = gDCdistribution.pst_status;

	///////////////////////////////租户告警内容///////////////////////////////////////////////////////////////////////////////
	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
	{
		SetOneByteData(m_dataflag);

		u8 downChNum = 4;
		if (gSetExternDo == 0) // 未使用扩展Do
		{
			downChNum = 4;
		}
		else if (gSetExternDo == 1) // 使用扩展Do
		{
			downChNum = 2;
		}

		SetOneByteData(downChNum); // 租户数量 M
		for (u8 i = 0; i < downChNum; i++)
		{
			SetOneByteSwitchStatus(0x80, (pDC8data[i] & 0x00000001)); // 租户一次下电告警
			SetOneByteSwitchStatus(0x03, (pDC8data[i] & 0x00000080)); // 租户负载分路断告警
			SetOneByteData(0);										  // 铁塔自定义字段数量 a=0
			SetOneByteData(0);										  // 厂家自定义字段数量 b=0
		}
	}
	else if ((command_group > 0) && (command_group <= 4))
	{
		SetOneByteData(m_dataflag);
		SetOneByteSwitchStatus(0x80, (pDC8data[command_group - 1] & 0x00000001)); // 租户一次下电告警
		SetOneByteSwitchStatus(0x03, (pDC8data[command_group - 1] & 0x00000080)); // 租户负载分路断告警
		SetOneByteData(0);														  // 铁塔自定义字段数量 a=0
		SetOneByteData(0);														  // 厂家自定义字段数量 b=0
	}
	else
	{
		ReturnVailData(6);
		return;
	}

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set4344(void) // 光伏模块获取告警量
{
	SetOneByteData(m_dataflag);
	///////////////////////////////整流模块告警内容///////////////////////////////////////////////////////////////////////////////

	u16 moduleNum = 0;
	u16 tmplen = 0;
	u8 *pModuleWRANNING = (u8 *)pModuledata->GetDataAddr(WRANNING);
	u8 *moduletype = ((u8 *)pModuledata->GetDataAddr(MODULETYPE));

	tmplen = m_sdatlen; // 暂存模块数位置
	SetOneByteData(0);	// 临时写入整流模块数量 M

	for (u8 i = 0; i < ModuleOnlineMessage[2]; i++) // 历编所有在线的整流模块
	{
		if ((moduletype[i] == DCDC) || (moduletype[i] == 0x0E))
		{
			moduleNum++;
			SetOneByteData(pModuleWRANNING[i] & 0x01); // 整流模块故障
			SetOneByteData(1);						   // 铁塔自定义字段数量 a

			if (moduletype[i] == 0x0E) // 整流模块通讯断
			{
				SetOneByteData(1); // 通讯断
			}
			else
			{
				SetOneByteData(0); // 正常
			}

			SetOneByteData(0); // 厂家自定义字段数量 b
		}
	}
	HextoAscii(&m_senddata[13 + tmplen], moduleNum); // 设置真实整流模块数量 M

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

/////////////////获取参数数据///////////////////////////////////////////
void CYDT1363::set4046(void) // 交流瓶获取参数
{
	SetFourByteData((float)gInOverVLimit / 100); // 电压告警上限
	SetFourByteData((float)gInOwrVLimit / 100);	 // 电压告警下限
	SetFourByteData((float)gInOverILimit / 100); // 电流告警上限
	SetFourByteData((float)gOverFLimit / 100);	 // 频率上限
	SetFourByteData((float)gOwrFLimit / 100);	 // 频率下限
	SetOneByteData(1);							 // 铁塔自定义字段数量 a = 1
	SetFourByteData(0);							 // 油机额定功率
	SetOneByteData(0);							 // 铁塔自定义字段数量 b = 0

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set4246(void) // 直流瓶获取参数
{
	SetFourByteData((float)gOutOverVLimit / 100); // 电压告警上限
	SetFourByteData((float)goutPutOwrV / 100);	  // 电压告警下限

	// SetOneByteData(21+6+battGroud);//自定义P=21+6+m
	SetOneByteData(21 + 1 + 1); // 自定义P=21+1+1

	SetFourByteData(1);				   // 电池组数量 m
	SetFourByteData((float)gSetBattC); // 电池容量

	SetFourByteData((float)gSetfloatV / 100);		 // 浮充电压
	SetFourByteData((float)gSetBattLimitPerC / 100); // 充电限流系数

	SetFourByteData((float)ghtemp / 100); // 电池温度高阈值
	SetFourByteData((float)gltemp / 100); // 电池温度低阈值

	SetFourByteData((float)gSleepOnoff);		   // 休眠节能功能
	SetFourByteData((float)gsleepMinCount);		   // 最少开机模块数
	SetFourByteData((float)gsleepTurnPeriod / 24); // 模块轮换周期 天
	SetFourByteData((float)gsleepBattTestTime);	   // 电池检测持续时间(分钟)

	//				 float tmpf[4];
	//
	//
	//				 if(gbattGroud==0)
	//				 {
	//
	//					  tmpf[0]=(float)gDcParam0[0].st_downModle;//下电模式
	//
	//					   if(gDcParam0[0].st_downModle==0)
	//						 {
	//							 tmpf[1]=(float)0;//下电禁止
	//						 }
	//						 else
	//						 {
	//								tmpf[1]=(float)1;//下电使能
	//						 }
	//
	//				   tmpf[2]=(float)gDcParam0[0].st_LDVoltage/100;//下电电压
	//			    tmpf[3]=(float)gDcParam1[0].st_LDDelay/10;//下电时间（分钟）
	//
	//
	//				 }
	//					else if(gbattGroud>0)//配电单元用用电池
	//				 {
	//
	//						 tmpf[0]=(float)(gSwitchPara[TOTAL_USER+7].st_downMode&0x0f);
	//
	//						 if((gSwitchPara[TOTAL_USER+7].st_downMode&0x0f)==0)
	//						 {
	//							 tmpf[1]=(float)0;//下电禁止
	//						 }
	//						 else
	//						 {
	//								tmpf[1]=(float)1;//下电使能
	//						 }
	//
	//							tmpf[2]=(float)gSwitchPara[TOTAL_USER+7].st_downV/100;
	//							tmpf[3]=(float)gSwitchPara[TOTAL_USER+7].st_downT;
	//
	//					}
	//
	//
	//
	//				  SetFourByteData(tmpf[0]);//电池下电模式
	//					SetFourByteData(tmpf[1]);//电池下电使能
	//				  SetFourByteData(tmpf[2]);//电池下电电压
	//				  SetFourByteData(tmpf[3]);//电池下电时间
	SetFourByteData((float)gbattDownMod); // 电池下电模式
	if (gbattDownMod == 0)
	{
		SetFourByteData(0); // 下电禁止
	}
	else
	{
		SetFourByteData(1);
		; // 下电使能
	}
	SetFourByteData((float)gdownV / 100);  // 电池下电电压
	SetFourByteData((float)gbattDownTime); // 电池下电时间

	SetFourByteData((float)gAutoBootEnable);   // 周期均充使能
	SetFourByteData((float)gSetequalV / 100);  // 均充电压
	SetFourByteData((float)gAutoPeriod);	   // 均充周期
	SetFourByteData((float)gtestPeriodEnable); // 周期测试使能
	SetFourByteData((float)gtestV / 100);	   // 测试终止电压
	SetFourByteData((float)gtestPeriod);	   // 电池测试周期
	SetFourByteData((float)gtestTimeout / 10); // 测试终止时间
	SetFourByteData((float)gWorkShiftMode);	   // 电池备电 //错峰使能
	SetFourByteData(4);						   // 负载下电模式
	SetOneByteData(0);						   // 厂家自定义

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::setE246(void) // 获取用租户参数
{

	u8 command_group = 0;

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
	{
		u8 downChNum = 4;
		if (gSetExternDo == 0) // 未使用扩展Do
		{
			downChNum = 4;
		}
		else if (gSetExternDo == 1) // 使用扩展Do
		{
			downChNum = 2;
		}

		SetOneByteData(downChNum); // 租户数量 n
		for (u8 i = 0; i < downChNum; i++)
		{

			u8 tmpdata = 0;
			if (gDcParam0[i].st_downModle > 0)
			{
				tmpdata = 1;
			}
			SetFourByteData(tmpdata);								 // 直流配电单元一次下电使能
			SetFourByteData((float)gDcParam1[i].st_LDDelay / 10);	 // 下电时间
			SetFourByteData((float)gDcParam0[i].st_LDVoltage / 100); // 下电电压
			SetOneByteData(1);										 // 铁塔自定义字段数量 a=1 1
			SetFourByteData(i + 1);									 // 租户名称
			SetOneByteData(0);										 // 厂家自定义字段数量 b=0
		}
	}
	else if ((command_group > 0) && (command_group <= 4))
	{
		u8 tmpdata = 0;
		if (gDcParam0[command_group - 1].st_downModle > 0)
		{
			tmpdata = 1;
		}
		SetFourByteData(tmpdata);												 // 直流配电单元一次下电使能
		SetFourByteData((float)gDcParam1[command_group - 1].st_LDDelay / 10);	 // 下电时间
		SetFourByteData((float)gDcParam0[command_group - 1].st_LDVoltage / 100); // 下电电压
		SetOneByteData(1);														 // 铁塔自定义字段数量 a=1 1
		SetFourByteData(command_group);											 // 租户名称
		SetOneByteData(0);														 // 厂家自定义字段数量 b=0
	}
	else
	{
		ReturnVailData(6);
		return;
	}
	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

/////////////////设置参数数据///////////////////////////////////////////
void CYDT1363::set4048(void) // 设置交流瓶参数
{
	u32 cmd_dat = 0;
	u8 cmd_type = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex32L(&cmd_dat, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	};

	if (cmd_type == 0x80) // 交流电压高阀值
	{
		gInOverVLimit = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gInOverVLimit);
	}
	else if (cmd_type == 0x81) // 交流电压低阀值
	{
		gInOwrVLimit = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gInOwrVLimit);
	}
	else if (cmd_type == 0x82) // 交流电流高阀值
	{
		gInOverILimit = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gInOverILimit);
	}
	else if (cmd_type == 0x83) // 交流频率高阀值
	{
		gOverFLimit = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gOverFLimit);
	}
	else if (cmd_type == 0x84) // 交流频率低阀值
	{
		gOwrFLimit = *((float *)&cmd_dat) * 100;
		pgh52c0->savePara(&gOwrFLimit);
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

/////////////////////////遥控///////////////////////////////////////////

void CYDT1363::setE1A0(void)
{

	u8 cmd_type = 0;
	u8 cmd_id = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex(&cmd_id, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;

	if (cmd_type == 0x80) // 重启
	{
		SoftReset(); // 复位系统
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE1A1(void)
{
	u8 str[32];
	for (u8 i = 0; i < 32; i++)
	{
		str[i] = 0x20;
	}

	str[0] = 'H';
	str[1] = '5';
	str[2] = '2';
	str[3] = 'C';
	str[4] = '0';

	for (u8 i = 0; i < 32; i++)
	{
		SetOneByteData(str[i]);
	}

	float fdat = (float)(ModuleCap * ModuleOnlineMessage[1]);
	SetFourByteData(fdat);
	SetOneByteData(ModuleOnlineMessage[1]);
	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::setE2A3(void)
{
	u8 command_group = 0;
	///////////////////////////////配电单元部分的遥测内容//////////////////////////////////////////////////////////////////

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
	{
		SetOneByteData(m_dataflag);
		if (usart3ConnetTimeOut > 0)
		{
			SetOneByteData(4); // 配电单元数量 M
			for (u8 i = 0; i < 4; i++)
			{
				SetFourByteData((float)gDCdistribution.pst_I[i] / 10);		// 配电单元电流
				SetOneByteData(1);											// 铁塔自定义字段数量
				SetFourByteData((float)gDCdistribution.pst_enerqy[i] / 10); // 配电单元电能
				SetFourByteData(25); //配电单元机内温度 
				SetOneByteData(i+1);//配电单元序号
				SetOneByteData(0);											// 厂家自定义字段数量
			}
		}
		else if (usart3ConnetTimeOut == 0)
		{
			SetOneByteData(2); // 配电单元数量 M
			for (u8 i = 0; i < 2; i++)
			{
				SetFourByteData((float)gDCdistribution.pst_I[4 + i] / 10);		// 配电单元电流
				SetOneByteData(1);												// 铁塔自定义字段数量
				SetFourByteData((float)gDCdistribution.pst_enerqy[4 + i] / 10); // 配电单元电能
				SetFourByteData(25); //配电单元机内温度 
				SetOneByteData(i+1);//配电单元序号
				SetOneByteData(0);												// 厂家自定义字段数量
			}
		}
	}
	else if ((command_group <= 4) && (command_group > 0))
	{

		if (usart3ConnetTimeOut > 0)
		{
			SetOneByteData(m_dataflag);
			SetFourByteData((float)gDCdistribution.pst_I[command_group - 1] / 10);		// 配电单元电流
			SetOneByteData(1);															// 铁塔自定义字段数量
			SetFourByteData((float)gDCdistribution.pst_enerqy[command_group - 1] / 10); // 配电单元电能
			SetFourByteData(25); //配电单元机内温度 
			SetOneByteData(command_group);//配电单元序号
			SetOneByteData(0);															// 厂家自定义字段数量
		}
		else if ((usart3ConnetTimeOut == 0) & (command_group <= 2))
		{
			SetOneByteData(m_dataflag);
			SetFourByteData((float)gDCdistribution.pst_I[4 + command_group - 1] / 10);		// 配电单元电流
			SetOneByteData(1);																// 铁塔自定义字段数量
			SetFourByteData((float)gDCdistribution.pst_enerqy[4 + command_group - 1] / 10); // 配电单元电能
			SetFourByteData(25); //配电单元机内温度 
			SetOneByteData(command_group);//配电单元序号
			SetOneByteData(0);																// 厂家自定义字段数量
		}
		else
		{
			ReturnVailData(6);
			return;
		}
	}
	else
	{
		ReturnVailData(6);
		return;
	}

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE2A4(void)
{
		u8 command_group = 0;
	u8 *pDC8data = gDCdistribution.pst_status;

	///////////////////////////////配电单元告警内容///////////////////////////////////////////////////////////////////////////////
	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
	{
		SetOneByteData(m_dataflag);

		u8 downChNum = 4;
		if (gSetExternDo == 0) // 未使用扩展Do
		{
			downChNum = 4;
		}
		else if (gSetExternDo == 1) // 使用扩展Do
		{
			downChNum = 2;
		}

		SetOneByteData(downChNum); // 配电单元数量 M
		for (u8 i = 0; i < downChNum; i++)
		{
			SetOneByteSwitchStatus(0x80, (pDC8data[i] & 0x00000001)); // 配电单元一次下电告警
			SetOneByteSwitchStatus(0x03, (pDC8data[i] & 0x00000080)); // 配电单元负载分路断告警
			SetOneByteData(0);//配电单元过温告警
			SetOneByteData(0);//配电单元过流告警
			SetOneByteData(0);//配电单元故障告警
			SetOneByteData(0);//配电单元反接告警
			SetOneByteData(i+1);//配电单元序号
			SetOneByteData(0);										  // 铁塔自定义字段数量 a=0
			SetOneByteData(0);										  // 厂家自定义字段数量 b=0
		}
	}
	else if ((command_group > 0) && (command_group <= 4))
	{
		SetOneByteData(m_dataflag);
		SetOneByteSwitchStatus(0x80, (pDC8data[command_group - 1] & 0x00000001)); // 配电单元一次下电告警
		SetOneByteSwitchStatus(0x03, (pDC8data[command_group - 1] & 0x00000080)); // 配电单元负载分路断告警
		SetOneByteData(0);//配电单元过温告警
		SetOneByteData(0);//配电单元过流告警
		SetOneByteData(0);//配电单元故障告警
		SetOneByteData(0);//配电单元反接告警
		SetOneByteData(command_group);//配电单元序号
		SetOneByteData(0);														  // 铁塔自定义字段数量 a=0
		SetOneByteData(0);														  // 厂家自定义字段数量 b=0
	}
	else
	{
		ReturnVailData(6);
		return;
	}

	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::setE2A5(void)
{
	
	u8 command_group = 0;

	if (AsciitoHex(&command_group, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (command_group == 0xff)
	{
		u8 downChNum = 4;
		if (gSetExternDo == 0) // 未使用扩展Do
		{
			downChNum = 4;
		}
		else if (gSetExternDo == 1) // 使用扩展Do
		{
			downChNum = 2;
		}

		SetOneByteData(downChNum); // 租户数量 n
		for (u8 i = 0; i < downChNum; i++)
		{

			u8 tmpdata = 0;
			if (gDcParam0[i].st_downModle > 0)
			{
				tmpdata = 1;
			}
			SetFourByteData(tmpdata);								 // 直流配电单元一次下电使能
			SetFourByteData((float)gDcParam1[i].st_LDDelay / 10);	 // 下电时间
			SetFourByteData((float)gDcParam0[i].st_LDVoltage / 100); // 下电电压
			SetOneByteData(1);										 // 铁塔自定义字段数量 a=1 1
			SetFourByteData(9);									  // 配电单元名称
			SetFourByteData(0);										//配电单元供电截止日期
			SetFourByteData(0);										//配电单元上电授权
			SetFourByteData(0);										//配电单元用途
			SetFourByteData(0);										//配电单元过流告警阈值
			SetFourByteData(1);										//配电单元下电类型	
			SetOneByteData(i+1);									  //配电单元序号
			SetOneByteData(0);										 // 厂家自定义字段数量 b=0
		}
	}
	else if ((command_group > 0) && (command_group <= 4))
	{
		u8 tmpdata = 0;
		if (gDcParam0[command_group - 1].st_downModle > 0)
		{
			tmpdata = 1;
		}
		SetFourByteData(tmpdata);												 // 直流配电单元一次下电使能
		SetFourByteData((float)gDcParam1[command_group - 1].st_LDDelay / 10);	 // 下电时间
		SetFourByteData((float)gDcParam0[command_group - 1].st_LDVoltage / 100); // 下电电压
		SetOneByteData(1);										 // 铁塔自定义字段数量 a=1 1
		SetFourByteData(9);									  // 配电单元名称
		SetFourByteData(0);										//配电单元供电截止日期
		SetFourByteData(0);										//配电单元上电授权
		SetFourByteData(0);										//配电单元用途
		SetFourByteData(0);										//配电单元过流告警阈值
		SetFourByteData(1);										//配电单元下电类型	
		SetOneByteData(command_group);									  //配电单元序号
		SetOneByteData(0);										 // 厂家自定义字段数量 b=0
	}
	else
	{
		ReturnVailData(6);
		return;
	}
	///////////////////////////////数据打包///////////////////////////////////////////////////////////////////////////////
	SetDataLen(m_sdatlen);
	Set1363Packet();
}
void CYDT1363::set42A7(void) // 错峰参数1获取
{
	SetOneByteData(103);
	SetFourByteData((float)*(s16 *)&gSetBattLimitPerCSpike / 100); // 尖峰时段充电系数
	SetFourByteData((float)*(s16 *)&gSetBattLimitPerCPeak / 100);  // 高峰时段充电系数
	SetFourByteData(0);											   // 平段时段充电系数
	SetFourByteData(0);											   // 低谷时段充电系数
	SetFourByteData(0);											   // SetFourByteData((float)eleRate[0]/10000);       //尖峰时段电价
	SetFourByteData(0);											   // SetFourByteData((float)eleRate[1]/10000);       //高峰时段电价
	SetFourByteData(0);											   // SetFourByteData((float)eleRate[2]/10000);       //平段时段电价
	SetFourByteData(0);											   // SetFourByteData((float)eleRate[3]/10000);       //低谷时段电价
	SetFourByteData(gWorkShiftMode);							   // 电池充电模式   //时段模块
	u32 tmp32 = 0;

	for (u8 i = 0; i < 5; i++) // 起始时段
	{
		tmp32 = 0;
		YeardayToDate(gsPeakTimeInteval[i].st_yday, (u8 *)&tmp32, 1);
		SetFourByteU32Data(tmp32);
	}

	for (u8 i = 0; i < 4; i++) // 结束时段
	{
		tmp32 = 0;
		YeardayToDate((gsPeakTimeInteval[i + 1].st_yday - 1), (u8 *)&tmp32, 1);
		SetFourByteU32Data(tmp32);
	}

	tmp32 = 0; // 结束时段
	YeardayToDate((gsPeakTimeInteval[0].st_yday - 1), (u8 *)&tmp32, 1);
	SetFourByteU32Data(tmp32);

	for (u8 j = 0; j < 5; j++) // 时段类型选择
	{
		for (u8 i = 0; i < 12; i++) // 时点
		{
			tmp32 = 0;
			tmp32 = GetSpeakFlag(j, i);
			SetFourByteData(tmp32);
		} // 32
	} // 80

	for (u8 i = 0; i < 12; i++) // 时段1起点时间 81
	{
		tmp32 = 0;
		GetTimeInMin(gsPeakTimeInteval[0].st_time[i], (u8 *)&tmp32, 1);
		SetFourByteU32Data(tmp32); // 时段1起点时间
	}

	for (u8 i = 0; i < 11; i++)
	{
		tmp32 = 0;
		GetTimeInMin(gsPeakTimeInteval[0].st_time[i + 1] - 1, (u8 *)&tmp32, 1);
		SetFourByteU32Data(tmp32); // 时段1起点时间
	}

	tmp32 = 0;
	GetTimeInMin(gsPeakTimeInteval[0].st_time[0] - 1, (u8 *)&tmp32, 1);
	SetFourByteU32Data(tmp32); // 时段1起点时间

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set42A8(void) // 错峰参数2获取
{

	u32 tmp32 = 0;

	SetOneByteData(98);

	for (u8 j = 0; j < 4; j++) // 第2，3，4，5大段
	{
		for (u8 i = 0; i < 12; i++) // 时段1起点时间 81
		{
			tmp32 = 0;

			GetTimeInMin(gsPeakTimeInteval[j + 1].st_time[i], (u8 *)&tmp32, 1);
			SetFourByteU32Data(tmp32); // 时段1起点时间
		}

		for (u8 i = 0; i < 11; i++)
		{
			tmp32 = 0;
			GetTimeInMin(gsPeakTimeInteval[j + 1].st_time[i + 1] - 1, (u8 *)&tmp32, 1);
			SetFourByteU32Data(tmp32); // 时段1起点时间
		}

		tmp32 = 0;
		GetTimeInMin(gsPeakTimeInteval[j + 1].st_time[0] - 1, (u8 *)&tmp32, 1);
		SetFourByteU32Data(tmp32); // 时段1起点时间
	}

	SetFourByteData((float)gsafedisV / 100);
	SetFourByteData((float)gsafedisV / 100);

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set42A9(void) // 获取削峰参数
{

	SetOneByteData(8);
	SetOneByteData(gPeakShaveOnoff);
	SetOneByteData(0);
	SetFourByteData(3000); // SetFourByteData((float)gSinglePhasePower/10);
	SetFourByteData(0);
	SetFourByteData(0);
	SetFourByteData(0);
	SetFourByteData(220);
	SetFourByteData(1);
	SetOneByteData(0);

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set42AA(void) // 设置错峰参数1
{
	u32 cmd_dat = 0;
	u8 cmd_type = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if (AsciitoHex32L(&cmd_dat, &m_recvdata[2]) == 0)
	{
		ReturnVailData(6);
		return;
	};

	float tmpdatfloat = *((float *)&cmd_dat);
	u8 tmpdatu8 = *((u8 *)&cmd_dat);

	u16 *ptmp16 = NULL;
	if ((cmd_type >= 0x10) && (cmd_type <= 0x13)) // 错峰系数 0x10~0x13
	{
		ptmp16 = &gSetBattLimitPerCSpike;
		ptmp16[cmd_type - 0x10] = (u16)tmpdatfloat * 100;
		pgh52c0->savePara(&ptmp16[cmd_type - 0x10]);
	}
	else if ((cmd_type >= 0x14) && (cmd_type <= 0x17)) // 错峰电价0x14~0x17
	{
		//											ptmp16=&eleRate[1];
		//											     ptmp16[cmd_type-0x14]=(u16)tmpdatfloat*10000;
		//											       pgh52c0->savePara(&ptmp16[cmd_type-0x14]);
	}
	else if (cmd_type == 0x18) // 电池充电模式
	{
		gWorkShiftMode = tmpdatu8;
		pgh52c0->savePara(&gWorkShiftMode);
	}
	else if ((cmd_type >= 0x19) && (cmd_type <= 0x1E)) // 开始时段设置
	{

		u8 *ptmp8 = (u8 *)&cmd_dat;

		SetSPeakData(cmd_type - 0x19, ptmp8[2], ptmp8[3]);
		pgh52c0->savePara(&gsPeakTimeInteval[cmd_type - 0x19].st_yday);
	}
	else if ((cmd_type >= 0x23) && (cmd_type <= 0x2E)) // 时段1选择
	{

		SetSpeakFlag(0, cmd_type - 0x23, (SpeakFlag)tmpdatfloat);
		pgh52c0->savePara(&gSpeakFlag[0 * 6 + (cmd_type - 0x23) / 2]);
	}
	else if ((cmd_type >= 0x2F) && (cmd_type <= 0x3A)) // 时段2选择
	{

		SetSpeakFlag(1, cmd_type - 0x2F, (SpeakFlag)tmpdatfloat);
		pgh52c0->savePara(&gSpeakFlag[1 * 6 + (cmd_type - 0x2F) / 2]);
	}
	else if ((cmd_type >= 0x3B) && (cmd_type <= 0x46)) // 时段3选择
	{

		SetSpeakFlag(2, cmd_type - 0x3B, (SpeakFlag)tmpdatfloat);
		pgh52c0->savePara(&gSpeakFlag[2 * 6 + (cmd_type - 0x3B) / 2]);
	}
	else if ((cmd_type >= 0x47) && (cmd_type <= 0x52)) // 时段4选择
	{

		SetSpeakFlag(3, cmd_type - 0x47, (SpeakFlag)tmpdatfloat);
		pgh52c0->savePara(&gSpeakFlag[3 * 6 + (cmd_type - 0x47) / 2]);
	}
	else if ((cmd_type >= 0x53) && (cmd_type <= 0x5E)) // 时段5选择
	{

		SetSpeakFlag(4, cmd_type - 0x53, (SpeakFlag)tmpdatfloat);
		pgh52c0->savePara(&gSpeakFlag[4 * 6 + (cmd_type - 0x53) / 2]);
	}
	else if ((cmd_type >= 0x5F) && (cmd_type <= 0x6A)) // 时段1各小段
	{

		u8 *ptmp8 = (u8 *)&cmd_dat;
		SetIimeInteval(0, cmd_type - 0x5F, ptmp8[2], ptmp8[3]);
		pgh52c0->savePara((u8 *)&gsPeakTimeInteval[0].st_time[cmd_type - 0x5F]);
	}
	else if ((cmd_type >= 0x77) && (cmd_type <= 0x82)) // 时段2各小段
	{

		u8 *ptmp8 = (u8 *)&cmd_dat;
		SetIimeInteval(1, cmd_type - 0x77, ptmp8[2], ptmp8[3]);
		pgh52c0->savePara((u8 *)&gsPeakTimeInteval[1].st_time[cmd_type - 0x77]);
	}
	else if ((cmd_type >= 0x8F) && (cmd_type <= 0x9A)) // 时段3各小段
	{

		u8 *ptmp8 = (u8 *)&cmd_dat;
		SetIimeInteval(2, cmd_type - 0x8F, ptmp8[2], ptmp8[3]);
		pgh52c0->savePara((u8 *)&gsPeakTimeInteval[2].st_time[cmd_type - 0x8F]);
	}
	else if ((cmd_type >= 0xA7) && (cmd_type <= 0xB2)) // 时段4各小段
	{

		u8 *ptmp8 = (u8 *)&cmd_dat;
		SetIimeInteval(3, cmd_type - 0xA7, ptmp8[2], ptmp8[3]);
		pgh52c0->savePara((u8 *)&gsPeakTimeInteval[3].st_time[cmd_type - 0xA7]);
	}
	else if ((cmd_type >= 0xBF) && (cmd_type <= 0xCA)) // 时段5各小段
	{

		u8 *ptmp8 = (u8 *)&cmd_dat;
		SetIimeInteval(4, cmd_type - 0xBF, ptmp8[2], ptmp8[3]);
		pgh52c0->savePara((u8 *)&gsPeakTimeInteval[4].st_time[cmd_type - 0xBF]);
	}
	else if (cmd_type >= 0xD7)
	{
		gsafedisV = tmpdatfloat * 100;
		pgh52c0->savePara(&gsafedisV);
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::set42AB(void) // 设置错峰参数2
{

	u32 cmd_dat = 0;
	u8 cmd_type = 0;

	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;
	if ((AsciitoHex32L(&cmd_dat, &m_recvdata[2]) == 0) && (cmd_type != 0x10) && (cmd_type != 0x11))
	{
		ReturnVailData(6);
		return;
	};

	float tmpdatfloat = *((float *)&cmd_dat);
	u8 tmpdatu8 = *((u8 *)&cmd_dat);

	if (cmd_type == 0x10) // 削峰开关
	{
		if (AsciitoHex(&tmpdatu8, &m_recvdata[2]) == 0)
		{
			ReturnVailData(6);
			return;
		}
		gPeakShaveOnoff = tmpdatu8;
		pgh52c0->savePara(&gPeakShaveOnoff);
	}
	else if (cmd_type == 0x11) // 削峰配置
	{
	}
	else if (cmd_type == 0x12) // 单相模式总功率
	{
		//									    gSinglePhasePower=tmpdatfloat*10;
		//									     pgh52c0->savePara(&gSinglePhasePower);
	}
	else if (cmd_type == 0x13) // L1 相功率
	{
		//									    gAPhasePower=tmpdatfloat*10;
		//									     pgh52c0->savePara(&gAPhasePower);
	}
	else if (cmd_type == 0x14) // L2 相功率
	{
		//									    gBPhasePower=tmpdatfloat*10;
		//									     pgh52c0->savePara(&gBPhasePower);
	}
	else if (cmd_type == 0x15) // L3 相功率
	{
		//									    gCPhasePower=tmpdatfloat*10;
		//									     pgh52c0->savePara(&gCPhasePower);
	}
	else if (cmd_type == 0x16)
	{
	}
	else if (cmd_type == 0x17)
	{
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::setXXDD(void) // 设置设备信息
{
	u8 cmd_type = 0;
	if (AsciitoHex(&cmd_type, &m_recvdata[0]) == 0)
	{
		ReturnVailData(6);
		return;
	} // 无效命令;

	if (cmd_type == 0x80)
	{
		for (u8 i = 0; i < 16; i++)
		{
			AsciitoHex(&gmSN[i], &m_recvdata[(i + 1) * 2]);
		}
		gmSN[16] = 0;
		pgh52c0->writeI2C(SYS_INFO_START, gmSN, 17);
	}
	else if (cmd_type == 0x81)
	{
		for (u8 i = 0; i < 16; i++)
		{

			AsciitoHex(&gsSN[i], &m_recvdata[(i + 1) * 2]);
		}
		gsSN[16] = 0;
		pgh52c0->writeI2C(SYS_INFO_START + 17, gsSN, 17);
	}
	else if (cmd_type == 0x82)
	{
		for (u8 i = 0; i < 6; i++)
		{

			AsciitoHex(&gMAC[i], &m_recvdata[(i + 1) * 2]);
		}

		pgh52c0->writeI2C(SYS_INFO_START + 34, gMAC, 6);
	}
	else
	{
		m_rtn = 6;
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}

void CYDT1363::setXX51(void) // 工厂信息
{

	u8 moduleName[30];
	u8 factory[20];

	for (u8 i = 0; i < 30; i++)
	{
		moduleName[i] = 0x20;
	}

	for (u8 i = 0; i < 20; i++)
	{
		factory[i] = 0x20;
	}

	sprintf((char *)moduleName, (const char *)"H52C0");

	sprintf((char *)factory, (const char *)"Mentech");
	// sprintf((char *)factory,(const char *)"ZTKD");

	moduleName[strlen((const char *)moduleName)] = 0x20;
	factory[strlen((const char *)factory)] = 0x20;
	// gsw[strlen((const char *)gsw)]=0x20;//字符串无结束符，导致字符串长度获取函数返回错误，引起数组访问越界，引起重启

	for (u8 i = 0; i < 30; i++) // 1、	采集器名称
	{
		SetOneByteData(moduleName[i]);
	}

	u8 gsw[7] = {"  1.10"};
	sprintf((char *)gsw, (const char *)"V%4.2f", (float)VerNB / 100);
	gsw[5] = 0x20;
	gsw[6] = 0x20;
	for (u8 i = 0; i < 7; i++) // 版本号
	{
		SetOneByteData(gsw[i]);

		// SetOneByteData(0);
	}

	for (u8 i = 0; i < 13; i++) // 版本号
	{
		SetOneByteData(0x20);
	}

	for (u8 i = 0; i < 20; i++) // 厂家名称
	{
		SetOneByteData(factory[i]);
	}

	SetDataLen(m_sdatlen);
	Set1363Packet();
}
