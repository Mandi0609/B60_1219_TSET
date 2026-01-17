/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Aead.h
* Origin Date           :   Jun 12, 2023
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
*  Jun 12, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Aead.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef FRAMEWORK_INC_HSEFRM_CRYPTO_AEAD_H_
#define FRAMEWORK_INC_HSEFRM_CRYPTO_AEAD_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "HseFrm_Common.h"


hseSrvResponse_t HseFrm_Crypto_Aead
(
	hseKeyHandle_t keyHandle,
	hseAuthCipherMode_t authCipherMode,
	hseCipherDir_t cipherDir,
	uint32_t ivLength, const uint8_t* pIV,
	uint32_t aadLength, const uint8_t *pAAD,
	uint32_t inputLength, const uint8_t* pInput,
	uint8_t* pOutput,
	uint32_t tagLength, uint8_t *pTag,
	hseFrm_SrvParam_t* pSrvParam,
	void* pReqParam
);




#ifdef __cplusplus
}
#endif

#endif /* FRAMEWORK_INC_HSEFRM_CRYPTO_AEAD_H_ */
/** @} */
