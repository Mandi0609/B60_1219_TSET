/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Update.h
* Origin Date           :   Jun 15, 2023
* Version               :   X.X.X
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
*************** INTERFACE CHANGE LIST ****************************************/
/*************** HEADER REVISION LOG *****************************************
*      Date          Version     Author         Description 
*  Jun 15, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Update.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef FRAMEWORK_INC_HSEFRM_ADMIN_UPDATE_H_
#define FRAMEWORK_INC_HSEFRM_ADMIN_UPDATE_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "HseFrm_Common.h"



hseSrvResponse_t HseFrm_Admin_UpdateFirmware
(
	hseAccessMode_t accessMode,
	uint32_t streamLength,
	uint32_t* pInFwFile,
    void* pReqParam
);


hseSrvResponse_t HseFrm_Admin_UpdateSbaf
(
	hseAccessMode_t accessMode,
	uint32_t streamLength,
	uint32_t* pInFwFile,
    void* pReqParam
);





#ifdef __cplusplus
}
#endif

#endif /* FRAMEWORK_INC_HSEFRM_ADMIN_UPDATE_H_ */
/** @} */
