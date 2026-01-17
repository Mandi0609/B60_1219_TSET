/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved.
 * FilePath   : app/can_mgr/can_busoff.c
 * Date       : 2022-08-06 14:38:34
 * Author     :
 * Description:
*************************************************************************/
#include <stdio.h>
#include <FreeRTOS.h>
#include "global.h"
#include <task.h>
//#include "sdrv_rtc.h"
//#include "rtc_cfg.h"
#include "can_busoff.h"
#include "can_nm_autosar.h"
#include "can_nm_autosar.h"

//DECLARE_CAN_MBOX(canbusoff);

extern unsigned int time_msec( void );
extern char can_busoff_flag[1];
extern int time_leftms(unsigned time);
static unsigned char stopCansend = 0;

//static can_mbox_t *const __mbox = LNKTBL_NODE(can_mbox, canbusoff);
#define STATE_Z                 0
#define STATE_OK            (1<<0)
#define STATE_BUSOFF        (1<<1)
#define STATE_ERR           (1<<2)
#define STATE_LOST          (1<<3)
#define STATE_RECEIVE       (1<<6)
#define STATE_SEND          (1<<7)

//extern char get_can_busoff_flag(int port);
//extern rtctm_t* rtc_time(rtctm_t *time);

CAN_RECOVER_STRATEGY str_canport_recover[CFG_CANIO_MAX_PORT];

void can_recover_jl0(int handle);
//static void can_recover_jl1(int handle);

volatile uint32_t timervalue[CFG_CANIO_MAX_PORT] = {0};

/*************************************************************************
 * function:    can_recover_init
 * description:
 * param:       (void)
 * return:      (void)
*************************************************************************/
void can_recover_init(void)
{

}

/*************************************************************************
 * function:    startCanSend
 * description:
 * param:       (unsigned char) a
 * return:      (void)
*************************************************************************/
void startCanSend(unsigned       char a)
{
    stopCansend &= ~a;

    return;
}

/*************************************************************************
 * function:    stopCanSend
 * description:
 * param:       (unsigned char) a
 * return:      (void)
*************************************************************************/
void stopCanSend(unsigned       char a)
{
    stopCansend |= a;

    return;
}

/*************************************************************************
 * function:    get_can_send_enable_st
 * description:
 * param:       (void)
 * return:      (unsigned char)
*************************************************************************/
unsigned char get_can_send_enable_st(void)
{
    return stopCansend;
}

static int count_busoff_port[CFG_CANIO_MAX_PORT] = {0};


int get_cnt_busoff()
{
	return count_busoff_port[0];
}

void set_cnt_busoff()
{
	count_busoff_port[0]++;
}

/*************************************************************************
 * function:    can_recover_jl0
 * description:
 * param:       (int) handle
 * return:      (void)
*************************************************************************/
void can_recover_jl0(int handle)
{

    str_canport_recover[0].cL1ToL2++;

    if (str_canport_recover[0].cL1ToL2 <= L1TOL2)
    {
        if (str_canport_recover[0].cL1ToL2 == L1TOL2)
        {
        	Debug_Printf(PRINT_LEVEL_LOG,"enter slow .\r\n");
            timervalue[0] = L2RECOVER;
        }
        else
        {

        }
    }
    else
    {

    }
}

//static volatile signed char can_busoff_flag[3] = { 0, 0, 0};
/*************************************************************************
 * function:    can_busoff_manage_jl
 * description:
 * param:       (uint8_t) port
 * param:       (uint8_t) state
 * return:      (void)
*************************************************************************/
extern TimerHandle_t timer2;
void can_busoff_manage_jl(uint8_t port, uint8_t state)
{
    if (STATE_BUSOFF == state)
    {
        if (1 != can_busoff_flag[port])
        {
            #if 1
            stopCanSend(STATE_BUSOFF);
            #endif
            Debug_Printf(PRINT_LEVEL_LOG,"can is in BUSOFF\r\n");
            can_busoff_flag[port] = 1;
            timervalue[port] = L1RECOVER;
        }
/**
        can设备初始化。
        can_init(port, can_baud.baud[port]);
**/
        count_busoff_port[port]++;

    }
    else if(STATE_SEND == state)
    {
        if (can_busoff_flag[port] == 1)
        {
            can_busoff_flag[port] = 0;
            timervalue[port] = 0;
            #if 1
            Debug_Printf(PRINT_LEVEL_LOG,"can exit BUSOFF\r\n");
            startCanSend(STATE_BUSOFF);
            #endif

            count_busoff_port[port] = 0;
            str_canport_recover[port].cL1ToL2 = 0;

        }
    }
}

//void can_busoff(void* pvParameters)
//{
//	Debug_Printf(PRINT_LEVEL_LOG,"BusOffTask Running\r\n");
//    static unsigned int time[3] = {0};
//    static int i;
//    //INFOR("busOFF");
//    int ret = 0;
//    //unsigned char buff[8] = {0};
//
//    while(1)
//    {
//        //evaction_sleep(100);
//        //event_no = 0;
//        if((cantx_status(0) & STAT_BUSOFF) > 0)// || can_busoff_flag[0] == 1)
//        {
//        	vTaskDelay(50UL);
//            /* can设备初始化。*/
//            can_busoff_manage_jl(0, STATE_BUSOFF);
//        }
//
////        if (get_can_busoff_flag(0) == 1)
////        {
////            vTaskDelay(10UL);
////        }
//
//        for (i=0; i < CFG_CANIO_MAX_PORT; i++)
//        {
//            if (timervalue[i] != 0)
//            {
//                if (time[i] == 0)
//                    time[i] = time_msec() + timervalue[i];
//                if (time_leftms(time[i]) == 0)
//                {
//                    //if (nm_osek_can_send_en(0) == 1)
//                    if (!(cantx_status(0) & STAT_SILENT))
//                    {
//                        if (0 == i)
//                        {
//                            can_recover_jl0(0);
//                            time[i] = time_msec() + timervalue[i];
//
//                            //memset(buff, 0, sizeof(buff));
//                            //can_report_0x62F(buff);
//
//                            //ret = cantx_wait(__mbox, 1, 0, 0x551, buff, 8, 50);
//                            //DEBUG("~~~~1 : %d", ret);
//
//                            //if ((EACCES == ret) && (cantx_status(0) & STAT_BUSOFF))
//                            if (cantx_status(0) & STAT_BUSOFF)
//                            {
//                            	static uint8_t cnt = 0;
//                            	cnt++;
//                            	if(cnt > 20)
//                            	{
//                            		Debug_Printf(PRINT_LEVEL_LOG,"[can_busoff] state : %d\r\n", cantx_status(0));
//                            		cnt = 0;
//                            	}
//                                //Debug_Printf(PRINT_LEVEL_LOG,"~~~~2 : %d\r\n", cantx_status(0));
//                            }
//                            else
//                            {
//                                time[i] = 0;
//                                can_busoff_manage_jl(0, STATE_SEND);
//                            }
//                        }
//                    }
//                }
//            }
//        }
//
//        vTaskDelay(10UL);
//
//    }
//}

/****
return , 0:不处于can busoff，1：处于can busoff, 2 fail

****/
char get_can_busoff_flag(int port)
{
    if (port >= CFG_CANIO_MAX_PORT)
    {
        return 2;
    }
    return can_busoff_flag[port];
}

