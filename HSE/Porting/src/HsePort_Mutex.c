/*******************************************************************************
* Project               :   HseLib_TemplateProject_Rtd300
* Filename              :   HsePort_Mutex.c
* Origin Date           :   Jul 31, 2023
* Version               :   
* Compiler              :   
* Target                :   
* Notes                 :   
* Author                :   nxf55009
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
*  Jul 31, 2023			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HsePort_Mutex.c
 */

#ifdef __cplusplus
extern "C"{
#endif

#include "Mcal.h"
#include "C40_Ip.h"
#include "HsePort_Mutex.h"
#include "ToolChain_Utils.h"


#if ((C40_IP_SW_MAJOR_VERSION_H == 4) && \
     (C40_IP_SW_MINOR_VERSION_H == 0) && \
     (C40_IP_SW_PATCH_VERSION_H == 0) \
    )


/* add get HSE flash block number through target address */
static uint32_t HsePort_Mutex_GetBlockNumberFromAddress(uint32_t TargetAddress);

/* add check HSE flash lock function before erase or write s */
bool HsePort_Mutex_CheckHseFlashLock(uint32_t TargetAddress, uint32_t Length)
{
    volatile uint32_t HseGprVal;
    uint32_t StartFlashBlock = 0;
    uint32_t EndFlashBlock = 0;
    uint32_t HseFlashBlockLock = 0;
    uint8_t  BlockIndex = 0;
    bool IsHseFlashLock = false;

    HseGprVal = *( (uint32_t*)HSE_GPR_3_ADDR );

    StartFlashBlock = HsePort_Mutex_GetBlockNumberFromAddress(TargetAddress);
    EndFlashBlock = HsePort_Mutex_GetBlockNumberFromAddress((TargetAddress + Length));
    if((StartFlashBlock != HSE_FLASH_BLOCK_ERROR) && (EndFlashBlock != HSE_FLASH_BLOCK_ERROR))
    {
        for(BlockIndex = 0;BlockIndex < ((EndFlashBlock - StartFlashBlock)+1); BlockIndex++)
        {
            switch(StartFlashBlock + BlockIndex)
            {
                case HSE_FLASH_BLOCK_UTEST:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_UTEST | HSE_WRITE_BLOCK_UTEST);
                    break;

                case HSE_FLASH_BLOCK_0:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_0 | HSE_WRITE_BLOCK_0);
                    break;

                case HSE_FLASH_BLOCK_1:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_1 | HSE_WRITE_BLOCK_1);
                    break;

                case HSE_FLASH_BLOCK_2:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_2 | HSE_WRITE_BLOCK_2);
                    break;

#if defined (S32K344) || defined (S32K324) || defined (S32K314) || defined (S32K358) || defined (S32K348) || defined (S32K338) || defined (S32K328)
                case HSE_FLASH_BLOCK_3:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_3 | HSE_WRITE_BLOCK_3);
                    break;

                case HSE_FLASH_BLOCK_4:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_4 | HSE_WRITE_BLOCK_4);
                    break;
#endif

                default:
                    HseFlashBlockLock = 0;
                    break;

            }
        }
    }
    else
    {

    }
    IsHseFlashLock = (0 != (HseGprVal & HseFlashBlockLock)) ? 1 : 0;

    return IsHseFlashLock ;
}

/* check if hse is read/write flash status function through HSE GPR-3 register */
bool HsePort_Mutex_CheckHseFlashStatus(void)
{
    volatile uint32_t HseGprVal;
    bool IsHseFlashLock = false;

    HseGprVal = *( (uint32_t*)HSE_GPR_3_ADDR );
    IsHseFlashLock = (0 != (HseGprVal & HSE_FLASH_LOCK)) ? 1 : 0;

    return IsHseFlashLock;
}

/* add check flash status function */
bool HsePort_Mutex_CheckFlashStatus(uint32_t CheckObject)
{
    bool IsFlashLock = false;
    volatile uint32_t HseGprVal;

    switch(CheckObject)
    {
        case HSE_FLASH_CHECK:
        {
            HseGprVal = *( (uint32_t*)HSE_GPR_3_ADDR );
            IsFlashLock = (0 != (HseGprVal & HSE_FLASH_LOCK)) ? 1 : 0;
            break;
        }

        case C40_FLASH_CHECK:
        {
            IsFlashLock = (0 == (C40_Ip_pFlashBaseAddress->MCRS & FLASH_MCRS_DONE_MASK)) ? 1 : 0;
            break;
        }

        /* ...... */

        default:
        {
            IsFlashLock = false;
            break;
        }
    }

    return IsFlashLock;
}

/* add get HSE flash block number through target address */
static uint32_t HsePort_Mutex_GetBlockNumberFromAddress(uint32_t TargetAddress)
{
    uint32_t FlashBlocks;

    if((TargetAddress >= (uint32)C40_IP_UTEST_BLOCK_BASE_ADDR) && (TargetAddress <= (uint32)C40_IP_UTEST_BLOCK_END_ADDR))
    {
        /* The address is from the Utest block */
        FlashBlocks = HSE_FLASH_BLOCK_UTEST;
    }
    else if ((TargetAddress >= (uint32)C40_IP_CODE_BLOCK_0_BASE_ADDR) && (TargetAddress <= (uint32)C40_IP_CODE_BLOCK_0_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_0;
    }
    else if ((TargetAddress >= (uint32)C40_IP_CODE_BLOCK_1_BASE_ADDR) && (TargetAddress <= (uint32)C40_IP_CODE_BLOCK_1_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_1;
    }
#if defined (S32K342) || defined (S32K322) || defined (S32K312) || defined (S32K311) || defined (S32K310)
    else if ((TargetAddress >= (uint32)C40_IP_DATA_BLOCK_BASE_ADDR) && (TargetAddress <= (uint32)C40_IP_DATA_BLOCK_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_2;
    }
#endif
#if defined (S32K344) || defined (S32K324) || defined (S32K314) || defined (S32K358) || defined (S32K348) || defined (S32K338) || defined (S32K328)
    else if ((TargetAddress >= (uint32)C40_IP_CODE_BLOCK_2_BASE_ADDR) && (TargetAddress <= (uint32)C40_IP_CODE_BLOCK_2_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_2;
    }
    else if ((TargetAddress >= (uint32)C40_IP_CODE_BLOCK_3_BASE_ADDR) && (TargetAddress <= (uint32)C40_IP_CODE_BLOCK_3_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_3;
    }
    else if ((TargetAddress >= (uint32)C40_IP_DATA_BLOCK_BASE_ADDR) && (TargetAddress <= (uint32)C40_IP_DATA_BLOCK_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_4;
    }
#endif
    else
    {
       /* The address is from the data sectors */
        FlashBlocks = HSE_FLASH_BLOCK_ERROR;
    }

    return FlashBlocks;
}


#elif ((C40_IP_SW_MAJOR_VERSION_H == 3) && \
     (C40_IP_SW_MINOR_VERSION_H == 0) && \
     (C40_IP_SW_PATCH_VERSION_H == 0) \
    )

/* add get HSE flash block number through target address */
static uint32_t HsePort_Mutex_GetBlockNumberFromAddress(uint32_t TargetAddress);


/* add check HSE flash lock function before erase or write s */
bool HsePort_Mutex_CheckHseFlashLock(uint32_t TargetAddress, uint32_t Length)
{
    volatile uint32_t HseGprVal;
    uint32_t StartFlashBlock = 0;
    uint32_t EndFlashBlock = 0;
    uint32_t HseFlashBlockLock = 0;
    uint8_t  BlockIndex = 0;
    bool IsHseFlashLock = false;

    HseGprVal = *( (uint32_t*)HSE_GPR_3_ADDR );

    StartFlashBlock = HsePort_Mutex_GetBlockNumberFromAddress(TargetAddress);
    EndFlashBlock = HsePort_Mutex_GetBlockNumberFromAddress((TargetAddress + Length));
    if((StartFlashBlock != HSE_FLASH_BLOCK_ERROR) && (EndFlashBlock != HSE_FLASH_BLOCK_ERROR))
    {
        for(BlockIndex = 0;BlockIndex < ((EndFlashBlock - StartFlashBlock)+1); BlockIndex++)
        {
            switch(StartFlashBlock + BlockIndex)
            {
                case HSE_FLASH_BLOCK_UTEST:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_UTEST | HSE_WRITE_BLOCK_UTEST);
                    break;

                case HSE_FLASH_BLOCK_0:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_0 | HSE_WRITE_BLOCK_0);
                    break;

                case HSE_FLASH_BLOCK_1:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_1 | HSE_WRITE_BLOCK_1);
                    break;

                case HSE_FLASH_BLOCK_2:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_2 | HSE_WRITE_BLOCK_2);
                    break;

#if defined (S32K344) || defined (S32K324) || defined (S32K314) || defined (S32K358) || defined (S32K348) || defined (S32K338) || defined (S32K328)
                case HSE_FLASH_BLOCK_3:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_3 | HSE_WRITE_BLOCK_3);
                    break;

                case HSE_FLASH_BLOCK_4:
                    HseFlashBlockLock |= (HSE_READ_BLOCK_4 | HSE_WRITE_BLOCK_4);
                    break;
#endif

                default:
                    HseFlashBlockLock = 0;
                    break;

            }
        }
    }
    else
    {

    }
    IsHseFlashLock = (0 != (HseGprVal & HseFlashBlockLock)) ? 1 : 0;

    return IsHseFlashLock ;
}

/* check if hse is read/write flash status function through HSE GPR-3 register */
bool HsePort_Mutex_CheckHseFlashStatus(void)
{
    volatile uint32_t HseGprVal;
    bool IsHseFlashLock = false;

    HseGprVal = *( (uint32_t*)HSE_GPR_3_ADDR );
    IsHseFlashLock = (0 != (HseGprVal & HSE_FLASH_LOCK)) ? 1 : 0;

    return IsHseFlashLock;
}

/* add check flash status function */
bool HsePort_Mutex_CheckFlashStatus(uint32_t CheckObject)
{
    bool IsFlashLock = false;
    volatile uint32_t HseGprVal;

    switch(CheckObject)
    {
        case HSE_FLASH_CHECK:
        {
            HseGprVal = *( (uint32_t*)HSE_GPR_3_ADDR );
            IsFlashLock = (0 != (HseGprVal & HSE_FLASH_LOCK)) ? 1 : 0;
            break;
        }

        case C40_FLASH_CHECK:
        {
            IsFlashLock = (0 == (C40_Ip_pFlashBaseAddress->MCRS & FLASH_MCRS_DONE_MASK)) ? 1 : 0;
            break;
        }

        /* ...... */

        default:
        {
            IsFlashLock = false;
            break;
        }
    }

    return IsFlashLock;
}

/* add get HSE flash block number through target address */
static uint32_t HsePort_Mutex_GetBlockNumberFromAddress(uint32_t TargetAddress)
{
    uint32_t FlashBlocks;

    if((TargetAddress >= (uint32)FLS_UTEST_BLOCK_BASE_ADDR) && (TargetAddress <= (uint32)FLS_UTEST_BLOCK_END_ADDR))
    {
        /* The address is from the Utest block */
        FlashBlocks = HSE_FLASH_BLOCK_UTEST;
    }
    else if ((TargetAddress >= (uint32)FLS_CODE_BLOCK_0_BASE_ADDR) && (TargetAddress <= (uint32)FLS_CODE_BLOCK_0_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_0;
    }
    else if ((TargetAddress >= (uint32)FLS_CODE_BLOCK_1_BASE_ADDR) && (TargetAddress <= (uint32)FLS_CODE_BLOCK_1_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_1;
    }
#if defined (S32K342) || defined (S32K322) || defined (S32K312) || defined (S32K311) || defined (S32K310)
    else if ((TargetAddress >= (uint32)FLS_DATA_BLOCK_BASE_ADDR) && (TargetAddress <= (uint32)FLS_DATA_BLOCK_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_2;
    }
#endif
#if defined (S32K344) || defined (S32K324) || defined (S32K314) || defined (S32K358) || defined (S32K348) || defined (S32K338) || defined (S32K328)
    else if ((TargetAddress >= (uint32)FLS_CODE_BLOCK_2_BASE_ADDR) && (TargetAddress <= (uint32)FLS_CODE_BLOCK_2_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_2;
    }
    else if ((TargetAddress >= (uint32)FLS_CODE_BLOCK_3_BASE_ADDR) && (TargetAddress <= (uint32)FLS_CODE_BLOCK_3_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_3;
    }
    else if ((TargetAddress >= (uint32)FLS_DATA_BLOCK_BASE_ADDR) && (TargetAddress <= (uint32)FLS_DATA_BLOCK_END_ADDR))
    {
       /* The address is from the data block */
        FlashBlocks = HSE_FLASH_BLOCK_4;
    }
#endif
    else
    {
       /* The address is from the data sectors */
        FlashBlocks = HSE_FLASH_BLOCK_ERROR;
    }

    return FlashBlocks;
}

#else

#error "don't support other rtd version!"

#endif












#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
