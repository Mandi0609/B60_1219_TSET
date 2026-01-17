#include "uds_e.h"

static const char *uds_n_errs[] = 
{
    "OK",
    "N-Timer N_As/N_Ar time out",
    "N-Timer N_Bs time out",
    "N-Timer N_Cr time out",
    "N-Unexpected sequence number be received",
    "N-Invalid flow-status value be received",
    "N-Unexpected PDU be received",
    "N-Wait-frame over run",
    "N-Buffer overflow on receiver",
    "N-CAN bus busy",
    "N-Channel is reset",
    "N-Target address not found",
    "N-Target address is denied for multi-frame transmition",
    "N-Busy for multi-frame transmition",
    "N-No channel for transmition",
    "N-Unknown error",
};

static const char *uds_s_errs[] = 
{
    "OK",
    "S-Session is busy",
    "S-Invalid target address",
    "S-Invalid service ID",
    "S-P2 time out",
    "S-P2* time out",
    "S-Target number overflow",
    "S-Null pointer parameter",
    "S-Invalid session mode",
    "S-Request data overflow",
    "S-Unknown error",
};

static const char *uds_a_errs[] =
{
    "OK",
    "A-Target number overflow",
    "A-Unknown message",
    "A-Busy for client mode",
    "A-Unknown error",
};

const char* uds_errstr(int err)
{
    switch (uds_errtype(err))
    {
        case NRES_TYPE:
            if ((err &= 0x1f) > N_UNKNOWN)
            {
                err = N_UNKNOWN;
            }
            return uds_n_errs[err & 0x1f];
        case SRES_TYPE:
            if ((err &= 0x1f) > S_UNKNOWN)
            {
                err = S_UNKNOWN;
            }
            return uds_s_errs[err & 0x1f];
        case ARES_TYPE:
            if ((err &= 0x1f) > A_UNKNOWN)
            {
                err = A_UNKNOWN;
            }
            return uds_a_errs[err & 0x1f];
        default:
            return "Unknown error";
    }
}