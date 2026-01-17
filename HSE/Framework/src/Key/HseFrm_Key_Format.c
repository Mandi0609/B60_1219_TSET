/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Key_Format.c
* Origin Date           :   May 30, 2023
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
*  May 30, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Key_Format.c
 */

#ifdef __cplusplus
extern "C"{
#endif




#include <HseFrm_Key_Format.h>



#ifdef HSE_SPT_FORMAT_KEY_CATALOGS

hseSrvResponse_t HseFrm_Key_FormatCatalogs(const hseKeyGroupCfgEntry_t* pNvmCatalog, const hseKeyGroupCfgEntry_t* pRamCatalog)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseFormatKeyCatalogsSrv_t*  pFormatKeyCatalogsReq = &pHseSrvDesc->hseSrv.formatKeyCatalogsReq;

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    //Use the same default catalog configurations to re-format the NVM and RAM catalogs
    pHseSrvDesc->srvId = HSE_SRV_ID_FORMAT_KEY_CATALOGS;

    pFormatKeyCatalogsReq->pNvmKeyCatalogCfg= (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pNvmCatalog);

    pFormatKeyCatalogsReq->pRamKeyCatalogCfg= (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pRamCatalog);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}

#endif




#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
