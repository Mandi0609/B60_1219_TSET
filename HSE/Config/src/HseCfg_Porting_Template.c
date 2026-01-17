/*******************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseCfg_Porting_Template.c
* Origin Date           :   Jan 3, 2024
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
*  Jan 3, 2024			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HseCfg_Porting_Template.c
 */

#ifdef __cplusplus
extern "C"{
#endif


#include <HseCfg_Porting_Template.h>

const hsePort_HseIf_t gsHseIfCfg =
{
    .reqApi    =   HsePort_Mu_SendSrvReq,
    /* default cfg */
    .reqParam =
    {
        .reqType        = HSE_PORT_REQ_TYPE_SYNC,
        .muId           = 0,
        .timeout        = 0xfffffff,
        .pfCallback     = NULL,
        .pCallbackParam = NULL,
    },
};

const hsePort_FlsIf_t gsFlsIfCfg =
{
    .eraseSectorSize    =   0x2000u,
    .writeDataSize      =   8u,
#if 1
    .eraseApi           =   HsePort_Flash_Erase,
    .writeApi           =   HsePort_Flash_Write,
#else
    .eraseApi           =   NULL,
    .writeApi           =   NULL,
#endif
};

const hsePort_MutexIf_t gsMutexIfCfg[] =
{
    {
        .LockId = HSE_LOCK_FLASH,
        .FlashCheckId = HSE_FLASH_CHECK,
        .statecheckApi  =   HsePort_Mutex_CheckFlashStatus,
    },

    {
        .LockId = APP_LOCK_FLASH,
        .FlashCheckId = C40_FLASH_CHECK,
        .statecheckApi  =   HsePort_Mutex_CheckFlashStatus,
    }
};

const hsePort_HseClkIf_t gHseClkIfCfg =
{
    .FxoscMagicNum = FXOSC_ENABLE_MAGIC_NUMBER,
    .FxoscGmsel = FXOSC_GMSEL,
    .FxoscEocv = FXOSC_EOCV,
    .FxoscCrystalFreq = FXOSC_CRYSTAL_FREQ,
    .HseClockOpt = HSE_CLK_MODE_AND_GSKT_CTRL,
    .LockStepEn = true,
};


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
