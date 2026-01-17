/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HsePort_Mu.c
* Origin Date           :   Jul 10, 2023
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
*
*      Date          Version     Author         Description 
*  Jul 10, 2023			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HsePort_Mu.c
 */

#ifdef __cplusplus
extern "C"{
#endif


#include <HsePort_Mu.h>
#include "ToolChain_Utils.h"
#include "HsePort.h"

#include <HseFrm_Utils.h>

#ifdef USING_OS_FREERTOS
/* FreeRTOS kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
SemaphoreHandle_t gsMuChannel_SemHandle[HSE_NUM_OF_MU_INSTANCES][HSE_NUM_OF_CHANNELS_PER_MU] = {NULL};
#endif


#if ( 1 == HSE_USE_DTCM )

#define HSEPORT_START_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

static hseSrvDescriptor_t gsHseSrvDesc[HSE_NUM_OF_MU_INSTANCES][HSE_NUM_OF_CHANNELS_PER_MU];

#define HSEPORT_STOP_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

#else
/* HSE service descriptors arrays for each MU placed in system RAM */
#define HSEPORT_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "HsePort_MemMap.h"

static hseSrvDescriptor_t gsHseSrvDesc[HSE_NUM_OF_MU_INSTANCES][HSE_NUM_OF_CHANNELS_PER_MU];

#define HSEPORT_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "HsePort_MemMap.h"

#endif /* 1 == HSE_USE_DTCM */


static Hse_Ip_ReqType gsHseIpRequest[HSE_NUM_OF_MU_INSTANCES][HSE_NUM_OF_CHANNELS_PER_MU] = {0};
static hsePort_Mu_HseReqParam_t gsHseReqParam[HSE_NUM_OF_MU_INSTANCES][HSE_NUM_OF_CHANNELS_PER_MU] = {0};


static void HsePort_Mu_ResponseCallback(uint8_t u8MuInstance, uint8_t u8MuChannel, hseSrvResponse_t HseResponse, void* pCallbackParam)
{
#ifdef USING_OS_FREERTOS
    static BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if(gsMuChannel_SemHandle[u8MuInstance][u8MuChannel] != NULL)
    {
        xSemaphoreGiveFromISR( gsMuChannel_SemHandle[u8MuInstance][u8MuChannel],  &xHigherPriorityTaskWoken);
    }
#endif

    HsePort_ReleaseFlashMutexlock(HSE_LOCK_FLASH);
    gsHseReqParam[u8MuInstance][u8MuChannel].pfCallback(u8MuInstance, u8MuChannel, HseResponse, pCallbackParam);
}

void HsePort_Mu_BackupHseReqParam(uint8_t u8MuInstance, uint8_t u8MuChannel, hsePort_HseReqParam_t* pHseReqParam)
{
	gsHseReqParam[u8MuInstance][u8MuChannel].muId = pHseReqParam->muId;
	gsHseReqParam[u8MuInstance][u8MuChannel].reqType = pHseReqParam->reqType;
	gsHseReqParam[u8MuInstance][u8MuChannel].timeout = pHseReqParam->timeout;
	gsHseReqParam[u8MuInstance][u8MuChannel].pCallbackParam = pHseReqParam->pCallbackParam;
	gsHseReqParam[u8MuInstance][u8MuChannel].pfCallback = pHseReqParam->pfCallback;
	gsHseReqParam[u8MuInstance][u8MuChannel].pfRespCallback = HsePort_Mu_ResponseCallback;
}

void HsePort_Mu_ConfigReq(uint8_t u8MuInstance, uint8_t u8MuChannel, Hse_Ip_ReqType* req , hsePort_HseReqParam_t* pHseReqParam )
{
    if(( HSE_PORT_REQ_TYPE_ASYNC == pHseReqParam->reqType ) ||(HSE_PORT_REQ_TYPE_OS == pHseReqParam->reqType))
    {

    	HsePort_Mu_BackupHseReqParam(u8MuInstance,u8MuChannel,pHseReqParam);
        req->eReqType = HSE_IP_REQTYPE_ASYNC_IRQ ;
        req->pfCallback = (Hse_Ip_pfResponseCallbackType)gsHseReqParam[u8MuInstance][u8MuChannel].pfRespCallback;
        req->pCallbackParam = (void*)pHseReqParam->pCallbackParam;

#ifdef USING_OS_FREERTOS
        if(( gsMuChannel_SemHandle[u8MuInstance][u8MuChannel] == NULL) && (HSE_PORT_REQ_TYPE_OS == pHseReqParam->reqType))
        {
            gsMuChannel_SemHandle[u8MuInstance][u8MuChannel] = xSemaphoreCreateBinary();
        }
#endif
    }
    else
    {
        req->eReqType = HSE_IP_REQTYPE_SYNC ;
        req->u32Timeout = pHseReqParam->timeout;
    }
}


hseSrvResponse_t HsePort_Mu_SendSrvReq( hseSrvDescriptor_t *pHseSrvDesc , void* pHseReqParam )
{
    hseSrvResponse_t srvResponse = HSE_SRV_RSP_GENERAL_ERROR;

    Hse_Ip_ReqType* pHseIp_Request ;

    hseSrvDescriptor_t *pTxHseSrvDesc;

    hsePort_HseReqParam_t* pMuSrvReq ;

    uint8_t     u8MuInstance ;
    uint8_t     u8MuChannel ;

    if( NULL == pHseReqParam )
    {
        pMuSrvReq        = &(gHsePort_HseIf.reqParam);
    }
    else
    {
        pMuSrvReq        = (hsePort_HseReqParam_t*)pHseReqParam;
    }

    if( pMuSrvReq->muId < HSE_NUM_OF_MU_INSTANCES )
    {
        u8MuInstance    = pMuSrvReq->muId;
    }
    else
    {
        u8MuInstance    = 0 ;
    }

    if( HSE_FRM_SRV_CLASS_ADMIN == HseFrm_Utils_GetHseSrvClass( pHseSrvDesc->srvId ) )
    {
        u8MuChannel     = 0 ;
    }
    else
    {
        u8MuChannel     = Hse_Ip_GetFreeChannel(u8MuInstance);
    }

    pTxHseSrvDesc = &gsHseSrvDesc[u8MuInstance][u8MuChannel];
    MEMCPY(pTxHseSrvDesc, pHseSrvDesc, sizeof(hseSrvDescriptor_t));

    pHseIp_Request = &gsHseIpRequest[u8MuInstance][u8MuChannel];
    HsePort_Mu_ConfigReq( u8MuInstance, u8MuChannel, pHseIp_Request , pMuSrvReq );

    if((pHseIp_Request->eReqType == HSE_IP_REQTYPE_ASYNC_IRQ) && (pHseIp_Request->pfCallback != NULL))
    {
        HsePort_SetFlashMutexlock(HSE_LOCK_FLASH);
    }
    srvResponse = Hse_Ip_ServiceRequest(u8MuInstance, u8MuChannel, pHseIp_Request , HSE_DTCM_ADDR(pTxHseSrvDesc));

#ifdef USING_OS_FREERTOS
    if((srvResponse == HSE_SRV_RSP_OK) && (pMuSrvReq->reqType == HSE_PORT_REQ_TYPE_OS))
    {
        xSemaphoreTake(gsMuChannel_SemHandle[u8MuInstance][u8MuChannel], 0xFFu);
    }
#endif

    return srvResponse ;
}


/*******************************************************************************
 * Description   : Get available channel to send request to HSE.
 ******************************************************************************/

uint8_t HSE_GetFreeChannel(uint8_t u8MuInstance)
{

    return Hse_Ip_GetFreeChannel(u8MuInstance);

}

bool HSE_CheckStatus(hseStatus_t status)
{
    hseStatus_t HseStatus;

    HseStatus = Hse_Ip_GetHseStatus(0);

    return ((status) == ((status) & HseStatus)) ;
}
//HSE_MU_GetHseStatus
hseStatus_t HSE_GetStatus(uint8_t u8MuInstance)
{
    return Hse_Ip_GetHseStatus(u8MuInstance);
}


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
