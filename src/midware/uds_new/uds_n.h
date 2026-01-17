#ifndef __UDS_N_H__
#define __UDS_N_H__
#include <stdint.h>
#include "uds_l.h"
#include <FreeRTOS.h>
#include <task.h>
#include "timers.h"

/* 
Maximum number of channels */
#define UDS_N_MAX_CHN       (32)
/*
PDU receiving buffer size */
#define UDS_N_MAX_RPDU      (32)
#define UDS_N_MSK_RPDU      (UDS_N_MAX_RPDU - 1)

/*
Network layer entity structure */
typedef struct _uds_n_t uds_n_t;

/*
Filter element structure */
typedef struct
{
    uint32_t ra;
    uint32_t ta;
} nflt_t;

/*
PDU structure */
typedef struct
{
    uint32_t ai;
    uint32_t tm;
    
#if UDS_L_CANFD_SUPPORT
    uint32_t dl;
#else
    uint32_t dl;
#endif
    union
    {
#if UDS_L_CANFD_SUPPORT        
        uint8_t  dat[64];
        struct
        {
            uint8_t na  : 4;
            uint8_t pci : 4;
            uint8_t dl;
            //uint8_t dat[0];
            uint8_t dat[62];
        } SFX;

        struct
        {
            uint8_t  na_h : 4;
            uint8_t  pci  : 4;
            uint8_t  na_l;
            uint8_t  dl[4];
            //uint8_t  dat[0];
            uint8_t dat[62];
        } FFX;
#else
        uint8_t  dat[8];
#endif

        struct
        {
            uint8_t  pad : 4;
            uint8_t  pci : 4;
        };
        
        struct
        {
            uint8_t dl  : 4;
            uint8_t pci : 4;            
            uint8_t dat[63];
            //uint8_t *dat;
        } SF;

        struct
        {
            uint8_t  dl_h : 4;
            uint8_t  pci  : 4;
            uint8_t  dl_l;
            uint8_t  dat[62];
            //uint8_t *dat;
        } FF;
        
        struct
        {            
            uint8_t sn  : 4;
            uint8_t pci : 4;
            uint8_t dat[63];
            //uint8_t *dat;
        } Cf;

        struct
        {
            uint8_t fs  : 4;
            uint8_t pci : 4;            
            uint8_t bs;
            uint8_t stm;
        } FC;
    };
} npdu_t;

/*
Channel structure for transmition or reception */
typedef struct
{
    uint32_t ra;   //接收地址
    uint32_t ta;   //地址
    uint32_t tm;    
    int st;
    int sn;
    int bs;
    int dl;
    int dn;
    uint8_t *da;
    uds_n_t *uds_n;
} nchn_t;

struct _uds_n_t
{
    /*
    Callback function & argument */
    void (*ndata_ind)(void *arg, int res, uint32_t ra, uint8_t* data, int len);
    void (*ndata_con)(void *arg, int res, uint32_t ra);
    void* (*ndata_ind_FF)(void *arg, uint32_t ra, int len);
    void (*npdu_ind)(void *arg);
    void *arg;
    /*
    Basic parameter */
    int ch;
    uint32_t to_cr;
    uint32_t to_bs;
    uint32_t to_st;
    /*
    Timer for transmition delay */
    TimerHandle_t timer;
    /*
    Flag of multi-frame transmition */
    int tx_mf;
    /*
    Reception filter */
    int fltcnt;
    nflt_t   fltlst[UDS_N_MAX_CHN];
    /*
    Channels */
    nchn_t   chn[UDS_N_MAX_CHN];
    /*
    PDU receiving buffer */
    npdu_t   rpdu[UDS_N_MAX_RPDU];
    uint32_t rput, rget;    

    /*
    set uds candata length 0:8bytes 1:canfd datalength*/
    int can_mod;

    /*uds FC para*/
    int to_stmin;
    int to_stbs;
    int to_pad;
    
};


extern void uds_n_init(uds_n_t *uds_n, void *arg);
extern void uds_n_shut(uds_n_t *uds_n);
extern void uds_n_open(uds_n_t *uds_n, int ch, int bs, int cr, nflt_t *flt, int cnt,int st_min, int st_bs, int st_pad,int st_canmod);
extern void uds_n_poll(uds_n_t *uds_n);
extern const char* uds_n_errstr(int err);
extern int uds_n_data_req(uds_n_t *uds_n, uint32_t ta, uint8_t *da, int dl);

#endif
