/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Update.c
* Origin Date           :   Jun 15, 2023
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
*  Jun 15, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Update.c 
 */

#ifdef __cplusplus
extern "C"{
#endif




#include <HseFrm_Admin_Update.h>



/*trigger update HSE FW
 * updateMode: HSE_ACCESS_MODE_ONE_PASS/HSE_ACCESS_MODE_START/HSE_ACCESS_MODE_UPDATE/HSE_ACCESS_MODE_FINISH
 * */
hseSrvResponse_t HseFrm_Admin_UpdateFirmware
(
	hseAccessMode_t accessMode,
	uint32_t streamLength,
	uint32_t* pInFwFile,
    void* pReqParam
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseFirmwareUpdateSrv_t *pFirmwareUpdateSrv = &pHseSrvDesc->hseSrv.firmwareUpdateReq;

    pHseSrvDesc->srvId = HSE_SRV_ID_FIRMWARE_UPDATE;

    pFirmwareUpdateSrv->accessMode   	= accessMode;
    pFirmwareUpdateSrv->streamLength 	= streamLength;
    pFirmwareUpdateSrv->pInFwFile		= (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pInFwFile);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , pReqParam );

    return hseSrvResponse;
}


hseSrvResponse_t HseFrm_Admin_UpdateSbaf
(
	hseAccessMode_t accessMode,
	uint32_t streamLength,
	uint32_t* pInFwFile,
    void* pReqParam
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseSbafUpdateSrv_t *pSbafUpdateSrv = &pHseSrvDesc->hseSrv.sbafUpdateReq;

    pHseSrvDesc->srvId = HSE_SRV_ID_SBAF_UPDATE;

    pSbafUpdateSrv->accessMode	    = accessMode;
    pSbafUpdateSrv->streamLength	= streamLength;
    pSbafUpdateSrv->pInFwFile		= (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pInFwFile);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , pReqParam );

    return hseSrvResponse;
}






#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
