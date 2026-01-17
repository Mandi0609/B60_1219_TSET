/**
*   @file    hse_host.h
*   
*   @version 1.0.0
*   @brief   HSE HOST API functions.
*   @details This file contains the HSE HOST APIs.
*
*/
/*==================================================================================================
*
*   Copyright 2020-2021 NXP.
*
*   This software is owned or controlled by NXP and may only be used strictly in accordance with
*   the applicable license terms. By expressly accepting such terms or by downloading, installing,
*   activating and/or otherwise using the software, you are agreeing that you have read, and that
*   you agree to comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain, install, activate or
*   otherwise use the software.
==================================================================================================*/

#ifndef HSE_HOST_UTEST_H
#define HSE_HOST_UTEST_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           host_utest.h
*/
#include "hse_interface.h"
#include "HsePort.h"


/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define UINT64_MAX_VAL                  0xFFFFFFFFFFFFFFFFUL
#define HSEFWFEATUREFLAG_ENABLED_VALUE  0xAABBCCDDDDCCBBAAUL

#define FXOSC_ENABLE_MAGIC_NUMBER       (0xAAAA5555u)
#define FXOSC_ENABLE_MAGIC_NUMBER_POS   (32u)
#define FXOSC_GMSEL                     (0x0cu)
#define FXOSC_GMSEL_POS                 (28u)
#define FXOSC_EOCV                      (0x9du)
#define FXOSC_EOCV_POS                  (20u)
#define FXOSC_CRYSTAL_FREQ              (16000u)
#define FXOSC_CRYSTAL_FREQ_POS          (0u)

#define UTEST_BASE_ADDRESS              0x1B000000UL
#define IVT_GMAC_FLAG_OFFSET            0x208UL
#define UID_OFFSET                      0x40UL


#define MU_REG_WRITE64(address, value)  ((*(volatile uint64_t*)(address))= (value))
#define MU_REG_READ64(address)          (*(volatile uint64_t*)(address))
#define MU_REG_READ8(address)           (*(volatile uint8_t*)(address))



/* Following macro defines chip mode
 * 1 - Lockstep operation.
 * 0 - Decoupled operation. */
#define LOCKSTEP_EN    (0)
#define LOCKSTEP_EN_CTRL_POS                    (0u)
/* From here, user should not modify the code */
#define PROGRAM_DATA1  (0x00100004)  /* UTEST_MISC DCF Control Word */
#if (LOCKSTEP_EN == 1)
    #define PROGRAM_DATA0  (0x00000101)  /* UTEST_MISC Data Word */
#elif (LOCKSTEP_EN == 0)
    #define PROGRAM_DATA0  (0x00000100)  /* UTEST_MISC Data Word */
#else
    #error "Only two options are supported for LOCKSTEP_EN: [0, 1]."
#endif

/* HSE_CLK_MODE_AND_GSKT_CTRL : hse Clock mode selection and Bypass HSE IAHB gasket control
 * in UTEST Miscellaneous Register (UTEST_MISC):dcf_client_utest_misc 30-29
 * Field description :
 * These bits control the HSE clock control and HSE_IAHB gasket operation in different clocking options as listed in field descripiton.
 * The values in different clocking options are as listed below:
    00 =  Applicable for clocking option A.
            Ratio of 1:2 in between HSE subsystem programming interface clock
            (AIPS_SLOW_CLK) and HSE module clock (HSE_CLK). HSE_IAHB gasket enabled.
    01 =  Applicable for clocking option C, D, E, E2, and F.
            Ratio of 1:2 in between HSE subsystem programming interface clock
            (AIPS_SLOW_CLK) and HSE module clock (HSE_CLK). HSE_IAHB gasket bypass.
    1x = 10b and 11b both are applicable for clocking option B in same way.
            Ratio of 1:4 in between HSE subsystem programming interface clock
            (AIPS_SLOW_CLK) and HSE module clock (HSE_CLK). HSE_IAHB gasket enabled.
 * OPTION A : HSE_CLK 80M
 * OPTION B : HSE_CLK 120M
 * */
#ifdef S32K344
#define HSE_CLK_MODE_AND_GSKT_CTRL              (0x02u) /******Option B******/
#elif S32K312
#define HSE_CLK_MODE_AND_GSKT_CTRL              (0x02u) /******Option B******/
#elif S32K358
/* TODO: The Option A+ with CORE_CLK is 240MHz (only in S32K358 and its family) is waiting to do. */
#define HSE_CLK_MODE_AND_GSKT_CTRL              (0x02u) /******Option B******/
#endif
#define HSE_CLK_MODE_AND_GSKT_CTRL_POS          (29u)
#define HSE_CLK_MODE_AND_GSKT_CTRL              (0x02u) /******Option B******/
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
                                     FUNCTION PROTOTYPES
==================================================================================================*/

/*
    Function: EnableHSEFWUsage

    @brief    Enables HSE FW usage flag in UTEST
    @detailed
 */
hseSrvResponse_t EnableHSEFWUsage(void);

bool_t checkHseFwFeatureFlagEnabled(void);

void EnableFXOSCUsage(void);

void ChangeDcfClockOption(void) ;

bool HsePort_Utest_ConfigFXOSC(
    uint8_t  FxoscEocv,
    uint8_t  FxoscGmsel,
    uint16_t FxoscCrystalFreq,
    uint32_t FxoscMagicNum
);

bool HsePort_Utest_ConfigDcfClkOpt
(
    uint8_t  HseClockOpt,
    uint32_t LockStepEn
);
#ifdef __cplusplus
}
#endif

#endif /* HSE_HOST_UTEST_H */

/** @} */
