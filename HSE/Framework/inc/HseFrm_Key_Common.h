/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Key_Common.h
* Origin Date           :   Jun 16, 2023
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
*  Jun 16, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Key_Common.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef FRAMEWORK_INC_HSEFRM_KEY_COMMON_H_
#define FRAMEWORK_INC_HSEFRM_KEY_COMMON_H_

#ifdef __cplusplus
extern "C"{
#endif


#include "HseFrm_Common.h"
#include "HseFrm_Key_Utils.h"


typedef struct {
    uint8_t *pKey0;
    uint16_t keyLen0;
    uint8_t *pKey1;
    uint16_t keyLen1;
    uint8_t *pKey2;
    uint16_t keyLen2;
} hseFrmKeyValue_t ;

typedef struct {
    hseKeyHandle_t keyHandle;
    hseKeyInfo_t *pKeyInfo;
    hseFrmKeyValue_t keyValue;
} hseFrmKey_t ;

typedef struct {
    hseKeyHandle_t keyHandle;
    hseCipherScheme_t *pCipherScheme;
} hseFrmKeyCipherParams_t ;

typedef struct {
    uint8_t *pKeyContainer;
    uint16_t keyContainerLength;
    hseKeyHandle_t keyHandle;
    hseAuthScheme_t *pAuthScheme;
    uint8_t *pSign0;
    uint16_t signLen0;
    uint8_t *pSign1;
    uint16_t signLen1;
} hseFrmKeyAuthParams_t ;



/*********************** HSE Framework key *************************/


typedef     struct
{
    uint8_t*        pKey[3];
} hseFrm_Key_t;

typedef     union
{
    uint16_t        keyLen[3];
    uint16_t*       pKeyLen[3];
} hseFrm_KeyLen_t;

typedef struct {
    hseKeyHandle_t keyHandle;
    hseCipherScheme_t cipherScheme;
} hseFrm_KeyCipher_t ;

typedef struct {
    uint16_t keyContainerLen;
    uint8_t *pKeyContainer;
    hseKeyHandle_t authKeyHandle;
    hseAuthScheme_t authScheme;
    uint16_t*        pAuthLen[2];
    uint8_t*         pAuth[2];
} hseFrm_KeyAuth_t ;


/*********************** HSE Framework key *************************/




#ifdef __cplusplus
}
#endif

#endif /* FRAMEWORK_INC_HSEFRM_KEY_COMMON_H_ */
/** @} */
