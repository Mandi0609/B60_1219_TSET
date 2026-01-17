#include "uds_server.h"
#include "uds_file.h"

#include "uds_eflash.h"
#include "global.h"
#include "../midware/hse/HseTest.h"
#include "../midware/flash/flash.h"

extern unsigned char transfer_data_error_flag;
extern uint8_t HseInitFlag;
int WriteTheExflashAddr = BOOT_FLASH_BASE;

#if 1
int UDS_SRV_RequestDownload(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
	// if(!HseInitFlag)
	// {
	// 	Debug_Printf(PRINT_LEVEL_LOG,"Hse is nok!!!\r\n");
	// 	return -1;
	// }

    uint8_t i, m = 0;
    uint8_t memoryAddressLength, memorySizeLength;

    memoryAddressLength = pdu_data[2] & 0x0f;
    memorySizeLength = (pdu_data[2] >> 4) & 0x0f;

    if(TransferEnd != TransferDataConfig.TransferStatus)
    {
        memset(&TransferDataConfig,0x00,sizeof(TransferDataConfig));
    }
    
    if(HseHashMode != HSE_ACCESS_MODE_FINISH)
    {
    	uint32_t len = 0;
    	uint8_t data = 0;
    	HseHashFinish(len, &data);

    	if(HseHashStart() != HSE_SRV_RSP_OK)
    	{
    		Debug_Printf(PRINT_LEVEL_LOG, "First HseHashFinish， Then HseHashStart Error!!!\r\n");
    		return uds_negative_response(res, res_len, pdu_data[0],NRC_ConditionsNotCorrect);
    	}
    }
    else
    {
    	if(HseHashStart() != HSE_SRV_RSP_OK)
    	{
    		Debug_Printf(PRINT_LEVEL_LOG, "HseHashStart Error!!!\r\n");
    		return uds_negative_response(res, res_len, pdu_data[0],NRC_ConditionsNotCorrect);
    	}
    }

    transfer_data_error_flag = 0;
    uds_eflash_set_opt_st(EFLASH_REQ_TRANSFER, 1);
    if (pdu_dlc != (3 + memoryAddressLength + memorySizeLength))
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }
    else if ((1 == uds_eflash_get_opt_st(EFLASH_C_FINGERPRINT)) && (1 == uds_eflash_get_opt_st(EFLASH_C_CHECKPRO)))
    {
        if (pdu_data[1] != 0x00)
        {
            return uds_negative_response(res,res_len, pdu_data[0], NRC_RequestOutOfRange);
        }
        else
        { 
            for (i = 0; i < memoryAddressLength; i++)
            {
                TransferDataConfig.ProgrammemoryAddress = (TransferDataConfig.ProgrammemoryAddress << 8);
                TransferDataConfig.ProgrammemoryAddress |= pdu_data[3 + i];
            }

            for (i = 0; i < memorySizeLength; i++)
            {
                TransferDataConfig.ProgrammemorySize = (TransferDataConfig.ProgrammemorySize << 8);
                TransferDataConfig.ProgrammemorySize |= pdu_data[3 + memoryAddressLength + i];
            }
            if(EFLASH_APP_ADDR == TransferDataConfig.ProgrammemoryAddress)/* APP */
            {
                if(0 == uds_eflash_get_opt_st(EFLASH_C_FLASHDOWNLOAD))/* 需刷写driver完成 */
                {   
                    return uds_negative_response(res, res_len, pdu_data[0], NRC_ConditionsNotCorrect);
                }
                else if(0 == uds_eflash_get_opt_st(EFLASH_C_ERASERMEMORY))/* 需执行擦除，31 01 FF00 */
                {
                    return uds_negative_response(res, res_len, pdu_data[0],NRC_UploadDownloadNotAccepted);
                }
                //if_request_app = 1;
                //C_appDownload = 0;
                uds_eflash_set_opt_st(EFLASH_REQ_APP, 1);
                uds_eflash_set_opt_st(EFLASH_C_APPDOWNLOAD, 0);
                //uds_delete_file(EFLASH_APP_PATH);

                WriteTheExflashAddr = CODE_FLASH_BASE;
            }
            else
            {
                //if_request_flashdriver = 1;
                //C_flashDownload = 0;
                //uds_delete_file(EFLASH_DRIVER_PATH);
                uds_eflash_set_opt_st(EFLASH_REQ_FLASHDRIVER, 1);
                uds_eflash_set_opt_st(EFLASH_C_APPDOWNLOAD, 0);
                uds_eflash_set_opt_st(EFLASH_ERASEMEMORY, 1);

                WriteTheExflashAddr = BOOT_FLASH_BASE;
            }

            TransferDataConfig.blockSequenceCounter = 1;
            TransferDataConfig.TransferStatus = TransferStart;

            res[m++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
            res[m++] =  0x40;//length (number of bytes) of the maxNumberOfBlockLength parameter
            res[m++] = (maxNumberOfBlockLength >> 24)  & 0xFF;
            res[m++] = (maxNumberOfBlockLength >> 16) & 0xFF;
            res[m++] = (maxNumberOfBlockLength >> 8)  & 0xFF;
            res[m++] =  maxNumberOfBlockLength & 0xFF;

            return m;
        }
    }
    else
    {
        return uds_negative_response(res, res_len, pdu_data[0],NRC_UploadDownloadNotAccepted);
    }
}
#endif
