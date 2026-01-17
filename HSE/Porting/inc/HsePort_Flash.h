/****************************************************************************
* Project               :   HseLib_TemplateProject_Rtd300
* Filename              :   HsePort_Flash.h
* Origin Date           :   Jul 28, 2023
* Version               :   X.X.X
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
*************** INTERFACE CHANGE LIST ****************************************/
/*************** HEADER REVISION LOG *****************************************
*      Date          Version     Author         Description 
*  Jul 28, 2023			1.0		nxf55009 
*
*****************************************************************************/
/** @file 
 *  @brief This module : HsePort_Flash.h
 * 
 *  This is the header file for the definition :
 */
#ifndef PORTING_INC_HSEPORT_FLASH_H_
#define PORTING_INC_HSEPORT_FLASH_H_

#ifdef __cplusplus
extern "C"{
#endif


/*=============================================================================
 *                                 INCLUDE FILES
 =============================================================================*/
#include "Mcal.h"
#include "C40_Ip.h"
#include "C40_Ip_Cfg.h"
/*=============================================================================
                                      MACROS
==============================================================================*/

#if ((C40_IP_SW_MAJOR_VERSION_H == 4) && \
     (C40_IP_SW_MINOR_VERSION_H == 0) && \
     (C40_IP_SW_PATCH_VERSION_H == 0) \
    )

#define FLS_MASTER_ID                (0U)

/* program data registers (DATA0 - DATA31) */
#define FLS_PROGRAM_DATA_REG_SIZE    (4u)
#define FLS_PROGRAM_DATA_REG_NUM     (32u)
#define FLS_PROGRAM_MAX_LEN          (C40_IP_WRITE_MAX_SIZE)
#define FLS_PROGRAM_MIN_LEN          (C40_IP_WRITE_DOUBLE_WORD)

#define FLS_SECTOR_MIN_ERASE_SIZE    (C40_IP_SECTOR_SIZE)

#define HOST_FLASH_RAM_CODE          (1)

#elif ((C40_IP_SW_MAJOR_VERSION_H == 3) && \
      (C40_IP_SW_MINOR_VERSION_H == 0) && \
      (C40_IP_SW_PATCH_VERSION_H == 0) \
    )

#define FLS_MASTER_ID                (0U)

/* program data registers (DATA0 - DATA31) */
#define FLS_PROGRAM_DATA_REG_SIZE    (4u)
#define FLS_PROGRAM_DATA_REG_NUM     (32u)
#define FLS_PROGRAM_MAX_LEN          (C40_DATA_SIZE_BYTES_U32)
#define FLS_PROGRAM_MIN_LEN          (C40_WRITE_DOUBLE_WORD)

#define FLS_SECTOR_MIN_ERASE_SIZE    (C40_SECTOR_SIZE)

#define HOST_FLASH_RAM_CODE          (1)

#else

#error "don't support other rtd version!"

#endif

/*=============================================================================
 *                        Definition (Fls block information)
 =============================================================================*/
#define FLSBLOCK_HSE_GSR_ERR_GENERAL    (0u)

/*=============================================================================
 *                        TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
 =============================================================================*/
typedef enum
{
    FLS_JOB_OK                = 0x5AA5U,    /* Successful job */
    FLS_JOB_FAILED            = 0x27E4U,    /* Errors because of failed hardware */
    FLS_TIMEOUT_FAILED        = 0x2BD4U,    /* Errors because of failed timeout */
    FLS_INPUT_PARAM_FAILED    = 0x2DB4U,    /* Errors because of input parma */
    FLS_BLANK_CHECK_FAILED    = 0x2E74U,    /* Errors because of failed blank check */
    FLS_PROGRAM_VERIFY_FAILED = 0x33CCU,    /* Errors because of failed program verify */
    FLS_USER_TEST_BREAK_SBC   = 0x35ACU,    /* Break single bit correction */
    FLS_USER_TEST_BREAK_DBD   = 0x366CU     /* Break double bit detection */
} Fls_CheckStatusType;
/*=============================================================================
                                     CONSTANTS
==============================================================================*/

/*=============================================================================
 *                               GLOBAL VARIABLES
 =============================================================================*/
#define BLOCK0_IVT_ADDRESS              0x00400000U
#define BLOCK1_IVT_ADDRESS              0x00500000U
#define BLOCK2_IVT_ADDRESS              0x00600000U
#define BLOCK3_IVT_ADDRESS              0x00700000U

#define DFLASH_IVT_ADDRESS              0x10000000U
/*=============================================================================
                                FUNCTION PROTOTYPES
==============================================================================*/

//Fls_CheckStatusType HostFlash_Init(void);


#if ( 1 == C40_RAM_CODE_ENABLE )
/* ram code start */
#define HSEPORT_START_SEC_ITCM_TEXT
#include "HsePort_MemMap.h"
#endif

Fls_CheckStatusType HsePort_Flash_Write(uint32_t DestAddress,
        uint8_t* SourceAddress, uint32_t Length);

Fls_CheckStatusType HsePort_Flash_Erase(uint32_t DestAddress,
        uint32_t NoOfSectors);

//Fls_CheckStatusType HostFlash_EraseByLen(uint32_t Address, uint32_t Length);

#if ( 1 == C40_RAM_CODE_ENABLE )
/* ram code end */
#define HSEPORT_STOP_SEC_ITCM_TEXT
#include "HsePort_MemMap.h"
#endif

bool HsePort_Flash_CheckEccError( void );

uint32_t HsePort_Flash_GetEccErrorAddr( void );


#ifdef __cplusplus
}
#endif

#endif /* PORTING_INC_HSEPORT_FLASH_H_ */
/** @} */
