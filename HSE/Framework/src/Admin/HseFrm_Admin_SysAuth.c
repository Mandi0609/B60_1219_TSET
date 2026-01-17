/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_SysAuth.c
* Origin Date           :   Jun 14, 2023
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
*  Jun 14, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_SysAuth.c 
 */

#ifdef __cplusplus
extern "C"{
#endif



#include <HseFrm_Admin_SysAuth.h>



/*************************************************************************************************
* Description:  Performs a system authorization request
************************************************************************************************/
hseSrvResponse_t HseFrm_Admin_SysAuthReq
(
    const hseSysAuthOption_t sysAuthOption,
    const hseSysRights_t sysAccess,
    const hseKeyHandle_t authKeyHandle,
    const hseAuthScheme_t *pAuthScheme,
    uint8_t *pChallenge
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseSysAuthorizationReqSrv_t *pSysAuthReqSrv = &pHseSrvDesc->hseSrv.sysAuthorizationReq;

    pHseSrvDesc->srvId = HSE_SRV_ID_SYS_AUTH_REQ;

    pSysAuthReqSrv->sysAuthOption = sysAuthOption;
    pSysAuthReqSrv->sysRights = sysAccess;
    pSysAuthReqSrv->ownerKeyHandle = authKeyHandle;
    pSysAuthReqSrv->authScheme = *pAuthScheme;
    pSysAuthReqSrv->pChallenge = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pChallenge);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}

/*************************************************************************************************
* Description:  Sends the system authorization response
************************************************************************************************/
hseSrvResponse_t HseFrm_Admin_SysAuthResp
(
    const uint16_t sign0Length,     const uint8_t *pSign0,
    const uint16_t sign1Length,		const uint8_t *pSign1
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseSysAuthorizationRespSrv_t *pSysAuthRespSrv = &pHseSrvDesc->hseSrv.sysAuthorizationResp;

    pHseSrvDesc->srvId = HSE_SRV_ID_SYS_AUTH_RESP;

    pSysAuthRespSrv->pAuth[0] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pSign0);
    pSysAuthRespSrv->pAuth[1] = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pSign1);
    pSysAuthRespSrv->authLen[0] = sign0Length;
    pSysAuthRespSrv->authLen[1] = sign1Length;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
