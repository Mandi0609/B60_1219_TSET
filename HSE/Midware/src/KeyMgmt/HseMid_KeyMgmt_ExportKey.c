/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMidware_KeyMgmt_ExportKey.c
* Origin Date           :   Mar 8, 2023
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
*  Mar 8, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMidware_KeyMgmt_ExportKey.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include "HseMid_KeyMgmt_ExportKey.h"
#include "HseMid_KeyMgmt_Utils.h"

#include "HseMid_Crypto_Cipher.h"
#include "HseMid_Crypto_Auth.h"

#include "printf.h"


/* auth key container and decrypt SYM key or RSA/ECC priv key , copy key value to pKeyVal */
/*
 only RSA/ECC priv key and sym key ( pKey[2] ) can be imported with encrypted
 public keys can be imported in plain, only authenticated.
 */
/*
         hseFrm_KeyLen_t *pKeyLen,
 */
hseSrvResponse_t HseMid_KeyMgmt_GetPlainSymKey
(
        hseKeyHandle_t decryptKeyHandle,
        hseKeyHandle_t authKeyHandle,
        hseKeyInfo_t* pKeyInfo,
        hseMid_ExportKeyVal_t *pKeyVal,

        hseFrm_KeyCipher_t *pCipher,
        hseFrm_KeyAuth_t *pAuth
)
{

    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    _TRY_START;

    /* sym key can not export without encrypted */
    hseSrvResponse = NULL != pCipher
                   ? HSE_SRV_RSP_OK : HSEMID_KEYMGMT_ERROR_NULL_ADDR;
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /* check if the key flag "HSE_KF_USAGE_DECRYPT"(set) , "HSE_KF_USAGE_KEY_PROVISION"(not set)
      PROVISION key can only be used for key PROVISION, can not used for normal decrypt or auth/verify
     */
    hseSrvResponse = HseMid_KeyMgmt_CheckKeyFlags( decryptKeyHandle, HSE_KF_USAGE_DECRYPT, HSE_KF_USAGE_KEY_PROVISION, NULL )
                   ? HSE_SRV_RSP_OK : HSEMID_KEYMGMT_ERROR_KEYFLAG;
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /* if need auth */
    if( NULL != pAuth )
    {
        hseSrvResponse = HseMid_KeyMgmt_CheckKeyFlags( authKeyHandle, HSE_KF_USAGE_VERIFY, HSE_KF_USAGE_KEY_PROVISION, NULL  )
                       ? HSE_SRV_RSP_OK : HSEMID_KEYMGMT_ERROR_KEYFLAG;
        _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

        hseSrvResponse = HseMid_Crypto_Auth(
                                    authKeyHandle,
                                    &(pAuth->authScheme),
                                    HSE_AUTH_DIR_VERIFY,
                                    (uint32_t)(pAuth->keyContainerLen), pAuth->pKeyContainer,
                                    (uint32_t*)(pAuth->pAuthLen[0]), pAuth->pAuth[0],
                                    (uint32_t*)(pAuth->pAuthLen[1]), pAuth->pAuth[1],
                                    NULL,
                                    NULL
                                  );

        _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

        /* Copy the symmetric key to original buffer */
        (void) MEMCPY( (uint8_t*)pKeyInfo, &(pAuth->pKeyContainer[0]), sizeof(hseKeyInfo_t));
        (void) MEMCPY( (uint8_t*)pKeyVal->sym.pKey, &(pAuth->pKeyContainer[sizeof(hseKeyInfo_t)]) , BITS_TO_BYTES(pKeyInfo->keyBitLen) );
    }

    hseSrvResponse = HseMid_Crypto_Cipher(
									decryptKeyHandle,
									&(pCipher->cipherScheme),
									HSE_CIPHER_DIR_DECRYPT,
									BITS_TO_BYTES(pKeyInfo->keyBitLen), (const uint8_t*)pKeyVal->sym.pKey,
									NULL, (uint8_t*)pKeyVal->sym.pKey,
                                    NULL,
									NULL
								);

    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    _TRY_END;

    return hseSrvResponse;
}

/* export plain key */
hseSrvResponse_t HseMid_KeyMgmt_ExportKey
(
        hseKeyHandle_t targetKeyHandle,
        hseKeyInfo_t* pKeyElemInfo,
        hseMid_ExportKeyVal_t* pKeyVal,
        hseMid_ExportKeyLen_t* pKeyLen,
        hseKeyFormat_t* pKeyFormat,
        hseFrm_KeyCipher_t *pCipher,
        hseFrm_KeyAuth_t *pAuth
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    _TRY_START;

    _THROW_EQUAL( NULL , pKeyLen );

    /* check if the key set exportable flag "HSE_KF_ACCESS_EXPORTABLE" */
    /* key usage check:
     * set      : HSE_KF_ACCESS_EXPORTABLE
     * not set  : 0
     */
    hseSrvResponse = HseMid_KeyMgmt_CheckKeyFlags( targetKeyHandle, HSE_KF_ACCESS_EXPORTABLE, 0, NULL )
                   ? HSE_SRV_RSP_OK : HSEMID_KEYMGMT_ERROR_KEYFLAG;
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseFrm_Key_Export
            (
                    targetKeyHandle,
                    pKeyElemInfo,
                    (hseFrm_Key_t*)pKeyVal,
                    (hseFrm_KeyLen_t*) pKeyLen,
                     pKeyFormat,
                    (hseFrm_KeyCipher_t *)pCipher,
                    (hseFrm_KeyAuth_t *)pAuth
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    _TRY_END;

    return hseSrvResponse;
}





#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
