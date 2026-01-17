/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseErrLog.h
* Origin Date           :   July 18, 2023
* Version               :   X.X.X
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
*************** INTERFACE CHANGE LIST ****************************************/
/*************** HEADER REVISION LOG *****************************************
*      Date          Version     Author         Description 
*  July 18, 2023       1.0      nxf92111
*
*****************************************************************************/
/** @file 
*  @brief This module : HseErrLog.h
* 
*  This is the header file for the definition :
*/
#ifndef HSEERRLOG_INC_HSEERRLOG_H_
#define HSEERRLOG_INC_HSEERRLOG_H_

 

#ifdef __cplusplus
extern "C"{
#endif

#include "hse_gpr_status.h"
#include "hse_status_and_errors.h"
#include "HseErrLog_Cfg.h"

#define HSE_GPR_ADDR                        HSE_GPR_STATUS_ADDRESS

#define HSE_ERASE_DFLASH_KEY_STORE          ( ((uint32_t)(((uint32_t)(1)) << 16)) )
#define HSE_ERASE_DFLASH_CONFIGDATA         ( ((uint32_t)(((uint32_t)(1)) << 17)) )
#define HSE_ERASE_DFLASH_MONOTONIC_CNT      ( ((uint32_t)(((uint32_t)(1)) << 18)) )

#define HSE_GPR_ERR_MASK                    (HSE_ERASE_DFLASH_KEY_STORE | HSE_ERASE_DFLASH_CONFIGDATA | HSE_ERASE_DFLASH_MONOTONIC_CNT)
#define HSE_GPR_ERR_NUM                     3U



#define HSE_GSR_ADDR                        (0x4038C118)
/*
#define HSE_ERR_GENERAL                     ( ((uint32_t)(((uint32_t)(1)) <<  0)) )
#define HSE_WA_SMR_PERIODIC_CHECK_FAILED    ( ((uint32_t)(((uint32_t)(1)) <<  8)) )
#define HSE_WA_DATA_FLASH_INTEGRITY_FAIL    ( ((uint32_t)(((uint32_t)(1)) <<  9)) )
#define HSE_WA_RNG_NOT_INIT                 ( ((uint32_t)(((uint32_t)(1)) << 10)) )
*/
#define HSE_GSR_ERR_MASK                    (HSE_ERR_GENERAL | HSE_WA_SMR_PERIODIC_CHECK_FAILED | HSE_WA_DATA_FLASH_INTEGRITY_FAIL | HSE_WA_RNG_NOT_INIT)
#define HSE_GSR_ERR_NUM                     4U


void HseErrLog_Init(void);

#ifdef __cplusplus
}
#endif

 

#endif /* HSEERRLOG_INC_HSEERRLOG_H_ */
/** @} */
