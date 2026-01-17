#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "uds_l.h"
#include "../midware/uds_new/can_api.h"
#include "../midware/uds_new/uds_timer.h"
#include "global.h"
#include "../midware/uds_new/uds_s.h"
#include "../midware/can/can.h"

extern xQueueHandle can_que_to_bus;

#define N_TEST_ERROR 20

/* 
CAN_MSG.miscUptime coefficient.
   
The sys-tick counter's period is (1 / SYSTICK_CNT_FREQ), and CAN_MSG.miscUptime 
equals to the count-value divided by 16.

So CAN_MSG.miscUptime's period is (16 / SYSTICK_CNT_FREQ) in micro-seconds, the 
time which CAN_MSG.miscUptime presented is (miscUptime * 16 / SYSTICK_CNT_FREQ)us.

We need to convert CAN_MSG.miscUptime to a value with 100us unit, finally the time
value is ((miscUptime * 16) / (SYSTICK_CNT_FREQ * 100)).

For concision, make time value equals to (miscUptime / MISC_TIME_COEFF), then: */

#define UDS_L_MAX_REQ           16
#define UDS_L_MSK_REQ           (UDS_L_MAX_REQ - 1)

typedef struct
{
    int      ch;
    uint32_t id;
    uint32_t dl;
#if UDS_L_CANFD_SUPPORT
    uint8_t  da[64];
#else
    uint8_t  da[8];
#endif
    uint32_t tm;
} lpdu_t;

typedef struct
{
    /* 
    Request confirming call back */
    int (*ldata_con)(void *arg, int ch, uint32_t id, int rs);
    /* 
    Data indication call back */
    int (*ldata_ind)(void *arg, int ch, uint32_t id, uint32_t dl, uint8_t *da, uint32_t tm);
    /* 
    Call back argument */
    void *arg;
    /* 
    Timer handle number */
    int th;
    /* 
    Request time out value */
    uint32_t to;
    /* 
    CAN bus channel */
    int ch;
    /* 
    Timer counter */
    uint32_t tm;
    /* 
    Input & output index of request queue */
    uint32_t reqi, reqo;
    /* 
    Request queue */
    lpdu_t reqs[UDS_L_MAX_REQ];
    /* 
    Current transmitting & waitting request, can't be valid both at the same time */
    lpdu_t *send, *wait;
} uds_l_t;

//#define uds_l_bus_busy()    (!flexcan_get_tx_status(uds_l.ch, mailrange[uds_l.ch][0]))
#define uds_l_bus_busy()    0  //({FLEXCAN_DRV_GetTransferStatus(uds_l.ch, mailrange[uds_l.ch][0]);})  //ÅÐ¶Ïµ±Ç°can×´Ì¬ÊÇ·ñbusy

/*#define uds_l_bus_busy()    ({\
    extern status_t FLEXCAN_DRV_GetTransferStatus(uint32_t instance, uint8_t mb_idx);\
    FLEXCAN_DRV_GetTransferStatus(uds_l.ch, mailrange[uds_l.ch][0]);})*/

#define uds_l_bus_clean()   1 //do {FLEXCAN_DRV_AbortTransfer(uds_l.ch, mailrange[uds_l.ch][0]);} while (0)   Í£Ö¹·¢ËÍcan

__attribute__ ((section(".my_data1"))) static uds_l_t uds_l = {.th = -1};

int uds_l_bus_icom(int ch, CAN_MSG *msg)
{
    if (uds_l.ldata_ind)
    {
        return uds_l.ldata_ind(uds_l.arg, ch, msg->MsgID, msg->dlc, msg->Data, msg->miscUptime);
    }

    return -1;
}

static void uds_l_bus_send(lpdu_t *req)
{
    CAN_dbc_data_t can_rec_da;
    
    can_rec_da.id = req->id & 0x1fffffff;
    can_rec_da.len = req->dl;
    can_rec_da.type = 0;
    can_rec_da.format = (req->id & (1u << 31)) ? 1 : 0;
//    can_rec_da.isCANFDFrame = (can_rec_da.len > 8) ? 1 : 0;
    can_rec_da.isCANFDFrame = 1;
    memcpy(can_rec_da.data, req->da, req->dl);
      
    xQueueSend(can_que_to_bus, &can_rec_da, 1);

#if 0
    INT_SYS_DisableIRQGlobal();
    flexcan_tx_mb_no_block(req->ch, (uint8_t*)&msg, mailrange[req->ch][0]);
    INT_SYS_EnableIRQGlobal();
#endif

}


static lpdu_t* uds_l_get_req(void)
{
    lpdu_t *req = NULL;
    
    if (uds_l.reqo != uds_l.reqi)
    {
        req = uds_l.reqs + (uds_l.reqo & UDS_L_MSK_REQ);
        uds_l.reqo++;
    }

    return req;
}

int uds_7D0_cnt = 0;
int uds_7D0_timeout = 0;
static void uds_l_timeout(TimerHandle_t pxTimer)
{   

    uds_l.tm = xTaskGetTickCount();

    if (!uds_l_bus_busy())
    {
        /* Maybe some request is waitting */
        if (uds_l.wait)
        {
            uds_l.send = uds_l.wait;
            uds_l.wait = NULL;
        }
        /* 
        Current request complete */
        else if (uds_l.send)
        {
            //uds_l.ldata_con(uds_l.arg, uds_l.ch, uds_l.send->id, 0);  //kcy
            uds_l.ldata_con(uds_l.arg, 0, uds_l.send->id, 0);
            uds_l.send = uds_l_get_req();
        }
        /* 
        Maybe new request */
        else
        {
            uds_l.send = uds_l_get_req();
        }

        /* 
        Abandon the request which have timed out */
        while (uds_l.send && uds_l.tm - uds_l.send->tm >= uds_l.to)
        {
            //uds_l.ldata_con(uds_l.arg, uds_l.ch, uds_l.send->id, N_TEST_ERROR);
            //uds_l.ldata_con(uds_l.arg, uds_l.ch, uds_l.send->id, N_TEST_ERROR);  //kcy
            uds_l.ldata_con(uds_l.arg, 0, uds_l.send->id, N_TEST_ERROR);
            uds_l.send = uds_l_get_req();
            uds_7D0_timeout++;
        }

        /* 
        New request which dose not time out */
        if (uds_l.send)
        {
        	uds_7D0_cnt++;
            uds_l_bus_send(uds_l.send);
        }
    }
    else
    {
        /* 
        Abandon current request if it has timed out */
        if (uds_l.send && uds_l.tm - uds_l.send->tm >= uds_l.to)
        {
            uds_l_bus_clean();
            //uds_l.ldata_con(uds_l.arg, uds_l.ch, uds_l.send->id, N_TEST_ERROR + 1);   //kcy
            uds_l.ldata_con(uds_l.arg, 0, uds_l.send->id, N_TEST_ERROR + 1);
            uds_l.send = NULL;
            uds_l.wait = uds_l_get_req();         
        }
        
        /* 
        Abandon waitting request which have timed out */
        while (uds_l.wait && uds_l.tm - uds_l.wait->tm >= uds_l.to)
        {
            //uds_l.ldata_con(uds_l.arg, uds_l.ch, uds_l.wait->id, N_TEST_ERROR + 2);  //kcy
            uds_l.ldata_con(uds_l.arg, 0, uds_l.wait->id, N_TEST_ERROR + 2);
            uds_l.wait = uds_l_get_req();           
        }
    }
}

TimerHandle_t uds_send_timer_handle;
uint32_t uds_l_get_time(void)
{
    return xTaskGetTickCount();
}

int uds_l_init(
    int to,
    int (*ldata_con)(void *arg, int ch, uint32_t id, int rs),
    int (*ldata_ind)(void *arg, int ch, uint32_t id, uint32_t dl, uint8_t *da, uint32_t tm),
    void *arg)
{  
    memset((void *) &uds_l, 0, sizeof(uds_l_t));
    uds_l.th = -1;
    
    uds_l.reqi = uds_l.reqo = 0;
    uds_l.send = uds_l.wait = NULL;
    uds_l.to = to;
    uds_l.ldata_con = (int (*)(void *, int, uint32_t, int))uds_n_ldata_con;//ldata_con;  
    uds_l.ldata_ind = (int (*)(void *, int , uint32_t , uint32_t , uint8_t *, uint32_t ))uds_n_ldata_ind;//ldata_ind;
    uds_l.arg = arg;
    uds_l.tm = 0;
    
    uds_send_timer_handle = xTimerCreate(NULL, pdMS_TO_TICKS(10), pdTRUE, 0, uds_l_timeout);    

    if(uds_send_timer_handle != NULL && uds_l.th < 0)
    {
        xTimerStart(uds_send_timer_handle, 0);
        Debug_Printf(PRINT_LEVEL_LOG,"[uds_l_init] uds_l_timeout open ok.\r\n");
    }
  
    return 0;
}


int uds_l_data_req(int ch, uint32_t id, uint32_t dl, uint8_t *da)
{
    lpdu_t *req = uds_l.reqs + (uds_l.reqi & UDS_L_MSK_REQ);
    int length; 
    if(dl <= 8)
        length = 8;
    else if(dl <= 12)
        length = 12;
    else if(dl <= 16)
        length = 16;
    else if(dl <= 20)
        length = 20;
    else if(dl <= 24)
        length = 24;
    else if(dl <= 32)
        length = 32;
    else if(dl <= 48)
        length = 48;
    else if(dl <= 64)
        length = 64; 
    if (UDS_L_MAX_REQ - uds_l.reqi + uds_l.reqo < ((uds_l.send || uds_l.wait) ? 2 : 1))
    {
        Debug_Printf(PRINT_LEVEL_LOG, "the uds req queue is full\r\n");
        return -1;
    }

    req->ch = ch;
    req->id = id;
    req->dl = length;
    req->tm = uds_l.tm;
    memcpy(req->da, da, dl);
	memset(req->da + dl, (da[dl - 1] & 1) ? 0xCC : 0xCC, length - dl);
    uds_l.reqi++;
    
    return 0;
}

int uds_l_get_send_data(void)
{
    if (uds_l.send == NULL)
    {
        return 0;
    }
    else
    {
        return 1;
    }
    return 0;
}

