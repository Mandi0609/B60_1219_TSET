/*******************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseCfg_SecureBoot_Template.c
* Origin Date           :   Jan 3, 2024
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
*  Jan 3, 2024			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HseCfg_SecureBoot_Template.c
 */

#ifdef __cplusplus
extern "C"{
#endif

#include <HseCfg_SecureBoot_Template.h>

#ifndef CM7_0_VTOR_ADDR
    #define CM7_0_VTOR_ADDR (0x00402000u)
#endif


#define SMR_MAC_SCH_CMAC       \
    {   \
        .macScheme.macAlgo = HSE_MAC_ALGO_CMAC,   \
        .macScheme.sch.cmac.cipherAlgo = HSE_CIPHER_ALGO_AES, \
    }

#define SMR_MAC_SCH_HMAC       \
    {   \
        .macScheme.macAlgo = HSE_MAC_ALGO_HMAC,   \
        .macScheme.sch.hmac.hashAlgo = HSE_HASH_ALGO_SHA2_256, \
    }

#define SMR_MAC_SCH_GMAC       \
    {   \
        .macScheme.macAlgo = HSE_MAC_ALGO_GMAC,   \
        .macScheme.sch.gmac.ivLength = 16,    \
        .macScheme.sch.gmac.pIV = (HOST_ADDR)gIv128_0,   \
    }


#define SMR_SIGN_SCH_PKCS1_V15  \
    {   \
        .sigScheme.signSch = HSE_SIGN_RSASSA_PKCS1_V15; \
        .sigScheme.sch.rsaPkcs1v15.hashAlgo = HSE_HASH_ALGO_SHA2_256  \
    }

#define SMR_SIGN_SCH_PSS       \
    {   \
        .sigScheme.signSch = HSE_SIGN_RSASSA_PSS, \
        .sigScheme.sch.rsaPss.hashAlgo = HSE_HASH_ALGO_SHA2_256,  \
        .sigScheme.sch.rsaPss.saltLength = 20,    \
    }

#define SMR_SIGN_SCH_ECDSA       \
    {   \
        .sigScheme.signSch = HSE_SIGN_ECDSA, \
        .sigScheme.sch.ecdsa.hashAlgo = HSE_HASH_ALGO_SHA2_256,  \
    }

#define SMR_SIGN_SCH_EDDSA       \
    {   \
        .sigScheme.signSch = HSE_SIGN_EDDSA, \
        .sigScheme.sch.eddsa.bHashEddsa = true,  \
        .sigScheme.sch.eddsa.contextLength = 0,  \
        .sigScheme.sch.eddsa.pContext = (HOST_ADDR)NULL,  \
    }

#if 0
hseMacScheme_t    macScheme =
{
        .macAlgo = HSE_MAC_ALGO_GMAC,
        .sch.gmac.ivLength = 16,
        .sch.gmac.pIV = gIv128_0,
};
#endif

#if 1
hseSignScheme_t   sigScheme =
{
        .signSch = HSE_SIGN_RSASSA_PSS,
        .sch.rsaPss.hashAlgo = HSE_HASH_ALGO_SHA2_256,
        .sch.rsaPss.saltLength = 20,
};
#endif

#define SMR_0_ADDR          (0x00400000u)
#define SMR_0_SIZE          (0x00002000u)

#define SMR_0_GEN_KEY       (NVM_CUST_AES128_KEY_0)

#define SMR_0_AUTH_KEY      (NVM_CUST_AES128_KEY_1)

#define SMR_0_AUTH_TAG_0    (uint8_t*)(0x004C0000u)
#define SMR_0_AUTH_TAG_1    (uint8_t*)(NULL)



#define SMR_1_ADDR          (0x00402000u)
#define SMR_1_SIZE          (0x00002000u)

#define SMR_1_GEN_KEY       (NVM_CUST_RSA2048_PAIR_KEY_0)

#define SMR_1_AUTH_KEY      (NVM_CUST_RSA2048_PUB_KEY_0)

#define SMR_1_AUTH_TAG_0    (uint8_t*)(0x004C0200u)
#define SMR_1_AUTH_TAG_1    (uint8_t*)(NULL)



#define SMR_2_ADDR          (0x10000000u)
#define SMR_2_SIZE          (0x00004000u)

#define SMR_2_GEN_KEY       (NVM_CUST_ECC256_PAIR_KEY_0)

#define SMR_2_AUTH_KEY      (NVM_CUST_ECC256_PUB_KEY_0)

#define SMR_2_AUTH_TAG_0    (uint8_t*)(0x004C0400u)
#define SMR_2_AUTH_TAG_1    (uint8_t*)(0x004C0600u)


/* note : eddsa and ecdsa use different ecc key  */
#define SMR_3_ADDR          (0x10000000u)
#define SMR_3_SIZE          (0x00002000u)

#define SMR_3_GEN_KEY       (NVM_CUST_ECC256_PAIR_KEY_1)

#define SMR_3_AUTH_KEY      (NVM_CUST_ECC256_PUB_KEY_1)

#define SMR_3_AUTH_TAG_0    (uint8_t*)(0x004C0800u)
#define SMR_3_AUTH_TAG_1    (uint8_t*)(0x004C0A00u)




const hseMid_SmrEntryElem_t gHseBootCfg_SmrEntryList_Core_0[] =
{
    {
        .smrIndex               =   0,
        .pSmrSrc                =   SMR_0_ADDR,
        .smrSize                =   SMR_0_SIZE,

        .genKeyHandle           =   SMR_0_GEN_KEY,

        .authKeyHandle          =   SMR_0_AUTH_KEY,

        .authScheme             =   SMR_MAC_SCH_GMAC,

        .pInstAuthTag           =   { SMR_0_AUTH_TAG_0, SMR_0_AUTH_TAG_1 },

        .configFlags            =   HSE_SMR_CFG_FLAG_INSTALL_AUTH ,

        .checkPeriod            =   0u,

        .versionOffset          =   HSE_SMR_VERSION_NOT_USED,

        .isSmrSrcSwap             =   true,
    },

    {
        .smrIndex               =   1,
        .pSmrSrc                =   SMR_1_ADDR,
        .smrSize                =   SMR_1_SIZE,

        .genKeyHandle           =   SMR_1_GEN_KEY,

        .authKeyHandle          =   SMR_1_AUTH_KEY,

        .authScheme             =   SMR_SIGN_SCH_PSS,

        .pInstAuthTag           =   { SMR_1_AUTH_TAG_0, SMR_1_AUTH_TAG_1 },

        .configFlags            =   HSE_SMR_CFG_FLAG_INSTALL_AUTH ,

        .checkPeriod            =   0u,

        .versionOffset          =   HSE_SMR_VERSION_NOT_USED,

        .isSmrSrcSwap             =   true,
    },

    {
        .smrIndex               =   2,
        .pSmrSrc                =   SMR_2_ADDR,
        .smrSize                =   SMR_2_SIZE,

        .genKeyHandle           =   SMR_2_GEN_KEY,

        .authKeyHandle          =   SMR_2_AUTH_KEY,

        .authScheme             =   SMR_SIGN_SCH_ECDSA,

        .pInstAuthTag           =   { SMR_2_AUTH_TAG_0, SMR_2_AUTH_TAG_1 },

        .configFlags            =   HSE_SMR_CFG_FLAG_INSTALL_AUTH ,

        .checkPeriod            =   0u,

        .versionOffset          =   HSE_SMR_VERSION_NOT_USED,

        .isSmrSrcSwap           =   false,
    },

};

/*  This address must lie within one of the verified SMR.
 *  so the pPassReset must in the range of ( pSmrSrc , pSmrSrc + smrSize ].
 *  If preBootSmrMap == 0, pPassReset must be within a SMR specified by postBootSmrMap.
 */

/* The primary pre boot map and reset address will be overwritten by
 * the alternative pre boot map and reset address if primary verification fails.
 * Note that if the alternative verification passes,
 * no sanction(disable key, reset) will be applied.
 */

/* In pre boot mode, triggering any sanction will result in an invalid PassReset address,
 * which is only valid in the case of verification pass.
 * So there will be the same situation as invalid IVT, enter recovery mode.
 */

/* The default setting of core reset sanction is "Disable individual keys" */

/* For RAM keys, the SMR flags are forced to zero (not used) */

const hseCrEntry_t gHseBootCfg_CrEntry_Core_0 =

    {
        .coreId             =   HSE_APP_CORE0,
/*
        .crSanction         =   HSE_CR_SANCTION_DIS_ALL_KEYS,
*/
        .crSanction         =   HSE_CR_SANCTION_DIS_INDIV_KEYS,

        .preBootSmrMap      =   0,
        .pPassReset         =   CM7_0_VTOR_ADDR,

        .altPreBootSmrMap   =   0,
        .pAltReset          =   0,

        .postBootSmrMap     =   (uint32_t)( BOOT_SMR_MAP(0) | BOOT_SMR_MAP(1) | BOOT_SMR_MAP(2) ),

        .startOption        =   HSE_CR_AUTO_START,

        .reserved0          =   {0},
        .reserved1          =   {0},
    };


const hseMid_SecureBootTable_t gSecureBootTable_Core_0 =
{
    .type               =   ADVANCED,

    .pSmrEntryList      =   (hseMid_SmrEntryElem_t*)&gHseBootCfg_SmrEntryList_Core_0,
    .smrEntryListSize   =   ARRAY_SIZE(gHseBootCfg_SmrEntryList_Core_0),

    /*
    .smrOtaOffset       =   OTA_OFFSET,
    */
    .smrOtaOffset       =   0,

    .authTagBaseAddr    =   0x004C0000,
    .authTagBaseSize    =   0x00002000,

    .pCrEntry           =   (hseCrEntry_t*)&gHseBootCfg_CrEntry_Core_0,
};

/*  */
const hseMid_SecureBootTable_t gSecureBootTable_Core_0_AbSwap =
{
    .type               =   ADVANCED,

    .pSmrEntryList      =   (hseMid_SmrEntryElem_t*)&gHseBootCfg_SmrEntryList_Core_0,
    .smrEntryListSize   =   ARRAY_SIZE(gHseBootCfg_SmrEntryList_Core_0),

    .smrOtaOffset       =   OTA_OFFSET,

    .authTagBaseAddr    =   0x004C0000,
    .authTagBaseSize    =   0x00002000,

    .pCrEntry           =   (hseCrEntry_t*)&gHseBootCfg_CrEntry_Core_0,
};


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
