/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseUsecase_GlobalVar.h
* Origin Date           :   May 9, 2023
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
*  May 9, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_GlobalVar.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef USECASE_INC_HSEUSECASE_GLOBALVAR_H_
#define USECASE_INC_HSEUSECASE_GLOBALVAR_H_

#ifdef __cplusplus
extern "C"{
#endif
#include <stdint.h>
#include "hse_interface.h"

#if !defined(ARRAY_SIZE)
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif

#if !defined(BYTES_TO_BITS)
    #define BYTES_TO_BITS(byteLen)    ((byteLen) << 3UL)
#endif

#if !defined(BITS_TO_BYTES)
    #define BITS_TO_BYTES(bitLen)     ((((bitLen) + 7UL) >> 3UL))
#endif

/* sizeof(hseKeyInfo_t) + 2 * BITS_TO_BYTES(4096) + 3 ( rsa key max size ) -> 16byte */
#define KEY_CONTAINER_SIZE      ( 16 + 2 * BITS_TO_BYTES(4096) + 16 )

#define KEY_VAL_SIZE            ( BITS_TO_BYTES(4096) )

#define AUTH_TAG_SIZE           ( BITS_TO_BYTES(4096) )




/* use non-cacheable sram */
#if 0

#define CRYPTO_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

extern uint8_t __attribute__((aligned(16))) gKeyContainer[ KEY_CONTAINER_SIZE ];

extern uint8_t __attribute__((aligned(16))) gKeyVal[3][KEY_VAL_SIZE];
extern uint32_t gKeyValLen[3]  ;

extern uint8_t __attribute__((aligned(16))) gAuthTag[2][AUTH_TAG_SIZE];
extern uint32_t gAuthTagLen[2] ;

extern hseKeyInfo_t gUseCaseKeyInfo;

#define CRYPTO_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

#endif


/* use DTCM */
#if 0

#define HSEPORT_START_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

extern uint8_t __attribute__((aligned(16))) gKeyContainer[ KEY_CONTAINER_SIZE ];
extern uint32_t gKeyValLen[3]  ;

extern uint8_t __attribute__((aligned(16))) gAuthTag[2][AUTH_TAG_SIZE];
extern uint32_t gAuthTagLen[2] ;

extern hseKeyInfo_t gUseCaseKeyInfo;

#define HSEPORT_STOP_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

#endif


#ifdef __cplusplus
}
#endif

#endif /* USECASE_INC_HSEUSECASE_GLOBALVAR_H_ */
/** @} */
