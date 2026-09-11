#ifndef GLOBAL_VAL_H
#define GLOBAL_VAL_H


#include "Tqueue.h"
#include <stdio.h>

//系统头文件

#include "task.h"
#include "queue.h"
#include "timers.h"
#include "rtc.h"
#include "screen.h"
#include "battery.h"

//外设并头文件
#include "CAN.h" 
#include "USART.h"
#include "oled_display.h"
#include "E2PROM.h"
#include "adc.h"
#include "network.h"
#include "gpio.h"
#include "h52c0.h"
#include "tcp.h"


#include "database.h"
//协议头文件
#include "canruleln.h"
#include "module.h"
#include "monitor.h"


#include "FreeRTOS.h"
#include "semphr.h"

#define AD_PARA0 0x80 
#define AD_PARA  0x0100
#define SYS_PARA_FLAG  0x014A //参数已写入标志
#define SYS_PARA_LEN8  0x014C //单字节数据长
#define SYS_PARA_LEN16 0x014E //双字节数据长
#define SYS_PARA       0x0150 //参数首地址
#define USER_DOWN_PARA 0x0600
#define USER_DOWN_STAMP USER_DOWN_PARA+280  //单用户为 8+8+6+6=28 总共10个 280/512

#define ALARM_DATA_FlAG  0x0800//告警标志    单个告警 6字节时间+2字节信息 8字 
#define ALARM_DATA_LEN   ALARM_DATA_FlAG+2 //0x0802//告警长度
#define ALARM_DATA_STAR  ALARM_DATA_LEN+2  //0x0804//第一条告警
#define ALARM_DATA_HEAD   0x0804+12*2000        //各告警的实指针
#define ALARM_DATA_TAIL   ALARM_DATA_HEAD+12    //各告警的尾指针
#define ENERGY_DATA_FLAG  ALARM_DATA_TAIL+12    //电量存取标志
#define ENERGY_DATA_LEN   ENERGY_DATA_FLAG+2
#define ENERGY_DATA_STAR  ENERGY_DATA_LEN+2    //电量存放起始位置 //48条电量抄表记录
#define BATT_TEST_DATA_FLAG  ENERGY_DATA_STAR+50*48
#define BATT_TEST_DATA_LEN   BATT_TEST_DATA_FLAG+2
#define BATT_TEST_DATA_STAR  BATT_TEST_DATA_LEN+2

#define SYS_INFO_FLAG 63*1024   //监控序列号，系统序列号，MAC,
#define SYS_INFO_START SYS_INFO_FLAG+2

#define USE_ENERGY_CRC  63*1024 + 0x200   //63K+512
#define USE_ENERGY_DATA USE_ENERGY_CRC +2


//光伏电能
#define OCR_ENERGY 10240 //在10K位置



//modbus addr = 0x0000 24个寄存器
#define DCVOLTAGE    0      //系统电压          2字节   
#define LOADCURR     2      //总模块电流        2字节   
#define BATT_CURR1   4      //电池电流1         2字节   
#define BATT_CURR2   6      //电池电流2         2字节   
#define TOTAL_BATTI  8      //总电池电流        2字节
#define USER_CURR    10     //负载电流          2字节 
#define ENV_TEMP     12     //环境温度          2字节 
#define HUMIDITY     14     //湿度              2字节 
#define BATT_SOC     16     //电池容量           2字节   
#define RECT_CURR    18     //整流模块总电流     2字节 
#define SOLAR_CURR   20     //光伏模块总电流     2字节 
#define INC_CURR        22     //C相电流        2字节 
#define INA_CURR        24     //A相电流        2字节 
#define INB_CURR        26     //B相电流        2字节 
#define PHA_VOLTAGE     28     //A相电压
#define PHB_VOLTAGE     30     //B相电压
#define PHC_VOLTAGE     32     //C相电压
#define FREQ            34     //频率
#define WIND_CURR       36     //风机电流       2字节 
#define USER_CURR1      38     //用户电流1      2字节   
#define USER_CURR2      40     //用户电流2      2字节   
#define USER_VOLTAGE    42     //用户电压       2字节 
#define WORK_STATUS     44     //工作状态       1字节
#define BATT_FUSE       45     //电池熔丝       1字节
#define LOAD_FUSE       46     //负载熔丝       1字节
#define NC_1            47     //保留           1字节

#define LD_NONE 0
#define LD_VOL  1
#define LD_STOP_V_TIM  2
//#define LD_ENR  3
#define LD_OVER_V  4
//#define LD_EXEMPTION 5
#define LD_STOP_POWER 3
#define ALARM_RECORD_LEN 2000
#define ENERGY_DATE_RECORD_LEN 48
#define DIS_BATT_RECORD_LEN 10
#define PARA_FLAG 0x4848	
#define TURN_TIME 3600

#define SOI        0x7E
#define EOI        0x0D 

#define ENVTEMP_TEMP_HIGH   0x0100 //环境温度高
#define ENVTEMP_TEMP_LOW    0x0200 //环境温度低
#define BATT_SOC_LOW        0x0800 //电池SOC低

#define BATT_VOLT_DIFF_OVER 0x1000 //单体压差大

#define BATT_TEMP_HIGH      0x2000 //电池温度高
#define BATT_TEMP_LOW       0x4000 //电池温度低

#define BATT_DHG_TEMP_HIGH  0x2000 //电池放电温度高
#define BATT_DHG_TEMP_LOW   0x4000 //电池放电温度低
#define BATT_CHG_TEMP_HIGH  0x0040 //电池充电温度高
#define BATT_CHG_TEMP_LOW   0x0080 //电池放电温度低

#define BATT_CELL_VOLT_HIGH 0x0001  //电池单体过压
#define BATT_CELL_VOLT_LOW  0x0002  //电池单体欠压

#define BATT_OVER_CHG       0x0010 //电池过充
#define BATT_OVER_DHG       0x0020 //电池过放

#define BATT_MOS_TEMP_HIGH       0x0400 //MOS温度高
//、


#define BATT_VOLT_HIGH      0x0004  //电池总体过压
#define BATT_VOLT_LOW       0x0008  //电池总体欠压


# define BATT_SHORT         0x8000 //电池短路
#define BATT_CHG_MOS_BROKEN 0x00010000UL //电池充电MOS故障
#define BATT_DHG_MOS_BROKEN 0x00020000UL //电池放电MOS故障

#define BATT_COM_BROKEN   0x00040000UL //电池通信断开
                      

#define cNew(p,t) p=(t *)pvPortMalloc(sizeof(t));\
                   p->Init();


#define vNew(p,t,x) p=(t *)pvPortMalloc(sizeof(t));\
                   p->Init(x);
									 
#define dNew(p,t,x,y) p=(t *)pvPortMalloc(sizeof(t));\
                  p->Init(x,y);
									
#define LI_BATTERY_NUM 3

// ===================== Modbus RTU 独立寄存器缓存 =====================

#define MB_BATT_BASE    0x00C8   // 电池寄存器数

//逆变器
#define MB_INV_AI_START      0x0294
#define MB_INV_AI_END      	 0x029B

#define MB_INV_WAR 0x0046


typedef struct
{
	u16* _pReTotal;
	u16* _pReMax;
	u16*_pOrder;
}RecordInfo;



typedef struct{
	u8 use1:1;
	u8 use2:1;
	u8 battI:1;
	u8 voltage:1;
	u8 battI2:1;
	u8 battI3:1;
	u8 battI4:1;
	u8 battI5:1;
	
} ChEnable;

typedef enum
{
	 RUNNULL=0 ,     //未定义
	 SpikeMode,     //尖峰模式
	 PeakMode,        //高峰模式
	 NormalMode,      //正常模式  
   TroughMode      //低谷模式
	    
	        
}SpeakFlag;

typedef struct
{
	s16 st_yday;// 1~366 一年中的第几天,从1月1日开始，1月1日为第1日 
	s16 st_time[12];//0~1439 一天内的所有分钟数
}SPeakTimeInteval;	


typedef struct 
{
	u16 st_Ua;  //0
	u16 st_Ub;  //1
	u16 st_Uc;  //2
	u16 st_Frq; //3
	u32 st_energy1; //4,5
	u32 st_energy2; //6,7
	u32 st_energy3;  //8,9
	u16 st_Ia;//10//A电流
	u16 st_Ib;//11//B电流
	u16 st_Ic;//12//C电流
	u16 st_Pa;//13
	u16 st_Pb;//14
	u16 st_Pc;//15
	u32 st_totalenergy;//16,17
}ACdistribution;


typedef struct 
{
	u16 *pst_I;
	u8 *pst_status;
	u32 *pst_enerqy;
	
}DCdistribution;


enum AlarmType
{
   ON_ARARM=0, 
  
   OUT_V, //输出电压 1
	 BATTSOC,//电池SOC
	 IN_VA,  //A相电压 3
	 IN_VB,  //B相电压 4
	 IN_VC,  //C相电压 5
	

	 IN_IA,//  输入电流   6
	 BATT_COM,//电池通信   7
	 BATT_CELL_VOLT,//电池单体电压   8
	
	 FRQ,//交流频率    9
	
	
	 OWR_PHA,//A相缺相 10
	 OWR_PHB,//B相缺相 11
	 OWR_PHC,//C相缺相 12
	 
	
	 USER_BREAK,//分路熔丝  13	
	 USER_DOWN, //分路下电  14
	 MODULE,   //模块       15
	 

   BATT_TEMP,//电池温度   16
   MONITOR_BRANCH,  //本地分路  17
	 
	 BATTDOWN_ALARM,//电池下电   18
	 BATTSUPPLY_ALARM,//电池供电 19
	 
	 
	 
	 DOOR_OPEN,//门禁           20  //28
	 WATER_INVASION,//水侵      21  //26
	 SMOKE,//烟雾               22  //27
	 SPD,//防雷                 23  //20
	 INV,//逆变器 //风机                 24
	 ENVTEMP,//环境温度                  25  //23
	 ACINPUT,//市电输入         26  //21
	 OILINPUT,//消防  //油机输入        27  //22
	 SPDSW,   //防雷开关        28  //19
	 BATTFUSR_BREAK,//电池熔丝  29  //29
	 LOAD_FUSE1,//负载熔丝1     30  //30
	 LOAD_FUSE2,//负载熔丝1     31  //31
	 
	 
	 MAX_TYPE

} ;	

typedef struct
{
	u8     NC;
	u8     upcmd;
	u16     tLen;
	u16  tpcount;
	u16 _tpcount;
	u16  cpcount;
	u16 _cpcount;
} UpDateInfo;

enum{
	UPDATE_NON=0,
	UPDATE_INIT,
	UPDATE_START,
	UPDATE_DOING,
	UPDATE_STOP,
	UPDATE_ERR
};

// 逆变器数据结构体
typedef struct {
    // 模拟量 (AI) - 只读
    u16 Vdc_in;         // 直流输入电压 (单位: 0.1V)
    u16 Vac_in;         // 交流输入电压 (单位: 0.1V)
    u16 Freq_in;        // 交流输入频率 (单位: 0.1Hz)
    u16 Vac_out;        // 交流输出电压 (单位: 0.1V)
    u16 Iac_out;        // 交流输出电流 (单位: 0.1A)
    u16 P_out;          // 输出功率 (单位: 0.1KW)
    u16 Load_rate;      // 输出负载率 (单位: 0.1%)
    u16 Temp;           // 内部散热器温度 (单位: 0.1℃)

    // 开关量 (DI) - 只读，从寄存器地址8读取
    u16 DI_status;      // 16位开关量状态寄存器

    // 从DI_status中解析出的状态位
    u8 PowerSupplyMode;  // 主供方式: 1=AC主供, 0=DC主供
    u8 WorkState;        // 工作状态: 1=旁路输出, 0=逆变输出
    u8 LoadState;        // 负载状态: 1=告警, 0=正常
    u8 Alarm_AC_Over;    // 交流输入过高告警: 1=告警
    u8 Alarm_AC_Low;     // 交流输入过低告警: 1=告警
    u8 Alarm_DC_Over;    // 直流输入过高告警: 1=告警
    u8 Alarm_DC_Low;     // 直流输入过低告警: 1=告警
    u8 Inv_State;        // 逆变器状态: 1=告警
    u8 Inv_RunState;     // 逆变运行状态: 1=关闭, 0=开启
    u8 Alarm_Temp;       // 内部散热器温度告警: 1=告警
		
    // 版本号
    u16 VersionHigh;     // 版本号高位 (寄存器5000)
    u16 VersionLow;      // 版本号低位 (寄存器5001)
		
} Inverter_t;

// 定义读取逆变器时使用的Next_flag枚举
typedef enum {
    GET_INV_AI_DATA    = 0,  // 读取模拟量 (寄存器0~7)
    GET_INV_DI_DATA    = 1,  // 读取开关量 (寄存器8)
    GET_INV_VERSION    = 2,  // 读取版本号 (寄存器5000~5001)
} Inverter_NextFlag_t;

#pragma pack(1)  // 声明结构体不进行内存对齐
typedef struct {
    // 第一部分遥测量
    u8 dataFlag;                      // DATA_FLAG，1字节
    u8 packGroupPosition;             // 上位机需要获取的PACK组位置，1字节
    u8 cellCount;                     // M（单体电池数量，固定为16），1字节
    u16 cellVoltage[16];              // 单体电池1~16电压，每个2字节
    u8 coreTempCount;                 // N（电芯温度数量，固定为4），1字节
    
    // 第二部分遥测量
    u16 coreTemp[4];                  // 电芯温度1~4数据，每个2字节
    u16 ambientTemp;                  // 环境温度数据，2字节
    u16 mosTemp;                      // MOS温度数据，2字节
    u16 batteryCurrent;               // 电池电流数据，2字节
    u16 batteryTotalVoltage;          // 电池总压数据，2字节
    u16 batteryRemainingCapacity;     // 电池剩余容量，2字节
    u16 batteryTotalCapacity;         // 电池总容量，2字节
    u16 batteryCycleCount;            // 电池循环次数，2字节
    u8 customTelemetryCount;          // 自定义遥测量数量P，1字节
    u16 soc;                          // 电池组荷电状态（SOC），2字节
    u16 soh;                          // 电池组健康状态（SOH），2字节
    u16 reserved;                     // 预留今后扩展，2字节
} TelemetryDataStruct;
#pragma pack()

#pragma pack(1)
typedef struct {
    // 第一部分：遥信量基础信息
    u8 dataFlag;                      // 序号1: DATA_FLAG，1字节
    u8 packGroupPosition;             // 序号2: 上位机需要获取的PACK组位置，1字节
    u8 cellCount;                     // 序号3: M（单体电池数量，固定为16），1字节
    u8 cellVoltageAlarm[16];          // 序号4~19: 单体电池1~16电压告警状态，每个1字节
    u8 coreTempCount;                 // 序号20: N（温度数量，固定为4），1字节

    // 第二部分：遥信量告警状态
    u8 coreTempAlarm[4];              // 序号21~24: 电芯温度1~4告警状态，每个1字节
    u8 ambientTempAlarm;              // 序号25: 环境温度告警状态，1字节
    u8 mosTempAlarm;                  // 序号26: MOS温度告警状态，1字节
    u8 chargeDischargeCurrentAlarm;   // 序号27: 充放电流告警状态，1字节
    u8 totalVoltageAlarm;             // 序号28: 电池总压告警状态，1字节
    u8 customAlarmCount;              // 序号29: 自定义告警量数量，1字节

    // 第三部分：事件代码
    u8 balanceEventCode;              // 序号30: 均衡事件代码，1字节
    u8 voltageEventCode;              // 序号31: 电压事件代码，1字节
    u16 temperatureEventCode;         // 序号32~33: 温度事件代码，2字节
    u8 currentEventCode;              // 序号34: 电流事件代码，1字节

    // 第四部分：状态代码
    u8 socAlarm;                      // 序号35: 荷电状态(SOC)告警，1字节
    u8 fetStatusCode;                 // 序号36: FET状态代码，1字节
    u8 systemStatusCode;              // 序号37: 系统状态代码，1字节
    u32 balanceStatusCode;            // 序号38~41: 均衡状态代码，4字节
    u8 reserved;                      // 序号42: 预留今后扩展，1字节（假设仅1字节）

} TelemetrySignalStruct;
#pragma pack()

#pragma pack(1)
typedef struct {
    // ==================== 1. 基础信息 ====================
    u8  packGroupPosition;              // 序号1: 上位机需要获取的PACK组位置，1字节

    // ==================== 2. 单体电压参数（序号2~9、10）====================
    // 注意：序号2~8为7个u16，序号9为u8，序号10为u16
    // 当前偏移：packGroupPosition占1字节 → 下一个字段cellHighVoltageAlarm起始于偏移1（奇数）
    // 无填充，直接排
    u16 cellHighVoltageAlarm;           // 序号2: 单体高压告警参数，2字节，起始偏移1（奇数）
    u16 cellHighVoltageRecover;         // 序号3: 单体高压恢复参数，2字节，起始偏移3（奇数）
    u16 cellLowVoltageRecover;          // 序号4: 单体低压恢复参数，2字节，起始偏移5（奇数）
    u16 cellLowVoltageAlarm;            // 序号5: 单体低压告警参数，2字节，起始偏移7（奇数）
    u16 cellOverVoltageProtect;         // 序号6: 单体过压保护参数，2字节，起始偏移9（奇数）
    u16 cellOverVoltageRecover;         // 序号7: 单体过压恢复参数，2字节，起始偏移11（奇数）
    u16 cellUnderVoltageRecover;        // 序号8: 单体欠压恢复参数，2字节，起始偏移13（奇数）
    u8  customParamCount;               // 序号9: 自定义参数数量(M=64)，1字节，起始偏移15（奇数）
    u16 cellUnderVoltageProtect;        // 序号10: 单体欠压保护参数，2字节，起始偏移16（偶数）← 自动对齐？不，packed模式下为16，实际是奇数15后直接跟16，所以u16起始于16（偶数），没问题

    // ==================== 3. 压差参数（序号11~12）====================
    u16 cellFailVoltageDiff;            // 序号11: 单体失效压差参数，2字节，起始偏移18（偶数）
    u16 failRecoverVoltageDiff;         // 序号12: 失效恢复压差参数，2字节，起始偏移20（偶数）

    // ==================== 4. 总压参数（序号13~21）====================
    u16 totalHighVoltageAlarm;          // 序号13: 总压高压告警参数，2字节，起始偏移22（偶数）
    u16 totalHighVoltageRecover;        // 序号14: 总压高压恢复参数，2字节，起始偏移24（偶数）
    u16 totalLowVoltageRecover;         // 序号15: 总压低压恢复参数，2字节，起始偏移26（偶数）
    u16 totalLowVoltageAlarm;           // 序号16: 总压低压告警参数，2字节，起始偏移28（偶数）
    u16 totalOverVoltageProtect;        // 序号17: 总压过压保护参数，2字节，起始偏移30（偶数）
    u16 totalOverVoltageRecover;        // 序号18: 总压过压恢复参数，2字节，起始偏移32（偶数）
    u16 totalUnderVoltageRecover;       // 序号19: 总压欠压恢复参数，2字节，起始偏移34（偶数）
    u16 totalUnderVoltageProtect;       // 序号20: 总压欠压保护参数，2字节，起始偏移36（偶数）
    u16 seriesCellCount;                // 序号21: 串联电池节数参数，2字节，起始偏移38（偶数）

    // ==================== 5. 充电温度参数（序号22~29）====================
    u16 chargeHighTempAlarm;            // 序号22: 充电高温告警参数，2字节，起始偏移40（偶数）
    u16 chargeHighTempRecover;          // 序号23: 充电高温恢复参数，2字节，起始偏移42（偶数）
    u16 chargeLowTempRecover;           // 序号24: 充电低温恢复参数，2字节，起始偏移44（偶数）
    u16 chargeLowTempAlarm;             // 序号25: 充电低温告警参数，2字节，起始偏移46（偶数）
    u16 chargeOverTempProtect;          // 序号26: 充电过温保护参数，2字节，起始偏移48（偶数）
    u16 chargeOverTempRecover;          // 序号27: 充电过温恢复参数，2字节，起始偏移50（偶数）
    u16 chargeUnderTempRecover;         // 序号28: 充电欠温恢复参数，2字节，起始偏移52（偶数）
    u16 chargeUnderTempProtect;         // 序号29: 充电欠温保护参数，2字节，起始偏移54（偶数）

    // ==================== 6. 放电温度参数（序号30~37）====================
    u16 dischargeHighTempAlarm;         // 序号30: 放电高温告警参数，2字节，起始偏移56（偶数）
    u16 dischargeHighTempRecover;       // 序号31: 放电高温恢复参数，2字节，起始偏移58（偶数）
    u16 dischargeLowTempRecover;        // 序号32: 放电低温恢复参数，2字节，起始偏移60（偶数）
    u16 dischargeLowTempAlarm;          // 序号33: 放电低温告警参数，2字节，起始偏移62（偶数）
    u16 dischargeOverTempProtect;       // 序号34: 放电过温保护参数，2字节，起始偏移64（偶数）
    u16 dischargeOverTempRecover;       // 序号35: 放电过温恢复参数，2字节，起始偏移66（偶数）
    u16 dischargeUnderTempRecover;      // 序号36: 放电欠温恢复参数，2字节，起始偏移68（偶数）
    u16 dischargeUnderTempProtect;      // 序号37: 放电欠温保护参数，2字节，起始偏移70（偶数）

    // ==================== 7. 电芯加热参数（序号38~39）====================
    u16 cellHeatStart;                  // 序号38: 电芯加热开启参数，2字节，起始偏移72（偶数）
    u16 cellHeatStop;                   // 序号39: 电芯加热停止参数，2字节，起始偏移74（偶数）

    // ==================== 8. 环境温度参数（序号40~46）====================
    u16 ambientHighTempAlarm;           // 序号40: 环境高温告警参数，2字节，起始偏移76（偶数）
    u16 ambientLowTempAlarm;            // 序号41: 环境低温告警参数，2字节，起始偏移78（偶数）
    u16 ambientOverTempProtect;         // 序号42: 环境过温保护参数，2字节，起始偏移80（偶数）
    u16 ambientOverTempRecover;         // 序号43: 环境过温恢复参数，2字节，起始偏移82（偶数）
    u16 ambientUnderTempRecover;        // 序号44: 环境欠温恢复参数，2字节，起始偏移84（偶数）
    u16 ambientUnderTempProtect;        // 序号45: 环境欠温保护参数，2字节，起始偏移86（偶数）
    u16 powerOverTempProtect;           // 序号46: 功率过温保护参数，2字节，起始偏移88（偶数）

    // ==================== 9. 功率温度参数（序号47）====================
    u16 powerOverTempRecover;           // 序号47: 功率过温恢复参数，2字节，起始偏移90（偶数）

    // ==================== 10. 充电电流参数（序号48~55）====================
    u16 chargeOverCurrentAlarm;         // 序号48: 充电过流告警参数，2字节，起始偏移92（偶数）
    u16 chargeOverCurrentRecover;       // 序号49: 充电过流恢复参数，2字节，起始偏移94（偶数）
    u16 dischargeOverCurrentRecover;    // 序号50: 放电过流恢复参数，2字节，起始偏移96（偶数）
    u16 dischargeOverCurrentAlarm;      // 序号51: 放电过流告警参数，2字节，起始偏移98（偶数）
    u16 chargeOverCurrentProtect;       // 序号52: 充电过流保护参数，2字节，起始偏移100（偶数）
    u16 chargeOverCurrentDelay;         // 序号53: 充电过流延时参数，2字节，起始偏移102（偶数）
    u16 dischargeOverCurrentProtect;    // 序号54: 放电过流保护参数，2字节，起始偏移104（偶数）
    u16 dischargeOverCurrentDelay;      // 序号55: 放电过流延时参数，2字节，起始偏移106（偶数）

    // ==================== 11. 二级过流与短路参数（序号56~62）====================
    u16 secondLevelOverCurrentProtect;  // 序号56: 二级过流保护参数，2字节，起始偏移108（偶数）
    u16 secondLevelOverCurrentDelay;    // 序号57: 二级过流延时参数，2字节，起始偏移110（偶数）
    u16 outputShortProtect;             // 序号58: 输出短路保护参数，2字节，起始偏移112（偶数）
    u16 outputShortDelay;               // 序号59: 输出短路延时参数，2字节，起始偏移114（偶数）
    u16 overCurrentRecoverDelay;        // 序号60: 过流恢复延时参数，2字节，起始偏移116（偶数）
    u16 overCurrentLockCount;           // 序号61: 过流锁定次数参数，2字节，起始偏移118（偶数）
    u16 chargeCurrentLimit;             // 序号62: 充电限流设置参数，2字节，起始偏移120（偶数）

    // ==================== 12. 容量与SOC参数（序号63~67）====================
    u16 batteryRatedCapacity;           // 序号63: 电池额定容量参数，2字节，起始偏移122（偶数）
    u16 batteryRemainingCapacityAh;     // 序号64: 电池剩余容量(Ah)参数，2字节，起始偏移124（偶数）
    u16 socAlarmParam;                  // 序号65: 荷电状态(SOC)告警参数，2字节，起始偏移126（偶数）
    u16 chargeRecoverCapacity;          // 序号66: 充电恢复容量参数，2字节，起始偏移128（偶数）
    u16 standbySleepTimer;              // 序号67: 待机休眠定时参数，2字节，起始偏移130（偶数）

    // ==================== 13. 均衡参数（序号68~73）====================
    u16 balanceHighTempForbid;          // 序号68: 均衡高温禁止参数，2字节，起始偏移132（偶数）
    u16 balanceLowTempForbid;           // 序号69: 均衡低温禁止参数，2字节，起始偏移134（偶数）
    u16 staticBalanceTimer;             // 序号70: 静态均衡定时参数，2字节，起始偏移136（偶数）
    u16 balanceStartVoltage;            // 序号71: 均衡开启电压参数，2字节，起始偏移138（偶数）
    u16 balanceStartVoltageDiff;        // 序号72: 均衡开启压差参数，2字节，起始偏移140（偶数）
    u16 balanceEndVoltageDiff;          // 序号73: 均衡结束压差参数，2字节，起始偏移142（偶数）

    // ==================== 14. 功能开关参数（序号74~81）====================
    u8  voltageFunctionSwitch;          // 序号74: 电压功能开关参数，1字节，起始偏移144（偶数）
    u8  _reserved1;                     // 填充1字节，使temperatureFunctionSwitch起始于偶数偏移146
    u16 temperatureFunctionSwitch;      // 序号75: 温度功能开关参数，2字节，起始偏移146（偶数）
    u8  currentFunctionSwitch;          // 序号76: 电流功能开关参数，1字节，起始偏移148（偶数）
    u8  _reserved2;                     // 填充1字节，使后续字段偏移对齐
    u8  capacityFunctionSwitch;         // 序号77: 容量及其它功能开关参数，1字节，起始偏移150（偶数）
    u8  _reserved3;                     // 填充1字节
    u8  balanceFunctionSwitch;          // 序号78: 均衡功能开关参数，1字节，起始偏移152（偶数）
    u8  _reserved4;                     // 填充1字节
    u8  indicatorFunctionSwitch;        // 序号79: 指示功能开关参数，1字节，起始偏移154（偶数）
    u8  _reserved5;                     // 填充1字节，使otherParam数组起始于偶数偏移156
    u8  otherParam[10];                 // 序号80: 其它参数(保护板型号)，10字节，起始偏移156（偶数）
    u16 customSwitchCount;              // 序号81: 自定义开关数量参数(N=17)，2字节，起始偏移166（偶数）

} TelemetryAdjustStruct;
#pragma pack()

typedef enum
{
	NO_ALARM = 0,
	LOW_ALARM = 1,
	HIGH_ALARM = 2,
	OTHER_ALARM = 0x0F
} AlarmStatus;

enum AlarmBehavior
{
	   NO=0,//正常
	   LOW_,//低
	   HIGH_,//高
	   UNNOMAL,//异常
	   BREAK,//断开
	   DOWNELE,//下电
	   BROKEN,//故障
	   COMM_BROKEN,//通信故障
	   STOP_SUPPLY,//到期
	   OVER_LOAD,//RECOVER_SUPPLY, //恢复
	   LOW_VOLT,//低压
		 INPUT_HIGH,    //输入过高
	   TEMP_UNNOMAL,//温度异常
	   OVER_DHG, //过放
	   OVER_CHG, //过充
	   VOLT_DIFF_OVER,//电压差大
	   MAX_BEH
};

typedef struct
{
	
  u16 wtype:5;
	u16 wstatus:1;
	u16 nb:6;
	u16 behavior:4; 
	
}WarnStruct;


typedef struct
{
	
  u16 st_AlarmType:7 ;
	u16 st_AlarmTrigger:2;
	u16 st_InputNb:3;
	u16 st_behavior:4;
}InputAlarm;


typedef struct
{
  
	u32 bit_OVER_V:1;       //过压0
	u32 bit_OWR_V: 1;       //电池欠压1
	u32 bit_OWR_V2:1;       //输出欠压2
	u32 bit_BATTDOWN_ALARM:1; //电池下电告警3
	
	u32 bit_BATTSUPPLY_ALARM:1;//电池放电告警4
	u32 bit_IN_OVER_VA:1;  //A输入过压5
	u32 bit_IN_OVER_VB:1;  //B输入过压6
  u32 bit_IN_OVER_VC:1;  //B输入过压7
	
	u32 bit_IN_OWR_VA:1;   //输入欠压8
	u32 bit_IN_OWR_VB:1;   //输入欠压9
	u32 bit_IN_OWR_VC:1;   //输入欠压10
	u32 bit_IN_OVER_IA:1;  //输入过流11
	
	u32 bit_IN_OVER_IB:1;  //输入过流12
	u32 bit_IN_OVER_IC:1;  //输入过流13
	u32 bit_OVER_FRQ:1;   //输入频率过高14
	u32 bit_OWR_FRQ:1;    //输入频率过低15
	
	u32 bit_OWR_PHA:1;     //A缺相16
	u32 bit_OWR_PHB:1;     //B缺相17
	u32 bit_OWR_PHC:1;     //C缺相18
	u32 bit_SPDSW_DOWN:1;//防雷开关19
	
	u32 bit_spd:1;//防雷20
	u32 bit_ACINPUT:1;//交流输入21
	u32 bit_OILINPUT:1;	//油机输入22
	u32 bit_AC:1;//空调23	
	
	
	u32 bit_BATT_LTEMP:1;	  //电池温度低24
	u32 bit_BATT_HTEMP:1;   //电池温度高25
	u32 bit_WATERIN_DOWN:1;//水浸26
	u32 bit_SMOKE_BREAK:1;	//烟雾27
	
	u32 bit_DOOR_BREAK:1;//门禁28
	u32 bit_BATTFUSR_BREAK:1;//电池熔丝29
	u32 bit_USER1_BREAK:1;//用户熔丝1 30
	u32 bit_USER2_BREAK:1;//用户熔丝2 31
	

	
}Alarmbit;	

typedef struct
{
	u16 Vbus;				//总线电压
	u16 Vbat;				//电池电压
	s16 Ibat;				//电池电流
	s16 Ibus;       //总线电流
	u16 B_SOC;
	u16 B_SOH;
	u16 B_capacity;		//电池额定容量
	u16 Cell_Num;			//电池芯数量
	u8 B_Status;			//电池充放电状态
//	u8 short_protect;	//短路保护告警
//	u8 over_Vprotect;	//过压保护告警
//	u8 over_Charge;		//过充告警
//	u8 over_shoot;		//过放告警
//	u8 over_Tcharge;	//电池充电过温告警
	u8 Nexttime;
	u16 WorkMode; //工作模式
	u16 Set_BattV;		//放电电池电压设定值
	u16 Set_BattA;		//放电电池电流百分比
	u16 MOS_Charg;						//充电回路控制
	u16 MOS_DisCharg;						//放电回路控制
	u16 Set_Batt_ChargA;	//充电电流设定值
	u16 Last_Time;	//剩余时间
	
	u16 CellV[16] ;//单体电压
	u16 CellVMax;   //单体电压最大值
	u16 CellVMin;   //单体电压最小值
	u16 CellTemp[16]; //单体温度
	u16 CellTempMax;  //单体温度最大值 
	u16 CellTempMin;  //单体温度最小值 
	u16 SW_version;
	u16 HW_version;
	u32 DisCap;
	u32 BattWarning;
	u32 prBattWarning;
	u16 remainCap;
	
	u16 Batt_UV_protuct;//电池组欠压保护
	u16 Batt_UV_recover;//电池组欠压恢复
	
	u16 B_SOC_Set;//SOC阈值设置
	
}Battery;


#pragma pack(push)
#pragma pack(1) 
typedef struct
{
	u32 st_sec:6;//秒
  u32 st_min:6;//分
	u32 st_hour:5;//时
	u32 st_day: 5;//日
	u32 st_mon:4;//月
	u32 st_year:14;//年
	
	
}DateTimeF33;
#pragma pack(pop)




#pragma pack(push)
#pragma pack(1)
typedef struct
{

	u32 st_day: 6;//日
	u32 st_mon:4;//月
	u32 st_year:14;//年
	
	
}DateTimeF34;//占3个字节空间
#pragma pack(pop) 






//typedef struct
//{
//	u8 st_branchNO :6;
//	u8 st_branchType:2;
//	u8 st_warn :6;
//	u8 st_downfault:2;
//	u16 st_branchI;
//	u16 st_branchP;
//	u8  st_tmp;
//	u8  st_fuse;
//	
//	
//}DcmFram1;


//#pragma pack(push)
//#pragma pack(1)
//typedef struct
//{
//	u16 st_branchNO :6;
//	u16 st_branchType:2;
//	u16 st_warn:8;
//	u16 st_battV;
//	u16 st_PositiveINR;
//	u16  st_NegativeINR;
//	
//	
//}DcmFram2;
//#pragma pack(pop) 

typedef struct
{
	u8 st_branchType;//支路类别
	//u8 st_downModle; //下电模式
	u8  st_UserNb:4;//用户编号
	u8  st_downModle:4;//下电模式
	u16 st_RatedCurrent;      //低字节在前，高字节在后
	u16 st_OverCurrentLimit; //低字节在前，高字节在后
	u16 st_LDVoltage;         //低字节在前，高字节在后
}DCMParam0;//占8个字节空间

typedef struct
{
	u8 st_branchType;//支路类别
	DateTimeF34 st_stopDate;   //低字节在前，中字节在中间，高字节在后
	u16 st_LDDelay;      //低字节在前，高字节在后
	u16 st_LDEnergy;    //低字节在前，高字节在后
}DCMParam1;//占8个字节空间

typedef struct
{
  u8 st_branchType;//支路类别 0
	u8 st_TimingDownElecEnable; //定时下电使能      1
	u8 st_TimingDownElecStarMin;//定时下电开始分钟  2
	u8 st_TimingDownElecStarHour;//定时下电开始小时 3
	u8 st_TimingDownElecStopMin;//定时下电结束分钟  4
	u8 st_TimingDownElecStopHour;//定时下电结束小时 5

}DCMParam2;

typedef struct
{
	u8 st_branchType;//支路类别       0
	u8 st_OilMachineExemption; //油机免责 1
	u8 st_ExemptionStarMin;//免责开始分钟  2
	u8 st_ExemptionStarHour;//免责开始小时 3
	u8 st_ExemptionStopMin;//免责结束分钟  4
	u8 st_ExemptionStopHour;//免责结束小时 5

}DCMParam3;




extern Alarmbit * gpAlarmbit;
extern u16 gyh[6];
extern u16 gyl[6];
extern u32 gxh[6];
extern u32 gxl[6];


extern CanPort * pcan1;//CAN接口对象实例化
extern CanPort * pcan2;//CAN接口对象实例化
extern CanRuleLn* pcanruleln;
//extern UsartPort gcom4;    //COM接口对象实例化
extern UsartPort *pusartBatt;
extern UsartPort *pusart4;
extern UsartPort *pusart3;
extern UsartPort *pusart1;
extern  OLED gOled;        //显示屏对象实例化
extern E2PROM gEprom, gEprom1;//E2PROM对象实例化
//extern adc gadc;   //ADC对象实例化   
extern adc * padc;
extern u32 AD_channel[8];
extern network gnetwork;//网络对象实例化 
extern gpio gIO; //IO对象实例化
extern h52c0 *pgh52c0;
extern Module *pModule;
extern Screen *pScreen;
extern Monitor *pMonitor;
extern BattCapacity *pbattCap;
extern u8  gbattDownDelay;
extern u8 InitSOC;


extern u8 *pwarnRecored;

void InitData();
u8 setMenu(Item **ppItem);
void OnTickSetPara(Screen *pCurrentScreen);
void SpeakOnTick(void);//错峰时间切换
void removeModule(u8 nb);
void addAlarm(AlarmType type,u8 nb,AlarmBehavior behavior);
void minusAlarm(AlarmType type,u8 nb,AlarmBehavior behavior,u8 no_record=0);
void SoftReset(void);
//void SetUserName(u8 user,u8 *pdat,u8 ydt);
void DownElectronicDetectAC(void);
void DownElectronicCtrl(void);
void DownElectronicOnTick(void); //每秒调用1次
void SpeakOnTick(void);
void OnTickAlarm(void);
void ErrEscUpData();
s16 SaveRecordInfo(RecordInfo * pRecord,u16 ReLen);
s16 RecordOrderNumToGetAddr(RecordInfo * pRecord,u16 ReLen);
void ADMonlineDetect(void);
u8 * UpDateFlash(u8 *pdat,u16 * _plen,u8 ch);
void BeeAndLed(void);
u8 * ModbusDulewithData(u8 *pdat,u16 *plen);
void * DuleWithBranch(u8 *pdat,u8 *psend);
void reSetBranch(void);
void GetUseEnergy(void);
void *DuleWithInverter(u8 *pdat, u16 *plen);

void TIM1_Init(void);
//void TIM0_Init(void);


void calculateTotalData(void);
void *DuleWithDataBatteryCommon(u8 *pdat,u16 *plen);
void parseBatteryData(u16 cycleFrameNumber, u8 address,u8* hexFrame,u16 hexDataLength);
void BattCmdPollingCommon(bool flag);
s8 PackBattCmdPolling(u8 addr, u8 cid1, u8 cid2, u16 infoLength, const u8* info);
void Batt_Modbus_RTU(u16 cycleFrameNumber, u8 address, u8* hexFrame, u16 hexDataLength);
void DuleWithBatt(u8 *pdat, u16 *plen);
void BatModbusCmdPolling(void);
void FillGModbusRegTest(void);
u8 ForwardPlatformWriteToBms(u16 platformStart, u16 *vals, u16 count);
void BmsWriteSingleReg(u8 addr, u16 reg, u16 val);
void BmsWriteMultiReg(u8 addr, u16 startReg, u8 count, u16 *vals);
u8 BmsWriteMultiRegAck(u8 addr, u16 startReg, u8 count, u16 *vals);

void Update_BattData(Screen *pCurrentScreen);
void detcetBattData(void);
void detectBatteryOnline(void);
void SetBattWarning(void);
u16 ModbusRTU_HandleFrame(u8* recv, u16 recvLen, u8* send);
u16 count_CRC(u8*addr,int num);
void InvCmdPolling(void);
u16 Inv_ReadReg(u16 regAddr);
void InvData(Screen *pCurrentScreen);
void SetBattData(Screen *pCurrentScreen);
void Inv_SetTestData(void);
void PackInvData(u16 idx, const Inverter_t *pInv);
void PackInvDi(u16 idx, const Inverter_t *pInv);
void SetInvWarning(void);

//任务函数
void CAN_Task(void * pvParameters); 	//CAN接口任务		
void SCREEN_Task(void * pvParameters);	
void PORT_Task(void * pvParameters);  //gpio相关功能任务 
void Swtmr1_Callback(void *parameter);
void Swtmr2_Callback(void *parameter);
void Monitor_Task(void * pvParameters);
void Net_Task(void * pvParameters);

									
//数据对象		
extern const u8 Ver[];
extern u8 ModuleOnlineMessage[6];
extern u8 gcourrentWorkStatus;
extern DATABASE  *pModuledata;			//模块数据						
extern Item * pdisPlayItem;
extern u8 * pdisDisPlayData;								
extern u8 *gpSysData;
extern u8 isSetModule;
extern u8 genterflag;
extern u8 gAcFlag;
extern u8 gledtimer;
extern u8 locdDownFlag;

extern SpeakFlag ACRunMode;
extern u8 Speakenable;
extern SPeakTimeInteval gsPeakTimeInteval[5];
extern u8 gSpeakFlag[30];
extern ACdistribution * pgACmointor;

extern InputAlarm gInPutAlarm[13];

extern u8 genableTimeCount;
extern u8 gsleepSucceedFlag;
extern u8 glimitflag;
extern u8 genableTimeFlag;
extern u8 ghadbattflag;
extern u8 gGetACEnergy;
extern u8 gGetDCEnergy;
extern u8 alarmCount[];
extern u8 alarmdisplay[3];
extern u8 gSPD;
extern u8 sleepWait;
extern u32  gWarnbit;
extern u8 gtestSaveFlag;
//extern u32 gtmpsleepTurnPeriod;
//extern u32 gtmpAutoPeriod;
extern u32 * gpEnergy_100Wh;
extern u32 romveModuleMasklist;
extern u16 * palarmtable;
extern u16 gDiInPutFlag;
extern u16 gbattDownCount;//电池下电计时
extern u16 downDelayTimeMin;
extern u16 downVoltageLimit;
extern u8 *userName;
extern u8 bitAlarmTypeList[12];

extern u16 recordAlarmCount;

extern u8 saveE1D3;
extern u8 saveE2D3;
extern u8 save40D7;
extern u8 setCalibrationI;
extern u8 setCalibrationV;

extern u8 CalibrationI_ch;
extern u32 CalibrationI_val;

extern u8 gDcmStatus[8];

extern u16  EnergyDataWriteConunt;
extern u16 gbattTestCount;
extern uTIME gtestStarTimer ,gtestStopTimer ;//保存测试起止时间 结束时间
extern u8 monitor_addr;
extern u8 gDoType[9];
extern u8 gSetExternDo;

//设置参数
extern u16 BDIAlarmValue;//电池放电不平衡度 默认值2A
extern u16 HighLoadCurr;      //负载电流过高
extern u16 LowSOC;            //电池剩余容量低
extern u16 Over_ChargeCurrent; //电池充电过流值
extern u8  BTC_Low;          //电池总容量过低告警

extern u16 gInOwrVLimit;      //输入欠压
extern u16 gInOverVLimit;     //输入过压 
extern u16 gInOverILimit;		  //输入限流
extern u16 gOutOwrVLimit;     //输出欠压
extern u16 gOutOverVLimit;    //输出过压
extern u16 gOverFLimit;       //输入频率过高
extern u16 gOwrFLimit;        //输入频率过低
extern u16 ghtemp;            //输入温度过高
extern u16 gltemp;            //输入温度过低
extern u16 gsleepBattTestPeriod;//电池测试周期
extern u16 gbattDownTime;       //电池下电计时
extern u16 gdownV;              //下电电压
extern u16 gtestV;           //放电测试电压 
extern u16 gsafedisV;        //错峰安全放电电压
extern u16 gSetStartBRI;     //均充启动电流率
extern u16 gSetEndBRI;       //均充结束电流率
extern u16 gSetBattC;        //电池容量
extern u16 gstartdelay;      //均充启动延时      1
extern u16 genddelay;        //均充结束延时      
extern u16 gSetfloatV;       // 浮充电压
extern u16 gSetequalV;       //均充电压
extern u16 gdisDeep;         //放电深度
extern u16 gRateCurr;    //最大输出电流
extern u16 gAcRateP;          //单相扣除功率
extern u16 gsleepStartDelay;  //休眠起动延时
extern u16 gSetBattLimitPerCTrough;   //谷时电池限流系数    0.25
extern u16 gSetBattLimitPerCPeak;     //峰时电池限流系数    0.01
extern u16 gSetBattLimitPerCNormal;   //平时电池限流系数    0.1
extern u16 gSetBattLimitPerCSpike;    //尖峰时电池限流系数    0.01
extern u16 gSetBattLimitPerC;         //普通电池限流系数
extern u16 gPeakShavePowerSpike;      //尖峰功率
extern u16 gPeakShavePowerPeak;       //高峰功率
extern u16 gPeakShavePowerNormal;     //平段功率
extern u16 gPeakShavePowerTrough;     //低谷功率
extern u16 gAcRateI;                  //空调额定电流
extern u16 gtmpFactor16;
extern u16 galarmRecordMax;
extern u16 genergyDateRecordMax;
extern u16 gdisBattRecordMax;
extern u16 gdiverter;
extern u16 goutPutOwrV;
extern u16 gBattDisCap; //10Ah
extern u16 gBattDisSoc  ;//10%

extern u8   gSleepOnoff;       //休眠使能
extern u8   gtestPeriodEnable; //周期测试使能
extern u8   gAutoBootEnable;   //自动使能
extern u8   gWorkShiftMode;  //错峰使能
extern u8   gPeakShaveOnoff;  //削峰使能
extern u8   gbeeEnable;
extern u8   gtmpCompEn;      //温度补偿使能
extern u8   gsleepTurnPeriod;//模块休眠轮换周期
extern u8   gbattDownMod;     //电池下电模式
extern u8   gtmpFactor;        //温度补偿系数
extern u8   gSinglePhase;    //单相或三相 1 单相 0 三相
extern u8   gsetEn;
extern u8   gAcPhase;         //被限相位
extern u8   gsleepLoadRate;   //休眠负载率
extern u8   gsleepWakeupLoadRate;  //唤醒负载率
extern u8   gsleepMinCount;   //最小模块数
extern u8   gsleepBattTestTime; //休眠电池测试时间
extern u8   gAutoPeriod;     //自动均充周期 单位为s
extern u8   gGetEnergyDay;//抄表日
extern u8   gtestPeriod;    //自动测试周期 单位为s
extern u8   gequalTimeMax;    //最长均长延时
extern u8   gtestTimeout;      //设置测时长
extern u8   battGroud;          //电池组数
//extern ChEnable chenble;
extern u8 gbattTestMod;
extern u8 gbootBattCap;
extern u8 branch[8];

extern u8 EndParaData;              //   标记参数结束位置，本位置不使用

extern DateTimeF33 SetTime,paraTimeStamp[4];


extern DCMParam0 gDcParam0[5];
extern DCMParam1 gDcParam1[5];
extern DCMParam2 gDcParam2[5];
extern DCMParam3 gDcParam3[5];

extern u8 *updatamem;
extern u8 isUpDataTimeOut;
extern u16 gMaxModuleCurr;

extern u16 gy2h;//电池放电系高点
extern u16 gy2l;//电池放电系低点

extern u32 gx2h;
extern u32 gx2l;

extern u16 gy4h;//电池放电系高点
extern u16 gy4l;//电池放电系低点

extern u32 gx4h;
extern u32 gx4l;

extern u8 password[4];
extern u8 passwordshow[4];

//extern u8 range[4];
extern  u8 gprotocol;
extern u16 gk[4];

extern u8 gmoduleInputLowV;
extern Item **passWordToChange;

extern u16 recoverV1;	
extern u16 recoverV2;	
extern u16 recoverV3;	
extern u16 recoverV4;		
extern u16 ipPort;	
extern u16 recoverbat;

extern u8 delayPassWord;
extern u8 gcheckBatt;
extern u8 UpdateFlag;

extern u8 gmSN[17];
extern u8 gsSN[17];
extern u8 gMAC[6];
extern u8 gIP[4];
extern u8 gGW[4];
extern u8 gCustom[17];
extern u8 gDNS[4];
extern u8 gMask[4];
extern tcp *ptcp;

extern DCdistribution gDCdistribution;
extern u16 VerNB;
extern u8 acAlarmV[8];
extern u8 AlarmVolitage;
extern u8 mod;
extern u32 reInitCount;

extern u32 gTotalOcrEnergy;
extern u32 gDayOcrEnergy;
extern u32 gMonOcrEnergy;
extern u32 gYearOcrEnergy;

extern u8 ModuleCap;
extern u8 usart3ConnetTimeOut;
extern u8 modelbusreqflag;
extern u8 setbranch[10];
extern u8 setbranchflag;

extern u16 Yout[7];
extern u16 adData[5][11];

extern u8 acOnlineTimer[3];

//操作 
extern Battery batt[LI_BATTERY_NUM];
extern u8 battID[2];

extern Inverter_t inv;
extern u16 gModbusReg[ MB_BATT_BASE*LI_BATTERY_NUM];
extern u32 MAlarm_TempH;  // 模块过温告警
extern u16 invModbusData[60];
extern u16 invDiData[10];
extern SemaphoreHandle_t gBmsTxMutex;
extern volatile u8 gBmsWrBusy;
extern volatile u8 gBmsWrResult;
extern volatile u8 gBmsWrErrCode;

// 平台写BMS结果码
#define BMS_WR_OK       0
#define BMS_WR_ERR_LOCK 1
#define BMS_WR_ERR_EXC  2
#define BMS_WR_TIMEOUT  3

extern s16 totalBattI;
extern bool synflag;
extern u8 onlineNum;
extern u16 pvSocBattSet;


#endif
