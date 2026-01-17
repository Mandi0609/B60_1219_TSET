/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Key_Derive.h
* Origin Date           :   Jun 16, 2023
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
*  Jun 16, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Key_Derive.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef FRAMEWORK_INC_HSEFRM_KEY_DERIVE_H_
#define FRAMEWORK_INC_HSEFRM_KEY_DERIVE_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "HseFrm_Common.h"


typedef union
{
    /** @brief INPUT: NXP generic KDF scheme. */
    hseKdfNxpGenericScheme_t         nxpGeneric;
    /** @brief Generic Extraction Step for Two-step KDFs. */
    hseKdfExtractStepScheme_t        extractStep;
#ifdef HSE_SPT_KDF_SP800_56C_ONESTEP
    /** @brief INPUT: One-Step SP800_56C KDF scheme. */
    hseKdfSP800_56COneStepScheme_t   SP800_56COneStep;
#endif
#ifdef HSE_SPT_KDF_SP800_56C_TWOSTEP
    /** @brief INPUT: Two-Step SP800_56C KDF scheme. */
    hseKdfSP800_56CTwoStepScheme_t   SP800_56CTwoStep;
#endif
#ifdef HSE_SPT_KDF_SP800_108
    /** @brief INPUT: SP800 108 KDF scheme. */
    hseKdfSP800_108Scheme_t          SP800_108;
#endif
#ifdef HSE_SPT_PBKDF2
    /** @brief INPUT: PBKDF2 scheme. */
    hsePBKDF2Scheme_t                PBKDF2;
#endif
#ifdef HSE_SPT_HKDF
    /** @brief INPUT: HKDF-Expand scheme. */
    hseHKDF_ExpandScheme_t           HKDF_Expand;
#endif
#ifdef HSE_SPT_KDF_ANS_X963
    /** @brief INPUT: ANS_X963 KDF scheme. */
    hseKdfANSX963Scheme_t            ANS_X963;
#endif
#ifdef HSE_SPT_KDF_ISO18033_KDF1
    /** @brief INPUT: ISO18033 KDF1 scheme. */
    hseKdfISO18033_KDF1Scheme_t      ISO18033_KDF1;
#endif
#ifdef HSE_SPT_KDF_ISO18033_KDF2
    /** @brief INPUT: ISO18033 KDF2 scheme. */
    hseKdfISO18033_KDF2Scheme_t      ISO18033_KDF2;
#endif
#ifdef HSE_SPT_KDF_TLS12_PRF
    /** @brief INPUT: TLS 1.2 PRF. */
    hseKdfTLS12PrfScheme_t           TLS12Prf;
#endif
#ifdef HSE_SPT_KDF_IKEV2
    /** @brief INPUT: IKEv2 KDF scheme. */
    hseKdfIKEV2Scheme_t              IKEv2;
#endif
}HseFrm_KeyDeriveScheme_t;

hseSrvResponse_t HseFrm_Key_DeriveCopy
(
    hseKeyHandle_t      keyHandle,
    uint16_t            startOffset,
    hseKeyHandle_t      targetKeyHandle,
    hseKeyInfo_t        keyInfo
);


hseSrvResponse_t HseFrm_Key_Derive
(
    hseKdfAlgo_t kdfAlgo,
    HseFrm_KeyDeriveScheme_t* pScheme
);







#ifdef __cplusplus
}
#endif

#endif /* FRAMEWORK_INC_HSEFRM_KEY_DERIVE_H_ */
/** @} */
