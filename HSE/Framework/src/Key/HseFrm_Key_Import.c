/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Key_Import.c
* Origin Date           :   Jun 20, 2023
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
*  Jun 20, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Key_Import.c 
 */

#ifdef __cplusplus
extern "C"{
#endif



#include <HseFrm_Key_Import.h>


/*
  NVM keys:
    In empty slots, an encrypted key can be imported only authenticated, and a plain key
    can be imported with/without authentication (public keys must be imported in plain).
    In non-empty slots, NVM keys can be imported(overwritten) in plain/encrypted,
    but must authenticated
*/
hseSrvResponse_t HseFrm_Key_Import
(
        hseKeyHandle_t targetKeyHandle,
        hseKeyInfo_t* pKeyInfo,
        hseFrm_Key_t* pKey,
        hseFrm_KeyLen_t* pKeyLen,
        hseKeyFormat_t* pKeyFormat,
        hseFrm_KeyCipher_t *pCipher,
        hseFrm_KeyAuth_t *pAuth
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;
    hseImportKeySrv_t* pImportKeyReq = &pHseSrvDesc->hseSrv.importKeyReq;

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_IMPORT_KEY;

    pImportKeyReq->targetKeyHandle = targetKeyHandle;

    pImportKeyReq->pKeyInfo = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pKeyInfo));

    pImportKeyReq->pKey[0] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pKey->pKey[0]));
    pImportKeyReq->pKey[1] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pKey->pKey[1]));
    pImportKeyReq->pKey[2] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pKey->pKey[2]));

    if( NULL != pKeyFormat )
    {
        MEMCPY( &(pImportKeyReq->keyFormat),  pKeyFormat, sizeof(hseKeyFormat_t) );
    }

    if( NULL != pKeyLen )
    {
        pImportKeyReq->keyLen[0] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pKeyLen->keyLen[0]));
        pImportKeyReq->keyLen[1] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pKeyLen->keyLen[1]));
        pImportKeyReq->keyLen[2] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pKeyLen->keyLen[2]));
    }
    else
    {
        HseFrm_Key_SetKeyLen( (hseKeyInfo_t*)pKeyInfo, (uint16_t*)( &(pImportKeyReq->keyLen[0]) ), &(pImportKeyReq->keyFormat) );
    }

    /* plain */
    pImportKeyReq->cipher.cipherKeyHandle = HSE_INVALID_KEY_HANDLE;
    pImportKeyReq->keyContainer.authKeyHandle = HSE_INVALID_KEY_HANDLE;

    /* key import with/without encrypted/authenticated */

    /* encrypted/authenticated */

    if( NULL != pCipher)
    {
        /* encrypted */
        pImportKeyReq->cipher.cipherKeyHandle = pCipher->keyHandle;
        pImportKeyReq->cipher.cipherScheme = pCipher->cipherScheme;
    }

    if( NULL != pAuth)
    {
        /* authenticated */
        pImportKeyReq->keyContainer.pKeyContainer = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pAuth->pKeyContainer);
        pImportKeyReq->keyContainer.keyContainerLen = pAuth->keyContainerLen;

        pImportKeyReq->keyContainer.authKeyHandle = pAuth->authKeyHandle;
        pImportKeyReq->keyContainer.authScheme = pAuth->authScheme;

        pImportKeyReq->keyContainer.authLen[0] = (uint16_t) *(pAuth->pAuthLen[0]);
        pImportKeyReq->keyContainer.authLen[1] = (uint16_t) *(pAuth->pAuthLen[1]);

        pImportKeyReq->keyContainer.pAuth[0] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pAuth->pAuth[0]);
        pImportKeyReq->keyContainer.pAuth[1] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pAuth->pAuth[1]);

        /* When a key container is defined by the host, it must be ensured that the key values pointed by pKey[] are
            within the key container, that means (for i between 0 and 2) addresses pKey[i] and (pKey[i] + *pKeyLen[i])
            must be between keyContainer.pKeyContainer and (keyContainer.pKeyContainer +
            keyContainer.keyContainerLen - 1) */
        /* key import with auth, pKeyInfo and pKey point to pKeyContainer */
        pImportKeyReq->pKeyInfo     = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)( pAuth->pKeyContainer + 0 )) ;

        pImportKeyReq->pKey[0]      = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)( pAuth->pKeyContainer + sizeof(hseKeyInfo_t) )) ;
        pImportKeyReq->pKey[1]      = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)( pAuth->pKeyContainer + sizeof(hseKeyInfo_t) + pImportKeyReq->keyLen[0] )) ;
        pImportKeyReq->pKey[2]      = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)( pAuth->pKeyContainer + sizeof(hseKeyInfo_t) + pImportKeyReq->keyLen[0] + pImportKeyReq->keyLen[1] )) ;
    }

    /* encrypted and authenticated */

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
