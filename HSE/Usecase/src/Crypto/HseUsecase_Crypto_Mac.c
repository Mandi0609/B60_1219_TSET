/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseUsecase_Crypto_Mac.c
* Origin Date           :   Feb 28, 2023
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
*  Feb 28, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_Crypto_Mac.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include "HseUsecase_Common.h"

/* HSE LIB use case requirements */
#if defined (USECASE_INC_HSEUSECASE_GLOBALVAR_H_)       && \
    defined (CONFIG_INC_HSECFG_KEYLIST_TEMPLATE_H_)     && \
    defined (CONFIG_INC_HSECFG_KEYVAL_TEMPLATE_H_)

#define PLAIN_TEXT    gPlainText128_0
#define PLAIN_TEXT_LEN   gPlainText128Len_0

#define AUTH_TAG            gAuthTag
#define AUTH_TAG_LEN        gAuthTagLen


#define AES_GEN_KEY         (NVM_CUST_AES128_KEY_0)
#define AES_VER_KEY         (NVM_CUST_AES128_KEY_0)

#define AES_IV_LEN          (gIv128Len_0)
#define AES_IV              (gIv128_0)

#define HMAC_GEN_KEY        (NVM_CUST_HMAC_KEY512_0)
#define HMAC_VER_KEY        (NVM_CUST_HMAC_KEY512_0)

/*
    pTagLength:
    INPUT/OUTPUT: Holds the address to a memory location (an
    uint32_t variable) in which the tag length in bytes is stored.
    GENERATE:
    On calling service (input), this parameter shall contain
    the size of the buffer provided by pTag.
    For GMAC, valid tag lengths are 8, 12, 13, 14, 15 and
    16. Tag-lengths greater than 16 will be truncated to 16.
    For HMAC, valid tag lengths are [8, hash-length].
    Tag-lengths greater than hash-length will be truncated to
    hash-length.
    For CMAC & XCBC-MAC, valid tag lengths are [8,
    cipher-block-length]. Tag-lengths greater than
    cipher-block-length will be truncated to
    cipher-block-length.
    When the request has finished (output), the actual length
    of the returned value shall be stored.
    VERIFY:
    On calling service (input), this parameter shall contain
    the tag-length to be verified.
    For GMAC, valid tag lengths are 8, 12, 13, 14, 15 and
    16.
    For HMAC, valid tag lengths are [8, hash-length].
    For CMAC & XCBC-MAC, valid tag lengths are [8,
    cipher block-length].
    STREAMING USAGE: Used in FINISH.
*/



#define MAX_REQS_FOR_FAST_CMAC      (50U)


hseSrvResponse_t HseUsecase_Crypto_Mac(void)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseAuthScheme_t authSch ;

    _TRY_START;

    /* HSE_MAC_ALGO_CMAC */
    AUTH_TAG_LEN[0] = ARRAY_SIZE(AUTH_TAG[0]);
    MEMSET( AUTH_TAG[0] , 0, AUTH_TAG_LEN[0] );

    HseMid_Crypto_FillMacAuthScheme
	(
        &authSch,
        HSE_MAC_ALGO_CMAC,
        0,
        0, NULL
    );

    hseSrvResponse = HseMid_Crypto_Auth(
                                    AES_GEN_KEY,
									&authSch,
                                    HSE_AUTH_DIR_GENERATE,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
                                    NULL, NULL,
                                    NULL,
                                    NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_Crypto_Auth(
                                    AES_VER_KEY,
                                    &authSch,
                                    HSE_AUTH_DIR_VERIFY,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
                                    NULL, NULL,
                                    NULL,
                                    NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* HSE_MAC_ALGO_CMAC */


    /* HSE_MAC_ALGO_GMAC */
    AUTH_TAG_LEN[0] = ARRAY_SIZE(AUTH_TAG[0]);
    MEMSET( AUTH_TAG[0] , 0, AUTH_TAG_LEN[0] );

    HseMid_Crypto_FillMacAuthScheme
	(
		&authSch,
		HSE_MAC_ALGO_GMAC,
		0,
		AES_IV_LEN, AES_IV
	);

    hseSrvResponse = HseMid_Crypto_Auth(
                                    AES_GEN_KEY,
									&authSch,
                                    HSE_AUTH_DIR_GENERATE,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
                                    NULL, NULL,
                                    NULL,
                                    NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_Crypto_Auth(
                                    AES_VER_KEY,
                                    &authSch,
                                    HSE_AUTH_DIR_VERIFY,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
                                    NULL, NULL,
                                    NULL,
                                    NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* HSE_MAC_ALGO_GMAC */


    /* HSE_MAC_ALGO_HMAC */
    AUTH_TAG_LEN[0] = ARRAY_SIZE(AUTH_TAG[0]);
    MEMSET( AUTH_TAG[0] , 0, AUTH_TAG_LEN[0] );

	HseMid_Crypto_FillMacAuthScheme
	(
		&authSch,
		HSE_MAC_ALGO_HMAC,
		HSE_HASH_ALGO_SHA2_256,
		0, NULL
	);

    hseSrvResponse = HseMid_Crypto_Auth(
                                    HMAC_GEN_KEY,
									&authSch,
                                    HSE_AUTH_DIR_GENERATE,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
                                    NULL, NULL,
                                    NULL,
                                    NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_Crypto_Auth(
                                    HMAC_VER_KEY,
                                    &authSch,
                                    HSE_AUTH_DIR_VERIFY,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
                                    NULL, NULL,
                                    NULL,
                                    NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* HSE_MAC_ALGO_HMAC */

    /* HSE_MAC_ALGO_XCBC_MAC : not support on HSE-B */


    _TRY_END;

    return hseSrvResponse;
}

hseSrvResponse_t HseUsecase_Crypto_FastCmac(void)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseMid_Attr_t tmpAttrVal = {0};

    _TRY_START;

    hseSrvResponse = HseMid_Admin_GetAttr(
                                        HSE_FAST_CMAC_MIN_TAG_BIT_LEN_ATTR_ID,
                                        sizeof(tmpAttrVal.fastCmacMinTagBitLen_NVM_RW),
                                        (void*)(&tmpAttrVal),
                                        NULL
                                    );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /* set the fast cmac min length to 4 bytes */
    /*kcy edit 16 sbytes*/
    if( BYTES_TO_BITS(16) != tmpAttrVal.fastCmacMinTagBitLen_NVM_RW )
    {
        tmpAttrVal.fastCmacMinTagBitLen_NVM_RW = BYTES_TO_BITS(16) ;
        hseSrvResponse = HseMid_Admin_SetAttr(
                                            HSE_FAST_CMAC_MIN_TAG_BIT_LEN_ATTR_ID,
                                            sizeof(tmpAttrVal.fastCmacMinTagBitLen_NVM_RW),
                                            (void*)(&tmpAttrVal),
                                            NULL
                                        );
        _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    }

    /* --------- AES Fast CMAC Generate/Verify Requests with STM measuring (50 reqs) --------- */
    for (uint32_t i = 0; i < MAX_REQS_FOR_FAST_CMAC; i++)
    {
        MEMSET( AUTH_TAG[0] , 0, ARRAY_SIZE(AUTH_TAG[0]) );

        hseSrvResponse = HseFrm_Crypto_FastCmac(
                            AES_GEN_KEY,
                            HSE_AUTH_DIR_GENERATE,
                            PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                            tmpAttrVal.fastCmacMinTagBitLen_NVM_RW, AUTH_TAG[0]
                        );
        _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

        hseSrvResponse = HseFrm_Crypto_FastCmac(
                            AES_GEN_KEY,
                            HSE_AUTH_DIR_VERIFY,
                            PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                            tmpAttrVal.fastCmacMinTagBitLen_NVM_RW, AUTH_TAG[0]
                        );
        _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    }

    _TRY_END;

    return hseSrvResponse;
}

/* removed FastCmacwithCounter service in 0.2.40.0 */
#if 0

#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

static uint64_t volatileCnt = 0x00000000UL;
/* HSE return a uint64_t value !!! */
static uint64_t hseCounter = 0UL;

#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

hseSrvResponse_t HseUsecase_Crypto_FastCmacwithCounter(void)
{
    hseSrvResponse_t hseSrvResponse = HSE_SRV_RSP_GENERAL_ERROR;
    uint32_t rpBitSize         = 40UL;
    uint32_t TxnodecntIdx       = HSE_NUM_OF_MONOTONIC_COUNTERS - 3UL;
    uint32_t RxnodecntIdx       = HSE_NUM_OF_MONOTONIC_COUNTERS - 2UL;

    _TRY_START;

    hseSrvResponse = HseFrm_Admin_GetAttr(
                                        HSE_FAST_CMAC_MIN_TAG_BIT_LEN_ATTR_ID,
                                        sizeof(hseAttrFastCmacMinTagBitLen_t),
                                        (void*)(&gsFastCmacMinTagBitLenCheck),
                                        NULL
                                    );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    if( gsFastCmacMinTagBitLenCheck != gsFastCmacMinTagBitLen )
    {
        hseSrvResponse = HseFrm_Admin_SetAttr(
                                            HSE_FAST_CMAC_MIN_TAG_BIT_LEN_ATTR_ID,
                                            sizeof(hseAttrFastCmacMinTagBitLen_t),
                                            (void*)(&gsFastCmacMinTagBitLen),
                                            NULL
                                        );
        _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    }

    /* Configure Node A */
    hseSrvResponse = HseFrm_MonoCnt_Config(TxnodecntIdx, rpBitSize);
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /* Configure Node B */
    hseSrvResponse = HseFrm_MonoCnt_Config(RxnodecntIdx, rpBitSize);
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /* Configure Node A Counter as a default value */
    hseSrvResponse = HseFrm_MonoCnt_Increment(TxnodecntIdx, 0x800000UL);
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /* Configure Node B Counter as a default value */
    hseSrvResponse = HseFrm_MonoCnt_Increment(RxnodecntIdx, 0x800000UL);
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /* Generate CMAC with Counter on Node A */
    hseSrvResponse = HseFrm_Crypto_CmacWithCounter(
                            AES_GEN_KEY,
                            HSE_AUTH_DIR_GENERATE,
                            PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                            gsFastCmacMinTagBitLen, AUTH_TAG[0],
                            TxnodecntIdx, 0x0U,
                            &volatileCnt,
                            HSE_SGT_OPTION_NONE
                        );

    /* Read Counter & check for the expected value */
    hseSrvResponse = HseFrm_MonoCnt_Read( TxnodecntIdx, &hseCounter );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /* Verify CMAC with Counter on Node B */
    hseSrvResponse = HseFrm_Crypto_CmacWithCounter(
                            AES_VER_KEY,
                            HSE_AUTH_DIR_VERIFY,
                            PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                            gsFastCmacMinTagBitLen, AUTH_TAG[0],
                            RxnodecntIdx, 0x0U,
                            &hseCounter,
                            HSE_SGT_OPTION_NONE
                        );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    _TRY_END;

    return hseSrvResponse;
}
#endif

/* HSE LIB use case requirements */
#endif

#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
