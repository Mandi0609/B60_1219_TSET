/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_KeyMgmt_GenerateKey.c
* Origin Date           :   May 30, 2023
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
*  May 30, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_KeyMgmt_GenerateKey.c 
 */

#ifdef __cplusplus
extern "C"{
#endif




#include "ToolChain_Utils.h"

#include <HseMid_KeyMgmt_ConfigKey.h>
#include <HseFrm_Key_Import.h>
#include <HseFrm_Key_Generate.h>
#include <HseMid_KeyMgmt_Utils.h>

#include "HseMid_Crypto_Cipher.h"
#include "HseMid_Crypto_Auth.h"

#include "printf.h"

#define HSEPORT_START_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

static hseKeyInfo_t gsGenerateKeyInfo ;

#define HSEPORT_STOP_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

hseSrvResponse_t HseMid_KeyMgmt_GenerateKey(
        hseKeyHandle_t keyHandle,
        hseKeyInfo_t* pKeyElemInfo,
        hseMid_GenerateKeyVal_t* pKeyVal,
        bool needErase, bool keepCounter
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    hseKeyInfo_t keyMgmtKeyInfo ;
    hseKeyInfo_t* pKeyInfo = &gsGenerateKeyInfo;

    _TRY_START;

    /* keyInfo copy to non-cacheable */
    MEMCPY( pKeyInfo , pKeyElemInfo, sizeof(hseKeyInfo_t) );

    hseSrvResponse = HseMid_KeyMgmt_EraseOrKeepKeyCounter(keyHandle, needErase,keepCounter, &(pKeyInfo->keyCounter), 1 );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseFrm_Key_Generate(keyHandle, pKeyInfo, (hseFrm_Key_t*)pKeyVal, NULL);
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    _TRY_END;

    return hseSrvResponse;
}


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
