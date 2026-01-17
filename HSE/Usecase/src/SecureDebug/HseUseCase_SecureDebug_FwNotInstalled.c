/*******************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseUseCase_SecureDebug_FwNotInstalled.c
* Origin Date           :   Jan 23, 2024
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
*  Jan 23, 2024			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HseUseCase_SecureDebug_FwNotInstalled.c
 */

#ifdef __cplusplus
extern "C"{
#endif


#include "HseUsecase_Common.h"
#include "Power_Ip_MC_ME.h"

#define  LCCW_LEN               (8UL         )
#define  ADKP_LEN               (16UL        )
#define  IVT_ADDR_DEFAULT       (0x00400000UL)
#define  IVT_ADDR_BACK_UP       (0x10000000UL)
#define  LC_CONFIG_WORD_ADDR    (0x00500000UL)
#define  ADKP_WITHOUT_HSE_ADDR  (0x1B000080UL)
#define  ENABLE_OTP_OPERATION   (0UL         )

/* const var don't need put in non-cacheable ram */
/* 0xDADADADA|0xBABABABA correspond to OEM_PROD|IN_FIELD LC */
const uint8_t lccwVal[LCCW_LEN] = {0xda, 0xda, 0xda, 0xda, 0xff, 0xff, 0xff, 0xff};
const uint8_t adkpVal[ADKP_LEN] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f};

hseSrvResponse_t HseUseCase_SecureDebug_FwNotInstalled(void)
{
#if ENABLE_OTP_OPERATION
    /***************** OTP(One Time Programmed) *****************/
    /* Program ADKP at the UTEST used for device without HSE FW */
    ASSERT(FLS_JOB_OK == gHsePort_FlsIf.writeApi((uint32_t)ADKP_WITHOUT_HSE_ADDR, (uint8_t*)adkpVal, (uint32_t)ADKP_LEN));
#endif

    /* Backup the original IVT value in case of the update fail */
    ASSERT(HSE_SRV_RSP_OK == HseMid_SecureDebug_ConfigLcwAddr(IVT_ADDR_BACK_UP, IVT_ADDR_DEFAULT, LC_CONFIG_WORD_ADDR, FALSE));
    /* Change the IVT value for enabling LC advancement feature */
    ASSERT(HSE_SRV_RSP_OK == HseMid_SecureDebug_ConfigLcwAddr(IVT_ADDR_DEFAULT, IVT_ADDR_DEFAULT, LC_CONFIG_WORD_ADDR, TRUE ));

    /* Erase the location before new LCW can be programmed here */
    ASSERT(FLS_JOB_OK == gHsePort_FlsIf.eraseApi((uint32_t)LC_CONFIG_WORD_ADDR, 1U));
    ASSERT(FLS_JOB_OK == gHsePort_FlsIf.writeApi((uint32_t)LC_CONFIG_WORD_ADDR, (uint8_t*)lccwVal, (uint32_t)LCCW_LEN));

    /* The LC advancement takes effect after a functional reset */
    Power_Ip_MC_ME_SocTriggerResetEvent(POWER_IP_FUNC_RESET_MODE);

    return HSE_SRV_RSP_OK;
}


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
