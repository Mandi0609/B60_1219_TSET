/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Crypto_Mac..c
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
 *  @brief This module : HseFrm_Crypto_Mac..c 
 */

#ifdef __cplusplus
extern "C"{
#endif




#include <HseFrm_Crypto_Mac.h>



hseSrvResponse_t HseFrm_Crypto_Mac
(
    hseKeyHandle_t keyHandle,
    hseMacScheme_t* pMacScheme,
    hseAuthDir_t authDir,
    uint32_t inputLength, const uint8_t* pInput,
    uint32_t* pTagLength, uint8_t* pTag,
    hseFrm_SrvParam_t* pSrvParam,
    void* pReqParam
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseMacSrv_t* pMacSrv = &(pHseSrvDesc->hseSrv.macReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_MAC;

    pMacSrv->accessMode = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_ACCESS_MODE : pSrvParam->accessMode ;;
    pMacSrv->streamId = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_STREAM_ID : pSrvParam->streamId;
    pMacSrv->macScheme = *pMacScheme;
    pMacSrv->authDir = authDir;
    pMacSrv->keyHandle = keyHandle;
    pMacSrv->inputLength = inputLength;
    pMacSrv->pInput = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pInput);
    pMacSrv->pTagLength = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pTagLength);
    pMacSrv->pTag = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pTag);
    pMacSrv->sgtOption = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_SGT_OPTION : pSrvParam->sgtOption ;;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , pReqParam );

    return hseSrvResponse;
}

//#ifdef HSE_SPT_FAST_CMAC
hseSrvResponse_t HseFrm_Crypto_FastCmac
(
    hseKeyHandle_t keyHandle,
    hseAuthDir_t authDir,
    uint32_t inputLength, const uint8_t* pInput,
    uint8_t tagBitLength, uint8_t* pTag
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseFastCMACSrv_t* pFastCMacSrv = &(pHseSrvDesc->hseSrv.fastCmacReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_FAST_CMAC;

    pFastCMacSrv->authDir        = authDir;
    pFastCMacSrv->keyHandle      = keyHandle;
    pFastCMacSrv->inputBitLength = inputLength;
    pFastCMacSrv->pInput         = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pInput);
    pFastCMacSrv->tagBitLength   = tagBitLength;
    pFastCMacSrv->pTag           = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pTag);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}
//#endif

/* HSE FW 0.2.40.0 remove CMAC with Counter  */
#if 0
hseSrvResponse_t HseFrm_Crypto_CmacWithCounter
(
    hseKeyHandle_t keyHandle,
    hseAuthDir_t authDir,
    uint32_t inputLength, const uint8_t* pInput,
    uint8_t tagBitLength, uint8_t* pTag,
    uint32_t cntIndex, uint8_t rpOffset,
    uint64_t* pVolatileCnt,
    hseSGTOption_t sgtOption
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseCmacWithCounterSrv_t* pCMacWithCounterSrv = &(pHseSrvDesc->hseSrv.cmacWithCounterReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId                    = HSE_SRV_ID_CMAC_WITH_COUNTER;

    pCMacWithCounterSrv->authDir          = authDir;
    pCMacWithCounterSrv->keyHandle        = keyHandle;
    pCMacWithCounterSrv->counterIdx       = cntIndex;
    pCMacWithCounterSrv->RPOffset         = rpOffset;
    pCMacWithCounterSrv->inputBitLength   = inputLength;
    pCMacWithCounterSrv->pInput           = (HOST_ADDR)hsePort_Mem_AddrHandler(pInput);
    pCMacWithCounterSrv->tagBitLength     = tagBitLength;
    pCMacWithCounterSrv->pTag             = (HOST_ADDR)hsePort_Mem_AddrHandler(pTag);
    pCMacWithCounterSrv->pVolatileCounter = (HOST_ADDR)hsePort_Mem_AddrHandler(pVolatileCnt);
    pCMacWithCounterSrv->sgtOption        = sgtOption;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}
#endif


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
