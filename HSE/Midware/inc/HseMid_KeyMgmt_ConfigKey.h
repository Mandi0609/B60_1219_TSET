/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_KeyMgmt_ConfigKey.h
* Origin Date           :   Mar 14, 2023
* Version               :   X.X.X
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
*************** INTERFACE CHANGE LIST ****************************************/
/*************** HEADER REVISION LOG *****************************************
*      Date          Version     Author         Description 
*  Mar 14, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_KeyMgmt_ConfigKey.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef MIDWARE_INC_HSEMID_KEYMGMT_CONFIGKEY_H_
#define MIDWARE_INC_HSEMID_KEYMGMT_CONFIGKEY_H_

#ifdef __cplusplus
extern "C"{
#endif
#include <HseFrm_Key_Common.h>
#include <HseMid_KeyMgmt_ImportKey.h>
#include <HseMid_KeyMgmt_GenerateKey.h>

typedef enum
{
    IMPORT_KEY = 1,
    GENERATE_KEY = 2,
}hseMid_KeyElemType_t;



typedef struct
{
    hseMid_ImportKeyVal_t   keyVal;

    hseFrm_KeyCipher_t *pCipher;

    hseFrm_KeyAuth_t *pAuth;
}hseMid_ConfigImportKey_t;

typedef struct
{
    hseMid_GenerateKeyVal_t   keyVal;
}hseMid_ConfigGenerateKey_t;

/*
 * hseImportKeySrv_t :
 *
 * targetKeyHandle,
 *
 * pKeyInfo(keyFlags,keyBitLen,keyCounter,smrFlags,specific)
 *
 * pKey[3]
 *
 * keyLen[3]
 *
 * pKeyCipherParams -> (cipher (cipherKeyHandle,cipherScheme) )
 *
 * pKeyAuthParams -> (keyContainer (keyContainerLen, pKeyContainer, authKeyHandle, authScheme, authLen, pAuth ))
 *
 * keyFormat
 *
 * */
typedef struct
{
    hseMid_KeyElemType_t op;

    hseKeyHandle_t keyHandle;

    hseKeyInfo_t keyInfo;

    union
    {
        struct
        {
            hseMid_ImportKeyVal_t val;
            hseKeyFormat_t format;
            hseFrm_KeyCipher_t *pCipher;
            hseFrm_KeyAuth_t *pAuth;
        }import;
        struct
        {
            hseMid_GenerateKeyVal_t val;
        }generate;
    }key;
}hseMid_ConfigKeyElem_t ;


hseSrvResponse_t HseMid_KeyMgmt_ConfigKeyList(
        const hseMid_ConfigKeyElem_t* pKeyList,
        uint32_t keyListSize,
        bool needErase,
        bool keepCounter
        );



#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_KEYMGMT_CONFIGKEY_H_ */
/** @} */
