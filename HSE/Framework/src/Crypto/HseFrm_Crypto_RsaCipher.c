/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Crypto_RsaCipher.c
* Origin Date           :   Jun 12, 2023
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
*      Date          Version     Author         Description 
*  Jun 12, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Crypto_RsaCipher.c 
 */

#ifdef __cplusplus
extern "C"{
#endif



#include <HseFrm_Crypto_RsaCipher.h>




/*
    The length of the ciphertext should be
    HSE_BITS_TO_BYTES(keyBitLen) .

    The length of the plaintext (in bytes):

    For RSAES NO PADDING, the Input Length
    must be less than or equal to HSE_BITS_TO_BYTES(keyBitLen),
    and pInput is considered a big-endian integer.

    For RSAES-PKCS1-v1_5, the Input Length
    shall not be greater than HSE_BITS_TO_BYTES(keyBitLen) -11 bytes.

    For RSAES-OAEP, Input Length shall not be
    greater than HSE_BITS_TO_BYTES(keyBitLen) - 2 * hashLen - 2 bytes.
*/
hseSrvResponse_t HseFrm_Crypto_RsaCipher
(
	hseKeyHandle_t keyHandle,
	hseRsaCipherScheme_t rsaScheme,
	hseCipherDir_t cipherDir,
	uint32_t inputLength, const uint8_t* pInput,
	uint32_t* pOutputLength, uint8_t* pOutput,
	void* pReqParam
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;
    hseRsaCipherSrv_t *pRsaCipherSrv = &(pHseSrvDesc->hseSrv.rsaCipherReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_RSA_CIPHER;

    pRsaCipherSrv->cipherDir = cipherDir;
    pRsaCipherSrv->rsaScheme = rsaScheme;
    pRsaCipherSrv->keyHandle = keyHandle;

    pRsaCipherSrv->pInput = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pInput);
    pRsaCipherSrv->inputLength = inputLength;
    pRsaCipherSrv->pOutput = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pOutput);
    pRsaCipherSrv->pOutputLength = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pOutputLength);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , pReqParam );

    return hseSrvResponse;
}




#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
