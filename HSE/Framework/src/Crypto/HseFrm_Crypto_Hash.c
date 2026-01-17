/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Hash.c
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
 *  @brief This module : HseFrm_Hash.c 
 */

#ifdef __cplusplus
extern "C"{
#endif




#include <HseFrm_Crypto_Hash.h>



hseSrvResponse_t HseFrm_Crypto_Hash
(
	hseHashAlgo_t hashAlgo,
	uint32_t inputLength, const uint8_t* pInput,
	uint32_t* pHashLength, uint8_t* pHash,
	hseFrm_SrvParam_t* pSrvParam,
	void* pReqParam
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseHashSrv_t* pHashSrv = &pHseSrvDesc->hseSrv.hashReq;

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_HASH;

    pHashSrv->accessMode    = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_ACCESS_MODE : pSrvParam->accessMode ;
    pHashSrv->hashAlgo      = hashAlgo;
    pHashSrv->streamId      = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_STREAM_ID : pSrvParam->streamId ;
    pHashSrv->inputLength   = inputLength;
    pHashSrv->pInput        = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pInput);
    pHashSrv->pHashLength   = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pHashLength);
    pHashSrv->pHash         = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pHash);
    pHashSrv->sgtOption     = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_SGT_OPTION : pSrvParam->sgtOption ;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , pReqParam );

    return hseSrvResponse;
}





#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
