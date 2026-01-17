/*******************************************************************************
* Project               :   HseLib_KeyMgmt_ImportKey
* Filename              :   HseUsecase_Crypto_Hash.c
* Origin Date           :   Feb 28, 2023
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
*  Feb 28, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_Crypto_Hash.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include "HseUsecase_Common.h"


/* HSE LIB use case requirements */
#if defined (USECASE_INC_HSEUSECASE_GLOBALVAR_H_)


#define BUFFER_SIZE                 (64U)
#define NUMBER_OF_ASYNC_REQ         (3U)


//Hash Data
static const uint8_t sha1Message[] =
{ 0x97, 0x77, 0xcf, 0x90, 0xdd, 0x7c, 0x7e, 0x86, 0x35, 0x06 };
static const uint8_t sha1Hash[] =
{ 0x05, 0xc9, 0x15, 0xb5, 0xed, 0x4e, 0x4c, 0x4a, 0xff, 0xfc, 0x20, 0x29, 0x61,
        0xf3, 0x17, 0x43,0x71, 0xe9, 0x0b, 0x5c
};
static const uint8_t sha256Message[] =
{ 0x59, 0xeb, 0x45, 0xbb, 0xbe, 0xb0, 0x54, 0xb0, 0xb9, 0x73, 0x34, 0xd5, 0x35,
        0x80, 0xce, 0x03, 0xf6, 0x99
};
static const uint8_t sha256Hash[] =
{ 0x32, 0xc3, 0x8c, 0x54, 0x18, 0x9f, 0x23, 0x57, 0xe9, 0x6b, 0xd7, 0x7e, 0xb0,
        0x0c, 0x2b, 0x9c, 0x34, 0x1e, 0xbe, 0xba, 0xcc, 0x29, 0x45, 0xf9, 0x78,
        0x04, 0xf5, 0x9a, 0x93, 0x23, 0x82, 0x88
};

static const uint8_t sha512Message[] =
{ 0x16, 0xb1, 0x70, 0x74, 0xd3, 0xe3, 0xd9, 0x75, 0x57, 0xf9, 0xed, 0x77, 0xd9,
        0x20, 0xb4, 0xb1, 0xbf, 0xf4, 0xe8, 0x45, 0xb3, 0x45, 0xa9, 0x22
};
static const uint8_t sha512Hash[] =
{ 0x68, 0x84, 0x13, 0x45, 0x82, 0xa7, 0x60, 0x04, 0x64, 0x33, 0xab, 0xcb, 0xd5,
        0x3d, 0xb8, 0xff, 0x1a, 0x89, 0x99, 0x58, 0x62, 0xf3, 0x05, 0xb8, 0x87,
        0x02, 0x0f, 0x6d, 0xa6, 0xc7, 0xb9, 0x03, 0xa3, 0x14, 0x72, 0x1e, 0x97,
        0x2b, 0xf4, 0x38, 0x48, 0x3f, 0x45, 0x2a, 0x8b, 0x09, 0x59, 0x62, 0x98,
        0xa5, 0x76, 0xc9, 0x03, 0xc9, 0x1d, 0xf4, 0xa4, 0x14, 0xc7, 0xbd, 0x20,
        0xfd, 0x1d, 0x07
};

static const hseHashAlgo_t hashAlgos[] =
{
    HSE_HASH_ALGO_SHA_1,
    HSE_HASH_ALGO_SHA2_256,
    HSE_HASH_ALGO_SHA2_512
};

static const uint8_t *hashMessages[] =
{
    sha1Message,
    sha256Message,
    sha512Message
};

static const uint32_t hashMessagesLengths[] =
{
    ARRAY_SIZE(sha1Message),
    ARRAY_SIZE(sha256Message),
    ARRAY_SIZE(sha512Message)
};

static const uint8_t *hashExpectedOutput[] =
{
    sha1Hash,
    sha256Hash,
    sha512Hash
};

static const uint32_t hashLength[] =
{
    ARRAY_SIZE(sha1Hash),
    ARRAY_SIZE(sha256Hash),
    ARRAY_SIZE(sha512Hash),
};

#if 0

#define CRYPTO_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

static uint8_t hashTestOutput[NUMBER_OF_ASYNC_REQ][BUFFER_SIZE] ;

#define CRYPTO_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"


#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

static uint32_t hashTestOutputLength[NUMBER_OF_ASYNC_REQ] = {BUFFER_SIZE,
        BUFFER_SIZE, BUFFER_SIZE};

#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

#define HASH_OUT       hashTestOutput
#define HASH_OUT_LEN   hashTestOutputLength

#else

#include "HseUsecase_GlobalVar.h"

#define HASH_OUT       gKeyVal
#define HASH_OUT_LEN   gKeyValLen

#endif

static volatile uint32_t numberOfResponses = 0;
static volatile hseSrvResponse_t asyncResponses[HSE_NUM_OF_MU_INSTANCES][HSE_NUM_OF_CHANNELS_PER_MU] = {0};


static void HSE_HashRequestCallback(uint8 u8MuInstance, uint8 u8MuChannel, hseSrvResponse_t srvResponse, void *pArg);


/******************************************************************************
 * Function:    HSE_HashRequestCallback
 * Description: Callback of Hash Request. Logs and checks the HSE response.
 ******************************************************************************/
static void HSE_HashRequestCallback(uint8 u8MuInstance, uint8 u8MuChannel, hseSrvResponse_t srvResponse, void *pArg)
{
   /*  Argument is a callbackInfo_t pointer which contains the MU interface
     * and the channel on which the request was sent*/
    (void)pArg;

     /*Log the response*/
    asyncResponses[u8MuInstance][u8MuChannel] = srvResponse;

     /*Check the HSE response*/
    if (HSE_SRV_RSP_OK == asyncResponses[u8MuInstance][u8MuChannel])
    {
        numberOfResponses += 1;
    }
    else
    {

    }

}

/******************************************************************************
 * Function:    HSE_HashAsync_Example
 * Description: Example of Hash requests sent asynchronously,
 *              Hashes - SHA-1, SHA2-256, SHA2-512.
 *****************************************************************************/

hseSrvResponse_t HseUsecase_Crypto_HashAsync(void)
{
    hseSrvResponse_t srvResponse = HSE_SRV_RSP_GENERAL_ERROR;

    hsePort_HseReqParam_t hseReqParam ;

    HsePort_FillHseReqParam
    (
        &hseReqParam ,
		HSE_PORT_REQ_TYPE_ASYNC,
        0,
        1000000,
        &(HSE_HashRequestCallback),
        NULL
    );

    /* Send requests asynchronously */
    /* When using asynchronous services, HSE does not immediately return the processing results,
     * the return value of Hse_Ip_ServiceRequest depends directly on whether the RTD driver finds a free channel,
     * HSE_SRV_RSP_OK that there is a free channel service has been initiated,
     * HSE_IP_SRV_RSP_BUSY that there is no free channel did not successfully initiate service
     */
//    for (uint8_t i = 0U; i < NUMBER_OF_ASYNC_REQ; ( ( HSE_SRV_RSP_OK == srvResponse ) ? i++ : i ) )
//    {
//        HASH_OUT_LEN[i] = ARRAY_SIZE(HASH_OUT[i]);
//
//        srvResponse = HseFrm_Crypto_Hash(
//									hashAlgos[i],
//									hashMessagesLengths[i], hashMessages[i],
//									&(HASH_OUT_LEN[i]) , HASH_OUT[i],
//									NULL,
//									&hseReqParam
//        						 );
//    }
#include "hse_common_types.h"
//    		hseFrm_SrvParam_t* pSrvParam;
//    		pSrvParam->accessMode = HSE_ACCESS_MODE_START;
//    		pSrvParam->streamId = 0;
//    		pSrvParam->sgtOption = HSE_SGT_OPTION_NONE;

    		uint8_t tmp_data[10] = { 0x97, 0x77, 0xcf, 0x90, 0xdd, 0x7c, 0x7e, 0x86, 0x35, 0x06 };

            HASH_OUT_LEN[0] = ARRAY_SIZE(HASH_OUT[0]);

            srvResponse = HseFrm_Crypto_Hash(
            							HSE_HASH_ALGO_SHA_1,
									    10, tmp_data,
    									&(HASH_OUT_LEN[0]) , HASH_OUT[0],
										NULL,
    									&hseReqParam
            						 );

    if(hseReqParam.reqType == HSE_PORT_REQ_TYPE_ASYNC)
    {
        /* Wait all responses */
        while (numberOfResponses < NUMBER_OF_ASYNC_REQ)
        {
        };
        numberOfResponses = 0;
    }

    /* Responses are checked in callback - Check outputs */
     /*Check output length and data are matching expected hash*/
    for (uint8_t i = 0U; i < NUMBER_OF_ASYNC_REQ; i++)
    {
        if( (hashLength[i] != HASH_OUT_LEN[i]) ||
            (0 != MEMCMP(HASH_OUT[i], hashExpectedOutput[i], hashLength[i])) )
        {
            srvResponse = HSE_SRV_RSP_GENERAL_ERROR;
            _THROW_DIFF( HSE_SRV_RSP_OK , srvResponse );
        }
    }

    return srvResponse;
}

#if 0
/******************************************************************************
 * Function:    HSE_HashAsync_Example
 * Description: Example of Hash requests sent asynchronously,
 *              Hashes - SHA-1, SHA2-256, SHA2-512.
 *****************************************************************************/

hseSrvResponse_t HseUsecase_Crypto_HashStreamExample(void)
{
    hseSrvResponse_t srvResponse = HSE_SRV_RSP_GENERAL_ERROR;

    hsePort_HseReqParam_t hseReqParam ;

    HsePort_FillHseReqParam
    (
        &hseReqParam ,
		HSE_PORT_REQ_TYPE_SYNC,
		0,
		100000,//100,
        NULL,//&(HSE_HashRequestCallback),
        NULL
    );

    /* Send requests asynchronously */
    /* When using asynchronous services, HSE does not immediately return the processing results,
     * the return value of Hse_Ip_ServiceRequest depends directly on whether the RTD driver finds a free channel,
     * HSE_SRV_RSP_OK that there is a free channel service has been initiated,
     * HSE_IP_SRV_RSP_BUSY that there is no free channel did not successfully initiate service
     */
//    for (uint8_t i = 0U; i < NUMBER_OF_ASYNC_REQ; ( ( HSE_SRV_RSP_OK == srvResponse ) ? i++ : i ) )
//    {
//        HASH_OUT_LEN[i] = ARRAY_SIZE(HASH_OUT[i]);
//
//        srvResponse = HseFrm_Crypto_Hash(
//                                    hashAlgos[i],
//                                    hashMessagesLengths[i], hashMessages[i],
//                                    &(HASH_OUT_LEN[i]) , HASH_OUT[i],
//                                    NULL,
//                                    &hseReqParam
//                                 );
//    }

    /*
     * 个人新增加测试，start
     */
    uint8_t tmp_data1[64] = {0};
    uint8_t tmp_data2[5] = {0};
    MEMSET(tmp_data1, 0x01, 64);
    MEMSET(tmp_data2, 0x01, 5);

    MEMSET(HASH_OUT[0], 0, sizeof(HASH_OUT[0]));

#include "stdlib.h"
    hseFrm_SrvParam_t* pSrvParam = NULL;
    pSrvParam = (hseFrm_SrvParam_t*)malloc(sizeof(hseFrm_SrvParam_t));

	pSrvParam->accessMode = HSE_ACCESS_MODE_START;
	pSrvParam->streamId = 0;
	pSrvParam->sgtOption = HSE_SGT_OPTION_NONE;
	srvResponse = HseFrm_Crypto_Hash(
								HSE_HASH_ALGO_SHA_1,
								0, NULL,
								0, NULL,//&(HASH_OUT_LEN[0]) , HASH_OUT[0],
								pSrvParam,
								&hseReqParam
							 );

	pSrvParam->accessMode = HSE_ACCESS_MODE_UPDATE;
	pSrvParam->streamId = 0;
	pSrvParam->sgtOption = HSE_SGT_OPTION_NONE;
	srvResponse = HseFrm_Crypto_Hash(
								HSE_HASH_ALGO_SHA_1,
								64, tmp_data1,
								&(HASH_OUT_LEN[0]) , HASH_OUT[0],
								pSrvParam,
								&hseReqParam
							 );

//	pSrvParam->accessMode = HSE_ACCESS_MODE_UPDATE;
//	pSrvParam->streamId = 0;
//	pSrvParam->sgtOption = HSE_SGT_OPTION_NONE;
//	srvResponse = HseFrm_Crypto_Hash(
//								HSE_HASH_ALGO_SHA_1,
//								5, tmp_data2,
//								&(HASH_OUT_LEN[0]) , HASH_OUT[0],
//								pSrvParam,
//								&hseReqParam
//							 );

	pSrvParam->accessMode = HSE_ACCESS_MODE_FINISH;
	pSrvParam->streamId = 0;
	pSrvParam->sgtOption = HSE_SGT_OPTION_NONE;
	srvResponse = HseFrm_Crypto_Hash(
								HSE_HASH_ALGO_SHA_1,
								5, tmp_data2,
								&(HASH_OUT_LEN[0]) , HASH_OUT[0],
								pSrvParam,
								&hseReqParam
							 );
    /*
     * 个人新增加测试，end
     */


    /* Wait all responses */
//    while (numberOfResponses < NUMBER_OF_ASYNC_REQ)
//    {
//    };

    /* Responses are checked in callback - Check outputs */
     /*Check output length and data are matching expected hash*/
    for (uint8_t i = 0U; i < NUMBER_OF_ASYNC_REQ; i++)
    {
        if( (hashLength[i] != HASH_OUT_LEN[i]) ||
            (0 != MEMCMP(HASH_OUT[i], hashExpectedOutput[i], hashLength[i])) )
        {
            srvResponse = HSE_SRV_RSP_GENERAL_ERROR;
            _THROW_DIFF( HSE_SRV_RSP_OK , srvResponse );
        }
    }

    free(pSrvParam);
    return srvResponse;
}
#endif

/* HSE LIB use case requirements */
#endif

#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
