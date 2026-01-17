/*******************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseFrm_Admin_EraseFw.c
* Origin Date           :   Jan 8, 2024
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
*
*      Date          Version     Author         Description 
*  Jan 8, 2024			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Admin_EraseFw.c
 */

#ifdef __cplusplus
extern "C"{
#endif


#include <HseFrm_Admin_EraseFw.h>

#ifdef HSE_SPT_ERASE_FW
/* Erase Sys-Img, Backup FW as well Current running HSE FW from code flash. (only for HSE-B) */
/* note that the secure code/data flash still can not access even after the fw is erased */
hseSrvResponse_t HseFrm_Admin_EraseFw(void)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    pHseSrvDesc->srvId = HSE_SRV_ID_ERASE_FW;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}
#endif

#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
