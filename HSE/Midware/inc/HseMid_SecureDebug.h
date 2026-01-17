/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_SecureDebug.h
* Origin Date           :   Aug 14, 2023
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
*  Aug 14, 2023        1.0      nxf65432
*
*****************************************************************************/
/** @file
 *  @brief This module : HseMid_SecureDebug.h
 *
 *  This is the header file for the definition :
 */
#ifndef MIDWARE_INC_HSEMID_SECUREDEBUG_H_
#define MIDWARE_INC_HSEMID_SECUREDEBUG_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "HseFrm_Common.h"
#include "HseMid_SecureBoot_Utils.h"



hseSrvResponse_t HseMid_SecureDebug_ConfigLcwAddr(uint32_t dstIvtAddr, uint32_t srcIvtAddr, uint32_t lccwAddr, bool_t isEnableSecureDebug);



#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_SECUREDEBUG_H_ */
/** @} */
