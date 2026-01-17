/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_SecureBoot_Utils.c
* Origin Date           :   Apr 18, 2023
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
*  Apr 18, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_SecureBoot_Utils.c 
 */

#ifdef __cplusplus
extern "C"{
#endif

#include "ToolChain_Utils.h"

#include <HseFrm_Admin_Attr.h>
#include <HseFrm_Crypto_Mac.h>
#include <HseFrm_Crypto_Sign.h>
#include <HseFrm_Crypto_SymCipher.h>

#include "HsePort.h"

#include <HseFrm_Key_Common.h>

#include <HseFrm_Key_Utils.h>
#include "HseMid_Crypto_Auth.h"
#include "HseMid_KeyMgmt_Utils.h"

#include "HseMid_SecureBoot.h"
#include "HseMid_SecureBoot_Utils.h"

#include "HseMid_Admin_Attr.h"

#if defined(S32K344)
#include "S32K344_DCM.h"
#include "S32K344_DCM_GPR.h"
#elif defined(S32K312)
#include "S32K312_DCM.h"
#include "S32K312_DCM_GPR.h"
#elif defined(S32K358)
#include "S32K358_DCM.h"
#include "S32K358_DCM_GPR.h"
#endif


hseSrvResponse_t HseMid_SecureBoot_GenerateSmrElemAuthTag( hseMid_SmrEntryElem_t* pSmrEntryElem, const uint32_t smrOtaOffset,
        uint8_t* pMem_0, uint8_t* pMem_1, uint32_t* pMemSize_0, uint32_t* pMemSize_1)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    uint8_t*    pAuthTag[2]         = { pMem_0 , pMem_1 };
    uint32_t*   pAuthTagLen[2]     = { pMemSize_0 , pMemSize_1 };

    hseSrvResponse = HseMid_Crypto_Auth(
                                    pSmrEntryElem->genKeyHandle,
                                    &(pSmrEntryElem->authScheme),
                                    HSE_AUTH_DIR_GENERATE,
                                    pSmrEntryElem->smrSize,
                                    (const uint8_t*)( ( true == pSmrEntryElem->isSmrSrcSwap ) ? (pSmrEntryElem->pSmrSrc + smrOtaOffset) : (pSmrEntryElem->pSmrSrc) ) ,
                                    pAuthTagLen[0], pAuthTag[0],
                                    pAuthTagLen[1], pAuthTag[1],
                                    NULL,
                                    NULL
                                  );

    return hseSrvResponse;
}

hseSrvResponse_t HseMid_SecureBoot_WriteSmrElemAuthTag( const hseMid_SmrEntryElem_t* pSmrEntryElem, const uint32_t smrOtaOffset,
        uint8_t* pMem_0, uint8_t* pMem_1, uint32_t* pMemSize_0, uint32_t* pMemSize_1)
{
    hseSrvResponse_t hseSrvResponse = HSE_SRV_RSP_OK;
    uint8_t*    pAuthTag[2]         = { pMem_0 , pMem_1 };
    uint32_t*   pAuthTagLen[2]      = { pMemSize_0 , pMemSize_1 };
    uint8_t i ;

    for( i = 0 ; i < 2 ; i++ )
    {
        if( ( NULL == pSmrEntryElem->pInstAuthTag[i] ) || ( 0 == *pAuthTagLen[i] ) )
        {
            break;
        }

        gHsePort_FlsIf.writeApi( (uint32_t)( pSmrEntryElem->pInstAuthTag[i] + smrOtaOffset ), pAuthTag[i], *pAuthTagLen[i] );
    }

    return hseSrvResponse;
}

    /* 1. generate auth tag, internal for demo show case,
     * or external by server via UDS or other protocol,
     * then the auth tag need to write on flash */
hseSrvResponse_t HseMid_SecureBoot_UpdateSmrListAuthTag
(
        const hseMid_SmrEntryElem_t* pSmrEntryElem, const uint32_t smrElemSize, const uint32_t smrOtaOffset,
        uint8_t* pMem_0, uint8_t* pMem_1, uint32_t* pMemSize_0, uint32_t* pMemSize_1
)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;
    uint8_t*    pAuthTag[2]         = { pMem_0 , pMem_1 };
    uint32_t*   pAuthTagLen[2]      = { pMemSize_0 , pMemSize_1 };
    uint32_t    availableSize[2]    = { *pMemSize_0, *pMemSize_1};

    uint8_t i;

    for( i = 0 ; i < smrElemSize ; i++ )
    {
        if( NULL != pAuthTag[0] )
        {
            MEMSET( pAuthTag[0], 0, availableSize[0] );
            *pAuthTagLen[0] = availableSize[0];
        }

        if( NULL != pAuthTag[1] )
        {
            MEMSET( pAuthTag[1], 0, availableSize[1] );
            *pAuthTagLen[1] = availableSize[1];
        }

        hseSrvResponse = HseMid_SecureBoot_GenerateSmrElemAuthTag( (hseMid_SmrEntryElem_t*)(&pSmrEntryElem[i]), smrOtaOffset,
                pAuthTag[0], pAuthTag[1], pAuthTagLen[0], pAuthTagLen[1] );

        hseSrvResponse = HseMid_SecureBoot_WriteSmrElemAuthTag( (hseMid_SmrEntryElem_t*)(&pSmrEntryElem[i]), smrOtaOffset,
                pAuthTag[0], pAuthTag[1], pAuthTagLen[0], pAuthTagLen[1] );

        if( HSE_SRV_RSP_OK != hseSrvResponse )
        {
            break;
        }

    }
    return hseSrvResponse;
}

hseSrvResponse_t HseMid_SecureBoot_EnableSeq( uint32_t UpdateAddress , uint32_t SourceAddress , bool isEnableSecureBoot )
{
    hseSrvResponse_t hseResponse = 0xFFFFFFFF;

    HseMid_IVT_t TempIvt ;

    (void) hseResponse;
    /* save origin ivt */
    MEMCPY((void *)&TempIvt, (void *)( SourceAddress ), sizeof(HseMid_IVT_t) );

    if ( false == isEnableSecureBoot)
    {
        TempIvt.bootCfgWord &= ~IVT_BOOT_CFG_WORD_BOOT_SEQ;
    }
    else
    {
        hseMid_Attr_t getAttrVal;
        hseResponse = HseMid_Admin_GetAttr(HSE_ENABLE_BOOT_AUTH_ATTR_ID, sizeof(getAttrVal.ivtAuthConfig_OTP), &getAttrVal, NULL);

        if( HSE_IVT_NO_AUTH == getAttrVal.ivtAuthConfig_OTP )
        {
            TempIvt.bootCfgWord |= IVT_BOOT_CFG_WORD_BOOT_SEQ;
            /* 1. FXOSC enablement flag must be enabled
             * 2. PLL is configured only when BOOT_SEQ==1 */
            /*
            uint64_t* FxoscValAddr = (uint64_t*)(UTEST_BASE_ADDRESS+0x50u) ;
            if( FXOSC_ENABLE_MAGIC_NUMBER == (uint32_t)( ((uint64_t)(*FxoscValAddr)) >> 32u ) )
            */
            if( 0u != (uint32_t)((IP_DCM_GPR->DCMROF21) >> DCM_GPR_DCMROF21_HSE_CLK_MODE_OPTION_SHIFT) )
            {
                TempIvt.bootCfgWord |= IVT_BOOT_CFG_WORD_PLL_ENABLE;
            }
        }
        else
        {
            /* generate GMAC of IVT, write to block 0 ivt address */

        }
    }
    /* erase IVT location */
    gHsePort_FlsIf.eraseApi(  UpdateAddress , 1U );

    gHsePort_FlsIf.writeApi(  UpdateAddress, (uint8_t* )&TempIvt,(uint32_t)sizeof(HseMid_IVT_t) ) ;

    return HSE_SRV_RSP_OK;
}


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
