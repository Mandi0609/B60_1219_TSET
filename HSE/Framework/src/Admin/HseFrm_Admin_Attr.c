/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Admin_Attr.c
* Origin Date           :   Aug 08, 2023
* Version               :   
* Compiler              :   
* Target                :   
* Notes                 :   
* Author                :   nxf65432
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
*  Aug 08, 2023        1.0      nxf65432
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Admin_Attr.c 
 */

#ifdef __cplusplus
extern "C"{
#endif

#include <HseFrm_Admin_Attr.h>



hseSrvResponse_t HseFrm_Admin_SetAttr(hseAttrId_t attrId, uint32_t attrLen, void *pAttr, void *pReqParam)
{
    hseSrvResponse_t    hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t  hseSrvDesc;
    hseSrvDescriptor_t *pHseSrvDesc    = &hseSrvDesc;
    hseSetAttrSrv_t    *pSetAttrSrv    = &pHseSrvDesc->hseSrv.setAttrReq;

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId	               = HSE_SRV_ID_SET_ATTR;

    pSetAttrSrv->attrId                = attrId;
    pSetAttrSrv->attrLen               = attrLen;
    pSetAttrSrv->pAttr                 = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pAttr);

    hseSrvResponse = gHsePort_HseIf.reqApi(pHseSrvDesc, pReqParam);

    return hseSrvResponse;
}

hseSrvResponse_t HseFrm_Admin_GetAttr(hseAttrId_t attrId, uint32_t attrLen, void *pAttr, void *pReqParam)
{
    hseSrvResponse_t    hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t  hseSrvDesc;
    hseSrvDescriptor_t *pHseSrvDesc    = &hseSrvDesc;
    hseGetAttrSrv_t    *pGetAttrSrv    = &pHseSrvDesc->hseSrv.getAttrReq;

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId	               = HSE_SRV_ID_GET_ATTR;

    pGetAttrSrv->attrId                = attrId;
    pGetAttrSrv->attrLen               = attrLen;
    pGetAttrSrv->pAttr                 = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pAttr);

    hseSrvResponse = gHsePort_HseIf.reqApi(pHseSrvDesc, pReqParam);

    return hseSrvResponse;
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
