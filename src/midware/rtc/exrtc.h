#ifndef EXRTC_H_
#define EXRTC_H_

typedef struct
{
   int nYear;
   int nMonth;
   int nWeek;
   int nDay;
   int nHour;
   int nMin;
   int nSec;
} CTime;

extern bool PCF85163_getTime(CTime *tm);
extern void PCF85163_setTime(CTime tm,int isAutoCalcWeek);
extern int i2c_init(void);
extern uint8_t PCF85163_getVL();
#endif
