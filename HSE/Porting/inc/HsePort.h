/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HsePort.h
* Origin Date           :   Mar 9, 2023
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
*  Mar 9, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HsePort.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef PORTING_INC_HSEPORT_H_
#define PORTING_INC_HSEPORT_H_

#ifdef __cplusplus
extern "C"{
#endif

#include <HsePort_Mu.h>
#include <HsePort_Flash.h>
#include <HsePort_Mutex.h>
#include <HsePort_Utest.h>
#include "HsePort_Mem.h"
#include "ToolChain_Utils.h"

/******************** HSE request ********************/
#define TIMEOUT_MAX     (0xffffffffu)


typedef enum
{
    HSE_PORT_REQ_TYPE_SYNC = 0 ,
    HSE_PORT_REQ_TYPE_ASYNC,
    HSE_PORT_REQ_TYPE_OS,
} hsePort_ReqType_t;

typedef hseSrvResponse_t (*hsePort_HseSrvReqApi_t)(hseSrvDescriptor_t *pHseSrvDesc, void* pHseReqParam);

typedef void (*hsePort_HseSrvCallback_t)(uint8_t u8MuInstance, uint8_t u8MuChannel, hseSrvResponse_t HseResponse, void* pCallbackParam);

typedef struct
{
    hsePort_ReqType_t           reqType;
    uint8_t                     muId;
    uint32_t                    timeout;
    hsePort_HseSrvCallback_t    pfCallback;
    void*                       pCallbackParam;
} hsePort_HseReqParam_t;

/* HSE service */
typedef struct
{
    hsePort_HseReqParam_t       reqParam;

    hsePort_HseSrvReqApi_t      reqApi;
} hsePort_HseIf_t;
/******************** HSE request ********************/


/******************** HSE FLASH ********************/
typedef enum
{
    NativeFls = 0 ,
} hsePort_HseFlsType_t;

typedef Fls_CheckStatusType (*hsePort_FlsEraseApi_t)( uint32_t dst, uint32_t sector);

typedef Fls_CheckStatusType (*hsePort_FlsWriteApi_t)( uint32_t dst, uint8_t* src, uint32_t len);

/* HSE Fls param */
typedef struct
{
    uint32_t eraseMinSize;
    uint32_t wrtieMaxSize;
    uint32_t wrtieMinSize;
} hsePort_HseFlsParam_t;

/* HSE Flash */
typedef struct
{
    /* flash erase sector size , min */
    uint32_t                eraseSectorSize;

    /* flash write data size , min */
    uint32_t                writeDataSize;

    /* flash erase api */
    hsePort_FlsEraseApi_t   eraseApi;

    /* flash write api */
    hsePort_FlsWriteApi_t   writeApi;
} hsePort_FlsIf_t;
/******************** HSE FLASH ********************/


/******************** HSE Mutex ********************/

typedef bool (*hsePort_FlashCheckApi_t)( uint32_t CheckObject);

typedef enum
{
    HSE_LOCK_FLASH = 0U,
    APP_LOCK_FLASH,

    END_OF_LOCKLIST
} hseport_LockList_Type;

typedef struct
{
    hseport_LockList_Type   LockId;
    uint32_t    FlashCheckId;
    /* flash state check api*/
    hsePort_FlashCheckApi_t  statecheckApi;


} hsePort_MutexIf_t;
/******************** HSE Mutex ********************/

/******************** HSE Clock ********************/

typedef struct
{
    uint32_t   FxoscMagicNum;
    uint8_t    FxoscGmsel;
    uint8_t    FxoscEocv;
    uint16_t   FxoscCrystalFreq;
    uint8_t    HseClockOpt;
    uint32_t   LockStepEn;
} hsePort_HseClkIf_t;
/******************** HSE Clock ********************/


extern hsePort_HseIf_t        gHsePort_HseIf;

extern hsePort_FlsIf_t        gHsePort_FlsIf;


/********************************HSE PORTING API*************************************/

bool HsePort_ConfigHseIf( hsePort_HseIf_t* pHseIfCfg );

bool HsePort_ConfigHseReqParam( hsePort_HseReqParam_t* pReqParamCfg );

hsePort_HseReqParam_t* HsePort_FillHseReqParam
(
    hsePort_HseReqParam_t* pReqParam ,
    hsePort_ReqType_t reqType,
    uint8_t muId,
    uint32_t timeout,
    hsePort_HseSrvCallback_t pfCallback,
    void* pCallbackParam
);

bool HsePort_ConfigFlsIf( hsePort_FlsIf_t* pFlsCfg );

bool HsePort_ConfigMutexIf(hsePort_MutexIf_t* pMutexIfCfg);

bool HsePort_ConfigHseClkIf(hsePort_HseClkIf_t* pHseClkIfCfg);

void HsePort_SetFlashMutexlock(uint8_t LockId);

void HsePort_ReleaseFlashMutexlock(uint8_t LockId);

bool HsePort_CheckFlashMutexlock(hseport_LockList_Type LockId);
#if 0

extern hsePort_MuParam_t    gsHsePort_MuParam;

void HsePort_SetSrvParam(hsePort_HseReqParam_t);

#endif



#ifdef __cplusplus
}
#endif

#endif /* PORTING_INC_HSEPORT_H_ */
/** @} */
