/*******************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseFrm_Admin_PublishNvmKeyStoreRamToFlash.c
* Origin Date           :   Aug 21, 2023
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
*  Aug 21, 2023			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Admin_PublishNvmKeyStoreRamToFlash.c
 */

#ifdef __cplusplus
extern "C"{
#endif


#include <HseFrm_Admin_PublishNvmKeyStoreRamToFlash.h>

#ifdef HSE_SPT_PUBLISH_NVM_KEYSTORE_RAM_TO_FLASH
/* Application requests the firmware to write the NVM keys from RAM mirrored keystore into the data flash */
hseSrvResponse_t HseFrm_Admin_PublishNvmKeyStoreRamToFlash(void)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    pHseSrvDesc->srvId = HSE_SRV_ID_PUBLISH_NVM_KEYSTORE_RAM_TO_FLASH;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}
#endif

#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
