/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Key_Generate.c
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
 *  @brief This module : HseFrm_Key_Generate.c 
 */

#ifdef __cplusplus
extern "C"{
#endif



#include <HseFrm_Key_Generate.h>



#ifdef HSE_SPT_KEY_GEN

hseSrvResponse_t HseFrm_Key_Generate
(
        hseKeyHandle_t targetKeyHandle,
        hseKeyInfo_t* pKeyInfo,
        hseFrm_Key_t* pKey,
        hseFrm_KeyLen_t* pKeyLen
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;
    hseKeyGenerateSrv_t* pKeyGenSrv = &(pHseSrvDesc->hseSrv.keyGenReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_KEY_GENERATE;

    pKeyGenSrv->targetKeyHandle = targetKeyHandle;

    pKeyGenSrv->keyInfo = *(pKeyInfo);

    switch( pKeyInfo->keyType )
    {
        /* sym key  */
        case HSE_KEY_TYPE_AES:
        case HSE_KEY_TYPE_HMAC:
        {
            pKeyGenSrv->keyGenScheme = HSE_KEY_GEN_SYM_RANDOM_KEY;

            break;
        };

        /* rsa key pair */
        case HSE_KEY_TYPE_RSA_PAIR:
        {
            pKeyGenSrv->keyGenScheme = HSE_KEY_GEN_RSA_KEY_PAIR;

            /* INPUT: The length of public exponent "e". Should not be more than 16 bytes. */
            if( NULL == pKeyLen )
            {
                pKeyGenSrv->sch.rsaKey.pubExpLength = pKeyInfo->specific.pubExponentSize;
            }
            else
            {
                pKeyGenSrv->sch.rsaKey.pubExpLength = pKeyLen->keyLen[0];
            }

            /* OUTPUT: The public modulus "n".
             * It can be NULL (the modulus is not provided using this service).
             * The size of this memory area must be at least
             * the byte length of the public modulus. */
            pKeyGenSrv->sch.rsaKey.pModulus = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pKey->pKey[0]);

            /* INPUT: The public exponent "e" */
            pKeyGenSrv->sch.rsaKey.pPubExp = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pKey->pKey[1]);

            break;
        };

        /* ecc key pair */
        case HSE_KEY_TYPE_ECC_PAIR:
        {
            pKeyGenSrv->keyGenScheme = HSE_KEY_GEN_ECC_KEY_PAIR;

            pKeyGenSrv->keyInfo.specific.eccCurveId = pKeyInfo->specific.eccCurveId ;

            /* OUTPUT: Where to store the public key. If the public key is not needed at this point, pass a NULL pointer.
                The x and y coordinate of the public key will be passed concatenated one after another,
                as big-endian strings. The size of the buffer must be double the byte length of the prime n. */
            pKeyGenSrv->sch.eccKey.pPubKey = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pKey->pKey[0]);

            break;
        };

        /* HSE_KEY_GEN_CLASSIC_DH_KEY_PAIR */
        /* HSE FW 0.2.40.0 remove  Classic DH  */
        #if 0
        case HSE_KEY_TYPE_DH_PAIR:
        {
            /* not tested */
            pKeyGenSrv->keyGenScheme = HSE_KEY_GEN_CLASSIC_DH_KEY_PAIR;
            /*
            DH Key Pair Generation service.
            It computes: y = g^x mod p where:
                g is the public base
                p is the public modulus
                x is the private key
                y is the public key , result
            */

            /* input, modules, p */
            if( NULL == pKeyLen )
            {
                pKeyGenSrv->sch.classicDhKey.modulusLength = BITS_TO_BYTES(pKeyInfo->keyBitLen);
            }
            else
            {
                pKeyGenSrv->sch.classicDhKey.modulusLength = pKeyLen->keyLen[0];
            }

            pKeyGenSrv->sch.classicDhKey.pModulus = (HOST_ADDR)pKey->pKey[0];

            /* output, pub key, y */
            pKeyGenSrv->sch.classicDhKey.pPubKey = (HOST_ADDR)pKey->pKey[1];

            /* input, base, g */
            pKeyGenSrv->sch.classicDhKey.baseGLength = pKeyLen->keyLen[2];

            pKeyGenSrv->sch.classicDhKey.pBaseG = (HOST_ADDR)pKey->pKey[2];

            /* generate, priv, x, internal */

            break;
        };
        #endif
        /* TLS12_RSA_PRE_MASTER_SECRET */
        case HSE_KEY_TYPE_SHARED_SECRET:
        {
            /* not tested */

            pKeyGenSrv->keyGenScheme      = HSE_TLS12_RSA_PRE_MASTER_SECRET_GEN;
            /*48byte for version||46-byte random*/
            /*
            pKeyGenSrv->keyInfo.keyType = HSE_KEY_TYPE_SHARED_SECRET;
            pKeyGenSrv->keyInfo.keyBitLen = 384;
            pKeyGenSrv->keyInfo.keyFlags = (HSE_KF_USAGE_DERIVE | HSE_KF_ACCESS_EXPORTABLE);
            */
            if( NULL == pKeyLen )if( NULL == pKeyLen )
            {
                pKeyGenSrv->sch.rsaPreMaster.protocolVersion[0]      = (uint8_t)pKeyLen->keyLen[0];
                pKeyGenSrv->sch.rsaPreMaster.protocolVersion[1]      = (uint8_t)pKeyLen->keyLen[1];
            }
            break;
        };

        default:
        {
            /* keyGenScheme can't generate the pub key
                case HSE_KEY_TYPE_RSA_PUB:
                case HSE_KEY_TYPE_RSA_PUB_EXT:
                case HSE_KEY_TYPE_ECC_PUB:
                case HSE_KEY_TYPE_ECC_PUB_EXT:
             */
            break;
        }
    }

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}

#endif



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
