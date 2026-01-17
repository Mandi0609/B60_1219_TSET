/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_KeyMgmt_ConfigKey.c
* Origin Date           :   Mar 14, 2023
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
*  Mar 14, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_KeyMgmt_ConfigKey.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include <HseMid_KeyMgmt_ConfigKey.h>
#include <HseMid_KeyMgmt_ImportKey.h>
#include <HseMid_KeyMgmt_GenerateKey.h>
#include <HseMid_KeyMgmt_Utils.h>

#include "HseMid_Crypto_Cipher.h"
#include "HseMid_Crypto_Auth.h"

#include "printf.h"


hseSrvResponse_t HseMid_KeyMgmt_ConfigKeyList(
        const hseMid_ConfigKeyElem_t* pKeyList,
        uint32_t keyListSize,
        bool needErase,
        bool keepCounter
        )
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    hseMid_ConfigKeyElem_t* pKeyListElem ;

    uint32_t i;

    for( i = 0 ; i < keyListSize ; i++ )
    {
        pKeyListElem = (hseMid_ConfigKeyElem_t*)(&pKeyList[i]);

        switch( pKeyListElem->op )
        {
            case IMPORT_KEY:
            {
                hseSrvResponse = HseMid_KeyMgmt_ImportKey(
                        pKeyListElem->keyHandle,
                        &(pKeyListElem->keyInfo),
                        &(pKeyListElem->key.import.val),
                        &(pKeyListElem->key.import.format),
                        (pKeyListElem->key.import.pCipher),
                        (pKeyListElem->key.import.pAuth),
                        needErase, keepCounter);
                _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

                break;
            };
            case GENERATE_KEY:
            {
                hseSrvResponse = HseMid_KeyMgmt_GenerateKey(
                        pKeyListElem->keyHandle,
                        &(pKeyListElem->keyInfo),
                        &(pKeyListElem->key.generate.val),
                        needErase, keepCounter);
                _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

                break;
            };

            default:
            {
                break;
            }
        }

        if( HSE_SRV_RSP_OK != hseSrvResponse )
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
