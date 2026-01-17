/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseUsecase_KeyMgmt_ImportKey.c
* Origin Date           :   May 9, 2023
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
*  May 9, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_KeyMgmt_ImportKey.c 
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

static uint8_t gsKeyVal[3][KEY_VAL_SIZE];
static uint32_t gsKeyValLen[3]  ;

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

#define KEY_CONTAINER    gKeyContainer

#define KEY_VAL          gKeyVal
#define KEY_VAL_LEN      gKeyValLen

#define AUTH_TAG         gAuthTag
#define AUTH_TAG_LEN     gAuthTagLen

#define KEY_INFO         gUseCaseKeyInfo

#endif




/* keys for make key container  */
#define IMPORT_FORMAT_CIPHER_KEY   ( NVM_CUST_AES128_KEY_0 )
#define IMPORT_FORMAT_AUTH_KEY     ( NVM_CUST_AES128_KEY_0 )

/* keys for provision, decrypt/auth the import key inside of HSE */
#define IMPORT_PROVISION_CIPHER_KEY   ( NVM_CUST_AES128_KEY_2 )
#define IMPORT_PROVISION_AUTH_KEY     ( NVM_CUST_AES128_KEY_2 )

/* import sym key */
#define IMPORT_SYM_KEY (RAM_ANY_AES128_KEY_0)

static const hseKeyInfo_t gsSymKeyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_AES,
            .keyBitLen          = HSE_KEY128_BITS ,
            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_DECRYPT | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.aesBlockModeMask      = 0
        };

static hseMid_ImportKeyVal_t gsSymKeyImportVal =
{
    .sym.pKey           = KEY_VAL[2],
};
/* import sym key */

/* import rsa key */
#define IMPORT_RSA_KEY (RAM_ANY_RSA2048_PUB_KEY_0)

static const hseKeyInfo_t gsRsaKeyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_RSA_PUB,
            .keyBitLen          = HSE_KEY2048_BITS ,
            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.pubExponentSize          = 3 ,
        };


static const hseMid_ImportKeyVal_t gsRsaKeyImportVal =
{
    .rsa         =
    {
        .pMod               = KEY_VAL[0],
        .pPub               = KEY_VAL[1],
        .pPriv              = KEY_VAL[2],
    },
};
/* import rsa key */


/* import ecc key */

#define IMPORT_ECC_KEY (RAM_ANY_ECC256_PAIR_KEY_0)

static const hseKeyInfo_t gsEccKeyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_ECC_PAIR,
            .keyBitLen          = HSE_KEY256_BITS ,
            .keyFlags           = (HSE_KF_USAGE_EXCHANGE | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.eccCurveId         = HSE_EC_SEC_SECP256R1,
        };

static const hseMid_ImportKeyVal_t gsEccKeyImportVal =
{
    .ecc         =
    {
        .pPub               = KEY_VAL[0],
        .pPriv              = KEY_VAL[2],
    },
};

static const hseKeyFormat_t gsEccKeyFormat =
{
    .eccKeyFormat   = HSE_KEY_FORMAT_ECC_PUB_RAW,
};

/* import ecc key */

static  hseFrm_KeyCipher_t gsImportCipher =
{
    .keyHandle          = IMPORT_PROVISION_CIPHER_KEY,
    .cipherScheme.symCipher.cipherAlgo = HSE_CIPHER_ALGO_AES,
    .cipherScheme.symCipher.cipherBlockMode = HSE_CIPHER_BLOCK_MODE_CBC,
    .cipherScheme.symCipher.pIV = (HOST_ADDR) gIv128_0,
    .cipherScheme.symCipher.ivLength = (uint32_t) BITS_TO_BYTES(128),
};

static  hseFrm_KeyAuth_t gsImportAuth =
{
    .authKeyHandle      = IMPORT_PROVISION_AUTH_KEY,
    .authScheme.macScheme.macAlgo = HSE_MAC_ALGO_CMAC,
    .authScheme.macScheme.sch.cmac.cipherAlgo = HSE_CIPHER_ALGO_AES,
    .pKeyContainer      = KEY_CONTAINER,
    .keyContainerLen    = KEY_CONTAINER_SIZE,
    .pAuth[0]           = AUTH_TAG[0],
    .pAuth[1]           = AUTH_TAG[1],
    .pAuthLen[0]        = (uint16_t *) &AUTH_TAG_LEN[0],
    .pAuthLen[1]        = (uint16_t *) &AUTH_TAG_LEN[1],
};


hseSrvResponse_t HseUsecase_KeyMgmt_ImportKey(void)
{

    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    _TRY_START;


    /*--- import sym key ---*/

    MEMCPY( (uint8_t*)gsSymKeyImportVal.sym.pKey, gAes128Key_0, BITS_TO_BYTES(128) );
    /* set auth tag output size */
    *(gsImportAuth.pAuthLen[0]) = sizeof(AUTH_TAG[0]);
    *(gsImportAuth.pAuthLen[1]) = sizeof(AUTH_TAG[1]);
    MEMSET( KEY_CONTAINER, 0, KEY_CONTAINER_SIZE );

    hseSrvResponse = HseMid_KeyMgmt_FormatKeyCipherAndAuth(
            IMPORT_FORMAT_CIPHER_KEY,
            IMPORT_FORMAT_AUTH_KEY,
            (hseKeyInfo_t *)&gsSymKeyInfo,
            &gsSymKeyImportVal,
            (hseKeyFormat_t*)NULL,
            &gsImportCipher,
            &gsImportAuth
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_KeyMgmt_ImportKey
            (
                IMPORT_SYM_KEY,
                (hseKeyInfo_t *)&gsSymKeyInfo,
                (hseMid_ImportKeyVal_t*)&gsSymKeyImportVal,
                (hseKeyFormat_t*)NULL,
                (hseFrm_KeyCipher_t*) &gsImportCipher,
                (hseFrm_KeyAuth_t*) &gsImportAuth,
                false, true
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /*--- import sym key ---*/


    /*--- import rsa key ---*/

    MEMCPY( (uint8_t*)gsRsaKeyImportVal.rsa.pMod, gRsa2048KeyMod_0, gRsa2048KeyModLen_0 );
    MEMCPY( (uint8_t*)gsRsaKeyImportVal.rsa.pPub, gRsa2048KeyPub_0, gRsa2048KeyPubLen_0 );
    /* set auth tag output size */
    *(gsImportAuth.pAuthLen[0]) = sizeof(AUTH_TAG[0]);
    *(gsImportAuth.pAuthLen[1]) = sizeof(AUTH_TAG[1]);
    MEMSET( KEY_CONTAINER, 0, KEY_CONTAINER_SIZE );

        /*
           only RSA/ECC priv key and sym key ( pKey[2] ) can be imported with encrypted
           public keys can be imported in plain, must authenticated.
        */
    hseSrvResponse = HseMid_KeyMgmt_FormatKeyCipherAndAuth(
            IMPORT_FORMAT_CIPHER_KEY,
            IMPORT_FORMAT_AUTH_KEY,
            (hseKeyInfo_t *)&gsRsaKeyInfo,
            (hseMid_ImportKeyVal_t*)&gsRsaKeyImportVal,
            (hseKeyFormat_t*)NULL,
            (hseFrm_KeyCipher_t*)NULL,
            &gsImportAuth
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_KeyMgmt_ImportKey
            (
                IMPORT_RSA_KEY,
                (hseKeyInfo_t*)&gsRsaKeyInfo,
                (hseMid_ImportKeyVal_t*)&gsRsaKeyImportVal,
                (hseKeyFormat_t*) NULL,
                (hseFrm_KeyCipher_t*) NULL,
                (hseFrm_KeyAuth_t*) &gsImportAuth,
                false, true
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /*--- import rsa key ---*/


    /*--- import ecc key ---*/
    MEMCPY( (uint8_t*)gsEccKeyImportVal.ecc.pPub, gEccP256KeyPub, gEccP256KeyPubLen_0 );
    MEMCPY( (uint8_t*)gsEccKeyImportVal.ecc.pPriv, gEccP256KeyPriv, gEccP256KeyPrivLen_0 );

    /* set auth tag output size */
    *(gsImportAuth.pAuthLen[0]) = sizeof(AUTH_TAG[0]);
    *(gsImportAuth.pAuthLen[1]) = sizeof(AUTH_TAG[1]);
    MEMSET( KEY_CONTAINER, 0, KEY_CONTAINER_SIZE );

        /*
           only RSA/ECC priv key and sym key ( pKey[2] ) can be imported with encrypted
           public keys can be imported in plain, only authenticated.
        */
    hseSrvResponse = HseMid_KeyMgmt_FormatKeyCipherAndAuth(
            IMPORT_FORMAT_CIPHER_KEY,
            IMPORT_FORMAT_AUTH_KEY,
            (hseKeyInfo_t *)&gsEccKeyInfo,
            (hseMid_ImportKeyVal_t*)&gsEccKeyImportVal,
            (hseKeyFormat_t*) &gsEccKeyFormat,
            (hseFrm_KeyCipher_t*)NULL,
            (hseFrm_KeyAuth_t*)&gsImportAuth
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_KeyMgmt_ImportKey
            (
                IMPORT_ECC_KEY,
                (hseKeyInfo_t*)&gsEccKeyInfo,
                (hseMid_ImportKeyVal_t*)&gsEccKeyImportVal,
                (hseKeyFormat_t*) &gsEccKeyFormat,
                (hseFrm_KeyCipher_t*) NULL,
                (hseFrm_KeyAuth_t*) &gsImportAuth,
                false, true
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /*--- import ecc key ---*/


    _TRY_END;

    return hseSrvResponse;
}



const uint8_t gEccSm2p256v1CurveParaA[] =
{
    0xFF,0xFF,0xFF,0xFE,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFC
};

const uint8_t gEccSm2p256v1CurveParaB[] =
{
    0x28,0xE9,0xFA,0x9E,0x9D,0x9F,0x5E,0x34,0x4D,0x5A,0x9E,0x4B,0xCF,0x65,0x09,0xA7,
    0xF3,0x97,0x89,0xF5,0x15,0xAB,0x8F,0x92,0xDD,0xBC,0xBD,0x41,0x4D,0x94,0x0E,0x93
};

/* G.x | G.y */
const uint8_t gEccSm2p256v1CurveParaG[] =
{
    0x32,0xC4,0xAE,0x2C,0x1F,0x19,0x81,0x19,0x5F,0x99,0x04,0x46,0x6A,0x39,0xC9,0x94,
    0x8F,0xE3,0x0B,0xBF,0xF2,0x66,0x0B,0xE1,0x71,0x5A,0x45,0x89,0x33,0x4C,0x74,0xC7,
    0xBC,0x37,0x36,0xA2,0xF4,0xF6,0x77,0x9C,0x59,0xBD,0xCE,0xE3,0x6B,0x69,0x21,0x53,
    0xD0,0xA9,0x87,0x7C,0xC6,0x2A,0x47,0x40,0x02,0xDF,0x32,0xE5,0x21,0x39,0xF0,0xA0
};

const uint8_t gEccSm2p256v1CurveParaN[] =
{
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0x72,0x03,0xDF,0x6B,0x21,0xC6,0x05,0x2B,0x53,0xBB,0xF4,0x09,0x39,0xD5,0x41,0x23
};

const uint8_t gEccSm2p256v1CurveParaP[] =
{
    0xFF,0xFF,0xFF,0xFE,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF
};

#define ECC_SM2_CURVE_ID                (HSE_EC_USER_CURVE1)
#define ECC_SM2_CURVE_N_BIT_LEN         (256u)
#define ECC_SM2_CURVE_P_BIT_LEN         (256u)
#define ECC_SM2_CURVE_PTR_A             (gEccSm2p256v1CurveParaA)
#define ECC_SM2_CURVE_PTR_B             (gEccSm2p256v1CurveParaB)
#define ECC_SM2_CURVE_PTR_G             (gEccSm2p256v1CurveParaG)
#define ECC_SM2_CURVE_PTR_N             (gEccSm2p256v1CurveParaN)
#define ECC_SM2_CURVE_PTR_P             (gEccSm2p256v1CurveParaP)




hseSrvResponse_t HseUsecase_KeyMgmt_LoadUserEccCurve(void)
{

    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    _TRY_START;

    hseSrvResponse = HseFrm_Key_LoadEccCurve(
                                                ECC_SM2_CURVE_ID,
                                                BYTES_TO_BITS(ARRAY_SIZE(ECC_SM2_CURVE_PTR_N)),
                                                BYTES_TO_BITS(ARRAY_SIZE(ECC_SM2_CURVE_PTR_P)),
                                                ECC_SM2_CURVE_PTR_A,
                                                ECC_SM2_CURVE_PTR_B,
                                                ECC_SM2_CURVE_PTR_G,
                                                ECC_SM2_CURVE_PTR_N,
                                                ECC_SM2_CURVE_PTR_P
                                            );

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
