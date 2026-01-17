/****************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseCfg_SecureBoot_Template.h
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
 *  @brief This module : HseCfg_SecureBoot_Template.h
 * 
 *  This is the header file for the definition :
 */
#ifndef CONFIG_INC_HSECFG_SECUREBOOT_TEMPLATE_H_
#define CONFIG_INC_HSECFG_SECUREBOOT_TEMPLATE_H_

#ifdef __cplusplus
extern "C"{
#endif



#include <HseCfg_KeyList_Template.h>
#include <HseCfg_KeyVal_Template.h>

#include "HseMid_SecureBoot.h"


extern const hseMid_SecureBootTable_t gSecureBootTable_Core_0;

extern const hseMid_SecureBootTable_t gSecureBootTable_Core_0_AbSwap;

#ifdef __cplusplus
}
#endif

#endif /* CONFIG_INC_HSECFG_SECUREBOOT_TEMPLATE_H_ */
/** @} */
