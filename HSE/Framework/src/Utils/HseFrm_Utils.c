/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseFrm_Utils.c
* Origin Date           :   Jun 20, 2023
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
*  Jun 20, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseFrm_Utils.c 
 */

#ifdef __cplusplus
extern "C"{
#endif

#include <HseFrm_Utils.h>

static uint8_t gsHseFrm_Utils_StreamList[HSE_NUM_OF_MU_INSTANCES][HSE_STREAM_COUNT] =
{
        { 0, 0 },
        { 0, 0 },
};

#ifdef HSE_SPT_SGT_OPTION
void HseFrm_Utils_PrepareSgtList(uint16_t plainTextLen, hseScatterList_t *pSgtList, uint8_t chunksize, const uint8_t *plaintext)
{
    uint32_t index              = 0;
    uint16_t tempPlainTextLen   = plainTextLen;


    while(tempPlainTextLen != 0)
    {
        if(tempPlainTextLen <= chunksize)
        {
                /* Create data input for SGT entries  */
                pSgtList[index].length   = tempPlainTextLen | SGT_SET_FINAL_BIT_MASK;
                pSgtList[index].pPtr     = (HOST_ADDR)&plaintext[chunksize * index];
                tempPlainTextLen = 0;
        }
        else
        {
                    /* Create data input for SGT entries  */
                pSgtList[index].length   = chunksize;
                pSgtList[index].pPtr     = (HOST_ADDR)&plaintext[chunksize * index];
                tempPlainTextLen = tempPlainTextLen - chunksize;
        }
        index++;
    }
}
#endif /* HSE_SPT_SGT_OPTION */


/*  HSE Service IDs of type hseSrvId_t. It's a concatenation of 4 bytes:
    "Service Version | Cancellable | Class | ID" (refer to hseSrvDescriptor_t) */
hseFrm_SrvClass_t HseFrm_Utils_GetHseSrvClass( hseSrvId_t srvId )
{
    hseFrm_SrvClass_t srvClass ;

    srvClass = (hseFrm_SrvClass_t)( ( ((uint32_t)srvId)&HSE_SRV_CLASS_MASK ) >> HSE_SRV_CLASS_SHIFT ) ;

    return srvClass;
}

bool_t HseFrm_Utils_GetHseSrvCancellable( hseSrvId_t srvId )
{
    uint8_t cancellable ;

    cancellable = (uint8_t)( ( ((uint32_t)srvId)&HSE_SRV_CANCELLABLE_MASK ) >> HSE_SRV_CANCELLABLE_SHIFT ) ;

    return ( ( HSE_SRV_CANCELLABLE_POSITIVE == cancellable ) ? true : false  );
}

hseFrm_SrvParam_t* HseFrm_Utils_ConfigHseSrvParam( hseFrm_SrvParam_t* pSrvParam , hseAccessMode_t accessMode, hseStreamId_t streamId, hseSGTOption_t sgtOption )
{
    pSrvParam->accessMode = accessMode;
    pSrvParam->streamId = streamId;
    pSrvParam->sgtOption = sgtOption;

    return pSrvParam;
}

bool_t HseFrm_Utils_AllocStream( uint8_t muId , hseStreamId_t* streamId )
{
    uint8_t i;

    for( i = 0 ; i < HSE_STREAM_COUNT ; i++)
    {
        if( 0 == gsHseFrm_Utils_StreamList[muId][i] )
        {
            gsHseFrm_Utils_StreamList[muId][i] = 1;
            *streamId = i ;
            return true;
        }
    }

    *streamId = HSE_FRM_INVALID_STREAM_ID ;

    return false;
}

bool_t HseFrm_Utils_FreeStream( uint8_t muId , hseStreamId_t streamId )
{
    if( ( streamId < HSE_STREAM_COUNT ) && ( 1 == gsHseFrm_Utils_StreamList[muId][streamId] ) )
    {
        gsHseFrm_Utils_StreamList[muId][streamId] = 0;
    }

    return true;
}

#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
