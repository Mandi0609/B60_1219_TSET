#include "uds_server.h"
#include "uds_file.h"

#include <stdio.h>
#include "uds_eflash.h"
#include "global.h"

static uds_reprogramm_st eflash_object;

int uds_eflash_init(void)
{
    int ret;
    
    memset(&eflash_object, 0, sizeof(eflash_object));

//    if (0 == dir_exists(COM_APP_PKG_DIR))
//    {
//        ret = dir_make_path(COM_APP_PKG_DIR, S_IRUSR | S_IWUSR | S_IXUSR, false);
//        if (ret != 0)
//        {
//            ERROR("dir make failed ret=%d", ret);
//            return -1;
//        }
//    }

    return 0;
}

unsigned char uds_eflash_get_request_flashdriver(void)
{
    return eflash_object.if_request_flashdriver;
}
unsigned char uds_eflash_get_request_app(void)
{
    return eflash_object.if_request_app;
}

unsigned char uds_eflash_get_transfer(void)
{
    return eflash_object.if_transfer;
}

unsigned char uds_eflash_get_erasememoryflag(void)
{
    return eflash_object.erasememoryflag;
}

unsigned char uds_eflash_get_C_Erasermemory(void)
{
    return eflash_object.C_Erasermemory;
}

unsigned char uds_eflash_get_C_checkPro(void)
{
    return eflash_object.C_CheckProgrammingPreconditions;
}

unsigned char uds_eflash_get_C_appDownload(void)
{
    return eflash_object.C_appDownload;
}

unsigned char uds_eflash_get_C_flashDownload(void)
{
    return eflash_object.C_flashDownload;
}

unsigned char uds_eflash_get_opt_st(int opt)
{
    unsigned char val = 0;

    switch (opt)
    {
        case EFLASH_REQ_FLASHDRIVER: 
        val = eflash_object.if_request_flashdriver;break;
        case EFLASH_REQ_APP: 
        val = eflash_object.if_request_app;break;
        case EFLASH_REQ_TRANSFER: 
        val = eflash_object.if_transfer;break;
        case EFLASH_ERASEMEMORY: 
        val = eflash_object.erasememoryflag;break;
        case EFLASH_C_ERASERMEMORY: 
        val = eflash_object.C_Erasermemory;break;
        case EFLASH_C_CHECKPRO: 
        val = eflash_object.C_CheckProgrammingPreconditions;break;
        case EFLASH_C_APPDOWNLOAD: 
        val = eflash_object.C_appDownload;break;
        case EFLASH_C_FLASHDOWNLOAD:
        val = eflash_object.C_flashDownload;break;
        case EFLASH_C_FINGERPRINT:
        val = eflash_object.C_Fingerprint;break;
        case EFLASH_C_PROGRAM:
        val = eflash_object.C_program;break;
        case EFLASH_C_APP:
        val = eflash_object.C_APP;break;
        case EFLASH_C_DEP:
        val = eflash_object.C_DEP;break;
        default:
        Debug_Printf(PRINT_LEVEL_DEBUG, "I don't know, opt %d\r\n", opt);
    }
    
    Debug_Printf(PRINT_LEVEL_DEBUG,"opt %d, val %d\r\n", opt, val);
    return val;
}

unsigned char uds_eflash_set_opt_st(int opt, unsigned char val)
{
    //unsigned char val = 0;

    switch (opt)
    {
        case EFLASH_REQ_FLASHDRIVER: 
        eflash_object.if_request_flashdriver = val;break;
        case EFLASH_REQ_APP: 
        eflash_object.if_request_app = val;break;
        case EFLASH_REQ_TRANSFER: 
        eflash_object.if_transfer = val;break;
        case EFLASH_ERASEMEMORY: 
        eflash_object.erasememoryflag = val;break;
        case EFLASH_C_ERASERMEMORY: 
        eflash_object.C_Erasermemory = val;break;
        case EFLASH_C_CHECKPRO: 
        eflash_object.C_CheckProgrammingPreconditions = val;break;
        case EFLASH_C_APPDOWNLOAD: 
        eflash_object.C_appDownload = val;break;
        case EFLASH_C_FLASHDOWNLOAD:
        eflash_object.C_flashDownload = val;break;
        case EFLASH_C_FINGERPRINT:
        eflash_object.C_Fingerprint = val;break;
        case EFLASH_C_PROGRAM:
        eflash_object.C_program = val;break;
        case EFLASH_C_APP:
        eflash_object.C_APP = val;break;
        case EFLASH_C_DEP:
        eflash_object.C_DEP = val;break;
        default:
        Debug_Printf(PRINT_LEVEL_DEBUG,"I don't know\r\n");
    }
    Debug_Printf(PRINT_LEVEL_DEBUG,"opt %d, %d\r\n", opt, val);
    return val;
}

