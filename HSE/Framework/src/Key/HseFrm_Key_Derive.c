/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Key_Derive.c
* Origin Date           :   Jun 16, 2023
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
*  Jun 16, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Key_Derive.c 
 */

#ifdef __cplusplus
extern "C"{
#endif




#include <HseFrm_Key_Derive.h>


hseSrvResponse_t HseFrm_Key_DeriveCopy
(
    hseKeyHandle_t      keyHandle,
    uint16_t            startOffset,
    hseKeyHandle_t      targetKeyHandle,
    hseKeyInfo_t        keyInfo
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseKeyDeriveCopyKeySrv_t *pExtractKeySrv = &pHseSrvDesc->hseSrv.keyDeriveCopyKeyReq;

    pHseSrvDesc->srvId = HSE_SRV_ID_KEY_DERIVE_COPY;

    pExtractKeySrv->keyHandle = keyHandle;
    pExtractKeySrv->startOffset = startOffset;
    pExtractKeySrv->targetKeyHandle = targetKeyHandle;
    pExtractKeySrv->keyInfo = keyInfo;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}


hseSrvResponse_t HseFrm_Key_Derive
(
    hseKdfAlgo_t kdfAlgo,
    HseFrm_KeyDeriveScheme_t* pScheme
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseKeyDeriveSrv_t* pDeriveKeySrv = &pHseSrvDesc->hseSrv.keyDeriveReq;

    pHseSrvDesc->srvId = HSE_SRV_ID_KEY_DERIVE;

    pDeriveKeySrv->kdfAlgo = kdfAlgo;

    pDeriveKeySrv->sch.nxpGeneric = *((hseKdfNxpGenericScheme_t*)pScheme);

#if 0
    switch (pDeriveKeySrv->kdfAlgo)
    {
        case HSE_KDF_ALGO_NXP_GENERIC:
        {

            break;
        };

        case HSE_KDF_ALGO_NXP_GENERIC:
        {
            break;
        };

        case HSE_KDF_ALGO_NXP_GENERIC:
        {
            break;
        };

        case HSE_KDF_ALGO_NXP_GENERIC:
        {
            break;
        };

        case HSE_KDF_ALGO_NXP_GENERIC:
        {
            break;
        };

        case HSE_KDF_ALGO_NXP_GENERIC:
        {
            break;
        };

        case HSE_KDF_ALGO_NXP_GENERIC:
        {
            break;
        };

        default:
        {
            break;
        };
    }
#endif

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
