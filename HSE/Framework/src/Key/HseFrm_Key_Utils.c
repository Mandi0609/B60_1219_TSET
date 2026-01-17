/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Key_Utils.c
* Origin Date           :   Jun 15, 2023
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
*  Jun 15, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Key_Utils.c
 */

#ifdef __cplusplus
extern "C"{
#endif



#include <HseFrm_Key_Utils.h>



/* HSE_INVALID_KEY_HANDLE to delete more then one key */
hseSrvResponse_t HseFrm_Key_EraseSingle
(
    hseKeyHandle_t        keyHandle
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseEraseKeySrv_t *pEraseKeySrv = &pHseSrvDesc->hseSrv.eraseKeyReq;

    pHseSrvDesc->srvId = HSE_SRV_ID_ERASE_KEY;

    pEraseKeySrv->keyHandle 		= keyHandle;
    pEraseKeySrv->eraseKeyOptions	= HSE_ERASE_NOT_USED;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}

hseSrvResponse_t HseFrm_Key_EraseOnMu
(
    uint8_t        muId,
    hseEraseKeyOptions_t  eraseKeyOptions
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    uint8_t storeMuid ;

    hseEraseKeySrv_t *pEraseKeySrv = &pHseSrvDesc->hseSrv.eraseKeyReq;

    pHseSrvDesc->srvId = HSE_SRV_ID_ERASE_KEY;

    pEraseKeySrv->keyHandle 		= HSE_INVALID_KEY_HANDLE;
    pEraseKeySrv->eraseKeyOptions	= eraseKeyOptions;

    storeMuid = gHsePort_HseIf.reqParam.muId ;

    gHsePort_HseIf.reqParam.muId = muId;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    gHsePort_HseIf.reqParam.muId = storeMuid;

    return hseSrvResponse;
}


hseSrvResponse_t HseFrm_Key_GetKeyInfo
(
	hseKeyHandle_t keyHandle,
	hseKeyInfo_t* pKeyInfo
)
{
    #if defined(HSE_SPT_GET_KEY_INFO)

    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseGetKeyInfoSrv_t* pGetKeyInfoReq = &pHseSrvDesc->hseSrv.getKeyInfoReq;

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_GET_KEY_INFO;

    pGetKeyInfoReq->keyHandle = keyHandle;

    pGetKeyInfoReq->pKeyInfo = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pKeyInfo));

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;

    #else
    (void)u8MuInstance;
    (void)u8MuChannel;
    (void)keyHandle;
    (void)reqKeyInfo;
    return HSE_SRV_RSP_NOT_SUPPORTED;
    #endif
}


#ifdef HSE_SPT_KEY_VERIFY

hseSrvResponse_t HseFrm_Key_Verify
(
    hseKeyHandle_t keyHandle,
    hseKeyHandle_t cmackeyHandle,
    hseKeyVerAlgo_t keyVerAlgo,
    uint8_t tagLen, uint8_t* pTag
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseKeyVerifySrv_t* pVerifyKey = &pHseSrvDesc->hseSrv.verifyKeyReq;

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_KEY_VERIFY;

    pVerifyKey->keyHandle = keyHandle;
    pVerifyKey->cmackeyHandle = cmackeyHandle;
    pVerifyKey->keyVerAlgo = keyVerAlgo;

    pVerifyKey->tagLen     = (uint8_t)tagLen;
    pVerifyKey->pTag       = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pTag);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}

#endif

void HseFrm_Key_SetKeyLen
(
	hseKeyInfo_t* pKeyInfo,
	uint16_t keyLen[],
	hseKeyFormat_t* pKeyFormat
)
{
    keyLen[0] = 0 ;
    keyLen[1] = 0 ;
    keyLen[2] = 0 ;

    switch( pKeyInfo->keyType )
    {
        /* sym key import without encrypted or authenticated  */
        case HSE_KEY_TYPE_AES:
        case HSE_KEY_TYPE_HMAC:
        {
            /* The symmetric key (e.g AES, HMAC) */
            if( NULL != &keyLen[2])
            {
                keyLen[2] = BITS_TO_BYTES(pKeyInfo->keyBitLen) ;
            }
            break;
        };

        /* rsa key */
        case HSE_KEY_TYPE_RSA_PUB:
        case HSE_KEY_TYPE_RSA_PUB_EXT:
        {
            /* RSA modulus n (big-endian). */
            if( NULL != &keyLen[0])
            {
                keyLen[0] = BITS_TO_BYTES(pKeyInfo->keyBitLen);
            }

            /* RSA public exponent e (big-endian). */
            if( NULL != &keyLen[1])
            {
                keyLen[1] = pKeyInfo->specific.pubExponentSize;
            }

            break;
        };
        case HSE_KEY_TYPE_RSA_PAIR:
        {
            /* RSA modulus n (big-endian). */
            if( NULL != &keyLen[0])
            {
                keyLen[0] = BITS_TO_BYTES(pKeyInfo->keyBitLen);
            }

            /* RSA public exponent e (big-endian). */
            if( NULL != &keyLen[1])
            {
                keyLen[1] = pKeyInfo->specific.pubExponentSize;
            }

            /* RSA private exponent d (big-endian). */
            if( NULL != &keyLen[2])
            {
                keyLen[2] = BITS_TO_BYTES(pKeyInfo->keyBitLen);
            }
            break;
        }

        /* ecc key */
        case HSE_KEY_TYPE_ECC_PUB:
        case HSE_KEY_TYPE_ECC_PUB_EXT:
        {
            if( NULL == pKeyFormat )
            {
                break;
            }
            /*
                ECC depends on the key format
                Weierstrass curve keys:
                    raw format: X || Y, in big endian; keyLen[0] must be 2 * #HSE_BYTES_TO_BITS(keyBitLength)
                    uncompressed format: 0x04 || X || Y, in big endian; keyLen[0] must be 1 + 2 * #HSE_BYTES_TO_BITS(keyBitLength)
                    compressed format: 0x02 / x03 || X,  in big endian; keyLen[0] must be 1 + #HSE_BYTES_TO_BITS(keyBitLength)
                Twisted Edwards curve keys:
                    raw format: point Y with the sign bit of X, in big endian; keyLen[0] must be #HSE_BYTES_TO_BITS(keyBitLength)
                Montgomery curve keys:
                    raw format: the X coordinate, in big endian; keyLen[0] must be #HSE_BYTES_TO_BITS(keyBitLength)
            */
            if( NULL != &keyLen[0] )
            {
                keyLen[0] = HseFrm_Key_CalcEccPubLen( pKeyInfo->specific.eccCurveId, pKeyFormat->eccKeyFormat, pKeyInfo->keyBitLen );
            }

            break;
        };
        case HSE_KEY_TYPE_ECC_PAIR:
        {
            if( NULL == pKeyFormat )
            {
                break;
            }

            if( NULL != &keyLen[0] )
            {
                keyLen[0] = HseFrm_Key_CalcEccPubLen( pKeyInfo->specific.eccCurveId, pKeyFormat->eccKeyFormat, pKeyInfo->keyBitLen );
            }
            /* ECC/ED25519 private scalar (big-endian) */
            if( NULL != &keyLen[2] )
            {
                keyLen[2] = BITS_TO_BYTES(pKeyInfo->keyBitLen);
            }

            break;
        }
        /* remove DH key support in HSE FW 0.2.40.0 */
#if 0
        case HSE_KEY_TYPE_DH_PAIR:
        case HSE_KEY_TYPE_DH_PUB:
        {
            /* modulus  p */


            /* base * secret integer , Ta */


            /* secret integer, a */


            break;
        };
#endif
    }
}


uint16_t HseFrm_Key_CalcEccPubLen
(
	hseEccCurveId_t eccCurveId,
	hseEccKeyFormat_t eccKeyFormat,
	uint16_t keyBitLen
)
{
    uint16_t pubLen = BITS_TO_BYTES(keyBitLen);

	/* Set the public key length for x & y if curve not ED25519 */
	if( (HSE_EC_25519_ED25519 != eccCurveId) &&
		(HSE_EC_25519_CURVE25519 != eccCurveId) &&
		(HSE_EC_448_ED448 != eccCurveId)&&
		(HSE_EC_448_CURVE448 != eccCurveId)
	)
	{
		if(HSE_KEY_FORMAT_ECC_PUB_RAW == eccKeyFormat)
		{
			pubLen = 2 * BITS_TO_BYTES(keyBitLen);
		}
		else if(HSE_KEY_FORMAT_ECC_PUB_COMPRESSED == eccKeyFormat)
		{
			pubLen = BITS_TO_BYTES(keyBitLen) + 1;
		}
		else
		{
			pubLen = 2 * BITS_TO_BYTES(keyBitLen) + 1;
		}
	}

	return pubLen;
}


hseSrvResponse_t HseFrm_Key_LoadEccCurve
(
    hseEccCurveId_t eccCurveId,
    hseKeyBits_t nBitLength,
    hseKeyBits_t pBitLength,
    const uint8_t* pA,
    const uint8_t* pB,
    const uint8_t* pG,
    const uint8_t* pN,
    const uint8_t* pP
)
{
#ifdef HSE_SPT_ECC_USER_CURVES

    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseLoadEccCurveSrv_t* pLoadCurveSrv = &pHseSrvDesc->hseSrv.loadEccCurveReq;

    pHseSrvDesc->srvId = HSE_SRV_ID_LOAD_ECC_CURVE;

    pLoadCurveSrv->eccCurveId = eccCurveId;
    pLoadCurveSrv->nBitLen = nBitLength;
    pLoadCurveSrv->pBitLen = pBitLength;
    pLoadCurveSrv->pA = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pA);
    pLoadCurveSrv->pB = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pB);
    pLoadCurveSrv->pG = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pG);
    pLoadCurveSrv->pN = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pN);
    pLoadCurveSrv->pP = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pP);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;

#else
    (void)eccCurveId;
    (void)nBitLength;
    (void)pBitLength;
    (void)pA;
    (void)pB;
    (void)pG;
    (void)pN;
    (void)pP;
    return HSE_SRV_RSP_NOT_SUPPORTED;
#endif
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
