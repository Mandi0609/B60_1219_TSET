/*******************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseCfg_KeyList_Template.c
* Origin Date           :   Jan 4, 2024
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
*
*      Date          Version     Author         Description 
*  Jan 4, 2024			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HseCfg_KeyList_Template.c
 */

#ifdef __cplusplus
extern "C"{
#endif


#include <HseCfg_KeyList_Template.h>



/* define key container for output the generated pub key */

#define HSEPORT_START_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

static uint8_t gGenKeyCon_0[ ( HSE_KEY4096_BITS / 8 ) + 1 ] ;

#define HSEPORT_STOP_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

#define GENRATED_NVM_ECC256_PUB_1       (gGenKeyCon_0)

#define GENERATED_NVM_RSA2048_MOD_1     (gGenKeyCon_0)

#define GENRATED_RAM_ECC256_PUB_0       (gGenKeyCon_0)


/* key config def */


const hseKeyGroupCfgEntry_t gHseKeyCfg_NvmCatalog[] = CATALOG_NVM_CFG ;


const hseKeyGroupCfgEntry_t gHseKeyCfg_RamCatalog[] = CATALOG_RAM_CFG ;


/* For RAM keys, the SMR flags are forced to zero (not used) */

const hseMid_ConfigKeyElem_t gHseKeyCfg_NvmKeyList[] =
{
    /* Symmetric key import or generate */
    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_AES128_KEY_0,

        .keyInfo            =
        {
            .keyType                = HSE_KEY_TYPE_AES,
            .keyBitLen              = HSE_KEY128_BITS ,
            .keyFlags               = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_DECRYPT | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags               = 0,
            .keyCounter             = 0,
            .specific.aesBlockModeMask  = 0,
        },

        .key.import         =
        {
            .val.sym                =
            {
                .pKey                   = gAes128Key_0,
            },
            .pCipher = NULL,
            .pAuth = NULL,
        },
    },

    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_AES128_KEY_1,

        .keyInfo            =
        {
            .keyType                = HSE_KEY_TYPE_AES,
            .keyBitLen              = HSE_KEY128_BITS ,
            .keyFlags               = ( HSE_KF_USAGE_DECRYPT | HSE_KF_USAGE_VERIFY ),
            .smrFlags               = 0,
            .keyCounter             = 0,
            .specific.aesBlockModeMask = 0,
        },

        .key.import         =
        {
            .val.sym                =
            {
                .pKey                   = gAes128Key_0,
            },
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_AES128_KEY_2,

        .keyInfo            =
        {
            .keyType                    = HSE_KEY_TYPE_AES,
            .keyBitLen                  = HSE_KEY128_BITS ,
            .keyFlags                   = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_DECRYPT | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY | HSE_KF_USAGE_KEY_PROVISION ),
            .smrFlags                   = 0, /* config smrflags for test secure boot sanction "HSE_CR_SANCTION_DIS_INDIV_KEYS" */
            .keyCounter                 = 0,
            .specific.aesBlockModeMask      = 0,
        },

        .key.import         =
        {
            .val.sym         =
            {
                .pKey               = gAes128Key_0,
            },
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_AES256_KEY_0,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_AES,
            .keyBitLen          = HSE_KEY256_BITS ,
            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_DECRYPT | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.aesBlockModeMask      = 0,
        },

        .key.import         =
        {
            .val.sym         =
            {
                .pKey               = gAes256Key_0,
            },
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

//    {
//        .op = GENERATE_KEY ,
//        .keyHandle          = NVM_CUST_AES256_KEY_2,
//
//        .keyInfo            =
//        {
//            .keyType            = HSE_KEY_TYPE_AES,
//            .keyBitLen          = HSE_KEY256_BITS,
//            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_DECRYPT | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
//            .smrFlags           = 0,
//            .keyCounter         = 0,
//            .specific.aesBlockModeMask      = 0,
//        },
//
//        .key.generate       =
//        {
//            .val.sym         =
//            {
//                0,
//            },
//        },
//    },


    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_HMAC_KEY512_0,

        .keyInfo            =
        {
            .keyType                = HSE_KEY_TYPE_HMAC,
            .keyBitLen              = HSE_KEY512_BITS ,
            .keyFlags               = (HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags               = 0,
            .keyCounter             = 0,
            .specific.aesBlockModeMask  = 0,
        },

        .key.import         =
        {
            .val.sym                =
            {
                .pKey                   = gHmac512Key_0,
            },
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_HMAC_KEY512_1,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_HMAC,
            .keyBitLen          = HSE_KEY512_BITS ,
            .keyFlags           = (HSE_KF_USAGE_VERIFY),
            .smrFlags           = 0,
            .keyCounter         = 0,
        },

        .key.import         =
        {
            .val.sym         =
            {
                .pKey               = gHmac512Key_0,
            },
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },
    /* Symmetric key import or generate */

    /* RSA key import or generate */
    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_RSA2048_PAIR_KEY_0,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_RSA_PAIR,
            .keyBitLen          = HSE_KEY2048_BITS ,
            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_DECRYPT | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.pubExponentSize         = 3 ,
        },

        .key.import         =
        {
            .val.rsa         =
            {
                .pMod               = gRsa2048KeyMod_0,
                .pPub               = gRsa2048KeyPub_0,
                .pPriv              = gRsa2048KeyPriv_0,
            },
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_RSA2048_PUB_KEY_0,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_RSA_PUB,
            .keyBitLen          = HSE_KEY2048_BITS ,
            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_VERIFY),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.pubExponentSize          = 3 ,
        },

        .key.import         =
        {
            .val.rsa         =
            {
                .pMod               = gRsa2048KeyMod_0,
                .pPub               = gRsa2048KeyPub_0,
                .pPriv              = NULL,
            },
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

 //    {
//        .op = GENERATE_KEY ,
//
//        .keyHandle          = NVM_CUST_RSA2048_PAIR_KEY_1,
//
//        .keyInfo            =
//        {
//            .keyType            = HSE_KEY_TYPE_RSA_PAIR,
//            .keyBitLen          = HSE_KEY2048_BITS ,
//            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_DECRYPT | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY),
//            .smrFlags           = 0,
//            .keyCounter         = 0,
//            .specific.pubExponentSize          = 3 ,
//        },
//
//        .key.generate       =
//        {
//            .val.rsa         =
//            {
//                .pMod               = GENERATED_NVM_RSA2048_MOD_1,
//                .pPub               = gRsa2048KeyPub_0,
//            },
//        },
//    },

    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_RSA2048_PUB_KEY_1,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_RSA_PUB,
            .keyBitLen          = HSE_KEY2048_BITS ,
            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_VERIFY),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.pubExponentSize          = 3 ,
        },

        .key.import         =
        {
            .val.rsa         =
            {
                .pMod               = GENERATED_NVM_RSA2048_MOD_1,
                .pPub               = gRsa2048KeyPub_0,
                .pPriv              = NULL,
            },
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

    /* RSA key import or generate */

    /* ECC key import or generate */
    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_ECC256_PAIR_KEY_0,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_ECC_PAIR,
            .keyBitLen          = HSE_KEY256_BITS ,
            .keyFlags           = (HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.eccCurveId     = HSE_EC_SEC_SECP256R1,
        },

        .key.import         =
        {
            .val.ecc         =
            {
                .pPub               = gEccP256KeyPub,
                .pPriv              = gEccP256KeyPriv,
            },
            .format.eccKeyFormat          = HSE_KEY_FORMAT_ECC_PUB_RAW,
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_ECC256_PUB_KEY_0,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_ECC_PUB,
            .keyBitLen          = HSE_KEY256_BITS ,
            .keyFlags           = (HSE_KF_USAGE_VERIFY),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.eccCurveId     = HSE_EC_SEC_SECP256R1,
        },

        .key.import         =
        {
            .val.ecc         =
            {
                .pPub               = gEccP256KeyPub,
                .pPriv              = NULL,
            },
            .format.eccKeyFormat          = HSE_KEY_FORMAT_ECC_PUB_RAW,
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

    /* generate key pair and import pub key , the generate key pair need to do before import */
    {
        .op = GENERATE_KEY ,

        .keyHandle          = NVM_CUST_ECC256_PAIR_KEY_1,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_ECC_PAIR,
            .keyBitLen          = HSE_KEY256_BITS,
            .keyFlags           = (HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.eccCurveId         = HSE_EC_25519_ED25519,
        },

        .key.generate       =
        {
            .val.ecc         =
            {
                .pPub               = GENRATED_NVM_ECC256_PUB_1,
            },
        },
    },

    {
        .op = IMPORT_KEY ,

        .keyHandle          = NVM_CUST_ECC256_PUB_KEY_1,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_ECC_PUB,
            .keyBitLen          = HSE_KEY256_BITS ,
            .keyFlags           = (HSE_KF_USAGE_VERIFY),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.eccCurveId         = HSE_EC_25519_ED25519,
        },

        .key.import         =
        {
            .val.ecc         =
            {
                .pPub               = GENRATED_NVM_ECC256_PUB_1,
                .pPriv              = NULL,
            },
            .format.eccKeyFormat          = HSE_KEY_FORMAT_ECC_PUB_RAW,
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },
    /* generate key pair and import pub key , the generate key pair need to do before import */

    /* ECC key import or generate */
};

const uint16_t gHseKeyCfg_NvmKeyListSize = ARRAY_SIZE(gHseKeyCfg_NvmKeyList);




const hseMid_ConfigKeyElem_t gHseKeyCfg_RamKeyList[] =
{

    /* Symmetric key import or generate */
    {
        .op = IMPORT_KEY ,

        .keyHandle          = RAM_ANY_AES128_KEY_0,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_AES,
            .keyBitLen          = HSE_KEY128_BITS ,
            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_DECRYPT | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.aesBlockModeMask      = 0
        },

        .key.import         =
        {
            .val.sym         =
            {
                .pKey               = gAes128Key_0,
            },
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

    {
        .op = IMPORT_KEY ,

        .keyHandle          = RAM_ANY_AES256_KEY_0,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_AES,
            .keyBitLen          = HSE_KEY256_BITS ,
            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_DECRYPT | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.aesBlockModeMask      = 0
        },

        .key.import         =
        {
            .val.sym         =
            {
                .pKey               = gAes256Key_0,
            },
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },
    /* Symmetric key import or generate */

    /* RSA key import or generate */

    {
        .op = IMPORT_KEY ,

        .keyHandle          = RAM_ANY_RSA2048_PUB_KEY_0,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_RSA_PUB,
            .keyBitLen          = HSE_KEY2048_BITS ,
            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.pubExponentSize          = 3 ,
        },

        .key.import         =
        {
            .val.rsa         =
            {
                .pMod               = gRsa2048KeyMod_0,
                .pPub               = gRsa2048KeyPub_0,
                .pPriv              = NULL,
            },
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

    /* RSA key import or generate */

    /* ECC key import or generate */
    {
        .op = GENERATE_KEY ,

        .keyHandle          = RAM_ANY_ECC256_PAIR_KEY_0,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_ECC_PAIR,
            .keyBitLen          = HSE_KEY256_BITS ,
            .keyFlags           = (HSE_KF_USAGE_EXCHANGE | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.eccCurveId         = HSE_EC_SEC_SECP256R1,
        },

        .key.generate       =
        {
            .val.ecc         =
            {
                .pPub               = GENRATED_RAM_ECC256_PUB_0,
            },
        },
    },

    {
        .op = IMPORT_KEY ,

        .keyHandle          = RAM_ANY_ECC256_PUB_KEY_0,

        .keyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_ECC_PUB,
            .keyBitLen          = HSE_KEY256_BITS ,
            .keyFlags           = (HSE_KF_USAGE_EXCHANGE | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.eccCurveId         = HSE_EC_SEC_SECP256R1,
        },

        .key.import         =
        {
            .val.ecc         =
            {
                .pPub               = GENRATED_RAM_ECC256_PUB_0,
                .pPriv              = NULL,
            },
            .format.eccKeyFormat          = HSE_KEY_FORMAT_ECC_PUB_RAW,
            .pCipher            = NULL,
            .pAuth              = NULL,
        },
    },

    /* ECC key import or generate */

};




const uint16_t gHseKeyCfg_RamKeyListSize = ARRAY_SIZE(gHseKeyCfg_RamKeyList);


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
