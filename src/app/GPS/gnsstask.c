#include <FreeRTOS.h>
#include <task.h>
#include "global.h"
#include "stdio.h"
#include "queue.h"
#include "../midware/pm/power.h"
#include <string.h>
#include "../midware/gps/gps.h"
#include "../midware/flash/flash.h"
#include "semphr.h"
#include "../midware/rtc/rtc.h"
#include "../include/candbc_set.h"
#include "../../midware/exflash/exflash.h"
#include "../bluetooth/ble_protocol.h"
#include "../../include/at.h"
#include "../../midware/cfg/cfg_api.h"
#include "../midware/can/can.h"

//extern current_dbc_data    now_dbcdata;
//extern  MsdEvent_Warning msdevent_waning[7];
xQueueHandle GPSCmdQueue;
uint8_t gpsuploadnow[24] = {0};
uint8_t tt_gps[50] = "AT^LOCAINFO=114266557,30250533\r\n";
uint8_t bt_upg_flag = 1;
uint8_t scm_upg_flag = 1;
void gps_cmd_queue_init(void)
{
    GPSCmdQueue = xQueueCreate( 10, 150);
}

#define GPS_BUFF_LEN  100
#define gps_transfer(x) Debug_Printf(PRINT_LEVEL_DEBUG, #x)
#define GNSS_PRINTF 0

extern bool use_0x3B0_time_sync;
extern bool once_time_sync;
extern Param_Info PamBuffer;
extern short GetSboxStatus(SBOX_ST st);
extern void scmup_start(void);
extern void set_scmup_filesize(unsigned int filesize);
xSemaphoreHandle gnss_sem_que_max_t;

typedef struct GPS_UTC_day
{
    uint32_t day;
    uint32_t month;
    uint32_t year;
}GPS_UTC_day_t;

typedef struct GPS_UTC_time
{
    uint32_t ms;
    uint32_t sec;
    uint32_t min;
    uint32_t hour;
}GPS_UTC_time_t;

typedef struct GPS_TIme
{
    GPS_UTC_day_t UTC_day;
    GPS_UTC_time_t UTC_time;
}GPS_TIme_t;

 /*GPS 模式： 0—定位不可用或无效；
            1—GPS SPS 模式，定位有效；
            2—差分 GPS SPS 模式，定位有效；
            3—GPS PPS 模式，定位有效；
            4—RTK 固定解。
            5—RTK 浮点解，系统处于 RTK 模式中，整周模糊度是浮动的；
            6—估算模式（航位推算）；
            7—手动输入模式；
            8—模拟器模式。
GLONASS 模式： 0—定位不可用或无效
            1—GLONASS SPS 模式，定位有效；
            2—差分 GLONASS SPS 模式，定位有效；
            3—GLONASS PPS 模式，定位有效；
            4—RTK 固定解。
            5—RTK 浮点解，系统处于 RTK 模式中，整周模糊度是浮动的；
            6—估算模式（航位推算）；
            7—手动输入模式；
            8—模拟器模式。
Galileo 模式： 0— 定 位 不 可 用 或 无 效 ；
            1—Galileo OS 模式，定位有效；
            2－差分 Galileo 模式，定位有效；
            3—Galileo PRS 模式，定位有效；
            4—RTK 固定解。
            5—RTK 浮点解，系统处于 RTK 模式中，整周模糊度是浮动的；
            6—估算模式（航位推算）；
            7—手动输入模式；
            8—模拟器模式；
            9—Galileo SoL 模式，定位有效；
            a—Galileo CS 模式，定位有效。
BDS 模式： 0—定位不可用或无效；
            1—BDS 公开服务模式（OS），定位有效；
            2－差分 BDS 模式，定位有效；
            3—BDS 授权服务模式，定位有效；
            4—RTK 固定解。
            5—RTK 浮点解，系统处于 RTK 模式中，整周模糊度是浮动的；
            6—估算模式（航位推算）；
            7—手动输入模式；
            8—模拟器模式。*/
typedef struct GPS_GGA
{
    char name[2];//使用的服务
    char NS;//南北
    char EW;//东西
    uint8_t mode;//模式指示
    uint8_t num;//使用卫星数量
    uint16_t DiffID;//差分站id
    GPS_UTC_time_t utc;//UTC时间
    float latitude;//纬度
    float Coordinates;//经度
    float HDOP;//水平精度因子
    float Elevation;//海拔高度
    float Geoid;//大地水准面
    float DiffTime;//差分时间
}GPS_GGA_t;

typedef struct GPS_RMC
{
    char status;//定位状态，A数据有效，V数据无效
    char NS;//南北
    char EW;//东西
    char magnetiic_EW;//磁偏角方向
    GPS_TIme_t time;
    float latitude;//纬度
    float Coordinates;//经度
    float speed;//对地速度（节）
    float heading;//地面航向
    float magnetic_declination;//磁偏角
    char mode;//定位系统模式，A--自主模式，D--差分模式，E--估算模式，M--手动输入模式，S--模拟器模式，N--数据无效
    char Navigation_status;//导航状态，S--safe完好可用，C--caution,完好性不可用，U--unsafe,精度与实际导航模式选取精度不匹配，V,导航状态无效
}GPS_RMC_t;

typedef enum GPS_STATUS
{
    GPS_STATUS_OK = 0,
    GPS_STATUS_ERR,
    GPS_STATUS_LEN_ERR,
    GPS_STATUS_CMD_INVAILD,
    GPS_STATUS_CMD_CS_ERR
}GPS_STATUS;

__attribute__ ((section(".my_data1")))static GPS_GGA_t GPS_GGA_data;
__attribute__ ((section(".my_data1")))static GPS_RMC_t GPS_RMC_data;
int SET_GPS_PRINTF = 0;   //shell设置gnss打印信息
static bool GpsState = 0;

bool get_gps_state()
{
	return GpsState;
}

/*****************************************************************************
 *Function   :       n10b_set_UART
 *Description:
 *****************************************************************************/
int n10b_set_UART(uint32_t baudrate, uint8_t uart)
{
    uint8_t cmd[] = {"$CCCAS,1,0,*50\r\n"};
    uint8_t baudrate_cmd[2][7] = {{0, 1, 2, 3, 4, 5, 6}, {3, 2, 1, 0, 7, 6, 5}};
    uint8_t baudrate_num = 0;
    switch(baudrate)
    {
        case 4800: baudrate_num = 0;
            break;
        case 9600: baudrate_num = 1;
            break;
        case 19200: baudrate_num = 2;
            break;
        case 38400: baudrate_num = 3;
            break;
        case 57600: baudrate_num = 4;
            break;
        case 115200: baudrate_num = 5;
            break;
        case 230400: baudrate_num = 6;
            break;
        default: return 0;
            break;
    }
    if(uart)
    {
        cmd[7] = '2';
    }
    else
    {
        cmd[7] = '1';
    }
    cmd[9] = baudrate_cmd[uart][baudrate_num];
    cmd[13] = baudrate_cmd[uart][baudrate_num];
    gps_transfer(cmd);
}
/*
void n10b_reset_default()
{
    gps_transfer($CCDFT,0,*66);
}

//天线状态检测
void n10b_TXT_check()
{}
*/
/*****************************************************************************
 *Function   :       gnss_que_check_max
 *Description:
 *****************************************************************************/
void gnss_que_check_max()
{
    if(uxQueueSpacesAvailable(GPSCmdQueue) == 0)
    {
        xSemaphoreGive(gnss_sem_que_max_t);//队列已满，信号量设为1
        ShellPrintf(0, DEBUG_UART, "GNSS Queue Max\r\n", strlen("GNSS Queue Max\r\n"));
    }
}
/*****************************************************************************
 *Function   :       gps_checksum_cal
 *Description:
 *****************************************************************************/
static uint8_t gps_checksum_cal(uint8_t *buf, uint32_t len)
{
    uint8_t datacs = 0;
    for(int i = 1; i < (len - 5); i++)
    {
        datacs ^=  buf[i];
    }
    return datacs;
}
/*****************************************************************************
 *Function   :       gps_checksum
 *Description:
 *****************************************************************************/
static GPS_STATUS gps_checksum(uint8_t *buf, uint32_t len)
{
    uint8_t cs = 0;
    sscanf((char const *) &buf[len - 4], "%02x", &cs);

    if(gps_checksum_cal(buf, len) != (cs & 0xff))
    {
        return GPS_STATUS_CMD_CS_ERR;
    }
    return GPS_STATUS_OK;
}
/*****************************************************************************
 *Function   :       gps_decode_UTCday
 *Description:
 *****************************************************************************/
static GPS_UTC_day_t gps_decode_UTCday(int day)
{
    GPS_UTC_day_t gps_ud;
    gps_ud.day = (uint32_t)day / 10000;
    gps_ud.month = (uint32_t)(day / 100) % 100;
    gps_ud.year = (uint32_t)(day  % 100) + 2000;

    return gps_ud;
}
/*****************************************************************************
 *Function   :       gps_decode_UTCtime
 *Description:       解码UTC时间为具体年月日的函数
 *****************************************************************************/
static GPS_UTC_time_t gps_decode_UTCtime(float time)
{
    GPS_UTC_time_t gps_ut;
    gps_ut.hour = (uint32_t)time / 10000;
    gps_ut.min = ((uint32_t)time / 100) % 100;
    gps_ut.sec = (uint32_t)time  % 100;
    gps_ut.ms = (uint32_t)(time * 100) % 100;

    return gps_ut;
}

/*****************************************************************************
 *Function   :       gps_time
 *Description:
 *****************************************************************************/
static GPS_TIme_t gps_time(float time, int day)
{
    GPS_TIme_t gps_t = {0};

    gps_t.UTC_time = gps_decode_UTCtime(time);
    gps_t.UTC_day = gps_decode_UTCday(day);

    return gps_t;
}

/*****************************************************************************
 *Function   :       gaa_utc_cmp
 *Description:
 *****************************************************************************/
static int gaa_utc_cmp(GPS_UTC_time_t t1, GPS_UTC_time_t t2)
{
    if((t1.hour == t2.hour) && (t1.min == t2.min) && (t1.sec == t2.sec) && (t1.ms == t2.ms))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}


/*****************************************************************************
 *Function   :       gps_decode_gga
 *Description:       gnss数据校时测试函数
 *****************************************************************************/
static void gps_decode_gga(uint8_t *buf)
{
    GPS_GGA_t gaa_data;
    float time;
    sscanf((char const *)&buf[1], "%s,%f,%f,%s,%f,%s,%x,%d,%f,%f,%*s,%f,%*s,%f,%d",
            &gaa_data.name, &time, &gaa_data.latitude, &gaa_data.NS, &gaa_data.Coordinates, &gaa_data.EW, &gaa_data.mode,
            &gaa_data.num, &gaa_data.HDOP, &gaa_data.Elevation, &gaa_data.Geoid, &gaa_data.DiffTime, &gaa_data.DiffID);
    gaa_data.utc = gps_decode_UTCtime(time);
    if(gaa_utc_cmp(gaa_data.utc, GPS_GGA_data.utc))
    {
      //  gps_gga_group(gaa_data);
    }
    else
    {
        GPS_GGA_data = gaa_data;

    }
}
/*****************************************************************************
 *Function   :       check_set_timer_args_gnss
 *Description:       校验rtc是否有效
 *****************************************************************************/
//static bool check_set_timer_args_gnss(struct rtc_time *tm)
//{
//    uint32_t tm_sec = tm->tm_sec;
//    uint32_t tm_min = tm->tm_min;
//    uint32_t tm_hour = tm->tm_hour;
//    uint32_t tm_mday = tm->tm_mday;
//    uint32_t tm_mon = tm->tm_mon;
//    uint32_t tm_year = tm->tm_year;
//
//    //epoch_to_rtc(tm, rtc_to_epoch(tm));
//
//    return (tm_sec == tm->tm_sec && tm_min == tm->tm_min &&
//            tm_hour == tm->tm_hour && tm_mday == tm->tm_mday &&
//            tm_mon == tm->tm_mon && tm_year == tm->tm_year);
//}

/*****************************************************************************
 *Function   :       rtc_time_test_set_gnss
 *Description:       根据gnss数据校时rtc时间
 *Notes      :
 * @param[in] rtc_dev   rtc设备
 * @param[in] tm        tm数据
 * @param[in] data        存储将tm数据转换成具体年月日的字符串
 * @return     int
 *****************************************************************************/
//int rtc_time_test_set_gnss(sdrv_rtc_t *rtc_dev, struct rtc_time *tm, char *data)
//{
//    int ret = -1;
//    if (!check_set_timer_args_gnss(tm)) {
//        Debug_Printf(PRINT_LEVEL_LOG, "%s timer args error\r\n", __func__);
//        return ret;
//    }
//
//    ret = rtc_set_time(rtc_dev, tm);
//
//    if (ret < 0) {
//        Debug_Printf(PRINT_LEVEL_LOG, "%s ret set time fialed\r\n", __func__);
//        return ret;
//    }
////    Debug_Printf(PRINT_LEVEL_LOG, "rtc_time_test_set_gnss : time set %d-%d-%d %d:%d:%d\r\n",
////                tm.tm_year, tm.tm_mon, tm.tm_mday, tm.tm_hour, tm.tm_min,
////                tm.tm_sec);
//    Debug_Printf(PRINT_LEVEL_LOG, "%s : time set %d-%d-%d %d:%d:%d\r\n",data,
//            tm->tm_year, tm->tm_mon, tm->tm_mday, tm->tm_hour, tm->tm_min,
//            tm->tm_sec);
//
//    return 0;
//}
/*****************************************************************************
 *Function   :       gps_decode_rmc
 *Description:       RMC解码GPS数据函数
 *****************************************************************************/
//extern int rtc_time_set_by_gnss(sdrv_rtc_t *rtc_dev, struct rtc_time *tm);
static void gps_decode_rmc(uint8_t *buf)
{
    GPS_RMC_t rmc_data = {0};
    float time;
    int  day = 0;
    rmc_data.heading = 0;
    rmc_data.magnetic_declination =0;
    rmc_data.magnetiic_EW = '0';
    rmc_data.mode = '0';
    rmc_data.Navigation_status = '0';
//    char *date_ptr;
//    date_ptr = strstr(buf, ",,");

//    if (date_ptr != NULL && strlen(date_ptr) >= 3) {
//        date_ptr += 2;
//    sscanf((char const *)&buf[7], "%f,%c,%f,%c,%f,%c,%f,%f,%d,%f,%c,%c",
//        &time, &rmc_data.status, &rmc_data.latitude, &rmc_data.NS, &rmc_data.Coordinates, &rmc_data.EW,
//        &rmc_data.speed ,rmc_data.heading, day, &rmc_data.magnetic_declination, &rmc_data.magnetiic_EW,
//        &rmc_data.mode);
//
//        sscanf(date_ptr, "%6d", &day);
//    }
//    else
    int ret = 0;
    ret = sscanf((char const *)&buf[7], "%f,%c,%f,%c,%f,%c,%f,%f,%d,,%c,%c",
            &time, &rmc_data.status, &rmc_data.latitude, &rmc_data.NS, &rmc_data.Coordinates, &rmc_data.EW,
            &rmc_data.speed ,&rmc_data.heading, &day, &rmc_data.magnetic_declination, &rmc_data.magnetiic_EW,
            &rmc_data.mode);
	if(ret == 12)
	{

	}
	else
	{
		sscanf((char const *)&buf[7], "%f,%c,%f,%c,%f,%c,%f,,%d,,%c,%c",
					&time, &rmc_data.status, &rmc_data.latitude, &rmc_data.NS, &rmc_data.Coordinates, &rmc_data.EW,
					&rmc_data.speed , &day, &rmc_data.magnetic_declination, &rmc_data.magnetiic_EW,
					&rmc_data.mode);
	}

//    Debug_Printf(PRINT_LEVEL_LOG, "time = %f, day = %d, ret = %d\r\n", time, day, ret);

    if(rmc_data.status == 'A')
    {
    	GpsState = 1;
        rmc_data.time = gps_time(time, day);
        GPS_RMC_data = rmc_data;

#if GNSS_PRINTF
        char showdata[200];

        sprintf(showdata, "%f,%c,%f,%c,%f,%c,%f,%f,%6d,%f,%c,%c",
          time, rmc_data.status, rmc_data.latitude, rmc_data.NS, rmc_data.Coordinates, rmc_data.EW,
          rmc_data.speed, rmc_data.heading, day, rmc_data.magnetic_declination, rmc_data.magnetiic_EW,
          rmc_data.mode);
        Debug_Printf(PRINT_LEVEL_DEBUG,showdata,pcTaskGetName(NULL));

        char data[100] = "";
        sprintf(data, "time = %2d:%2d:%2d:%4d     day = %4d-%2d-%2d  \r\n",rmc_data.time.UTC_time.hour, rmc_data.time.UTC_time.min, rmc_data.time.UTC_time.sec,  \
          rmc_data.time.UTC_time.ms, rmc_data.time.UTC_day.year, rmc_data.time.UTC_day.month, rmc_data.time.UTC_day.day);
        Debug_Printf(PRINT_LEVEL_DEBUG,data,pcTaskGetName(NULL));
#endif

        if(GetSboxStatus(SBOX_ST_RUNTIME) >= 2 && once_time_sync == true)
        {
//            //if(use_0x3B0_time_sync == false && rmc_data.time.UTC_day.year >= 2023)
            {
            	struct app_rtc_time app_tm1;
            	rtc_time_get(&app_tm1);
            	unsigned int timeslocal = Rtc_ConvertTimeDateToSeconds(&app_tm1);
//                //通过结构体将年月日时分秒写于set函数中，设置系统时间
                struct app_rtc_time tmptm;
//
                tmptm.tm_year = rmc_data.time.UTC_day.year;
                tmptm.tm_mon = rmc_data.time.UTC_day.month;
                tmptm.tm_mday = rmc_data.time.UTC_day.day;
                tmptm.tm_hour = rmc_data.time.UTC_time.hour;
                tmptm.tm_min = rmc_data.time.UTC_time.min;
                tmptm.tm_sec = rmc_data.time.UTC_time.sec;
                unsigned int timesgps = Rtc_ConvertTimeDateToSeconds(&tmptm);
                bool time_set_flag = 0;
                if(timesgps >timeslocal)
                {
                	if((timesgps  - timeslocal)>2)time_set_flag = 1;
                }
                else
                {
                	if(( timeslocal -timesgps )>2)time_set_flag = 1;
                }
                if(time_set_flag)
                {
//
//                rtc_time_set_by_gnss(&g_rtc_config, &tmptm);
                rtc_time_set(&tmptm);
                }
//
#if GNSS_PRINTF
                vTaskDelay(50UL);
//
                struct rtc_time tmptmshow;
                ret = sdrv_rtc_get_time(&g_rtc_config, &tmptmshow);
                if (ret < 0) {s
                    Debug_Printf(PRINT_LEVEL_DEBUG, "%s ret get time fialed\r\n", __func__);
                }
//
                Debug_Printf(PRINT_LEVEL_DEBUG, "time info %d-%d-%d %d:%d:%d \r\n",
                tmptmshow.tm_year, tmptmshow.tm_mon, tmptmshow.tm_mday, tmptmshow.tm_hour, tmptmshow.tm_min,
                tmptmshow.tm_sec);
#endif
                Debug_Printf(PRINT_LEVEL_LOG, "time sync by gnss.\r\n");
                once_time_sync = false;
            }

//        GPS_RMC_data = rmc_data;
        }
        char  longitude_my[15] = {0};
		char  latitude_my[15] = {0};
		char gpslen = 0;
		char gpslen1 = 0;
		char gpslen2 = 0;
		for(int i=0;i<15;i++)
		{
			if(buf[20+i] == ',')
			{
				gpslen1 += i;
				break;
			}
			latitude_my[i]=buf[20+i];
		}
		for(int i=0;i<15;i++)
		{
			if(buf[34+i] == ',')
			{
				gpslen2 += i;
				break;
			}
			longitude_my[i]=buf[34+i];
		}
		gpslen = gpslen1 + gpslen2;
		char gpsupload[24] = {0};
		strncpy(gpsupload, latitude_my, gpslen1);
		gpsupload[gpslen1] = ',';
		strncpy(&gpsupload[gpslen1+1], longitude_my, gpslen2);
//		Debug_Printf(PRINT_LEVEL_LOG,"                [%s]    [%s]      \r\n",latitude_my,longitude_my);
//		Debug_Printf(PRINT_LEVEL_LOG,"                [%s]          \r\n",gpsupload);
//		spp_protol_send_test(gpsupload , 24);
		strncpy(gpsuploadnow, gpsupload, 24); //更新当前定位数据

//		m_printf("%s\r\n",gpsuploadnow);


		 // 新增上报
		uint8_t gps_input[24] = {0};
//		uint8_t gpsuploadnow[24] = {0};
		memcpy(gps_input,gpsuploadnow,24);

		char *lat_str = strtok(gps_input, ",");
		char *lon_str = strtok(NULL, ",");

		double latitude = atof(lat_str);
		double longitude = atof(lon_str);

		int new_lat = (int)(latitude * 10000);
		int new_lon = (int)(longitude * 10000);

		char result[40];
		snprintf(result, sizeof(result), "%d,%d", new_lon, new_lat);

		if(SET_GPS_PRINTF == 2){
		m_printf("Converted Coordinates: %s\n", result);}

		snprintf(tt_gps, sizeof(tt_gps), "AT^LOCAINFO=%s\r\n", result);
		//结果打印
		if(SET_GPS_PRINTF == 2){
		m_printf("tt_gps: %s\n", tt_gps);}

    }
    else
    {
    	GpsState = 0;
    }
    }
/*****************************************************************************
 *Function   :       GPS_STATUS
 *Description:       GPS数据检测函数
 *****************************************************************************/
static GPS_STATUS gps_check(uint8_t *buf)
{
    GPS_STATUS ret = GPS_STATUS_CMD_INVAILD;
    uint32_t len = strlen((char const *) buf);
    if((memcmp(buf, "$BD", 3) == 0) || (memcmp(buf, "$GA", 3) == 0) || (memcmp(buf, "$GP", 3) == 0)
        || (memcmp(buf, "$GL", 3) == 0) || (memcmp(buf, "$GN", 3) == 0))
    {
        ret = gps_checksum(buf, len);
    }

    return ret;
}
/*****************************************************************************
 *Function   :       gps_decode
 *Description:       GNSS解码函数
 *****************************************************************************/
extern module_id_rcvtime_update(unsigned id, uint64_t time64);
extern uint8_t gps_reset_cnt;
extern uint8_t gps_reset_lock;
GPS_STATUS gps_decode(uint8_t *buf, uint8_t len)
{
    if((len > GPS_BUFF_LEN) || (strlen((char const *) buf) > GPS_BUFF_LEN))
    {
        return GPS_STATUS_LEN_ERR;
    }

    if(gps_check(buf) != GPS_STATUS_OK)
    {
        if(SET_GPS_PRINTF)
            Debug_Printf(PRINT_LEVEL_LOG,"gps check error!!!\r\n");
        return GPS_STATUS_ERR;
    }

    if(memcmp(&buf[3], "GGA", 3) == 0)
    {
        //gps_decode_gga(buf);
    }
    else if (memcmp(&buf[3], "RMC", 3) == 0)
    {
        gps_decode_rmc(buf);
        module_id_rcvtime_update(MODULE_LOST_ID_GPS, xTaskGetTickCount());
//        UpdateSboxStatus(SBOX_ST_GPSMODULE, 0);
    }
    else
    {
        return GPS_STATUS_CMD_INVAILD;
    }

    gps_reset_cnt = 0;
    gps_reset_lock = 0;

    return GPS_STATUS_OK;
}

/*****************************************************************************
 *Function   :       GNSS_test
 *Description:       接收GNSS数据并解码
 *****************************************************************************/
void gps_config();
extern uint8_t gps_reset_cnt;
extern uint8_t gps_reset_lock;
void GNSS_test()
{
    uint8_t cmd[151]= {0};
    //gnss_que_check_max();
    if(xQueueReceive(GPSCmdQueue, cmd, 1))
    {
      if(SET_GPS_PRINTF)
      {
        Debug_Printf(PRINT_LEVEL_LOG,"%s\r\n",cmd);
      }
      if((memcmp(cmd, "MXT", 3) == 0) || (memcmp(cmd, "$GNTXT", 5) == 0) )
      {
    	  gps_config();
    	  return;
      }
      if((memcmp(cmd, "$ACK", 4) == 0) || (memcmp(cmd, "FW", 2) == 0) || (memcmp(cmd, "HW", 2) == 0)
    	    		  ||  (memcmp(cmd, "P/N", 3) == 0))
	  {
    	  return;
      }
        if(gps_decode(cmd, strlen(cmd) != GPS_STATUS_OK))
        {
            //Debug_Printf(PRINT_LEVEL_DEBUG,"GNSS:%s  decode error\r\n",cmd);
        }
    }
}
void copyLow16Bit(uint32_t a, uint16_t* b) {
  *b = (short)(a & 0xFFFF);
}
///*****************************************************************************
// *Function   :       get_GPS_date
// *Description:       获得GNSS数据并保存传参中
// *Notes      :
// * @param[in] longitude   存储经度信息
// * @param[in] latitude    存储纬度信息
// * @param[in] altitude    存储高程信息
// * @return
//
// *****************************************************************************/
void get_GPS_date(uint32_t* longitude,uint32_t* latitude ,uint16_t * altitude)
{


  //Debug_Printf(PRINT_LEVEL_LOG,"GNSS:longitude   :%f   %f \r\n",GPS_RMC_data.Coordinates,GPS_RMC_data.latitude);
//  if(now_dbcdata.pos.longitude  && now_dbcdata.pos.latitude )
//
//  {
//    *longitude=now_dbcdata.pos.longitude;
//    *latitude=now_dbcdata.pos.latitude;
//    copyLow16Bit(now_dbcdata.pos.altitude,altitude);
//  }//date from gps
  if(GPS_RMC_data.Coordinates && GPS_RMC_data.latitude )

  {
   // Debug_Printf(PRINT_LEVEL_LOG,"GNSS:%s  decode error\r\n",cmd);
    //  Debug_Printf(PRINT_LEVEL_LOG,"GNSS2:longitude   :%f   %f \r\n",GPS_RMC_data.Coordinates,GPS_RMC_data.latitude);
    *longitude=(uint32_t)(GPS_RMC_data.Coordinates*100000);
    *latitude=(uint32_t)(GPS_RMC_data.latitude*100000);
     // Debug_Printf(PRINT_LEVEL_LOG,"GNSS3:longitude   :%u   %u \r\n",*longitude,*latitude);
    //*altitude=(uint16_t)(GPS_RMC_data.);

  }
  else
  {//old date
//    int i=0;
//    for(;i<5;i++)
//    {
//      if(msdevent_waning[i].msd.longitude)
//      {
//        *longitude=msdevent_waning[i].msd.longitude;
//        *latitude=msdevent_waning[i].msd.latitude;
//        copyLow16Bit(msdevent_waning[i].msd.altitude,altitude);
//        return;
//      }
//    }

  }

}


uint8_t gps_crc(uint8_t *data, uint8_t len)
{
    uint8_t cs = 0;
    for(int i = 1; i < (len); i++)
    {
        cs ^=  data[i];
    }
    return cs;
}

void gps_config()
{
    uint8_t sendcmd[50] = "";

    vTaskDelay(1000UL);
    char cmd5[50] = "$CFGMSG,0,0,1";  //NMEA消息 RMC 1s
    uint8_t cs = gps_crc(cmd5, strlen(cmd5));
    sprintf(sendcmd, "$CFGMSG,0,0,1*%02x\r\n", cs);
    GPS_UART_SEND(sendcmd, strlen(sendcmd));

    vTaskDelay(10UL);
    char cmd0[50] = "$CFGMSG,0,1,0";
    cs = gps_crc(cmd0, strlen(cmd0));
    sprintf(sendcmd, "$CFGMSG,0,1,0*%02x\r\n", cs);
    GPS_UART_SEND(sendcmd, strlen(sendcmd));
    memset(sendcmd, 0, 50);

    vTaskDelay(10UL);
    char cmd1[50]= "$CFGMSG,0,2,0";
    cs = gps_crc(cmd1, strlen(cmd1));
    sprintf(sendcmd, "$CFGMSG,0,2,0*%02x\r\n", cs);
    GPS_UART_SEND(sendcmd, strlen(sendcmd));
    memset(sendcmd, 0, 50);

    vTaskDelay(10UL);
    char cmd2[50] = "$CFGMSG,0,3,0";
    cs = gps_crc(cmd2, strlen(cmd2));
    sprintf(sendcmd, "$CFGMSG,0,3,0*%02x\r\n", cs);
    GPS_UART_SEND(sendcmd, strlen(sendcmd));
    memset(sendcmd, 0, 50);

    vTaskDelay(10UL);
    char cmd6[50] = "$CFGMSG,0,4,0";
    cs = gps_crc(cmd6, strlen(cmd6));
    sprintf(sendcmd, "$CFGMSG,0,4,0*%02x\r\n", cs);
    GPS_UART_SEND(sendcmd, strlen(sendcmd));
    memset(sendcmd, 0, 50);

    vTaskDelay(10UL);
    char cmd7[50] = "$CFGMSG,0,5,0";
    cs = gps_crc(cmd7, strlen(cmd7));
    sprintf(sendcmd, "$CFGMSG,0,5,0*%02x\r\n", cs);
    GPS_UART_SEND(sendcmd, strlen(sendcmd));
    memset(sendcmd, 0, 50);

    vTaskDelay(10UL);
    char cmd8[50] = "$CFGMSG,0,6,0";
    cs = gps_crc(cmd8, strlen(cmd8));
    sprintf(sendcmd, "$CFGMSG,0,6,0*%02x\r\n", cs);
    GPS_UART_SEND(sendcmd, strlen(sendcmd));
    memset(sendcmd, 0, 50);

//    vTaskDelay(10UL);
    char cmd9[50] = "$CFGMSG,0,7,0";
    cs = gps_crc(cmd9, strlen(cmd9));
    sprintf(sendcmd, "$CFGMSG,0,7,0*%02x\r\n", cs);
    GPS_UART_SEND(sendcmd, strlen(sendcmd));
    memset(sendcmd, 0, 50);

//    vTaskDelay(10UL);
    char cmd10[50] = "$CFGMSG,0,8,0";
    cs = gps_crc(cmd10, strlen(cmd10));
    sprintf(sendcmd, "$CFGMSG,0,8,0*%02x\r\n", cs);
    GPS_UART_SEND(sendcmd, strlen(sendcmd));
    memset(sendcmd, 0, 50);

}

/*****************************************************************************
 *Function   :       GNSS_Task
 *Description:       GNSS任务调度函数
 *****************************************************************************/
extern int copytoboot(int update_retry);
extern void BackupCopy();
extern void scm_rst();
extern bool tt_reset_flag;
extern bool sys_reset_flag;
extern uint64_t atd_now_time; //atd响应的时刻
extern uint64_t atd_rcv_time; //app下发atd的时刻
extern uint8_t atd_timeout_cunt;//连续超时次数
extern uint8_t app_ATDed;//是否打过电话标志
extern uint8_t callstate ;
extern MSD_STATE_t gSmsSendState;
extern int gSmsSendTime;
extern void dcache_deinit();
extern uint8_t link_select;
extern uint8_t linkchange_ctrl;
extern int lwip_tcp_link1(void);
uint8_t run_flag = 1,boot_run_flag = 1;
extern uint8_t StayInBattery;
int ecall_trigger_crash_time = 0;
extern AT_INFO_T at_info;
extern void HTDM1310_CFUN(uint8_t val);

uint8_t bt_reset_cnt = 0;
uint8_t gps_reset_cnt = 0;
uint8_t bt_moudle_curretn_error = 0;
uint8_t gps_moudle_curretn_error = 0;

uint8_t bt_reset_flag = 0;
uint8_t gps_reset_flag = 0;

int bt_reset_time = 0;
int gps_reset_time = 0;

uint8_t tt_sim_reset_cnt = 0;

uint8_t gps_reset_lock = 0;
uint8_t bt_reset_lock = 0;

uint8_t sbox_ota_flag = 0;//向app上报ota状态
extern uint8_t sim_tmp_status;
extern void bt_uart_ota(uint32_t size);
int gps_send_cmd_cnt = 0;
extern uint8_t uds_diag_log_flag;
extern void dumpuds_log();
extern uint8_t uds_fatreinit;
extern void fatfs_reinit();
extern void log_init();
extern int uds_flash_error_time;
void GNSS_Task(void* pvParameters)
{

    Debug_Printf(PRINT_LEVEL_LOG,"GNSS_Task running. task name:%s\r\n",pcTaskGetName(NULL));

    gps_cmd_queue_init();

    gps_uart_init();
    PowerCtrlX(GPS_PWR_EN,ON); //
   // PowerCtrlX(GPS_PWR_EN, 1);

    //if(PamBuffer.sys_param.rebootcount <= 1)
    {

       gps_config();

    }

//    UpdateSboxStatus(SBOX_ST_GPSMODULE, 1);

    BOOT_VERSION version = {0};
    ReadIntWorkFlash(&version,BOOT_VERSION_BASE,sizeof(BOOT_VERSION));
    Debug_Printf(PRINT_LEVEL_LOG,"btl_version:%s %s\r\n",version.major_ver,version.minor_ver);

    while (1)
    {
       GNSS_test();

       if((uds_fatreinit == 1) && (xTaskGetTickCount() > (uds_flash_error_time + (120 * 1000))))
       {
    	   uds_fatreinit = 2;
    	   fatfs_reinit();
    	   log_init();
       }

       if((uds_diag_log_flag == 1) && (xTaskGetTickCount() > 5000))
       {
    	   dumpuds_log();
    	   uds_diag_log_flag = 0;
       }

       gps_send_cmd_cnt++;

       if(gps_reset_cnt > 0 && (gps_send_cmd_cnt % 50 == 0))
       {
    	   gps_config();
    	   Debug_Printf(PRINT_LEVEL_LOG,"gps reset cnt %d, send cmd awake gps.\r\n",gps_reset_cnt);
       }

       if((sim_tmp_status == 1) && (tt_sim_reset_cnt == 0))
       {
    	    ++tt_sim_reset_cnt;
			Debug_Printf(PRINT_LEVEL_LOG, "tt sim is error, tt reset.\n" );
			m_log("tt sim is error, reset tt.\n");
			tt_reset_flag = true;
       }

       if((1 == bt_moudle_curretn_error) && (bt_reset_cnt < 2) && ((xTaskGetTickCount() - bt_reset_time) > 75000)
    		   && (bt_reset_lock == 0))
       {
    	    bt_reset_time = xTaskGetTickCount();
    	    bt_reset_cnt++;
    	    bt_moudle_curretn_error = 0;
			Debug_Printf(PRINT_LEVEL_LOG, "bt moudle at timeout, bt reset.\n" );
			m_log("bt moudle at timeout, bt reset.\n");
			bt_reset_flag = 1;

			PowerCtrlX(BT_PWR_EN, 0);
			vTaskDelay(500UL);
			PowerCtrlX(BT_PWR_EN, 1);
			if(bt_reset_cnt == 2)
			{
				bt_reset_lock = 1;
			}
//			bt_reset_flag = 0;
       }

       if((1 == bt_reset_flag) && (xTaskGetTickCount() - bt_reset_time) > 6000)
       {
    	   bt_reset_flag = 0;
       }

       if((1 == gps_moudle_curretn_error) && (gps_reset_cnt < 2) && ((xTaskGetTickCount() - gps_reset_time) > 75000)
    		   && (gps_reset_lock == 0))
       {
    	    gps_reset_time = xTaskGetTickCount();
    	    gps_reset_cnt++;
    	    gps_moudle_curretn_error = 0;
			Debug_Printf(PRINT_LEVEL_LOG, "gps moudle at timeout, gps reset.\n" );
			m_log("gps moudle at timeout, gps reset.\n");
			gps_reset_flag = 1;

			PowerCtrlX(RESET_GPS, 1);
			vTaskDelay(50UL);
			PowerCtrlX(RESET_GPS, 0);
//			vTaskDelay(100UL);
//
//			gps_reset_flag = 0;
			if(gps_reset_cnt == 2)
			{
				gps_reset_lock = 1;
			}
       }

       if((1 == gps_reset_flag) && (xTaskGetTickCount() - gps_reset_time) > 6000)
       {
    	   gps_reset_flag = 0;
       }

		if((StayInBattery == 1) && (at_info.cfun != 1))
		{
			/* 触发一次碰撞后，防止后续模组等异常CFUN0，进行补发CFUN1 */
			if((xTaskGetTickCount() - ecall_trigger_crash_time) > 10000)
			{
				HTDM1310_CFUN(1);

				ecall_trigger_crash_time = xTaskGetTickCount();
				Debug_Printf(PRINT_LEVEL_LOG, "trigger crash ecall, cfun is not 1, do cfun 1.\n" );
				m_log("trigger crash ecall, cfun is not 1, do cfun 1.\n");
			}
		}

       if((MSD_ST_INIT == gSmsSendState) && (0 != gSmsSendTime) && (xTaskGetTickCount() - gSmsSendTime > 45000))
       {
    	   gSmsSendState = MSD_ST_ERROR;
    	   Debug_Printf(PRINT_LEVEL_LOG, "send message error!!!. by timeout 45s\r\n");
    	   m_log("send message error!!!. by timeout 45s\r\n");
       }
       else if((MSD_ST_INIT != gSmsSendState) && (0 != gSmsSendTime))
       {
    	   gSmsSendState = MSD_ST_INIT;
    	   gSmsSendTime = 0;
       }

       if(tt_reset_flag == true)
       {
    	   tt_reset_flag = false;
    	   m_log("(gnss)do tt_reset!\r\n");
    	    scm_rst();
       }
       if((app_ATDed==1)&&(callstate == 0))
		{
			app_ATDed=0;//如果收到atd，则挂断时清除
		}
       if(app_ATDed==1)
		{
    	   atd_rcv_time = xTaskGetTickCount();//收到ATD时记录时刻
		}
       if(sys_reset_flag == true)
       {
    	   m_log("(gnss)do sys_reset!\r\n");
    	   sys_reset_flag = false;
           	sys_reset();
       }
       /**********车机app是否断开连接检查**********/
       if(checklink())
       {
       }
       else
       {
    	   //通话状态检查
    	   if((link_select != 2) && (1 == callstate))//如果在通话就先挂
			{
				m_printf("\n**link down,do clear!**\r\n");
				m_log("\n**link down,do clear!**\r\n");
				UihFrameCreate("AT+CHUP\r\n", sizeof("AT+CHUP\r\n"));
				vTaskDelay(500UL);
				callstate = 0;
				linkchange_ctrl = 1;
			}

    	   //注网状态管理


//       		 m_printf("tcp link1 down\r\n");
       }

       /****************************************/
       if((1 == update_flag) ||     /*bt ota*/
		   (1 == tt_moudle_ota) ||  /*tt ota*/
		   (1 == PamBuffer.BootValid) ||      /*boot ota*/
		   (1 == PamBuffer.Appvalid) ||       /*app ota*/
		   (2 == PamBuffer.BootValid) ||      /*boot ota*/
		   (2 == PamBuffer.Appvalid)          /*app ota*/
    		   )
       {
    	   sbox_ota_flag = 1;
       }
       else
       {
    	   sbox_ota_flag = 0;
       }
//       		 m_printf("tcp link1 up\r\n");
       /*焦点切换状态同步*/
//       if((callstate == 0)&&(linkchange_ctrl == 2))
//       {
//    	   linkchange_ctrl=1;
//       }

#if 1   //BackUp  备份
	if((PamBuffer.BackUpValid == 0x00 || PamBuffer.BackUpValid == 0x01) && xTaskGetTickCount() > 45 * 1000)  //45s 后在开始拷贝
	{
        Debug_Printf(PRINT_LEVEL_LOG,"\r\n\r\nBackUp Curretn APP start. %d\r\n", xTaskGetTickCount());

        if(memcmp(PamBuffer.BackUpAppHash256, PamBuffer.AppHash256, 32))
        {
            Debug_Printf(PRINT_LEVEL_LOG,"BackUpAppHash256 diff.\r\n");
            PamBuffer.BackUpValid = 0x01;
			
            BOOT_VERSION ex_version = {0};
			read_workflash(&ex_version,BOOT_VERSION_EX_BASE,sizeof(BOOT_VERSION));
			if(memcmp(ex_version.major_ver,"BOOT V0.00",6) != 0)
			{
				Debug_Printf(PRINT_LEVEL_LOG,"exbootcode not valid\r\n");
				extern int copytoexboot();
				copytoexboot();
			}
            vTaskDelay(1000UL);

            extern void BackupCopy();

            BackupCopy();

            PamBuffer.BackUpValid = 0x02;
            memcpy(PamBuffer.BackUpAppHash256, PamBuffer.AppHash256, 32);
			write_param();
        }
        else
        {
            Debug_Printf(PRINT_LEVEL_LOG,"BackUpAppHash256 same.\r\n");
			PamBuffer.BackUpValid = 0x02;   //app备份完成后改为 02; 00是有效; 01是备份中
			write_param();
        }
		Debug_Printf(PRINT_LEVEL_LOG,"BackUp Curretn APP end. %d\r\n\r\n", xTaskGetTickCount());

//		if(PamBuffer.BootValid == 0x01 /*&& AllIsOk_GoToUpdateBoot*/)
//		{
//			Debug_Printf(PRINT_LEVEL_LOG,"update copy booy start. %d\r\n", xTaskGetTickCount());
//			if(memcpy(PamBuffer.BootHash256, PamBuffer.BootLastHash256, 32))
//			{
//				Debug_Printf(PRINT_LEVEL_LOG,"BootHash256 diff.\r\n");
//				copytoboot();
//
//				memcpy(PamBuffer.BootLastHash256, PamBuffer.BootHash256, 32);
//				WriteIntWorkFlash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
//			}
//			else
//			{
//				Debug_Printf(PRINT_LEVEL_LOG,"BootHash256 same.\r\n");
//	//			PamBuffer.BootValid = 0x02;   //APP升级后改为 02; 01是有效; 00是无效
//				WriteIntWorkFlash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
//			}
//			Debug_Printf(PRINT_LEVEL_LOG,"update copy boot end. %d\r\n", xTaskGetTickCount());
//
////			AllIsOk_GoToUpdateBoot = 0;
//		}
	}
#endif
#if 1 //boot update

    if((PamBuffer.BootValid == 0x01 || PamBuffer.BootValid == 0x02) && xTaskGetTickCount() > 12 * 1000)   //20s 后在开始升级
    {
        Debug_Printf(PRINT_LEVEL_LOG,"\r\n\r\nupdate copy boot start. %d\r\n", xTaskGetTickCount());
        // if(memcmp(PamBuffer.BootHash256, PamBuffer.BootLastHash256, 32))
        // {
        //     Debug_Printf(PRINT_LEVEL_LOG,"BootHash256 diff.\r\n");
            vTaskDelay(800UL);
            PamBuffer.BootValid = 0x02;
            // copytoboot();
            const int max_retry = 4;           // 最大重试次数
			int retry_count = 0;           // 重试次数
            dcache_deinit();
            while (copytoboot(retry_count) != 0 && retry_count++ < max_retry)//读
			{
				vTaskDelay(500UL);
				Debug_Printf(PRINT_LEVEL_LOG,"update fail retry %d\r\n", retry_count);
			}
            
            PamBuffer.BootValid = 0x03;   //APP升级后改为 03; 01是有效; 00是无效;02是升级中
            memcpy(PamBuffer.BootLastHash256, PamBuffer.BootHash256, 32);
            write_param();
        // }
        // else
        // {
        //     Debug_Printf(PRINT_LEVEL_LOG,"BootHash256 same.\r\n");
        //     PamBuffer.BootValid = 0x03;   //APP升级后改为 03; 01是有效; 00是无效;02是升级中
        //     write_param();
        // }
        Debug_Printf(PRINT_LEVEL_LOG,"update copy boot end. %d\r\n\r\n", xTaskGetTickCount());
        uds_diag_dtc_clear();//防止升级结束未响应dtc清除
        // AllIsOk_GoToUpdateBoot = 0;
    }
    else if (boot_run_flag == 1 && xTaskGetTickCount() > 30 * 1000)
    {
        boot_run_flag = 0;
        if (memcmp(version.major_ver,"BOOT V0.00",6) == 0)
        {
            Debug_Printf(PRINT_LEVEL_LOG,"boot version is normal\r\n");
            m_log("boot version is normal\r\n");
        }
        else
        {
            Debug_Printf(PRINT_LEVEL_LOG,"btl_version:%s %s\r\n",version.major_ver,version.minor_ver);
            Debug_Printf(PRINT_LEVEL_LOG,"boot version is abnormal\r\n");
            m_log("boot version is abnormal\r\n");
            PamBuffer.BootValid = 0x01;   //APP升级后改为 03; 01是有效; 00是无效;02是升级中
            write_workflash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
        }
    }

    if((PamBuffer.Btvalid == 0x01 || PamBuffer.Btvalid == 0x02 || PamBuffer.Btvalid == 0x0B) && xTaskGetTickCount() > 75 * 1000 && bt_upg_flag)// 120s后升级蓝牙
   	{
   		bt_upg_flag = 0;//一次唤醒/启动周期仅执行一次蓝牙升级
   		Debug_Printf(PRINT_LEVEL_LOG,"\r\n\r\nupdate bt start. %d\r\n", xTaskGetTickCount());
   		//if(memcmp(PamBuffer.BtHash256, PamBuffer.BtLastHash256, 32))
   		{
   			//Debug_Printf(PRINT_LEVEL_LOG,"BtHash256 diff.\r\n");
   			if(PamBuffer.Btvalid == 0x0B)
   			{

   			}
   			else
   			{
   				PamBuffer.Btvalid = 0x02;
   			}
   			vTaskDelay(1000UL);

   			// //重启蓝牙
   			// PowerCtrlX(BT_PWR_EN,ON);
   			// vTaskDelay(1300UL);
   			// PowerCtrlX(BT_PWR_EN,OFF);
   			// vTaskDelay(300UL);
   			bt_uart_ota(PamBuffer.BtFileSize);
   		}
   		// else
   		// {
   		// 	Debug_Printf(PRINT_LEVEL_LOG,"BtHash256 same.\r\n");
   		// 	PamBuffer.Btvalid = 0x04;   //APP升级后改为 04; 01是有效; 00是无效;02是已发送升级请求;03是升级流程已走完，待打印
   		// 	write_workflash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));

   		//     Debug_Printf(PRINT_LEVEL_LOG,"update bt end. %d\r\n\r\n", xTaskGetTickCount());
   		// }
   	}
    else if (PamBuffer.Btvalid == 0x03)
    {
//        memcpy(PamBuffer.BtLastHash256, PamBuffer.BtHash256, 32);
	   PamBuffer.Btvalid = 0x04;   //APP升级后改为 04; 01是有效; 00是无效;02是已发送升级请求;03是升级流程已走完，待打印
//        write_workflash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
	   write_param();

	   Debug_Printf(PRINT_LEVEL_LOG,"update bt end. %d\r\n\r\n", xTaskGetTickCount());
    }

    if((PamBuffer.ScmValid == 0x01 || PamBuffer.ScmValid == 0x02 || PamBuffer.ScmValid == 0x0B) && xTaskGetTickCount() > 90 * 1000 && scm_upg_flag)
    {
//    	if(PamBuffer.Btvalid == 0x00 || PamBuffer.Btvalid == 0x03 || PamBuffer.Btvalid == 0x04)
    	{
    		scm_upg_flag = 0;//一次唤醒/启动周期仅执行一次天通升级

    		if(PamBuffer.ScmValid == 0x0B)
    		{

    		}
    		else
    		{
    			PamBuffer.ScmValid = 0x02;
    		}
   			vTaskDelay(1000UL);

			set_scmup_filesize(PamBuffer.ScmFileSize);
   			scmup_start();
   		    m_printf("scm update start\r\n");
    	}
    }

    if (run_flag == 1 && xTaskGetTickCount() > 10 * 1000)
    {
        run_flag = 0;
        BackUp_Info data1 = {0x00};
        BackUp_write(&data1);
        Debug_Printf(PRINT_LEVEL_LOG,"\r\n\r\nbackup flag ok. %d\r\n", xTaskGetTickCount());
    }
#endif
        vTaskDelay(200UL);
    }
}
