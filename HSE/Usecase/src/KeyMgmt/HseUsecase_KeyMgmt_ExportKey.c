/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseUsecase_KeyMgmt_ExportKey.c
* Origin Date           :   Mar 22, 2023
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
*  Mar 22, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_KeyMgmt_ExportKey.c 
 */

#ifdef __cplusplus
extern "C"{
#endif

#include "HseUsecase_Common.h"

/* HSE LIB use case requirements */
#if defined (USECASE_INC_HSEUSECASE_GLOBALVAR_H_)       && \
    defined (CONFIG_INC_HSECFG_KEYLIST_TEMPLATE_H_)     && \
    defined (CONFIG_INC_HSECFG_KEYVAL_TEMPLATE_H_)

#define LOCAL_NONCACHEABLE_VAR  (false)

#if ( true == LOCAL_NONCACHEABLE_VAR )

/* sizeof(hseKeyInfo_t) + 2 * BITS_TO_BYTES(4096) + 3 ( rsa key max size )*/
#define KEY_CONTAINER_SIZE      ( 16 + 2 * BITS_TO_BYTES(4096) + 3 )

#define KEY_VAL_SIZE            ( BITS_TO_BYTES(4096) )

#define AUTH_TAG_SIZE           ( BITS_TO_BYTES(4096) )

#define CRYPTO_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

static uint8_t gsKeyContainer[ KEY_CONTAINER_SIZE ];

static uint8_t gsKeyVal[2][KEY_VAL_SIZE];
static uint32_t gsKeyValLen[2]  ;

static uint8_t gsAuthTag[2][AUTH_TAG_SIZE];
static uint32_t gsAuthTagLen[2] ;

static hseKeyInfo_t gsUseCaseKeyInfo;

#define CRYPTO_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"


#define KEY_CONTAINER    gsKeyContainer

#define KEY_VAL          gsKeyVal
#define KEY_VAL_LEN      gsKeyValLen

#define AUTH_TAG         gsAuthTag
#define AUTH_TAG_LEN     gsAuthTagLen

#define KEY_INFO         gsUseCaseKeyInfo

#else

#include "HseUsecase_GlobalVar.h"

#define KEY_CONTAINER    gKeyContainer

#define KEY_VAL          gKeyVal
#define KEY_VAL_LEN      gKeyValLen

#define AUTH_TAG         gAuthTag
#define AUTH_TAG_LEN     gAuthTagLen

#define KEY_INFO         gUseCaseKeyInfo

#endif


/* keys for decrypt/auth from key container  */
#define EXPORT_FORMAT_CIPHER_KEY   ( NVM_CUST_AES128_KEY_0 )
#define EXPORT_FORMAT_AUTH_KEY     ( NVM_CUST_AES128_KEY_0 )

/* keys for provision, encrypt/auth the export key inside of HSE */
#define EXPORT_PROVISION_CIPHER_KEY   ( NVM_CUST_AES128_KEY_2 )
#define EXPORT_PROVISION_AUTH_KEY     ( NVM_CUST_AES128_KEY_2 )

#define TEST_EXPORT_PUB_KEY_AUTH     (true)

static const hseFrm_KeyCipher_t gsExportCipher =
{
    .keyHandle          = EXPORT_PROVISION_CIPHER_KEY,
    .cipherScheme.symCipher.cipherAlgo = HSE_CIPHER_ALGO_AES, 
    .cipherScheme.symCipher.cipherBlockMode = HSE_CIPHER_BLOCK_MODE_CBC, 
    .cipherScheme.symCipher.pIV = (HOST_ADDR) gIv128_0, 
    .cipherScheme.symCipher.ivLength = (uint32_t) BITS_TO_BYTES(128), 
};

static const hseFrm_KeyAuth_t gsExportAuth =
{
    .authKeyHandle      = EXPORT_PROVISION_AUTH_KEY,
    .authScheme.macScheme.macAlgo = HSE_MAC_ALGO_CMAC, 
    .authScheme.macScheme.sch.cmac.cipherAlgo = HSE_CIPHER_ALGO_AES, 
    .pKeyContainer      = KEY_CONTAINER,
    .keyContainerLen    = KEY_CONTAINER_SIZE,
    .pAuth[0]           = AUTH_TAG[0],
    .pAuth[1]           = AUTH_TAG[1],
    .pAuthLen[0]        = (uint16_t *) &AUTH_TAG_LEN[0],
    .pAuthLen[1]        = (uint16_t *) &AUTH_TAG_LEN[1],
};

/* export sym key */

#define EXPORT_SYM_KEY (RAM_ANY_AES128_KEY_0)

static const hseMid_ExportKeyVal_t gsSymExportKeyVal =
{
    .sym.pKey           = KEY_VAL[0],

};

static const hseMid_ExportKeyLen_t gsSymExportKeyLen =
{
    .sym.pKeyLen        = (uint16_t *) &KEY_VAL_LEN[0],
};

/* export sym key */

/* export rsa key */

#define EXPORT_RSA_KEY (RAM_ANY_RSA2048_PUB_KEY_0)

static const hseMid_ExportKeyVal_t gsRsaExportKeyVal =
{
    .rsa.pMod           = KEY_VAL[0],
    .rsa.pPub           = KEY_VAL[1],
};

static const hseMid_ExportKeyLen_t gsRsaExportKeyLen =
{
    .rsa.pModLen        = (uint16_t *) &KEY_VAL_LEN[0],
    .rsa.pPubLen        = (uint16_t *) &KEY_VAL_LEN[1],
};

/* export rsa key */


/* export ecc key */

#define EXPORT_ECC_KEY (RAM_ANY_ECC256_PAIR_KEY_0)

static const hseMid_ExportKeyVal_t gsEccExportKeyVal =
{
    .ecc.pPub           = KEY_VAL[0],
};

static const hseMid_ExportKeyLen_t gsEccExportKeyLen =
{
    .ecc.pPubLen        = (uint16_t *) &KEY_VAL_LEN[0],
};

static const hseKeyFormat_t gsEccKeyFormat =
{
    .eccKeyFormat   = HSE_KEY_FORMAT_ECC_PUB_RAW,
};

/* export ecc key */


#define TEST_IMPORT_KEY     (false)

#if (true == TEST_IMPORT_KEY)

static const hseMid_ImportKeyVal_t gsSymKeyImportVal =
{
    .sym.pKey           = KEY_VAL[0],
};

static const hseMid_ImportKeyVal_t gsRsaKeyImportVal =
{
    .rsa         =
    {
        .pMod               = KEY_VAL[0],
        .pPub               = KEY_VAL[1],
        .pPriv              = NULL,
    },
};

static const hseMid_ImportKeyVal_t gsEccKeyImportVal =
{
    .ecc         =
    {
        .pPub               = KEY_VAL[0],
        .pPriv              = NULL,
    },
};

#endif


hseSrvResponse_t HseUsecase_KeyMgmt_ExportKey(void)
{

    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    _TRY_START;
    /*--- export sym pub key ---*/

    /* set export key output len */
    hseSrvResponse = HseMid_KeyMgmt_GetKeyInfo( EXPORT_SYM_KEY , &KEY_INFO );
    *(gsSymExportKeyLen.sym.pKeyLen) = BITS_TO_BYTES(KEY_INFO.keyBitLen);

    /* set auth tag output size */
    *(gsExportAuth.pAuthLen[0]) = sizeof(AUTH_TAG[0]);
    *(gsExportAuth.pAuthLen[1]) = sizeof(AUTH_TAG[1]);
    MEMSET( KEY_CONTAINER, 0, KEY_CONTAINER_SIZE );

    hseSrvResponse = HseMid_KeyMgmt_ExportKey
            (
                EXPORT_SYM_KEY,
                (hseKeyInfo_t *)&KEY_INFO,
                (hseMid_ExportKeyVal_t*)&gsSymExportKeyVal,
                (hseMid_ExportKeyLen_t*)&gsSymExportKeyLen,
                (hseKeyFormat_t*)NULL,
                (hseFrm_KeyCipher_t*)&gsExportCipher,
                (hseFrm_KeyAuth_t*)&gsExportAuth
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

#if (true == TEST_IMPORT_KEY)
    hseSrvResponse = HseMid_KeyMgmt_ImportKey
            (
                EXPORT_SYM_KEY,
                (hseKeyInfo_t*)&KEY_INFO,
                (hseMid_ImportKeyVal_t*)&gsSymKeyImportVal,
                NULL,
                (hseFrm_KeyCipher_t*) &gsExportCipher,
                (hseFrm_KeyAuth_t*) &gsExportAuth,
                false, true
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
#endif

    hseSrvResponse = HseMid_KeyMgmt_GetPlainSymKey
            (
                EXPORT_FORMAT_CIPHER_KEY,
                EXPORT_FORMAT_AUTH_KEY,
                (hseKeyInfo_t *) &KEY_INFO,
                (hseMid_ExportKeyVal_t*)&gsSymExportKeyVal,
                (hseFrm_KeyCipher_t*)&gsExportCipher,
                (hseFrm_KeyAuth_t*)&gsExportAuth
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /*--- export sym pub key ---*/


    /*--- export rsa pub key ---*/

    /* set export key output len */
    hseSrvResponse = HseMid_KeyMgmt_GetKeyInfo( EXPORT_RSA_KEY , &KEY_INFO );
    *(gsRsaExportKeyLen.rsa.pModLen) = BITS_TO_BYTES(KEY_INFO.keyBitLen);
    *(gsRsaExportKeyLen.rsa.pPubLen) = (KEY_INFO.specific.pubExponentSize);
    /* set auth tag output size */
    *(gsExportAuth.pAuthLen[0]) = sizeof(AUTH_TAG[0]);
    *(gsExportAuth.pAuthLen[1]) = sizeof(AUTH_TAG[1]);
    MEMSET( KEY_CONTAINER, 0, KEY_CONTAINER_SIZE );

#if ( false == TEST_EXPORT_PUB_KEY_AUTH )
    hseSrvResponse = HseMid_KeyMgmt_ExportKey(
        EXPORT_RSA_KEY,
        (hseKeyInfo_t *) &KEY_INFO,
        (hseMid_ExportKeyVal_t*)&gsRsaExportKeyVal,
        (hseMid_ExportKeyLen_t*) &gsRsaExportKeyLen,
        (hseKeyFormat_t*) NULL,
        (hseFrm_KeyCipher_t *) NULL,
        (hseFrm_KeyAuth_t *) NULL
        );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
#else
    /* export key with authenticated, HSE will output key value in pKeyContainer */

    /* public key can only export with authenticated, can not export with encrypted */
    hseSrvResponse = HseMid_KeyMgmt_ExportKey(
        EXPORT_RSA_KEY,
        (hseKeyInfo_t *) &KEY_INFO,
        (hseMid_ExportKeyVal_t*)&gsRsaExportKeyVal,
        (hseMid_ExportKeyLen_t*) &gsRsaExportKeyLen,
        (hseKeyFormat_t*) NULL,
        (hseFrm_KeyCipher_t *) NULL,
        (hseFrm_KeyAuth_t *) &gsExportAuth);
    /* key value export in exportAuth.pKeyContainer , with the auth tag for verification */
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    #if (true == TEST_IMPORT_KEY)
    hseSrvResponse = HseMid_KeyMgmt_ImportKey
            (
                EXPORT_RSA_KEY,
                (hseKeyInfo_t*)&KEY_INFO,
                (hseMid_ImportKeyVal_t*)&gsRsaKeyImportVal,
                NULL,
                (hseFrm_KeyCipher_t*) NULL,
                (hseFrm_KeyAuth_t*) &gsExportAuth,
                false, true
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    #endif

#endif

    /*--- export rsa pub key ---*/


    /*--- export ecc pub key ---*/

    /* set export key output len */
    hseSrvResponse = HseMid_KeyMgmt_GetKeyInfo( RAM_ANY_ECC256_PUB_KEY_0 , &KEY_INFO );
    /* export in raw format, Len(Q.x) + Len(Q.y)  */
    *(gsEccExportKeyLen.ecc.pPubLen) = HseFrm_Key_CalcEccPubLen
            (
                KEY_INFO.specific.eccCurveId,
                gsEccKeyFormat.eccKeyFormat,
                KEY_INFO.keyBitLen
            );

    /* set auth tag output size */
    *(gsExportAuth.pAuthLen[0]) = sizeof(AUTH_TAG[0]);
    *(gsExportAuth.pAuthLen[1]) = sizeof(AUTH_TAG[1]);
    MEMSET( KEY_CONTAINER, 0, KEY_CONTAINER_SIZE );

#if ( false == TEST_EXPORT_PUB_KEY_AUTH )
    hseSrvResponse = HseMid_KeyMgmt_ExportKey(
        EXPORT_ECC_KEY,
        (hseKeyInfo_t *) &KEY_INFO,
        (hseMid_ExportKeyVal_t*)&gsEccExportKeyVal,
        (hseMid_ExportKeyLen_t*) &gsEccExportKeyLen,
        (hseKeyFormat_t*) &gsEccKeyFormat,
        (hseFrm_KeyCipher_t *) NULL,
        (hseFrm_KeyAuth_t *) NULL
        );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
#else
    /* export key with authenticated, HSE will output key value in pKeyContainer */

    /* public key can only export with authenticated, can not export with encrypted */
    hseSrvResponse = HseMid_KeyMgmt_ExportKey(
        EXPORT_ECC_KEY,
        (hseKeyInfo_t *) &KEY_INFO,
        (hseMid_ExportKeyVal_t*)&gsEccExportKeyVal,
        (hseMid_ExportKeyLen_t*) &gsEccExportKeyLen,
        (hseKeyFormat_t*) &gsEccKeyFormat,
        (hseFrm_KeyCipher_t *) NULL,
        (hseFrm_KeyAuth_t *) &gsExportAuth);
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* key value export in exportAuth.pKeyContainer , with the auth tag for verification */

    #if (true == TEST_IMPORT_KEY)
    hseSrvResponse = HseMid_KeyMgmt_ImportKey
            (
                EXPORT_ECC_KEY,
                (hseKeyInfo_t*)&KEY_INFO,
                (hseMid_ImportKeyVal_t*)&gsEccKeyImportVal,
                (hseKeyFormat_t*) &gsEccKeyFormat,
                (hseFrm_KeyCipher_t*) NULL,
                (hseFrm_KeyAuth_t*) &gsExportAuth,
                false, true
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    #endif

#endif
    /*--- export ecc pub key ---*/
    _TRY_END;

    return hseSrvResponse;
}

/* HSE LIB use case requirements */
#endif

#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
