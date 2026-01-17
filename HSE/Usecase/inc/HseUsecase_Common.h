/****************************************************************************
* Project               :   HseLib_KeyMgmt_ImportKey
* Filename              :   HseUsecase_Common.h
* Origin Date           :   Feb 28, 2023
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
*  Feb 28, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_Common.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef USECASE_INC_HSEUSECASE_COMMON_H_
#define USECASE_INC_HSEUSECASE_COMMON_H_

#ifdef __cplusplus
extern "C"{
#endif

/************************************************************/
#if defined(S32K344)
#include "S32K344_DCM.h"
#elif defined(S32K312)
#include "S32K312_DCM.h"
#elif defined(S32K358)
#include "S32K358_DCM.h"
#else
//#error "add header file for more platfrom!"
#endif

#if defined(S32K344)
#include "S32K344_CONFIGURATION_GPR.h"
#elif defined(S32K312)
#include "S32K312_CONFIGURATION_GPR.h"
#elif defined(S32K358)
#include "S32K358_DCM.h"
#else
//#error "add header file for more platfrom!"
#endif

/************************************************************/
//#include <Bsp.h>
#include "HsePort.h"
/************************************************************/
#include "ToolChain_Utils.h"
/************************************************************/
#include "printf.h"
/************************************************************/

/************************************************************/
#include "HseFrm_Admin_Update.h"
#include "HseFrm_Admin_EraseNvm.h"
#include "HseFrm_Admin_FwIntegrityCheck.h"
#include "HseFrm_Admin_ActivePassiveBlock.h"
#include "HseFrm_Admin_PublishNvmKeyStoreRamToFlash.h"

#include "HseFrm_Key_Common.h"
#include "HseFrm_Key_Format.h"
#include "HseFrm_Key_Import.h"

#include "HseFrm_Crypto_Mac.h"
#include "HseFrm_Crypto_SymCipher.h"
#include "HseFrm_Crypto_Hash.h"
#include "HseFrm_Crypto_RsaCipher.h"

#include "HseFrm_SecureBoot_Smr.h"
#include "HseFrm_SecureBoot_Cr.h"
#include "HseFrm_Random.h"
#include "HseFrm_MonoCnt.h"
/************************************************************/

/************************************************************/
#include "HseMid_Admin_Attr.h"
#include "HseMid_Crypto_Auth.h"
#include "HseMid_Crypto_Cipher.h"
#include "HseMid_KeyMgmt_Utils.h"
#include "HseMid_KeyMgmt_ConfigKey.h"
#include "HseMid_KeyMgmt_ExportKey.h"
#include "HseMid_SecureBoot.h"
#include "HseMid_SecureBoot_Utils.h"
#include "HseMid_SecureDebug.h"
/************************************************************/
#include "HseUsecase_GlobalVar.h"
/************************************************************/
#include "HseCfg.h"
/************************************************************/

#if !defined(ARRAY_SIZE)
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif

#if 0
#define ASSERT(condition) \
do {                      \
    if(!(condition))      \
        __asm("BKPT #0"); \
} while(0)
#else
#define ASSERT(condition)   \
    do {                    \
        if(!(condition))    \
            while(1);       \
    } while(0)
#endif

#ifdef __cplusplus
}
#endif

#endif /* USECASE_INC_HSEUSECASE_COMMON_H_ */
/** @} */
