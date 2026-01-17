/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_Admin_Attr.c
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
*  Sep 01, 2023        1.0      nxf65432
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_Admin_Attr.c 
 */

#ifdef __cplusplus
extern "C"{
#endif

#include <HseMid_Admin_Attr.h>


#define HSEPORT_START_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"

static hseMid_Attr_t gsAdminAttr;

#define HSEPORT_STOP_SEC_VAR_CLEARED_UNSPECIFIED_DTCM
#include "HsePort_MemMap.h"


hseSrvResponse_t HseMid_Admin_SetAttr(hseAttrId_t attrId, uint32_t attrLen, void *pAttr, void *pReqParam)
{
	hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

	MEMCPY(&gsAdminAttr, pAttr, sizeof(hseMid_Attr_t));
	hseSrvResponse = HseFrm_Admin_SetAttr(attrId, attrLen, &gsAdminAttr, pReqParam);

	return hseSrvResponse;
}

hseSrvResponse_t HseMid_Admin_GetAttr(hseAttrId_t attrId, uint32_t attrLen, void *pAttr, void *pReqParam)
{
	hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

	hseSrvResponse = HseFrm_Admin_GetAttr(attrId, attrLen, &gsAdminAttr, pReqParam);
	MEMCPY(pAttr, &gsAdminAttr, sizeof(hseMid_Attr_t));

	return hseSrvResponse;
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
