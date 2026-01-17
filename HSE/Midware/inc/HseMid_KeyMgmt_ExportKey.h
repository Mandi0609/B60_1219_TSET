/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMidware_KeyMgmt_ExportKey.h
* Origin Date           :   Mar 8, 2023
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
*  Mar 8, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMidware_KeyMgmt_ExportKey.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef MIDWARE_INC_HSEMID_KEYMGMT_EXPORTKEY_H_
#define MIDWARE_INC_HSEMID_KEYMGMT_EXPORTKEY_H_

#ifdef __cplusplus
extern "C"{
#endif
#include <HseFrm_Key_Common.h>
#include <HseFrm_Key_Export.h>

typedef struct
{
    const uint8_t* hseReserved[2];
    /* sym key, pKey[2] */
    const uint8_t* pKey;
} hseMid_SymExportKeyVal_t;

typedef struct
{
    /* n , modulus , pKey[0] */
    const uint8_t* pMod;

    /* e , public exponent , pKey[1] */
    const uint8_t* pPub;

    /* d , private exponent , pKey[2] */
    const uint8_t* hseReserved[1];
} hseMid_RsaExportKeyVal_t;

typedef     struct
{
    /* Q(x,y), public, base point Q  , pKey[0] */
    const uint8_t* pPub;

    /* w, private, secret scalar w , pKey[2] */
    const uint8_t* hseReserved[2];
} hseMid_EccExportKeyVal_t;

typedef union
{
    /* AES HMAC */
    hseMid_SymExportKeyVal_t   sym;

    /* RSA pair(pub part) , pub  */
    hseMid_RsaExportKeyVal_t   rsa;

    /* Ecc pair(pub part) , pub   */
    hseMid_EccExportKeyVal_t   ecc;

} hseMid_ExportKeyVal_t;



typedef struct
{
    uint16_t*   hseReserved[2];
    /* sym key, pKeyLen[2] */
    uint16_t*   pKeyLen;
} hseMid_SymExportKeyLen_t;

typedef struct
{
    /* n , modulus , pKeyLen[0] */
    uint16_t* pModLen;

    /* e , public exponent , pKeyLen[1] */
    uint16_t* pPubLen;

    /* d , private exponent , pKeyLen[2] */
    uint16_t* hseReserved[1];
} hseMid_RsaExportKeyLen_t;

typedef     struct
{
    /* Q(x,y), public, base point Q  , pKeyLen[0] */
    uint16_t* pPubLen;

    /* w, private, secret scalar w , pKeyLen[2] */
    uint16_t* hseReserved[2];
} hseMid_EccExportKeyLen_t;

typedef union
{
    /* AES HMAC */
    hseMid_SymExportKeyLen_t   sym;

    /* RSA pair(pub part) , pub  */
    hseMid_RsaExportKeyLen_t   rsa;

    /* Ecc pair(pub part) , pub   */
    hseMid_EccExportKeyLen_t   ecc;

} hseMid_ExportKeyLen_t;



hseSrvResponse_t HseMid_KeyMgmt_GetPlainSymKey
(
        hseKeyHandle_t decryptKeyHandle,
        hseKeyHandle_t authKeyHandle,
        hseKeyInfo_t* pKeyInfo,
        hseMid_ExportKeyVal_t *pKeyVal,

        hseFrm_KeyCipher_t *pCipher,
        hseFrm_KeyAuth_t *pAuth
);

hseSrvResponse_t HseMid_KeyMgmt_ExportKey
(
        hseKeyHandle_t targetKeyHandle,
        hseKeyInfo_t* pKeyElemInfo,
        hseMid_ExportKeyVal_t* pKeyVal,
        hseMid_ExportKeyLen_t* pKeyLen,
        hseKeyFormat_t* pKeyFormat,
        hseFrm_KeyCipher_t *pCipher,
        hseFrm_KeyAuth_t *pAuth
);



#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_KEYMGMT_EXPORTKEY_H_ */
/** @} */
