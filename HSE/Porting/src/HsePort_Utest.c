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
/*===========================================================================*/

/*=============================================================================
                                        Description
=============================================================================*/
/**
 *
 */

/*=============================================================================
 *                                        INCLUDE FILES
 ============================================================================*/
#include <HsePort.h>
#include <HsePort_Mu.h>
#include <HsePort_Flash.h>
#include <HsePort_Utest.h>
#include "hse_srv_attr.h"
#include "std_typedefs.h"
#include "ToolChain_Utils.h"
#include "printf.h"
/*=============================================================================
 *                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
 ============================================================================*/


/*=============================================================================
 *                                       LOCAL MACROS
 ============================================================================*/
#if 0
#define ASSERT(condition) \
do {                      \
    if(!(condition))      \
        __asm("BKPT #0"); \
} while(0)
#else
#define ASSERT(condition)   \
    do {                    \
        if(!(condition))    \
            while(1);       \
    } while(0)
#endif
/*=============================================================================
 *                                      LOCAL CONSTANTS
 ============================================================================*/
#define RAM_ADDRESS_FOR_UTEST           0x2100F000U
#define HSE_GPR_FIRMWARE_INSTALL_STAT   (0x4039C028UL)


/* UTest DCF Record Space : 5376 Bytes
 * 0x1B000700 - 0x1B001BFF */
#define DCF_RECORD_START_ADDRESS  (0x1B000700)  /* UTEST DCF record start address */
#define DCF_RECORD_END_ADDRESS    (0x1B001B00)  /* UTEST DCF record end address */

/*=============================================================================
 *                                      LOCAL VARIABLES
 ============================================================================*/

/*=============================================================================
 *                                      GLOBAL CONSTANTS
 ============================================================================*/

/*=============================================================================
 *                                      GLOBAL VARIABLES
 ============================================================================*/
volatile uint32_t FirmwarePresent;
/*=============================================================================
 *                                   LOCAL FUNCTION PROTOTYPES
 ============================================================================*/
static uint32_t IsFirmwarePresent(void);

/*=============================================================================
 *                                       LOCAL FUNCTIONS
 ============================================================================*/
static uint32_t IsFirmwarePresent(void)
{
    FirmwarePresent = (*(volatile uint32_t *)(HSE_GPR_FIRMWARE_INSTALL_STAT)); 

    if((FirmwarePresent & 0x1) != 0x1)
    {
        return 1UL;
    }

    if((HSE_STATUS_INIT_OK & HSE_GetStatus(0)) != 0)
    {
        return 1UL;
    }
    else
    {
        return 0UL;
    }
    
}


static bool getParity(unsigned int n)
{
    bool parity = 0;
    while (n)
    {
        parity = !parity;
        n      = n & (n - 1);
    }
    return parity;
}

/*=============================================================================
 *                                       GLOBAL FUNCTIONS
 ============================================================================*/

/******************************************************************************
 * Function:    EnableHSEFWUsage
 * Description: Enables HSE FW feature by programming UTEST area
 *****************************************************************************/
hseSrvResponse_t EnableHSEFWUsage(void)
{
    Fls_CheckStatusType write_status = FLS_JOB_FAILED;

    /* copy HSE FW feature flag value in UTEST area offset 0 */
    MU_REG_WRITE64(RAM_ADDRESS_FOR_UTEST, HSEFWFEATUREFLAG_ENABLED_VALUE);
    write_status = gHsePort_FlsIf.writeApi(
            (uint32_t )UTEST_BASE_ADDRESS,
            (uint8_t* )RAM_ADDRESS_FOR_UTEST,
            (uint32_t)8U );
    /* check if flash write was successful else will be stuck */
    ASSERT( write_status == FLS_JOB_OK );
    return HSE_SRV_RSP_OK;
}

/******************************************************************************
 * Function:    checkHseFwFeatureFlagEnabled
 * Description: Verifies whether hse fw feature flag is already enabled or not
 *****************************************************************************/
bool_t checkHseFwFeatureFlagEnabled(void)
{
    bool_t fw_enabled = FALSE;
    uint64_t default_val = UINT64_MAX_VAL;

    while(1UL != IsFirmwarePresent());	

    uint64_t hsefwfeatureflag = MU_REG_READ64(UTEST_BASE_ADDRESS);

    /* check the default value */
    if(FALSE != MEMCMP((void *)&hsefwfeatureflag, (void *)&default_val, 0x8U))
    {
        fw_enabled = TRUE;
    }
    return fw_enabled;
}
#if 0
void EnableFXOSCUsage(void)
{
    Fls_CheckStatusType write_status = FLS_JOB_FAILED;
    uint64_t* FxoscValAddr = (uint64_t*)(UTEST_BASE_ADDRESS+0x50u) ;
    /* check if fxosc is enabled */
    if( FXOSC_ENABLE_MAGIC_NUMBER == (uint32_t)( ((uint64_t)(*FxoscValAddr)) >> 32u ) )
    {
        return ;
    }

    /* copy HSE FW feature flag value in UTEST area offset 0 */
    uint64_t WriteValue = 0;
    WriteValue |= ( (uint64_t)FXOSC_ENABLE_MAGIC_NUMBER << FXOSC_ENABLE_MAGIC_NUMBER_POS ) ;
    WriteValue |= ( (uint64_t)FXOSC_GMSEL << FXOSC_GMSEL_POS ) ;
    WriteValue |= ( (uint64_t)FXOSC_EOCV << FXOSC_EOCV_POS ) ;
    WriteValue |= ( (uint64_t)FXOSC_CRYSTAL_FREQ << FXOSC_CRYSTAL_FREQ_POS ) ;

    write_status = gHsePort_FlsIf.writeApi(
            (uint32_t )(UTEST_BASE_ADDRESS+0x50u),
            (uint8_t* )(&WriteValue),
            (uint32_t)8U );
    /* check if flash write was successful else will be stuck */
    ASSERT( write_status == FLS_JOB_OK );
}
#endif
bool HsePort_Utest_ConfigFXOSC
(
    uint8_t  FxoscEocv,
    uint8_t  FxoscGmsel,
    uint16_t FxoscCrystalFreq,
    uint32_t FxoscMagicNum
)
{
    bool RetVal = true;
    Fls_CheckStatusType write_status = FLS_JOB_FAILED;
    uint64_t* FxoscValAddr = (uint64_t*)(UTEST_BASE_ADDRESS+0x50u) ;
    /* check if fxosc is enabled */
    if( FxoscMagicNum == (uint32_t)( ((uint64_t)(*FxoscValAddr)) >> 32u ) )
    {
        RetVal = true;
        return RetVal;
    }

    /* copy HSE FW feature flag value in UTEST area offset 0 */
    uint64_t WriteValue = 0;
    WriteValue |= ( (uint64_t)FxoscMagicNum << FXOSC_ENABLE_MAGIC_NUMBER_POS ) ;
    WriteValue |= ( (uint64_t)FxoscGmsel << FXOSC_GMSEL_POS ) ;
    WriteValue |= ( (uint64_t)FxoscEocv << FXOSC_EOCV_POS ) ;
    WriteValue |= ( (uint64_t)FxoscCrystalFreq << FXOSC_CRYSTAL_FREQ_POS ) ;

    write_status = gHsePort_FlsIf.writeApi(
            (uint32_t )(UTEST_BASE_ADDRESS+0x50u),
            (uint8_t* )(&WriteValue),
            (uint32_t)8U );
    /* check if flash write was successful else will be stuck */
    ASSERT( write_status == FLS_JOB_OK );
    if(write_status == FLS_JOB_OK)
    {
        RetVal = true;
    }
    else
    {
        RetVal = false;
    }

    return RetVal;
}
#if 0
void ChangeDcfClockOption(void)
{
    Fls_CheckStatusType write_status = FLS_JOB_FAILED;
    uint32_t *DCF_Ptr;

    /* UTEST Miscellaneous Register */
    uint32_t utest_misc_dcf[2] = {
                              (uint32_t) PROGRAM_DATA0, /* DCF Data word    8h [0:31]  */
                              (uint32_t) PROGRAM_DATA1 /* DCF Control word Ch [32:63] */
                             };

    utest_misc_dcf[0] |= ( (uint32_t)HSE_CLK_MODE_AND_GSKT_CTRL << HSE_CLK_MODE_AND_GSKT_CTRL_POS ) ;

    DCF_Ptr = ( uint32_t *)DCF_RECORD_START_ADDRESS;
    while (DCF_Ptr < ( uint32_t *)DCF_RECORD_END_ADDRESS)
    {
        /* halt if there is a record , avoid write again */
        if( (*DCF_Ptr == utest_misc_dcf[0]) && ( *(DCF_Ptr+1) == utest_misc_dcf[1] ) )
        {
            if(( *(DCF_Ptr+2) == 0xFFFFFFFFu ) && ( *(DCF_Ptr+3) == 0xFFFFFFFFu ))
            {
                ASSERT(0);
            }
        }

        if( ( *DCF_Ptr == 0xFFFFFFFFu ) && ( *(DCF_Ptr+1) == 0xFFFFFFFFu ) )
        {
            write_status = gHsePort_FlsIf.writeApi(
                    (uint32_t )(DCF_Ptr),
                    (uint8_t* )utest_misc_dcf,
                    (uint32_t)sizeof(utest_misc_dcf) );

            if ( FLS_JOB_OK == write_status )
            {
                /* DCF record programming was successful */
                break ;
            }
            else
            {
                ASSERT( write_status == FLS_JOB_OK );
            }
        }
        DCF_Ptr++;
    }
}
#endif
bool HsePort_Utest_ConfigDcfClkOpt
(
    uint8_t  HseClockOpt,
    uint32_t LockStepEn
)
{
    bool RetVal = true;
    Fls_CheckStatusType write_status = FLS_JOB_FAILED;
    uint32_t *DCF_Ptr;

    /* UTEST Miscellaneous Register */
    uint32_t utest_misc_dcf[2] = {
                              (uint32_t) PROGRAM_DATA0, /* DCF Data word    8h [0:31]  */
                              (uint32_t) PROGRAM_DATA1 /* DCF Control word Ch [32:63] */
                             };

    utest_misc_dcf[0] |= ( (uint32_t)LockStepEn << LOCKSTEP_EN_CTRL_POS ) ;
    utest_misc_dcf[0] |= ( (uint32_t)HseClockOpt << HSE_CLK_MODE_AND_GSKT_CTRL_POS ) ;

    uint32_t parity_bit = (getParity(utest_misc_dcf[0])) << 1 ;

    utest_misc_dcf[1] |= ( parity_bit ) ;

    DCF_Ptr = ( uint32_t *)DCF_RECORD_START_ADDRESS;
    while (DCF_Ptr < ( uint32_t *)DCF_RECORD_END_ADDRESS)
    {
        /* halt if there is a record , avoid write again */
        if( (*DCF_Ptr == utest_misc_dcf[0]) && ( *(DCF_Ptr+1) == utest_misc_dcf[1] ) )
        {
            if(( *(DCF_Ptr+2) == 0xFFFFFFFFu ) && ( *(DCF_Ptr+3) == 0xFFFFFFFFu ))
            {
                /* DCF record programming was successful */
                RetVal = true;
                break ;
            }
        }

        if( ( *DCF_Ptr == 0xFFFFFFFFu ) && ( *(DCF_Ptr+1) == 0xFFFFFFFFu ) )
        {
            write_status = gHsePort_FlsIf.writeApi(
                    (uint32_t )(DCF_Ptr),
                    (uint8_t* )utest_misc_dcf,
                    (uint32_t)sizeof(utest_misc_dcf) );

            if ( FLS_JOB_OK == write_status )
            {
                /* DCF record programming was successful */
                RetVal = true;
                break ;
            }
            else
            {
                RetVal = false;
            }
        }
        DCF_Ptr++;
    }

    return RetVal;
}


