/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_Crypto_Utils.h
* Origin Date           :   Jun 20, 2023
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
*  Jun 20, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_Crypto_Utils.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef MIDWARE_INC_HSEMID_CRYPTO_UTILS_H_
#define MIDWARE_INC_HSEMID_CRYPTO_UTILS_H_

#ifdef __cplusplus
extern "C"{
#endif

//#include <HseFrm_Crypto_Aead.h>
//#include <HseFrm_Crypto_RsaCipher.h>
//#include <HseFrm_Crypto_SymCipher.h>
//#include <HseFrm_Crypto_Mac.h>
//#include <HseFrm_Crypto_Sign.h>

#include "HseFrm_Common.h"


uint16_t HseMid_Crypto_GetHashOutLenByAlgo( hseHashAlgo_t hseHashAlgo );


hseSrvResponse_t HseMid_Cipher_CheckRsaCipherEncryptInputLen
(
        hseRsaAlgo_t rsaAlgo,
        uint16_t keyBitLen,
        uint16_t hashLen,
        uint32_t inputLength
);



#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_CRYPTO_UTILS_H_ */
/** @} */
