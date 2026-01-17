/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_KeyMgmt_Utils.c
* Origin Date           :   Mar 16, 2023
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
*  Mar 16, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_KeyMgmt_Utils.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include <HseFrm_Crypto_Hash.h>
#include <HsePort_Mu.h>
#include "ToolChain_Utils.h"

#include <HseFrm_Key_Utils.h>

#include "HseMid_KeyMgmt_Utils.h"


#define HSEPORT_START_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

static hseKeyInfo_t gsKeyMgmtKeyInfo ;

#define HSEPORT_STOP_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"


uint32_t HseMid_KeyMgmt_EraseOrKeepKeyCounter(hseKeyHandle_t keyHandle,  bool needErase, bool keepCounter,
        uint32_t* pKeyCounter, uint32_t increase)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    hseKeyInfo_t* pKeyInfo = &gsKeyMgmtKeyInfo ;

    hseSrvResponse = HseFrm_Key_GetKeyInfo(keyHandle, pKeyInfo) ;

    if( true == needErase )
    {
        if( HSE_SRV_RSP_KEY_EMPTY != hseSrvResponse )
        {
            hseSrvResponse = HseFrm_Key_EraseSingle(keyHandle);

        }
        else
        {
            /* empty key */
            hseSrvResponse = HSE_SRV_RSP_OK;
        }

        *pKeyCounter = 0 ;
    }
    else
    {
        /* not erase,  keep counter, not empty   */
        if( ( true == keepCounter ) && ( HSE_SRV_RSP_KEY_EMPTY != hseSrvResponse ) )
        {
            *pKeyCounter = pKeyInfo->keyCounter + increase ;
        }
        else if( HSE_SRV_RSP_KEY_EMPTY == hseSrvResponse )
        {
            hseSrvResponse = HSE_SRV_RSP_OK;
            *pKeyCounter = 0 ;
        }
    }

    return hseSrvResponse;
}

bool HseMid_KeyMgmt_CheckKeyFlags
(
        hseKeyHandle_t targetKeyHandle,
        hseKeyFlags_t keyFlags,
        hseKeyFlags_t keyFlagsNotSet,
        hseKeyInfo_t* pKeyInfo
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    if( NULL == pKeyInfo )
    {
        pKeyInfo = &gsKeyMgmtKeyInfo ;
    }

    hseSrvResponse = HseMid_KeyMgmt_GetKeyInfo(targetKeyHandle, pKeyInfo) ;
    if(
            ( HSE_SRV_RSP_OK != hseSrvResponse) ||
            ( false == ( keyFlags & pKeyInfo->keyFlags ) ) ||
            ( true  == ( keyFlagsNotSet & pKeyInfo->keyFlags ) )
      )
    {
        return false;
    }

    return true;
}

hseSrvResponse_t HseMid_KeyMgmt_GetKeyBitLen(hseKeyHandle_t keyHandle, uint16_t* pKeyBitLen, hseKeyInfo_t* pKeyInfo)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvResponse = HseMid_KeyMgmt_GetKeyInfo(keyHandle, pKeyInfo) ;

    *pKeyBitLen = pKeyInfo->keyBitLen;

    return hseSrvResponse;
}

hseSrvResponse_t HseMid_KeyMgmt_GetKeyInfo(hseKeyHandle_t keyHandle, hseKeyInfo_t* pKeyInfo)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvResponse = HseFrm_Key_GetKeyInfo(keyHandle, &gsKeyMgmtKeyInfo) ;

    if( NULL != pKeyInfo )
    {
        MEMCPY( pKeyInfo , &gsKeyMgmtKeyInfo , sizeof(hseKeyInfo_t) );
    }

    return hseSrvResponse;
}


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
