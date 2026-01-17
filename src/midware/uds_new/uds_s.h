#ifndef __UDS_S_H__
#define __UDS_S_H__
#include <stdint.h>
#include "uds_n.h"

#define UDS_S_MAX_BUFSIZ    (4096)
#define UDS_S_MAX_TARGET    (UDS_N_MAX_CHN - 1)

typedef struct
{
    /*
    Session status */
    uint32_t state;
    /*
    P2 timeout value */
    uint32_t tmo_p2;
    /*
    P2* timeout value */
    uint32_t tmo_p2e;
    /*
    S3 timeout value */
    uint32_t tmo_s3;
    /*
    P2 or P2* timer */
    uint32_t tmr_p;
    /*
    S3 timer */
    uint32_t tmr_s;
    /*
    Functional address */
    uint32_t bus_fa;
    /*
    Current session mode */
    uint8_t  cur_ses;
    /*
    PDU receiving indicator */
    void (*pdu_ind)(void);
    /*
    P3 timeout value */
    uint32_t tmo_p3;
    /*
    p3 timer */
    uint32_t tmr_p3;
    /*
    Current cur diag id*/
    uint8_t  cur_diag;
    
    union
    {
        /*
        For server mode */
        struct
        {
            /*
            Service ID of the request which is being served */
            uint8_t  req_sid;
            /*
            Service request mode, 0 - physiccal, other - functional */
            int      req_mode;
            /*
            Own physical address */
            uint32_t own_pa;
            /*
            Own response address */
            uint32_t own_ra;
            /*
            Own pending flag */
            uint32_t own_pend;
            /*
            Service request indicator */
            void (*req_ind)(uint8_t *dat, int len);
        };
        
        /*
        For client mode */
        struct
        {
            /*
            Next session mode */
            uint8_t  nxt_ses;
            /*
            Physical address list of target servers */
            uint32_t tar_pa[UDS_S_MAX_TARGET];
            /*
            Response address list of target servers */
            uint32_t tar_ra[UDS_S_MAX_TARGET];
            /*
            Total number of target servers */
            int tar_nr;
            /*
            Flag bits for target server pending */
            uint32_t tar_pend;
            /*
            Flag bits for reception incoming */
            uint32_t tar_icom;
            /*
            Flag bits for reception being done */
            uint32_t tar_done;
            /*
            Service request acknowlege */
            void (*req_ack)(int res, uint32_t ra, uint8_t *dat, int len);
        };
    };
    
    uds_n_t  uds_n;
    uint32_t bpos;
    uint8_t  buff[UDS_S_MAX_BUFSIZ];
    int      req_pend;
    uint32_t len;
} uds_s_t;


/*
Mode type for setup function calling */
#define S_MODE_SERVER       (0x10)
#define S_MODE_CLIENT       (0x20)
#define uds_s_mode(uds_s)   ((uds_s)->state & 0xf0)
#define P3_TIMEROUT         (50)




extern void uds_s_init(uds_s_t *uds_s);
extern void uds_s_poll(uds_s_t *uds_s);
/*
The variable arguments of this function depend on the [mode] type.
[mode] = S_MODE_SERVER:
    void (*req_ind)(uint8_t*, int)  : request indication call back
    uint32_t pai    : own physical address
    uint32_t rai    : own response address
    
[mode] = S_MODE_CLIENT:
    void (*req_ack)(int, uint32_t, uint8_t*, int)  : request acknowlegement call back
    uint32_t pai[]  : target physical address list
    uint32_t rai[]  : target response address list
    int      cnt    : target number */
extern int uds_s_setup(uds_s_t *uds_s, 
    int ch, int bs, int cr, 
    int to_p2, int to_p2e, int to_s3,
    uint32_t fai, 
    int st_min, int st_bs, int st_pad,int st_canmod,
    int mode, ...);
extern int uds_s_respond(uds_s_t *uds_s, uint8_t *dat, int len);
extern int uds_s_request(uds_s_t *uds_s, uint32_t ta, uint8_t *dat, int len);
extern const char* uds_s_errstr(int err);
extern void uds_s_shut(uds_s_t *uds_s);

extern void uds_s_ndata_con(uds_s_t *uds_s, int res, uint32_t ta);
extern void uds_s_ndata_ind(uds_s_t *uds_s,  int res, uint32_t ra, uint8_t *dat, int len);
extern void* uds_s_ndata_FF_ind(uds_s_t *uds_s, uint32_t ra, unsigned int len);
extern void uds_s_npdu_ind(uds_s_t *uds_s);

extern int uds_n_ldata_ind(uds_n_t *uds_n, int ch, uint32_t ra, uint32_t dl, uint8_t *dat, uint32_t tm);
extern int uds_n_ldata_con(uds_n_t *uds_n, int ch, uint32_t ta, int res);
#endif
