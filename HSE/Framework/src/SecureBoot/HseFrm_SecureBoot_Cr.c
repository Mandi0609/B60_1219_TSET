/*******************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseFrm_SecureBoot_Cr.c
* Origin Date           :   Jan 8, 2024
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
*  Jan 8, 2024			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HseFrm_SecureBoot_Cr.c
 */

#ifdef __cplusplus
extern "C"{
#endif



#include <HseFrm_SecureBoot_Cr.h>


hseSrvResponse_t HseFrm_SecureBoot_InstallCoreResetEntry
(
    const uint8_t entryIndex,
    const hseCrEntry_t *pCrEntry
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseCrEntryInstallSrv_t *pCrEntryInstallSrv = &(pHseSrvDesc->hseSrv.crEntryInstallReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_CORE_RESET_ENTRY_INSTALL;

    pCrEntryInstallSrv->crEntryIndex = entryIndex;
    pCrEntryInstallSrv->pCrEntry = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pCrEntry));

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}


hseSrvResponse_t HseFrm_SecureBoot_ReleaseCoreResetEntry
(
    const uint8_t entryIndex
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseCrOnDemandBootSrv_t *pCrEntryInstallSrv = &(pHseSrvDesc->hseSrv.crOnDemandBootReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_ON_DEMAND_CORE_RESET;

    pCrEntryInstallSrv->crEntryIndex = entryIndex;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}

#ifdef HSE_SRV_ID_CORE_RESET_ENTRY_ERASE
hseSrvResponse_t HseFrm_SecureBoot_EraseCrEntry(uint32_t entryIndex)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseCrEntryEraseSrv_t *pCrEraseSrv = &(pHseSrvDesc->hseSrv.crEntryEraseReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_CORE_RESET_ENTRY_ERASE;

    pCrEraseSrv->crEntryInd = entryIndex;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}
#endif

#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
