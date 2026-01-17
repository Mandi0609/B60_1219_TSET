/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HsePort.c
* Origin Date           :   Mar 9, 2023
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
*  Mar 9, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HsePort.c 
 */

#ifdef __cplusplus
extern "C"{
#endif



#include "HsePort.h"

hsePort_HseIf_t        gHsePort_HseIf;

hsePort_FlsIf_t        gHsePort_FlsIf;

hsePort_MutexIf_t      gHsePort_MutexIf[END_OF_LOCKLIST];

static uint32_t gHseMutexlockCnt[2];

static uint8_t  gHseMutexlockFlag[2];

bool HsePort_ConfigHseIf(hsePort_HseIf_t* pHseIfCfg)
{
    bool isSuccess = false;

    if( NULL == pHseIfCfg )
    {
        isSuccess = false;
    }

    gHsePort_HseIf.reqApi     = pHseIfCfg->reqApi ;

    isSuccess = HsePort_ConfigHseReqParam( &(pHseIfCfg->reqParam) );

    return isSuccess;
}

bool HsePort_ConfigHseReqParam( hsePort_HseReqParam_t* pHseReqParamCfg )
{
    gHsePort_HseIf.reqParam.reqType = pHseReqParamCfg->reqType;
    gHsePort_HseIf.reqParam.muId = pHseReqParamCfg->muId;
    gHsePort_HseIf.reqParam.timeout = pHseReqParamCfg->timeout;
    gHsePort_HseIf.reqParam.pfCallback = pHseReqParamCfg->pfCallback;
    gHsePort_HseIf.reqParam.pCallbackParam = pHseReqParamCfg->pCallbackParam;

    return true;
}

hsePort_HseReqParam_t* HsePort_FillHseReqParam
(
    hsePort_HseReqParam_t* pReqParam ,
    hsePort_ReqType_t reqType,
    uint8_t muId,
    uint32_t timeout,
    hsePort_HseSrvCallback_t pfCallback,
    void* pCallbackParam
)
{
    pReqParam->reqType = reqType;
    pReqParam->muId = muId;
    pReqParam->timeout = timeout;
    pReqParam->pfCallback = pfCallback;
    pReqParam->pCallbackParam = pCallbackParam;

    return pReqParam;
}

bool HsePort_ConfigFlsIf(hsePort_FlsIf_t* pFlsIfCfg)
{
    bool isSuccess = false;

    if( NULL == pFlsIfCfg )
    {
        isSuccess = false;
    }

    MEMCPY(&gHsePort_FlsIf,pFlsIfCfg,sizeof(hsePort_FlsIf_t));

    isSuccess = true;

    return isSuccess;
}

bool HsePort_ConfigMutexIf(hsePort_MutexIf_t* pMutexIfCfg)
{
    bool isSuccess = false;
    uint8_t index;

    if( NULL == pMutexIfCfg )
    {
        isSuccess = false;
    }

    for(index = 0; index < END_OF_LOCKLIST; index++)
    {
        gHsePort_MutexIf[index].LockId = pMutexIfCfg[index].LockId;
        gHsePort_MutexIf[index].FlashCheckId = pMutexIfCfg[index].FlashCheckId;
        gHsePort_MutexIf[index].statecheckApi = pMutexIfCfg[index].statecheckApi;
    }

    isSuccess = true;

    return isSuccess;
}

bool HsePort_ConfigHseClkIf(hsePort_HseClkIf_t* pHseClkIfCfg)
{
    bool isSuccess = false;

    isSuccess = HsePort_Utest_ConfigFXOSC
                (
                    pHseClkIfCfg->FxoscEocv,
                    pHseClkIfCfg->FxoscGmsel,
                    pHseClkIfCfg->FxoscCrystalFreq,
                    pHseClkIfCfg->FxoscMagicNum
                );

    if(isSuccess == true)
    {
        isSuccess = HsePort_Utest_ConfigDcfClkOpt
                    (
                        pHseClkIfCfg->HseClockOpt,
                        pHseClkIfCfg->LockStepEn
                    );
    }

    return isSuccess;
}

bool HsePort_CheckFlashMutexlock(hseport_LockList_Type LockId)
{
	bool IsFlashMutexlock = false;
	hseport_LockList_Type LockIndex;

    if(gHseMutexlockFlag[LockId] != true)
    {
        for(LockIndex = 0; LockIndex < END_OF_LOCKLIST; LockIndex++)
        {
            if(LockId != LockIndex)
            {
                if(gHseMutexlockFlag[LockIndex] != true)
                {
                    IsFlashMutexlock = gHsePort_MutexIf[LockIndex].statecheckApi((uint32_t) LockIndex);
                }
                else
                {
                    IsFlashMutexlock = true;
                }
            }
        }
    }

	return IsFlashMutexlock;
}

void HsePort_SetFlashMutexlock(uint8_t LockId)
{
    if(false == HsePort_CheckFlashMutexlock(LockId))
    {
        gHseMutexlockFlag[LockId] = true;
        gHseMutexlockCnt[LockId]++;
    }

}

void HsePort_ReleaseFlashMutexlock(uint8_t LockId)
{
    if(gHseMutexlockFlag[LockId] == true)
    {
        gHseMutexlockCnt[LockId] --;
        if(gHseMutexlockCnt[LockId] == 0)
        {
            gHseMutexlockFlag[LockId] = false;
        }
    }
}


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
