#include "monitor.h"
#include "globalval.h"
#include "battery.h"

extern s16 gTestBattI;   //【调试】假电池电流(0.1A)，定义在 battery.cpp

u8 ghadbattflag = 1; // 测试 暂时认为有电池接入
u8 setPowerLimitFlag;

u8 ghadBattFlagStatus = 0;
u8 batttestcount = 0;
u16 battdeletectcount = 3600;
u16 showbattCurrent;
s16 ZoreIV = 0;
u8 ZoreIfalg = 0;

Monitor gMonitor;
Monitor *pMonitor = &gMonitor;

s8 limitIaddr[30]; // 记录能够设置单相限流模块的真正地址,初始值应设为-1表示没有有效模块,取值0~29,表示1~30号模块

u8 limitcount = 0;
s16 gSetLimitI = 550 /*0.1A*/;
u32 powrlimitA; /*A相限流值*/
;
u32 powrlimitB; /*B相限流值**/
;
u32 powrlimitC; /*C相限流值**/
;

u32 adjSetV = 51000;	

Monitor::Monitor()
{
}

Monitor::~Monitor()
{
}

void Monitor::Init()
{

	m_workMode = MOD_NONE;					 // 设置无手动转换
	m_waitfordalay = 0;						 // 清除浮/ 均充等待标专
	m_Autobootcount = gAutoPeriod * 86400;	 ////设置周期均充计时
	m_testPeriodCount = gtestPeriod * 86400; // 设置周期测试计时
	m_workStatusModeFlag = FLOAT_MOD;
	m_sleepTurnPeriodCount = gsleepTurnPeriod * TURN_TIME;
	m_sleepBattTestTimeCount = 30;

	m_psysV = (u16 *)&gpSysData[DCVOLTAGE];
	m_pbattI = (s16 *)&gpSysData[TOTAL_BATTI]; // 使能总电流电流
	m_ploadI = (u16 *)&gpSysData[USER_CURR];
	m_nolimitIflag = 1;
}

void Monitor::MonitorOnTick(void *prule)
{
	static u8 isfirstar = 0;
	static u8 battdetectMod = 0;
	u32 TaskTick = xTaskGetTickCount();
	u8 batstatus = 3;

	if (isfirstar == 0)
	{
		isfirstar = 1;
		((CanRuleLn *)prule)->SetModuleOnOff(BROADCAST, MODULE_0N); // 第一运行时打开所有模块
	}

	//SetVPara(prule);

	LimitI(prule);

	Sleep(prule);

	ChargeConversion(); // 充电模式转换
	

	if (m_sleepBattTest == 0)
	{
		if (m_workStatusModeFlag == FLOAT_MOD)
		{
			((CanRuleLn *)prule)->m_floatorequal = FLOAT_MOD;

			if ((gWorkShiftMode == 1) && (gAcFlag == 1))
			{
				if ((ACRunMode == PeakMode) || (ACRunMode == SpikeMode)) // 在高峰，尖峰，平时段都保持最低安全电压
				{
					if ((*m_psysV) < gsafedisV) // 系统电压大于安全放电电压
					{
						((CanRuleLn *)prule)->m_floatorequal = PEAK_MOD; // 峰值时段调输出电压
					}
				}
			}

			batstatus = 3;			 // 浮充
			gcourrentWorkStatus = 0; // 浮充

			if ((*((s16 *)&gpSysData[TOTAL_BATTI]) < -15) && (pMonitor->m_workStatusModeFlag != 2))
			{
				batstatus = 1;			 // 放电
				gcourrentWorkStatus = 3; // 放电
			}

			if (battdetectMod == 1) // 电池在线检测
			{
				((CanRuleLn *)prule)->m_floatorequal = TEST_MOD2;
				batstatus = 1;			 // 放电
				gcourrentWorkStatus = 2; // 测试
			}

			///////////////////////////////电池在线检测////////////////////////////////////////////////////
			if ((*((s16 *)&gpSysData[TOTAL_BATTI]) < 0.1 * gSetBattC) && (*((s16 *)&gpSysData[TOTAL_BATTI]) > -1 * 0.1 * gSetBattC) && (gcheckBatt == 1)) // 充放电电流在1%以认为无电流，要进行电流在线检测
			{
				if (((ghadBattFlagStatus == 0) && (genableTimeFlag == 1)) || ((battdeletectcount == 0) && (gSetBattC > 0)))
				{
					battdeletectcount = 3600;
					battdetectMod = 1;
					batttestcount = 20;
					ghadBattFlagStatus = 1;
				}
			}
			else
			{
				ghadBattFlagStatus = 2;
				battdeletectcount = 3600;
				ghadbattflag = 1;
				battdetectMod = 0;
			}

			if (ghadBattFlagStatus == 1)
			{
				if (batttestcount == 0) // 12
				{
					if (*((s16 *)&gpSysData[DCVOLTAGE]) > 5000)
					{
						ghadBattFlagStatus = 2; // 有电池
						// pMonitor->m_workMode=FLOAT_MOD;
						battdetectMod = 0;
						ghadbattflag = 1;
					}
					else
					{
						ghadBattFlagStatus = 3; // 没电池
						// pMonitor->m_workMode=FLOAT_MOD;
						battdetectMod = 0;
						ghadbattflag = 0;
					}
				}
			}

			//////////////////////////////////////////////////////////////////////////////////////////////
		}
		else if (m_workStatusModeFlag == EQUAL_MOD)
		{

			((CanRuleLn *)prule)->m_floatorequal = EQUAL_MOD;

			if ((gWorkShiftMode == 1) && (gAcFlag == 1))
			{
				if ((ACRunMode == PeakMode) || (ACRunMode == SpikeMode)) // 在高峰，尖峰，平时段都保持最低安全电压
				{
					if ((*m_psysV) < gsafedisV) // 系统电压大于安全放电电压
					{
						((CanRuleLn *)prule)->m_floatorequal = PEAK_MOD; // 峰值时段调输出电压
					}
				}
			}

			batstatus = 4;			 // 均充
			gcourrentWorkStatus = 1; // 均充
		}
		else if (m_workStatusModeFlag == TEST_MOD)
		{
			((CanRuleLn *)prule)->m_floatorequal = TEST_MOD;

			if ((gWorkShiftMode == 1) && (gAcFlag == 1))
			{
				if ((ACRunMode == PeakMode) || (ACRunMode == SpikeMode)) // 在高峰，尖峰，平时段都保持最低安全电压
				{
					if ((*m_psysV) < gsafedisV) // 系统电压大于安全放电电压
					{
						((CanRuleLn *)prule)->m_floatorequal = PEAK_MOD; // 峰值时段调输出电压
					}
				}
			}
			batstatus = 1;			 // 放电
			gcourrentWorkStatus = 2; // 测试
		}
	}
	else
	{
		((CanRuleLn *)prule)->m_floatorequal = TEST_MOD2;
		batstatus = 1;			 // 放电
		gcourrentWorkStatus = 2; // 测试放电
	}

	if (ghadBattFlagStatus == 2) // 电池存在,则计算SCO 及放电电量
	{
		getBattDischageSOC(TaskTick);

		pbattCap->Update(*((s16 *)&gpSysData[DCVOLTAGE]), *((s16 *)&gpSysData[TOTAL_BATTI]), TaskTick);

		(*((u16 *)&gpSysData[BATT_SOC])) = pbattCap->SOC;
	}
	else
	{
		(*((u16 *)&gpSysData[BATT_SOC])) = 0; // 电池不存在，将SOC设为0
	}

	if (ghadBattFlagStatus == 3) // 在处于无电池状态，检测到有1.5A电流存在，认为有电池
	{
		if (((*((s16 *)&gpSysData[TOTAL_BATTI]) > 0.1 * gSetBattC)) && (gSetBattC > 0))
		{
			ghadBattFlagStatus = 2;
			ghadbattflag = 1;
		}
		if (((*((s16 *)&gpSysData[TOTAL_BATTI]) < -1 * 0.1 * gSetBattC)) && (gSetBattC > 0))
		{
			ghadBattFlagStatus = 2;
			ghadbattflag = 1;
		}
	}
}

void Monitor::ChargeConversion(void) // 充电状态转换
{

	m_starEualI = (gSetStartBRI * gSetBattC / I10); //*10 ;//乘10换算出实电流倍数
	m_stopEualI = (gSetEndBRI * gSetBattC / I10);	//*10 ;//乘10换算出实电流倍数

	if (m_workStatusModeFlag == FLOAT_MOD) // 处于浮充状态
	{
		////////////////////自动均充////////////////////////////////

		// if(*((u16*)&gpSysData[BATT_SOC])<(gbootBattCap*100))
		if ((pbattCap->TotalDisChagerTime / 1000) > (gbootBattCap * 60)) // gbootBattCap用作放电时间设置，单位取分钟，按秒进行比较
			InitSOC = 1;

		if (((gAutoBootEnable == 1) && (ghadbattflag == 1) && (gWorkShiftMode != 1) && (InitSOC == 1)) ||															// 处于非错峰状态
			((gAutoBootEnable == 1) && (ghadbattflag == 1) && (gWorkShiftMode == 1) && ((ACRunMode == TroughMode) || (ACRunMode == NormalMode)) && (InitSOC == 1))) // 处于错峰状态
		{

			if (
				((*m_pbattI) > m_starEualI) && (m_starEualI > 0) //&&peakChargeEnable//处于浮充状态时，系统充电电流大于0.7I10而电池容量大于0
			)
			{

				if (m_waitfordalay == 0) // 处于非延时等待状，则进入延时状等待状态
				{
					m_waitfordalay = 1;				  // 设置为延时等待
					m_waitTimeOut = gstartdelay * 60; // 设置浮充延时倒计时
				}

				else
				{
					; // 延时等待，不做任何事情
				}

				/////////////////////////延时判定执行///////////////////////////////////////////////////////////

				if (m_waitTimeOut == 0) // 延时到时
				{
					m_workStatusModeFlag = EQUAL_MOD; // 进入均充状态
					m_waitfordalay = 0;
					m_TimeoutCount = gequalTimeMax * 3600; // 设置均充计数时长
					InitSOC = 0;
					return;
				}
			}
			else if ((*m_pbattI) < m_starEualI)
			{
				m_waitfordalay = 0; // 若发现电池电流少于均充启动电流，将等待标志清零，以重新设延时值
			}
		}
		else
		{
			m_waitfordalay = 0;
		}

		/////////////////////周期均充///////////////////////////////
		if (((gAutoPeriod > 0) && (ghadbattflag == 1) && (gWorkShiftMode != 1) && (InitSOC == 1) && (gSetBattC > 0)) ||															  // 非错峰
			((gAutoPeriod > 0) && (ghadbattflag == 1) && (gWorkShiftMode == 1) && ((ACRunMode == TroughMode) || (ACRunMode == NormalMode)) && (gSetBattC > 0) && (InitSOC == 1))) // 处于错峰下低峰状态
		{

			if (m_Autobootcount == 0)
			{
				m_workStatusModeFlag = EQUAL_MOD; // 进入均充状态
				m_waitfordalay = 0;
				m_TimeoutCount = gequalTimeMax * 3600; // 设置均充计数时长
				InitSOC = 0;
				return;
			}
		}
		else
		{
			m_waitfordalay = 0;
		}

		/////////////////////周期测试///////////////////////////////
		if (gtestPeriodEnable == 1)
		{
			if (m_testPeriodCount == 0) // 测试周期到期
			{
				m_waitfordalay = 0;
				// m_testFlag=1;
				m_TimeoutCount = gtestTimeout * 360; // 设置测时长
				m_workStatusModeFlag = TEST_MOD;
				m_workMode = MOD_NONE;
				gtestStarTimer = gTimer;
				m_vailDischargebase = m_vailDischarge; // 重新初始化放电电量偏移量
				m_vailDischargeBattTest = 0;
			  m_startVoltage = *((u16 *)&gpSysData[DCVOLTAGE]);//记录测试初始电池电压				
				return;
			}
		}

		if (m_workMode == TEST_MOD) // 手动转测试
		{
			m_waitfordalay = 0;
			// m_testFlag=1;
			m_TimeoutCount = gtestTimeout * 360; // 设置测时长
			m_workStatusModeFlag = TEST_MOD;
			m_workMode = MOD_NONE;
			gtestStarTimer = gTimer;
			m_vailDischargebase = m_vailDischarge; // 重新初始化放电电量偏移量
			m_vailDischargeBattTest = 0;
			m_startVoltage = *((u16 *)&gpSysData[DCVOLTAGE]);//记录测试初始电池电压
			return;
		}
		else if (m_workMode == EQUAL_MOD) // 手动转均充
		{
			// tmpMod=m_workMode;
			m_waitfordalay = 0;
			m_TimeoutCount = gequalTimeMax * 3600; // 设置均充计数时长
			m_workStatusModeFlag = EQUAL_MOD;
			m_workMode = MOD_NONE;
			return;
		}
	}
	else if (m_workStatusModeFlag == EQUAL_MOD) // 处于均充状态
	{

		if (((*m_pbattI) < m_stopEualI) || (m_stopEualI == 0))
		{ // 充电电电流小于均充结束电流，处于均充模式

			if (m_waitfordalay == 0) // 当处于非延时等待
			{
				m_waitfordalay = 1;				// 设置为结束等待状态
				m_waitTimeOut = genddelay * 60; //	设置均充结束延时
			}
			/////////////////////////延时判定执行///////////////////////////////////////////////////////////

			if ((m_waitTimeOut == 0) || (m_stopEualI == 0)) // 当均充结束延时到时或电池容量设为0，立即退出均充
			{
				m_workStatusModeFlag = FLOAT_MOD; // 结束均充状态进入浮充
				m_waitfordalay = 0;
				m_Autobootcount = 86400 * gAutoPeriod;
				;					  // 均充转浮充时，重置周期均充计数值
				pbattCap->ReSetCap(); // 重置SOC为百分一百,清空放电总时长
				return;
			}
		}
		else if ((*m_pbattI) > m_stopEualI)
		{
			m_waitfordalay = 0; // 若发现电池电流大于均充结束电流，将等待标志清零，以重新设延时值
		}

		if (m_TimeoutCount == 0) // 达到最大均充时长
		{
			m_workStatusModeFlag = FLOAT_MOD; // 结束均充状态进入浮充
			m_waitfordalay = 0;
			m_Autobootcount = 86400 * gAutoPeriod; // 均充转浮充时，重置周期均充计数值
			pbattCap->ReSetCap();				   // 重置SOC为百分一百,清空放电总时长
			return;
		}

		if (m_workMode == FLOAT_MOD) // 浮充模式
		{
			m_workMode = MOD_NONE;
			m_waitfordalay = 0;
			m_workStatusModeFlag = FLOAT_MOD;
			m_Autobootcount = 86400 * gAutoPeriod; // 均充转浮充时，重置周期均充计数值
			return;
		}
	}
	else if (m_workStatusModeFlag == TEST_MOD) // 处于测试状态
	{

		if (
			((*m_psysV) < gtestV) ||						 // 电压模式,保底条件
			((gbattTestMod == 0) && (m_TimeoutCount == 0)) ||						 // 时长模式
			((gbattTestMod == 2) && (m_vailDischargeBattTest >= gBattDisCap)) ||	 // 放电电量模式
			((gbattTestMod == 3) && ((*(u16 *)&gpSysData[BATT_SOC]) <= gBattDisSoc)) // SOC
		)
		{
			if(((*m_psysV) < gtestV)&&(gbattTestMod!=1))
			{
			BTC_Low = 1;  //触发保底条件则告警
			}  
			else
		  BTC_Low = 0; 
			m_workMode = MOD_NONE;
			m_workStatusModeFlag = FLOAT_MOD;
			gtestStopTimer = gTimer; // 记录结束时间
			gtestSaveFlag = 1;		   // 设置保存标志
			m_saveDischarge = m_vailDischargeBattTest;     //实际放电电量
			m_testPeriodCount = gtestPeriod * 86400;       // 重置周期测试计时			
			m_endVoltage = *((u16 *)&gpSysData[DCVOLTAGE]);//记录放电测试结束电池电压
			return;
		}

		if (m_workMode == FLOAT_MOD) // 浮充模式
		{
			m_workMode = MOD_NONE;
			m_waitfordalay = 0;
			//  m_testFlag=0;
			m_workStatusModeFlag = FLOAT_MOD;
			gtestStopTimer = gTimer; // 记录结束时间
			gtestSaveFlag = 1;		 // 设置保存标志
			m_saveDischarge = m_vailDischarge;
			m_testPeriodCount = gtestPeriod * 86400; // 重置周期测试计时
			return;
		}
	}
}

void Monitor::ChargeConversionAndSleepOnSec(void) // 每秒设用本函数一次
{

	if (m_workStatusModeFlag == TEST_MOD)
	{
		if (m_TimeoutCount > 0)
			m_TimeoutCount--; // 测试时长，以秒为单位,最长计数为65536s
	}

	if (m_waitfordalay == 1) // 浮充转均充启动延时，均充转浮充结束延时
	{
		if (m_waitTimeOut > 0)
			m_waitTimeOut--; // 将分钟转秒为计算
	}

	if (m_workStatusModeFlag == EQUAL_MOD)
	{
		if (m_TimeoutCount > 0)
			m_TimeoutCount--; // 最大均充延时计数，以s钟为单位
	}

	if (m_workStatusModeFlag == FLOAT_MOD)
	{
		if (gAutoPeriod > 0) // 周期均充使能状态下加秒
		{

			if (m_Autobootcount > 0)
				m_Autobootcount--; // 自动均充周期计数，以秒为单位
		}

		if (gtestPeriodEnable == 1) // 周期测试使能状态下加秒
		{
			if (m_testPeriodCount > 0)
				m_testPeriodCount--; // 测试周期计数，以秒为单位
		}
	}

	if ((gSleepOnoff == 1) && (ghadbattflag == 1))
	{
		if (m_sleepBattTestTimeCount > 0) // 拉低电压，测试电池是否存计数
			m_sleepBattTestTimeCount--;

		if (m_sleepPeriodCount > 0) // 休眠测试周期
		{
			m_sleepPeriodCount--;
		}

		if (m_sleepLastFlag == 1) // 达到休眠最优状态
		{
			if (m_sleepTurnPeriodCount > 0)
			{
				m_sleepTurnPeriodCount--; // 模块休眠周期轮换计数
			}
		}
	}
}

u32 maxfloaV;
u32 maxequalV;
void Monitor::SetVPara(void *prule) // 浮均充温度补尝，错峰达到放电深度时跟踪电池电压
{

	s16 distmp = *((s16 *)(&gpSysData[ENV_TEMP]));

	 maxfloaV = (u32)(gSetfloatV * 10);
	if (gtmpCompEn == 1) // 温度补偿使能,补偿浮充电压
	{
		u16 tmpV;
		s16 tmpC;

		tmpC = distmp - 2500;
		if (tmpC > 2000)
			tmpC = 2000; // 最高保偿不超45度，超过45度按45度
		if (tmpC < -2000)
			tmpC = -2000; // 最低保偿不低于5度，不低于5度按5度

		tmpV = gSetfloatV * 10 - tmpC * gtmpFactor16 / 100;
		maxfloaV = (u32)(tmpV);
	}

	maxequalV = (u32)(gSetequalV * 10);
	if (gtmpCompEn == 1) // 温度补偿使能,补偿均充电压
	{
		u16 tmpV;
		s16 tmpC;

		tmpC = distmp - 2500;
		if (tmpC > 2000)
			tmpC = 2000; // 最高保偿不超45度，超过45度按45度
		if (tmpC < -2000)
			tmpC = -2000; // 最低保偿不低于5度，不低于5度按5度

		tmpV = gSetequalV * 10 - tmpC * gtmpFactor16 / 100;
		maxequalV = (u32)(tmpV);
	}

	
/*
	u16 disbattC = gdisDeep * gSetBattC / 1000;
	if ((gWorkShiftMode == 1) && (gAcFlag == 1))
	{
		if (m_limitBattDischargeflag == 0)
		{
			if (m_vailDischarge >= disbattC) // 当统计的放电电量大于电池放电深度时，将输出电压值设到电池电压值
			{
				m_limitBattDischargeflag = 1;
				disVtmp = 0;
				saveBattV = (*m_psysV);
				ZoreIfalg = 0;
			}
		}
		else if (m_limitBattDischargeflag == 1)
		{

			if ((*m_pbattI) < -5)
				disVtmp += 5;
			else if ((*m_pbattI) > 5)
				disVtmp--;
			u32 tmpp = 0;
			tmpp = (u16)(saveBattV * 10 + disVtmp);
			if (tmpp < 53000)
			{
				((CanRuleLn *)prule)->m_vfloat = tmpp;

				((CanRuleLn *)prule)->m_vequal = tmpp;
			}
			ZoreIfalg = 0;
		}

		if (ZoreIfalg == 1)
		{
			((CanRuleLn *)prule)->m_vfloat = gsafedisV * 10;
			((CanRuleLn *)prule)->m_vequal = gsafedisV * 10;
		}
	}
	else
	{
		m_limitBattDischargeflag = 0;
	}
	
	*/
}

void Monitor::LimitI(void *prule)
{
	u8 msmrCount = 0;			   // 整流模块数量
	u8 mscrCount = 0;			   // 光伏模块数量
	u8 phaddrcount[3] = {0, 0, 0}; // 记录各相位模块的数目

//	if (setPowerLimitFlag == 1) // 设置单相限流
//	{
//		if (limitIaddr[limitcount] != -1)
//		{
//			u16 *vp16data = (u16 *)pModuledata->GetDataAddr(LIMITCURRENT);
//			((CanRuleLn *)prule)->m_setData = vp16data[limitIaddr[limitcount]];
//			((CanRuleLn *)prule)->m_setAddr = limitIaddr[limitcount] + 1;
//			((CanRuleLn *)prule)->m_isCmd = 1;
//			((CanRuleLn *)prule)->m_setCmd = SET_CURRENT_LIMIT;
//			limitcount++;
//			return; // 设置某一个模块的限流值后，立即返回，准备设置下一个，直流设置完毕
//		}
//		else
//		{
//			setPowerLimitFlag = 0;
//			limitcount = 0;
//		}
//	}

	// if(gMaxModuleCurr<180||gMaxModuleCurr>1100)gMaxModuleCurr=550;//若模块最大输出设置少30A或大于100A 最模块最大输出为75A

	u32 oklist = ((CanRuleLn *)prule)->m_ModuleAddrlistOK;
	u16 *vpdata = (u16 *)pModuledata->GetDataAddr(CURRENT);
	u16 *vp16data = (u16 *)pModuledata->GetDataAddr(LIMITCURRENT);
	u8 *pv8dat = (u8 *)pModuledata->GetDataAddr(ONOFF);
	u8 *v8data = (u8 *)pModuledata->GetDataAddr(MODULETYPE);
	u8 *v8phdata = (u8 *)pModuledata->GetDataAddr(PHASEPOSITION);

	*((s16 *)&gpSysData[LOADCURR]) = 0;
	*((s16 *)&gpSysData[RECT_CURR]) = 0;
	*((s16 *)&gpSysData[SOLAR_CURR]) = 0;
	for (u8 addr = 0; addr < 32; addr++) // 统计模块类型及数量
	{
		if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
		{
			if (pv8dat[addr] == 0) // 查找开机的模块数
			{
				*((s16 *)&gpSysData[LOADCURR]) += (vpdata[addr] / 10); // 总模块电流 总电流单位取 0.1A

				if (v8data[addr] == ACDC) // 整流模块数量统计
				{
					msmrCount++;
					*((s16 *)&gpSysData[RECT_CURR]) += (vpdata[addr] / 10);

					if (v8phdata[addr] % 3 == 1)
					{
						phaddrcount[1]++; // 统计A相模块个数
					}
					if (v8phdata[addr] % 3 == 2)
					{
						phaddrcount[2]++; // 统计B相模块个数
					}
					if ((v8phdata[addr] % 3 == 0) && (v8phdata[addr] > 0))
					{
						phaddrcount[0]++; // 统计C相模块个数
					}
				}

				if (v8data[addr] == DCDC) // 统计光伏数量统计
				{

					mscrCount++;

					*((s16 *)&gpSysData[SOLAR_CURR]) += (vpdata[addr] / 10);
				}
			}
		}
	}

	
	if (*((u16 *)&gpSysData[LOADCURR]) > (*m_pbattI))
	{
		(*m_ploadI) = *((u16 *)&gpSysData[LOADCURR]) - (*m_pbattI);
	}
	else
		(*m_ploadI) = 0;
	
	
  gSetLimitI = (gSetBattC / 1) * ((s16)gSetBattLimitPerC) / 10;	
	
	
	
	 SetVPara(prule);  
	
	
	u32 limitV =0;
	
	if(m_workStatusModeFlag == FLOAT_MOD){
		 limitV = maxfloaV;
	}else if(m_workStatusModeFlag == EQUAL_MOD){
		 limitV = maxequalV;
	}
		
	

	static s32 disVtmp = 0;
	if(synflag || (gTestBattI != 0))   //【调试】gTestBattI非0时强制进入本段并注入假电流
	{
		synflag=0;
			*((s16 *)&gpSysData[TOTAL_BATTI]) = gTestBattI ? (s16)gTestBattI : totalBattI;
			// SOC 停充判定：全部在线电池 >设定值(95%)停充，全部 <90% 恢复
			static u8 stopCharge = 0;
			u8 allAbove95 = 1;
			u8 allBelow90 = 1;
			u8 onlineCnt = 0;                       // 统计在线的电池数
			for(u8 i = 0; i < LI_BATTERY_NUM; i++)
			{
					if(batt[i].Nexttime == 0) continue; // 掉线/没接，跳过
					onlineCnt++;
					if(batt[i].B_SOC < pvSocBattSet)  
						allAbove95 = 0;
					if(batt[i].B_SOC >= 90)           
						allBelow90 = 0;
			}

		 if( onlineCnt > 0)
			{
					if(allAbove95)      
						stopCharge = 1;   // 全部在线电池 ≥95% → 停充
					else if(allBelow90) 
						stopCharge = 0;   // 全部在线电池 <90% → 恢复
			}

			// 有效限流点：停充时=0
			s32 effLimitI = stopCharge ? 0 : gSetLimitI;

			//  按偏差分级调压
			s32 err = (*m_pbattI) - effLimitI;   // 偏差(0.1A)

			
	 s32 step;
    s32 absErr = err > 0 ? err : -err;

    if(absErr < 8)                    // 死区: 电流≈上限(±0.8A), 不动作防抖
    {
        disVtmp = disVtmp;            // 保持, 不积分不清零
    }
    else if(err > 0)                  // ===== 超流限压通道: 电压向下调 =====
    {
        step = absErr / 2 + 5;        // 连续: 0.9A→8, 5A→21, 30A→105
				
        if(step > 150) step = 150;    // 单步上限(与原来大档一致, 防突变)
        if((disVtmp - step + adjSetV) < 47500)   // 下限保护(电池电压区)
            disVtmp = 47500 - adjSetV;
        else
            disVtmp -= step;
    }
    else                              // ===== 回充通道: 电压向 limitV 抬 =====
    {
        step = absErr / 2 + 5;        // 连续: 放电越深抬得越快
        if(step > 150) step = 150;
        if((disVtmp + step + adjSetV) > (s32)limitV)  // 顶到浮充即到位
            disVtmp = limitV - adjSetV;               // 电压已到 limitV 就保持
        else
            disVtmp += step;
    }

			// 钳位到 limitV
			u32 tmpp = (adjSetV + disVtmp);
//			{
				if(tmpp < limitV) {
						((CanRuleLn *)prule)->m_vfloat = tmpp;
						((CanRuleLn *)prule)->m_vequal = tmpp;
				}
				else  {
						((CanRuleLn *)prule)->m_vfloat = limitV;
						((CanRuleLn *)prule)->m_vequal = limitV;
				}
 
	}
//	else
//	{
//	((CanRuleLn *)prule)->m_vfloat=(u32)(gSetfloatV*10);
//	}

	

	
	
/*	
	if ((gWorkShiftMode == 1) && (gAcFlag == 1)) // 使能错峰
	{

		if ((*m_psysV) > gsafedisV) // 系统电压大于安全放电电压
		{
			if (ACRunMode == TroughMode) // 谷
			{
				gSetLimitI = (gSetBattC / 1) * (*(s16 *)&gSetBattLimitPerCTrough) / 10;
				m_nolimitIflag = 0;
				//							 if((( * m_pbattI)<5))//铅酸且在放电状态时不限流
				//							 {
				//								  m_nolimitIflag=1;
				//							 }
				m_limitBattDischargeflag = 0; // 释放放电深度标志
				m_vailDischarge = 0;
			}
			else if (ACRunMode == PeakMode) // 高峰
			{
				gSetLimitI = (gSetBattC / 1) * (*(s16 *)&gSetBattLimitPerCPeak) / 10;
				m_nolimitIflag = 0;
			}
			else if (ACRunMode == NormalMode) // 平时段
			{
				gSetLimitI = (gSetBattC / 1) * (*(s16 *)&gSetBattLimitPerCNormal) / 10;
				m_nolimitIflag = 0;
				//							 if((( * m_pbattI)<5))//铅酸且在放电状态时不限流
				//							 {
				//								  m_nolimitIflag=1;
				//							 }
				m_limitBattDischargeflag = 0; // 释放放电深度标志
				m_vailDischarge = 0;
			}
			else if (ACRunMode == SpikeMode) // 尖峰
			{
				gSetLimitI = (gSetBattC / 1) * (*(s16 *)&gSetBattLimitPerCSpike) / 10;
				m_nolimitIflag = 0;
			}
			else if (ACRunMode == RUNNULL) // 空闲
			{
				gSetLimitI = (gSetBattC / 1) * (*(s16 *)&gSetBattLimitPerC) / 10; // 电池限流值为 0.15C C:电池1小时放电量 gSetBattC (50AH /1小时放电量为) 50A* gSetBattLimitI (15 *0.01%)=7.5A 表示为 50*15/10 （0.1A）
				m_nolimitIflag = 0;
				//							 if((( * m_pbattI)<5))//铅酸且在放电状态时不限流
				//							 {
				//								  m_nolimitIflag=1;
				//							 }
				m_limitBattDischargeflag = 0; // 释放放电深度标志
				m_vailDischarge = 0;
			}
		}
		else // 系统电压小于等于安全放电电压,将限流值设定为平时充电限流值充许正常充电
		{
			gSetLimitI = (gSetBattC / 1) * ((s16)gSetBattLimitPerC) / 10; // 电池限流值为 0.15C C:电池1小时放电量 gSetBattC (50AH /1小时放电量为) 50A* gSetBattLimitI (15 *0.01%)=7.5A 表示为 50*15/10 （0.1A）
			m_nolimitIflag = 0;
			if (((*m_pbattI) < 5)) // 铅酸且在放电状态时不限流
			{
				m_nolimitIflag = 1;
			}
			m_limitBattDischargeflag = 0; // 释放放电深度标志
			m_vailDischarge = 0;
		}

		u16 disbattC = gdisDeep * gSetBattC / 1000;
		if ((m_vailDischarge > disbattC) && (m_limitBattDischargeflag == 1)) // 当电池充计放电电量大于放电深度时
		{
			m_nolimitIflag = 1; // 不限流
		}
	}
	else // 未使能错峰
	{

		gSetLimitI = (gSetBattC / 1) * ((s16)gSetBattLimitPerC) / 10; // 电池限流值为 0.15C C:电池1小时放电量 gSetBattC (50AH /1小时放电量为) 50A* gSetBattLimitI (15 *0.01%)=7.5A 表示为 50*15/10 （0.1A）
		m_nolimitIflag = 0;
		if (((*m_pbattI) < 5)) // 铅酸且在放电状态时不限流
		{
			m_nolimitIflag = 1;
		}
	}

	u16 totalpowr;

	if ((gPeakShaveOnoff == 1) && (gAcFlag == 1)) // 削峰使能，交流存在时有效
	{
		if ((gWorkShiftMode == 1) && (gAcFlag == 1))
		{								 // 错峰使能按错峰时段限功率
			if (ACRunMode == TroughMode) // 谷
			{

				totalpowr = gPeakShavePowerTrough;
			}
			else if (ACRunMode == PeakMode) // 高峰
			{

				totalpowr = gPeakShavePowerPeak;
			}
			else if (ACRunMode == NormalMode) // 平时段
			{

				totalpowr = gPeakShavePowerNormal;
			}
			else if (ACRunMode == SpikeMode) // 尖峰
			{

				totalpowr = gPeakShavePowerSpike;
			}
			else if (ACRunMode == RUNNULL) // 空闲
			{

				totalpowr = gPeakShavePowerNormal;
			}
		}
		else
		{
			totalpowr = gPeakShavePowerNormal; // 一般情况也取平时段的功率
		}
	}

	u16 battlimit;

	if (*((u16 *)&gpSysData[LOADCURR]) > (*m_pbattI))
	{
		(*m_ploadI) = *((u16 *)&gpSysData[LOADCURR]) - (*m_pbattI);
	}
	else
		(*m_ploadI) = 0;

	if ((msmrCount > 0) || (mscrCount > 0)) // 模块数量大于0，即最小存在一个模块
	{

		battlimit = gSetLimitI + (*m_ploadI) - *((s16 *)&gpSysData[SOLAR_CURR]); // 计算总限流值=gSetLimitI+loadI-	*((s16 *)&gpSysData[SOLAR_CURR]);//计算总限流值

		static u8 gchargeStatus = 0;

		if (((battlimit > 20 * msmrCount) && (gchargeStatus != 2)) || ((battlimit > 20 * msmrCount + 15) && (gchargeStatus == 2)) || (gSetBattC == 0)) // 电池量容为0
		{
			gchargeStatus = 1; // 限整流模块电流
		}
		else if ((battlimit <= 20 * msmrCount) && (mscrCount > 0))
		{
			gchargeStatus = 2; // 限光伏模块电流
		}
		else if (((gWorkShiftMode == 1) && (gAcFlag == 1) && (ACRunMode == PeakMode)) || ((gWorkShiftMode == 1) && (gAcFlag == 1) && (ACRunMode == SpikeMode)))
		{
			gchargeStatus = 1; // 限整流模块电流
		}

		if (gchargeStatus == 1) // 扣除光伏输出后，不足以支持电池充电电流与负载，设置整流模块限流，光伏全功率输出
		{
			if ((gSetBattC == 0) || (*((s16 *)&gpSysData[DCVOLTAGE])) < 4500)
				m_nolimitIflag = 1;

			if (m_nolimitIflag == 0) // 无限流标志为0，可设置限流
			{

				if (*(s16 *)&battlimit > 20 * msmrCount)
				{
					ZoreIfalg = 0;
					m_lmitI = battlimit * 100 / msmrCount;

					if (m_lmitI > (gMaxModuleCurr * 100))
						m_lmitI = gMaxModuleCurr * 100;
					ZoreIfalg = 0;

				} // 设算单个模块限流值
				else // 限流为负时
				{
					if (((gWorkShiftMode == 1) && (gAcFlag == 1) && (ACRunMode == PeakMode)) || ((gWorkShiftMode == 1) && (gAcFlag == 1) && (ACRunMode == SpikeMode)))
					{
						// m_lmitI=gMaxModuleCurr*100;//放开限流

						if (*((u16 *)&gpSysData[2]) > 5) // 模块输出电流大于0.5A时，将模块电流调下来看电池输出
						{
							ZoreIfalg = 1;
							ZoreIV -= 1;
						}
					}

				} // 将模块输出设为0让电放电

				m_OlmitI = gMaxModuleCurr * 100; // 光伏模块此时不作限流
			}
			else // 无限流标志为1，限流值设置为模块的最大输出值（当电池容量设为0，或电压小于45V）
			{

				m_lmitI = gMaxModuleCurr * 100;
				m_OlmitI = gMaxModuleCurr * 100;
			}

			if ((gPeakShaveOnoff == 0) || (gSetBattC == 0)) // 不限功率(交流电不存在时)电池容量设为0时也不限功率（当onlimitI=1时，会无条件地对各整流模块广播最大限流值）
			{
				if (((*((s16 *)&gpSysData[DCVOLTAGE])) < 4500)) //||(( * m_pbattI)<=0))//当输出少于45V，恢复模块最大限流值,电池放电或无电池电池时，不限流
				{

					m_lmitI = gMaxModuleCurr * 100;
				}
				((CanRuleLn *)prule)->m_Ilimit = m_lmitI; // 设置整流模块限流值
			}
			else // 限功率（分相限功率）
			{

				powrlimitA = totalpowr * 10 / 3;
				powrlimitB = totalpowr * 10 / 3;
				powrlimitC = totalpowr * 10 / 3;

				if (gAcPhase == 1) // A
				{
					powrlimitA = powrlimitA - gAcRateP * 10; // 空调相位在A相
				}
				else if (gAcPhase == 2) // B
				{
					powrlimitB = powrlimitB - gAcRateP * 10; // 空调相位在B相
				}
				else if (gAcPhase == 0) // C
				{
					powrlimitC = powrlimitC - gAcRateP * 10; // 空调相位在C相
				}

				if (phaddrcount[1] > 0) // A相存在模块
				{

					powrlimitA = powrlimitA * 9 * 10;							  // 系统效率接90%计算  放大100倍
					powrlimitA = 1000 * powrlimitA / (*m_psysV) / phaddrcount[1]; // A相单模块平均限流
				}
				else
				{
					powrlimitA = 0;
				}

				if (phaddrcount[2] > 0) // B相存在模块
				{

					powrlimitB = powrlimitB * 9 * 10;							  // 系统效率接90%计算  放大100倍
					powrlimitB = 1000 * powrlimitB / (*m_psysV) / phaddrcount[2]; // B相单模块平均限流
				}
				else
				{
					powrlimitB = 0;
				}

				if (phaddrcount[0] > 0) // C相存在模块
				{

					powrlimitC = powrlimitC * 9 * 10;							  // 系统效率接90%计算  放大100倍
					powrlimitC = 1000 * powrlimitC / (*m_psysV) / phaddrcount[0]; // C相单模块平均限流
				}
				else
				{
					powrlimitC = 0;
				}

				if ((m_lmitI < powrlimitA) && (m_lmitI < powrlimitB) && (m_lmitI < powrlimitC)) // 单模块平均流限都小于单相平均限流，使用单模块平均限流
				{
					if (((*((s16 *)&gpSysData[DCVOLTAGE])) < 4500)) //||(( * m_pbattI)<=0))//当输出少于45V，恢复模块最大限流值,电池放电或无电池电池时，不限流
					{
						// m_lmitI=4*m_lmitI;
						m_lmitI = gMaxModuleCurr * 100;
					}
					((CanRuleLn *)prule)->m_Ilimit = m_lmitI; // 设置整流模块限流值
				}
				else // 单模块平均流限都大于单相平均限流，使用单相平均限流
				{
					u8 i;
					///////////////////////////////////////////找出三相中，最小的那一相/////////////////
					u8 PMin = 0;
					if (powrlimitA <= powrlimitB)
					{
						if (powrlimitA <= powrlimitC)
						{
							PMin = 1;
						}
						else // C<A<B
						{
							PMin = 3;
						}
					}
					else // B<A
					{
						if (powrlimitB <= powrlimitC)
						{
							PMin = 2;
						}
						else // C<B<A
						{
							PMin = 3;
						}
					}

					for (i = 0; i < 20; i++) // 目前只支持20个模块
					{
						limitIaddr[i] = -1;
					}

					if (PMin == 1) // 三相比效中，A相最小
					{
						i = 0;
						for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
						{
							{
								if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
									if (pv8dat[addr] == 0)			  // 查找开机的模块数
									{
										if (v8data[addr] == ACDC) // 整流模块
										{
											if ((v8phdata[addr] % 3) == 1) // A相
											{
												vp16data[addr] = powrlimitA;
												limitIaddr[i++] = addr;
											}
										}
									}
							}
						}

						{ /////////////////////////////////后续比较///////////////////////////////////////////////////////////////////

							m_lmitI = m_lmitI * msmrCount - powrlimitA * phaddrcount[1]; // 扣减A相电流，重新计算剩余限流值
							msmrCount = msmrCount - phaddrcount[1];						 // 扣减A相模块的个数
							m_lmitI = m_lmitI / msmrCount;
							if ((m_lmitI < powrlimitB) && (m_lmitI < powrlimitC)) // 重新设置限流值小于BC相限流
							{
								for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
								{
									{
										if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
											if (pv8dat[addr] == 0)			  // 查找开机的模块数
											{
												if (v8data[addr] == ACDC) // 整流模块
												{
													if ((v8phdata[addr] % 3) != 1) // 设置所有非A相模块限流流
													{
														vp16data[addr] = m_lmitI;
														limitIaddr[i++] = addr;
													}
												}
											}
									}从1 
								}
							}
							else // mI重新设置限流值中不小BC相限流
							{
								if (powrlimitB < powrlimitC) // 若B相小于C相，设置B相
								{
									for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
									{
										{
											if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
												if (pv8dat[addr] == 0)			  // 查找开机的模块数
												{
													if (v8data[addr] == ACDC) // 整流模块
													{
														if ((v8phdata[addr] % 3) == 2) // B相
														{
															vp16data[addr] = powrlimitB;
															limitIaddr[i++] = addr;
														}
													}
												}
										}
									}

									m_lmitI = m_lmitI * msmrCount - powrlimitB * phaddrcount[2]; // 剩除限流扣减B相限流
									msmrCount = msmrCount - phaddrcount[2];						 // 扣减B相模块的个数
									m_lmitI = m_lmitI / msmrCount;
									if (powrlimitC < m_lmitI) // C小于重新设置值
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if (((v8phdata[addr] % 3) == 0) && (v8phdata[addr] > 0)) // C相
															{
																vp16data[addr] = powrlimitC;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
									else // mI<C 将重新设置值写入C
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if (((v8phdata[addr] % 3) == 0) && (v8phdata[addr] > 0)) // C相
															{
																vp16data[addr] = m_lmitI;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
								}
								else /// 若C相小于B相，设置C相
								{
									for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
									{
										{
											if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
												if (pv8dat[addr] == 0)			  // 查找开机的模块数
												{
													if (v8data[addr] == ACDC) // 整流模块
													{
														if (((v8phdata[addr] % 3) == 0) && (v8phdata[addr] > 0)) // C相
														{
															vp16data[addr] = powrlimitC;
															limitIaddr[i++] = addr;
														}
													}
												}
										}
									}

									m_lmitI = m_lmitI * msmrCount - powrlimitC * phaddrcount[0]; // 剩除限流扣减C相限流
									msmrCount = msmrCount - phaddrcount[0];						 // 扣减C相模块的个数
									m_lmitI = m_lmitI / msmrCount;
									if (powrlimitB < m_lmitI) // B<mI
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if ((v8phdata[addr] % 3) == 2) // B相
															{
																vp16data[addr] = powrlimitB;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
									else // mI<=B
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if ((v8phdata[addr] % 3) == 2) // B相
															{
																vp16data[addr] = m_lmitI;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
								}
							}

						} //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
					}
					else if (PMin == 2) // 三相比效中，B相最小
					{
						i = 0;
						for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
						{
							{
								if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
									if (pv8dat[addr] == 0)			  // 查找开机的模块数
									{
										if (v8data[addr] == ACDC) // 整流模块
										{

											if ((v8phdata[addr] % 3) == 2) // B相
											{
												vp16data[addr] = powrlimitB;
												limitIaddr[i++] = addr;
											}
										}
									}
							}
						}
						{ /////////////////////////////////后续比较///////////////////////////////////////////////////////////////////

							m_lmitI = m_lmitI * msmrCount - powrlimitB * phaddrcount[2]; // 扣减B相电流，重新计算剩余限流值
							msmrCount = msmrCount - phaddrcount[2];						 // 扣减B相模块的个数
							m_lmitI = m_lmitI / msmrCount;
							if ((m_lmitI < powrlimitA) && (m_lmitI < powrlimitC)) // 重新设置限流值小于AC相限流
							{
								for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
								{
									{
										if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
											if (pv8dat[addr] == 0)			  // 查找开机的模块数
											{
												if (v8data[addr] == ACDC) // 整流模块
												{
													if ((v8phdata[addr] % 3) != 2) // 不为AC相模块设置限流值
													{
														vp16data[addr] = m_lmitI;
														limitIaddr[i++] = addr;
													}
												}
											}
									}
								}
							}
							else // mI重新设置限流值中不小AC相限流
							{
								if (powrlimitA < powrlimitC) // 若A相小于C相，设置A相
								{
									for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
									{
										{
											if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
												if (pv8dat[addr] == 0)			  // 查找开机的模块数
												{
													if (v8data[addr] == ACDC) // 整流模块
													{
														if ((v8phdata[addr] % 3) == 1) // A相
														{
															vp16data[addr] = powrlimitA;
															limitIaddr[i++] = addr;
														}
													}
												}
										}
									}

									m_lmitI = m_lmitI * msmrCount - powrlimitA * phaddrcount[1]; // 剩除限流扣减B相限流
									msmrCount = msmrCount - phaddrcount[1];						 // 扣减A相模块的个数
									m_lmitI = m_lmitI / msmrCount;
									if (powrlimitC < m_lmitI) // C相小于mI重新设置限流值，设置C相
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if (((v8phdata[addr] % 3) == 0) && (v8phdata[addr] > 0)) // C相
															{
																vp16data[addr] = powrlimitC;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
									else // mI重新设置限流值小于C相，设置mI
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if (((v8phdata[addr] % 3) == 0) && (v8phdata[addr] > 0)) // C相
															{
																vp16data[addr] = m_lmitI;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
								}
								else // 若C相小于A相，设置C相
								{
									for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
									{
										{
											if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
												if (pv8dat[addr] == 0)			  // 查找开机的模块数
												{
													if (v8data[addr] == ACDC) // 整流模块
													{
														if (((v8phdata[addr] % 3) == 0) && (v8phdata[addr] > 0)) // C相
														{
															vp16data[addr] = powrlimitC;
															limitIaddr[i++] = addr;
														}
													}
												}
										}
									}

									m_lmitI = m_lmitI * msmrCount - powrlimitC * phaddrcount[0]; // 剩除限流扣减C相限流
									msmrCount = msmrCount - phaddrcount[0];						 // 扣减C相模块的个数
									m_lmitI = m_lmitI / msmrCount;
									if (powrlimitA < m_lmitI) // A相小于mI重新设置限流值，设置A相
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if ((v8phdata[addr] % 3) == 1) // A相
															{
																vp16data[addr] = powrlimitA;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
									else // mI重新设置限流值小于A相，设置mI
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if ((v8phdata[addr] % 3) == 1) // A相
															{
																vp16data[addr] = m_lmitI;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
								}
							}

						} //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
					}
					else if (PMin == 3) // 三相比效中，B相最小
					{
						i = 0;
						for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
						{
							{
								if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
									if (pv8dat[addr] == 0)			  // 查找开机的模块数
									{
										if (v8data[addr] == ACDC) // 整流模块
										{

											if (((v8phdata[addr] % 3) == 0) && (v8phdata[addr] > 0)) // C相
											{
												vp16data[addr] = powrlimitC;
												limitIaddr[i++] = addr;
											}
										}
									}
							}
						}
						{ /////////////////////////////////后续比较///////////////////////////////////////////////////////////////////

							m_lmitI = m_lmitI * msmrCount - powrlimitC * phaddrcount[0]; // 扣减C相电流，重新计算剩余限流值
							msmrCount = msmrCount - phaddrcount[0];						 // 扣减C相模块的个数
							m_lmitI = m_lmitI / msmrCount;
							if ((m_lmitI < powrlimitA) && (m_lmitI < powrlimitB)) // 重新设置限流值小于AB相限流
							{
								for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
								{
									{
										if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
											if (pv8dat[addr] == 0)			  // 查找开机的模块数
											{
												if (v8data[addr] == ACDC) // 整流模块
												{
													if ((v8phdata[addr] % 3) != 0) // 不为C相的模块
													{
														vp16data[addr] = m_lmitI;
														limitIaddr[i++] = addr;
													}
												}
											}
									}
								}
							}
							else // 重新设置限流值不小于AB相限流
							{
								if (powrlimitA < powrlimitB) // A<B
								{
									for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
									{
										{
											if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
												if (pv8dat[addr] == 0)			  // 查找开机的模块数
												{
													if (v8data[addr] == ACDC) // 整流模块
													{
														if ((v8phdata[addr] % 3) == 1) // A相
														{
															vp16data[addr] = powrlimitA;
															limitIaddr[i++] = addr;
														}
													}
												}
										}
									}

									m_lmitI = m_lmitI * msmrCount - powrlimitA * phaddrcount[1]; // 剩除限流扣减B相限流
									msmrCount = msmrCount - phaddrcount[1];						 // 扣减B相模块的个数
									m_lmitI = m_lmitI / msmrCount;
									if (powrlimitB < m_lmitI) // B<mI
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if ((v8phdata[addr] % 3) == 2) // B相
															{
																vp16data[addr] = powrlimitB;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
									else // mI<=B
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if ((v8phdata[addr] % 3) == 2) // B相
															{
																vp16data[addr] = m_lmitI;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
								}
								else // B<=A
								{
									for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
									{
										{
											if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
												if (pv8dat[addr] == 0)			  // 查找开机的模块数
												{
													if (v8data[addr] == ACDC) // 整流模块
													{
														if ((v8phdata[addr] % 3) == 2) // B相
														{
															vp16data[addr] = powrlimitB;
															limitIaddr[i++] = addr;
														}
													}
												}
										}
									}

									m_lmitI = m_lmitI * msmrCount - powrlimitB * phaddrcount[2]; // 剩除限流扣减C相限流
									msmrCount = msmrCount - phaddrcount[2];						 // 扣减C相模块的个数
									m_lmitI = m_lmitI / msmrCount;
									if (powrlimitA < m_lmitI) // A<mI
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if ((v8phdata[addr] % 3) == 1) // A相
															{
																vp16data[addr] = powrlimitA;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
									else // mI<=A
									{
										for (u8 addr = 0; addr < 32; addr++) // 为在线开机模块分配单相单模块限流值
										{
											{
												if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
													if (pv8dat[addr] == 0)			  // 查找开机的模块数
													{
														if (v8data[addr] == ACDC) // 整流模块
														{
															if ((v8phdata[addr] % 3) == 1) // A相
															{
																vp16data[addr] = m_lmitI;
																limitIaddr[i++] = addr;
															}
														}
													}
											}
										}
									}
								}
							}

						} //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
					}

					setPowerLimitFlag = 1; // 进入限功率模块限流设置
				}
			}
			////////////////////////////////////设置光伏限流（注光伏不参与限功率）/////////////////////////
			((CanRuleLn *)prule)->m_OCIlimit = m_OlmitI; // 设置整光伏模块限流值
		}
		else if (gchargeStatus == 2) // 光伏模块此时的输出足以支持系统的所有输出，但单个整流模块最小还能输出2A
		{
			m_lmitI = 2000;																  // 整流模块最小限流为2A
			m_OlmitI = ((gSetLimitI + (*m_ploadI)) * 100 - 2000 * msmrCount) / mscrCount; // 扣除整流模块最小限流值

			((CanRuleLn *)prule)->m_OCIlimit = m_OlmitI; // 设置整光伏模块限流值

			if (((*((s16 *)&gpSysData[DCVOLTAGE])) < 4500)) //||(( * m_pbattI)<=0))//当输出少于45V，恢复模块最大限流值,电池放电或无电池电池时，不限流
			{
				// m_lmitI=4*m_lmitI;
				m_lmitI = gMaxModuleCurr * 100;
			}
			((CanRuleLn *)prule)->m_Ilimit = m_lmitI; // 设置整流模块限流值
		}
	}
*/

}

extern u8 ModuleCap;
void Monitor::Sleep(void *prule)
{
	u8 mdNum = 0;

	static u16 count = 0;
	static u8 sleepStatus = 0;
	static u8 minCount = 0;

	static u8 sleepAddModuleDalay = 0;
	static u8 sleepReduceModuleDalay = 0;
	static u8 sleepdlay;
	static u8 sleepfalse = 0;
	// u16 sleepLoadRate,wakeupLoadRate;
	u16 loadRate;

	u16 loadI = *((u16 *)&gpSysData[LOADCURR]); // 模块总输出电流

	if (ModuleOnlineMessage[2] == 0)
	{

		m_sleepBattTestTimeCount = 0;
		return;
	}
	if (genableTimeFlag == 0)
	{
		m_sleephead = ModuleOnlineMessage[2] - 1;
		return;
	}

	if (((s16)(*m_pbattI)) < 0) // 加上电池放电电流，为系统所需负载电流
		loadI -= (*m_pbattI);

	loadI -= *((s16 *)&gpSysData[SOLAR_CURR]); // 扣除光伏模块电流，只计算整流模块带载率

	// sleepLoadRate=gsleepLoadRate*10;
	// wakeupLoadRate=gwakeupLoadRate*10;

	if ((gSleepOnoff == 1) && (ghadbattflag == 1))
	{
		// if(gsleepstartcount>0) return;//启动延时未到，直接退出

		if (m_sleepPeriodCount == 0)
		{ // 电池检测周期到时，可以进行休眠操作
			u32 oklist = ((CanRuleLn *)prule)->m_ModuleAddrlistOK;
			u8 *pv8dat = (u8 *)pModuledata->GetDataAddr(ONOFF);
			u8 *v8data = (u8 *)pModuledata->GetDataAddr(MODULETYPE);

			/////////////////////////////////////////休眠退出逻辑/////////////////////////////////////////////////////////////

			if ((gWarnbit & 0x200707EE) != 0) // 电池熔丝,缺相,输入输出过欠压
			{
				sleepStatus = 5; // 退出休眠
				pMonitor->m_sleepTurnPeriodCount = gsleepTurnPeriod * TURN_TIME;
				// 休眠轮换赋值,提前进入非轮换状态，以进入sleepStatus5
			}

			if (sleepWait == 1)
			{
				sleepWait = 0;
				sleepStatus = 5; // 退出休眠
				pMonitor->m_sleepTurnPeriodCount = gsleepTurnPeriod * TURN_TIME;
				// 休眠轮换赋值,提前进入非轮换状态，以进入sleepStatus5;//休眠轮换赋值,提前进入非轮换状态，以进入sleepStatus5
			}

			if (
				(((s16)(*m_pbattI) < -50) && (gsleepSucceedFlag == 1)) //||//电池放电
																	   //((moduleBreakFlag&romveModuleMasklist)!=0)||//模块故障
																	   //((moduleCommBreakFlag&romveModuleMasklist)!=0)//模块通信故障
				)													   // 检查休眠期间电池是否为放电
			{
				sleepfalse++; // 在启用休眠时刻，由于拉低电压，电池放电，因此延后退出休眠，等待电压上升恢复，另插放模块时，延时等模块告警清除
				if (sleepfalse > 150)
				{
					sleepfalse = 0;
					sleepStatus = 5; // 退出休眠
					pMonitor->m_sleepTurnPeriodCount = gsleepTurnPeriod * TURN_TIME;
					// 休眠轮换赋值,提前进入非轮换状态，以进入sleepStatus5;//休眠轮换赋值,提前进入非轮换状态，以进入sleepStatus5
				}
			}
			else
			{
				sleepfalse = 0;
			}

			if (m_sleepTurnPeriodCount != 0) // 正在休眠，未轮换
			{

				for (u8 addr = 0; addr < ModuleOnlineMessage[2]; addr++)
				{
					if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
					{
						if (pv8dat[addr] == 0) // 查找开关的模块数
						{

							if (v8data[addr] == ACDC) // 只统计整流模块的数量
								mdNum++;
						}
					}
				}

				///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

				loadRate = loadI * 1000 / (mdNum * ModuleCap * 10); // 计算模块当前带载率
				if (sleepStatus == 0)
				{

					if (loadRate < gsleepLoadRate * 10)
					{
						minCount = mdNum - 1;
					}
					else if (loadRate > gsleepWakeupLoadRate * 10)
					{
						minCount = mdNum + 1;
					}
					else
					{
						minCount = mdNum; // 当前模块数为最优
						if (ModuleOnlineMessage[1] > 1)
							m_sleepLastFlag = 1;
						return;
					}

					if (minCount > mdNum)
					{
						// 增加一个模块

						sleepStatus = 1;
						pMonitor->m_sleepTurnPeriodCount = gsleepTurnPeriod * TURN_TIME;

						m_sleepLastFlag = 0;
						m_sleeponff = 0;
						count = 50;
						sleepAddModuleDalay = 150;
					}
					else if (minCount < mdNum) // 当前模块数为最优)//minCount小于当前模块数
					{

						if (gsleepMinCount <= minCount)
						{ // 关一个模块
							count = 0;
							sleepStatus = 2;
							pMonitor->m_sleepTurnPeriodCount = gsleepTurnPeriod * TURN_TIME;
							m_sleepLastFlag = 0;
							m_sleeponff = 0;
							if (mdNum > 1)
							{
								m_lmitI = ((CanRuleLn *)prule)->m_Ilimit;
								m_lmitI = m_lmitI * mdNum / (mdNum - 1); // 重新调整模块的限流值
								if (m_lmitI < 50000)
									((CanRuleLn *)prule)->m_Ilimit = m_lmitI; // 发送限流值
							}
						}
						else // 少于基数时不作任何操作
						{
							m_sleepLastFlag = 1;
							return;
						}

						// 减小一个模块
					}
				}
				else if (sleepStatus == 1) // 模块增加为最优
				{

					u8 whileCycle = 0;

					s8 addr = m_sleephead;
					while (1)
					{
						addr++;
						if (addr == ModuleOnlineMessage[2])
						{
							addr = 0; // 翻转到队列头部
							whileCycle++;
							if (whileCycle > 1) // 翻译转队列次数不超过两次，超过2次(0,1)结束查找
								break;
						}

						if ((((u32)1 << addr) & oklist) != 0) // 查找有效的模块
						{
							if ((pv8dat[addr] == 1) && (v8data[addr] == ACDC)) // 找到一个已关闭的模块,且该模块为整流模块
							{
								((CanRuleLn *)prule)->m_setAddr = (addr + 1);
								((CanRuleLn *)prule)->m_setCmd = SET_ONOFF;
								((CanRuleLn *)prule)->m_isCmd = 1;
								((CanRuleLn *)prule)->m_setData = 0; // 开机

								gsleepSucceedFlag = 1; // 设置成功进入休眠标志
								sleepStatus = 6;	   // 跳到模检测开机状态
								m_sleephead = addr;

								return;
							}
						}
						else
						{
							if (ModuleOnlineMessage[1] == 0) // 模块在线数目为0
								break;						 // 结束查找
						}
					}

					sleepStatus = 0; // 无合适模块增加休眠失败
					return;
				}
				else if (sleepStatus == 2) // 模块减小为最优,因些查到合适变机的模块
				{

					if (loadRate > gsleepLoadRate * 10) // 进入休眠减模块过程中，出现负载率大于唤醒负载率，
					{
						sleepStatus = 0;  // 中止模块减小过程
						minCount = mdNum; // 修正当前模块数
					}

					count++;
					if (count < 50)
						return; // 延迟一段时间，

					u8 whileCycle = 0;
					m_addr_down = m_sleephead;

					while (1)
					{

						if ((((u32)1 << m_addr_down) & oklist) != 0) // 查找有效的模块
						{
							if ((pv8dat[m_addr_down] == 0) && (v8data[m_addr_down] == ACDC)) // 找到一个正在开机的模块 ,且该模块为整流模块
							{

								if (gsleepSucceedFlag == 0) // 第一次启动进入休眠时，进行电池存在测试
								{

									if (((s16)(*m_pbattI) < -10)) // 电池放电大于1A时，不执行休眠操作
									{
										sleepStatus = 5; // 退出休眠
										return;
									}
									else if (((s16)(*m_pbattI) > 10)) // 有电池充电电流，充电电流大于1A时直接接执行休眠操作
									{
										gsleepSucceedFlag = 1;
									}
									else // 充放电在1A以内时，进行一次电池测试
									{
										if ((ACRunMode == PeakMode) || (ACRunMode == SpikeMode)) // 若处于尖峰或高峰，追综电池电压状态，直接进入休眠
										{
											gsleepSucceedFlag = 1;
										}
										else
										{
											m_sleepBattTest = 1; // 设置休眠电流测试
											m_sleepBattTestTimeCount = 30;
										}
									}
								}

								sleepReduceModuleDalay = 200;
								sleepStatus = 3; // 进入休眠预备状态
								count = 0;
								return;
							}
						}
						else
						{
							if (ModuleOnlineMessage[1] == 0)
								break;
						}
						m_addr_down--;

						if (m_addr_down < 0)
						{
							m_addr_down = ModuleOnlineMessage[2] - 1; // 转到队尾
							whileCycle++;
							if (whileCycle > 1) // 翻译转队列次数不超过两次，超过2次(0,1)结束查找
								break;
						}
					}

					sleepStatus = 5; // 无合适模块减少休眠失败,而
					return;
				}
				else if (sleepStatus == 3)
				{
					if (mdNum > 1)
					{
						m_lmitI = ((CanRuleLn *)prule)->m_Ilimit;
						m_lmitI = m_lmitI * mdNum / (mdNum - 1);  // 重新调整模块的限流值
						((CanRuleLn *)prule)->m_Ilimit = m_lmitI; // 发送限流值
					}
					count++;

					if (((m_sleepBattTestTimeCount == 0) && (gsleepSucceedFlag == 0)) || ((count == 50) && (gsleepSucceedFlag == 1)))
					{

						if ((*m_psysV) >= 4850) // >4850     系统电压大于48.5V可以关机
						{
							m_sleepBattTest = 0;
							gsleepSucceedFlag = 1;

							((CanRuleLn *)prule)->m_setAddr = m_addr_down + 1;
							((CanRuleLn *)prule)->m_setCmd = SET_ONOFF;
							((CanRuleLn *)prule)->m_isCmd = 1;
							((CanRuleLn *)prule)->m_setData = 1; // 关机

							m_sleephead = m_addr_down - 1; // 更新头指针
							if (m_sleephead < 0)
								m_sleephead = ModuleOnlineMessage[2] - 1;

							sleepStatus = 7; // 将当前设为休眠模式
							count = 0;		 // 预备计数清零

							return;
						}
						else
						{
							m_sleepBattTest = 0;
							sleepStatus = 5;
							return;
						}
					}
					else
					{

						if ((*m_psysV) < 4850) // 若发现在延时时间内，低于48.5V恢愎系统电流，结束当前测试
						{
							m_sleepBattTest = 0;
							m_sleepBattTestTimeCount = 0;
							sleepStatus = 5;
						}
						return;
					}
				}
				else if (sleepStatus == 4) // 等待开关机，计算限流稳定模块输出  100*40ms 等待4s
				{
					sleepdlay--;
					if (sleepdlay == 0)
						sleepStatus = 0;
					return;
				}
				else if (sleepStatus == 5) // 休眠条件不满足，不成功，重置测试周期
				{
					// gSecondSleepTimer=0;
					m_sleepPeriodCount = gsleepBattTestPeriod; // 周期检测电池赋值，以再次进入休成
					pMonitor->m_sleepTurnPeriodCount = gsleepTurnPeriod * TURN_TIME;
					sleepStatus = 0;
					m_sleepLastFlag = 0;
					count = 0;
					minCount = 0;
					m_sleepBattTest = 0; // 取消测试电压
					if (gsleepSucceedFlag == 1)
					{
						((CanRuleLn *)prule)->m_setAddr = BROADCAST; // 将所有模块全部打开
						((CanRuleLn *)prule)->m_setCmd = SET_ONOFF;
						((CanRuleLn *)prule)->m_isCmd = 1;
						((CanRuleLn *)prule)->m_setData = 0; // 开机
						gsleepSucceedFlag = 0;
					}
				}
				else if (sleepStatus == 6) // 检测模块是否成功开启
				{

					if (pv8dat[m_sleephead] == 0) // 找到开启的模块
					{
						sleepdlay = 100;
						sleepStatus = 4; // 跳到模检测开机状态
						return;
					}
					else
					{
						// gSecondSleepTimer=0;
						sleepAddModuleDalay--;
						if (sleepAddModuleDalay == 0)
						{
							sleepStatus = 0;
						}
						return;
					}
				}
				else if (sleepStatus == 7) // 检测模块是否成功关闭
				{

					if (pv8dat[m_sleephead + 1] == 1) // 找到一个已关闭的模块
					{
						sleepdlay = 100;
						sleepStatus = 4; // 将当前设为休眠模式
						return;
					}
					else
					{
						// gSecondSleepTimer=0;
						sleepReduceModuleDalay--;
						if (sleepReduceModuleDalay == 0)
						{
							sleepStatus = 0;
						}
						return;
					}
				}
			}
			else if (m_sleepTurnPeriodCount == 0) // 轮换
			{

				if (m_sleeponff == 0)
				{

					m_sleeponff = 1;
					return;
				}
				else if (m_sleeponff == 1)
				{

					m_sleephead++; // 开它的下一个
					if (m_sleephead == ModuleOnlineMessage[2])
						m_sleephead = 0;

					if (v8data[m_sleephead] == ACDC)
					{
						((CanRuleLn *)prule)->m_setAddr = m_sleephead + 1;
						((CanRuleLn *)prule)->m_setCmd = SET_ONOFF;
						((CanRuleLn *)prule)->m_isCmd = 1;
						((CanRuleLn *)prule)->m_setData = 0; // 开机
						m_sleeponff = 3;					 // 进入延迟，等待模块开机稳定输出
						m_onoffcount = 600;					 // 等待周期
					}
					else
					{
						m_sleeponff = 3;  // 进入延迟，等待模块开机稳定输出
						m_onoffcount = 1; // 等待周期
					}

					return;
				}
				else if (m_sleeponff == 2)
				{
					if (m_sleeptail == m_sleephead) // 关机时头不能等于尾,结束本次休眠
					{
						m_sleepBattTest = 0;
						m_sleepBattTestTimeCount = 0;
						sleepStatus = 5;
						pMonitor->m_sleepTurnPeriodCount = gsleepTurnPeriod * TURN_TIME;
						// 休眠轮换赋值,提前进入非轮换状态，以进入sleepStatus5
						return;
					}
					if (v8data[m_sleeptail] == ACDC) // 整流模块才执行操作,否则查找下一个
					{
						((CanRuleLn *)prule)->m_setAddr = m_sleeptail + 1;
						((CanRuleLn *)prule)->m_setCmd = SET_ONOFF;
						((CanRuleLn *)prule)->m_isCmd = 1;
						((CanRuleLn *)prule)->m_setData = 1; // 关机

						m_sleeponff = 4;
						m_onoffcount = 600;
					}
					else
					{
						m_sleeponff = 4;
						m_onoffcount = 1;
					}

					return;
				}
				else if (m_sleeponff == 3)
				{

					if (pv8dat[m_sleephead] == 0) //
					{

//						m_onoffcount--;
//						if (m_onoffcount == 0)
//						{
//							m_sleeponff = 2; // 等待开启成功后，将要进入的状态
//						}
						m_sleeponff = 2; // 等待开启成功后，将要进入的状态
						
					}
					else // 开启失败，返回1继续开下一下
					{
						m_onoffcount--;
						if (m_onoffcount == 0)
						{
							m_sleeponff = 1;
						}
					}

					return;
				}
				else if (m_sleeponff == 4)
				{
					if (pv8dat[m_sleeptail] == 1) //
					{
						m_sleeponff = 5; // 等待结束后，将要进入的状态
						sleepdlay = 150;

						if (m_sleeptail == ModuleOnlineMessage[2] - 1)
							m_sleeptail = -1;
						u8 i;

						for (i = m_sleeptail + 1; i < ModuleOnlineMessage[2]; i++) // 查找有效的模块
						{

							if ((((u32)1 << i) & oklist) != 0)
							{
								if (pv8dat[i] == 0) // 找到下一个正在关机的模块
								{
									m_sleeptail = i;
									break;
								}
							}
						}
						if (i == ModuleOnlineMessage[2])
						{
							for (i = 0; i < ModuleOnlineMessage[2]; i++) // 从队列头开始查找
							{

								if ((((u32)1 << i) & oklist) != 0)
								{
									if (pv8dat[i] == 0) // 找到下一个正在关机的模块
									{
										m_sleeptail = i;
										break;
									}
								}
							}
						}
					}
					else
					{
						m_onoffcount--;
						if (m_onoffcount == 0) // 关闭失败，超时，返开2继续关下一个
						{
							m_sleeponff = 2;
							if (m_sleeptail == ModuleOnlineMessage[2] - 1)
								m_sleeptail = -1;
							u8 i;
							for (i = m_sleeptail + 1; i < ModuleOnlineMessage[2]; i++) // 查找有效的模块
							{
								if ((((u32)1 << i) & oklist) != 0)
								{
									if (pv8dat[i] == 0) // 找到下一个正在关机的模块
									{
										m_sleeptail = i;
										break;
									}
								}
							}
							if (i == ModuleOnlineMessage[2])
							{
								for (i = 0; i < ModuleOnlineMessage[2]; i++) // 从队列头开始查找
								{

									if ((((u32)1 << i) & oklist) != 0)
									{
										if (pv8dat[i] == 0) // 找到下一个正在关机的模块
										{
											m_sleeptail = i;
											break;
										}
									}
								}
							}
						}
					}
					return;
				}
				else if (m_sleeponff == 5) // 关闭模块后，等待计算限流，稳定输出
				{
					sleepdlay--;
					if (sleepdlay == 0)
					{
						m_sleeponff = 1;
						pMonitor->m_sleepTurnPeriodCount = gsleepTurnPeriod * TURN_TIME;

						// 休眠轮换赋值,提前进入非轮换状态，以进入sleepStatus5//更新轮换周期
					}
					return;
				}
			}

		} // m_sleepPeriodCount==0
	}
	else // gSleepOnoff==0//禁止休眠
	{	 // gSecondSleepTimer=0;
		m_sleepPeriodCount = 0;
		m_sleephead = ModuleOnlineMessage[2] - 1;
		m_sleeptail = 0;
		m_sleepBattTest = 0;
		// gsleepstartcount=gsleepStartDelay;
		if (gsleepSucceedFlag == 1) // 休眠成功时
		{
			sleepStatus = 0;
			gsleepSucceedFlag = 0;
			m_sleepLastFlag = 0;
			count = 0;
			minCount = 0;

			((CanRuleLn *)prule)->m_setAddr = BROADCAST; // 将所有模块全部打开
			((CanRuleLn *)prule)->m_setCmd = SET_ONOFF;
			((CanRuleLn *)prule)->m_isCmd = 1;
			((CanRuleLn *)prule)->m_setData = 0; // 开机
		}
	}
}

// 电池放电电量计算
void Monitor::getBattDischageSOC(u32 tick)
{
	static u16 Ams = 0;
	static u32 preTick = 0;
	static u16 Ah = 0;
	static u8 startdischargeflag = 1;

	u32 tickInteral;

	if ((*m_pbattI) > -20) // 不处于放电状态
	{

		Ams = 0;				// 清零统计值
		Ah = 0;					// 清零统计值
		preTick = 0;			// 清零前一Tick计数量
		startdischargeflag = 1; // 重置进入放电标志位
	}
	else // 放电状态
	{

		if (startdischargeflag == 1) // 进入放电时，将累计放电量清零
		{
			m_vailDischarge = 0;
			m_vailDischargeBattTest = 0;
			m_vailDischargebase = 0;
			startdischargeflag = 0;
		}

		tickInteral = tick - preTick;
		if (tick < preTick)
			tickInteral = tickInteral + 0xFFFFFFFFFF + 1;

		Ams += ((*m_pbattI) * -1) / 10 * tickInteral; //(Ams)

		Ah += Ams / 36000; // 0.01AH
		Ams = Ams % 36000;

		m_vailDischarge = Ah / 10;								 // m_vailDischarge单位取0.1AH
		m_vailDischargeBattTest = Ah / 10 - m_vailDischargebase; // m_vailDischarge单位取0.1AH

		preTick = tick;
	}
}
