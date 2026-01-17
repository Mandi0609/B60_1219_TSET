#include "can_mgr.h"
#include "candbc_set.h"
#include "../midware/flash/flash.h"
#include "semphr.h"
#include "../interface/canfd/canfd_interface.h"
#include "../app/tboxcan/can_nm_autosar.h"
#include "../midware/can/can.h"
#include "../midware/adc/adc.h"
#include "global.h"
//#include "CANFD_V1.2.1_20240831.h"
#include "BJEV_B60VS_TCANFD_SBOX_CANFD_V3.5_20250123.h"
#include "../midware/pm/power.h"
#include "../midware/rtc/rtc.h"
#include "../midware/cfg/cfg_api.h"
#include "../midware/cfg/cfg_para.h"



/*
*用于电压管理的参数
*/
#define VOL_MIN 6000
#define VOL_MAX 28000
#define VOL_RIGHT1 8000
#define VOL_RIGHT2 16000
void can_send_scan_once();

/*
*用于发送周期报文的列表
*/
typedef int32_t (*can_send_cb_f)(void);
typedef PREPACK struct
{
    uint32_t can_id;
    uint8_t  dlc;
    can_send_cb_f fun;
}POSTPACK CAN_SEND_STRUCT;

static CAN_SEND_STRUCT can_send_list[] = {
//    {0x5AB, 32, Set_SBox_CANID_0x5AB},
    {0x5C3, 32, Set_SBox_CANID_0x5C3},
//	{0x54C, 32, Set_SBox_CANID_Test},
};


/*
*用于存储解析过后的can数据
*/
__attribute__ ((section(".my_data")))DBC_DATA  dbcdata;            //信号解析后的值（ MSD 解析后的值存在 msdevent_waning[0] 中）
__attribute__ ((section(".my_data1")))MsdEvent_Warning    msdevent_waning[1];
__attribute__ ((section(".my_data1")))uint8_t             wraning_info_Req;
__attribute__ ((section(".my_data1")))uint8_t             old_wraning_info_Req;
__attribute__ ((section(".my_data1")))Postion_Info_t      last_pos;


/*
*用于表示can的状态
*/
extern char unsigned __send_stat[MAX_PORT];  //can状态
extern int CAN_status;
extern int nm_can_state_get(unsigned port);
bool   can_is_ok = true;           //电压异常时，通过该标志禁止发送can， true--->正常发送， false--->不发送


/*
*用于报文计数变量
*/
#ifdef CANCNTTEST
__attribute__ ((section(".my_data1"))) int cannum = 0;                //can报文接收计数
__attribute__ ((section(".my_data1"))) int can62f = 0, can061 = 0, \
		can311 = 0, can433 = 0, can445 = 0, can5c5 = 0, \
		can628 = 0;
#endif


/*
*用于sos按键状态触发变量
*/
int    can_handle_flage=0;
//bool   isSos = false;          //Sos 事件，初始置 true ，模拟上电就接收到该事件触发
//bool   isSrs = false;
extern xSemaphoreHandle SOS_Trigger, SRS_Trigger, NOT_VIN_SLEEP_SEM;


/*
*用于警告报警报文接收判断有效性变量
*/
#define MSD_TIME_PERIOD 8 //Sos触发等待发送时长
bool   setwarning_flag = false;
bool   warning_flag = false;       //判断是否触发警告， true--->触发， false--->默认状态，不触发
static int warning_cnt = 0;        //警告累加计数
static int default_cnt = 0;        //警告默认值（0）累加计数
static int last_value = 0;         //上次的值，用作3次连续接收，确定警告有效
static int last_trigger_value = 0; //上次触发的值，用作多个有效警告出现
//static uint32_t last_can_time = 0; //上一条can报文时间戳


/*
*队列的使用
*/
extern xQueueHandle que_dbc_to_ecall, que_ecall_to_dbc, can_que_to_uds, que_to_SCM,can_que_to_dbc, can_que_to_bus, que_to_ECALL;
xSemaphoreHandle can_sem_que_max_t;


/*
*用于休眠操作
*/
extern void  close_at_mode();
extern void  save_sms_in_flash();
extern void  save_msd_n1n2_in_flash();
extern Param_Info PamBuffer;
extern void POWER_close_mode();


/*
*用于其它信息
*/
//#define TX_PADDING_VAL (0xA5)
#define DV_TEST    0  //DV实验
#define QUE_PRINTF 0
#define DBC_PRINTF 1
#define CANCOUNT   1
static bool         is_once_send = true;   //是否为第一次发送， MSD消息只发送一次
bool                 once_time_sync = true;  //第一次上电使用时间同步标志
uint8_t                 SET_VINVOL_PRINTF = 0;            //shell设置电压打印标志

static uint16_t tmpid2;
static bool         time_8s_flag = false;  //Sos 事件触发后，8秒计时器标志，true--->8秒到了，  false--->8秒未到
bool                 use_0x3B0_time_sync = true; //使用 0x3B0 中的GNSS报文进行时间同步, true--->0x3B0, flase--->GNSS;
//bool                update_to_close_can = false; //升级时关闭广播报文，防止刷写过慢（贼慢）
static bool         can_is_sleep = false;       //8秒未收到can报文时，true--->休眠， false--->正常
//static bool         can_flag = false;               //can休眠标志，true-->休眠标志,false--->不休眠标志
int                 SET_SLEEP = 0;                    //shell设置休眠标志
int                 SatelliteSMS_Threshold = 3;  //短信剩余阈值,默认3
extern              can_nm_autosar_t can_nm_autosar;
extern              bool NM_CAN_FLAG;
#define             CanSendStatusCheck()  (!get_can_busoff_flag(0) && UDS_GetCANTxStatus() && (can_is_ok == true)) //\*get_can_nm_autosar_state_nm_state() != 1 *\

extern  bool        EcuResetFlag;
static int can061lasttime = 0;
uint8_t StayInBattery = 0;
extern uint8_t gReturnEcallToApp;

TBOX_CURRENT_GPS_t tbox_gps;


/*
*flash 操作
*/
extern int WriteIntWorkFlash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);


extern int update_current_dbcdata(rawcan_t arg1);
extern void cancb_ecu_lose(unsigned id, uint64_t time64);
extern void ecu_id_tmo_chk(uint64_t time64);

void sleep_save_func()
{
  save_sms_in_flash();
  close_at_mode();
  save_msd_n1n2_in_flash();
}

uint16_t get_tmpid2_val()
{
  return tmpid2;
}

uint16_t set_tmpid2_val(int data)
{
    tmpid2 = data;
    return tmpid2;
}



/*****************************************************************************
 *Function   :package_cycle
 *Description:周期报文组包成dbc文件结构
 *Notes      :
 * @param[in]            num  组包列表序号
 * @return              none
 ****************************************************************************/
void package_cycle(int num)
{
    if(num > 0)
        return;

	uint8_t data[64] = {0};
	uint8_t dlc = can_send_list[num].dlc;

	if (can_send_list[num].fun != NULL)
	{
		can_send_list[num].fun();
	}

	//dbc来了记得把注释打开哈
	if(pack_message(can_send_list[num].can_id, data, &dlc) < 0)
	{
		Debug_Printf(PRINT_LEVEL_LOG, "pack can message failed, can id is 0x%04lx\r\n", can_send_list[num].can_id);
	}
	else
	{
	  CAN_dbc_data_t cansenddata = {0};
	  cansenddata.len = dlc;
	  cansenddata.isCANFDFrame = 1;
	  cansenddata.id = can_send_list[num].can_id;
	  memcpy(cansenddata.data, data, dlc);
//	  cansenddata.data[0] = 0x01;
	  xQueueSend(can_que_to_bus, &cansenddata, 1);
	}
}

extern uint32_t UDS_GetCANTxStatus(void);
void can_send_scan_once()
{
    package_cycle(0);
//    package_cycle(1);
//    package_cycle(2);
}
/*****************************************************************************
 *Function   :can_send_scan_handler
 *Description:can 周期发送函数
 *Notes      :
 * @param[in]           can?周期发送广播报文函数
 * @return              none
 *****************************************************************************/
void can_send_scan_handler(TimerHandle_t pxTimer)
{
//	static uint8_t cnt = 0;

//	if(CanSendStatusCheck())
//    {
//		if(cnt == 1)
//		{
//			package_cycle(0);
//		}
//        package_cycle(1);
//    }
//    cnt++;
//    if(cnt > 1)
//    {
//    	cnt = 0;
//    }

    if(EcuResetFlag)
    {
        EcuResetFlag = false;
        sys_reset();
    }
}

void can_send_once_handler(TimerHandle_t pxTimer)
{
//	package_cycle(0);
}

/*****************************************************************************
 *Function   :cancb_CANDBC
 *Description:根据原始can报文，参考dbc文件解包，生成对应的信号值
 *Notes      :
 * @param[in]           rawcan_t 类型的参
                        uint32_t msid;
                        uint32_t size;
                        uint32_t time;
                        uint8_t  data[64];
 * @return              none
 *****************************************************************************/
static void cancb_CANDBC(rawcan_t arg1)
{
    rawcan_t rawcan;
    rawcan = arg1;

    if((rawcan.msid & 0x60000000) != 0 || rawcan.size > 64)
    {
        Debug_Printf(PRINT_LEVEL_DEBUG, "id or size error\r\n");
        return;
    }
    unpack_message(rawcan.msid, rawcan.data, (uint8_t)rawcan.size, rawcan.time);
    update_current_dbcdata(rawcan);
}

//void can_dbc_rec(uint8_t num, CAN_dbc_data_t* can_dbc_da)
//{
//    for (int i = 0; i < num; i++)
//    {
//        xQueueReceive(can_que_to_dbc, &can_dbc_da[i], 1);
//    }
//}


/*****************************************************************************
 *Function   :send_msd_warning
 *Description:根据传入的警告类型，存到各自的数组中
 *Notes      :
 * @param[in]           uint8_t 类型的参
                        WARNING_DEFAULT = 0,
                        WARNING_CO2WARNFORTELM,   //二氧化碳浓度报警  1
                        WARNING_HVBATTLIMNINDCN,  //高压电池热失控    2
                        WARNING_TRAILING,         //拖车报警          3
                        WARNING_BESTOLEN,         //防盗报警          4
                        WARNING_AUTOCALL,         //自动CALL          5
                        WARNING_MANUAL,           //手动CALL          6
 * @return              none
 *****************************************************************************/
//void send_msd_warning(uint8_t data)
//{
//    //MsdEvent_Warning tmp_data;
//
//    uint8_t ret = data;
//    //uint32_t ret = wraning_info_Req;
//    switch(ret)
//    {
//    case 0:break;
//    case 1:
//    {
//        //Co2WarnForTelm, Corresponding array 1
//
//        memcpy(&msdevent_waning[WARNING_CO2WARNFORTELM].msd, &msdevent_waning[WARNING_DEFAULT].msd, sizeof(msdevent_waning[WARNING_DEFAULT].msd));  //???óê?μ?μ? MSD ??±′μ??ˉ??êy×é
//        msdevent_waning[WARNING_CO2WARNFORTELM].wraning_info_Req = WARNING_CO2WARNFORTELM;
//#if DBC_PRINTF
//        Debug_Printf(PRINT_LEVEL_LOG, "Co2WarnForTelm \n");
//#endif
//
//        break;
//    }
//    case 2:
//    {
//        //HvBattLimnIndcn, Corresponding array 2
//
//        memcpy(&msdevent_waning[WARNING_HVBATTLIMNINDCN].msd, &msdevent_waning[WARNING_DEFAULT].msd, sizeof(msdevent_waning[WARNING_DEFAULT].msd));
//        msdevent_waning[WARNING_HVBATTLIMNINDCN].wraning_info_Req = WARNING_HVBATTLIMNINDCN;
//#if DBC_PRINTF
//        Debug_Printf(PRINT_LEVEL_LOG, "HvBattLimnIndcn \n");
//#endif
//
//        break;
//    }
//    case 3:
//    {
//        //Trailing, Corresponding array 3
//
//        memcpy(&msdevent_waning[WARNING_TRAILING].msd, &msdevent_waning[WARNING_DEFAULT].msd, sizeof(msdevent_waning[WARNING_DEFAULT].msd));
//        msdevent_waning[WARNING_TRAILING].wraning_info_Req = WARNING_TRAILING;
//#if DBC_PRINTF
//        Debug_Printf(PRINT_LEVEL_LOG, "Trailing \n");
//#endif
//
//        break;
//    }
//    case 4:
//    {
//        //Trailing, Corresponding array 4
//
//        memcpy(&msdevent_waning[WARNING_BESTOLEN].msd, &msdevent_waning[WARNING_DEFAULT].msd, sizeof(msdevent_waning[WARNING_DEFAULT].msd));
//        msdevent_waning[WARNING_BESTOLEN].wraning_info_Req = WARNING_BESTOLEN;
//#if DBC_PRINTF
//        Debug_Printf(PRINT_LEVEL_LOG, "Stolen \n");
//#endif
//
//        break;
//    }
//    case 5:
//    {
//        //Trailing, Corresponding array 5
//
//        memcpy(&msdevent_waning[WARNING_AUTOCALL].msd, &msdevent_waning[WARNING_DEFAULT].msd, sizeof(msdevent_waning[WARNING_DEFAULT].msd));
//        msdevent_waning[WARNING_AUTOCALL].wraning_info_Req = WARNING_AUTOCALL;
//#if DBC_PRINTF
//        Debug_Printf(PRINT_LEVEL_LOG, "AUTOCALL \n");
//#endif
//
//        break;
//    }
//    case 6:
//    {
//        //Trailing, Corresponding array 6
//
//        memcpy(&msdevent_waning[WARNING_MANUAL].msd, &msdevent_waning[WARNING_DEFAULT].msd, sizeof(msdevent_waning[WARNING_DEFAULT].msd));
//        msdevent_waning[WARNING_MANUAL].wraning_info_Req = WARNING_MANUAL;
//#if DBC_PRINTF
//        Debug_Printf(PRINT_LEVEL_LOG, "MANUAL \n");
//#endif
//
//        break;
//    }
//    }
//}


/*****************************************************************************
 *Function   :recv_from_rawcan
 *Description:can报文接收处理
 *Notes      :
 * @param[in]           none
 * @return              none
 ****************************************************************************/
extern int recv_nm_time;
uint8_t ecall_regsms_flag = 0;
extern AUTO_ECALL_STATE_t ecallState;
int recv_from_rawcan()
{
    rawcan_t pack_rawcan;

    static uint16_t tmpid;
    static TickType_t tixk_time = 0;
    static bool wan_to_sleep_once_save = true;


    CAN_dbc_data_t canrecvdata;

    uint32_t messageCount = uxQueueMessagesWaiting(can_que_to_dbc);
    for(int i = 0 ;i <  messageCount; i++){
    if(xQueueReceive(can_que_to_dbc, &canrecvdata, 1))
    {
#ifdef CANCNTTEST
        cannum++;
#endif
        CAN_status=1;
//        last_can_time = canrecvdata.time;
//        can_flag = false;

        pack_rawcan.size = canrecvdata.len;
        pack_rawcan.msid = canrecvdata.id;
        pack_rawcan.time = canrecvdata.time;
        memcpy(pack_rawcan.data, canrecvdata.data, 64);

//        Debug_Printf(PRINT_LEVEL_LOG, "can recv id = %x \n", pack_rawcan.msid);
        if((NM_BASE_ID <= (pack_rawcan.msid & 0x7FF))
        		&&(NM_MAX_ID >= (pack_rawcan.msid & 0x7FF))
				&& cantx_status(0) == STAT_SILENT)
        {
        	can_D_Init(0);
        	Debug_Printf(PRINT_LEVEL_LOG, "recv canid %x, can_D_Init...\n", pack_rawcan.msid);
        }

        cancb_CANDBC(pack_rawcan);

        cancb_ecu_lose(pack_rawcan.msid, pack_rawcan.time);

        can_rxer_autosar(&pack_rawcan); //网络报文管理，用于唤醒，目前唤醒逻辑有问题

#if 1
        switch(pack_rawcan.msid)
        {
			case 0x62f:
			{
#ifdef CANCNTTEST
				can62f++;
#endif
				/* 校时 */
				if(once_time_sync)
				{
                    if(dbcdata.TboxTime.TBOX_CrtTi_Yr >= 0 && dbcdata.TboxTime.TBOX_CrtTi_Yr <= 2270 && 
                        dbcdata.TboxTime.TBOX_CrtTi_Mth >= 0 && dbcdata.TboxTime.TBOX_CrtTi_Mth <= 12 &&
                        dbcdata.TboxTime.TBOX_CrtTi_Day >= 0 && dbcdata.TboxTime.TBOX_CrtTi_Day <= 31 &&
                        dbcdata.TboxTime.TBOX_CrtTi_Hr >= 0 &&  dbcdata.TboxTime.TBOX_CrtTi_Hr <= 23 &&
                        dbcdata.TboxTime.TBOX_CrtTi_Mins >= 0 && dbcdata.TboxTime.TBOX_CrtTi_Mins <= 59 &&
                        dbcdata.TboxTime.TBOX_CrtTi_Sec >= 0 && dbcdata.TboxTime.TBOX_CrtTi_Sec <= 59)
					{
                        Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\n0x62f:\n"
                            "%d-%d-%d %02d:%02d:%02d\r\n\r\n", dbcdata.TboxTime.TBOX_CrtTi_Yr,\
                            dbcdata.TboxTime.TBOX_CrtTi_Mth, dbcdata.TboxTime.TBOX_CrtTi_Day, dbcdata.TboxTime.TBOX_CrtTi_Hr,\
                            dbcdata.TboxTime.TBOX_CrtTi_Mins, dbcdata.TboxTime.TBOX_CrtTi_Sec);
                        struct app_rtc_time app_tm1;
                        rtc_time_get(&app_tm1);
                        unsigned int timeslocal = Rtc_ConvertTimeDateToSeconds(&app_tm1);
                        struct app_rtc_time tmptm;

                        tmptm.tm_year = dbcdata.TboxTime.TBOX_CrtTi_Yr;
                        tmptm.tm_mon = dbcdata.TboxTime.TBOX_CrtTi_Mth;
                        tmptm.tm_mday = dbcdata.TboxTime.TBOX_CrtTi_Day;
                        tmptm.tm_hour = dbcdata.TboxTime.TBOX_CrtTi_Hr;
                        tmptm.tm_min = dbcdata.TboxTime.TBOX_CrtTi_Mins;
                        tmptm.tm_sec = dbcdata.TboxTime.TBOX_CrtTi_Sec;

                        unsigned int timescan = Rtc_ConvertTimeDateToSeconds(&tmptm);
                        bool time_set_flag = 0;
                        if(timescan >timeslocal)
                        {
                            if((timescan  - timeslocal)>2)time_set_flag = 1;
                        }
                        else
                        {
                            if(( timeslocal -timescan )>2)time_set_flag = 1;
                        }
                        if(time_set_flag)
                        {
                        rtc_time_set(&tmptm);
                        }
                        once_time_sync = false;

                        Debug_Printf(PRINT_LEVEL_LOG, "time sync by tbox.\r\n");
                    }
				}

				break;
			}
			case 0x061:
			{
				Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\n0x061:\n"
						"TBOX_MSD_EcallType = %d", dbcdata.TboxEcall.TBOX_MSD_EcallType,
						"TBOX_MSD_AirbagStatus = %d", dbcdata.TboxEcall.TBOX_MSD_AirbagStatus,
						"TBOX_MSD_GpsValidFlag = %d", dbcdata.TboxEcall.TBOX_MSD_GpsValidFlag,
						"TBOX_MSD_Battery = %d", dbcdata.TboxEcall.TBOX_MSD_Battery,
						"TBOX_MSD_AccidentTriggerTime = %d", dbcdata.TboxEcall.TBOX_MSD_AccidentTriggerTime,
						"TBOX_MSD_AccidentLongitude = %d", dbcdata.TboxEcall.TBOX_MSD_AccidentLongitude,
						"TBOX_MSD_GpsTime = %d", dbcdata.TboxEcall.TBOX_MSD_GpsTime,
						"TBOX_MSD_AccidentLatitude = %d", dbcdata.TboxEcall.TBOX_MSD_AccidentLatitude,
						"TBOX_MSD_VehicleSpeed = %d", dbcdata.TboxEcall.TBOX_MSD_VehicleSpeed,
						"TBOX_MSD_AccidentAltitude = %d", dbcdata.TboxEcall.TBOX_MSD_AccidentAltitude);
#ifdef CANCNTTEST
				can061++;
#endif
				int can061time = xTaskGetTickCount();

				if((can061time - can061lasttime) > 10000 || can061lasttime == 0)
				{
					can061lasttime = can061time;

					ecallState = ECALL_ST_INIT;

					/* 通知ECALL触发短信及紧急呼叫业务 */
					msg_heard ecall;
					ecall.type = AUTOECALL;
					ecall.len = 0;
					xQueueSend(que_to_ECALL, &ecall, 1);
					memset(&ecall, 0, sizeof(msg_heard));

					m_log("trigger auto ecall!!!");
				}

				m_log("ECALL MSD[id-%x][time-%d]: %02x %02x %02x %02x %02x %02x %02x %02x - %02x %02x %02x %02x %02x %02x %02x %02x- %02x %02x %02x %02x %02x %02x %02x %02x - %02x %02x %02x %02x %02x %02x %02x %02x - %02x %02x %02x %02x %02x %02x %02x %02x - %02x %02x %02x %02x %02x %02x %02x %02x.\r\n,",
											pack_rawcan.msid,pack_rawcan.time,
											pack_rawcan.data[0], pack_rawcan.data[1], pack_rawcan.data[2], pack_rawcan.data[3], pack_rawcan.data[4], pack_rawcan.data[5], pack_rawcan.data[6], pack_rawcan.data[7],
											pack_rawcan.data[8], pack_rawcan.data[9], pack_rawcan.data[10], pack_rawcan.data[11], pack_rawcan.data[12], pack_rawcan.data[13], pack_rawcan.data[14], pack_rawcan.data[15],
											pack_rawcan.data[16], pack_rawcan.data[17], pack_rawcan.data[18], pack_rawcan.data[19], pack_rawcan.data[20], pack_rawcan.data[21], pack_rawcan.data[22], pack_rawcan.data[23],
											pack_rawcan.data[24], pack_rawcan.data[25], pack_rawcan.data[26], pack_rawcan.data[27], pack_rawcan.data[28], pack_rawcan.data[29], pack_rawcan.data[30], pack_rawcan.data[31],
											pack_rawcan.data[32], pack_rawcan.data[33], pack_rawcan.data[34], pack_rawcan.data[35], pack_rawcan.data[36], pack_rawcan.data[37], pack_rawcan.data[38], pack_rawcan.data[39],
											pack_rawcan.data[40], pack_rawcan.data[41], pack_rawcan.data[42], pack_rawcan.data[43], pack_rawcan.data[44], pack_rawcan.data[45], pack_rawcan.data[46], pack_rawcan.data[47]);

				if(dbcdata.TboxEcall.TBOX_MSD_EcallType == 0)  //碰撞
				{
					StayInBattery = 1;
					gReturnEcallToApp |= ECALL_CRASH;
				}
				else if(dbcdata.TboxEcall.TBOX_MSD_EcallType == 1)
				{
					gReturnEcallToApp |= ECALL_SOS_KEY;
				}

				ecall_regsms_flag = 1; //给短信自注册使用，防止ECALL过程中触发短信自注册

				break;
			}
			case 0x628:
			{
//				Debug_Printf(PRINT_LEVEL_DEBUG, "\r\n\r\n0x628:\n"
//						"TBOX3_Cmd_EHCMute = %d", dbcdata.Tbox3.TBOX3_Cmd_EHCMute);
#ifdef CANCNTTEST
				can628++;
#endif
				/* TBOX 静音报文 */
				uint8_t ehcMute = 0;
				ehcMute = dbcdata.Tbox3.TBOX3_Cmd_EHCMute;
				break;
			}
			case 0x433:
			{
#ifdef CANCNTTEST
				can433++;
#endif
				/* CGW 的NM报文 */
				/* 作用暂时未知 SBOX目前无处理逻辑 */
				break;
			}
			case 0x311:
			{
//				if((can311 % 10) == 0)
//				{
//					Debug_Printf(PRINT_LEVEL_DEBUG, "\r\n\r\n0x311:\n"
//							"WCBS_ESP5_N_VehicleSpeed = %d", dbcdata.WcbsEsp.WCBS_ESP5_N_VehicleSpeed);
//				}
#ifdef CANCNTTEST
				can311++;
#endif
				/* 车速 */
				uint8_t vehicleSpeed = 0;
				vehicleSpeed = dbcdata.WcbsEsp.WCBS_ESP5_N_VehicleSpeed;
				break;
			}
			case 0x445:
			{
#ifdef CANCNTTEST
				can445++;
#endif
				/* TBOX 的NM报文 */
				/* 作用暂时未知 SBOX目前无处理逻辑 */
			}
			case 0x5c5:
			{
//				Debug_Printf(PRINT_LEVEL_DEBUG, "\r\n\r\n0x5c5:\n"
//						"TBOX_GPS_Altitude = %d", dbcdata.TboxGps.TBOX_GPS_Altitude,
//						"TBOX_GPS_Latitude = %d", dbcdata.TboxGps.TBOX_GPS_Latitude,
//						"TBOX_GPS_Longitude = %d", dbcdata.TboxGps.TBOX_GPS_Longitude,
//						"TBOX_GPS_Battery = %d", dbcdata.TboxGps.TBOX_GPS_Battery,
//						"TBOX_GPS_CallStatus = %d", dbcdata.TboxGps.TBOX_GPS_CallStatus,
//						"TBOX_GPS_AirbagStatus = %d", dbcdata.TboxGps.TBOX_GPS_AirbagStatus);
#ifdef CANCNTTEST
				can5c5++;
#endif
				/* TBOX 的GPS */
				if(dbcdata.TboxGps.TBOX_GPS_Valid_Flag == 1)
				{
					tbox_gps.TBOX_GPS_Altitude = dbcdata.TboxGps.TBOX_GPS_Altitude;
					tbox_gps.TBOX_GPS_Latitude = dbcdata.TboxGps.TBOX_GPS_Latitude;
					tbox_gps.TBOX_GPS_Longitude = dbcdata.TboxGps.TBOX_GPS_Longitude;
				}

				tbox_gps.TBOX_GPS_Battery = dbcdata.TboxGps.TBOX_GPS_Battery;
				tbox_gps.TBOX_GPS_CallStatus = dbcdata.TboxGps.TBOX_GPS_CallStatus;
				tbox_gps.TBOX_GPS_AirbagStatus = dbcdata.TboxGps.TBOX_GPS_AirbagStatus;
			}
        default:break;
        }
#endif
      }
    }

    if(can_nm_autosar.state.rx_nm_pdus_flag == true)
    {
    	if(xTaskGetTickCount() - recv_nm_time > 1100)
    	{
    		can_nm_autosar.state.rx_nm_pdus_flag = false;
    	}
    }

    int tmp_time = xTaskGetTickCount();
    ecu_id_tmo_chk(tmp_time);

    return 1;
}

void can_que_check_max()
{
    if(uxQueueSpacesAvailable(can_que_to_dbc) == 0)
    {
        xSemaphoreGive(can_sem_que_max_t);//?óáDò??ú￡?D?o?á?éè?a1
//        ShellPrintf(0, DEBUG_UART, "CAN Queue Max\r\n", strlen("CAN Queue Max\r\n"));
//        Debug_Printf(PRINT_LEVEL_LOG, "CAN Queue Max \n");
    }
}


void dbc_test()
{
  static uint32_t id = 4;
  CAN_dbc_data_t da;
  da.id = id;
  da.len = 8;
  da.data[0] = 8;
  da.data[1] = 8;
  da.data[2] = 8;
  da.data[3] = 8;
  da.data[4] = 8;
  da.data[5] = 8;
  da.data[6] = 8;
  da.data[7] = 8;
  xQueueSend(can_que_to_bus, &da, 1);
  //id++;
}

/*****************************************************************************
 *Function   :CAN_SEND
 *Description:can向总线发送数据
 *Notes      :
 * @param[in]           none
 * @return              none
 ****************************************************************************/
static bool send_once = false;
static bool once_flag = false;
void CAN_SEND()
{

    CAN_dbc_data_t can_rec_da;
    can_que_check_max();

    if(xQueueReceive(can_que_to_bus, &can_rec_da, 1))
    {
        if(!once_flag && can_nm_autosar.state.last_nm_state == 8 && can_nm_autosar.state.nm_state == 4)
        {
            Debug_Printf(PRINT_LEVEL_LOG, "skip the (im end) last\r\n");
            once_flag = true;
            return;
        }
        else if(can_nm_autosar.state.last_nm_state == 16)
        {
        	once_flag = false;
        }

        test_can_que_printf(can_rec_da, 1, 0);
        can_send(can_rec_da);
    }
}

/*****************************************************************************
 *Function   :get_voltage_state
 *Description:获取当前的电压状态
 *Notes      :
 * @param[in]           none
 * @return              int
                        0 ---> 无
                        1 ---> vol < 6
                        2 ---> 6 <= vol <= 8
                        3 ---> 8 <= vol <= 16
                        4 ---> 16 <= vol <= 28
                        5 ---> vol >= 28
 ****************************************************************************/
__attribute__ ((section(".my_data1")))int BatModeTtRegister = 0;
__attribute__ ((section(".my_data1")))int VinDownAndBatUpTime = 0;
bool BatUpFlag = true;
extern uint8_t StayInBattery;
void get_voltage_state()
{
	static int cnt = 0;
	VIN_POWER_STATUS vol = check_vin_power_status();
    if((Get_VIN_VOL() <= MAIN_POWER_FAILURE || vol == VIN_POWER_STATUS_LV2 ) && Get_BAT_VOL() > 10 && BatUpFlag)
    {
    	BatModeTtRegister = xTaskGetTickCount();
//    	VinDownAndBatUpTime = xTaskGetTickCount();
    	BatUpFlag = false;
    }
    else if(BatUpFlag == false)
    {
    	if(check_vin_status())
		{
    		cnt = 0;
        	BatUpFlag = true;
    	}
    	else if(GetSboxStatus(SBOX_ST_TTNETWORK) == 4)
    	{
    		BatModeTtRegister = xTaskGetTickCount();
    	}
    	else if(GetSboxStatus(SBOX_ST_TTNETWORK) != 4)
    	{
    		cnt ++;
    	    if(StayInBattery == 1)
    	    {
    			if(cnt % 20 ==0)
    			{
    				/* 10s 一次, 由网管负责打印*/
    				Debug_Printf(PRINT_LEVEL_DEBUG,"Collision, emergency power supply!!!\r\n");
    			}
    	    }
    	    else
    	    {
				if(cnt % 2 ==0)
					Debug_Printf(PRINT_LEVEL_LOG,"Countdown 15 minutes!!! %d s\r\n", (xTaskGetTickCount() - BatModeTtRegister) / 1000);

				if((xTaskGetTickCount() - BatModeTtRegister) > 15*60*1000)
				{
					static once_flag = true;
					if(once_flag)
					{
						once_flag = false;
						if(xSemaphoreTake(NOT_VIN_SLEEP_SEM,10))
						{
							POWER_close_mode();
						}
					}
				}
    	    }
    	}
    }
    else if(Get_VIN_VOL() < 6500 || Get_VIN_VOL() > 26000)
    {
    	if(can_is_ok)
    	{
        	can_is_ok = false;
        	Debug_Printf(PRINT_LEVEL_LOG, "close can...\r\n", Get_VIN_VOL());
    	}
    }
    else
    {
    	if(can_is_ok == false)
    	{
        	can_is_ok = true;
        	Debug_Printf(PRINT_LEVEL_LOG, "close open...\r\n", Get_VIN_VOL());
    	}
    }

    if(SET_VINVOL_PRINTF)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "VIN_VOL:  %dmv\r\n", Get_VIN_VOL());
    }
    voltage_manage(vol);
}

/*****************************************************************************
 *Function   :voltage_manage
 *Description:电压管理，根据get_voltage_state（）返回的状态，执行对应的操作
 *Notes      :
 * @param[in]           int
 * @return              none
 ****************************************************************************/
void voltage_manage(VIN_POWER_STATUS ret)
{
    switch(ret)
    {
    case VIN_POWER_STATUS_NORMAL:
      {
          if(SET_VINVOL_PRINTF)
          {
              Debug_Printf(PRINT_LEVEL_LOG,"now, 7 <= voltage <= 18, voltage ok!!!\r\n");
              SET_VINVOL_PRINTF = false;
          }
          can_is_ok = true;
          UpdateSboxStatus(SBOX_ST_VIN, 0);

          break;
      }
    case VIN_POWER_STATUS_HIGH_LV1:
      {
          if(SET_VINVOL_PRINTF)
          {
              Debug_Printf(PRINT_LEVEL_LOG,"now, 18 < voltage <= 26 , high voltage warning!!!\r\n",pcTaskGetName(NULL));
              SET_VINVOL_PRINTF = false;
          }
          UpdateSboxStatus(SBOX_ST_VIN, 1);
//          can_is_ok = false;

          break;
      }
    case VIN_POWER_STATUS_HIGH_LV2:
      {
          if(SET_VINVOL_PRINTF)
          {
              Debug_Printf(PRINT_LEVEL_LOG,"voltage > 26 , high voltage warning!!!\r\n",pcTaskGetName(NULL));
              SET_VINVOL_PRINTF = false;
          }
          UpdateSboxStatus(SBOX_ST_VIN, 1);
//          can_is_ok = false;

          break;
      }
    case VIN_POWER_STATUS_LOW_LV1:
      {
          if(SET_VINVOL_PRINTF)
          {
              Debug_Printf(PRINT_LEVEL_LOG,"now, 6.5 <= voltage < 7 , low voltage warning!!!\r\n",pcTaskGetName(NULL));
              SET_VINVOL_PRINTF = false;
          }
          UpdateSboxStatus(SBOX_ST_VIN, 2);

          break;
      }
    case VIN_POWER_STATUS_LOW_LV2:
      {
          if(SET_VINVOL_PRINTF)
          {
              Debug_Printf(PRINT_LEVEL_LOG,"now, 3 < voltage < 6.5 , low voltage warning!!!\r\n",pcTaskGetName(NULL));
              SET_VINVOL_PRINTF = false;
          }
          UpdateSboxStatus(SBOX_ST_VIN, 2);

          break;
      }
    case VIN_POWER_STATUS_LV2:
      {
          if(SET_VINVOL_PRINTF)
          {
              Debug_Printf(PRINT_LEVEL_LOG,"now, voltage <= 3 , low voltage warning!!!\r\n",pcTaskGetName(NULL));
              SET_VINVOL_PRINTF = false;
          }
          UpdateSboxStatus(SBOX_ST_VIN, 2);

          break;
      }
    default:
    	break;
    }
}

