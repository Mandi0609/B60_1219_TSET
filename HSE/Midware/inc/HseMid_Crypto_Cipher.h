/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_Crypto_Cipher.h
* Origin Date           :   May 16, 2023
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
*  May 16, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_Crypto_Cipher.h
 * 
 *  This is the header file for the definition : 
 */
#ifndef MIDWARE_INC_HSEMID_CIPHER_H_
#define MIDWARE_INC_HSEMID_CIPHER_H_

#ifdef __cplusplus
extern "C"{
#endif

#include <HseFrm_Crypto_Aead.h>
#include <HseFrm_Crypto_RsaCipher.h>
#include <HseFrm_Crypto_SymCipher.h>


hseCipherScheme_t* HseMid_Crypto_FillSymCipherScheme
(
	hseCipherScheme_t* pCipher,
	hseCipherAlgo_t cipherAlgo,
	hseCipherBlockMode_t cipherBlockMode,
	const uint32_t ivLength,
	const uint8_t* pIV
);

hseCipherScheme_t* HseMid_Crypto_FillRsaCipherScheme
(
	hseCipherScheme_t* pCipher,
	hseRsaAlgo_t rsaAlgo,
	hseHashAlgo_t hashAlgo,
	const uint32_t labelLength,
	const uint8_t *pLabel
);

hseCipherScheme_t* HseMid_Crypto_FillAeadCipherScheme
(
	hseCipherScheme_t* pCipher,
	hseAuthCipherMode_t authCipherMode,
	const uint32_t ivLength,
	const uint8_t* pIV,
	const uint32_t aadLength,
	const uint8_t* pAAD,
	const uint32_t tagLength,
	uint8_t* pTag
);

hseSrvResponse_t HseMid_Crypto_Cipher
(
	hseKeyHandle_t keyHandle,
	hseCipherScheme_t* pCipher,
	hseCipherDir_t cipherDir,
	uint32_t inputLength, const uint8_t *pInput,
	uint32_t* pOutputLength, uint8_t *pOutput,
    hseFrm_SrvParam_t* pSrvParam,
    void* pReqParam
);



#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_CIPHER_H_ */
/** @} */
