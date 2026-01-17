#ifndef __UDS_E_H__
#define __UDS_E_H__

#define NRES_TYPE           0x00
#define SRES_TYPE           0x20
#define ARES_TYPE           0x40

#define SRES_PARTIAL        0x80

#define uds_errtype(err)    ((err) & 0x60)
#define uds_errcode(err)    ((err) & 0x7f)

/*
Result values of network layer */
enum
{
    /*
    No error */
    N_OK,
    /*
    Timer N_Ar/N_As time out */
    N_TIMEOUT_A = NRES_TYPE + 1,
    /*
    Timer N_Bs time out */
    N_TIMEOUT_BS,
    /*
    Timer N_Cr time out */
    N_TIMEOUT_CR,
    /*
    Unexpected sequence number be received */
    N_WRONG_SN,
    /*
    Invalid flow-status value be received */
    N_INVALID_FS,
    /*
    Unexpected PDU be received */
    N_UNEXP_PDU,
    /*
    Wait-frame over run */
    N_WFT_OVRN,
    /*
    Buffer overflow on receiver */
    N_BUFFER_OVFLW,
    /*
    CAN bus busy */
    N_BUS_BUSY,
    /*
    Channel is reset */
    N_CHN_RESET,
    /*
    Target address not found */
    N_INVALID_TA,
    /*
    Target address is denied for multi-frame transmition */
    N_DENIED_TA,
    /*
    Busy for multi-frame transmition */
    N_TX_BUSY,
    /*
    No channel for transmiton */
    N_NO_CHN,
    /*
    Unknown error */
    N_UNKNOWN,
};


/*
Result values of session layer*/
enum
{
    S_OK,
    S_BUSY = SRES_TYPE + 1,
    S_INVAL_ADDR,
    S_INVAL_SID,
    S_TMO_P2,
    S_TMO_P2E,
    S_TAR_OVFL,
    S_INVAL_PTR,
    S_INVAL_MODE,
    S_DATA_OVFL,
    S_UNKNOWN,
};


/*
Result values agent layer */
enum
{
    A_OK,
    A_TAROVFL = ARES_TYPE + 1,
    A_UNSUPP,
    A_BUSY,
    A_UNKNOWN,
};

extern const char* uds_errstr(int err);

#endif