/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Random.c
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
 *  @brief This module : HseFrm_Random.c 
 */

#ifdef __cplusplus
extern "C"{
#endif




#include <HseFrm_Random.h>



hseSrvResponse_t HseFrm_Random_GetRngNum
(
	uint8_t *rngNum,
	uint32_t rngNumSize,
	hseRngClass_t rngClass
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseGetRandomNumSrv_t* pGetRndSrv = &pHseSrvDesc->hseSrv.getRandomNumReq;

    pHseSrvDesc->srvId = HSE_SRV_ID_GET_RANDOM_NUM;

    pGetRndSrv->rngClass = rngClass;
    pGetRndSrv->pRandomNum = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)rngNum);
    pGetRndSrv->randomNumLength = rngNumSize;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}





#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
