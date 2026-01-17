#ifndef RTC_INTERFACE_H_
#define RTC_INTERFACE_H_



typedef struct rtc_time {
    uint32_t tm_sec;   /* seconds, 0~61 */
    uint32_t tm_min;   /* minutes, 0~59 */
    uint32_t tm_hour;  /* hour, 0~23 */
    uint32_t tm_mday;  /* day, 1~31 */
    uint32_t tm_mon;   /* month, 0~11 */
    uint32_t tm_year;  /* years since 1900 */
}RTC_TIME;

extern void rtc_init_interface(void);
extern int rtc_time_get_interface(RTC_TIME *ptm);
extern int rtc_time_set_interface(RTC_TIME *ptm);

//int rtc_time_get_interface(struct rtc_time *ptm);

/* RTC instance used - 0 */
#define RTC_INST 0U
/* RTC timeout period - equivalent to 32768 * (1 / 32.768KHz) = 1 s */
#define RTC_PERIOD 32768u



#endif /* RTC_INTERFACE_H_ */
