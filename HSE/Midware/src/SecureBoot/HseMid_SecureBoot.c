/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_SecureBoot.c
* Origin Date           :   Apr 11, 2023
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
*  Apr 11, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_SecureBoot.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include <HseFrm_Admin_Attr.h>
#include <HseFrm_Crypto_Mac.h>
#include <HseFrm_Crypto_SymCipher.h>
#include "ToolChain_Utils.h"

#include <HseFrm_Key_Common.h>
#include <HseFrm_Key_Utils.h>
#include <HseMid_KeyMgmt_ExportKey.h>
#include "HseMid_KeyMgmt_Utils.h"


#include "HseMid_SecureBoot.h"

#include "printf.h"

/***************************************************/
/* generate auth tag of SMR region,
   formal mass production programs usually require
   external processing to generate auth tags  */

/* update auth tag of SMR region  */
/***************************************************/
#define HSEPORT_START_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

static hseSmrEntry_t    gsHseSmrEntry ;

#define HSEPORT_STOP_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

hseSrvResponse_t HseMid_SecureBoot_GetAuthTagSizeFromKeyHandle( hseKeyHandle_t keyHandle,
        uint32_t* pAuthTagSize_0, uint32_t* pAuthTagSize_1 )
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    hseKeyInfo_t tmpKeyInfo ;
    hseKeyInfo_t* pKeyInfo = &tmpKeyInfo ;

    *pAuthTagSize_0 = 0;
    *pAuthTagSize_1 = 0;


    hseSrvResponse = HseMid_KeyMgmt_GetKeyInfo(keyHandle, pKeyInfo) ;

    switch( pKeyInfo->keyType )
    {
        /* sym key */
        case HSE_KEY_TYPE_AES:
        case HSE_KEY_TYPE_HMAC:
        {
            *pAuthTagSize_0 = BITS_TO_BYTES(pKeyInfo->keyBitLen) ;
            break;
        };

        /* rsa key */
        case HSE_KEY_TYPE_RSA_PAIR:
        case HSE_KEY_TYPE_RSA_PUB:
        case HSE_KEY_TYPE_RSA_PUB_EXT:
        {
            *pAuthTagSize_0 = BITS_TO_BYTES(pKeyInfo->keyBitLen) ;
            break;
        };

        /* ecc key */
        case HSE_KEY_TYPE_ECC_PAIR:
        case HSE_KEY_TYPE_ECC_PUB:
        case HSE_KEY_TYPE_ECC_PUB_EXT:
        {
            *pAuthTagSize_0 = BITS_TO_BYTES(pKeyInfo->keyBitLen) ;
            *pAuthTagSize_1 = BITS_TO_BYTES(pKeyInfo->keyBitLen) ;
            break;
        };

    }

    return hseSrvResponse;
}

void HseMid_SecureBoot_FormatSmrEntry( hseSmrEntry_t* pSmrEntry, const hseMid_SmrEntryElem_t* pSmrEntryElem )
{
    MEMSET(pSmrEntry, 0, sizeof(hseSmrEntry_t));

    pSmrEntry->pSmrSrc			=            	pSmrEntryElem->pSmrSrc ;
    pSmrEntry->smrSize 			=            	pSmrEntryElem->smrSize ;
    pSmrEntry->pSmrDest 		= (HOST_ADDR)	pSmrEntryElem->pSmrDest ;
    pSmrEntry->configFlags 		= 				pSmrEntryElem->configFlags ;
    pSmrEntry->checkPeriod 		= 				pSmrEntryElem->checkPeriod ;
    pSmrEntry->authKeyHandle 	= 				pSmrEntryElem->authKeyHandle ;
    pSmrEntry->authScheme 		= 				pSmrEntryElem->authScheme ;
    pSmrEntry->pInstAuthTag[0] 	= (uint32_t)	pSmrEntryElem->pInstAuthTag[0] ;
    pSmrEntry->pInstAuthTag[1] 	= (uint32_t)	pSmrEntryElem->pInstAuthTag[1] ;

    #if defined(HSE_SPT_SMR_DECRYPT)
    pSmrEntry->smrDecrypt 		= 				pSmrEntryElem->smrDecrypt ;
    #endif

    pSmrEntry->versionOffset    =               pSmrEntryElem->versionOffset ;
}

/* Install SMR list */
hseSrvResponse_t HseMid_SecureBoot_InstallSmrList( const hseMid_SmrEntryElem_t* pSmrEntryList , const uint32_t smrElemSize, const uint32_t smrOtaOffset)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    uint32_t authTagSize_0 = 0;
    uint32_t authTagSize_1 = 0;
    hseMid_SmrEntryElem_t* pSmrEntryElem  ;
    uint32_t i;
    hseSmrVerificationOptions_t smrVeropt;

    for( i = 0 ; i < smrElemSize ; i++ )
    {
        pSmrEntryElem = (hseMid_SmrEntryElem_t*)(&pSmrEntryList[i]) ;

        hseSrvResponse = HseMid_SecureBoot_GetAuthTagSizeFromKeyHandle(
                pSmrEntryElem->authKeyHandle, &authTagSize_0, &authTagSize_1 );

        HseMid_SecureBoot_FormatSmrEntry(&gsHseSmrEntry, pSmrEntryElem);

        /* Install SMR entry list */
        hseSrvResponse = HseFrm_SecureBoot_InstallSmrEntry(
                                (const uint8_t)         ( pSmrEntryElem->smrIndex ),
                                (const hseSmrEntry_t*)  ( &gsHseSmrEntry ),
                                (const uint8_t*)        ( ( true == pSmrEntryElem->isSmrSrcSwap ) ? (pSmrEntryElem->pSmrSrc + smrOtaOffset) : (pSmrEntryElem->pSmrSrc) ) ,
                                (const uint32_t)        ( pSmrEntryElem->smrSize ),
                                (const uint8_t*)        ( pSmrEntryElem->pInstAuthTag[0] + smrOtaOffset ),
                                (const uint8_t*)        ( pSmrEntryElem->pInstAuthTag[1] + smrOtaOffset ),
                                (const uint32_t)        ( authTagSize_0 ),
                                (const uint32_t)        ( authTagSize_1 )
                            );
        if( HSE_SRV_RSP_OK != hseSrvResponse )
        {
            break;
        }

        smrVeropt = ( 0 == pSmrEntryElem->versionOffset ) ? HSE_SMR_VERIFICATION_OPTION_NONE : HSE_SMR_VERIFICATION_OPTION_PASSIVE_MEM ;
        /* verify SMR installation */
        /* HSE FW version 0.2.1.0(K344) , 0.2.6.0(K312)
         * add new feature "HSE_SMR_VERIFICATION_OPTION_PASSIVE_MEM",
         * with this option SMR verify service can internally add the offset
         * 0x00200000u/0x00100000u.
         * The SMR can always config the protect region on active side,
         * update flash on the passive and do SMR verify to ensure
         * the auth tag and SMR configuration is correct before do swapping
         */

        HseFrm_SecureBoot_VerifySmrEntry( pSmrEntryElem->smrIndex , smrVeropt );

    }
    return hseSrvResponse;
}

/* Install CR entry */

/* config secure boot table */
hseSrvResponse_t HseMid_SecureBoot_ConfigTable( const hseMid_SecureBootTable_t* pTable )
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;


    switch (pTable->type)
    {
        case ADVANCED:
        {
            _TRY_START;

            /* Install SMR list */
            hseSrvResponse = HseMid_SecureBoot_InstallSmrList( pTable->pSmrEntryList, pTable->smrEntryListSize, pTable->smrOtaOffset );
            _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

            /* Install CR entry */
            /* This address must lie within one of the verified SMR.
               so the pPassReset must in the range of [ pSmrSrc , pSmrSrc + smrSize ] */
            hseSrvResponse = HseFrm_SecureBoot_InstallCoreResetEntry( 0, pTable->pCrEntry );
            _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

            _TRY_END;
            break;
        }
            ;
        case SHE:
        {

            break;
        }
            ;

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
