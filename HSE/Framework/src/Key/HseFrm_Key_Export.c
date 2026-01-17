/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Key_Export.c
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
 *  @brief This module : HseFrm_Key_Export.c
 */

#ifdef __cplusplus
extern "C"{
#endif


#include <HseFrm_Key_Export.h>


#if defined(HSE_SPT_EXPORT_KEY)
hseSrvResponse_t HseFrm_Key_Export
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
    hseExportKeySrv_t* pExportKeyReq = &pHseSrvDesc->hseSrv.exportKeyReq;

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_EXPORT_KEY;

    pExportKeyReq->targetKeyHandle = targetKeyHandle;

    pExportKeyReq->pKeyInfo = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pKeyInfo);

    pExportKeyReq->pKey[0] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pKey->pKey[0]);
    pExportKeyReq->pKey[1] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pKey->pKey[1]);
    pExportKeyReq->pKey[2] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pKey->pKey[2]);

    MEMCPY( &(pExportKeyReq->keyFormat),  pKeyFormat, sizeof(hseKeyFormat_t) );

    pExportKeyReq->pKeyLen[0] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pKeyLen->pKeyLen[0]);
    pExportKeyReq->pKeyLen[1] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pKeyLen->pKeyLen[1]);
    pExportKeyReq->pKeyLen[2] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pKeyLen->pKeyLen[2]);

    /* key import with/without encrypted/authenticated */
    /* Key imported in plain - not encrypted => cipherKeyHandle = HSE_INVALID_KEY_HANDLE */
    pExportKeyReq->cipher.cipherKeyHandle   = HSE_INVALID_KEY_HANDLE;
    /* Key imported without authentication - not signed => authKeyHandle = HSE_INVALID_KEY_HANDLE */
    pExportKeyReq->keyContainer.authKeyHandle = HSE_INVALID_KEY_HANDLE;

    if( NULL != pCipher)
    {
        /* encrypted */
        pExportKeyReq->cipher.cipherKeyHandle = pCipher->keyHandle;
        pExportKeyReq->cipher.cipherScheme = pCipher->cipherScheme;
    }

    if( NULL != pAuth)
    {
        /*  When a key container is defined by the host, it must be ensured that the key values pointed by pKey[] are
            within the key container, that means (for i between 0 and 2) addresses pKey[i] and (pKey[i] + *pKeyLen[i])
            must be between keyContainer.pKeyContainer and (keyContainer.pKeyContainer +
            keyContainer.keyContainerLen - 1)
         */
        pExportKeyReq->pKeyInfo     = (HOST_ADDR)hsePort_Mem_AddrHandler( (HOST_ADDR)pAuth->pKeyContainer + 0 ) ;
        pExportKeyReq->pKey[0]      = (HOST_ADDR)hsePort_Mem_AddrHandler( (HOST_ADDR)pAuth->pKeyContainer + sizeof(hseKeyInfo_t) ) ;
        pExportKeyReq->pKey[1]      = (HOST_ADDR)hsePort_Mem_AddrHandler( (HOST_ADDR)pAuth->pKeyContainer + sizeof(hseKeyInfo_t) + ( NULL == pKeyLen->pKeyLen[0] ? 0 : *(pKeyLen->pKeyLen[0]) ) ) ;
        pExportKeyReq->pKey[2]      = (HOST_ADDR)hsePort_Mem_AddrHandler( (HOST_ADDR)pAuth->pKeyContainer + sizeof(hseKeyInfo_t) + ( NULL == pKeyLen->pKeyLen[0] ? 0 : *(pKeyLen->pKeyLen[0]) ) + ( NULL == pKeyLen->pKeyLen[1] ? 0 : *(pKeyLen->pKeyLen[1]) ) ) ;

        /* authenticated */
        pExportKeyReq->keyContainer.pKeyContainer = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pAuth->pKeyContainer);
        pExportKeyReq->keyContainer.keyContainerLen = pAuth->keyContainerLen;

        pExportKeyReq->keyContainer.authKeyHandle = pAuth->authKeyHandle;
        pExportKeyReq->keyContainer.authScheme = pAuth->authScheme;

        pExportKeyReq->keyContainer.pAuthLen[0] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pAuth->pAuthLen[0]);
        pExportKeyReq->keyContainer.pAuthLen[1] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pAuth->pAuthLen[1]);

        pExportKeyReq->keyContainer.pAuth[0] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pAuth->pAuth[0]);
        pExportKeyReq->keyContainer.pAuth[1] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pAuth->pAuth[1]);
    }
    /* encrypted and authenticated */

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}
#endif



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
