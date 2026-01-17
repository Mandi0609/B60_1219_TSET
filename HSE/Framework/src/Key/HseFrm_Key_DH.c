/*******************************************************************************
* Project               :   HseLib_Mbedtls_Rtd300_FreeRTOS_Lwip
* Filename              :   HseFrm_Key_DH.c
* Origin Date           :   Nov 8, 2023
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
*
*      Date          Version     Author         Description 
*  Nov 8, 2023			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Key_DH.c
 */

#ifdef __cplusplus
extern "C"{
#endif

#include "HseFrm_Key_DH.h"


hseSrvResponse_t HseFrm_Key_DHComputeSharedSecret
(
    hseKeyHandle_t privKeyHandle,
    hseKeyHandle_t pubKeyHandle,
    hseKeyHandle_t targetKeyHandle
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseDHComputeSharedSecretSrv_t *pDhSrv = &pHseSrvDesc->hseSrv.dhComputeSecretReq;

    pHseSrvDesc->srvId = HSE_SRV_ID_DH_COMPUTE_SHARED_SECRET;

    pDhSrv->privKeyHandle    = privKeyHandle;
    pDhSrv->peerPubKeyHandle = pubKeyHandle;
    pDhSrv->targetKeyHandle  = targetKeyHandle;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
