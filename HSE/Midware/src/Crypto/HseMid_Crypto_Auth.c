/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_Crypto_Auth.c
* Origin Date           :   May 17, 2023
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
*  May 17, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_Crypto_Auth.c
 */

#ifdef __cplusplus
extern "C"{
#endif



#include "HseMid_Crypto_Auth.h"

#include <HseMid_KeyMgmt_Utils.h>

#include "printf.h"


hseAuthScheme_t* HseMid_Crypto_FillMacAuthScheme
(
    hseAuthScheme_t* pAuth,
    hseMacAlgo_t macAlgo,
    hseHashAlgo_t hashAlgo,
    const uint32_t ivLength,
    const uint8_t *pIV
)
{
    hseMacScheme_t* pMacSch = (hseMacScheme_t*)pAuth;

    pMacSch->macAlgo = macAlgo ;

    switch( pMacSch->macAlgo )
    {
        case HSE_MAC_ALGO_CMAC:
        {
            pMacSch->sch.cmac.cipherAlgo = HSE_CIPHER_ALGO_AES ;
            break;
        };
        case HSE_MAC_ALGO_GMAC:
        {
            pMacSch->sch.gmac.ivLength = ivLength ;
            pMacSch->sch.gmac.pIV = (HOST_ADDR)pIV ;
            break;
        };
        case HSE_MAC_ALGO_HMAC:
        {
            pMacSch->sch.hmac.hashAlgo = hashAlgo ;
            break;
        };
        default :
        {
            break;
        };
    }

    return pAuth ;
}

hseAuthScheme_t* HseMid_Crypto_FillSignAuthScheme
(
    hseAuthScheme_t* pAuth,
    hseSignSchemeEnum_t signSch,
    hseHashAlgo_t hashAlgo,
    const uint32_t saltLength,
    bool_t bHashEddsa,
    const uint32_t contextLength,
    const uint8_t *pContext
)
{
    hseSignScheme_t* pSignSch = (hseSignScheme_t*)pAuth;

    pSignSch->signSch = signSch ;

    switch( pSignSch->signSch )
    {
        case HSE_SIGN_ECDSA:
        {
            pSignSch->sch.ecdsa.hashAlgo = hashAlgo ;
            break;
        };
        case HSE_SIGN_EDDSA:
        {
            pSignSch->sch.eddsa.bHashEddsa = bHashEddsa ;
            pSignSch->sch.eddsa.contextLength = contextLength ;
            pSignSch->sch.eddsa.pContext = (HOST_ADDR)pContext ;
            break;
        };
        case HSE_SIGN_RSASSA_PKCS1_V15:
        {
            pSignSch->sch.rsaPkcs1v15.hashAlgo = hashAlgo ;
            break;
        };
        case HSE_SIGN_RSASSA_PSS:
        {
            pSignSch->sch.rsaPss.hashAlgo = hashAlgo ;
            pSignSch->sch.rsaPss.saltLength = saltLength;
            break;
        };
        default :
        {
            break;
        };
    }

    return pAuth ;
}

hseSrvResponse_t HseMid_Crypto_Auth
(
    hseKeyHandle_t keyHandle,
    hseAuthScheme_t* pAuth,
    hseAuthDir_t authDir,
    uint32_t inputLength, const uint8_t *pInput,
    uint32_t* pSignLen0, uint8_t* pSign0,
    uint32_t* pSignLen1, uint8_t* pSign1,
    hseFrm_SrvParam_t* pSrvParam,
    void* pReqParam
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    hseKeyInfo_t authKeyInfo ;
    hseKeyInfo_t* pKeyInfo = &authKeyInfo;

    _TRY_START;

    /* key usage check:
     * set      : HSE_KF_USAGE_SIGN or HSE_KF_USAGE_VERIFY
     * not set  : HSE_KF_USAGE_KEY_PROVISION
     */
    hseSrvResponse = HseMid_KeyMgmt_CheckKeyFlags(
                        keyHandle,
                        ( HSE_AUTH_DIR_GENERATE == authDir ) ? HSE_KF_USAGE_SIGN : HSE_KF_USAGE_VERIFY ,
                        HSE_KF_USAGE_KEY_PROVISION,
                        pKeyInfo
                        )
                   ? HSE_SRV_RSP_OK : HSEMID_KEYMGMT_ERROR_KEYFLAG;

    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    switch( pKeyInfo->keyType )
    {
        case HSE_KEY_TYPE_AES:
        case HSE_KEY_TYPE_HMAC:
        {
            hseSrvResponse = HseFrm_Crypto_Mac(
                                keyHandle,
                                (hseMacScheme_t*)pAuth,
                                authDir,
                                inputLength, (const uint8_t*)pInput,
                                pSignLen0, pSign0,
                                pSrvParam,
                                pReqParam
                        );

            break;
        };
        case HSE_KEY_TYPE_RSA_PAIR:
        case HSE_KEY_TYPE_RSA_PUB:
        case HSE_KEY_TYPE_RSA_PUB_EXT:
        case HSE_KEY_TYPE_ECC_PAIR:
        case HSE_KEY_TYPE_ECC_PUB:
        case HSE_KEY_TYPE_ECC_PUB_EXT:
        {
            hseSrvResponse =  HseFrm_Crypto_Sign(
                                    keyHandle,
                                    (hseSignScheme_t*)pAuth,
                                    authDir,
                                    inputLength, (const uint8_t*)pInput,
                                    pSignLen0, pSign0,
                                    pSignLen1, pSign1,
                                    (bool_t)pAuth->sigScheme.sch.eddsa.bHashEddsa,
                                    pSrvParam,
                                    pReqParam
                                );
            break;
        };

        default:
        {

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
