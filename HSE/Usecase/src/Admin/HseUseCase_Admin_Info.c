/*******************************************************************************
* Project               :   HseLib_KeyMgmt_ImportKey
* Filename              :   HseMidware_Info.c
* Origin Date           :   Feb 22, 2023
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
*  Feb 22, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseMidware_Info.c 
 */

#ifdef __cplusplus
extern "C"{
#endif

#include "HseUsecase_Common.h"


/*
 the HSE LIB midware Attr will copy the input/output data in/out to the non-cacheable ram,
 so the address of SetAttr/GetAttr function don't need to put in non-cacheable ram,
 but the other service still need put the temp var/data address in the non-cacheable ram
*/
#if 0
#define CRYPTO_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"
hseMid_Attr_t getAttrVal;
#define CRYPTO_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"
#endif

const char hse_status_list[][40] = {
        "",
        "HSE_SHE_STATUS_SECURE_BOOT",
        "HSE_SHE_STATUS_SECURE_BOOT_INIT",
        "HSE_SHE_STATUS_SECURE_BOOT_FINISHED",
        "HSE_SHE_STATUS_SECURE_BOOT_OK",
        "HSE_STATUS_RNG_INIT_OK",
        "HSE_STATUS_HOST_DEBUGGER_ACTIVE",
        "HSE_STATUS_HSE_DEBUGGER_ACTIVE",
        "HSE_STATUS_INIT_OK",
        "HSE_STATUS_INSTALL_OK",
        "HSE_STATUS_BOOT_OK",
        "HSE_STATUS_CUST_SUPER_USER",
        "HSE_STATUS_OEM_SUPER_USER",
        "HSE_STATUS_FW_UPDATE_IN_PROGRESS",
        "",
        "",
    };



#ifndef HSE_GPR_3_ADDR
#define HSE_GPR_3_ADDR          (0x4039C028u)
#endif

const char hse_gpr3_list[][60] = {
        "HSE FW is present",
        "MU ready for SBAF Handshake",
        "HSE FW from code flash area is erased by SBAF Handshake",
        "HSE FW from Data flash area is erased by SBAF Handshake",
        "No HSE FW due to Erase performed by SBAF Handshake",
        "cores booted in Recovery mode",
        "Reserved for HSE",
        "SBAF verifies the IVT with random(1)/fixed(0) IV",
    };



const uint8_t hse_fw_version[] = HSE_FW_VERSION;


#define CONFIGURATION_GPR_GET_RAMPR_SECURE_SIZE(x)  (((uint32_t)(((uint32_t)(x)) & CONFIGURATION_GPR_CONFIG_RAMPR_SECURE_SIZE_MASK)) >> CONFIGURATION_GPR_CONFIG_RAMPR_SECURE_SIZE_SHIFT)
#define CONFIGURATION_GPR_GET_CFPRL_SECURE_SIZE(x)  (((uint32_t)(((uint32_t)(x)) & CONFIGURATION_GPR_CONFIG_CFPRL_SECURE_SIZE_MASK)) >> CONFIGURATION_GPR_CONFIG_CFPRL_SECURE_SIZE_SHIFT)
#define CONFIGURATION_GPR_GET_CFPRH_SECURE_SIZE(x)  (((uint32_t)(((uint32_t)(x)) & CONFIGURATION_GPR_CONFIG_CFPRH_SECURE_SIZE_MASK)) >> CONFIGURATION_GPR_CONFIG_CFPRH_SECURE_SIZE_SHIFT)
#define CONFIGURATION_GPR_GET_DFPR_SECURE_SIZE(x)   (((uint32_t)(((uint32_t)(x)) & CONFIGURATION_GPR_CONFIG_DFPR_SECURE_SIZE_MASK)) >> CONFIGURATION_GPR_CONFIG_DFPR_SECURE_SIZE_SHIFT)



/* HSE-FW type , interface , A or B side , etc */
void HseUsecase_Admin_OutputHseInfo(void)
{
    hseStatus_t HseStatus;
    hseSrvResponse_t hseSrvResponse;

    /*
     the HSE LIB midware Attr will copy the input/output data in/out to the non-cacheable ram,
     so the address of SetAttr/GetAttr function don't need to put in non-cacheable ram,
     but the other service still need put the temp var/data address in the non-cacheable ram
    */
    hseMid_Attr_t getAttrVal;

    (void) HseStatus;
    (void) hseSrvResponse;

    /* HSE FW version , interface version */
    hseSrvResponse = HseMid_Admin_GetAttr(HSE_FW_VERSION_ATTR_ID, sizeof(getAttrVal.fwVersion_RO), &getAttrVal, NULL);

    PRINTF("\r\n Hse Firmware Version \t: %d.%d.%d.%d.%d.%d , %s\r\n",
            getAttrVal.fwVersion_RO.reserved, getAttrVal.fwVersion_RO.socTypeId, getAttrVal.fwVersion_RO.fwTypeId,
            getAttrVal.fwVersion_RO.majorVersion, getAttrVal.fwVersion_RO.minorVersion, getAttrVal.fwVersion_RO.patchVersion,
            ( 0 == getAttrVal.fwVersion_RO.reserved )? "full mem":"AB swap");

    PRINTF(" HSE Interface Version \t: %d.%d.%d.%d.%d.%d \r\n " ,
            hse_fw_version[0],hse_fw_version[1],hse_fw_version[2],
            hse_fw_version[3],hse_fw_version[4],hse_fw_version[5] );
    /* HSE FW version , interface version */

    /* if using HSE FW ab swap */
    if(1 == getAttrVal.fwVersion_RO.reserved)
    {
        uint32_t DCMStat = 0u;
        uint8_t DCMOTAR = 0u; //0 -- low address, 1 -- high address
        uint8_t DCMOTAA = 0u; //0 -- inactive, 1 -- active

        DCMStat = IP_DCM->DCMSTAT;
        /* DCM_DCMSTAT_DCMOTAA_MASK */
        if(DCMStat & (1 << 16))
        {
            DCMOTAA = 1u;
        }
        /* DCM_DCMSTAT_DCMOTAR_MASK */
        /* low address,
         * for K3x4 flash block 0,1 is active
         * for K3x2 flash block 0 is active
         */
        /* high address,
         * for K3x4 flash block 2,3 is active
         * for K3x2 flash block 1 is active
         */
        if(DCMStat & (1 << 17))
        {
            DCMOTAR = 1u;
        }

        PRINTF("\r\n AB_SWAP Active State \t: %s ,\r\n AB_SWAP Active Region \t: %s \r\n ", (1 == DCMOTAA ? "Active" : "Inactive"),
                (1 == DCMOTAR ? "High address, flash block 2,3(K3x4) / 1(K3x2) " : "Low address, flash block 0,1(K3x4) / 0(K3x2) "));

    }


    /* HSE FW secure memory (inaccessible areas) - CONFIGURATION_GPR */
    PRINTF("\r\n HSE FW secure memory (inaccessible areas) - CONFIGURATION_GPR \r\n");

    /* CONFIG_RAMPR - Configuration RAM Protected Region */
    /* SizeSecure size region (in bytes) for PRAM1. This is 32-byte-aligned to ensure alignment with cache lines. */
    PRINTF(" SRAM \t\t\t\t: %0x (RAMPR) \t -> %d \t* 32B \t = %d KB \r\n",
            CONFIGURATION_GPR_GET_RAMPR_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_RAMPR ),
            CONFIGURATION_GPR_GET_RAMPR_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_RAMPR ),
            CONFIGURATION_GPR_GET_RAMPR_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_RAMPR ) * 32 / 1024
            );

    /* CONFIG_CFPRL - Configuration Code Flash Memory Active Block */
    /* Flash memory active block secure size in bytes to align to 8 KB (sector) aligned write. */
    PRINTF(" PFLASH(low addr) \t: %0x (CFPRL) \t -> %d \t* 8KB \t = %d KB \r\n",
            CONFIGURATION_GPR_GET_CFPRL_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_CFPRL ),
            CONFIGURATION_GPR_GET_CFPRL_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_CFPRL ),
            CONFIGURATION_GPR_GET_CFPRL_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_CFPRL ) * 8
            );

    /* CONFIG_CFPRH - Configuration Code Flash Memory Passive Block */
    /* Secure size region (in bytes) for flash memory passive block for alignment with 8 KB (sector) aligned writes. */
    PRINTF(" PFLASH(high addr) \t: %0x (CFPRH) \t -> %d \t* 8KB \t = %d KB \r\n",
            CONFIGURATION_GPR_GET_CFPRH_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_CFPRH ),
            CONFIGURATION_GPR_GET_CFPRH_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_CFPRH ),
            CONFIGURATION_GPR_GET_CFPRH_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_CFPRH ) * 8
            );

    /* CONFIG_DFPR - Configuration Data Flash Memory Protected Region */
    /* Secure size region (in bytes) for data flash memory aligned to 8KB (sector) aligned writes. */
    PRINTF(" DFLASH   \t\t   \t: %0x (DFPR) \t -> %d \t* 8KB \t = %d KB \r\n",
            CONFIGURATION_GPR_GET_DFPR_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_DFPR ),
            CONFIGURATION_GPR_GET_DFPR_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_DFPR ),
            CONFIGURATION_GPR_GET_DFPR_SECURE_SIZE( IP_CONFIGURATION_GPR->CONFIG_DFPR ) * 8
            );


    /* check flash ecc error */
#if 1
    /* bool isEccErr = C40_Ip_pFlashBaseAddress->MCRS & (FLASH_MCRS_EER_MASK); */
    volatile bool isEccErr = HsePort_Flash_CheckEccError();

    if( true == isEccErr )
    {
        PRINTF("\r\n C40 Flash MCRS \t: %0b \r\n", C40_Ip_pFlashBaseAddress->MCRS );

        volatile uint32_t eccErrAdr = HsePort_Flash_GetEccErrorAddr();

        PRINTF("\r\n C40 Flash ADR  \t: %0x \r\n", eccErrAdr );
    }
    else
    {
        PRINTF("\r\n C40 Flash not detected ecc error \r\n" );
    }
#endif
    /* check flash ecc error */


    /* HSE status */
    HseStatus = HSE_GetStatus(0);
    PRINTF("\r\n HseStatus \t: %0b \r\n", HseStatus);

    /* out put HSE status detail */
#if 1
    for (uint8_t i = 0U; i < 16U; ++i)
    {
        PRINTF("\tbit %d\t: %d %s\r\n",
                i,
                ( HSE_CheckStatus(1<<i) ? 1 : 0),
                ( 0 != STRLEN(hse_status_list[i]) ? hse_status_list[i] : "RFU")
                );
    }
#endif
    /* HSE status */


    /* HSE GPR 3 status */
    volatile uint32_t HseGprVal;
    HseGprVal = *( (uint32_t*)HSE_GPR_3_ADDR );
    PRINTF("\r\n HseGpr3Val : %0b \r\n", HseGprVal);

    /* out put HSE status detail */
#if 1
    for (uint8_t i = 0U; i < 8U; ++i)
    {
        PRINTF("\tbit %d\t: %d %s\r\n",
                i,
                ( (HseGprVal & (1<<i)) ? 1 : 0),
                ( 0 != STRLEN(hse_gpr3_list[i]) ? hse_gpr3_list[i] : "RFU")
                );
    }
#endif
    /* HSE GPR 3 status */


    /* HSE secure boot status */
    hseSrvResponse = HseMid_Admin_GetAttr(HSE_SMR_CORE_BOOT_STATUS_ATTR_ID, sizeof(getAttrVal.smrCoreStatus_RO), &getAttrVal, NULL);

    PRINTF( "\r\n hseAttrSmrCoreStatus \t:" );

    PRINTF( "\r\n smrEntryInstallStatus \t: %0b ",
            getAttrVal.smrCoreStatus_RO.smrEntryInstallStatus );

    PRINTF( "\r\n smrStatus[1] \t\t\t: %0b \t smrStatus[0] \t\t\t: %0b ",
            getAttrVal.smrCoreStatus_RO.smrStatus[1], getAttrVal.smrCoreStatus_RO.smrStatus[0]);

    PRINTF( "\r\n smrCoreStatus[1] \t\t: %0b \t smrCoreStatus[0] \t\t: %0b \r\n",
            getAttrVal.smrCoreStatus_RO.coreBootStatus[1], getAttrVal.smrCoreStatus_RO.coreBootStatus[0]);

    /* HSE secure boot status */
}



#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
