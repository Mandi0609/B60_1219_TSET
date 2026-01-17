/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseErrLog.c
* Origin Date           :   July 18, 2023
* Version               :   
* Compiler              :   
* Target                :   
* Notes                 :   
* Author                :   nxf92111
*
*   (c) Copyright 2020 NXP Semiconductors
*   All Rights Reserved.
*
*   NXP Confidential. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
*****************************************************************************/
/*************** SOURCE REVISION LOG *****************************************
*
*      Date          Version     Author         Description 
*  July 18, 2023       1.0      nxf92111
*
*******************************************************************************/
/** @file 
*  @brief This module : HseErrLog.c
*/

 

#ifdef __cplusplus
extern "C"{
#endif

#include "HseErrLog.h"

uint32_t CurBlockFlashAddr = 0;
uint32_t BlockFlashBaseAddr = 0u;
uint32_t BlockLatestAddr[HSEERRLOG_BLOCK_SUM] = { 0u, 0u, 0u};

//Add the function for getting the time through RTC module
static uint32_t HseErrLog_GetTimeStamp(void)
{
    uint32_t TimeStamp;

    TimeStamp++;

    return TimeStamp;
}

HseErrLog_PageHeaderType HseErrLog_GetPageHeader(uint16_t PageNum, uint32_t Address)
{
    HseErrLog_PageHeaderType PageHeaderVal;

    PageHeaderVal = (*( (HseErrLog_PageHeaderType*)Address));

    return PageHeaderVal;
}

uint32_t HseErrLog_GetBlockNum(uint16_t PageNum, uint32_t Address)
{
    uint32_t PageHeaderVal = 0u;

    PageHeaderVal = *( (uint32_t*)Address);

    return PageHeaderVal;
}

static bool HseErrLog_IsPageActive(uint16_t PageNum)
{
    uint16_t IsPageActive = false;

    if(HseErrLog_PageHeader[PageNum].IsActive == 0xAAAA)
    {
        IsPageActive = true;
    }

    return IsPageActive;
}

static bool HseErrLog_IsPageSwitch(const HseErrLog_PageConfigType *PageInfo )
{
    uint32_t Index = 0u;
    uint16_t IsPageSwitch = false;

    for(Index = 0; Index < PageInfo->PageSum; Index++)
    {
        if(true == HseErrLog_IsPageActive(Index))
        {
            BlockFlashBaseAddr = Index * PageInfo->PageSize + PageInfo->StartAddr;
            break;
        }
    }

    if((PageInfo->PageSize - (CurBlockFlashAddr - BlockFlashBaseAddr)) > PageInfo->MiniByteSize)
    {
        IsPageSwitch = false;
    }
    else
    {
        IsPageSwitch = true;
    }

    return IsPageSwitch;
}

static uint32_t HseErrLog_PageSwitch(const HseErrLog_PageConfigType *PageInfo, const HseErrLog_DataBlockType *BlockInfo)
{
    uint32_t Address = 0;
    uint32_t Index = 0;
    uint32_t uIndex = 0;
    uint32_t *pDataElement;
    HseErrLog_PageHeaderType *PageHeader;
    const HseErrLog_BlockHeaderType *BlockHeader;

    PageHeader = PageInfo->header;

    for(Index = 0; Index<HSEERRLOG_BLOCK_SUM; Index++)
    {
        BlockHeader = &BlockInfo[Index].header;
        pDataElement = BlockInfo[Index].pDataImage;
        if(BlockLatestAddr[Index] != 0)
        {
            for(uIndex=0;uIndex<(BlockHeader->BlockSize/4);uIndex++)
            {
                pDataElement[uIndex] = (*((uint32_t*) (BlockLatestAddr[Index]+(uIndex*4))));
            }
        }
    }

    Index = (BlockFlashBaseAddr - HSEERRLOG_PAGE_START_ADDR)/HSEERRLOG_PAGE_SIZE;


    if(FLS_JOB_OK == PageInfo->pfEraseFlash(BlockFlashBaseAddr, 1))
    {
        PageHeader[Index].IsActive = 0u;
        PageHeader[Index].PageId = Index;
        PageInfo->pfWriteFlash(BlockFlashBaseAddr, (uint8_t*)&PageHeader[Index],8);

        if(Index <(HSEERRLOG_PAGE_SUM - 1))
        {
            Index++;
        }
        else
        {
            Index = 0u;
        }
        BlockFlashBaseAddr = Index * PageInfo->PageSize + PageInfo->StartAddr;
        PageHeader[Index].IsActive = 0xAAAA;
        PageHeader[Index].PageId = Index;
        if(FLS_JOB_OK == PageInfo->pfEraseFlash(BlockFlashBaseAddr, 1))
        {
            PageInfo->pfWriteFlash(BlockFlashBaseAddr, (uint8_t*)&PageHeader[Index],8);
            Address = BlockFlashBaseAddr + 8;
        }

        for(Index = 0; Index < HSEERRLOG_BLOCK_SUM; Index++)
        {

            BlockHeader = &BlockInfo[Index].header;
            if(BlockLatestAddr[Index] != 0)
            {
                PageInfo->pfWriteFlash(Address, (uint8_t*)BlockInfo[Index].pDataImage,BlockHeader->BlockSize);
                Address = Address + BlockHeader->BlockSize;
            }
        }
    }

    return Address;
}

static bool HseErrLog_PageInit(const HseErrLog_PageConfigType *PageInfo)
{
    uint16_t index = 0u;
    bool IsPageActive = false;
    uint32_t PageStartAddr = 0u;
    HseErrLog_PageHeaderType *PageHeader;


    PageHeader = PageInfo->header;

    for(index = 0; index < HSEERRLOG_PAGE_SUM; index++)
    {
        PageStartAddr = PageInfo->StartAddr + (index * PageInfo->PageSize);
        PageHeader[index] = HseErrLog_GetPageHeader(index, PageStartAddr);
        if(PageHeader[index].IsActive == 0xAAAA)
        {
            IsPageActive = true;
        }
    }

    if(IsPageActive != true)
    {
        for(index = 0; index < HSEERRLOG_PAGE_SUM; index++)
        {
            PageStartAddr = PageInfo->StartAddr + (index * PageInfo->PageSize);
            PageHeader[index].PageId = index;
            if(index == 0)
            {
                PageHeader[index].IsActive = 0xAAAA;
            }
            else
            {
                PageHeader[index].IsActive = 0x0000;
            }
            PageHeader[index].BlockNumInPage = 0;
            PageInfo->pfWriteFlash(PageStartAddr, (uint8_t*)&PageHeader[index], 8);
        }
    }

    return IsPageActive;
}

static uint32_t HseErrLog_GetNewBlockAddr(uint32 StartAddress)
{
    uint32_t Index = 0u;
    uint32_t BlockCnt = 0u;
    uint32_t BlockAddress = 0u;
    uint32_t BlockNumAddr = 0u;

    for(Index = 0; Index < HSEERRLOG_PAGE_SUM; Index++)
    {
        if(true == HseErrLog_IsPageActive(Index))
        {
            BlockAddress = StartAddress + (Index * HSEERRLOG_PAGE_SIZE);
            break;
        }
    }

#if ((C40_IP_SW_MAJOR_VERSION_H == 4) && \
     (C40_IP_SW_MINOR_VERSION_H == 0) && \
     (C40_IP_SW_PATCH_VERSION_H == 0) \
    )

    do
    {
        BlockAddress += 8;
        BlockNumOfPage = (*(uint32_t*)BlockNumAddr);
        if(((*(uint32_t*)BlockAddress) == 0xAAAAAAAA)
                && ((*(uint32_t*)(BlockAddress + 4)) == 0x55555555))
        {
            BlockCnt++;
            BlockNumAddr = BlockAddress + 12;
        }
    }while((BlockAddress < C40_IP_DATA_BLOCK_END_ADDR) && ((*(uint32_t*)BlockAddress) != 0xFFFFFFFF));

#elif ((C40_IP_SW_MAJOR_VERSION_H == 3) && \
     (C40_IP_SW_MINOR_VERSION_H == 0) && \
     (C40_IP_SW_PATCH_VERSION_H == 0) \
    )

    do
    {
        BlockAddress += 8;
        BlockNumOfPage = (*(uint32_t*)BlockNumAddr);
        if(((*(uint32_t*)BlockAddress) == 0xAAAAAAAA)
                && ((*(uint32_t*)(BlockAddress + 4)) == 0x55555555))
        {
            BlockCnt++;
            BlockNumAddr = BlockAddress + 12;
        }
    }while((BlockAddress < FLS_DATA_BLOCK_END_ADDR) && ((*(uint32_t*)BlockAddress) != 0xFFFFFFFF));

#else
#error "don't support other rtd version!"
#endif

    return BlockAddress;
}

static void HseErrLog_WriteBlockHeader(const HseErrLog_BlockHeaderType *BlockHeader, uint32_t *TaggetData)
{
    TaggetData[0] = BlockHeader->BlockId;
    TaggetData[1] = (*(uint32_t*)BlockHeader->RecCnt);
    TaggetData[2] = (*(uint32_t*)BlockHeader->BlockIndex);
    TaggetData[3] = BlockHeader->BlockSize;
}

static void HseErrLog_WriteBlockData(uint32_t *SourceData, uint32_t *TaggetData, uint32_t Length)
{
    uint32_t Index = 0;

    for(Index = 0; Index < Length; Index++)
    {
        TaggetData[Index] = SourceData[Index];
    }
}
static void HseErrLog_WriteBlockPattern(const HseErrLog_DataBlockType *BlockInfo, uint32_t *TaggetData)
{
    uint32_t Index = 0;
    HseErrLog_BlockHeaderType BlockHeader;

    BlockHeader = BlockInfo->header;
    Index = BlockHeader.BlockSize/4 - 2;

    TaggetData[Index] = BlockInfo->Patten1;
    TaggetData[Index+1] = BlockInfo->Patten2;
}

static void HseErrLog_SetBlockData(uint32_t BlockId)
{
    const HseErrLog_PageConfigType *PageInfo;
    const HseErrLog_DataBlockType *BlockInfo;
    const HseErrLog_BlockHeaderType *BlockHeader;


    PageInfo = &HseErrLog_PageCfg;
    BlockInfo = &HseErrLog_BlockCfg[BlockId];

    BlockHeader = &BlockInfo->header;
    Block_LogCount[BlockId] ++;
    BlockNumOfPage ++;

    /* Write Header of block */
    HseErrLog_WriteBlockHeader( BlockHeader, BlockInfo->pDataImage);

    /* Write Data of block */
    HseErrLog_WriteBlockData(BlockInfo->pData, &BlockInfo->pDataImage[4], (BlockHeader->BlockSize/4 - 6));

    /* Write pattern of block */
    HseErrLog_WriteBlockPattern(BlockInfo, BlockInfo->pDataImage);

    if( true == HseErrLog_IsPageSwitch(PageInfo))
    {
       CurBlockFlashAddr = HseErrLog_PageSwitch(PageInfo,BlockInfo);
    }

    BlockLatestAddr[BlockId] = CurBlockFlashAddr;

    PageInfo->pfWriteFlash(CurBlockFlashAddr, (uint8_t*)BlockInfo->pDataImage, BlockHeader->BlockSize);
    CurBlockFlashAddr = CurBlockFlashAddr + BlockHeader->BlockSize;

}

static void HseErrLog_BlockInit(void)
{
    uint32_t index = 0u;

    for(index = 0; index < HSEERRLOG_PAGE_SUM; index++)
    {
        if(HseErrLog_IsPageActive(index) == true)
        {
            CurBlockFlashAddr = HseErrLog_GetNewBlockAddr(HSEERRLOG_PAGE_START_ADDR);

            break;
        }
    }
}

void HseErrLog_SetLogData(HseErrLog_DataListEnum DataIndex)
{
    const HseErrLog_ConfigType *LogTable;

    LogTable = &HseErrLog_Table[DataIndex];

    if(LogTable->pfCallout != NULL)
    {
        LogTable->pfCallout(LogTable->pData, LogTable->Length, NULL);
    }

    HseErrLog_SetBlockData(DataIndex);
}

void HseErrLog_Init(void)
{
    HseErrLog_PageInit(&HseErrLog_PageCfg);
    HseErrLog_BlockInit();
}
 

#ifdef __cplusplus
}
#endif

 

/*************** END OF FILES ***************************************************************************/
/** @} */
