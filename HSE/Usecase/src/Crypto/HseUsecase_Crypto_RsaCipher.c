/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseUsecase_Crypto_RsaCipher.c
* Origin Date           :   May 31, 2023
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
*  May 31, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_Crypto_RsaCipher.c 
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

#define ENCRPTED_TEXT       gKeyVal[0]
#define ENCRPTED_TEXT_LEN   gKeyValLen[0]

#define DECRPTED_TEXT       gKeyVal[1]
#define DECRPTED_TEXT_LEN   gKeyValLen[1]

#define RSA_CIPHER_ENC_KEY  (NVM_CUST_RSA2048_PAIR_KEY_0)
#define RSA_CIPHER_DEC_KEY  (NVM_CUST_RSA2048_PAIR_KEY_0)

/*
    The length of the ciphertext should be
    HSE_BITS_TO_BYTES(keyBitLen) .

    The length of the plaintext (in bytes):

    For RSAES NO PADDING, the Input Length
    must be less than or equal to HSE_BITS_TO_BYTES(keyBitLen),
    and pInput is considered a big-endian integer.

    For RSAES-PKCS1-v1_5, the Input Length
    shall not be greater than HSE_BITS_TO_BYTES(keyBitLen) -11 bytes.

    For RSAES-OAEP, Input Length shall not be
    greater than HSE_BITS_TO_BYTES(keyBitLen) - 2 * hashLen - 2 bytes.
*/

hseSrvResponse_t HseUsecase_Crypto_RsaCipher(void)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseCipherScheme_t cipherSch ;

    _TRY_START;

    /* HSE_RSA_ALGO_NO_PADDING */
    MEMSET( ENCRPTED_TEXT , 0, ARRAY_SIZE(ENCRPTED_TEXT) );
    MEMSET( DECRPTED_TEXT , 0, ARRAY_SIZE(DECRPTED_TEXT) );

    ENCRPTED_TEXT_LEN = ARRAY_SIZE(ENCRPTED_TEXT);

	HseMid_Crypto_FillRsaCipherScheme
	(
		&cipherSch,
		HSE_RSA_ALGO_NO_PADDING,
		HSE_HASH_ALGO_NULL,
		0, NULL
	);

    hseSrvResponse = HseMid_Crypto_Cipher(
                                    RSA_CIPHER_ENC_KEY,
									&cipherSch,
                                    HSE_CIPHER_DIR_ENCRYPT,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    (uint32_t*)(&(ENCRPTED_TEXT_LEN)), ENCRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /**< @brief The input will be treated as an unsigned integer and perform a modular exponentiation of the input  */
    /* The decrypted RSA data will be output to the end of the output space */
    DECRPTED_TEXT_LEN = ARRAY_SIZE(DECRPTED_TEXT);
    hseSrvResponse = HseMid_Crypto_Cipher(
                                    RSA_CIPHER_DEC_KEY,
                                    &cipherSch,
                                    HSE_CIPHER_DIR_DECRYPT,
                                    ENCRPTED_TEXT_LEN, (const uint8_t*)ENCRPTED_TEXT,
                                    (uint32_t*)(&(DECRPTED_TEXT_LEN)), DECRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /* The decrypted RSA data will be output to the end of the output space,
       so when compare the decrypt result should start at DECRPTED_TEXT[DECRPTED_TEXT_LEN-PLAIN_TEXT_LEN] */
    _THROW_DIFF( 0 , MEMCMP( &DECRPTED_TEXT[DECRPTED_TEXT_LEN-PLAIN_TEXT_LEN] , PLAIN_TEXT , PLAIN_TEXT_LEN ) );

    /* HSE_RSA_ALGO_NO_PADDING */


    /* HSE_RSA_ALGO_RSAES_PKCS1_V15 */
    MEMSET( ENCRPTED_TEXT , 0, ARRAY_SIZE(ENCRPTED_TEXT) );
    MEMSET( DECRPTED_TEXT , 0, ARRAY_SIZE(DECRPTED_TEXT) );

    ENCRPTED_TEXT_LEN = ARRAY_SIZE(ENCRPTED_TEXT);

    HseMid_Crypto_FillRsaCipherScheme
	(
        &cipherSch,
        HSE_RSA_ALGO_RSAES_PKCS1_V15,
        HSE_HASH_ALGO_NULL,
        0, NULL
	);

    hseSrvResponse = HseMid_Crypto_Cipher(
                                    RSA_CIPHER_ENC_KEY,
									&cipherSch,
                                    HSE_CIPHER_DIR_ENCRYPT,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    (uint32_t*)(&(ENCRPTED_TEXT_LEN)), ENCRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    DECRPTED_TEXT_LEN = ARRAY_SIZE(DECRPTED_TEXT);
    hseSrvResponse = HseMid_Crypto_Cipher(
                                    RSA_CIPHER_DEC_KEY,
                                    &cipherSch,
                                    HSE_CIPHER_DIR_DECRYPT,
                                    ENCRPTED_TEXT_LEN, (const uint8_t*)ENCRPTED_TEXT,
                                    (uint32_t*)(&(DECRPTED_TEXT_LEN)), DECRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* HSE_RSA_ALGO_RSAES_PKCS1_V15 */


    /* HSE_RSA_ALGO_RSAES_OAEP */
    MEMSET( ENCRPTED_TEXT , 0, ARRAY_SIZE(ENCRPTED_TEXT) );
    MEMSET( DECRPTED_TEXT , 0, ARRAY_SIZE(DECRPTED_TEXT) );

    ENCRPTED_TEXT_LEN = ARRAY_SIZE(ENCRPTED_TEXT);

	HseMid_Crypto_FillRsaCipherScheme
	(
		&cipherSch,
		HSE_RSA_ALGO_RSAES_OAEP,
		HSE_HASH_ALGO_SHA2_256,
		gRsaLabel128Len_0, gRsaLabel128_0
	);

    hseSrvResponse = HseMid_Crypto_Cipher(
                                    RSA_CIPHER_ENC_KEY,
									&cipherSch,
                                    HSE_CIPHER_DIR_ENCRYPT,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    (uint32_t*)(&(ENCRPTED_TEXT_LEN)), ENCRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    DECRPTED_TEXT_LEN = ARRAY_SIZE(DECRPTED_TEXT);
    hseSrvResponse = HseMid_Crypto_Cipher(
                                    RSA_CIPHER_DEC_KEY,
                                    &cipherSch,
                                    HSE_CIPHER_DIR_DECRYPT,
                                    ENCRPTED_TEXT_LEN, (const uint8_t*)ENCRPTED_TEXT,
                                    (uint32_t*)(&(DECRPTED_TEXT_LEN)), DECRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* HSE_RSA_ALGO_RSAES_OAEP */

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
