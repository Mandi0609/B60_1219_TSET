/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseUsecase_SecureBoot.c
* Origin Date           :   Apr 17, 2023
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
*  Apr 17, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_SecureBoot.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include "HseUsecase_Common.h"

/* HSE LIB use case requirements */
#if defined (USECASE_INC_HSEUSECASE_GLOBALVAR_H_)       && \
    defined (CONFIG_INC_HSECFG_KEYLIST_TEMPLATE_H_)     && \
    defined (CONFIG_INC_HSECFG_KEYVAL_TEMPLATE_H_)      && \
    defined (CONFIG_INC_HSECFG_SECUREBOOT_TEMPLATE_H_)

#define LOCAL_NONCACHEABLE_VAR  (false)
#if ( true == LOCAL_NONCACHEABLE_VAR )

#define CRYPTO_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

#define AUTH_TAG_SIZE           ( BITS_TO_BYTES(4096) )

static uint8_t gsAuthTag[2][AUTH_TAG_SIZE];

static uint32_t gsAuthTagLen[2] ;

#define CRYPTO_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

#define SMR_AUTH_TAG         gsAuthTag
#define SMR_AUTH_TAG_LEN     gsAuthTagLen

#else

#include "HseUsecase_GlobalVar.h"

#define SMR_AUTH_TAG         gAuthTag
#define SMR_AUTH_TAG_LEN     gAuthTagLen

#endif


hseSrvResponse_t HseUsecase_SecureBoot_AdvancedSecureBoot(hseMid_SecureBootTable_t* pSecureBootTable)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseMid_Attr_t tmpAttrVal = {0};

    /* manual control */
    uint8_t needErase = 0;

    /* check if already installed SMR */
    hseSrvResponse = HseMid_Admin_GetAttr( HSE_SMR_CORE_BOOT_STATUS_ATTR_ID, sizeof(tmpAttrVal.smrCoreStatus_RO) , (void*)(&tmpAttrVal), NULL);

    /* SMR not configurate, or manual reinstall */
    if( ( 0 ==  tmpAttrVal.smrCoreStatus_RO.smrEntryInstallStatus ) ||
        ( 1 == needErase )
        )
    {
        /* if not conifg secure boot SMR */

        /* 1. backup and modify IVT, if want to protect the IVT by SMR need to modify before SMR config  */

        /* backup ivt to D-Flash, in case of update ivt failed */
        HseMid_SecureBoot_EnableSeq(DFLASH_IVT_ADDRESS, BLOCK0_IVT_ADDRESS, false);

        /* change the IVT before install smr,
         * if want to protect ivt by smr secure boot */
        HseMid_SecureBoot_EnableSeq(BLOCK0_IVT_ADDRESS + pSecureBootTable->smrOtaOffset, BLOCK0_IVT_ADDRESS + pSecureBootTable->smrOtaOffset, true);

        /* 2. generate auth tag, internal for demo show case,
         * or external by server via UDS or other protocol,
         * then the auth tag need to write on flash */

        /* erase the flash for update and write auth tag  */
        gHsePort_FlsIf.eraseApi(
                                    pSecureBootTable->authTagBaseAddr + pSecureBootTable->smrOtaOffset,
                                    (pSecureBootTable->authTagBaseSize / gHsePort_FlsIf.eraseSectorSize) + (pSecureBootTable->authTagBaseSize % gHsePort_FlsIf.eraseSectorSize ? 1 : 0)
                                );

        SMR_AUTH_TAG_LEN[0] = ARRAY_SIZE(SMR_AUTH_TAG[0]);
        SMR_AUTH_TAG_LEN[1] = ARRAY_SIZE(SMR_AUTH_TAG[1]);

        hseSrvResponse = HseMid_SecureBoot_UpdateSmrListAuthTag
                (
                        pSecureBootTable->pSmrEntryList, pSecureBootTable->smrEntryListSize, pSecureBootTable->smrOtaOffset,
                        SMR_AUTH_TAG[0], SMR_AUTH_TAG[1], &SMR_AUTH_TAG_LEN[0], &SMR_AUTH_TAG_LEN[1]
                );

        /* 3. config secure boot table, user can change the cfg table if need */
        hseSrvResponse = HseMid_SecureBoot_ConfigTable(pSecureBootTable);

        /* 4. update IVT to enable secure boot flow ,
         change IVT space to 8KB in linker file */
#if 0
        HseMid_SecureBoot_EnableSeq(BLOCK0_IVT_ADDRESS + pSecureBootTable->smrOtaOffset, BLOCK0_IVT_ADDRESS + pSecureBootTable->smrOtaOffset, true);
#endif
    }
    else
    {

    }

    return hseSrvResponse;
}

/* Write a random value to the SMR area in DFLASH to create a SMR verify fail scenario,
 * and update the SMR auth tag to make the next SMR verify pass.
 * Note that core reset sanction cannot be set to disable all keys,
 * otherwise the auth tag that needs to be updated cannot be calculated.
 */
/* if SMR verify Scheme(key, mac or sign...) configuration is not changed, don't need to reinstall SMR */
hseSrvResponse_t HseUsecase_SecureBoot_UpdateSmrAuthTag(const hseMid_SecureBootTable_t* pSecureBootTable)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    /* if SMR verify Scheme(key, mac or sign...) configuration is not changed, don't need to reinstall SMR */
    gHsePort_FlsIf.eraseApi( pSecureBootTable->authTagBaseAddr + pSecureBootTable->smrOtaOffset, \
                            (pSecureBootTable->authTagBaseSize / gHsePort_FlsIf.eraseSectorSize) + (pSecureBootTable->authTagBaseSize % gHsePort_FlsIf.eraseSectorSize ? 1 : 0));

    SMR_AUTH_TAG_LEN[0] = ARRAY_SIZE(SMR_AUTH_TAG[0]);
    SMR_AUTH_TAG_LEN[1] = ARRAY_SIZE(SMR_AUTH_TAG[1]);
    hseSrvResponse = HseMid_SecureBoot_UpdateSmrListAuthTag
            (
                    pSecureBootTable->pSmrEntryList, pSecureBootTable->smrEntryListSize, pSecureBootTable->smrOtaOffset,
                    SMR_AUTH_TAG[0], SMR_AUTH_TAG[1], &SMR_AUTH_TAG_LEN[0], &SMR_AUTH_TAG_LEN[1]
            );

    return hseSrvResponse;
}


void HseUsecase_SecureBoot_WriteRandomToFlash(uint32_t addr , uint32_t size, uint32_t rngSize )
{
    HseFrm_Random_GetRngNum( SMR_AUTH_TAG[0] , rngSize, HSE_RNG_CLASS_DRG3 );

    gHsePort_FlsIf.eraseApi( addr, (size / gHsePort_FlsIf.eraseSectorSize) + (size % gHsePort_FlsIf.eraseSectorSize ? 1 : 0));

    gHsePort_FlsIf.writeApi( addr, SMR_AUTH_TAG[0], rngSize );
}


/* copy active side app to passive side */
typedef struct
{
    uint8 * ram_start; /*!< Start address of section in RAM */
    uint8 * rom_start; /*!< Start address of section in ROM */
    uint8 * rom_end;   /*!< End address of section in ROM */
} Sys_CopyLayoutType;


void HseUsecase_SecureBoot_BackupOnPassivePartition(const hseMid_SecureBootTable_t* pSecureBootTable)
{
    extern uint32 __INIT_TABLE[];
    
    uint32_t SrcAddress ;
    uint32_t DestAddress ;
    uint32_t Length ;

    const Sys_CopyLayoutType * copy_layout;
    uint32 len = 0U;
    uint32 i = 0U;
    uint32_t codeEnd = 0;
    const uint32 * initTable_Ptr = (uint32 *)__INIT_TABLE;  /* for startup_cm7.o */

    /* find cfg code end */
    len = *initTable_Ptr;
    initTable_Ptr++;    /* the first word of VTABLE is __Stack_dtcm_start and second is Reset_Handler. */
    copy_layout = (const Sys_CopyLayoutType *)initTable_Ptr;
    for(i = 0; i < len; i++)
    {
        if( (uint32)copy_layout[i].rom_end > codeEnd )
        {
            codeEnd = (uint32)copy_layout[i].rom_end ;
        }
    }
    /* find code end and determine the copy destination address. */
    SrcAddress = BLOCK0_IVT_ADDRESS ;
    DestAddress = (uint32_t )( BLOCK0_IVT_ADDRESS + pSecureBootTable->smrOtaOffset ) ;
    Length  = ( codeEnd - (uint32_t)(BLOCK0_IVT_ADDRESS) ) ;
    
    /* erase the destination passive partition firstly. */
    gHsePort_FlsIf.eraseApi( DestAddress, (Length / gHsePort_FlsIf.eraseSectorSize) + (Length % gHsePort_FlsIf.eraseSectorSize ? 1 : 0) );
    /* for A/B swap, the destination is in passive and follwing block. */
    gHsePort_FlsIf.writeApi( DestAddress, (uint8_t*) SrcAddress, Length);

}



hseSrvResponse_t HseUsecase_SecureBoot_AdvancedSecureBootBothPartion(const hseMid_SecureBootTable_t* pSecureBootTable)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseMid_Attr_t tmpAttrVal = {0};

    /* manual control */
    uint8_t needErase = 0;

    /* check if already installed SMR */
    hseSrvResponse = HseMid_Admin_GetAttr( HSE_SMR_CORE_BOOT_STATUS_ATTR_ID, sizeof(tmpAttrVal.smrCoreStatus_RO) , (void*)(&tmpAttrVal), NULL);

    /* SMR not configurate, or manual reinstall */
    if( ( 0 ==  tmpAttrVal.smrCoreStatus_RO.smrEntryInstallStatus ) ||
        ( 1 == needErase )
        )
    {
        /* if not conifg secure boot SMR */

        /* 1. backup and modify IVT, if want to protect the IVT by SMR need to modify before SMR config  */

        /* backup ivt in case of update ivt failed */
        HseMid_SecureBoot_EnableSeq(DFLASH_IVT_ADDRESS, BLOCK0_IVT_ADDRESS, false);

        /* change the IVT before install smr,
         * if want to protect ivt by smr secure boot */
        HseMid_SecureBoot_EnableSeq(BLOCK0_IVT_ADDRESS + pSecureBootTable->smrOtaOffset, BLOCK0_IVT_ADDRESS + pSecureBootTable->smrOtaOffset, true);

        /*************************************************************************************************/
        /* enable secure boot on other side (active side) */
        HseMid_SecureBoot_EnableSeq(BLOCK0_IVT_ADDRESS, BLOCK0_IVT_ADDRESS, true);
        /*************************************************************************************************/

        /* 2. generate auth tag, internal for demo show case,
         * or external by server via UDS or other protocol,
         * then the auth tag need to write on flash */

        /* erase the flash for update and write auth tag  */
        gHsePort_FlsIf.eraseApi(
                                    pSecureBootTable->authTagBaseAddr + pSecureBootTable->smrOtaOffset,
                                    (pSecureBootTable->authTagBaseSize / gHsePort_FlsIf.eraseSectorSize) + (pSecureBootTable->authTagBaseSize % gHsePort_FlsIf.eraseSectorSize ? 1 : 0)
                                );

        SMR_AUTH_TAG_LEN[0] = ARRAY_SIZE(SMR_AUTH_TAG[0]);
        SMR_AUTH_TAG_LEN[1] = ARRAY_SIZE(SMR_AUTH_TAG[1]);

        hseSrvResponse = HseMid_SecureBoot_UpdateSmrListAuthTag
                (
                        pSecureBootTable->pSmrEntryList, pSecureBootTable->smrEntryListSize, pSecureBootTable->smrOtaOffset,
                        SMR_AUTH_TAG[0], SMR_AUTH_TAG[1], &SMR_AUTH_TAG_LEN[0], &SMR_AUTH_TAG_LEN[1]
                );

        /*************************************************************************************************/
        /* write the authtag on the active side */

        /* erase the flash for update and write auth tag on active side */
        gHsePort_FlsIf.eraseApi(
                                    pSecureBootTable->authTagBaseAddr,
                                    (pSecureBootTable->authTagBaseSize / gHsePort_FlsIf.eraseSectorSize) + (pSecureBootTable->authTagBaseSize % gHsePort_FlsIf.eraseSectorSize ? 1 : 0)
                                );

        SMR_AUTH_TAG_LEN[0] = ARRAY_SIZE(SMR_AUTH_TAG[0]);
        SMR_AUTH_TAG_LEN[1] = ARRAY_SIZE(SMR_AUTH_TAG[1]);

        /* OtaOffset is 0, when update active side */
        hseSrvResponse = HseMid_SecureBoot_UpdateSmrListAuthTag
                (
                        pSecureBootTable->pSmrEntryList, pSecureBootTable->smrEntryListSize, 0,
                        SMR_AUTH_TAG[0], SMR_AUTH_TAG[1], &SMR_AUTH_TAG_LEN[0], &SMR_AUTH_TAG_LEN[1]
                );
        /*************************************************************************************************/

        /* 3. config secure boot table, user can change the cfg table if need */
        hseSrvResponse = HseMid_SecureBoot_ConfigTable(pSecureBootTable);

        /* 4. update IVT to enable secure boot flow ,
         change IVT space to 8KB in linker file */
#if 0
        HseMid_SecureBoot_EnableSeq(0x00400000 + pSecureBootTable->smrOtaOffset, 0x00400000 + pSecureBootTable->smrOtaOffset, true);
#endif
    }
    else
    {

    }

    return hseSrvResponse;
}


/* HSE LIB use case requirements */
#endif


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
