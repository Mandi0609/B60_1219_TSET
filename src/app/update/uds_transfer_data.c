/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_transfer_data.c
 * Date       : 2024-07-02 16:59:00  
 * Author     : 
 * Description: 
*************************************************************************/
#include  "uds_define.h"
#include  "uds_file.h"
#include  "string.h"
#include  "uds_server.h"

#include  "uds_eflash.h"
#include  "global.h"
#include "../midware/exflash/exflash.h"
#include "../midware/uds_new/uds_queue.h"
#include "../midware/flash/flash.h"
#include "../midware/hse/HseTest.h"

unsigned char transfer_data_error_flag = 0;
__attribute__ ((section(".my_data")))uint8_t UpdateFileHash256[32] = {0x00};
__attribute__ ((section(".my_data1")))uint8_t tmpdata3[1024] = {0x00};

extern int WriteTheExflashAddr;
extern UdsQueue udsqueue;
extern uint8_t HseInitFlag;

void BackupCopy()
{
	int AppAddr = 0x00500000;
    int ExflashAppAddrTmp = BACKUP_FLASH_BASE;

    const int max_retry = 150;           // 最大重试次数
    int retry_count = 0;           // 重试次数
    int bagnum = PamBuffer.AppFileSize/1024 + 1;//计算写入的字节
    Debug_Printf(PRINT_LEVEL_LOG,"start app backup,bagnum:%d\r\n",bagnum);
    int block_start = 0;//块首序

	for(int i = 0; i < bagnum; i++)/* 每次升级将 code 拷贝至外部 BACKUP_FLASH_BASE */
	{
		AppAddr = 0x500000 + i*1024;
        ExflashAppAddrTmp = BACKUP_FLASH_BASE + i*1024;	
				
        while (ReadIntWorkFlash((uint8_t*)&tmpdata3, AppAddr, 1024) != 0 && retry_count++ < max_retry)//读
        {
            vTaskDelay(10UL);
            Debug_Printf(PRINT_LEVEL_LOG,"backup:read 0x%x fail\r\n", AppAddr);
        }

		if(SpiFlash_bankcheck(ExflashAppAddrTmp) == 1)
		{
            block_start = i;
			if(clear_uds_workflash(ExflashAppAddrTmp) == 1)
			{
				Debug_Printf(PRINT_LEVEL_LOG, "clear flash error, address = %x\r\n", ExflashAppAddrTmp);
                i = block_start;
                retry_count++;
                vTaskDelay(30UL);
			}
		}

		if (write_updateflash(tmpdata3, ExflashAppAddrTmp, 1024) != 1)
		{
            i = block_start;
            retry_count++;
            vTaskDelay(10UL);
		}

		//ExflashAppAddrTmp += 1024;
		// AppAddr += 1024;
	}
}

void save_recv_update_to_exflash(uint8_t *data, int len)
{
    if(TransferDataConfig.ProgrammemorySize == TransferDataConfig.datasize)
    {
    	Debug_Printf(PRINT_LEVEL_LOG,"byte ok, len = %d\r\n", len);
		if(HseHashFinish(data, len) != HSE_SRV_RSP_OK)
		{
			Debug_Printf(PRINT_LEVEL_LOG, "HseHashFinish Error!!!\r\n");
		}
		memcpy(UpdateFileHash256, &HASH_OUT[0], 32);

		Debug_Printf(PRINT_LEVEL_LOG,"UpdateFileHash256 : \r\n");
		for(uint8_t i = 0; i< 32; i++)
		{
			Debug_Printf(PRINT_LEVEL_LOG,"%02x ", UpdateFileHash256[i]);
		}
		Debug_Printf(PRINT_LEVEL_LOG,"\r\n");

        if(SpiFlash_bankcheck(WriteTheExflashAddr) == 1)
        {
            if(clear_uds_workflash(WriteTheExflashAddr) == 1)
            {
                Debug_Printf(PRINT_LEVEL_LOG, "clear flash error, address = %x\r\n", WriteTheExflashAddr);
            }
        }

        if (write_updateflash(data, WriteTheExflashAddr, 1024) == 1)
        {
        	WriteTheExflashAddr += 1024;
        }

		return;
    }

    Debug_Printf(PRINT_LEVEL_LOG,"len = %d\r\n", len);
	if(HseHashUpdate(data, len) != HSE_SRV_RSP_OK)
	{
		Debug_Printf(PRINT_LEVEL_LOG, "HseHashUpdate Error!!!\r\n");
	}
	else
	{
		uint8_t BagNum = len / 1024;
		for(uint8_t i = 0; i < BagNum; i++)
		{
	        if(SpiFlash_bankcheck(WriteTheExflashAddr) == 1)
	        {
	            if(clear_uds_workflash(WriteTheExflashAddr) == 1)
	            {
	                Debug_Printf(PRINT_LEVEL_LOG, "clear flash error, address = %x\r\n", WriteTheExflashAddr);
	            }
	        }

	        if (write_updateflash(&data[i * 1024], WriteTheExflashAddr, 1024) == 1)
	        {
	        	WriteTheExflashAddr += 1024;
	        }
		}
	}

#if 0
	short Len = udsqueue.count;
	short BagNum = Len / 1024;
	short LeftLen = Len % 1024;
	uint8_t update_tmp[1024] = {0x00};

	for(uint8_t i = 0; i < BagNum; i++)
	{
        for(int i = 0; i < 1024; i++)
        {
            update_tmp[i] = uds_dequeue(&udsqueue.data);
        }

        if(SpiFlash_bankcheck(WriteTheExflashAddr) == 1)
        {
            if(clear_uds_workflash(WriteTheExflashAddr) == 1)
            {
                Debug_Printf(PRINT_LEVEL_LOG, "clear flash error, address = %x\r\n", WriteTheExflashAddr);
            }
        }

        if (write_updateflash(update_tmp, WriteTheExflashAddr, 1024) == 1)
        {
        	WriteTheExflashAddr += 1024;
            if(HseHashUpdate(update_tmp, 1024) != HSE_SRV_RSP_OK)
            {
            	Debug_Printf(PRINT_LEVEL_LOG, "HseHashUpdate Error!!!\r\n");
            }
        }
	}

    if(TransferDataConfig.ProgrammemorySize ==  TransferDataConfig.datasize)
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "LeftLen = %d\r\n", LeftLen);
        for(int i = 0; i < LeftLen; i++)
        {
            update_tmp[i] = uds_dequeue(&udsqueue.data);
        }

        if(SpiFlash_bankcheck(WriteTheExflashAddr) == 1)
        {
            if(clear_uds_workflash(WriteTheExflashAddr) == 1)
            {
                Debug_Printf(PRINT_LEVEL_LOG, "clear flash error, address = %x\r\n", WriteTheExflashAddr);
            }
        }

        if (write_updateflash(update_tmp, WriteTheExflashAddr, LeftLen) == 1)
        {
        	WriteTheExflashAddr = BOOT_FLASH_BASE;       //重置为BOOT刷写地址
        	if(HseHashFinish(update_tmp, LeftLen) != HSE_SRV_RSP_OK)
        	{
        		Debug_Printf(PRINT_LEVEL_LOG, "HseHashFinish Error!!!\r\n");
        	}
        	memcpy(UpdateFileHash256, &HASH_OUT[0], 32);

        	Debug_Printf(PRINT_LEVEL_LOG,"update file hash256 : \r\n");
        	for(uint8_t i = 0; i< 32; i++)
        	{
        		Debug_Printf(PRINT_LEVEL_LOG,"%02x ", UpdateFileHash256[i]);
        	}
        	Debug_Printf(PRINT_LEVEL_LOG,"\r\n");
        }
    }
#endif
}

int UDS_SRV_TransferData(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
	// if(!HseInitFlag)
	// {
	// 	Debug_Printf(PRINT_LEVEL_LOG,"Hse is nok!!!\r\n");
	// 	return -1;
	// }

    uint8_t  m = 0;
    uint8_t tmpdata[2048] = {0x00};

//    memcpy(tmpdata, &pdu_data[2], 2048);

    if (pdu_dlc - 2 > maxNumberOfBlockLength)
    {
        transfer_data_error_flag = 1;
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }
    else if ((1 == uds_eflash_get_opt_st(EFLASH_C_FINGERPRINT)) && (1 == uds_eflash_get_opt_st(EFLASH_C_CHECKPRO)))
    {
        //skip request downloads
        if (uds_eflash_get_opt_st(EFLASH_REQ_TRANSFER) == 0)
        {
            transfer_data_error_flag = 1;
            return uds_negative_response(res, res_len, pdu_data[0], NRC_RequstSequenceError);
        }
        
        if (TransferDataConfig.blockSequenceCounter != pdu_data[1])
        {
            {
                transfer_data_error_flag = 1;
                return uds_negative_response(res, res_len, pdu_data[0], NRC_wrongBlockSequenceCounter);
            }
        }

		TransferDataConfig.blockSequenceCounter++;

		TransferDataConfig.datasize += pdu_dlc - 2;

//		for(short i = 0; i < pdu_dlc - 2; i++)
//		{
//			uds_enqueue(&udsqueue.data, pdu_data[2 + i]);

//		}
		memcpy(tmpdata, &pdu_data[2], pdu_dlc - 2);

//		int len36 = pdu_dlc - 2;
//		for(int i = 0; i < len36; i++)
//		{
//			Debug_Printf(PRINT_LEVEL_LOG,"%02x ", tmpdata[i]);
//			if(i % 64 == 0)
//				Debug_Printf(PRINT_LEVEL_LOG,"\r\n");
//		}
//		Debug_Printf(PRINT_LEVEL_LOG,"\r\n");
        
        /*判断下载地址，确定下载的文件类型*/
        if(EFLASH_APP_ADDR == TransferDataConfig.ProgrammemoryAddress)/*如果为APP下载*/
        {
//            Debug_Printf(PRINT_LEVEL_LOG,"EFLASH_APP_ADDR %d", TransferDataConfig.blockSequenceCounter);
            uds_eflash_set_opt_st(EFLASH_C_APPDOWNLOAD, 1);

            save_recv_update_to_exflash(tmpdata, pdu_dlc - 2);
        }
        else if(EFLASH_DRIVER_ADDR == TransferDataConfig.ProgrammemoryAddress)/*如果为flashdriver下载*/
        {
//            Debug_Printf(PRINT_LEVEL_LOG,"EFLASH_DRIVER_ADDR %d", TransferDataConfig.blockSequenceCounter);
            uds_eflash_set_opt_st(EFLASH_C_FLASHDOWNLOAD, 1);

            save_recv_update_to_exflash(tmpdata, pdu_dlc - 2);
        }
        else
        {
            Debug_Printf(PRINT_LEVEL_LOG,"Don't know the type 0x%x", TransferDataConfig.ProgrammemoryAddress);
            return uds_negative_response(res, res_len, pdu_data[0],NRC_UploadDownloadNotAccepted);
        }

//        TransferDataConfig.blockSequenceCounter++;
//
//        TransferDataConfig.datasize += pdu_dlc - 2;
        
        if (TransferDataConfig.datasize > TransferDataConfig.ProgrammemorySize)
        {
            transfer_data_error_flag = 1;
            return uds_negative_response(res, res_len, pdu_data[0], NRC_RequestOutOfRange);
        }

        res[m++] = pdu_data[0] + POS_RESPOND_SID_MASK;
        res[m++] = pdu_data[1];
        //uds_positive_response(res, tUDS->can_id_res, 2, Ar_u8RePDU_DATA);
//        Debug_Printf(PRINT_LEVEL_LOG,"rec data->TransferDataConfig.datasize:%d,TransferDataConfig.blockSequenceCounter:%d\r\n",TransferDataConfig.datasize,TransferDataConfig.blockSequenceCounter);
        return m;
    }
    else
    {
        transfer_data_error_flag = 1;
        return uds_negative_response(res, res_len, pdu_data[0],NRC_UploadDownloadNotAccepted);
    }
}
