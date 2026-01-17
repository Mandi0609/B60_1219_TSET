#ifndef RTC_H_
#define RTC_H_

#include "exrtc.h"

struct app_rtc_time {
    uint32_t tm_sec;   /* seconds, 0~61 */
    uint32_t tm_min;   /* minutes, 0~59 */
    uint32_t tm_hour;  /* hour, 0~23 */
    uint32_t tm_mday;  /* day, 1~31 */
    uint32_t tm_mon;   /* month, 0~11 */
    uint32_t tm_year;  /* years since 1900 */
};
int rtc_time_get(struct app_rtc_time *ptm);
int rtc_time_set(struct app_rtc_time *ptm);
unsigned int Rtc_ConvertTimeDateToSeconds(const struct app_rtc_time *timeDate);

#endif
