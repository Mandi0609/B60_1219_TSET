/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseUsecase_GlobalVar.c
* Origin Date           :   May 9, 2023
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
*  May 9, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_GlobalVar.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include "HseUsecase_GlobalVar.h"

/* use non-cacheable sram */
#if 0

#define CRYPTO_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

uint8_t __attribute__((aligned(16))) gKeyContainer[ KEY_CONTAINER_SIZE ];

uint8_t __attribute__((aligned(16))) gKeyVal[3][KEY_VAL_SIZE];
uint32_t gKeyValLen[3]  ;

uint8_t __attribute__((aligned(16))) gAuthTag[2][AUTH_TAG_SIZE];
uint32_t gAuthTagLen[2] ;

hseKeyInfo_t gUseCaseKeyInfo;

#define CRYPTO_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

#endif


/* use DTCM */
#if 1

#define HSEPORT_START_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

uint8_t __attribute__((aligned(16))) gKeyContainer[ KEY_CONTAINER_SIZE ];

uint8_t __attribute__((aligned(16))) gKeyVal[3][KEY_VAL_SIZE];
uint32_t gKeyValLen[3]  ;

uint8_t __attribute__((aligned(16))) gAuthTag[2][AUTH_TAG_SIZE];
uint32_t gAuthTagLen[2] ;

hseKeyInfo_t gUseCaseKeyInfo;

#define HSEPORT_STOP_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

#endif


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
