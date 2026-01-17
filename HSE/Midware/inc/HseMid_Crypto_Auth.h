/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_Crypto_Auth.h
* Origin Date           :   May 17, 2023
* Version               :   X.X.X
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
*************** INTERFACE CHANGE LIST ****************************************/
/*************** HEADER REVISION LOG *****************************************
*      Date          Version     Author         Description 
*  May 17, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_Crypto_Auth.h
 * 
 *  This is the header file for the definition : 
 */
#ifndef MIDWARE_INC_HSEMID_AUTH_H_
#define MIDWARE_INC_HSEMID_AUTH_H_

#ifdef __cplusplus
extern "C"{
#endif

#include <HseFrm_Crypto_Mac.h>
#include <HseFrm_Crypto_Sign.h>



hseAuthScheme_t* HseMid_Crypto_FillMacAuthScheme
(
    hseAuthScheme_t* pAuth,
    hseMacAlgo_t macAlgo,
    hseHashAlgo_t hashAlgo,
    const uint32_t ivLength,
    const uint8_t *pIV
);

hseAuthScheme_t* HseMid_Crypto_FillSignAuthScheme
(
    hseAuthScheme_t* pAuth,
    hseSignSchemeEnum_t signSch,
    hseHashAlgo_t hashAlgo,
    const uint32_t saltLength,
    bool_t bHashEddsa,
    const uint32_t contextLength,
    const uint8_t *pContext
);

hseSrvResponse_t HseMid_Crypto_Auth
(
    hseKeyHandle_t keyHandle,
    hseAuthScheme_t* pAuth,
    hseAuthDir_t authDir,
    uint32_t inputLength, const uint8_t *pInput,
    uint32_t* pSignLen0, uint8_t* pSign0,
    uint32_t* pSignLen1, uint8_t* pSign1,
    hseFrm_SrvParam_t* pSrvParam,
    void* pReqParam
);


#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_AUTH_H_ */
/** @} */
