/*******************************************************************************
* Project               :   HseLib_TemplateProject_Rtd300
* Filename              :   HsePort_Flash.c
* Origin Date           :   Jul 28, 2023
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
*  Jul 28, 2023			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HsePort_Flash.c
 */

#ifdef __cplusplus
extern "C"{
#endif


/*=============================================================================
 *                               INCLUDE FILES
 =============================================================================*/
#include <HsePort_Flash.h>
#include "HsePort_Mutex.h"
#include "ToolChain_Utils.h"
/*=============================================================================
  LOCAL MACROS
  ============================================================================*/

//#define HOST_FLASH_ASSERT_ENBALE

#ifdef HOST_FLASH_ASSERT_ENBALE
#define HOST_FLASH_ASSERT(condition)   \
    do {                    \
        if(!(condition))    \
            __asm("BKPT #0");       \
    } while(0)
#else
#define HOST_FLASH_ASSERT(condition) (void)(condition)
#endif

/*=============================================================================
  LOCAL FUNCTION PROTOTYPES
  ============================================================================*/


#if ((C40_IP_SW_MAJOR_VERSION_H == 4) && \
     (C40_IP_SW_MINOR_VERSION_H == 0) && \
     (C40_IP_SW_PATCH_VERSION_H == 0) \
    )


/*=============================================================================
  GLOBAL FUNCTION PROTOTYPES
  ============================================================================*/
/* FUNCTION NAME: HostFlash_Init
 *
 * DESCRIPTION:
 * This function initializes flash driver.
 */
#if 0
Fls_CheckStatusType HostFlash_Init(void)
{
    C40_Ip_StatusType eReturnCode = STATUS_C40_IP_ERROR;
#if 0
    eReturnCode = C40_Ip_Init(&C40ConfigSet_BOARD_InitPeripherals_InitCfg);
#else
    eReturnCode = STATUS_C40_IP_SUCCESS;
#endif
    if( STATUS_C40_IP_SUCCESS == eReturnCode  )
    {
        return FLS_JOB_OK ;
    }
    else
    {
        return FLS_JOB_FAILED ;
    }
}
#endif

#if ( 1 == C40_RAM_CODE_ENABLE )
/* ram code start */
#define HSEPORT_START_SEC_ITCM_TEXT
#include "HsePort_MemMap.h"
#endif

/* FUNCTION NAME: HostFlash_Program
 *
 * DESCRIPTION:
 * This function Programs Bytes in Flash memory.
 * length must be multiple of 8 Bytes.
 */

Fls_CheckStatusType HsePort_Flash_Write( uint32_t Address,
        uint8_t* SourceAddress, uint32_t Length)
{
    C40_Ip_VirtualSectorsType vSector ;
    C40_Ip_StatusType C40_Ip_Status = C40_IP_STATUS_ERROR ;
    uint32_t writeLenMax = 0u ;
    uint32_t writeLen = 0u ;
    uint32_t FlashDataRegInx = 0 ;

    uint8_t fillBuf[FLS_PROGRAM_MAX_LEN] = {0};
    uint32_t tempSrcAddr = (uint32_t)SourceAddress;


    if ( ((Address & (C40_IP_WRITE_DOUBLE_WORD - 1U)) != 0U ) ||
         (0U == Length)                                    ||
         (NULL_PTR == SourceAddress)
       )
    {
        return FLS_JOB_FAILED ;
    }

    vSector = C40_Ip_GetSectorNumberFromAddress(Address);

    /* Unlock sector */
    do
    {
        C40_Ip_Status = C40_Ip_ClearLock(vSector, FLS_MASTER_ID);
    }
    while( C40_IP_STATUS_SECTOR_PROTECTED == C40_Ip_GetLock(vSector) );

    while (Length > 0)
    {
        /* 32 Flash Data reg - 128Byte */
        FlashDataRegInx = (Address & (FLS_PROGRAM_MAX_LEN - 1U)) >> 2U;

        /* get the maximum write length of the current address */
        writeLenMax = FLS_PROGRAM_DATA_REG_SIZE * ( FLS_PROGRAM_DATA_REG_NUM - FlashDataRegInx ) ;

        /* if length is less than the maximum write length  */
        if( Length < writeLenMax )
        {
            /* if the writeLen need to fill 0 */
            if( Length & ( FLS_PROGRAM_MIN_LEN - 1 ) )
            {

                if( Length > FLS_PROGRAM_MIN_LEN )
                {   /* > 8 */
                    writeLen = Length - ( Length & ( FLS_PROGRAM_MIN_LEN - 1 ) );
                }
                else
                {   /* < 8 */
                    writeLen = FLS_PROGRAM_MIN_LEN ;
                }

                MEMSET(fillBuf,0,sizeof(fillBuf));
                MEMCPY(fillBuf,SourceAddress,writeLen);

                tempSrcAddr = (uint32_t)fillBuf ;
            }
            else
            {   /* do not need fill 0 */
                writeLen = Length;
                tempSrcAddr = (uint32_t)SourceAddress;
            }

        }
        else
        {
            /* if length is more than the max write len, current write len is max the maximum write length  */
            writeLen = writeLenMax ;
            tempSrcAddr = (uint32_t)SourceAddress ;
        }

        SuspendAllInterrupts();

        /* check if HSE is locked flash */
#if 0
        while (1 == HostFlash_CheckHseFlashLock(Address, NoOfSectors * FLS_SECTOR_MIN_ERASE_SIZE ));
#else
        while ( 1 == HsePort_Mutex_CheckHseFlashStatus() );
#endif

        /* Write data */
        C40_Ip_Status = C40_Ip_MainInterfaceWrite(Address,writeLen,(const uint8_t *)tempSrcAddr,FLS_MASTER_ID);
        if( (C40_IP_STATUS_BUSY != C40_Ip_Status) && (C40_IP_STATUS_SUCCESS != C40_Ip_Status) )
        {
            break;
        }

        HOST_FLASH_ASSERT((C40_IP_STATUS_BUSY == C40_Ip_Status) || (C40_IP_STATUS_SUCCESS == C40_Ip_Status));
        do
        {
            C40_Ip_Status = C40_Ip_MainInterfaceWriteStatus();
            if( (C40_IP_STATUS_BUSY != C40_Ip_Status) && (C40_IP_STATUS_SUCCESS != C40_Ip_Status) )
            {
                break;
            }
            HOST_FLASH_ASSERT((C40_IP_STATUS_BUSY == C40_Ip_Status) || (C40_IP_STATUS_SUCCESS == C40_Ip_Status));
        }
        while (C40_IP_STATUS_BUSY == C40_Ip_Status);
        ResumeAllInterrupts();

        /* if filled? set to origin length */
        if( Length < writeLen )
        {
            writeLen = Length ;
        }

        Address += writeLen;
        SourceAddress += writeLen;
        Length -= writeLen;
    }

    if( C40_IP_STATUS_SUCCESS == C40_Ip_Status  )
    {
        return FLS_JOB_OK ;
    }
    else
    {
        return FLS_JOB_FAILED ;
    }
}


/* FUNCTION NAME: HostFlash_Erase
 *
 * DESCRIPTION:
 * This function Erases Sectors in Flash memory.
 */
Fls_CheckStatusType HsePort_Flash_Erase( uint32_t Address,
        uint32_t NoOfSectors)
{
    C40_Ip_VirtualSectorsType vSector ;
    C40_Ip_StatusType C40_Ip_Status ;

    vSector = C40_Ip_GetSectorNumberFromAddress(Address);

    do
    {
        vSector = C40_Ip_GetSectorNumberFromAddress(Address);

        /* Unlock sector */
        do
        {
            C40_Ip_Status = C40_Ip_ClearLock(vSector, FLS_MASTER_ID);
        }
        while (C40_IP_STATUS_SECTOR_PROTECTED == C40_Ip_GetLock(vSector));

        SuspendAllInterrupts();

        /* check if HSE is locked flash */
#if 0
        while (1 == HostFlash_CheckHseFlashLock(Address, NoOfSectors * FLS_SECTOR_MIN_ERASE_SIZE ));
#else
        while ( 1 == HsePort_Mutex_CheckHseFlashStatus() );
#endif

        /* Erase sector - 8 KB */
        C40_Ip_Status = C40_Ip_MainInterfaceSectorErase(vSector, FLS_MASTER_ID);
        if( (C40_IP_STATUS_BUSY != C40_Ip_Status) && (C40_IP_STATUS_SUCCESS != C40_Ip_Status) )
        {
            break;
        }
        HOST_FLASH_ASSERT((C40_IP_STATUS_BUSY == C40_Ip_Status) || (C40_IP_STATUS_SUCCESS == C40_Ip_Status));
        do
        {
            C40_Ip_Status = C40_Ip_MainInterfaceSectorEraseStatus();
            if( (C40_IP_STATUS_BUSY != C40_Ip_Status) && (C40_IP_STATUS_SUCCESS != C40_Ip_Status) )
            {
                break;
            }
            HOST_FLASH_ASSERT((C40_IP_STATUS_BUSY == C40_Ip_Status) || (C40_IP_STATUS_SUCCESS == C40_Ip_Status));
        } while (C40_IP_STATUS_BUSY == C40_Ip_Status);
        ResumeAllInterrupts();

        if(C40_IP_STATUS_SUCCESS == C40_Ip_Status)
        {
            Address += FLS_SECTOR_MIN_ERASE_SIZE ;
            NoOfSectors -- ;
        }
        else
        {
            break ;
        }
    }
    while(NoOfSectors);

    if( C40_IP_STATUS_SUCCESS == C40_Ip_Status  )
    {
        return FLS_JOB_OK ;
    }
    else
    {
        return FLS_JOB_FAILED ;
    }
}

#if ( 1 == C40_RAM_CODE_ENABLE )
/* ram code end */
#define HSEPORT_STOP_SEC_ITCM_TEXT
#include "HsePort_MemMap.h"
#endif

bool HsePort_Flash_CheckEccError( void )
{
    volatile uint32_t ErrorFlags;

    ErrorFlags = C40_Ip_pFlashBaseAddress->MCRS & (FLASH_MCRS_EER_MASK);

    return ( 0U != ErrorFlags ) ? true : false;
}

uint32_t HsePort_Flash_GetEccErrorAddr( void )
{
    volatile uint32_t EccErrorAddr = 0;

    if( true == HsePort_Flash_CheckEccError() )
    {
        EccErrorAddr = C40_Ip_GetFailedAddress();
    }

    return EccErrorAddr;
}

#elif ((C40_IP_SW_MAJOR_VERSION_H == 3) && \
     (C40_IP_SW_MINOR_VERSION_H == 0) && \
     (C40_IP_SW_PATCH_VERSION_H == 0) \
    )


/*=============================================================================
  GLOBAL FUNCTION PROTOTYPES
  ============================================================================*/
/* FUNCTION NAME: HostFlash_Init
 *
 * DESCRIPTION:
 * This function initializes flash driver.
 */
#if 0
Fls_CheckStatusType HostFlash_Init(void)
{
    C40_Ip_StatusType eReturnCode = STATUS_C40_IP_ERROR;
#if 0
    eReturnCode = C40_Ip_Init(&C40ConfigSet_BOARD_InitPeripherals_InitCfg);
#else
    eReturnCode = STATUS_C40_IP_SUCCESS;
#endif
    if( STATUS_C40_IP_SUCCESS == eReturnCode  )
    {
        return FLS_JOB_OK ;
    }
    else
    {
        return FLS_JOB_FAILED ;
    }
}
#endif

#if ( 1 == C40_RAM_CODE_ENABLE )
/* ram code start */
#define HSEPORT_START_SEC_ITCM_TEXT
#include "HsePort_MemMap.h"
#endif

/* FUNCTION NAME: HostFlash_Program
 *
 * DESCRIPTION:
 * This function Programs Bytes in Flash memory.
 * length must be multiple of 8 Bytes.
 */

Fls_CheckStatusType HsePort_Flash_Write( uint32_t Address,
        uint8_t* SourceAddress, uint32_t Length)
{
    C40_Ip_VirtualSectorsType vSector ;
    C40_Ip_StatusType C40_Ip_Status = STATUS_C40_IP_ERROR ;
    uint32_t writeLenMax = 0u ;
    uint32_t writeLen = 0u ;
    uint32_t FlashDataRegInx = 0 ;

    uint8_t fillBuf[FLS_PROGRAM_MAX_LEN] = {0};
    uint32_t tempSrcAddr = (uint32_t)SourceAddress;


    if ( ((Address & (C40_WRITE_DOUBLE_WORD - 1U)) != 0U ) ||
         (0U == Length)                                    ||
         (NULL_PTR == SourceAddress)
       )
    {
        return FLS_JOB_FAILED ;
    }

    vSector = C40_Ip_GetSectorNumberFromAddress(Address);

    /* Unlock sector */
    do
    {
        C40_Ip_Status = C40_Ip_ClearLock(vSector, FLS_MASTER_ID);
    }
    while( STATUS_C40_IP_SECTOR_PROTECTED == C40_Ip_GetLock(vSector) );

    while (Length > 0)
    {
        /* 32 Flash Data reg - 128Byte */
        FlashDataRegInx = (Address & (FLS_PROGRAM_MAX_LEN - 1U)) >> 2U;

        /* get the maximum write length of the current address */
        writeLenMax = FLS_PROGRAM_DATA_REG_SIZE * ( FLS_PROGRAM_DATA_REG_NUM - FlashDataRegInx ) ;

        /* if length is less than the maximum write length  */
        if( Length < writeLenMax )
        {
            /* if the writeLen need to fill 0 */
            if( Length & ( FLS_PROGRAM_MIN_LEN - 1 ) )
            {

                if( Length > FLS_PROGRAM_MIN_LEN )
                {   /* > 8 */
                    writeLen = Length - ( Length & ( FLS_PROGRAM_MIN_LEN - 1 ) );
                }
                else
                {   /* < 8 */
                    writeLen = FLS_PROGRAM_MIN_LEN ;
                }

                MEMSET(fillBuf,0,sizeof(fillBuf));
                MEMCPY(fillBuf,SourceAddress,writeLen);

                tempSrcAddr = (uint32_t)fillBuf ;
            }
            else
            {   /* do not need fill 0 */
                writeLen = Length;
                tempSrcAddr = (uint32_t)SourceAddress;
            }

        }
        else
        {
            /* if length is more than the max write len, current write len is max the maximum write length  */
            writeLen = writeLenMax ;
            tempSrcAddr = (uint32_t)SourceAddress ;
        }

        SuspendAllInterrupts();

        /* check if HSE is locked flash */
#if 0
        while (1 == HostFlash_CheckHseFlashLock(Address, NoOfSectors * FLS_SECTOR_MIN_ERASE_SIZE ));
#else
        while ( 1 == HsePort_Mutex_CheckHseFlashStatus() );
#endif

        /* Write data */
        C40_Ip_Status = C40_Ip_MainInterfaceWrite(Address,writeLen,(const uint8_t *)tempSrcAddr,FLS_MASTER_ID);
        if( (STATUS_C40_IP_BUSY != C40_Ip_Status) && (STATUS_C40_IP_SUCCESS != C40_Ip_Status) )
        {
            break;
        }

        HOST_FLASH_ASSERT((STATUS_C40_IP_BUSY == C40_Ip_Status) || (STATUS_C40_IP_SUCCESS == C40_Ip_Status));
        do
        {
            C40_Ip_Status = C40_Ip_MainInterfaceWriteStatus();
            if( (STATUS_C40_IP_BUSY != C40_Ip_Status) && (STATUS_C40_IP_SUCCESS != C40_Ip_Status) )
            {
                break;
            }
            HOST_FLASH_ASSERT((STATUS_C40_IP_BUSY == C40_Ip_Status) || (STATUS_C40_IP_SUCCESS == C40_Ip_Status));
        }
        while (STATUS_C40_IP_BUSY == C40_Ip_Status);
        ResumeAllInterrupts();

        /* if filled? set to origin length */
        if( Length < writeLen )
        {
            writeLen = Length ;
        }

        Address += writeLen;
        SourceAddress += writeLen;
        Length -= writeLen;
    }

    if( STATUS_C40_IP_SUCCESS == C40_Ip_Status  )
    {
        return FLS_JOB_OK ;
    }
    else
    {
        return FLS_JOB_FAILED ;
    }
}


/* FUNCTION NAME: HostFlash_Erase
 *
 * DESCRIPTION:
 * This function Erases Sectors in Flash memory.
 */
Fls_CheckStatusType HsePort_Flash_Erase( uint32_t Address,
        uint32_t NoOfSectors)
{
    C40_Ip_VirtualSectorsType vSector ;
    C40_Ip_StatusType C40_Ip_Status ;

    vSector = C40_Ip_GetSectorNumberFromAddress(Address);

    do
    {
        vSector = C40_Ip_GetSectorNumberFromAddress(Address);

        /* Unlock sector */
        do
        {
            C40_Ip_Status = C40_Ip_ClearLock(vSector, FLS_MASTER_ID);
        }
        while (STATUS_C40_IP_SECTOR_PROTECTED == C40_Ip_GetLock(vSector));

        SuspendAllInterrupts();

        /* check if HSE is locked flash */
#if 0
        while (1 == HostFlash_CheckHseFlashLock(Address, NoOfSectors * FLS_SECTOR_MIN_ERASE_SIZE ));
#else
        while ( 1 == HsePort_Mutex_CheckHseFlashStatus() );
#endif

        /* Erase sector - 8 KB */
        C40_Ip_Status = C40_Ip_MainInterfaceSectorErase(vSector, FLS_MASTER_ID);
        if( (STATUS_C40_IP_BUSY != C40_Ip_Status) && (STATUS_C40_IP_SUCCESS != C40_Ip_Status) )
        {
            break;
        }
        HOST_FLASH_ASSERT((STATUS_C40_IP_BUSY == C40_Ip_Status) || (STATUS_C40_IP_SUCCESS == C40_Ip_Status));
        do
        {
            C40_Ip_Status = C40_Ip_MainInterfaceSectorEraseStatus();
            if( (STATUS_C40_IP_BUSY != C40_Ip_Status) && (STATUS_C40_IP_SUCCESS != C40_Ip_Status) )
            {
                break;
            }
            HOST_FLASH_ASSERT((STATUS_C40_IP_BUSY == C40_Ip_Status) || (STATUS_C40_IP_SUCCESS == C40_Ip_Status));
        } while (STATUS_C40_IP_BUSY == C40_Ip_Status);
        ResumeAllInterrupts();

        if(STATUS_C40_IP_SUCCESS == C40_Ip_Status)
        {
            Address += FLS_SECTOR_MIN_ERASE_SIZE ;
            NoOfSectors -- ;
        }
        else
        {
            break ;
        }
    }
    while(NoOfSectors);

    if( STATUS_C40_IP_SUCCESS == C40_Ip_Status  )
    {
        return FLS_JOB_OK ;
    }
    else
    {
        return FLS_JOB_FAILED ;
    }
}

#if ( 1 == C40_RAM_CODE_ENABLE )
/* ram code end */
#define HSEPORT_STOP_SEC_ITCM_TEXT
#include "HsePort_MemMap.h"
#endif

bool HsePort_Flash_CheckEccError( void )
{
    volatile uint32_t ErrorFlags;

    ErrorFlags = C40_Ip_pFlashBaseAddress->MCRS & (FLASH_MCRS_EER_MASK);

    return ( 0U != ErrorFlags ) ? true : false;
}

uint32_t HsePort_Flash_GetEccErrorAddr( void )
{
    volatile uint32_t EccErrorAddr = 0;

    if( true == HsePort_Flash_CheckEccError() )
    {
        EccErrorAddr = C40_Ip_GetFailedAddress();
    }

    return EccErrorAddr;
}




#else

#error "don't support other rtd version!"

#endif




#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
