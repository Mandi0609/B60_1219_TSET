/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseUsecase_Crypto_Aead.c
* Origin Date           :   Jun 2, 2023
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
*  Jun 2, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_Crypto_Aead.c 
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

#define AEAD_TAG            gAuthTag[0]
/*
 CCM valid Tag sizes 4, 6, 8, 10, 12, 14, 16 bytes
 GCM valid Tag sizes 4, 8, 12, 13, 14, 15, 16 bytes
 */
#define AEAD_TAG_LEN        (16u)


#define AEAD_CIPHER_ENC_KEY  (NVM_CUST_AES128_KEY_0)
#define AEAD_CIPHER_DEC_KEY  (NVM_CUST_AES128_KEY_0)

/* ivLength, the length of the IV/Nonce (in bytes)
 *  CCM valid IV sizes 7, 8, 9, 10, 11, 12, 13 bytes
 *  GCM: 1<= ivLength <= 2,  Recommended 12 bytes or greater.
 */


hseSrvResponse_t HseUsecase_Crypto_Aead(void)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseCipherScheme_t cipherSch ;

    _TRY_START;

    /* HSE_AUTH_CIPHER_MODE_CCM */
    MEMSET( ENCRPTED_TEXT , 0, ARRAY_SIZE(ENCRPTED_TEXT) );
    MEMSET( DECRPTED_TEXT , 0, ARRAY_SIZE(DECRPTED_TEXT) );
    MEMSET( AEAD_TAG , 0, ARRAY_SIZE(AEAD_TAG) );

    HseMid_Crypto_FillAeadCipherScheme
	(
        &cipherSch,
        HSE_AUTH_CIPHER_MODE_CCM,
        gIv96Len_0, gIv96_0,
        gAad128Len_0, gAad128_0,
        AEAD_TAG_LEN, AEAD_TAG
	);
											
    hseSrvResponse = HseMid_Crypto_Cipher(
                                    AEAD_CIPHER_ENC_KEY,
									&cipherSch,
                                    HSE_CIPHER_DIR_ENCRYPT,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    NULL, ENCRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_Crypto_Cipher(
                                    AEAD_CIPHER_DEC_KEY,
                                    &cipherSch,
                                    HSE_CIPHER_DIR_DECRYPT,
                                    PLAIN_TEXT_LEN, (const uint8_t*)ENCRPTED_TEXT,
                                    NULL, DECRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* HSE_AUTH_CIPHER_MODE_CCM */


    /* HSE_AUTH_CIPHER_MODE_GCM */
    MEMSET( ENCRPTED_TEXT , 0, ARRAY_SIZE(ENCRPTED_TEXT) );
    MEMSET( DECRPTED_TEXT , 0, ARRAY_SIZE(DECRPTED_TEXT) );
    MEMSET( AEAD_TAG , 0, ARRAY_SIZE(AEAD_TAG) );

    HseMid_Crypto_FillAeadCipherScheme
	(
        &cipherSch,
        HSE_AUTH_CIPHER_MODE_GCM,
        gIv96Len_0, gIv96_0,
        gAad128Len_0, gAad128_0,
        AEAD_TAG_LEN, AEAD_TAG
    );

    hseSrvResponse = HseMid_Crypto_Cipher(
                                    AEAD_CIPHER_ENC_KEY,
									&cipherSch,
                                    HSE_CIPHER_DIR_ENCRYPT,
                                    PLAIN_TEXT_LEN, (const uint8_t*)PLAIN_TEXT,
                                    NULL, ENCRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_Crypto_Cipher(
                                    AEAD_CIPHER_DEC_KEY,
                                    &cipherSch,
                                    HSE_CIPHER_DIR_DECRYPT,
                                    PLAIN_TEXT_LEN, (const uint8_t*)ENCRPTED_TEXT,
                                    NULL, DECRPTED_TEXT,
                                    NULL,
									NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* HSE_AUTH_CIPHER_MODE_GCM */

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
