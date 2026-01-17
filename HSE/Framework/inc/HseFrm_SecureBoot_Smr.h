/****************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseFrm_SecureBoot_Smr.h
* Origin Date           :   Jan 8, 2024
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
*  Jan 8, 2024			1.0		nxf55009 
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_SecureBoot_Smr.h
 * 
 *  This is the header file for the definition :
 */
#ifndef FRAMEWORK_INC_HSEFRM_SECUREBOOT_SMR_H_
#define FRAMEWORK_INC_HSEFRM_SECUREBOOT_SMR_H_

#ifdef __cplusplus
extern "C"{
#endif


#include "HseFrm_Common.h"



hseSrvResponse_t HseFrm_SecureBoot_InstallSmrEntry
(
    const uint8_t entryIndex,
    const hseSmrEntry_t *pSmrEntry,
    const uint8_t *pData,
    const uint32_t dataLen,
    const uint8_t *pSign0,
    const uint8_t *pSign1,
    const uint32_t SignLen0,
    const uint32_t SignLen1
);

hseSrvResponse_t HseFrm_SecureBoot_VerifySmrEntry
(
    uint32_t entryIndex,
    hseSmrVerificationOptions_t options
);

hseSrvResponse_t HseFrm_SecureBoot_EraseSmrEntry
(
    uint32_t entryIndex
);

#ifdef __cplusplus
}
#endif

#endif /* FRAMEWORK_INC_HSEFRM_SECUREBOOT_SMR_H_ */
/** @} */
