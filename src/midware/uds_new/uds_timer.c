/************************************************************************
 file:         timer.c
 description:  the source file of hard timer function implementation
 date:         2016/1/6
 copyright:    Wuhan Intest Electronic and technology Co.,Ltd
 author        liuzhongwen
 ************************************************************************/

#include "can_api.h"
//#include <ftm_hal.h>
//#include <ipc_spi.h>
//#include <osif.h>
//#include <softrtc.h>
//#include <stdbool.h>
#include <string.h>
#include "uds_timer.h"
//#include <mid/kernel/kernel.h>

TIMER_CTX *timer_ctx;
//static ftm_state_t ftmStateStruct[TIMER_NUM];

extern unsigned int rtc_isset;
extern void htimer_irq_handler(void);
extern void ltimer_irq_handler(void);

/* ��������l��ʱ��ʧЧ */
static int ltimer_test_flag = 1;
unsigned int ltimer_cnt = 0;

/* !!!note: you must make sure that there is no block function is called(include printf)
 in the timeout function */
int htimer_create(timeout_handler timeout, int cycle)
{
    uint8_t sn;
    TIMER_CTX *ctx;

    ctx = timer_ctx;

    if ((ctx->create_cnt >= TIMER_MAX_CNT) || (NULL == timeout))
    {
        return -1;
    }

    sn = ctx->create_cnt;
    //ctx->timeout[handle] = timeout;
    
    //TimerHandle_t tmp = xTimerCreate(NULL, pdMS_TO_TICKS(cycle), pdTRUE, 0, timeout);    // ������ʱ�����
    //ctx->handle[sn] = tmp;

    ctx->create_cnt++;
    return sn;
}

/* the unit is us */
int htimer_start(int handle, uint32_t val)
{
    TIMER_CTX *ctx;
    ctx = timer_ctx;

    if ((handle < 0) || (handle >= ctx->create_cnt) || (TIMER_INVALID_VAL == val))
    {
        return -1;
    }

    ctx->status[handle] = TIMER_RUNNING;
    ctx->run_cnt++;
    if(ctx->handle[ctx->create_cnt] != NULL)
        xTimerStart(ctx->handle[ctx->create_cnt], 0);
    //return timer_start(TIMER_HIGH_PRE, handle, val);
    return 0;
}

int htimer_stop(int handle)
{
    TIMER_CTX *ctx;
    ctx = timer_ctx;

    if ((handle < 0) || (handle >= ctx->create_cnt))
    {
        return -1;
    }

    ctx->status[handle] = TIMER_STOP;
    ctx->run_cnt++;
    if(ctx->handle[ctx->create_cnt] != NULL)
        xTimerStop(ctx->handle[ctx->create_cnt], 0);
    
    return 0;
}

/* show timer info */
int ShowlTimer(unsigned int argc, unsigned char **argv)
{
    int i;
    unsigned char timer_cnt;
    unsigned char run_cnt;

    /* show help */
    if (argc == 2 && argv[0][0] == '!')
    {
      //  shellPrintf(" %10s - show ltimer info.\r\n", argv[1]);
        return 0;
    }
    
    timer_cnt = timer_ctx[TIMER_LOW_PRE].create_cnt;   
    run_cnt = timer_ctx[TIMER_LOW_PRE].run_cnt;
    //shellPrintf("--------------ltimer count:%d run cnt:%d ltimer_cnt:%ld---------------\r\n",timer_cnt,run_cnt,ltimer_cnt);
    
    for(i = 0;i<timer_cnt;i++)
    {
        //shellPrintf(" Timer %02d: timer state:%d \r\n", i, timer_ctx[TIMER_LOW_PRE].status[i]);
    }
    return 0;
}

