#ifndef GLOBAL_H_
#define GLOBAL_H_

#include <FreeRTOS.h>
#include <stdio.h>
#include "stdbool.h"
#include <task.h>
#include <string.h>
#include "ringbuffer_ex.h"
#include "../app/tboxcan/BJEV_B60VS_TCANFD_SBOX_CANFD_V3.5_20250123.h"


#define DEBUG_UART (5U)
#define SCM_UART (0U)
#define BLUETOOTH_UART (1U)
#define GPS_UART (3U)

#define GPS_BUFFER_LEN  50
#define SCM_BUFFER_LEN   2048
#define BT_BUFFER_LEN   600
#define MSD_BUFFER_LEN   350
#define S_MSG_BUFFER_LEN   350
#define SMS_BUFFER_LEN   350
#define MCU_MID_CFG 0x0100
#define MCU_MID_UDS 0x0200

#define ECU_NODE_ID_CGW         0x433   /* 500ms*/  //ï¿½ë¼¯ï¿½ï¿½ï¿½Æ¶ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½Ü³ï¿½Ê§È¥Í¨Ñ¶
#define ECU_NODE_ID_ACU         0x021   /*  10ms*/  //ï¿½ï¿½ï¿½ï¿½ï¿½Ò¿ï¿½ï¿½ï¿½ï¿½ï¿½Ê§È¥Í¨Ñ¶
#define ECU_NODE_ID_ICC         0x509   /* 500ms*/  //ï¿½ï¿½ï¿½ï¿½Ï¢ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½Ê§È¥Í¨Ñ¶
#define ECU_NODE_ID_TBOX        0x62F   /*1000ms*/  //TIME

#define UDSAPPBUFSIZ  4096

#define ECALL_CRASH     0x01
#define ECALL_SOS_KEY   0x02

#define BOOT_MAJOR_VER "BOOT V0.00"
// #define BOOT_MINOR_VER "V20250430_1"
#define MINOR_VER "V20251217_3"
#define DBC_VER   "BJEV_B60VS_TCANFD_SBOX_CANFD_V3.5_20250123"

typedef enum
{
    ECU_NODE_ID_CGW1 = 0,
    // ECU_NODE_ID_ACU1,
//     ECU_NODE_ID_ICC1,
    ECU_NODE_ID_TBOX1,
} ECU_NODE_ID_INDEX;

#define ECU_NODE_ID_MAX 2

typedef enum
{
	MODULE_LOST_ID_BT = 0,
	MODULE_LOST_ID_TT,
	MODULE_LOST_ID_GPS,
	MODULE_LOST_ID_MAX,
} MODULE_ID_INDEX;
typedef struct
{
    unsigned id;
    unsigned istmo; //0:init,1:normal,2:timeout
    unsigned tmotime;
    uint64_t rcvtime;
    int fltcnt;
} module_lose_t;
#define S_VER     "B60VS V0.00"
#define H_VER     "X24010 S0.1"
#define ECU_SVER  " S100.002"   //Byte#0: Space~{#(~}0x20~{#)~}
#define ECU_HVER  "     H001"   //Byte#0~{!*~}Byte#4~{#:~}Space~{#(~}0x20~{#)~}
//#define BOOT_VER  "00.00.01"
//#define DBC_VER   "CANFD_V1.2.1_20240831.dbc"
#define CANCNTTEST

#define MAIN_POWER_FAILURE 5000

extern bool muxorcar_select;

extern void dbg_uart_printf(void *fmt, ...);
extern void ble_uart_printf(void *fmt, ...);
extern void m_log(void *fmt, ...);
extern void ShellPrintf (uint8_t cmdSource,uint32_t instance,const char *buf, int len);
extern void sys_sleep_ms(uint32_t ms);
extern bool gEnginnerModeFlag;
extern uint8_t sbox_cmgs_state;
/* printf task level */
enum
{
    PRINT_LEVEL_NON = 0,
    PRINT_LEVEL_LOG,
    PRINT_LEVEL_DEBUG
};
#define CONFIG_PRINT_LEVEL PRINT_LEVEL_LOG
#define m_printf dbg_uart_printf
#define ble_printf ble_uart_printf
//#define Debug_Printf(level, x...)    do { if ((level) <= CONFIG_PRINT_LEVEL) {m_printf(x);m_log(x);} } while (0)
//#define Debug_Printf(level, x...)    do { if ((level) <= CONFIG_PRINT_LEVEL) {m_printf(x);} } while (0)
#define Debug_Printf(level, x...)             \
	do {                                      \
		if ((level) <= CONFIG_PRINT_LEVEL) {  \
			if(gEnginnerModeFlag == 0) {      \
				m_printf(x);}                 \
			else {ble_printf(x);}             \
		}                                     \
	} while (0)


typedef struct uds_pack
{
    int uds_recv_len;
    uint32_t docan_msgId;
    uint8_t* docan_data;//Ö¸ï¿½ï¿½
}__attribute__((packed, aligned(1)))uds_pack_t;


extern int spiflash_disk_read(unsigned char*buff, uint32_t sector, unsigned int count);
extern int spiflash_disk_write(const unsigned char*buff, uint32_t sector, unsigned int count);

extern int InitQueue(void);
void InitSemaphore(void);
extern void set_XTAL_32k(void);
extern void InitHSM(void);
extern void board_basic_init(void);

extern void Shell_Task(void* pvParameters);
extern void Ble_Task(void* pvParameters);
extern void GNSS_Task(void* pvParameters);
extern void SCM300B_Task(void* pvParameters);
extern void PM_Task(void* pvParameters);
extern void CANFD_Task(void* pvParameters);
extern void CAN_NM_task(void* pvParameters);
extern void ECALL_Task(void* pvParameters);
extern void UDS_Task(void* pvParameters);
extern void hse_init();
extern void hse_demo();
extern void HseRand();
extern void can_busoff(void* pvParameters);
extern void mainLoopTask(void* pvParameters);
extern void lwip_Task(void* pvParameters);
extern void sms_reg_Task(void* pvParameters);
typedef enum
{
    CALL = 0,
    ANSWER,
    HUNG, 
    SMS,
    ECALL,        //~{WT6/~}ECALL
	MANUALECACLL, //~{JV6/~}ECALL~{#,~}SOS~{04<|4%7"~}
	AUTOECALL,    //~{WT6/~}ECALL~{#,~}TCAN~{4%7"~}
	REVICE_SMS,
    AT_BT_MSG_MAX,
} AT_BT_MSG;
typedef enum
{
    NORAML_SMS = 0,
    BIG_SMS,
    BIG_SMS_MSG_MAX,
} SMS_TYPE;
typedef struct {
    
    uint8_t type;
    uint8_t len;
    uint8_t data[10];
} msg_heard;

typedef struct {
    
    SMS_TYPE type;
    uint8_t phnoe_number[20];
    uint8_t time[20];
    uint8_t data[100];
} SMS_HEARD;

typedef struct {
	uint32_t TBOX_GPS_Latitude;
	uint16_t TBOX_GPS_Altitude;
	uint32_t TBOX_GPS_Longitude;
	uint8_t TBOX_GPS_Battery;
	uint8_t TBOX_GPS_AirbagStatus;
	uint8_t TBOX_GPS_CallStatus;
}TBOX_CURRENT_GPS_t;

typedef enum
{
    GNSS_ANT_STATUS_OK = 0,
    GNSS_ANT_STATUS_SHORT,
    GNSS_ANT_STATUS_OPEN,
    GNSS_ANT_STATUS_UNKNOW
}GNSS_ANT_STATUS;

typedef enum
{
    TT_ANT_STATUS_SHORT = 0,
    TT_ANT_STATUS_OPEN,
    TT_ANT_STATUS_OK,
    TT_ANT_STATUS_UNKNOW
}TT_ANT_STATUS;

typedef enum
{
    MIC_STATUS_ERROR = 0,
    MIC_STATUS_OK
}MIC_STATUS;

typedef enum
{
    VIN_STATUS_ERROR = 0,
    VIN_STATUS_OK
}VIN_STATUS;

typedef enum
{
    VIN_POWER_STATUS_NORMAL = 0,
	VIN_POWER_STATUS_HIGH_LV1,
	VIN_POWER_STATUS_HIGH_LV2,
	VIN_POWER_STATUS_LOW_LV1,
	VIN_POWER_STATUS_LOW_LV2,
	VIN_POWER_STATUS_LV2
}VIN_POWER_STATUS;

typedef enum
{
    SOS_1_PRESS = 0,
    SOS_2_PRESS,
    SOS_1_2_PRESS
}SOS_STATUS;

typedef enum
{
    BAK_NORMAL = 0,
    BAK_SHORT,//~{T]2;V'3V~}
    BAK_OPEN
}BAT_STATUS;


typedef struct
{
    uint32_t latitude;                        //~{N36H~}
    uint32_t longitude;
    uint32_t altitude;
    uint32_t ldtTYear;
    uint32_t ldtTMonth;
    uint32_t ldtTDay;
    uint32_t ldtTHour;
    uint32_t ldtTMinute;
    uint32_t ldtTSencond;
    bool     posCanBeTrusted;                 //~{6(N;JG7qSPP'~}
//    bool     carLocatorStatUploadEn;
    bool     marsCoordinates;                 //~{Wx1jO5#(4s5X~}&~{;pPG#)~}
}Postion_Info_t;

typedef struct
{
    uint32_t latitude;
    uint32_t longitude; 
    uint32_t altitude;
    uint32_t vehicleType;
    uint32_t fuelType;
    uint32_t direction;
    uint32_t numberOfPassengers;
    uint32_t Rec_latitude;
    uint32_t Rec_longitude;
    uint32_t Rec_altitude;
    uint32_t speed;
    char     vin[17];
    bool     Rec_posCanBeTrusted;
    bool     Rec_carLocatorStatUploadEn;
    bool     Rec_marsCoordinates;
    bool     speedValidity;
    bool     automaticActivation;
    bool     testCall;
    bool     posCanBeTrusted;
    bool     carLocatorStatUploadEn;
    bool     marsCoordinates;
}STCM_MSD_Info_Reeq;

typedef struct
{
    uint8_t  CarModSts1;
    uint8_t  CarModSubtypWdCarModSubtyp;
    uint8_t  EgyLvlElecMai;
    uint8_t  EgyLvlElecSubtyp;
    uint8_t  FltEgyCnsWdSts;
    uint8_t  PwrLvlElecMai;
    uint8_t  PwrLvlElecSubtyp;
    uint8_t  UsgModSts;
    uint8_t  DoorDrvrSts;
    bool     KeyScanActv;
}VehMod_State_t;

typedef struct
{
    uint32_t  MsgTotal;                 //ï¿½ï¿½Ç°ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½
    uint32_t  MSDTotal;                 //MSDï¿½ï¿½ï¿½ï¿½ï¿½ï¿½Öµ
    uint32_t  CallTimeThreshold;        //Í¨ï¿½ï¿½ï¿½ï¿½Ê±ï¿½ï¿½ï¿½ï¿½Öµ
    uint32_t  TodayCallTimeThreshold;   //ï¿½ï¿½ï¿½ï¿½Í¨ï¿½ï¿½Ê±ï¿½ï¿½ï¿½ï¿½Öµ
    uint32_t  CurretnCallTime;          //ï¿½ï¿½Ç°Í¨ï¿½ï¿½ï¿½ï¿½Ê±ï¿½ï¿½
    uint32_t  CurretnMsgThreshold;      //ï¿½ï¿½Ç°ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½
    uint32_t  MsgTotalThreshold;        //ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½Öµ
    uint32_t  MsdThreshold;             //MSDï¿½ï¿½ï¿½ï¿½ï¿½ï¿½Öµ
    uint32_t  CurrenMsdCnt;             //ï¿½ï¿½Ç°MSDï¿½ï¿½ï¿½ï¿½ï¿½ï¿½
    uint32_t  CustomMsgThreshold;       //ï¿½Í»ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½Öµ
    uint32_t  CurrentCustomMsgCnt;      //ï¿½ï¿½Ç°ï¿½Í»ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½
}Msg_Config_t;

typedef struct
{
	uint8_t ActiveType;
	uint8_t TspACtiveFlag;
	uint8_t SimACtiveFlag;
}Active_Type_t;

typedef struct
{
	uint8_t BtMacReq;
	uint8_t VinAndIccid;
	uint8_t PlatformNumValid;
	uint8_t PlatformNum[20];
}Config_Query_t;

typedef struct
{
	uint32_t Speed;
	uint32_t SpeedValid;
}Vehicle_Speed_t;

typedef struct
{
	uint8_t  MsdValid;
	uint8_t  EcallnumValid;
	uint8_t  MsdVersion;
	uint8_t  MessageID;
	uint8_t  AutomaticActivation;
	uint8_t  TestCall;
	uint8_t  PositionCanBeTrustd;
	uint32_t TimeStamp;
	uint32_t PositionLatitude;
	uint32_t PositionLongitude;
	uint8_t  VehicleDirection;
	uint8_t  ImpactPosition;
	uint8_t  GpsValid;
	uint16_t VehicleSpeed;
	uint8_t  VehicleCrashed;
	uint8_t  EcallPhone[11];
}Msd_Info_t;

typedef struct
{
	uint8_t EcallDefaultNumValid;
	uint8_t EcallDefaultNum[11];
}Ecall_Default_t;

typedef struct
{
	uint8_t SimNumValid;
	uint8_t SimNum[11];
}Sim_Number_t;

/* BeiQi DBC */
typedef struct {
	uint16_t WCBS_ESP5_N_VehicleSpeed; /* scaling 0.1, offset 0.0, units km/h  */
}WCBS_ESP_5_t;

typedef struct {
	uint8_t CgwTNmSrcNodeId; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CgwTNmRepMesReq; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CgwTNmCoorSleepRdy; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CgwTNmActWake; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CgwTNmPartNetInfo; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CGWT_NM_SubnetSleep; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CGWT_SubnetWakeUpDmd_HCANFD; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CGWT_SubnetWakeUpDmd_BCAN; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CGWT_SubnetWakeUpDmd_ICAN; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CGWT_SubnetWakeUpDmd_ACANFD; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CGWT_SubnetWakeUpDmd_TCANFD; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CGWT_SubnetWakeUpDmd_IDOMCANFD; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CGWT_SubnetWakeUpDmd_PCANFD; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CGWT_SubnetWakeUpDmdVld; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CGWT_ACchargingFlg; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CGWT_SentryModFlg; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CgwTNmWUS; /* scaling 1.0, offset 0.0, units none  */
	uint8_t CgwTNmSts; /* scaling 1.0, offset 0.0, units none  */
}CGW_T_NM_t;

typedef struct {
	uint8_t TBOX3_Cmd_EHCMute; /* scaling 1.0, offset 0.0, units none  */
}TBOX_3_t;

typedef struct {
	uint8_t TboxNmSrcNodeId; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TboxNmRepMesReq; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TboxNmCoorSleepRdy; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TboxNmActWake; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TboxNmPartNetInfo; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TboxNmWUS; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TboxNmSts; /* scaling 1.0, offset 0.0, units none  */
}TBOX_NM_t;

typedef struct {
	uint8_t TBOX_CrtTi_Day; /* scaling 1.0, offset 1.0, units day  */
	uint8_t TBOX_CrtTi_Hr; /* scaling 1.0, offset 0.0, units hour  */
	uint8_t TBOX_CrtTi_Mins; /* scaling 1.0, offset 0.0, units mintue  */
	uint16_t TBOX_CrtTi_Yr; /* scaling 1.0, offset 2015.0, units year  */
	uint8_t TBOX_CrtTi_Mth; /* scaling 1.0, offset 1.0, units month  */
	uint8_t TBOX_CrtTi_Sec; /* scaling 1.0, offset 0.0, units second  */
}TBOX_TIME_t;

typedef struct {
	uint8_t TBOX_MSD_EcallType; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TBOX_MSD_AirbagStatus; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TBOX_MSD_GpsValidFlag; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TBOX_MSD_Battery; /* scaling 1.0, offset 0.0, units none  */
	uint64_t TBOX_MSD_AccidentTriggerTime; /* scaling 1.0, offset 0.0, units none  */
	uint32_t TBOX_MSD_AccidentLongitude; /* scaling 1.0, offset 0.0, units none  */
	uint64_t TBOX_MSD_GpsTime; /* scaling 1.0, offset 0.0, units none  */
	uint32_t TBOX_MSD_AccidentLatitude; /* scaling 1.0, offset 0.0, units none  */
	uint16_t TBOX_MSD_VehicleSpeed; /* scaling 0.1, offset 0.0, units km/h  */
	uint16_t TBOX_MSD_AccidentAltitude; /* scaling 0.1, offset 0.0, units m  */
}TBOX_ECALL_t;

typedef struct {
	uint32_t TBOX_GPS_Latitude; /* scaling 1.0, offset 0.0, units ï¿½ï¿½  */
	uint16_t TBOX_GPS_Altitude; /* scaling 0.1, offset 0.0, units m  */
	uint32_t TBOX_GPS_Longitude; /* scaling 1.0, offset 0.0, units ï¿½ï¿½  */
	uint8_t TBOX_GPS_Battery; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TBOX_GPS_AirbagStatus; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TBOX_GPS_Valid_Flag; /* scaling 1.0, offset 0.0, units none  */
	uint8_t TBOX_GPS_CallStatus; /* scaling 1.0, offset 0.0, units none  */
}TBOX_GPS_t;

typedef struct {
	uint8_t SBOX_MSDRES_EcallStatus; /* scaling 1.0, offset 0.0, units none  */
}SBOX_ECALLSTATE_t;

typedef struct {
	uint8_t SboxNmSrcNodeId; /* scaling 1.0, offset 0.0, units none  */
	uint8_t SboxNmRepMesReq; /* scaling 1.0, offset 0.0, units none  */
	uint8_t SboxNmCoorSleepRdy; /* scaling 1.0, offset 0.0, units none  */
	uint8_t SboxNmActWake; /* scaling 1.0, offset 0.0, units none  */
	uint8_t SboxNmPartNetInfo; /* scaling 1.0, offset 0.0, units none  */
	uint8_t SboxNmWUS; /* scaling 1.0, offset 0.0, units none  */
	uint8_t SboxNmSts; /* scaling 1.0, offset 0.0, units none  */
}SBOX_NM_t;
/* BeiQi DBC */

typedef struct 
{
	/* BEIQI */
	WCBS_ESP_5_t WcbsEsp;
	CGW_T_NM_t   CgwNm;
	TBOX_3_t     Tbox3;
	TBOX_NM_t    TboxNm;
	TBOX_TIME_t  TboxTime;
	TBOX_ECALL_t TboxEcall;
	TBOX_GPS_t   TboxGps;
	SBOX_ECALLSTATE_t SboxEcallState;
	SBOX_NM_t    SboxNm;

	/* JETOUR */
    Postion_Info_t        Postion;
    uint8_t               BtConnect;
    Msg_Config_t          MsgConfig;
    Active_Type_t         ActiveStatus;
    Config_Query_t        ConfigQuery;
    uint8_t               PRNDGearAct;
    Vehicle_Speed_t       VehicleSpeed;
    uint8_t               CrashOutputSts;
    Msd_Info_t            MsdInfo;
    Ecall_Default_t       EcallDefaultInfo;
    Sim_Number_t          SimInfo;

    VehMod_State_t        actv;
    char                 vin_info_Req[17];
    char                 bluetooth_key[16];
    int                  sms_margin_status;
    //uint32_t            wraning_info_Req;
}DBC_DATA;

/* warning type */
/* use by msd  */
enum
{
    WARNING_DEFAULT = 0,     
    WARNING_CO2WARNFORTELM,   //~{6~Qu;/L<E(6H1(>/~}  1
    WARNING_HVBATTLIMNINDCN,  //~{8_Q95g3XHHJ'?X~}    2
    WARNING_TRAILING,         //~{MO351(>/~}          3
    WARNING_BESTOLEN,         //~{7@5A1(>/~}          4
    WARNING_AUTOCALL,         //~{WT6/~}CALL          5
    WARNING_MANUAL,           //~{JV6/~}CALL          6
    
    OK_MSDISRECV,            //~{0KCkDZJU5=~}MSD       7
    ERROR_MSDNOTRECV ,      //~{0KCkDZN4JU5=~}MSD     8
      
    CLEAR_ARR,              //~{Ge?UJ}Wi~}            9
};

typedef struct 
{
    uint8_t type;
    uint8_t phone[20];
    uint8_t time[16];
    uint8_t pack_num;
    uint8_t data[300];
}BT_MAIL;

typedef struct 
{
    STCM_MSD_Info_Reeq  msd;
    uint8_t             wraning_info_Req;
}MsdEvent_Warning;

typedef struct CONFIG_MANAGE
{
    uint8_t msd_total;       //~{H+Dj6LPEW\J}~}
    uint8_t msd_leave;       //~{J#S`6LPEJ}cPV5~}
    uint8_t platform_state;  //~{F=L(W"2aW4L,~}
}CONFIG_MANAGE_t;
typedef struct
{
  unsigned int Co2WarnForTelm_CNT;
  unsigned int HvBattLimnIndcn_CNT;
  unsigned int Trailing_CNT;     
  unsigned int Stolen_CNT;    
  unsigned int AUTOCALL_CNT;
  unsigned int MANUAL_CNT;

  char uicc_num[20];
} ECALL_INFO_T;

typedef struct UDS_DATA_T
{
  uint8_t data[128];
  uint16_t len;
}UDS_DATA_T;

typedef enum
{
    uds_cansig_Off = 0,
    uds_cansig_Acc,
    uds_cansig_Run_on,
    uds_cansig_Crank_Pending,
    uds_cansig_Crank,
    uds_cansig_Crank_Off,
}BDC_CAPE_1;

typedef enum UDS_ERROR_CODE
{
    UDS_INVALID_PARA = (MCU_MID_UDS << 16) | 0x01,
    UDS_STATUS_INVALID,
    UDS_PARA_OVERFLOW,
    UDS_CHECK_TABLE_FAILED,
} UDS_ERROR_CODE;

typedef enum
{
	SBOX_ST_GPSANT = 0,        //ok
	SBOX_ST_SIM,               //SIM~{?(<l2b~}
	SBOX_ST_BTMODULE,
	SBOX_ST_TTMODULE,
	SBOX_ST_GPSMODULE,
	SBOX_ST_TTANT,             //ok
	SBOX_ST_BAT,               //~{5g3XW4L,~}  ok
	SBOX_ST_VIN,               //~{Vw5gW4L,~}  ok
	SBOX_ST_SIMACTION,         //SIM~{?(<$;n~}
	SBOX_ST_TSPACTION,
	SBOX_ST_TTNETWORK,         //~{N@PGMxBgW4L,~}  ok
	SBOX_ST_TTSIGNAL,          //~{N@PGPE:EG?6H~}  ok
	SBOX_ST_BATTEMP,           //~{5g3XNB6H~}      ok
	SBOX_ST_BTCONNECT,         //~{@6Q@A,=SW4L,~}  ok
	SBOX_ST_TTREGTIME,         //~{LlM(1>4NW"MxJ13$~}  ok 2~{7VVSN4W"2a#,TrJ'0\~}
	SBOX_ST_RUNTIME,           //ok
	SBOX_ST_WORK,              //SBOX~{9$WwW4L,~} ok 2~{7VVSN4W"2a#,TrJ'0\~}
	SBOX_ST_MAX,
}SBOX_ST;

typedef enum
{
	NOT_UPGRADE = 0,        //Î´Éý¼¶
    Unknown_reason = 1,    //Î´ÖªÔ­ÒòÖÐ¶ÏÉý¼¶
    Pack_checkerror,       //°üÐ£ÑéÊ§°Ü
    APPdownload_fail,       //appÎÄ¼þÏÂÔØÊ§°Ü
    Driverdownload_fail,    //bootÎÄ¼þÏÂÔØÊ§°Ü
    btdownload_fail,        //À¶ÑÀÎÄ¼þÏÂÔØÊ§°Ü
	ttdownload_fail,        //ttÎÄ¼þÏÂÔØÊ§°Ü
    writeapp_destroy,        //Ð´Èëapp±»ÆÆ»µ
    check_36bootfile_error,        //¼ì²é36´«ÊäµÄÎÄ¼þÓëÍâ²¿flash²»Æ¥Åä
    check_36appfile_error,        //¼ì²é36´«ÊäµÄÎÄ¼þÓëÍâ²¿flash²»Æ¥Åäs
	check_36btfile_error,        //¼ì²é36´«ÊäµÄÎÄ¼þÓëÍâ²¿flash²»Æ¥Åä
	check_36ttfile_error,        //¼ì²é36´«ÊäµÄÎÄ¼þÓëÍâ²¿flash²»Æ¥Åä
}Upgrade_Fail_Event;

typedef struct {
  uint32_t reflash; /*workflash check*/
  uint32_t StayInBoot;
  uint32_t invaliddata;
  uint32_t endflash; /*workflash check*/
} Boot_Info;

typedef enum
{
	TO_SCM = 0,
	TO_BT,
    TO_ETH,
	TO_ETH2,
}DATA_FLOW_DIRECTION_t;
typedef enum
{
	ECALL_ST_INIT = 0,     //ï¿½ï¿½Ê¼Ì¬
//    ECALL_ST_BTCONNECT,    //ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½
	ECALL_ST_BTCONNECTING, //ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½
	ECALL_ST_BTDISCONNECT, //ï¿½ï¿½ï¿½ï¿½Î´ï¿½ï¿½ï¿½ï¿½
	ECALL_ST_CFUN1,        //ï¿½ï¿½Ê¼×¢ï¿½ï¿½
	ECALL_ST_REGISTER,     //ï¿½ï¿½×¢ï¿½ï¿½
	ECALL_ST_REGISTERING,  //×¢ï¿½ï¿½ï¿½ï¿½
	ECALL_ST_NOTREGISTER,  //Î´×¢ï¿½ï¿½
	ECALL_ST_REGISTERFAIL,  //×¢ï¿½ï¿½Ê§ï¿½ï¿½
	ECALL_ST_END, //±¾ÂÖECALL´¥·¢½áÊø£¬²»¹Ø×¢Í¨»°ÊÇ·ñÕý³£
	ECALL_ST_FAILD,
	ECALL_ST_OK   //±¾ÂÖECALL³É¹¦ºô³ö
} AUTO_ECALL_STATE_t;   //ï¿½ï¿½ï¿½ï¿½ï¿½Ô¶ï¿½ecallï¿½ï¿½ï¿½ï¿½×´Ì¬ï¿½ï¿½×ª

typedef enum
{
	ECALL_ST_INTI0 = 0,     //ï¿½ï¿½Ê¼Ì¬
	ECALL_ST_DIALING,       //ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½
	ECALL_ST_RING,          //ï¿½ï¿½ï¿½ï¿½
	ECALL_ST_LINE,          //Í¨ï¿½ï¿½ï¿½ï¿½
	ECALL_ST_HANGUP,        //ï¿½Ò¶ï¿½
	ECALL_ST_NOSIGN,        //ï¿½ï¿½ï¿½Åºï¿½
	ECALL_ST_NOREG,         //Î´×¢ï¿½ï¿½
}ECALL_STATE_t;

typedef enum
{
	CALL_ST_INIT = 1,        //ï¿½ï¿½Ê¼Ì¬
	CALL_ST_ORIG = 2,        //ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½
	CALL_ST_VOICEFORMAT = 3, //ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½
	CALL_ST_CONN = 0,        //Í¨ï¿½ï¿½ï¿½ï¿½
	CALL_ST_CEND = 6,        //ï¿½ï¿½ï¿½Ð¹Ò¶ï¿½
} CALL_STATE_t;

typedef enum
{
	MSD_ST_INIT = 0,
	MSD_ST_OK,             //ï¿½ï¿½ï¿½Í³É¹ï¿½
	MSD_ST_ERROR,          //ï¿½ï¿½ï¿½ï¿½Ê§ï¿½ï¿½
	MSD_ST_NOSIGN,         //ï¿½ï¿½ï¿½Åºï¿½
	MSD_ST_NOREG,          //Î´×¢ï¿½ï¿½
	MSD_ST_NOMESSAGE,      //ï¿½ï¿½ï¿½Å²ï¿½ï¿½ï¿½
}MSD_STATE_t;

typedef enum
{
	TT_MOUDLE_ST_INIT = 0,       //ï¿½ï¿½Í¨Ä£ï¿½ï¿½ï¿½Ê¼Ì?
	TT_MOUDLE_ST_INITING,        //ï¿½ï¿½Í¨Ä£ï¿½ï¿½ï¿½Ê¼ï¿½ï¿½ï¿½ï¿?
	TT_MOUDLE_ST_OK,             //ï¿½ï¿½Í¨Ä£ï¿½ï¿½ï¿½Ê¼ï¿½ï¿½ï¿½ï¿?--ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½É¹ï¿½
	TT_MOUDLE_ST_RESTING,        //ï¿½ï¿½Í¨Ä£ï¿½é¸´Î»ï¿½ï¿½
	TT_MOUDLE_ST_OK_CFUN,        //ï¿½ï¿½Í¨Ä£ï¿½ï¿½ï¿½Ê¼ï¿½ï¿½ï¿½ê£?ï¿½ï¿½ï¿½Ñ·ï¿½ï¿½ï¿½CFUN=1
}TT_MOUDLE_STATE_t;

//µ¥¡¢Ë«tcpÇÐ»»
#define SINGLE_LINK_FLAG 0

#endif /* GLOBAL_H_ */
