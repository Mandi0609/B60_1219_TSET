/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_request_transfer_exit.c
 * Date       : 2024-07-02 16:59:00  
 * Author     : 
 * Description: 
*************************************************************************/
#include "uds_file.h"
#include "uds_server.h"
#include "uds_eflash.h"
#include "global.h"
#include "../midware/flash/flash.h"

extern unsigned char transfer_data_error_flag;
extern uint8_t HseInitFlag;

int UDS_SRV_RequestTransferExit(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
	// if(!HseInitFlag)
	// {
	// 	Debug_Printf(PRINT_LEVEL_LOG,"Hse is nok!!!\r\n");
	// 	return -1;
	// }

    TransferDataConfig.blockSequenceCounter = 1;
    TransferDataConfig.TransferStatus = TransferEnd;
    //if_transfer = 0;
    uds_eflash_set_opt_st(EFLASH_REQ_TRANSFER, 0);
    //skip download app/flashdriver
    if (uds_eflash_get_opt_st(EFLASH_REQ_FLASHDRIVER) == 1 && uds_eflash_get_opt_st(EFLASH_C_FLASHDOWNLOAD) == 0)
    {
        //if_request_flashdriver = 0;
        uds_eflash_set_opt_st(EFLASH_REQ_FLASHDRIVER, 0);
        return uds_negative_response(res, res_len,pdu_data[0], NRC_RequstSequenceError);
    }
    if ( uds_eflash_get_opt_st(EFLASH_REQ_APP) == 1 && uds_eflash_get_opt_st(EFLASH_C_APPDOWNLOAD) == 0)
    {
        //if_request_app = 0;
        uds_eflash_set_opt_st(EFLASH_REQ_APP, 0);
        return uds_negative_response(res, res_len, pdu_data[0], NRC_RequstSequenceError);
    }
    if ((transfer_data_error_flag == 1) || (TransferDataConfig.datasize != TransferDataConfig.ProgrammemorySize))
    {
        transfer_data_error_flag = 0;
        return uds_negative_response(res, res_len, pdu_data[0], NRC_wrongBlockSequenceCounter);
    }

    /*判断下载地址，确定下载的文件类型*/
    if(EFLASH_APP_ADDR == TransferDataConfig.ProgrammemoryAddress)/*如果为APP下载*/
    {
        Debug_Printf(PRINT_LEVEL_LOG,"[update file] addr %x datasize %d\r\n", TransferDataConfig.ProgrammemoryAddress, TransferDataConfig.datasize);
        memset(&TransferDataConfig,0x00,sizeof(TransferDataConfig));
    }
    else if(EFLASH_DRIVER_ADDR == TransferDataConfig.ProgrammemoryAddress)/*如果为flashdriver下载*/
    {
        Debug_Printf(PRINT_LEVEL_LOG,"[update file] addr %x datasize %d\r\n", TransferDataConfig.ProgrammemoryAddress, TransferDataConfig.datasize);
        memset(&TransferDataConfig,0x00,sizeof(TransferDataConfig));
    }
    else
    {
        return uds_negative_response(res, res_len, pdu_data[0],NRC_UploadDownloadNotAccepted);
    }

    if (pdu_dlc != 1)
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }
    else if (1 == uds_eflash_get_opt_st(EFLASH_C_FINGERPRINT))
    {
        res[0] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
        return 1;
        //uds_positive_response(tUDS, tUDS->can_id_res, 1, Ar_u8RePDU_DATA);
    }
    else
    {
        return uds_negative_response(res, res_len, pdu_data[0],NRC_UploadDownloadNotAccepted);
    }
}

