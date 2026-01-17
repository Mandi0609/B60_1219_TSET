/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Sign.c
* Origin Date           :   Jun 9, 2023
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
*  Jun 9, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Sign.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include <HseFrm_Crypto_Sign.h>



hseSrvResponse_t HseFrm_Crypto_Sign
(
    hseKeyHandle_t keyHandle,
	hseSignScheme_t* pSignScheme,
    hseAuthDir_t authDir,
    uint32_t inputLength, const uint8_t* pInput,
    uint32_t* pSignatureLength0, uint8_t* pSignature0,
    uint32_t* pSignatureLength1, uint8_t* pSignature1,
    bool_t bInputIsHashed,
    hseFrm_SrvParam_t* pSrvParam,
    void* pReqParam
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseSignSrv_t* pSignSrv = &(pHseSrvDesc->hseSrv.signReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_SIGN;

    pSignSrv->accessMode          = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_ACCESS_MODE : pSrvParam->accessMode;
    pSignSrv->streamId            = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_STREAM_ID : pSrvParam->streamId;
    pSignSrv->authDir             = authDir;
    pSignSrv->bInputIsHashed      = bInputIsHashed;
    pSignSrv->signScheme          = *pSignScheme;
    pSignSrv->keyHandle           = keyHandle;
    pSignSrv->sgtOption           = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_SGT_OPTION : pSrvParam->sgtOption;

    pSignSrv->pInput              = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pInput);
    pSignSrv->inputLength         = inputLength;

    pSignSrv->pSignatureLength[0] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pSignatureLength0);
    pSignSrv->pSignatureLength[1] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pSignatureLength1);
    pSignSrv->pSignature[0]       = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pSignature0);
    pSignSrv->pSignature[1]       = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pSignature1);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , pReqParam );

    return hseSrvResponse;
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
