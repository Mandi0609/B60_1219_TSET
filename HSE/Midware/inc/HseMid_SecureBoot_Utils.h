/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_SecureBoot_Utils.h
* Origin Date           :   Apr 18, 2023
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
*  Apr 18, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMid_SecureBoot_Utils.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef MIDWARE_INC_HSEMID_SECUREBOOT_UTILS_H_
#define MIDWARE_INC_HSEMID_SECUREBOOT_UTILS_H_

#ifdef __cplusplus
extern "C"{
#endif
#include "HseMid_SecureBoot.h"


typedef struct
{
    /*00h*/    uint32_t IVT_header;            /**< @brief IVT header marker */

    /*04h*/    uint32_t bootCfgWord;           /**< @brief Boot Configuration Word */

    /*08h*/    uint32_t reserved1;             /**< @brief 4 bytes reserved */

    /*0ch*/    uint32_t pAppImg_addr_0;        /**< @brief Application address for Boot Target 0 */

    /*10h*/    uint32_t reserved2;             /**< @brief 4 bytes reserved */

    /*14h*/    uint32_t pAppImg_addr_1;        /**< @brief Application address for Boot Target 1 */

    /*18h*/    uint32_t reserved3[2];             /**< @brief 4 bytes reserved */
    /*1ch*/
    /*20h*/    uint32_t pXRDC_Config;              /**< @brief XRDC configuration */

    /*24h*/    uint32_t LCCfgWord;             /**< @brief Life-Cycle configuration word */

    /*28h*/    uint32_t reserved4;

    /*2ch*/    uint32_t pHSE;                  /**< @brief pointer to HSE image */

    /*30h*/    uint32_t AppBL;                  /**< @brief 192 bytes reserved */

    /*34h*/    uint32_t reserved5[1];         /**< @brief 192 bytes reserved */

    /*38h*/    uint32_t AppBL_backup;          /**< @brief 192 bytes reserved */

    /*3ch*/    uint32_t reserved6[45];         /**< @brief 192 bytes reserved */

    /*F0h*/    uint32_t GMAC[4];               /**< @brief GMAC TAG over the IVT image */
} HseMid_IVT_t;

hseSrvResponse_t HseMid_SecureBoot_GenerateSmrElemAuthTag( hseMid_SmrEntryElem_t* pSmrEntryElem, const uint32_t smrOtaOffset,
        uint8_t* pMem_0, uint8_t* pMem_1, uint32_t* pMemSize_0, uint32_t* pMemSize_1);

hseSrvResponse_t HseMid_SecureBoot_WriteSmrElemAuthTag( const hseMid_SmrEntryElem_t* pSmrEntryElem, const uint32_t smrOtaOffset,
        uint8_t* pMem_0, uint8_t* pMem_1, uint32_t* pMemSize_0, uint32_t* pMemSize_1);

    /* 1. generate auth tag, internal for demo show case,
     * or external by server via UDS or other protocol,
     * then the auth tag need to write on flash */
hseSrvResponse_t HseMid_SecureBoot_UpdateSmrListAuthTag
(
        const hseMid_SmrEntryElem_t* pSmrEntryElem, const uint32_t smrElemSize, const uint32_t smrOtaOffset,
        uint8_t* pMem_0, uint8_t* pMem_1, uint32_t* pMemSize_0, uint32_t* pMemSize_1
);

hseSrvResponse_t HseMid_SecureBoot_EnableSeq( uint32_t UpdateAddress , uint32_t SourceAddress , bool isEnableSecureBoot );



#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_SECUREBOOT_UTILS_H_ */
/** @} */
