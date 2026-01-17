/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Admin_Attr.h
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
*************** INTERFACE CHANGE LIST ****************************************/
/*************** HEADER REVISION LOG *****************************************
*      Date          Version     Author         Description 
*  Aug 08, 2023        1.0      nxf65432
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Admin_Attr.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef FRAMEWORK_INC_HSEFRM_ADMIN_ATTR_H_
#define FRAMEWORK_INC_HSEFRM_ADMIN_ATTR_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "HseFrm_Common.h"



hseSrvResponse_t HseFrm_Admin_SetAttr(hseAttrId_t attrId, uint32_t attrLen, void *pAttr, void *pReqParam);
hseSrvResponse_t HseFrm_Admin_GetAttr(hseAttrId_t attrId, uint32_t attrLen, void *pAttr, void *pReqParam);



#ifdef __cplusplus
}
#endif

#endif /* FRAMEWORK_INC_HSEFRM_ADMIN_ATTR_H_ */
/** @} */
