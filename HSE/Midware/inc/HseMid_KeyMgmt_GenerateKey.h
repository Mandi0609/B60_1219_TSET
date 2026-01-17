/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_KeyMgmt_GenerateKey.h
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
 *  @brief This module : HseMid_KeyMgmt_GenerateKey.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef MIDWARE_INC_HSEMID_KEYMGMT_GENERATEKEY_H_
#define MIDWARE_INC_HSEMID_KEYMGMT_GENERATEKEY_H_

#ifdef __cplusplus
extern "C"{
#endif
#include <HseFrm_Key_Common.h>


/*********************** HSE Midware Generate key type ***********************/

/* generate key service output the public key */

/* Symmetric key,  AES HMAC */
/*
    the size of Symmetric key is config in keyinfo.keyBitLen
*/
typedef struct
{
    const uint8_t* hseReserved[3];
} hseMid_SymGenrateKeyVal_t;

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

    /* e , public exponent , pKey[1]*/
    const uint8_t* pPub;

    /* d , private exponent */
    const uint8_t* hseReserved[1];
} hseMid_RsaGenerateKeyVal_t;

/* Ecc pair , pub , Cert( with pAuth )  */
/*
    the size of ecc key is depend on ECC key format , ECC curve and keyBitLen,
    config in eccFormat , keyinfo.specific.eccCurveId and  keyinfo.keyBitLen

    keyBitLen is the bit length of the base point
*/
typedef     struct
{
    /* Q(x,y), public, base point G (x,y) , pKey[0] */
    const uint8_t* pPub;
    /* w, private, secret scalar  w */
    const uint8_t* hseReserved[2];
} hseMid_EccGenerateKeyVal_t;

/* DH key
 * public : G, p, Ga(Gb)
 * Private : a(b)
 *  A = G^a mod p
 *  B = G^b mod p
 *  share secret key = A^b mod p = B^a mod p = (G^a)^b mod p = (G^b)a mod p = G^(ab) mod p
 */
typedef     struct
{
    /* p, public modulus, INPUT, pKey[0] */
    const uint8_t* pMod;

    /* y, public key, OUTPUT, pKey[1] */
    const uint8_t* pPub;

    /* g, public base, INPUT, pKey[2] */
    const uint8_t* pBaseG;
} hseMid_DhGenerateKeyVal_t;

#if 1
typedef     struct
{
    const uint8_t* hseReserved[3];
} hseMid_TlsGenerateKeyVal_t;
#endif

typedef union
{
    /* AES HMAC */
    hseMid_SymGenrateKeyVal_t     sym;

    /* RSA pair , pub , cert( with pAuth )  */
    hseMid_RsaGenerateKeyVal_t    rsa;

    /* Ecc pair , pub , cert( with pAuth )  */
    hseMid_EccGenerateKeyVal_t    ecc;
#if 0
    /* DH pair , pub */
    hseMid_DhGenerateKeyVal_t     dh;

    /* Tls shared secret version */
    hseMid_TlsGenerateKeyVal_t    tls;
#endif
} hseMid_GenerateKeyVal_t;


/*********************** HSE Midware Generate key type ***********************/

hseSrvResponse_t HseMid_KeyMgmt_GenerateKey(
        hseKeyHandle_t keyHandle,
        hseKeyInfo_t* pKeyElemInfo,
        hseMid_GenerateKeyVal_t* pKeyVal,
        bool needErase, bool keepCounter
);



#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_KEYMGMT_GENERATEKEY_H_ */
/** @} */
