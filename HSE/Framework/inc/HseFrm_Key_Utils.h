/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_KeyUtils.h
* Origin Date           :   Jun 15, 2023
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
*  Jun 15, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_KeyUtils.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef FRAMEWORK_INC_HSEFRM_KEY_UTILS_H_
#define FRAMEWORK_INC_HSEFRM_KEY_UTILS_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "HseFrm_Common.h"


hseSrvResponse_t HseFrm_Key_EraseSingle
(
    hseKeyHandle_t        keyHandle
);

hseSrvResponse_t HseFrm_Key_GetKeyInfo
(
	hseKeyHandle_t keyHandle,
	hseKeyInfo_t* pKeyInfo
);

hseSrvResponse_t HseFrm_Key_Verify
(
    hseKeyHandle_t keyHandle,
    hseKeyHandle_t cmackeyHandle,
    hseKeyVerAlgo_t keyVerAlgo,
    uint8_t tagLen, uint8_t* pTag
);

void HseFrm_Key_SetKeyLen
(
	hseKeyInfo_t* pKeyInfo,
	uint16_t keyLen[],
	hseKeyFormat_t* pKeyFormat
);


uint16_t HseFrm_Key_CalcEccPubLen
(
	hseEccCurveId_t eccCurveId,
	hseEccKeyFormat_t eccKeyFormat,
	uint16_t keyBitLen
);


hseSrvResponse_t HseFrm_Key_LoadEccCurve
(
    hseEccCurveId_t eccCurveId,
    hseKeyBits_t nBitLength,
    hseKeyBits_t pBitLength,
    const uint8_t* pA,
    const uint8_t* pB,
    const uint8_t* pG,
    const uint8_t* pN,
    const uint8_t* pP
);



#ifdef __cplusplus
}
#endif

#endif /* FRAMEWORK_INC_HSEFRM_KEY_UTILS_H_ */
/** @} */
