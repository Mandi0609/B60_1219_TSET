/*******************************************************************************
* Project               :   HseLib_KeyMgmt_ImportKey
* Filename              :   HseUsecase_Crypto_Aes.c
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
 *  @brief This module : HseUsecase_Crypto_Aes.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include "HseUsecase_Common.h"

/* HSE LIB use case requirements */
#if defined (USECASE_INC_HSEUSECASE_GLOBALVAR_H_)       && \
    defined (CONFIG_INC_HSECFG_KEYLIST_TEMPLATE_H_)     && \
    defined (CONFIG_INC_HSECFG_KEYVAL_TEMPLATE_H_)


#define PLAIN_TEXT          gPlainText128_0
#define PLAIN_TEXT_LEN      gPlainText128Len_0

#define ENCRPTED_TEXT       gKeyVal[0]
#define ENCRPTED_TEXT_LEN   gKeyValLen[0]

#define DECRPTED_TEXT       gKeyVal[1]
#define DECRPTED_TEXT_LEN   gKeyValLen[1]


#define AES_CIPHER_ENC_KEY  (NVM_CUST_AES128_KEY_0)
#define AES_CIPHER_DEC_KEY  (NVM_CUST_AES128_KEY_0)

/*
    Symmetric Cipher service:
    To perform encryption/decryption with a block cipher in ECB or CBC mode, the length of the input must
    be an exact multiple of the block size. For all AES variants it is 16 bytes (128 bits). If the input plaintext
    is not an exact multiple of block size, it must be padded by application (by adding a padding string). For
    other modes, such as counter mode (CTR) or OFB or CFB, padding is not required. In these cases, the
    ciphertext is always the same length as the plaintext. If the plaintext is always an exact multiple of the
    block length, padding can be avoided.
 */

/*
    inputLength:
    For ECB,CBC & CFB cipher block modes, must be a multiple of
    block length. Cannot be zero.
    AES block lengths: 16
 */

hseSrvResponse_t HseUsecase_Crypto_Aes(void)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseCipherScheme_t cipherSch ;

    _TRY_START;

    /* HSE_CIPHER_BLOCK_MODE_CBC */
    MEMSET( ENCRPTED_TEXT , 0, ARRAY_SIZE(ENCRPTED_TEXT) );
    MEMSET( DECRPTED_TEXT , 0, ARRAY_SIZE(DECRPTED_TEXT) );

    HseMid_Crypto_FillSymCipherScheme
	(
        &cipherSch,
        HSE_CIPHER_ALGO_AES,
        HSE_CIPHER_BLOCK_MODE_CBC,
        gIv128Len_0, gIv128_0
    );

    hseSrvResponse = HseMid_Crypto_Cipher(
                                    AES_CIPHER_ENC_KEY,
									&cipherSch,
                                    HSE_CIPHER_DIR_ENCRYPT,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    NULL, ENCRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_Crypto_Cipher(
                                    AES_CIPHER_DEC_KEY,
                                    &cipherSch,
                                    HSE_CIPHER_DIR_DECRYPT,
                                    PLAIN_TEXT_LEN, (const uint8_t*)ENCRPTED_TEXT,
                                    NULL, DECRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* HSE_CIPHER_BLOCK_MODE_CBC */


    /* HSE_CIPHER_BLOCK_MODE_CTR */
    MEMSET( ENCRPTED_TEXT , 0, ARRAY_SIZE(ENCRPTED_TEXT) );
    MEMSET( DECRPTED_TEXT , 0, ARRAY_SIZE(DECRPTED_TEXT) );

    HseMid_Crypto_FillSymCipherScheme
	(
        &cipherSch,
        HSE_CIPHER_ALGO_AES,
        HSE_CIPHER_BLOCK_MODE_CTR,
        gIv128Len_0, gIv128_0
    );

    hseSrvResponse = HseMid_Crypto_Cipher(
                                    AES_CIPHER_ENC_KEY,
									&cipherSch,
                                    HSE_CIPHER_DIR_ENCRYPT,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    NULL, ENCRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_Crypto_Cipher(
                                    AES_CIPHER_DEC_KEY,
                                    &cipherSch,
                                    HSE_CIPHER_DIR_DECRYPT,
                                    PLAIN_TEXT_LEN, (const uint8_t*)ENCRPTED_TEXT,
                                    NULL, DECRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* HSE_CIPHER_BLOCK_MODE_CTR */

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
