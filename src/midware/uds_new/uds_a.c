#include <stdint.h>
#include <stddef.h>
#include "uds_e.h"
#include "uds_s.h"
#include "uds_a.h"
#include "global.h"
#include "../app/update/uds_define.h"

#define GET_U08(p)  (*(uint8_t*)(p))        
#define GET_U16(p)  ({\
    uint8_t *_p = (uint8_t*)(p);\
    _p[1] | (_p[0] << 8); })
#define GET_U32(p)  ({\
    uint8_t *_p = (uint8_t*)p;\
    _p[3] | (_p[2] << 8) | (_p[1] << 16) | (_p[0] << 24); })

#define SET_U08(p, v)   (*(uint8_t*)(p) = (uint8_t)(v))
#define SET_U16(p, v)   do{\
        uint8_t *_p = p;\
        uint16_t _v = (uint16_t)(v);\
        _p[0] = _v >> 8;\
        _p[1] = _v; } while(0)
#define SET_U32(p, v)   do{\
        uint8_t *_p = p;\
        uint32_t _v = (uint32_t)(v);\
        _p[0] = _v >> 24;\
        _p[1] = _v >> 16;\
        _p[2] = _v >> 8;\
        _p[3] = _v; } while(0)

__attribute__ ((section(".my_data")))uds_s_t uds_ses;
static uint8_t uds_seq;
static int svr_ch, svr_bs, svr_cr, svr_p2, svr_p2e, svr_s3, svr_ok;
static uint32_t svr_pa, svr_ra, svr_fa;
static uint8_t svr_st_min, svr_st_bs, svr_pad,svr_can_mod=1;
typedef int (*ucom_handlefun)(unsigned char *msg, int len);
extern int ucom_reg_proc_fun(unsigned char chn, ucom_handlefun fun);

static int uds_req_ind(const uint8_t *da, int dl)
{
    //uint8_t  head[3] = {UDS_MSG_S_DIAG | 0x80, ++uds_seq, uds_ses.req_mode};
    //const uint8_t *buff[2] = {head, da};
    //int size[2] = {3, dl};
    
    //return ucom_send_multi(0, (void*)buff, size, 2, 1);
    return 0;
}

static int uds_server_initandsetup(void)
{
    uint8_t err;    

    svr_ch  = 0;
    svr_bs  = UDS_N_BS;
    svr_cr  = UDS_N_CR;
    svr_p2  = UDS_P2_SERVER_T;
    svr_p2e = UDS_P2E_SERVER_T;
    svr_s3  = UDS_S3_SERVER_T;
    svr_fa  = UDS_CAN_ID_FUN;
    svr_pa  = UDS_CAN_ID_PHY;
    svr_ra  = UDS_CAN_ID_RES;

    svr_st_min = 20;
    svr_st_bs = 8;
    svr_pad = 0xcc;
    svr_can_mod = 1;

    svr_ok  = 1;

    if (uds_s_mode(&uds_ses) != S_MODE_CLIENT)
    {
        err = uds_s_setup(&uds_ses, svr_ch,
            svr_bs, svr_cr, svr_p2, svr_p2e, svr_s3,
            svr_fa, 
            svr_st_min, svr_st_bs, svr_pad,svr_can_mod,
            S_MODE_SERVER, uds_req_ind,
            svr_pa, svr_ra);
    }
    else
    {
        err = A_BUSY;
    }

    return err;
}


static int uds_server_resp(uint8_t *msg, int len)
{
    return uds_s_respond(&uds_ses, msg, len);
}

static int uds_ucom_handler(uint8_t *msg, int len)
{
    switch (msg[0])
    {
        default:
            return uds_server_resp(msg, len);;
    }
}

void uds_init(void)
{
    uds_s_init(&uds_ses);
    ucom_reg_proc_fun(0, uds_ucom_handler);
    if(uds_server_initandsetup() != A_BUSY)
        Debug_Printf(PRINT_LEVEL_LOG, "[uds_init] uds protocol stack init ok.\r\n");
}

void uds_poll(void)
{
    uds_s_poll(&uds_ses);
}
