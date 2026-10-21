#ifndef GLOBAL_VAL_H
#define GLOBAL_VAL_H


#include "Tqueue.h"
#include <stdio.h>

//ÏµÍ³Í·ÎÄ¼ş

#include "task.h"
#include "queue.h"
#include "timers.h"
#include "rtc.h"
#include "screen.h"
#include "battery.h"

//ÍâÉè²¢Í·ÎÄ¼ş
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
//Ğ­ÒéÍ·ÎÄ¼ş
#include "canruleln.h"
#include "module.h"
#include "monitor.h"


#include "FreeRTOS.h"
#include "semphr.h"

#define AD_PARA0 0x80 
#define AD_PARA  0x0100
#define SYS_PARA_FLAG  0x014A //²ÎÊıÒÑĞ´Èë±êÖ¾
#define SYS_PARA_LEN8  0x014C //µ¥×Ö½ÚÊı¾İ³¤
#define SYS_PARA_LEN16 0x014E //Ë«×Ö½ÚÊı¾İ³¤
#define SYS_PARA       0x0150 //²ÎÊıÊ×µØÖ·
#define USER_DOWN_PARA 0x0600
#define USER_DOWN_STAMP USER_DOWN_PARA+280  //µ¥ÓÃ»§Îª 8+8+6+6=28 ×Ü¹²10¸ö 280/512

#define ALARM_DATA_FlAG  0x0800//¸æ¾¯±êÖ¾    µ¥¸ö¸æ¾¯ 6×Ö½ÚÊ±¼ä+2×Ö½ÚĞÅÏ¢ 8×Ö 
#define ALARM_DATA_LEN   ALARM_DATA_FlAG+2 //0x0802//¸æ¾¯³¤¶È
#define ALARM_DATA_STAR  ALARM_DATA_LEN+2  //0x0804//µÚÒ»Ìõ¸æ¾¯
#define ALARM_DATA_HEAD   0x0804+12*2000        //¸÷¸æ¾¯µÄÊµÖ¸Õë
#define ALARM_DATA_TAIL   ALARM_DATA_HEAD+12    //¸÷¸æ¾¯µÄÎ²Ö¸Õë
#define ENERGY_DATA_FLAG  ALARM_DATA_TAIL+12    //µçÁ¿´æÈ¡±êÖ¾
#define ENERGY_DATA_LEN   ENERGY_DATA_FLAG+2
#define ENERGY_DATA_STAR  ENERGY_DATA_LEN+2    //µçÁ¿´æ·ÅÆğÊ¼Î»ÖÃ //48ÌõµçÁ¿³­±í¼ÇÂ¼
#define BATT_TEST_DATA_FLAG  ENERGY_DATA_STAR+50*48
#define BATT_TEST_DATA_LEN   BATT_TEST_DATA_FLAG+2
#define BATT_TEST_DATA_STAR  BATT_TEST_DATA_LEN+2

#define SYS_INFO_FLAG 63*1024   //¼à¿ØĞòÁĞºÅ£¬ÏµÍ³ĞòÁĞºÅ£¬MAC,
#define SYS_INFO_START SYS_INFO_FLAG+2

#define USE_ENERGY_CRC  63*1024 + 0x200   //63K+512
#define USE_ENERGY_DATA USE_ENERGY_CRC +2


//¹â·üµçÄÜ
#define OCR_ENERGY 10240 //ÔÚ10KÎ»ÖÃ



//modbus addr = 0x0000 24¸ö¼Ä´æÆ÷
#define DCVOLTAGE    0      //ÏµÍ³µçÑ¹          2×Ö½Ú   
#define LOADCURR     2      //×ÜÄ£¿éµçÁ÷        2×Ö½Ú   
#define BATT_CURR1   4      //µç³ØµçÁ÷1         2×Ö½Ú   
#define BATT_CURR2   6      //µç³ØµçÁ÷2         2×Ö½Ú   
#define TOTAL_BATTI  8      //×Üµç³ØµçÁ÷        2×Ö½Ú
#define USER_CURR    10     //¸ºÔØµçÁ÷          2×Ö½Ú 
#define ENV_TEMP     12     //»·¾³ÎÂ¶È          2×Ö½Ú 
#define HUMIDITY     14     //Êª¶È              2×Ö½Ú 
#define BATT_SOC     16     //µç³ØÈİÁ¿           2×Ö½Ú   
#define RECT_CURR    18     //ÕûÁ÷Ä£¿é×ÜµçÁ÷     2×Ö½Ú 
#define SOLAR_CURR   20     //¹â·üÄ£¿é×ÜµçÁ÷     2×Ö½Ú 
#define INC_CURR        22     //CÏàµçÁ÷        2×Ö½Ú 
#define INA_CURR        24     //AÏàµçÁ÷        2×Ö½Ú 
#define INB_CURR        26     //BÏàµçÁ÷        2×Ö½Ú 
#define PHA_VOLTAGE     28     //AÏàµçÑ¹
#define PHB_VOLTAGE     30     //BÏàµçÑ¹
#define PHC_VOLTAGE     32     //CÏàµçÑ¹
#define FREQ            34     //ÆµÂÊ
#define WIND_CURR       36     //·ç»úµçÁ÷       2×Ö½Ú 
#define USER_CURR1      38     //ÓÃ»§µçÁ÷1      2×Ö½Ú   
#define USER_CURR2      40     //ÓÃ»§µçÁ÷2      2×Ö½Ú   
#define USER_VOLTAGE    42     //ÓÃ»§µçÑ¹       2×Ö½Ú 
#define WORK_STATUS     44     //¹¤×÷×´Ì¬       1×Ö½Ú
#define BATT_FUSE       45     //µç³ØÈÛË¿       1×Ö½Ú
#define LOAD_FUSE       46     //¸ºÔØÈÛË¿       1×Ö½Ú
#define NC_1            47     //±£Áô           1×Ö½Ú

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
#define PARA_FLAG 0x4747	
#define TURN_TIME 3600

#define SOI        0x7E
#define EOI        0x0D 

#define ENVTEMP_TEMP_HIGH   0x0100 //»·¾³ÎÂ¶È¸ß
#define ENVTEMP_TEMP_LOW    0x0200 //»·¾³ÎÂ¶ÈµÍ
#define BATT_SOC_LOW        0x0800 //µç³ØSOCµÍ

#define BATT_VOLT_DIFF_OVER 0x1000 //µ¥ÌåÑ¹²î´ó

#define BATT_TEMP_HIGH      0x2000 //µç³ØÎÂ¶È¸ß
#define BATT_TEMP_LOW       0x4000 //µç³ØÎÂ¶ÈµÍ

#define BATT_DHG_TEMP_HIGH  0x2000 //µç³Ø·ÅµçÎÂ¶È¸ß
#define BATT_DHG_TEMP_LOW   0x4000 //µç³Ø·ÅµçÎÂ¶ÈµÍ
#define BATT_CHG_TEMP_HIGH  0x0040 //µç³Ø³äµçÎÂ¶È¸ß
#define BATT_CHG_TEMP_LOW   0x0080 //µç³Ø·ÅµçÎÂ¶ÈµÍ

#define BATT_CELL_VOLT_HIGH 0x0001  //µç³Øµ¥Ìå¹ıÑ¹
#define BATT_CELL_VOLT_LOW  0x0002  //µç³Øµ¥ÌåÇ·Ñ¹

#define BATT_OVER_CHG       0x0010 //µç³Ø¹ı³ä
#define BATT_OVER_DHG       0x0020 //µç³Ø¹ı·Å

#define BATT_MOS_TEMP_HIGH       0x0400 //MOSÎÂ¶È¸ß
//¡¢


#define BATT_VOLT_HIGH      0x0004  //µç³Ø×ÜÌå¹ıÑ¹
#define BATT_VOLT_LOW       0x0008  //µç³Ø×ÜÌåÇ·Ñ¹


# define BATT_SHORT         0x8000 //µç³Ø¶ÌÂ·
#define BATT_CHG_MOS_BROKEN 0x00010000UL //µç³Ø³äµçMOS¹ÊÕÏ
#define BATT_DHG_MOS_BROKEN 0x00020000UL //µç³Ø·ÅµçMOS¹ÊÕÏ

#define BATT_COM_BROKEN   0x00040000UL //µç³ØÍ¨ĞÅ¶Ï¿ª
                      

#define cNew(p,t) p=(t *)pvPortMalloc(sizeof(t));\
                   p->Init();


#define vNew(p,t,x) p=(t *)pvPortMalloc(sizeof(t));\
                   p->Init(x);
									 
#define dNew(p,t,x,y) p=(t *)pvPortMalloc(sizeof(t));\
                  p->Init(x,y);
									
#define LI_BATTERY_NUM 4

// ===================== Modbus RTU ¶ÀÁ¢¼Ä´æÆ÷»º´æ =====================

#define MB_BATT_BASE    0x00C8   // µç³Ø¼Ä´æÆ÷Êı 200

//Äæ±äÆ÷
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
	 RUNNULL=0 ,     //Î´¶¨Òå
	 SpikeMode,     //¼â·åÄ£Ê½
	 PeakMode,        //¸ß·åÄ£Ê½
	 NormalMode,      //Õı³£Ä£Ê½  
   TroughMode      //µÍ¹ÈÄ£Ê½
	    
	        
}SpeakFlag;

typedef struct
{
	s16 st_yday;// 1~366 Ò»ÄêÖĞµÄµÚ¼¸Ìì,´Ó1ÔÂ1ÈÕ¿ªÊ¼£¬1ÔÂ1ÈÕÎªµÚ1ÈÕ 
	s16 st_time[12];//0~1439 Ò»ÌìÄÚµÄËùÓĞ·ÖÖÓÊı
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
	u16 st_Ia;//10//AµçÁ÷
	u16 st_Ib;//11//BµçÁ÷
	u16 st_Ic;//12//CµçÁ÷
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
  
   OUT_V, //Êä³öµçÑ¹ 1
	 BATTSOC,//µç³ØSOC
	 IN_VA,  //AÏàµçÑ¹ 3
	 IN_VB,  //BÏàµçÑ¹ 4
	 IN_VC,  //CÏàµçÑ¹ 5
	

	 IN_IA,//  ÊäÈëµçÁ÷   6
	 BATT_COM,//µç³ØÍ¨ĞÅ   7
	 BATT_CELL_VOLT,//µç³Øµ¥ÌåµçÑ¹   8
	
	 FRQ,//½»Á÷ÆµÂÊ    9
	
	
	 OWR_PHA,//AÏàÈ±Ïà 10
	 OWR_PHB,//BÏàÈ±Ïà 11
	 OWR_PHC,//CÏàÈ±Ïà 12
	 
	
	 USER_BREAK,//·ÖÂ·ÈÛË¿  13	
	 USER_DOWN, //·ÖÂ·ÏÂµç  14
	 MODULE,   //Ä£¿é       15
	 

   BATT_TEMP,//µç³ØÎÂ¶È   16
   MONITOR_BRANCH,  //±¾µØ·ÖÂ·  17
	 
	 BATTDOWN_ALARM,//µç³ØÏÂµç   18
	 BATTSUPPLY_ALARM,//µç³Ø¹©µç 19
	 
	 
	 
	 DOOR_OPEN,//ÃÅ½û           20  //28
	 WATER_INVASION,//Ë®ÇÖ      21  //26
	 SMOKE,//ÑÌÎí               22  //27
	 SPD,//·ÀÀ×                 23  //20
	 INV,//Äæ±äÆ÷ //·ç»ú                 24
	 ENVTEMP,//»·¾³ÎÂ¶È                  25  //23
	 ACINPUT,//ÊĞµçÊäÈë         26  //21
	 OILINPUT,//Ïû·À  //ÓÍ»úÊäÈë        27  //22
	 SPDSW,   //·ÀÀ×¿ª¹Ø        28  //19
	 BATTFUSR_BREAK,//µç³ØÈÛË¿  29  //29
	 LOAD_FUSE1,//¸ºÔØÈÛË¿1     30  //30
	 LOAD_FUSE2,//¸ºÔØÈÛË¿1     31  //31
	 
	 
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

// Äæ±äÆ÷Êı¾İ½á¹¹Ìå
typedef struct {
    // Ä£ÄâÁ¿ (AI) - Ö»¶Á
    u16 Vdc_in;         // Ö±Á÷ÊäÈëµçÑ¹ (µ¥Î»: 0.1V)
    u16 Vac_in;         // ½»Á÷ÊäÈëµçÑ¹ (µ¥Î»: 0.1V)
    u16 Freq_in;        // ½»Á÷ÊäÈëÆµÂÊ (µ¥Î»: 0.1Hz)
    u16 Vac_out;        // ½»Á÷Êä³öµçÑ¹ (µ¥Î»: 0.1V)
    u16 Iac_out;        // ½»Á÷Êä³öµçÁ÷ (µ¥Î»: 0.1A)
    u16 P_out;          // Êä³ö¹¦ÂÊ (µ¥Î»: 0.1KW)
    u16 Load_rate;      // Êä³ö¸ºÔØÂÊ (µ¥Î»: 0.1%)
    u16 Temp;           // ÄÚ²¿É¢ÈÈÆ÷ÎÂ¶È (µ¥Î»: 0.1¡æ)

    // ¿ª¹ØÁ¿ (DI) - Ö»¶Á£¬´Ó¼Ä´æÆ÷µØÖ·8¶ÁÈ¡
    u16 DI_status;      // 16Î»¿ª¹ØÁ¿×´Ì¬¼Ä´æÆ÷

    // ´ÓDI_statusÖĞ½âÎö³öµÄ×´Ì¬Î»
    u8 PowerSupplyMode;  // Ö÷¹©·½Ê½: 1=ACÖ÷¹©, 0=DCÖ÷¹©
    u8 WorkState;        // ¹¤×÷×´Ì¬: 1=ÅÔÂ·Êä³ö, 0=Äæ±äÊä³ö
    u8 LoadState;        // ¸ºÔØ×´Ì¬: 1=¸æ¾¯, 0=Õı³£
    u8 Alarm_AC_Over;    // ½»Á÷ÊäÈë¹ı¸ß¸æ¾¯: 1=¸æ¾¯
    u8 Alarm_AC_Low;     // ½»Á÷ÊäÈë¹ıµÍ¸æ¾¯: 1=¸æ¾¯
    u8 Alarm_DC_Over;    // Ö±Á÷ÊäÈë¹ı¸ß¸æ¾¯: 1=¸æ¾¯
    u8 Alarm_DC_Low;     // Ö±Á÷ÊäÈë¹ıµÍ¸æ¾¯: 1=¸æ¾¯
    u8 Inv_State;        // Äæ±äÆ÷×´Ì¬: 1=¸æ¾¯
    u8 Inv_RunState;     // Äæ±äÔËĞĞ×´Ì¬: 1=¹Ø±Õ, 0=¿ªÆô
    u8 Alarm_Temp;       // ÄÚ²¿É¢ÈÈÆ÷ÎÂ¶È¸æ¾¯: 1=¸æ¾¯
		
    // °æ±¾ºÅ
    u16 VersionHigh;     // °æ±¾ºÅ¸ßÎ» (¼Ä´æÆ÷5000)
    u16 VersionLow;      // °æ±¾ºÅµÍÎ» (¼Ä´æÆ÷5001)
		
} Inverter_t;

// ¶¨Òå¶ÁÈ¡Äæ±äÆ÷Ê±Ê¹ÓÃµÄNext_flagÃ¶¾Ù
typedef enum {
    GET_INV_AI_DATA    = 0,  // ¶ÁÈ¡Ä£ÄâÁ¿ (¼Ä´æÆ÷0~7)
    GET_INV_DI_DATA    = 1,  // ¶ÁÈ¡¿ª¹ØÁ¿ (¼Ä´æÆ÷8)
    GET_INV_VERSION    = 2,  // ¶ÁÈ¡°æ±¾ºÅ (¼Ä´æÆ÷5000~5001)
} Inverter_NextFlag_t;

#pragma pack(1)  // ÉùÃ÷½á¹¹Ìå²»½øĞĞÄÚ´æ¶ÔÆë
typedef struct {
    // µÚÒ»²¿·ÖÒ£²âÁ¿
    u8 dataFlag;                      // DATA_FLAG£¬1×Ö½Ú
    u8 packGroupPosition;             // ÉÏÎ»»úĞèÒª»ñÈ¡µÄPACK×éÎ»ÖÃ£¬1×Ö½Ú
    u8 cellCount;                     // M£¨µ¥Ìåµç³ØÊıÁ¿£¬¹Ì¶¨Îª16£©£¬1×Ö½Ú
    u16 cellVoltage[16];              // µ¥Ìåµç³Ø1~16µçÑ¹£¬Ã¿¸ö2×Ö½Ú
    u8 coreTempCount;                 // N£¨µçĞ¾ÎÂ¶ÈÊıÁ¿£¬¹Ì¶¨Îª4£©£¬1×Ö½Ú
    
    // µÚ¶ş²¿·ÖÒ£²âÁ¿
    u16 coreTemp[4];                  // µçĞ¾ÎÂ¶È1~4Êı¾İ£¬Ã¿¸ö2×Ö½Ú
    u16 ambientTemp;                  // »·¾³ÎÂ¶ÈÊı¾İ£¬2×Ö½Ú
    u16 mosTemp;                      // MOSÎÂ¶ÈÊı¾İ£¬2×Ö½Ú
    u16 batteryCurrent;               // µç³ØµçÁ÷Êı¾İ£¬2×Ö½Ú
    u16 batteryTotalVoltage;          // µç³Ø×ÜÑ¹Êı¾İ£¬2×Ö½Ú
    u16 batteryRemainingCapacity;     // µç³ØÊ£ÓàÈİÁ¿£¬2×Ö½Ú
    u16 batteryTotalCapacity;         // µç³Ø×ÜÈİÁ¿£¬2×Ö½Ú
    u16 batteryCycleCount;            // µç³ØÑ­»·´ÎÊı£¬2×Ö½Ú
    u8 customTelemetryCount;          // ×Ô¶¨ÒåÒ£²âÁ¿ÊıÁ¿P£¬1×Ö½Ú
    u16 soc;                          // µç³Ø×éºÉµç×´Ì¬£¨SOC£©£¬2×Ö½Ú
    u16 soh;                          // µç³Ø×é½¡¿µ×´Ì¬£¨SOH£©£¬2×Ö½Ú
    u16 reserved;                     // Ô¤Áô½ñºóÀ©Õ¹£¬2×Ö½Ú
} TelemetryDataStruct;
#pragma pack()

#pragma pack(1)
typedef struct {
    // µÚÒ»²¿·Ö£ºÒ£ĞÅÁ¿»ù´¡ĞÅÏ¢
    u8 dataFlag;                      // ĞòºÅ1: DATA_FLAG£¬1×Ö½Ú
    u8 packGroupPosition;             // ĞòºÅ2: ÉÏÎ»»úĞèÒª»ñÈ¡µÄPACK×éÎ»ÖÃ£¬1×Ö½Ú
    u8 cellCount;                     // ĞòºÅ3: M£¨µ¥Ìåµç³ØÊıÁ¿£¬¹Ì¶¨Îª16£©£¬1×Ö½Ú
    u8 cellVoltageAlarm[16];          // ĞòºÅ4~19: µ¥Ìåµç³Ø1~16µçÑ¹¸æ¾¯×´Ì¬£¬Ã¿¸ö1×Ö½Ú
    u8 coreTempCount;                 // ĞòºÅ20: N£¨ÎÂ¶ÈÊıÁ¿£¬¹Ì¶¨Îª4£©£¬1×Ö½Ú

    // µÚ¶ş²¿·Ö£ºÒ£ĞÅÁ¿¸æ¾¯×´Ì¬
    u8 coreTempAlarm[4];              // ĞòºÅ21~24: µçĞ¾ÎÂ¶È1~4¸æ¾¯×´Ì¬£¬Ã¿¸ö1×Ö½Ú
    u8 ambientTempAlarm;              // ĞòºÅ25: »·¾³ÎÂ¶È¸æ¾¯×´Ì¬£¬1×Ö½Ú
    u8 mosTempAlarm;                  // ĞòºÅ26: MOSÎÂ¶È¸æ¾¯×´Ì¬£¬1×Ö½Ú
    u8 chargeDischargeCurrentAlarm;   // ĞòºÅ27: ³ä·ÅµçÁ÷¸æ¾¯×´Ì¬£¬1×Ö½Ú
    u8 totalVoltageAlarm;             // ĞòºÅ28: µç³Ø×ÜÑ¹¸æ¾¯×´Ì¬£¬1×Ö½Ú
    u8 customAlarmCount;              // ĞòºÅ29: ×Ô¶¨Òå¸æ¾¯Á¿ÊıÁ¿£¬1×Ö½Ú

    // µÚÈı²¿·Ö£ºÊÂ¼ş´úÂë
    u8 balanceEventCode;              // ĞòºÅ30: ¾ùºâÊÂ¼ş´úÂë£¬1×Ö½Ú
    u8 voltageEventCode;              // ĞòºÅ31: µçÑ¹ÊÂ¼ş´úÂë£¬1×Ö½Ú
    u16 temperatureEventCode;         // ĞòºÅ32~33: ÎÂ¶ÈÊÂ¼ş´úÂë£¬2×Ö½Ú
    u8 currentEventCode;              // ĞòºÅ34: µçÁ÷ÊÂ¼ş´úÂë£¬1×Ö½Ú

    // µÚËÄ²¿·Ö£º×´Ì¬´úÂë
    u8 socAlarm;                      // ĞòºÅ35: ºÉµç×´Ì¬(SOC)¸æ¾¯£¬1×Ö½Ú
    u8 fetStatusCode;                 // ĞòºÅ36: FET×´Ì¬´úÂë£¬1×Ö½Ú
    u8 systemStatusCode;              // ĞòºÅ37: ÏµÍ³×´Ì¬´úÂë£¬1×Ö½Ú
    u32 balanceStatusCode;            // ĞòºÅ38~41: ¾ùºâ×´Ì¬´úÂë£¬4×Ö½Ú
    u8 reserved;                      // ĞòºÅ42: Ô¤Áô½ñºóÀ©Õ¹£¬1×Ö½Ú£¨¼ÙÉè½ö1×Ö½Ú£©

} TelemetrySignalStruct;
#pragma pack()

#pragma pack(1)
typedef struct {
    // ==================== 1. »ù´¡ĞÅÏ¢ ====================
    u8  packGroupPosition;              // ĞòºÅ1: ÉÏÎ»»úĞèÒª»ñÈ¡µÄPACK×éÎ»ÖÃ£¬1×Ö½Ú

    // ==================== 2. µ¥ÌåµçÑ¹²ÎÊı£¨ĞòºÅ2~9¡¢10£©====================
    // ×¢Òâ£ºĞòºÅ2~8Îª7¸öu16£¬ĞòºÅ9Îªu8£¬ĞòºÅ10Îªu16
    // µ±Ç°Æ«ÒÆ£ºpackGroupPositionÕ¼1×Ö½Ú ¡ú ÏÂÒ»¸ö×Ö¶ÎcellHighVoltageAlarmÆğÊ¼ÓÚÆ«ÒÆ1£¨ÆæÊı£©
    // ÎŞÌî³ä£¬Ö±½ÓÅÅ
    u16 cellHighVoltageAlarm;           // ĞòºÅ2: µ¥Ìå¸ßÑ¹¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ1£¨ÆæÊı£©
    u16 cellHighVoltageRecover;         // ĞòºÅ3: µ¥Ìå¸ßÑ¹»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ3£¨ÆæÊı£©
    u16 cellLowVoltageRecover;          // ĞòºÅ4: µ¥ÌåµÍÑ¹»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ5£¨ÆæÊı£©
    u16 cellLowVoltageAlarm;            // ĞòºÅ5: µ¥ÌåµÍÑ¹¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ7£¨ÆæÊı£©
    u16 cellOverVoltageProtect;         // ĞòºÅ6: µ¥Ìå¹ıÑ¹±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ9£¨ÆæÊı£©
    u16 cellOverVoltageRecover;         // ĞòºÅ7: µ¥Ìå¹ıÑ¹»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ11£¨ÆæÊı£©
    u16 cellUnderVoltageRecover;        // ĞòºÅ8: µ¥ÌåÇ·Ñ¹»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ13£¨ÆæÊı£©
    u8  customParamCount;               // ĞòºÅ9: ×Ô¶¨Òå²ÎÊıÊıÁ¿(M=64)£¬1×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ15£¨ÆæÊı£©
    u16 cellUnderVoltageProtect;        // ĞòºÅ10: µ¥ÌåÇ·Ñ¹±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ16£¨Å¼Êı£©¡û ×Ô¶¯¶ÔÆë£¿²»£¬packedÄ£Ê½ÏÂÎª16£¬Êµ¼ÊÊÇÆæÊı15ºóÖ±½Ó¸ú16£¬ËùÒÔu16ÆğÊ¼ÓÚ16£¨Å¼Êı£©£¬Ã»ÎÊÌâ

    // ==================== 3. Ñ¹²î²ÎÊı£¨ĞòºÅ11~12£©====================
    u16 cellFailVoltageDiff;            // ĞòºÅ11: µ¥ÌåÊ§Ğ§Ñ¹²î²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ18£¨Å¼Êı£©
    u16 failRecoverVoltageDiff;         // ĞòºÅ12: Ê§Ğ§»Ö¸´Ñ¹²î²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ20£¨Å¼Êı£©

    // ==================== 4. ×ÜÑ¹²ÎÊı£¨ĞòºÅ13~21£©====================
    u16 totalHighVoltageAlarm;          // ĞòºÅ13: ×ÜÑ¹¸ßÑ¹¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ22£¨Å¼Êı£©
    u16 totalHighVoltageRecover;        // ĞòºÅ14: ×ÜÑ¹¸ßÑ¹»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ24£¨Å¼Êı£©
    u16 totalLowVoltageRecover;         // ĞòºÅ15: ×ÜÑ¹µÍÑ¹»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ26£¨Å¼Êı£©
    u16 totalLowVoltageAlarm;           // ĞòºÅ16: ×ÜÑ¹µÍÑ¹¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ28£¨Å¼Êı£©
    u16 totalOverVoltageProtect;        // ĞòºÅ17: ×ÜÑ¹¹ıÑ¹±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ30£¨Å¼Êı£©
    u16 totalOverVoltageRecover;        // ĞòºÅ18: ×ÜÑ¹¹ıÑ¹»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ32£¨Å¼Êı£©
    u16 totalUnderVoltageRecover;       // ĞòºÅ19: ×ÜÑ¹Ç·Ñ¹»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ34£¨Å¼Êı£©
    u16 totalUnderVoltageProtect;       // ĞòºÅ20: ×ÜÑ¹Ç·Ñ¹±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ36£¨Å¼Êı£©
    u16 seriesCellCount;                // ĞòºÅ21: ´®Áªµç³Ø½ÚÊı²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ38£¨Å¼Êı£©

    // ==================== 5. ³äµçÎÂ¶È²ÎÊı£¨ĞòºÅ22~29£©====================
    u16 chargeHighTempAlarm;            // ĞòºÅ22: ³äµç¸ßÎÂ¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ40£¨Å¼Êı£©
    u16 chargeHighTempRecover;          // ĞòºÅ23: ³äµç¸ßÎÂ»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ42£¨Å¼Êı£©
    u16 chargeLowTempRecover;           // ĞòºÅ24: ³äµçµÍÎÂ»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ44£¨Å¼Êı£©
    u16 chargeLowTempAlarm;             // ĞòºÅ25: ³äµçµÍÎÂ¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ46£¨Å¼Êı£©
    u16 chargeOverTempProtect;          // ĞòºÅ26: ³äµç¹ıÎÂ±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ48£¨Å¼Êı£©
    u16 chargeOverTempRecover;          // ĞòºÅ27: ³äµç¹ıÎÂ»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ50£¨Å¼Êı£©
    u16 chargeUnderTempRecover;         // ĞòºÅ28: ³äµçÇ·ÎÂ»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ52£¨Å¼Êı£©
    u16 chargeUnderTempProtect;         // ĞòºÅ29: ³äµçÇ·ÎÂ±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ54£¨Å¼Êı£©

    // ==================== 6. ·ÅµçÎÂ¶È²ÎÊı£¨ĞòºÅ30~37£©====================
    u16 dischargeHighTempAlarm;         // ĞòºÅ30: ·Åµç¸ßÎÂ¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ56£¨Å¼Êı£©
    u16 dischargeHighTempRecover;       // ĞòºÅ31: ·Åµç¸ßÎÂ»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ58£¨Å¼Êı£©
    u16 dischargeLowTempRecover;        // ĞòºÅ32: ·ÅµçµÍÎÂ»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ60£¨Å¼Êı£©
    u16 dischargeLowTempAlarm;          // ĞòºÅ33: ·ÅµçµÍÎÂ¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ62£¨Å¼Êı£©
    u16 dischargeOverTempProtect;       // ĞòºÅ34: ·Åµç¹ıÎÂ±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ64£¨Å¼Êı£©
    u16 dischargeOverTempRecover;       // ĞòºÅ35: ·Åµç¹ıÎÂ»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ66£¨Å¼Êı£©
    u16 dischargeUnderTempRecover;      // ĞòºÅ36: ·ÅµçÇ·ÎÂ»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ68£¨Å¼Êı£©
    u16 dischargeUnderTempProtect;      // ĞòºÅ37: ·ÅµçÇ·ÎÂ±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ70£¨Å¼Êı£©

    // ==================== 7. µçĞ¾¼ÓÈÈ²ÎÊı£¨ĞòºÅ38~39£©====================
    u16 cellHeatStart;                  // ĞòºÅ38: µçĞ¾¼ÓÈÈ¿ªÆô²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ72£¨Å¼Êı£©
    u16 cellHeatStop;                   // ĞòºÅ39: µçĞ¾¼ÓÈÈÍ£Ö¹²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ74£¨Å¼Êı£©

    // ==================== 8. »·¾³ÎÂ¶È²ÎÊı£¨ĞòºÅ40~46£©====================
    u16 ambientHighTempAlarm;           // ĞòºÅ40: »·¾³¸ßÎÂ¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ76£¨Å¼Êı£©
    u16 ambientLowTempAlarm;            // ĞòºÅ41: »·¾³µÍÎÂ¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ78£¨Å¼Êı£©
    u16 ambientOverTempProtect;         // ĞòºÅ42: »·¾³¹ıÎÂ±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ80£¨Å¼Êı£©
    u16 ambientOverTempRecover;         // ĞòºÅ43: »·¾³¹ıÎÂ»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ82£¨Å¼Êı£©
    u16 ambientUnderTempRecover;        // ĞòºÅ44: »·¾³Ç·ÎÂ»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ84£¨Å¼Êı£©
    u16 ambientUnderTempProtect;        // ĞòºÅ45: »·¾³Ç·ÎÂ±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ86£¨Å¼Êı£©
    u16 powerOverTempProtect;           // ĞòºÅ46: ¹¦ÂÊ¹ıÎÂ±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ88£¨Å¼Êı£©

    // ==================== 9. ¹¦ÂÊÎÂ¶È²ÎÊı£¨ĞòºÅ47£©====================
    u16 powerOverTempRecover;           // ĞòºÅ47: ¹¦ÂÊ¹ıÎÂ»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ90£¨Å¼Êı£©

    // ==================== 10. ³äµçµçÁ÷²ÎÊı£¨ĞòºÅ48~55£©====================
    u16 chargeOverCurrentAlarm;         // ĞòºÅ48: ³äµç¹ıÁ÷¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ92£¨Å¼Êı£©
    u16 chargeOverCurrentRecover;       // ĞòºÅ49: ³äµç¹ıÁ÷»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ94£¨Å¼Êı£©
    u16 dischargeOverCurrentRecover;    // ĞòºÅ50: ·Åµç¹ıÁ÷»Ö¸´²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ96£¨Å¼Êı£©
    u16 dischargeOverCurrentAlarm;      // ĞòºÅ51: ·Åµç¹ıÁ÷¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ98£¨Å¼Êı£©
    u16 chargeOverCurrentProtect;       // ĞòºÅ52: ³äµç¹ıÁ÷±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ100£¨Å¼Êı£©
    u16 chargeOverCurrentDelay;         // ĞòºÅ53: ³äµç¹ıÁ÷ÑÓÊ±²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ102£¨Å¼Êı£©
    u16 dischargeOverCurrentProtect;    // ĞòºÅ54: ·Åµç¹ıÁ÷±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ104£¨Å¼Êı£©
    u16 dischargeOverCurrentDelay;      // ĞòºÅ55: ·Åµç¹ıÁ÷ÑÓÊ±²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ106£¨Å¼Êı£©

    // ==================== 11. ¶ş¼¶¹ıÁ÷Óë¶ÌÂ·²ÎÊı£¨ĞòºÅ56~62£©====================
    u16 secondLevelOverCurrentProtect;  // ĞòºÅ56: ¶ş¼¶¹ıÁ÷±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ108£¨Å¼Êı£©
    u16 secondLevelOverCurrentDelay;    // ĞòºÅ57: ¶ş¼¶¹ıÁ÷ÑÓÊ±²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ110£¨Å¼Êı£©
    u16 outputShortProtect;             // ĞòºÅ58: Êä³ö¶ÌÂ·±£»¤²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ112£¨Å¼Êı£©
    u16 outputShortDelay;               // ĞòºÅ59: Êä³ö¶ÌÂ·ÑÓÊ±²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ114£¨Å¼Êı£©
    u16 overCurrentRecoverDelay;        // ĞòºÅ60: ¹ıÁ÷»Ö¸´ÑÓÊ±²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ116£¨Å¼Êı£©
    u16 overCurrentLockCount;           // ĞòºÅ61: ¹ıÁ÷Ëø¶¨´ÎÊı²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ118£¨Å¼Êı£©
    u16 chargeCurrentLimit;             // ĞòºÅ62: ³äµçÏŞÁ÷ÉèÖÃ²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ120£¨Å¼Êı£©

    // ==================== 12. ÈİÁ¿ÓëSOC²ÎÊı£¨ĞòºÅ63~67£©====================
    u16 batteryRatedCapacity;           // ĞòºÅ63: µç³Ø¶î¶¨ÈİÁ¿²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ122£¨Å¼Êı£©
    u16 batteryRemainingCapacityAh;     // ĞòºÅ64: µç³ØÊ£ÓàÈİÁ¿(Ah)²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ124£¨Å¼Êı£©
    u16 socAlarmParam;                  // ĞòºÅ65: ºÉµç×´Ì¬(SOC)¸æ¾¯²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ126£¨Å¼Êı£©
    u16 chargeRecoverCapacity;          // ĞòºÅ66: ³äµç»Ö¸´ÈİÁ¿²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ128£¨Å¼Êı£©
    u16 standbySleepTimer;              // ĞòºÅ67: ´ı»úĞİÃß¶¨Ê±²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ130£¨Å¼Êı£©

    // ==================== 13. ¾ùºâ²ÎÊı£¨ĞòºÅ68~73£©====================
    u16 balanceHighTempForbid;          // ĞòºÅ68: ¾ùºâ¸ßÎÂ½ûÖ¹²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ132£¨Å¼Êı£©
    u16 balanceLowTempForbid;           // ĞòºÅ69: ¾ùºâµÍÎÂ½ûÖ¹²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ134£¨Å¼Êı£©
    u16 staticBalanceTimer;             // ĞòºÅ70: ¾²Ì¬¾ùºâ¶¨Ê±²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ136£¨Å¼Êı£©
    u16 balanceStartVoltage;            // ĞòºÅ71: ¾ùºâ¿ªÆôµçÑ¹²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ138£¨Å¼Êı£©
    u16 balanceStartVoltageDiff;        // ĞòºÅ72: ¾ùºâ¿ªÆôÑ¹²î²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ140£¨Å¼Êı£©
    u16 balanceEndVoltageDiff;          // ĞòºÅ73: ¾ùºâ½áÊøÑ¹²î²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ142£¨Å¼Êı£©

    // ==================== 14. ¹¦ÄÜ¿ª¹Ø²ÎÊı£¨ĞòºÅ74~81£©====================
    u8  voltageFunctionSwitch;          // ĞòºÅ74: µçÑ¹¹¦ÄÜ¿ª¹Ø²ÎÊı£¬1×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ144£¨Å¼Êı£©
    u8  _reserved1;                     // Ìî³ä1×Ö½Ú£¬Ê¹temperatureFunctionSwitchÆğÊ¼ÓÚÅ¼ÊıÆ«ÒÆ146
    u16 temperatureFunctionSwitch;      // ĞòºÅ75: ÎÂ¶È¹¦ÄÜ¿ª¹Ø²ÎÊı£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ146£¨Å¼Êı£©
    u8  currentFunctionSwitch;          // ĞòºÅ76: µçÁ÷¹¦ÄÜ¿ª¹Ø²ÎÊı£¬1×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ148£¨Å¼Êı£©
    u8  _reserved2;                     // Ìî³ä1×Ö½Ú£¬Ê¹ºóĞø×Ö¶ÎÆ«ÒÆ¶ÔÆë
    u8  capacityFunctionSwitch;         // ĞòºÅ77: ÈİÁ¿¼°ÆäËü¹¦ÄÜ¿ª¹Ø²ÎÊı£¬1×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ150£¨Å¼Êı£©
    u8  _reserved3;                     // Ìî³ä1×Ö½Ú
    u8  balanceFunctionSwitch;          // ĞòºÅ78: ¾ùºâ¹¦ÄÜ¿ª¹Ø²ÎÊı£¬1×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ152£¨Å¼Êı£©
    u8  _reserved4;                     // Ìî³ä1×Ö½Ú
    u8  indicatorFunctionSwitch;        // ĞòºÅ79: Ö¸Ê¾¹¦ÄÜ¿ª¹Ø²ÎÊı£¬1×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ154£¨Å¼Êı£©
    u8  _reserved5;                     // Ìî³ä1×Ö½Ú£¬Ê¹otherParamÊı×éÆğÊ¼ÓÚÅ¼ÊıÆ«ÒÆ156
    u8  otherParam[10];                 // ĞòºÅ80: ÆäËü²ÎÊı(±£»¤°åĞÍºÅ)£¬10×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ156£¨Å¼Êı£©
    u16 customSwitchCount;              // ĞòºÅ81: ×Ô¶¨Òå¿ª¹ØÊıÁ¿²ÎÊı(N=17)£¬2×Ö½Ú£¬ÆğÊ¼Æ«ÒÆ166£¨Å¼Êı£©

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
	   NO=0,//Õı³£
	   LOW_,//µÍ
	   HIGH_,//¸ß
	   UNNOMAL,//Òì³£
	   BREAK,//¶Ï¿ª
	   DOWNELE,//ÏÂµç
	   BROKEN,//¹ÊÕÏ
	   COMM_BROKEN,//Í¨ĞÅ¹ÊÕÏ
	   STOP_SUPPLY,//µ½ÆÚ
	   OVER_LOAD,//RECOVER_SUPPLY, //»Ö¸´
	   LOW_VOLT,//µÍÑ¹
		 INPUT_HIGH,    //ÊäÈë¹ı¸ß
	   TEMP_UNNOMAL,//ÎÂ¶ÈÒì³£
	   OVER_DHG, //¹ı·Å
	   OVER_CHG, //¹ı³ä
	   VOLT_DIFF_OVER,//µçÑ¹²î´ó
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
  
	u32 bit_OVER_V:1;       //¹ıÑ¹0
	u32 bit_OWR_V: 1;       //µç³ØÇ·Ñ¹1
	u32 bit_OWR_V2:1;       //Êä³öÇ·Ñ¹2
	u32 bit_BATTDOWN_ALARM:1; //µç³ØÏÂµç¸æ¾¯3
	
	u32 bit_BATTSUPPLY_ALARM:1;//µç³Ø·Åµç¸æ¾¯4
	u32 bit_IN_OVER_VA:1;  //AÊäÈë¹ıÑ¹5
	u32 bit_IN_OVER_VB:1;  //BÊäÈë¹ıÑ¹6
  u32 bit_IN_OVER_VC:1;  //BÊäÈë¹ıÑ¹7
	
	u32 bit_IN_OWR_VA:1;   //ÊäÈëÇ·Ñ¹8
	u32 bit_IN_OWR_VB:1;   //ÊäÈëÇ·Ñ¹9
	u32 bit_IN_OWR_VC:1;   //ÊäÈëÇ·Ñ¹10
	u32 bit_IN_OVER_IA:1;  //ÊäÈë¹ıÁ÷11
	
	u32 bit_IN_OVER_IB:1;  //ÊäÈë¹ıÁ÷12
	u32 bit_IN_OVER_IC:1;  //ÊäÈë¹ıÁ÷13
	u32 bit_OVER_FRQ:1;   //ÊäÈëÆµÂÊ¹ı¸ß14
	u32 bit_OWR_FRQ:1;    //ÊäÈëÆµÂÊ¹ıµÍ15
	
	u32 bit_OWR_PHA:1;     //AÈ±Ïà16
	u32 bit_OWR_PHB:1;     //BÈ±Ïà17
	u32 bit_OWR_PHC:1;     //CÈ±Ïà18
	u32 bit_SPDSW_DOWN:1;//·ÀÀ×¿ª¹Ø19
	
	u32 bit_spd:1;//·ÀÀ×20
	u32 bit_ACINPUT:1;//½»Á÷ÊäÈë21
	u32 bit_OILINPUT:1;	//ÓÍ»úÊäÈë22
	u32 bit_AC:1;//¿Õµ÷23	
	
	
	u32 bit_BATT_LTEMP:1;	  //µç³ØÎÂ¶ÈµÍ24
	u32 bit_BATT_HTEMP:1;   //µç³ØÎÂ¶È¸ß25
	u32 bit_WATERIN_DOWN:1;//Ë®½ş26
	u32 bit_SMOKE_BREAK:1;	//ÑÌÎí27
	
	u32 bit_DOOR_BREAK:1;//ÃÅ½û28
	u32 bit_BATTFUSR_BREAK:1;//µç³ØÈÛË¿29
	u32 bit_USER1_BREAK:1;//ÓÃ»§ÈÛË¿1 30
	u32 bit_USER2_BREAK:1;//ÓÃ»§ÈÛË¿2 31
	

	
}Alarmbit;	

typedef struct
{
	u16 Vbus;				//×ÜÏßµçÑ¹
	u16 Vbat;				//µç³ØµçÑ¹
	s16 Ibat;				//µç³ØµçÁ÷
	s16 Ibus;       //×ÜÏßµçÁ÷
	u16 B_SOC;
	u16 B_SOH;
	u16 B_capacity;		//µç³Ø¶î¶¨ÈİÁ¿
	u16 Cell_Num;			//µç³ØĞ¾ÊıÁ¿
	u8 B_Status;			//µç³Ø³ä·Åµç×´Ì¬
//	u8 short_protect;	//¶ÌÂ·±£»¤¸æ¾¯
//	u8 over_Vprotect;	//¹ıÑ¹±£»¤¸æ¾¯
//	u8 over_Charge;		//¹ı³ä¸æ¾¯
//	u8 over_shoot;		//¹ı·Å¸æ¾¯
//	u8 over_Tcharge;	//µç³Ø³äµç¹ıÎÂ¸æ¾¯
	u8 Nexttime;
	u16 WorkMode; //¹¤×÷Ä£Ê½
	u16 Set_BattV;		//·Åµçµç³ØµçÑ¹Éè¶¨Öµ
	u16 Set_BattA;		//·Åµçµç³ØµçÁ÷°Ù·Ö±È
	u16 MOS_Charg;						//³äµç»ØÂ·¿ØÖÆ
	u16 MOS_DisCharg;						//·Åµç»ØÂ·¿ØÖÆ
	u16 Set_Batt_ChargA;	//³äµçµçÁ÷Éè¶¨Öµ
	u16 Last_Time;	//Ê£ÓàÊ±¼ä
	
	u16 CellV[16] ;//µ¥ÌåµçÑ¹
	u16 CellVMax;   //µ¥ÌåµçÑ¹×î´óÖµ
	u16 CellVMin;   //µ¥ÌåµçÑ¹×îĞ¡Öµ
	u16 CellTemp[16]; //µ¥ÌåÎÂ¶È
	u16 CellTempMax;  //µ¥ÌåÎÂ¶È×î´óÖµ 
	u16 CellTempMin;  //µ¥ÌåÎÂ¶È×îĞ¡Öµ 
	u16 SW_version;
	u16 HW_version;
	u32 DisCap;
	u32 BattWarning;
	u32 prBattWarning;
	u16 remainCap;
	
	u16 Batt_UV_protuct;//µç³Ø×éÇ·Ñ¹±£»¤
	u16 Batt_UV_recover;//µç³Ø×éÇ·Ñ¹»Ö¸´
	
	u16 B_SOC_Set;//SOCãĞÖµÉèÖÃ
	
}Battery;


#pragma pack(push)
#pragma pack(1) 
typedef struct
{
	u32 st_sec:6;//Ãë
  u32 st_min:6;//·Ö
	u32 st_hour:5;//Ê±
	u32 st_day: 5;//ÈÕ
	u32 st_mon:4;//ÔÂ
	u32 st_year:14;//Äê
	
	
}DateTimeF33;
#pragma pack(pop)




#pragma pack(push)
#pragma pack(1)
typedef struct
{

	u32 st_day: 6;//ÈÕ
	u32 st_mon:4;//ÔÂ
	u32 st_year:14;//Äê
	
	
}DateTimeF34;//Õ¼3¸ö×Ö½Ú¿Õ¼ä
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
	u8 st_branchType;//Ö§Â·Àà±ğ
	//u8 st_downModle; //ÏÂµçÄ£Ê½
	u8  st_UserNb:4;//ÓÃ»§±àºÅ
	u8  st_downModle:4;//ÏÂµçÄ£Ê½
	u16 st_RatedCurrent;      //µÍ×Ö½ÚÔÚÇ°£¬¸ß×Ö½ÚÔÚºó
	u16 st_OverCurrentLimit; //µÍ×Ö½ÚÔÚÇ°£¬¸ß×Ö½ÚÔÚºó
	u16 st_LDVoltage;         //µÍ×Ö½ÚÔÚÇ°£¬¸ß×Ö½ÚÔÚºó
}DCMParam0;//Õ¼8¸ö×Ö½Ú¿Õ¼ä

typedef struct
{
	u8 st_branchType;//Ö§Â·Àà±ğ
	DateTimeF34 st_stopDate;   //µÍ×Ö½ÚÔÚÇ°£¬ÖĞ×Ö½ÚÔÚÖĞ¼ä£¬¸ß×Ö½ÚÔÚºó
	u16 st_LDDelay;      //µÍ×Ö½ÚÔÚÇ°£¬¸ß×Ö½ÚÔÚºó
	u16 st_LDEnergy;    //µÍ×Ö½ÚÔÚÇ°£¬¸ß×Ö½ÚÔÚºó
}DCMParam1;//Õ¼8¸ö×Ö½Ú¿Õ¼ä

typedef struct
{
  u8 st_branchType;//Ö§Â·Àà±ğ 0
	u8 st_TimingDownElecEnable; //¶¨Ê±ÏÂµçÊ¹ÄÜ      1
	u8 st_TimingDownElecStarMin;//¶¨Ê±ÏÂµç¿ªÊ¼·ÖÖÓ  2
	u8 st_TimingDownElecStarHour;//¶¨Ê±ÏÂµç¿ªÊ¼Ğ¡Ê± 3
	u8 st_TimingDownElecStopMin;//¶¨Ê±ÏÂµç½áÊø·ÖÖÓ  4
	u8 st_TimingDownElecStopHour;//¶¨Ê±ÏÂµç½áÊøĞ¡Ê± 5

}DCMParam2;

typedef struct
{
	u8 st_branchType;//Ö§Â·Àà±ğ       0
	u8 st_OilMachineExemption; //ÓÍ»úÃâÔğ 1
	u8 st_ExemptionStarMin;//ÃâÔğ¿ªÊ¼·ÖÖÓ  2
	u8 st_ExemptionStarHour;//ÃâÔğ¿ªÊ¼Ğ¡Ê± 3
	u8 st_ExemptionStopMin;//ÃâÔğ½áÊø·ÖÖÓ  4
	u8 st_ExemptionStopHour;//ÃâÔğ½áÊøĞ¡Ê± 5

}DCMParam3;




extern Alarmbit * gpAlarmbit;
extern u16 gyh[6];
extern u16 gyl[6];
extern u32 gxh[6];
extern u32 gxl[6];


extern CanPort * pcan1;//CAN½Ó¿Ú¶ÔÏóÊµÀı»¯
extern CanPort * pcan2;//CAN½Ó¿Ú¶ÔÏóÊµÀı»¯
extern CanRuleLn* pcanruleln;
//extern UsartPort gcom4;    //COM½Ó¿Ú¶ÔÏóÊµÀı»¯
extern UsartPort *pusartBatt;
extern UsartPort *pusart4;
extern UsartPort *pusart3;
extern UsartPort *pusart1;
extern  OLED gOled;        //ÏÔÊ¾ÆÁ¶ÔÏóÊµÀı»¯
extern E2PROM gEprom, gEprom1;//E2PROM¶ÔÏóÊµÀı»¯
//extern adc gadc;   //ADC¶ÔÏóÊµÀı»¯   
extern adc * padc;
extern u32 AD_channel[8];
extern network gnetwork;//ÍøÂç¶ÔÏóÊµÀı»¯ 
extern gpio gIO; //IO¶ÔÏóÊµÀı»¯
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
void SpeakOnTick(void);//´í·åÊ±¼äÇĞ»»
void removeModule(u8 nb);
void addAlarm(AlarmType type,u8 nb,AlarmBehavior behavior);
void minusAlarm(AlarmType type,u8 nb,AlarmBehavior behavior,u8 no_record=0);
void SoftReset(void);
//void SetUserName(u8 user,u8 *pdat,u8 ydt);
void DownElectronicDetectAC(void);
void DownElectronicCtrl(void);
void DownElectronicOnTick(void); //Ã¿Ãëµ÷ÓÃ1´Î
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
void OutVDownOnTick(void);

//ÈÎÎñº¯Êı
void CAN_Task(void * pvParameters); 	//CAN½Ó¿ÚÈÎÎñ		
void SCREEN_Task(void * pvParameters);	
void PORT_Task(void * pvParameters);  //gpioÏà¹Ø¹¦ÄÜÈÎÎñ 
void Swtmr1_Callback(void *parameter);
void Swtmr2_Callback(void *parameter);
void Monitor_Task(void * pvParameters);
void Net_Task(void * pvParameters);

									
//Êı¾İ¶ÔÏó		
extern const u8 Ver[];
extern u8 ModuleOnlineMessage[6];
extern u8 gcourrentWorkStatus;
extern DATABASE  *pModuledata;			//Ä£¿éÊı¾İ						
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
extern u16 gbattDownCount;//µç³ØÏÂµç¼ÆÊ±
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
extern uTIME gtestStarTimer ,gtestStopTimer ;//±£´æ²âÊÔÆğÖ¹Ê±¼ä ½áÊøÊ±¼ä
extern u8 monitor_addr;
extern u8 gDoType[9];
extern u8 gSetExternDo;

//ÉèÖÃ²ÎÊı
extern u16 BDIAlarmValue;//µç³Ø·Åµç²»Æ½ºâ¶È Ä¬ÈÏÖµ2A
extern u16 HighLoadCurr;      //¸ºÔØµçÁ÷¹ı¸ß
extern u16 LowSOC;            //µç³ØÊ£ÓàÈİÁ¿µÍ
extern u16 Over_ChargeCurrent; //µç³Ø³äµç¹ıÁ÷Öµ
extern u8  BTC_Low;          //µç³Ø×ÜÈİÁ¿¹ıµÍ¸æ¾¯
extern u16 Rec_Vol;//Õ`ûÁ÷Ä£¿éÉèÖÃµçÑ¹

extern u16 gInOwrVLimit;      //ÊäÈëÇ·Ñ¹
extern u16 gInOverVLimit;     //ÊäÈë¹ıÑ¹ 
extern u16 gInOverILimit;		  //ÊäÈëÏŞÁ÷
extern u16 gOutOwrVLimit;     //Êä³öÇ·Ñ¹
extern u16 gOutOverVLimit;    //Êä³ö¹ıÑ¹
extern u16 gOverFLimit;       //ÊäÈëÆµÂÊ¹ı¸ß
extern u16 gOwrFLimit;        //ÊäÈëÆµÂÊ¹ıµÍ
extern u16 ghtemp;            //ÊäÈëÎÂ¶È¹ı¸ß
extern u16 gltemp;            //ÊäÈëÎÂ¶È¹ıµÍ
extern u16 gsleepBattTestPeriod;//µç³Ø²âÊÔÖÜÆÚ
extern u16 gbattDownTime;       //µç³ØÏÂµç¼ÆÊ±
extern u16 gdownV;              //ÏÂµçµçÑ¹
extern u16 gtestV;           //·Åµç²âÊÔµçÑ¹ 
extern u16 gsafedisV;        //´í·å°²È«·ÅµçµçÑ¹
extern u16 gSetStartBRI;     //¾ù³äÆô¶¯µçÁ÷ÂÊ
extern u16 gSetEndBRI;       //¾ù³ä½áÊøµçÁ÷ÂÊ
extern u16 gSetBattC;        //µç³ØÈİÁ¿
extern u16 gstartdelay;      //¾ù³äÆô¶¯ÑÓÊ±      1
extern u16 genddelay;        //¾ù³ä½áÊøÑÓÊ±      
extern u16 gSetfloatV;       // ¸¡³äµçÑ¹
extern u16 gSetequalV;       //¾ù³äµçÑ¹
extern u16 gdisDeep;         //·ÅµçÉî¶È
extern u16 gRateCurr;    //×î´óÊä³öµçÁ÷
extern u16 gAcRateP;          //µ¥Ïà¿Û³ı¹¦ÂÊ
extern u16 gsleepStartDelay;  //ĞİÃßÆğ¶¯ÑÓÊ±
extern u16 gSetBattLimitPerCTrough;   //¹ÈÊ±µç³ØÏŞÁ÷ÏµÊı    0.25
extern u16 gSetBattLimitPerCPeak;     //·åÊ±µç³ØÏŞÁ÷ÏµÊı    0.01
extern u16 gSetBattLimitPerCNormal;   //Æ½Ê±µç³ØÏŞÁ÷ÏµÊı    0.1
extern u16 gSetBattLimitPerCSpike;    //¼â·åÊ±µç³ØÏŞÁ÷ÏµÊı    0.01
extern u16 gSetBattLimitPerC;         //ÆÕÍ¨µç³ØÏŞÁ÷ÏµÊı
extern u16 gPeakShavePowerSpike;      //¼â·å¹¦ÂÊ
extern u16 gPeakShavePowerPeak;       //¸ß·å¹¦ÂÊ
extern u16 gPeakShavePowerNormal;     //Æ½¶Î¹¦ÂÊ
extern u16 gPeakShavePowerTrough;     //µÍ¹È¹¦ÂÊ
extern u16 gAcRateI;                  //¿Õµ÷¶î¶¨µçÁ÷
extern u16 gOcrdiffV;  //¹â·üµçÑ¹²î
extern u16 gtmpFactor16;
extern u16 galarmRecordMax;
extern u16 genergyDateRecordMax;
extern u16 gdisBattRecordMax;
extern u16 gdiverter;
extern u16 goutPutOwrV;
extern u16 gBattDisCap; //10Ah
extern u16 gBattDisSoc  ;//10%

extern u8   gSleepOnoff;       //ĞİÃßÊ¹ÄÜ
extern u8   gtestPeriodEnable; //ÖÜÆÚ²âÊÔÊ¹ÄÜ
extern u8   gAutoBootEnable;   //×Ô¶¯Ê¹ÄÜ
extern u8   gWorkShiftMode;  //´í·åÊ¹ÄÜ
extern u8   gPeakShaveOnoff;  //Ï÷·åÊ¹ÄÜ
extern u8   gbeeEnable;
extern u8   gtmpCompEn;      //ÎÂ¶È²¹³¥Ê¹ÄÜ
extern u8   gsleepTurnPeriod;//Ä£¿éĞİÃßÂÖ»»ÖÜÆÚ
extern u8   gbattDownMod;     //µç³ØÏÂµçÄ£Ê½
extern u8   gtmpFactor;        //ÎÂ¶È²¹³¥ÏµÊı
extern u8   gSinglePhase;    //µ¥Ïà»òÈıÏà 1 µ¥Ïà 0 ÈıÏà
extern u8   gsetEn;
extern u8   gAcPhase;         //±»ÏŞÏàÎ»
extern u8   gsleepLoadRate;   //ĞİÃß¸ºÔØÂÊ
extern u8   gsleepWakeupLoadRate;  //»½ĞÑ¸ºÔØÂÊ
extern u8   gsleepMinCount;   //×îĞ¡Ä£¿éÊı
extern u8   gsleepBattTestTime; //ĞİÃßµç³Ø²âÊÔÊ±¼ä
extern u8   gAutoPeriod;     //×Ô¶¯¾ù³äÖÜÆÚ µ¥Î»Îªs
extern u8   gGetEnergyDay;//³­±íÈÕ
extern u8   gtestPeriod;    //×Ô¶¯²âÊÔÖÜÆÚ µ¥Î»Îªs
extern u8   gequalTimeMax;    //×î³¤¾ù³¤ÑÓÊ±
extern u8   gtestTimeout;      //ÉèÖÃ²âÊ±³¤
extern u8   battGroud;          //µç³Ø×éÊı
//extern ChEnable chenble;
extern u8 gbattTestMod;
extern u8 gbootBattCap;
extern u8 branch[8];

extern u8 EndParaData;              //   ±ê¼Ç²ÎÊı½áÊøÎ»ÖÃ£¬±¾Î»ÖÃ²»Ê¹ÓÃ

extern DateTimeF33 SetTime,paraTimeStamp[4];

extern	u8 onlineCount;

extern DCMParam0 gDcParam0[5];
extern DCMParam1 gDcParam1[5];
extern DCMParam2 gDcParam2[5];
extern DCMParam3 gDcParam3[5];

extern u8 *updatamem;
extern u8 isUpDataTimeOut;
extern u16 gMaxModuleCurr;

extern u16 gy2h;//µç³Ø·ÅµçÏµ¸ßµã
extern u16 gy2l;//µç³Ø·ÅµçÏµµÍµã

extern u32 gx2h;
extern u32 gx2l;

extern u16 gy4h;//µç³Ø·ÅµçÏµ¸ßµã
extern u16 gy4l;//µç³Ø·ÅµçÏµµÍµã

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

//²Ù×÷ 
extern Battery batt[LI_BATTERY_NUM];
extern u8 battID[2];

extern Inverter_t inv;
extern u16 gModbusReg[ MB_BATT_BASE*LI_BATTERY_NUM];
extern u32 MAlarm_TempH;  // Ä£¿é¹ıÎÂ¸æ¾¯
extern u16 invModbusData[60];
extern u16 invDiData[10];
extern SemaphoreHandle_t gBmsTxMutex;
extern volatile u8 gBmsWrBusy;
extern volatile u8 gBmsWrResult;
extern volatile u8 gBmsWrErrCode;

// Æ½Ì¨Ğ´BMS½á¹ûÂë
#define BMS_WR_OK       0
#define BMS_WR_ERR_LOCK 1
#define BMS_WR_ERR_EXC  2
#define BMS_WR_TIMEOUT  3

extern s16 totalBattI;
extern bool synflag;
extern u8 onlineNum;
extern u16 pvSocBattSet;

extern u32 ACsnbuf[30];	//ÕûÁ÷Ä£¿éĞòÁĞºÅ
extern u32 DCsnbuf[30];	//¹â·üÄ£¿éĞòÁĞºÅ
extern u8 gBattWarnFlag;
extern u8 gInvWarnFlag;



#endif
