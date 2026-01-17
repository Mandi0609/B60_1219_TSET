/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_BootSign.c
* Origin Date           :   Jun 13, 2023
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
*      Date          Version     Author         Description 
*  Jun 13, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_BootSign.c 
 */

#ifdef __cplusplus
extern "C"{
#endif



#include <HseFrm_Admin_BootSign.h>




/*******************************************************************************
 * Function:    HSE_SignBootImage
 * Description: Signs IVT/DCD/SelfTest images or Application image for AppBSB
 ******************************************************************************/
hseSrvResponse_t HseFrm_Admin_SignBootImage
(
    const uint8_t *pInImage,
    const uint32_t inTagLength,
    uint8_t *pOutTagAddr
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseBootDataImageSignSrv_t *pBootDataImgSignSrv = &(pHseSrvDesc->hseSrv.bootDataImageSignReq );

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_BOOT_DATA_IMAGE_SIGN;

    pBootDataImgSignSrv->pInImage = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pInImage);
    pBootDataImgSignSrv->inTagLength = inTagLength;
    pBootDataImgSignSrv->pOutTagAddr = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)pOutTagAddr);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}

/*******************************************************************************
 * Function:    HSE_VerifyBootImage
 * Description: Verifies the MAC, generated over IVT/DCD/SelfTest/AppBSB images
 *              via hseBootDataImageSign Service
 ******************************************************************************/
hseSrvResponse_t HseFrm_Admin_VerifyBootImage
(
    const uint8_t *pInImage
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseBootDataImageVerifySrv_t *pBootDataImgVerifySrv = &(pHseSrvDesc->hseSrv.bootDataImageSigVerifyReq );

    MEMSET(pHseSrvDesc, 0, sizeof(hseSrvDescriptor_t));

    pHseSrvDesc->srvId = HSE_SRV_ID_BOOT_DATA_IMAGE_VERIFY;

    pBootDataImgVerifySrv->pInImage = (HOST_ADDR)(pInImage);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}





#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
