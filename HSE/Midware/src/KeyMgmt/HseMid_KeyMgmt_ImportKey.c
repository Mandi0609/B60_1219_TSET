/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_KeyMgmt_ImportKey.c
* Origin Date           :   May 30, 2023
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
*  May 30, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_KeyMgmt_ImportKey.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include "ToolChain_Utils.h"

#include <HseMid_KeyMgmt_ConfigKey.h>

#include <HseFrm_Key_Import.h>
#include <HseMid_KeyMgmt_Utils.h>

#include "HseMid_Crypto_Cipher.h"
#include "HseMid_Crypto_Auth.h"

#include "printf.h"

#define HSEPORT_START_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

static hseKeyInfo_t gsImportKeyInfo ;

#define HSEPORT_STOP_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"


/*
  NVM keys:
    In empty slots, an encrypted key can be imported only authenticated, and a plain key
    can be imported with/without authentication (public keys must be imported in plain).
    In non-empty slots, NVM keys can be imported(overwritten) in plain/encrypted,
    but must authenticated
*/
hseSrvResponse_t HseMid_KeyMgmt_ImportKey(
        hseKeyHandle_t keyHandle,
        hseKeyInfo_t* pKeyElemInfo,
        hseMid_ImportKeyVal_t* pKeyVal,
        hseKeyFormat_t* pKeyFormat,
        hseFrm_KeyCipher_t* pCipher, hseFrm_KeyAuth_t* pAuth,
        bool needErase, bool keepCounter
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseKeyInfo_t* pKeyInfo = &gsImportKeyInfo;

    _TRY_START;

    /* keyInfo copy to non-cacheable */
    MEMCPY( pKeyInfo , pKeyElemInfo, sizeof(hseKeyInfo_t) );

    hseSrvResponse = HseMid_KeyMgmt_EraseOrKeepKeyCounter(keyHandle, needErase,keepCounter, &(pKeyInfo->keyCounter), 1 );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseFrm_Key_Import(keyHandle, pKeyInfo, (hseFrm_Key_t*)pKeyVal, NULL, pKeyFormat, pCipher, pAuth);
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    _TRY_END;

    return hseSrvResponse ;
}


/* decrypt and auth sym key, copy key value to pKeyVal */
hseSrvResponse_t HseMid_KeyMgmt_FormatKeyCipherAndAuth
(
        hseKeyHandle_t encryptKeyHandle,
        hseKeyHandle_t authKeyHandle,
        hseKeyInfo_t* pKeyInfo,
        hseMid_ImportKeyVal_t *pKeyVal,
        hseKeyFormat_t* pKeyFormat,
        hseFrm_KeyCipher_t *pCipher,
        hseFrm_KeyAuth_t *pAuth
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    hseFrm_KeyLen_t importKeyLen = {0};
    uint8_t i ;
    uint8_t* addr ;

    _TRY_START;

    HseFrm_Key_SetKeyLen(pKeyInfo, (uint16_t*)&importKeyLen, pKeyFormat );

    /* sym key import with encrypted */
    if( NULL != pCipher )
    {
        /* key usage check:
         * set      : HSE_KF_USAGE_ENCRYPT
         * not set  : HSE_KF_USAGE_KEY_PROVISION
         */
        hseSrvResponse = HseMid_KeyMgmt_CheckKeyFlags( encryptKeyHandle, HSE_KF_USAGE_ENCRYPT, HSE_KF_USAGE_KEY_PROVISION, NULL)
                   ? HSE_SRV_RSP_OK : HSEMID_KEYMGMT_ERROR_KEYFLAG;
        _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

        /*
           only RSA/ECC priv key and sym key ( pKey[2] ) can be imported with encrypted
           public keys can be imported in plain, only authenticated.
        */
        if( 0 != importKeyLen.keyLen[2] )
        {

            hseSrvResponse = HseMid_Crypto_Cipher(
                                            encryptKeyHandle,
                                            &(pCipher->cipherScheme),
                                            HSE_CIPHER_DIR_ENCRYPT,
                                            importKeyLen.keyLen[2], (const uint8_t*)pKeyVal->raw.pKey[2],
                                            (uint32_t*)(&(importKeyLen.keyLen[2])), (uint8_t*)pKeyVal->raw.pKey[2],
                                            NULL,
											NULL
                                          );

            _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
        }
    }

    /* sym key import with encrypted */
    if( NULL != pAuth )
    {
        /* key usage check:
         * set      : HSE_KF_USAGE_SIGN
         * not set  : HSE_KF_USAGE_KEY_PROVISION
         */
        hseSrvResponse = HseMid_KeyMgmt_CheckKeyFlags( authKeyHandle, HSE_KF_USAGE_SIGN, HSE_KF_USAGE_KEY_PROVISION, NULL)
                        ? HSE_SRV_RSP_OK : HSEMID_KEYMGMT_ERROR_KEYFLAG;
        _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

        /* Copy the symmetric key to key container */
        (void) MEMCPY( &(pAuth->pKeyContainer[0]), (const uint8_t*)pKeyInfo, sizeof(hseKeyInfo_t));

        for(
                addr = &(pAuth->pKeyContainer[sizeof(hseKeyInfo_t)]) , i = 0 ;
                i < ARRAY_SIZE(pKeyVal->raw.pKey) ;
                addr += importKeyLen.keyLen[i] , i++
            )
        {
            if( 0 == importKeyLen.keyLen[i] )
            {
                continue;
            }

            MEMCPY( addr, (const uint8_t*)pKeyVal->raw.pKey[i], importKeyLen.keyLen[i] );
        }

        hseSrvResponse = HseMid_Crypto_Auth(
                                    authKeyHandle,
                                    &(pAuth->authScheme),
                                    HSE_AUTH_DIR_GENERATE,
                                    (uint32_t)(pAuth->keyContainerLen), pAuth->pKeyContainer,
                                    (uint32_t*)(pAuth->pAuthLen[0]), pAuth->pAuth[0],
                                    (uint32_t*)(pAuth->pAuthLen[1]), pAuth->pAuth[1],
                                    NULL,
                                    NULL
                                  );

        _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    }

    _TRY_END;

    return hseSrvResponse ;
}


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
