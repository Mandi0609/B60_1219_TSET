/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_SecureDebug.c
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
*****************************************************************************/
/*************** SOURCE REVISION LOG *****************************************
*      Date          Version     Author         Description
*  Aug 14, 2023        1.0      nxf65432
*
*****************************************************************************/
/** @file
 *  @brief This module : HseMid_SecureDebug.c
 */

#ifdef __cplusplus
extern "C"{
#endif

#include "HseMid_SecureDebug.h"



hseSrvResponse_t HseMid_SecureDebug_ConfigLcwAddr(uint32_t dstIvtAddr, uint32_t srcIvtAddr, uint32_t lccwAddr, bool_t isEnableSecureDebug)
{
    HseMid_IVT_t tempIvt;

    MEMCPY((void *)&tempIvt, (void *)(srcIvtAddr), sizeof(HseMid_IVT_t));

    if (TRUE == isEnableSecureDebug)
    {
		tempIvt.LCCfgWord = lccwAddr;
    }

    gHsePort_FlsIf.eraseApi((uint32_t)dstIvtAddr, 1U);
    gHsePort_FlsIf.writeApi((uint32_t)dstIvtAddr, (uint8_t* )&tempIvt, (uint32_t)sizeof(HseMid_IVT_t));

    return HSE_SRV_RSP_OK;
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
