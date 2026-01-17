/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_SecureBoot.h
* Origin Date           :   Apr 11, 2023
* Version               :   X.X.X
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
*************** INTERFACE CHANGE LIST ****************************************/
/*************** HEADER REVISION LOG *****************************************
*      Date          Version     Author         Description 
*  Apr 11, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_SecureBoot.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef MIDWARE_INC_HSEMID_SECUREBOOT_H_
#define MIDWARE_INC_HSEMID_SECUREBOOT_H_

#ifdef __cplusplus
extern "C"{
#endif


#include "HseFrm_SecureBoot_Smr.h"
#include "HseFrm_SecureBoot_Cr.h"


/****************************************************************************/

#define K344_OTA_OFFSET  (0x00200000u)
#define K312_OTA_OFFSET  (0x00100000u)
#define K3X8_OTA_OFFSET  (0x00400000u)

#if defined(S32K344)
    #define OTA_OFFSET  (0x00200000u)
#elif defined(S32K312)
    #define OTA_OFFSET  (0x00100000u)
#elif defined(S32K358)
    #define OTA_OFFSET  K3X8_OTA_OFFSET
#endif

#define IVT_BOOT_CFG_WORD_BOOT_SEQ_POS  (3UL)
#define IVT_BOOT_CFG_WORD_BOOT_SEQ      (1UL << IVT_BOOT_CFG_WORD_BOOT_SEQ_POS)
#define IVT_BOOT_CFG_WORD_PLL_ENABLE_POS  (4UL)
#define IVT_BOOT_CFG_WORD_PLL_ENABLE      (1UL << IVT_BOOT_CFG_WORD_PLL_ENABLE_POS)

#define BOOT_SMR_MAP(x)    (1<<x)

/****************************************************************************/


typedef enum
{
    ADVANCED = 1,
    SHE = 2,

}hseMid_SecureBootType_t;

typedef struct
{
    uint8_t             smrIndex;

    uint32_t            pSmrSrc;
    uint32_t            smrSize;
    uint32_t            pSmrDest;

    hseSmrConfig_t      configFlags;

    uint32_t            checkPeriod;

    hseKeyHandle_t      genKeyHandle;

    hseKeyHandle_t      authKeyHandle;
    hseAuthScheme_t     authScheme;
    uint8_t*            pInstAuthTag[2];

    #if defined(HSE_SPT_SMR_DECRYPT)
    hseSmrDecrypt_t     smrDecrypt;         /**< @brief Specifies the paramters for SMR decryption */
    #endif

    uint32_t versionOffset;
    /* if false, the pSmrSrc is not add offset, like DFlash, partial swap code flash */
    bool isSmrSrcSwap;
}hseMid_SmrEntryElem_t;

typedef struct
{
    hseMid_SecureBootType_t     type;

    hseMid_SmrEntryElem_t*      pSmrEntryList ;
    uint32_t                    smrEntryListSize;

    uint32_t                    smrOtaOffset;

    uint32_t                    authTagBaseAddr;
    uint32_t                    authTagBaseSize;

    hseCrEntry_t*               pCrEntry;
}hseMid_SecureBootTable_t;



hseSrvResponse_t HseMid_SecureBoot_ConfigTable( const hseMid_SecureBootTable_t* pTable );


#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_SECUREBOOT_H_ */
/** @} */
