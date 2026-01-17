/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Aead.c
* Origin Date           :   Jun 12, 2023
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
*  Jun 12, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Aead.c 
 */

#ifdef __cplusplus
extern "C"{
#endif



#include <HseFrm_Crypto_Aead.h>


hseSrvResponse_t HseFrm_Crypto_Aead
(
	hseKeyHandle_t keyHandle,
	hseAuthCipherMode_t authCipherMode,
	hseCipherDir_t cipherDir,
	uint32_t ivLength, const uint8_t* pIV,
	uint32_t aadLength, const uint8_t* pAAD,
	uint32_t inputLength, const uint8_t* pInput,
	uint8_t* pOutput,
	uint32_t tagLength, uint8_t* pTag,
	hseFrm_SrvParam_t* pSrvParam,
	void* pReqParam
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseAeadSrv_t* pAeadSrv = &(pHseSrvDesc->hseSrv.aeadReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_AEAD;

    pAeadSrv->accessMode = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_ACCESS_MODE : pSrvParam->accessMode ;
    pAeadSrv->streamId = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_STREAM_ID : pSrvParam->streamId ;
    pAeadSrv->authCipherMode = authCipherMode;
    pAeadSrv->cipherDir = cipherDir;
    pAeadSrv->keyHandle = keyHandle;
    pAeadSrv->ivLength = ivLength;
    pAeadSrv->pIV = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pIV);
    pAeadSrv->aadLength = aadLength;
    pAeadSrv->pAAD = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pAAD);
    pAeadSrv->sgtOption = ( NULL == pSrvParam ) ? HSE_FRM_SRV_DEFAULT_SGT_OPTION : pSrvParam->sgtOption ;

    pAeadSrv->inputLength = inputLength;
    pAeadSrv->pInput = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pInput);

    pAeadSrv->tagLength = tagLength;
    pAeadSrv->pTag = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pTag);

    pAeadSrv->pOutput = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pOutput);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , pReqParam );

    return hseSrvResponse;
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
