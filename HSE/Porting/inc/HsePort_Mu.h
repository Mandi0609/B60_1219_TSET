/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HsePort_Mu.h
* Origin Date           :   Jul 10, 2023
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
*  Jul 10, 2023			1.0		nxf55009 
*
*****************************************************************************/
/** @file 
 *  @brief This module : HsePort_Mu.h
 * 
 *  This is the header file for the definition :
 */
#ifndef PORTING_INC_HSEPORT_MU_H_
#define PORTING_INC_HSEPORT_MU_H_

#ifdef __cplusplus
extern "C"{
#endif


#include "Hse_Ip.h"

#define HSE_INVALID_CHANNEL                 (HSE_IP_INVALID_MU_CHANNEL_U8)

#define HSE_USE_DTCM 1

#if ( 1 == HSE_USE_DTCM )
#define HSE_DTCM_OFFSET 0x1000000
#else
#define HSE_DTCM_OFFSET 0
#endif

#define HSE_DTCM_ADDR(x) ((hseSrvDescriptor_t*)((uint32_t)x+HSE_DTCM_OFFSET))

typedef enum
{
    HSE_PORT_MU_REQ_TYPE_SYNC = 0 ,
    HSE_PORT_MU_REQ_TYPE_ASYNC,
} hsePort_Mu_ReqType_t;

typedef void (*hsePort_Mu_HseSrvCallback_t)(uint8_t u8MuInstance, uint8_t u8MuChannel, hseSrvResponse_t HseResponse, void* pCallbackParam);


typedef struct
{
	hsePort_Mu_ReqType_t           reqType;
    uint8_t                     muId;
    uint32_t                    timeout;
    hsePort_Mu_HseSrvCallback_t    pfCallback;
    hsePort_Mu_HseSrvCallback_t	pfRespCallback;
    void*                       pCallbackParam;
} hsePort_Mu_HseReqParam_t;

hseSrvResponse_t HsePort_Mu_SendSrvReq( hseSrvDescriptor_t *pHseSrvDesc , void* pHseReqParam );

uint8_t HSE_GetFreeChannel(uint8_t u8MuInstance);

bool HSE_CheckStatus(hseStatus_t status);

hseStatus_t HSE_GetStatus(uint8_t u8MuInstance) ;


#ifdef __cplusplus
}
#endif

#endif /* PORTING_INC_HSEPORT_MU_H_ */
/** @} */
