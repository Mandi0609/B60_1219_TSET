/*******************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseFrm_SecureBoot_Smr.c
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
 *  @brief This module : HseFrm_SecureBoot_Smr.c
 */

#ifdef __cplusplus
extern "C"{
#endif



#include <HseFrm_SecureBoot_Smr.h>


hseSrvResponse_t HseFrm_SecureBoot_InstallSmrEntry
(
    const uint8_t entryIndex,
    const hseSmrEntry_t *pSmrEntry,
    const uint8_t *pData,
    const uint32_t dataLen,
    const uint8_t *pSign0,
    const uint8_t *pSign1,
    const uint32_t SignLen0,
    const uint32_t SignLen1
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseSmrEntryInstallSrv_t *pSmrEntryInstall = &(pHseSrvDesc->hseSrv.smrEntryInstallReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_SMR_ENTRY_INSTALL;

    pSmrEntryInstall->accessMode = HSE_ACCESS_MODE_ONE_PASS;
    pSmrEntryInstall->entryIndex = entryIndex;
    pSmrEntryInstall->pSmrEntry = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pSmrEntry));

    pSmrEntryInstall->pSmrData = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pData));
    pSmrEntryInstall->smrDataLength = dataLen;
    pSmrEntryInstall->pAuthTag[0] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pSign0));
    pSmrEntryInstall->pAuthTag[1] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)(pSign1));
    pSmrEntryInstall->authTagLength[0] = SignLen0;
    pSmrEntryInstall->authTagLength[1] = SignLen1;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}


hseSrvResponse_t HseFrm_SecureBoot_VerifySmrEntry(uint32_t entryIndex , hseSmrVerificationOptions_t options)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseSmrVerifySrv_t *pSmrVerifySrv = &(pHseSrvDesc->hseSrv.smrVerifyReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_SMR_VERIFY;

    pSmrVerifySrv->entryIndex = entryIndex;
    pSmrVerifySrv->options = options ;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}

#ifdef HSE_SRV_ID_SMR_ENTRY_ERASE
hseSrvResponse_t HseFrm_SecureBoot_EraseSmrEntry(uint32_t entryIndex)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseSmrEntryEraseSrv_t *pSmrEraseSrv = &(pHseSrvDesc->hseSrv.smrEntryEraseReq);

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_SMR_ENTRY_ERASE;

    pSmrEraseSrv->smrEntryInd = entryIndex;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}
#endif


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
