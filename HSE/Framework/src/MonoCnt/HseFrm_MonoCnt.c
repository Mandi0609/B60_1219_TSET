/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_MonoCnt.c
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
 *  @brief This module : HseFrm_MonoCnt.c 
 */

#ifdef __cplusplus
extern "C"{
#endif




#include <HseFrm_MonoCnt.h>




hseSrvResponse_t HseFrm_MonoCnt_Increment
(
	uint32_t CounterIndex,
	uint32_t CounterNewValue
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseIncrementCounterSrv_t* pIncCounterReq = &pHseSrvDesc->hseSrv.incCounterReq;

	/* HSE supports 16 X 64 bits secure counters, each counter having associated a CounterIndex from 0 to 15. */
    if((CounterIndex > HSE_NUM_OF_MONOTONIC_COUNTERS))
    {
        hseSrvResponse = HSE_SRV_RSP_INVALID_PARAM;
        return hseSrvResponse;
    }

    pHseSrvDesc->srvId = HSE_SRV_ID_INCREMENT_COUNTER;

    pIncCounterReq->counterIndex = CounterIndex;
    pIncCounterReq->value = CounterNewValue;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}



hseSrvResponse_t HseFrm_MonoCnt_Read
(
	uint32_t CounterIndex,
    uint64_t* CounterValue
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseReadCounterSrv_t* pReadCounterReq = &pHseSrvDesc->hseSrv.readCounterReq;

    /* HSE supports 16 X 64 bits secure counters, each counter having associated a CounterIndex from 0 to 15. */
    if(CounterIndex > HSE_NUM_OF_MONOTONIC_COUNTERS)
    {
        hseSrvResponse = HSE_SRV_RSP_INVALID_PARAM;
        return hseSrvResponse;
    }

    pHseSrvDesc->srvId = HSE_SRV_ID_READ_COUNTER;

    pReadCounterReq->counterIndex = CounterIndex;
    pReadCounterReq->pCounterVal = (HOST_ADDR)hsePort_Mem_AddrHandler((HOST_ADDR)CounterValue);

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}



hseSrvResponse_t HseFrm_MonoCnt_Config
(	uint32_t CounterIndex,
    uint8_t RPBitSize
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseSrvDescriptor_t hseSrvDesc ;
    hseSrvDescriptor_t* pHseSrvDesc = &hseSrvDesc;

    hseConfigSecCounterSrv_t* pConfigSecCounter = &pHseSrvDesc->hseSrv.configSecCounter;

    /* HSE supports 16 X 64 bits secure counters, each counter having associated a CounterIndex from 0 to 15. */
    if(	(CounterIndex > HSE_NUM_OF_MONOTONIC_COUNTERS)	||
    	(RPBitSize <32U) || (RPBitSize >64U) || (RPBitSize%8U != 0U)
		)
    {
        hseSrvResponse = HSE_SRV_RSP_INVALID_PARAM;
        return hseSrvResponse;
    }

    pHseSrvDesc->srvId = HSE_SRV_ID_CONFIG_COUNTER;

    pConfigSecCounter->counterIndex = CounterIndex;
    pConfigSecCounter->RPBitSize = (HOST_ADDR)RPBitSize;

    hseSrvResponse = gHsePort_HseIf.reqApi( pHseSrvDesc , NULL );

    return hseSrvResponse;
}





#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
