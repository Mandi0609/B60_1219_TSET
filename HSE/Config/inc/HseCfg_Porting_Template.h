/****************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseCfg_Porting_Template.h
* Origin Date           :   Jan 3, 2024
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
*  Jan 3, 2024			1.0		nxf55009 
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseCfg_Porting_Template.h
 * 
 *  This is the header file for the definition :
 */
#ifndef CONFIG_INC_HSECFG_PORTING_TEMPLATE_H_
#define CONFIG_INC_HSECFG_PORTING_TEMPLATE_H_

#ifdef __cplusplus
extern "C"{
#endif


#include "HsePort.h"

#define HSE_LIB_PORTING_CFG

extern const hsePort_HseIf_t gsHseIfCfg;
extern const hsePort_FlsIf_t gsFlsIfCfg;
extern const hsePort_MutexIf_t gsMutexIfCfg[];
extern const hsePort_HseClkIf_t gHseClkIfCfg;


#ifdef __cplusplus
}
#endif

#endif /* CONFIG_INC_HSECFG_PORTING_TEMPLATE_H_ */
/** @} */
