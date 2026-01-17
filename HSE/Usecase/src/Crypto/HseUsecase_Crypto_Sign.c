/*******************************************************************************
* Project               :   HseLib_KeyMgmt_ImportKey
* Filename              :   HseUsecase_Crypto_Sign.c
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
 *  @brief This module : HseUsecase_Crypto_Sign.c 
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


#define RSA_GEN_KEY         (NVM_CUST_RSA2048_PAIR_KEY_0)
#define RSA_VER_KEY         (NVM_CUST_RSA2048_PAIR_KEY_0)
/*
 INPUT: The length of the salt in bytes. It must fulfill one of the
    following conditions:
    0 <= saltLength <= 62 if the key length is 128 bytes and
    SHA-512 is used as hash algorithm;
    0 <= saltLength <= hashLength otherwise, where hashLength
    denotes the output length of the chosen hash algorithm.
 */
#define RSA_SALT_LEN        (16u)


#define ECDSA_GEN_KEY       (NVM_CUST_ECC256_PAIR_KEY_0)
#define ECDSA_VER_KEY       (NVM_CUST_ECC256_PAIR_KEY_0)


#define EDDSA_GEN_KEY       (NVM_CUST_ECC256_PAIR_KEY_1)
#define EDDSA_VER_KEY       (NVM_CUST_ECC256_PAIR_KEY_1)
#define EDDSA_CONTEXT_LEN   (gRsaLabel128Len_0)
#define EDDSA_CONTEXT       (gRsaLabel128_0)

hseSrvResponse_t HseUsecase_Crypto_Sign(void)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseAuthScheme_t authSch ;

    _TRY_START;

//    /* HSE_SIGN_RSASSA_PKCS1_V15 */
//    AUTH_TAG_LEN[0] = ARRAY_SIZE(AUTH_TAG[0]);
//    AUTH_TAG_LEN[1] = ARRAY_SIZE(AUTH_TAG[1]);
//    MEMSET( AUTH_TAG[0] , 0, AUTH_TAG_LEN[0] );
//    MEMSET( AUTH_TAG[0] , 0, AUTH_TAG_LEN[1] );
//
//	HseMid_Crypto_FillSignAuthScheme
//	(
//		&authSch,
//		HSE_SIGN_RSASSA_PKCS1_V15,
//		HSE_HASH_ALGO_SHA2_256,
//		0,
//		false,
//		0, NULL
//	);
//
//    hseSrvResponse = HseMid_Crypto_Auth(
//                                    RSA_GEN_KEY,
//									&authSch,
//                                    HSE_AUTH_DIR_GENERATE,
//                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
//                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
//                                    &(AUTH_TAG_LEN[1]), AUTH_TAG[1],
//                                    NULL,
//                                    NULL
//                                  );
//    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
//
//    hseSrvResponse = HseMid_Crypto_Auth(
//                                    RSA_VER_KEY,
//                                    &authSch,
//                                    HSE_AUTH_DIR_VERIFY,
//                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
//                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
//                                    &(AUTH_TAG_LEN[1]), AUTH_TAG[1],
//                                    NULL,
//                                    NULL
//                                  );
//    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
//    /* HSE_SIGN_RSASSA_PKCS1_V15 */


    /* HSE_SIGN_RSASSA_PSS */
    AUTH_TAG_LEN[0] = ARRAY_SIZE(AUTH_TAG[0]);
    AUTH_TAG_LEN[1] = ARRAY_SIZE(AUTH_TAG[1]);
    MEMSET( AUTH_TAG[0] , 0, AUTH_TAG_LEN[0] );
    MEMSET( AUTH_TAG[1] , 0, AUTH_TAG_LEN[1] );

	HseMid_Crypto_FillSignAuthScheme
	(
		&authSch,
		HSE_SIGN_RSASSA_PSS,
		HSE_HASH_ALGO_SHA2_256,
		RSA_SALT_LEN,
		false,
		0, NULL
	);

    hseSrvResponse = HseMid_Crypto_Auth(
                                    RSA_GEN_KEY,
									&authSch,
                                    HSE_AUTH_DIR_GENERATE,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
                                    &(AUTH_TAG_LEN[1]), AUTH_TAG[1],
                                    NULL,
                                    NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_Crypto_Auth(
                                    RSA_VER_KEY,
                                    &authSch,
                                    HSE_AUTH_DIR_VERIFY,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
                                    &(AUTH_TAG_LEN[1]), AUTH_TAG[1],
                                    NULL,
                                    NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* HSE_SIGN_RSASSA_PSS */


//    /* HSE_SIGN_ECDSA */
//    AUTH_TAG_LEN[0] = ARRAY_SIZE(AUTH_TAG[0]);
//    AUTH_TAG_LEN[1] = ARRAY_SIZE(AUTH_TAG[1]);
//    MEMSET( AUTH_TAG[0] , 0, AUTH_TAG_LEN[0] );
//    MEMSET( AUTH_TAG[0] , 0, AUTH_TAG_LEN[1] );
//
//	HseMid_Crypto_FillSignAuthScheme
//	(
//		&authSch,
//		HSE_SIGN_ECDSA,
//		HSE_HASH_ALGO_SHA2_256,
//		0,
//		false,
//		0, NULL
//	);
//
//    hseSrvResponse = HseMid_Crypto_Auth(
//                                    ECDSA_GEN_KEY,
//									&authSch,
//                                    HSE_AUTH_DIR_GENERATE,
//                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
//                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
//                                    &(AUTH_TAG_LEN[1]), AUTH_TAG[1],
//                                    NULL,
//                                    NULL
//								);
//    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
//
//    hseSrvResponse = HseMid_Crypto_Auth(
//                                    ECDSA_VER_KEY,
//                                    &authSch,
//                                    HSE_AUTH_DIR_VERIFY,
//                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
//                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
//                                    &(AUTH_TAG_LEN[1]), AUTH_TAG[1],
//                                    NULL,
//                                    NULL
//								);
//    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
//    /* HSE_SIGN_ECDSA */
//
//
//    /* HSE_SIGN_EDDSA */
//    AUTH_TAG_LEN[0] = ARRAY_SIZE(AUTH_TAG[0]);
//    AUTH_TAG_LEN[1] = ARRAY_SIZE(AUTH_TAG[1]);
//    MEMSET( AUTH_TAG[0] , 0, AUTH_TAG_LEN[0] );
//    MEMSET( AUTH_TAG[0] , 0, AUTH_TAG_LEN[1] );
//
//	HseMid_Crypto_FillSignAuthScheme
//	(
//		&authSch,
//		HSE_SIGN_EDDSA,
//		HSE_HASH_ALGO_SHA2_256,
//		0,
//		false,
//		EDDSA_CONTEXT_LEN, EDDSA_CONTEXT
//	);
//
//    hseSrvResponse = HseMid_Crypto_Auth(
//                                    EDDSA_GEN_KEY,
//									&authSch,
//                                    HSE_AUTH_DIR_GENERATE,
//                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
//                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
//                                    &(AUTH_TAG_LEN[1]), AUTH_TAG[1],
//                                    NULL,
//                                    NULL
//                            	);
//    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
//
//    hseSrvResponse = HseMid_Crypto_Auth(
//                                    EDDSA_VER_KEY,
//                                    &authSch,
//                                    HSE_AUTH_DIR_VERIFY,
//                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
//                                    &(AUTH_TAG_LEN[0]), AUTH_TAG[0],
//                                    &(AUTH_TAG_LEN[1]), AUTH_TAG[1],
//                                    NULL,
//                                    NULL
//								);
//    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
//    /* HSE_SIGN_ECDSA */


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
