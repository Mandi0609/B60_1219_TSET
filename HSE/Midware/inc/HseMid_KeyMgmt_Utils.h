/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_KeyMgmt_Utils.h
* Origin Date           :   Mar 16, 2023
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
*  Mar 16, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_KeyMgmt_Utils.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef MIDWARE_INC_HSEMID_KEYMGMT_UTILS_H_
#define MIDWARE_INC_HSEMID_KEYMGMT_UTILS_H_

#ifdef __cplusplus
extern "C"{
#endif
#include <HseFrm_Key_Utils.h>



#define HSEMID_KEYMGMT_ERROR_KEYFLAG (0xA5A50001)
#define HSEMID_KEYMGMT_ERROR_NULL_ADDR (0xA5A50002)



uint32_t HseMid_KeyMgmt_EraseOrKeepKeyCounter
(
        hseKeyHandle_t keyHandle,
        bool needErase,
        bool keepCounter,
        uint32_t* pKeyCounter,
        uint32_t increase
);

bool HseMid_KeyMgmt_CheckKeyFlags
(
        hseKeyHandle_t targetKeyHandle,
        hseKeyFlags_t keyFlags,
        hseKeyFlags_t keyFlagsNotSet,
        hseKeyInfo_t* pKeyInfo
);

hseSrvResponse_t HseMid_KeyMgmt_GetKeyBitLen(hseKeyHandle_t keyHandle, uint16_t* pKeyBitLen, hseKeyInfo_t* pKeyInfo);

hseSrvResponse_t HseMid_KeyMgmt_GetKeyInfo(hseKeyHandle_t keyHandle, hseKeyInfo_t* pKeyInfo);


#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_KEYMGMT_UTILS_H_ */
/** @} */
