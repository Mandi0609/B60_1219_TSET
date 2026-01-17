

#include "global.h"
#include "../interface/rtc/rtc_interface.h"
#include "rtc.h"

static const struct app_rtc_time default_time = {0,0,0,1,1,2000};

#define YEAR_RANGE_START (1970U)
static const uint16_t MONTH_DAYS[] = {0U, 0U, 31U, 59U, 90U, 120U, 151U, 181U, 212U, 243U, 273U, 304U, 334U};
static bool IsYearLeap(uint16_t year)
{
    bool returnValue;
    /* Check if yearLeap */
    if ((((year % 4U) == 0U) && ((year % 100U) != 0U)) || ((year % 400U) == 0U))
    {
        returnValue = true;
    }
    else
    {
        returnValue = false;
    }
    /* Return the exit code */
    return returnValue;
}
unsigned int Rtc_ConvertTimeDateToSeconds(const struct app_rtc_time *timeDate)
{

    /* Declare local variables */
    uint16_t year;
    uint32_t seconds = 0;

    /* Convert years to seconds */
    seconds = (uint32_t)(365 * (uint32_t)(86400));
    seconds *= ((uint32_t)timeDate->tm_year - YEAR_RANGE_START);

    /* Add the seconds from the leap years */
    for (year = YEAR_RANGE_START; year < timeDate->tm_year; year++)
    {
        if (IsYearLeap(year))
        {
            seconds += 86400;
        }
    }

    /* If the current year is leap and 29th of February has passed, add
     * another day to seconds passed.
     */
    if ((IsYearLeap(year)) && (timeDate->tm_mon > 2U))
    {
        seconds += 86400;
    }

    /* Add the rest of the seconds from the current month */
    seconds += MONTH_DAYS[timeDate->tm_mon] * 86400;
    /* Add the rest of the seconds from the current day */
    seconds += (uint32_t)(((uint32_t)timeDate->tm_mday - 1U) * (uint32_t)86400);
    /* Add the rest of the seconds from the current time */
    seconds += (uint32_t)(((uint32_t)timeDate->tm_hour * 3600)   + \
                           ((uint32_t)timeDate->tm_min * 60) + \
                            (uint32_t)timeDate->tm_sec);
    return seconds;
}

extern uint8_t g_sleep_flag;
int rtc_time_get(struct app_rtc_time *app_tm)
{
	if(1 == g_sleep_flag)
	{
		return;
	}
//	RTC_TIME tm;
//	rtc_time_get_interface(&tm);
//		app_tm->tm_year = tm.tm_year;
//		app_tm->tm_mon = tm.tm_mon;
//		app_tm->tm_mday = tm.tm_mday;
//		app_tm->tm_hour = tm.tm_hour;
//		app_tm->tm_min = tm.tm_min;
//		app_tm->tm_sec = tm.tm_sec;

	CTime tmr;
	PCF85163_getTime(&tmr);
	app_tm->tm_year = tmr.nYear+2000;
	app_tm->tm_mon = tmr.nMonth;
	app_tm->tm_mday = tmr.nDay;
	app_tm->tm_hour = tmr.nHour;
	app_tm->tm_min = tmr.nMin;
	app_tm->tm_sec = tmr.nSec;
}
  

int rtc_time_set(struct app_rtc_time *app_tm)
{
	if(1 == g_sleep_flag)
	{
		return;
	}
//	RTC_TIME tm;
//	tm.tm_year = app_tm->tm_year;
//	tm.tm_mon = app_tm->tm_mon;
//	tm.tm_mday = app_tm->tm_mday;
//	tm.tm_hour = app_tm->tm_hour;
//	tm.tm_min = app_tm->tm_min;
//	tm.tm_sec = app_tm->tm_sec;
//
//    rtc_time_set_interface(&tm);

	CTime tmr = {0};
	tmr.nYear = app_tm->tm_year;
	tmr.nMonth = app_tm->tm_mon;
	tmr.nDay = app_tm->tm_mday;
	tmr.nHour = app_tm->tm_hour;
	tmr.nMin = app_tm->tm_min;
	tmr.nSec = app_tm->tm_sec;
	PCF85163_setTime( tmr ,1 );
}

void rtc_init(void)//ecall Óë dbgµ÷ÓÃ
{
	i2c_init();
	PCF85163_getVL();
//    rtc_init_interface();

}

