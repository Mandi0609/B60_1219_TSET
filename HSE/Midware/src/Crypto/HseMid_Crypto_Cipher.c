/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_Crypto_Cipher.c
* Origin Date           :   May 16, 2023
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
*  May 16, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_Crypto_Cipher.c
 */

#ifdef __cplusplus
extern "C"{
#endif



#include "HseMid_Crypto_Cipher.h"

#include <HseMid_KeyMgmt_Utils.h>
#include "HseMid_Crypto_Utils.h"

#include "printf.h"



hseCipherScheme_t* HseMid_Crypto_FillSymCipherScheme
(
        hseCipherScheme_t* pCipher,
        hseCipherAlgo_t cipherAlgo,
        hseCipherBlockMode_t cipherBlockMode,
        const uint32_t ivLength,
        const uint8_t* pIV
)
{
    hseSymCipherScheme_t* pSymCipher = (hseSymCipherScheme_t*)pCipher;

    pSymCipher->cipherAlgo = cipherAlgo ;
    pSymCipher->ivLength = (uint32_t)ivLength ;
    pSymCipher->pIV = (HOST_ADDR)pIV ;
    pSymCipher->cipherBlockMode = cipherBlockMode ;

    return pCipher ;
}

hseCipherScheme_t* HseMid_Crypto_FillRsaCipherScheme
(
        hseCipherScheme_t* pCipher,
        hseRsaAlgo_t rsaAlgo,
        hseHashAlgo_t hashAlgo,
        const uint32_t labelLength,
        const uint8_t *pLabel
)
{
    hseRsaCipherScheme_t* pRsaCipher = (hseRsaCipherScheme_t*)pCipher;

    pRsaCipher->rsaAlgo = rsaAlgo ;

    if( HSE_RSA_ALGO_RSAES_OAEP == pRsaCipher->rsaAlgo )
    {
        pRsaCipher->sch.rsaOAEP.hashAlgo = hashAlgo;
        pRsaCipher->sch.rsaOAEP.labelLength = (uint32_t)labelLength;
        pRsaCipher->sch.rsaOAEP.pLabel = (HOST_ADDR)pLabel;
    }

    return pCipher ;
}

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
)
{
    hseAeadScheme_t* pAeadCipher = (hseAeadScheme_t*)pCipher;

    pAeadCipher->authCipherMode = authCipherMode ;
    pAeadCipher->ivLength = (uint32_t)ivLength;
    pAeadCipher->pIV = (HOST_ADDR)pIV;
    pAeadCipher->aadLength = (uint32_t)aadLength;
    pAeadCipher->pAAD = (HOST_ADDR)pAAD;
    pAeadCipher->tagLength = (uint16_t)tagLength;
    pAeadCipher->pTag = (HOST_ADDR)pTag;

    return pCipher ;
}



hseSrvResponse_t HseMid_Crypto_Cipher
(
    hseKeyHandle_t keyHandle,
    hseCipherScheme_t* pCipher,
    hseCipherDir_t cipherDir,
    uint32_t inputLength, const uint8_t *pInput,
    uint32_t* pOutputLength, uint8_t *pOutput,
    hseFrm_SrvParam_t* pSrvParam,
    void* pReqParam
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    hseKeyInfo_t cipherKeyInfo ;
    hseKeyInfo_t* pKeyInfo = &cipherKeyInfo;

    _TRY_START;

    /* key usage check:
     * set      : HSE_KF_USAGE_ENCRYPT or HSE_KF_USAGE_DECRYPT
     * not set  : HSE_KF_USAGE_KEY_PROVISION
     */
    hseSrvResponse = HseMid_KeyMgmt_CheckKeyFlags(
                        keyHandle,
                        ( HSE_CIPHER_DIR_ENCRYPT == cipherDir ) ? HSE_KF_USAGE_ENCRYPT : HSE_KF_USAGE_DECRYPT ,
                        HSE_KF_USAGE_KEY_PROVISION,
                        pKeyInfo
                        )
                   ? HSE_SRV_RSP_OK : HSEMID_KEYMGMT_ERROR_KEYFLAG;

    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    switch( pKeyInfo->keyType )
    {
        case HSE_KEY_TYPE_AES:
        {
            if( HSE_CIPHER_ALGO_AES == pCipher->symCipher.cipherAlgo )
            {
                hseSrvResponse = HseFrm_Crypto_SymCipher(
                        keyHandle,
                        pCipher->symCipher.cipherAlgo,
                        pCipher->symCipher.cipherBlockMode,
                        cipherDir,
                        (const uint8_t*)pCipher->symCipher.pIV,
                        inputLength, (const uint8_t*)pInput,
                        pOutput,
						pSrvParam,
                        pReqParam
                        );

            }
            else if(
                        ( HSE_AUTH_CIPHER_MODE_CCM == pCipher->aeadCipher.authCipherMode ) ||
                        ( HSE_AUTH_CIPHER_MODE_GCM == pCipher->aeadCipher.authCipherMode )
                    )
            {
                hseSrvResponse = HseFrm_Crypto_Aead(
                        keyHandle,
                        pCipher->aeadCipher.authCipherMode,
                        cipherDir,
                        pCipher->aeadCipher.ivLength, (const uint8_t*)pCipher->aeadCipher.pIV,
                        pCipher->aeadCipher.aadLength , (const uint8_t*)pCipher->aeadCipher.pAAD,
                        inputLength, pInput,
                        pOutput,
                        pCipher->aeadCipher.tagLength, (uint8_t*)pCipher->aeadCipher.pTag,
						pSrvParam,
                        pReqParam
                        );

            }

            break;
        };
        case HSE_KEY_TYPE_RSA_PAIR:
        case HSE_KEY_TYPE_RSA_PUB:
        case HSE_KEY_TYPE_RSA_PUB_EXT:
        {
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
            if( HSE_CIPHER_DIR_ENCRYPT == cipherDir )
            {
                hseSrvResponse = HseMid_Cipher_CheckRsaCipherEncryptInputLen(
                        pCipher->rsaCipher.rsaAlgo,
                        pKeyInfo->keyBitLen,
                        HseMid_Crypto_GetHashOutLenByAlgo( pCipher->rsaCipher.sch.rsaOAEP.hashAlgo ),
                        inputLength
                        );
                _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
            }

            hseSrvResponse = HseFrm_Crypto_RsaCipher(
                                keyHandle,
                                pCipher->rsaCipher,
                                cipherDir,
                                inputLength , pInput,
                                pOutputLength , pOutput,
								pReqParam
                            );

            break;
        };

        default:
        {
            /* can't use the key to encrypt */
            break;
        }
    }
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    _TRY_END;

    return hseSrvResponse ;
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
