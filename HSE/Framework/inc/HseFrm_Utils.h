/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Utils.h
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
 *  @brief This module : HseFrm_Utils.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef FRAMEWORK_INC_HSEFRM_UTILS_H_
#define FRAMEWORK_INC_HSEFRM_UTILS_H_

#ifdef __cplusplus
extern "C"{
#endif


#include "HseFrm_Common.h"


#if !defined(ARRAY_SIZE)
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif

#if !defined(BYTES_TO_BITS)
    #define BYTES_TO_BITS(byteLen)    ((byteLen) << 3UL)
#endif

#if !defined(BITS_TO_BYTES)
    #define BITS_TO_BYTES(bitLen)     ((((bitLen) + 7UL) >> 3UL))
#endif


#define SGT_SET_FINAL_BIT_MASK (0x40000000UL)


typedef enum
{
    HSE_FRM_SRV_CLASS_ADMIN = 0 ,
    HSE_FRM_SRV_CLASS_KEY,
    HSE_FRM_SRV_CLASS_CRYPTO,
    HSE_FRM_SRV_CLASS_RNG,
    HSE_FRM_SRV_CLASS_MONOCNT,
    HSE_FRM_SRV_CLASS_SMR,
    HSE_FRM_SRV_CLASS_IPSEC,
    HSE_FRM_SRV_CLASS_SHE = 0xA1,

} hseFrm_SrvClass_t;

#define HSE_SRV_CLASS_MASK                  (0x0000FF00u)
#define HSE_SRV_CLASS_SHIFT                 (8u)

#define HSE_SRV_CANCELLABLE_MASK            (0x00FF0000u)
#define HSE_SRV_CANCELLABLE_SHIFT           (16u)
#define HSE_SRV_CANCELLABLE_NEGATIVE        (0xA5u)
#define HSE_SRV_CANCELLABLE_POSITIVE        (0x00u)


#define HSE_FRM_SRV_DEFAULT_ACCESS_MODE     (HSE_ACCESS_MODE_ONE_PASS)
#define HSE_FRM_SRV_DEFAULT_STREAM_ID       (0u)
#define HSE_FRM_SRV_DEFAULT_SGT_OPTION      (HSE_SGT_OPTION_NONE)

#define HSE_FRM_INVALID_STREAM_ID            (0xffu)

typedef struct
{
    hseAccessMode_t accessMode;
    hseStreamId_t   streamId;
    hseSGTOption_t  sgtOption;
} hseFrm_SrvParam_t;



/*  HSE Service IDs of type hseSrvId_t. It's a concatenation of 4 bytes:
    "Service Version | Cancellable | Class | ID" (refer to hseSrvDescriptor_t) */
hseFrm_SrvClass_t HseFrm_Utils_GetHseSrvClass( hseSrvId_t srvId );

bool_t HseFrm_Utils_GetHseSrvCancellable( hseSrvId_t srvId );

void HseFrm_Utils_PrepareSgtList(uint16_t plainTextLen, hseScatterList_t *pSgtList, uint8_t chunksize, const uint8_t *plaintext);


hseFrm_SrvParam_t* HseFrm_Utils_ConfigHseSrvParam( hseFrm_SrvParam_t* pSrvParam , hseAccessMode_t accessMode, hseStreamId_t streamId, hseSGTOption_t sgtOption );

bool_t HseFrm_Utils_AllocStream( uint8_t muId , hseStreamId_t* streamId );

bool_t HseFrm_Utils_FreeStream( uint8_t muId , hseStreamId_t streamId );




#ifdef __cplusplus
}
#endif

#endif /* FRAMEWORK_INC_HSEFRM_UTILS_H_ */
/** @} */
