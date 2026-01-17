/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_KeyMgmt_ImportKey.h
* Origin Date           :   May 30, 2023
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
*  May 30, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_KeyMgmt_ImportKey.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef MIDWARE_INC_HSEMID_KEYMGMT_IMPORTKEY_H_
#define MIDWARE_INC_HSEMID_KEYMGMT_IMPORTKEY_H_

#ifdef __cplusplus
extern "C"{
#endif
#include <HseFrm_Key_Common.h>


/*********************** HSE Midware Import key type ***********************/

/* Symmetric key,  AES HMAC */
/*
    the size of Symmetric key is config in keyinfo.keyBitLen
*/
typedef struct
{
    const uint8_t* hseReserved[2];
    /* sym key, pKey[2] */
    const uint8_t* pKey;
} hseMid_SymImportKeyVal_t;

/* RSA pair , pub , Cert( with pAuth )  */
/*
    key pair        (n,e,d)
    public key      (n,e)
    private key     (n,d), not support in HSE key mgmt
    the size of rsa key is depend on mod size, config in keyinfo.keyBitLen
*/
typedef struct
{
    /* n , modulus , pKey[0] */
    const uint8_t* pMod;

    /* e , public exponent , pKey[1] */
    const uint8_t* pPub;

    /* d , private exponent , pKey[2] */
    const uint8_t* pPriv;
} hseMid_RsaImportKeyVal_t;

/* Ecc pair , pub , Cert( with pAuth )  */
/*
    the size of ecc key is depend on ECC key format , ECC curve and keyBitLen,
    config in eccFormat , keyinfo.specific.eccCurveId and  keyinfo.keyBitLen

    keyBitLen is the bit length of the base point
*/
typedef     struct
{
    /* Q(x,y), public, base point Q  , pKey[0] */
    const uint8_t* pPub;

    const uint8_t* hseReserved[1];

    /* w, private, secret scalar w , pKey[2] */
    const uint8_t* pPriv;
} hseMid_EccImportKeyVal_t;

typedef union
{
    /* AES HMAC */
    hseMid_SymImportKeyVal_t    sym;

    /* RSA pair , pub , cert( with pAuth )  */
    hseMid_RsaImportKeyVal_t    rsa;

    /* Ecc pair , pub , cert( with pAuth )  */
    hseMid_EccImportKeyVal_t    ecc;

    hseFrm_Key_t                raw;
} hseMid_ImportKeyVal_t;

/*********************** HSE Midware Import key type ***********************/


hseSrvResponse_t HseMid_KeyMgmt_ImportKey(
        hseKeyHandle_t keyHandle,
        hseKeyInfo_t* pKeyElemInfo,
        hseMid_ImportKeyVal_t* pKeyVal,
        hseKeyFormat_t* pKeyFormat,
        hseFrm_KeyCipher_t* pCipher, hseFrm_KeyAuth_t* pAuth,
        bool needErase, bool keepCounter
);

hseSrvResponse_t HseMid_KeyMgmt_FormatKeyCipherAndAuth
(
        hseKeyHandle_t encryptKeyHandle,
        hseKeyHandle_t authKeyHandle,
        hseKeyInfo_t* pKeyInfo,
        hseMid_ImportKeyVal_t *pKeyVal,
        hseKeyFormat_t* pKeyFormat,
        hseFrm_KeyCipher_t *pCipher,
        hseFrm_KeyAuth_t *pAuth
);


#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_KEYMGMT_IMPORTKEY_H_ */
/** @} */
