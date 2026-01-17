/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_Crypto_Utils.c
* Origin Date           :   Jun 20, 2023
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
*  Jun 20, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_Crypto_Utils.c 
 */

#ifdef __cplusplus
extern "C"{
#endif



#include "HseMid_Crypto_Utils.h"


uint16_t HseMid_Crypto_GetHashOutLenByAlgo( hseHashAlgo_t hseHashAlgo )
{
    uint16_t hash_len = 0;

    switch (hseHashAlgo)
    {
        case HSE_HASH_ALGO_SHA_1:
        {
            hash_len = 20;
            break;
        }
        case HSE_HASH_ALGO_SHA2_224:
        {
            hash_len = 28;
            break;
        }
        case HSE_HASH_ALGO_SHA2_256:
        {
            hash_len = 32;
            break;
        }
        case HSE_HASH_ALGO_SHA2_384:
        {
            hash_len = 48;
            break;
        }
        case HSE_HASH_ALGO_SHA2_512:
        {
            hash_len = 64;
            break;
        }
        default:
        {
            break;
        }
    }

    return hash_len;
}

hseSrvResponse_t HseMid_Cipher_CheckRsaCipherEncryptInputLen
(
        hseRsaAlgo_t rsaAlgo,
        uint16_t keyBitLen,
        uint16_t hashLen,
        uint32_t inputLength
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    uint32_t keyByteLen = BITS_TO_BYTES(keyBitLen);

    switch( rsaAlgo )
    {
        case HSE_RSA_ALGO_NO_PADDING:
        {
            if( inputLength <= keyByteLen )
            {
                hseSrvResponse = HSE_SRV_RSP_OK ;
            }
            break;
        }
        case HSE_RSA_ALGO_RSAES_PKCS1_V15:
        {
            if( inputLength <= keyByteLen - 11 )
            {
                hseSrvResponse = HSE_SRV_RSP_OK ;
            }
            break;
        }
        case HSE_RSA_ALGO_RSAES_OAEP:
        {
            if( inputLength <= keyByteLen - 2 * hashLen - 2 )
            {
                hseSrvResponse = HSE_SRV_RSP_OK ;
            }
            break;
        }
        default:
        {
            break;
        }
    }

    return hseSrvResponse;
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
