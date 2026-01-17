
#include "global.h"
#include "rtc_interface.h"
#include "Rtc_Ip.h"







/**
 * @brief 将给定时间转为tick写入RTC_L/H
 *
 * @param rtc_cfg
 * @param argv
 * @return int
 */
static int rtc_time_set(RTC_TIME * tm)
{
	Rtc_Ip_TimedateType time;
    int ret = -1;


    time.year = tm->tm_year;
    time.month = tm->tm_mon;
	time.day = tm->tm_mday;
	time.hour = tm->tm_hour;
	time.minutes = tm->tm_min;
	time.seconds = tm->tm_sec;


     /* 设置当前时间 ，实则配置rtc比较值 */
    ret =	Rtc_Ip_SetTimeDate(RTC_INST, &time);

    if (ret == RTC_IP_ERROR) {
        Debug_Printf(PRINT_LEVEL_LOG, "%s ret set time fialed\r\n", __func__);
        return ret;
    }
    Debug_Printf(PRINT_LEVEL_LOG, "time set %d-%d-%d %d:%d:%d\r\n",
                tm->tm_year, tm->tm_mon, tm->tm_mday, tm->tm_hour, tm->tm_min,
                tm->tm_sec);

    return 0;
}


/*****************************************************************************
 *Function   :rtc_time_get_interface
 *Description:rtc时间获取
 *Notes      :
 * @param[out]             rtc配置结构体rtc_time
 *****************************************************************************/
int rtc_time_get_interface(RTC_TIME *ptm)
{
	Rtc_Ip_TimedateType nowtime;

    /* RTC获取当前时间 */
    Rtc_Ip_GetTimeDate(RTC_INST, &nowtime);
    ptm->tm_year = nowtime.year;
	ptm->tm_mon = nowtime.month;
	ptm->tm_mday = nowtime.day;
	ptm->tm_hour = nowtime.hour;
	ptm->tm_min = nowtime.minutes;
	ptm->tm_sec = nowtime.seconds;
    return 0;
}
/*****************************************************************************
 *Function   :rtc_time_set_interface
 *Description:rtc时间设置
 *Notes      :
 * @param[in]             rtc配置结构体rtc_time
 *****************************************************************************/
int rtc_time_set_interface(RTC_TIME *ptm)
{
    int ret = -1;

    ret = rtc_time_set(ptm);

    if (ret < 0) {
        Debug_Printf(PRINT_LEVEL_LOG, "%s ret set time fialed\r\n", __func__);
        return ret;
    }

    return 0;
}

/*****************************************************************************
 *Function   :rtc_init_interface
 *Description:rtc初始化为默认
 *****************************************************************************/
void rtc_init_interface(void)
{
	uint32_t RTCCNT_S = rtcBase[0]->RTCCNT/1000;
	Rtc_Ip_TimedateType RTC_DAY;
	Rtc_Ip_ConvertSecondsToTimeDate(&RTCCNT_S, &RTC_DAY);
	/* 初始化RTC */
	Rtc_Ip_Init(RTC_INST, &RTC_0_InitConfig_PB);
	/* 配置中断，API匹配中断 */
	Rtc_Ip_EnableInterrupt(RTC_INST, RTC_IP_ROLLOVER_INTERRUPT);

	Rtc_Ip_StartCounter(RTC_INST);
//	/* 设置当前时间 ，实则配置rtc比较值 */
	Rtc_Ip_SetTimeDate(RTC_INST, &RTC_DAY);

}

/**
* @brief        Rtc notification called by the configured channel periodically
* @details      RTC API比较值匹配回调函数
*/
void RtcNotification(void)
{

}
