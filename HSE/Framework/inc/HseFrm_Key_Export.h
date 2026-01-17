/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Key_Export.h
* Origin Date           :   May 30, 2023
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
*  May 30, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Key_ExportKey.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef FRAMEWORK_INC_HSEFRM_KEY_EXPORT_H_
#define FRAMEWORK_INC_HSEFRM_KEY_EXPORT_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "HseFrm_Common.h"


hseSrvResponse_t HseFrm_Key_Export
(
        hseKeyHandle_t targetKeyHandle,
        hseKeyInfo_t* pKeyInfo,
        hseFrm_Key_t* pKey,
        hseFrm_KeyLen_t* pKeyLen,
        hseKeyFormat_t* pKeyFormat,
        hseFrm_KeyCipher_t *pCipher,
        hseFrm_KeyAuth_t *pAuth
);


#ifdef __cplusplus
}
#endif

#endif /* FRAMEWORK_INC_HSEFRM_KEY_EXPORT_H_ */
/** @} */
