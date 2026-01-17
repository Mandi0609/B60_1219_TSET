/*******************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseUseCase_SecureDebug_FwInstalled.c
* Origin Date           :   Jan 23, 2024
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
*
*      Date          Version     Author         Description 
*  Jan 23, 2024			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HseUseCase_SecureDebug_FwInstalled.c
 */

#ifdef __cplusplus
extern "C"{
#endif



/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "HseUsecase_Common.h"

/* HSE LIB use case requirements */
#if defined (USECASE_INC_HSEUSECASE_GLOBALVAR_H_)       && \
    defined (CONFIG_INC_HSECFG_KEYLIST_TEMPLATE_H_)     && \
    defined (CONFIG_INC_HSECFG_KEYVAL_TEMPLATE_H_)


/*==================================================================================================
 *                                       LOCAL MACROS
 * ===============================================================================================*/
#define  ADKP_LENGTH            (16U)
#define  MU_INSTANCE_0          (0U )
#define  HSE_STATUS_NUMBER      (16U)
#define  ADVANCE_LC_TO_OEMPROD  (0U )
#define  ADVANCE_LC_TO_INFIELD  (0U )
#define  ENABLE_PROGRAM_ADKP    (0U )
#define  FORMAT_KEY_CATALPG     (1U )

#define  CUST_SUPER_USER_MODE(hseStatus) \
         ( HSE_STATUS_CUST_SUPER_USER == \
         (hseStatus & (HSE_STATUS_CUST_SUPER_USER|HSE_STATUS_OEM_SUPER_USER)))
#define  OEM_SUPER_USER_MODE(hseStatus) \
         (HSE_STATUS_OEM_SUPER_USER == \
         (hseStatus & (HSE_STATUS_CUST_SUPER_USER|HSE_STATUS_OEM_SUPER_USER)))
#define  IN_FIELD_USER_MODE(hseStatus) \
         (0UL == (hseStatus & (HSE_STATUS_CUST_SUPER_USER|HSE_STATUS_OEM_SUPER_USER)))


/*==================================================================================================
 *                                      LOCAL CONSTANTS
 * ===============================================================================================*/
const char * program_info      = {"CFG"};
const char * hseStatus_info[]  = {"RFU                   \r\n",
                                  "SECURE_BOOT           \r\n",
                                  "SECURE_BOOT_INIT      \r\n",
                                  "SECURE_BOOT_FINISHED  \r\n",
                                  "SECURE_BOOT_OK        \r\n",
                                  "RNG_INIT_OK           \r\n",
                                  "HOST_DEBUGGER_ACTIVE  \r\n",
                                  "HSE_DEBUGGER_ACTIVE   \r\n",
                                  "INIT_OK               \r\n",
                                  "INSTALL_OK            \r\n",
                                  "BOOT_OK               \r\n",
                                  "CUST_SUPER_USER       \r\n",
                                  "OEM_SUPER_USER        \r\n",
                                  "FW_UPDATE_IN_PROGRESS \r\n",
                                  "RFU                   \r\n",
                                  "RFU                   \r\n"};


/*==================================================================================================
 *                                      LOCAL VARIABLES
 * ===============================================================================================*/
/* const var don't need put in non-cacheable ram */
const uint8_t gAdkp[16U] =
{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f};

#define CRYPTO_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"

/*
 the HSE LIB midware Attr will copy the input/output data in/out to the non-cacheable ram,
 so the address of SetAttr/GetAttr function don't need to put in non-cacheable ram,
 but the other service still need put the temp var/data address in the non-cacheable ram
*/
hseMid_Attr_t gGetAttrVal;
hseMid_Attr_t gSetAttrVal;

#define CRYPTO_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Crypto_MemMap.h"


/*==================================================================================================
 *                                 LOCAL FUNCTION PROTOTYPES
 * ===============================================================================================*/
void HseUseCase_SecureDebug_GetHseFwInfo(void);
void HseUseCase_SecureDebug_CustDel_Task(void);
void HseUseCase_SecureDebug_OemProd_Task(void);
void HseUseCase_SecureDebug_InField_Task(void);


/*==================================================================================================
 *                                      LOCAL FUNCTIONS
 * ===============================================================================================*/
hseSrvResponse_t HseUseCase_SecureDebug_FwInstalled(void)
{
    hseStatus_t hseStatus;

    hseStatus = HSE_GetStatus(MU_INSTANCE_0);

    if( CUST_SUPER_USER_MODE(hseStatus) )
    {
        HseUseCase_SecureDebug_CustDel_Task();
    }
    else if( OEM_SUPER_USER_MODE(hseStatus) )
    {
        HseUseCase_SecureDebug_OemProd_Task();
    }
    else if( IN_FIELD_USER_MODE(hseStatus) )
    {
        HseUseCase_SecureDebug_InField_Task();
    }

    return HSE_SRV_RSP_OK;
}

/***************************************************************************************************
 * Function   : HseUseCase_SecureDebug_CustDel_Task
 * Description: The work which needs to be completed in CUST_DEL LC(most of the HSE configurations)
 **************************************************************************************************/
void HseUseCase_SecureDebug_CustDel_Task(void)
{
    bool_t           setStartAsCustUser = FALSE; /* Host start with User rights in CUST_DEL */
    bool_t           setEnableAdkm      = FALSE; /* ADKP diversified with UID before write  */
    bool_t           setCrMode          = FALSE; /* Configure Challenge Response auth_mode  */
    hseSrvResponse_t srvResponse        = HSE_SRV_RSP_GENERAL_ERROR;

    while( 0 == (HSE_STATUS_INIT_OK & HSE_GetStatus(MU_INSTANCE_0)) ) {}

    HseUseCase_SecureDebug_GetHseFwInfo();
    ASSERT(HSE_SRV_RSP_OK == srvResponse);

#if FORMAT_KEY_CATALPG
    /* Without this, the LC advancement will return NOT_ALLOWED */
    if( FALSE == HSE_CheckStatus(HSE_STATUS_INSTALL_OK) )
    {
        srvResponse = HseFrm_Key_FormatCatalogs( gHseKeyCfg_NvmCatalog, gHseKeyCfg_RamCatalog );
        ASSERT(HSE_SRV_RSP_OK == srvResponse);
    }
#endif

    /************ Configure UID diversification (OTP) ***********/
    /* Must be executed in CUST_DEL LC before programming ADKP, *
     * Note: enableADKm is OTP_ATTR, startAsUser is NVM_RW_ATTR */
    srvResponse = HseMid_Admin_GetAttr( HSE_EXTEND_CUST_SECURITY_POLICY_ATTR_ID, sizeof(hseAttrExtendCustSecurityPolicy_t), (void *)&gGetAttrVal, NULL );
    ASSERT(HSE_SRV_RSP_OK == srvResponse);

    if( (FALSE == gGetAttrVal.extendCustSecurityPolicy_OTP_NVM_RW.enableADKm) && (TRUE == setEnableAdkm))
    {
        gSetAttrVal.extendCustSecurityPolicy_OTP_NVM_RW.enableADKm  = setEnableAdkm;
        gSetAttrVal.extendCustSecurityPolicy_OTP_NVM_RW.startAsUser = setStartAsCustUser;

        srvResponse = HseMid_Admin_SetAttr( HSE_EXTEND_CUST_SECURITY_POLICY_ATTR_ID, sizeof(hseAttrExtendCustSecurityPolicy_t), (void *)&gSetAttrVal, NULL );
        ASSERT(HSE_SRV_RSP_OK == srvResponse);
    }

    /******************** Program ADKP (OTP) ********************/
    /* Program ADKP at the UTEST used for device with    HSE FW */
    if( HSE_SRV_RSP_NOT_ALLOWED == HseMid_Admin_GetAttr( HSE_APP_DEBUG_KEY_ATTR_ID, sizeof(hseAttrApplDebugKey_t), (void *)&gGetAttrVal, NULL ) )
    {
#if ENABLE_PROGRAM_ADKP
        srvResponse = HseMid_Admin_SetAttr( HSE_APP_DEBUG_KEY_ATTR_ID, sizeof(hseAttrApplDebugKey_t), (void *)&gAdkp, NULL );
        ASSERT(HSE_SRV_RSP_OK == srvResponse);
#endif
    }

    /********** Configure Challenge Response mode (OTP) *********/
    srvResponse = HseMid_Admin_GetAttr( HSE_DEBUG_AUTH_MODE_ATTR_ID, sizeof(hseAttrDebugAuthMode_t), (void *)&gGetAttrVal, NULL );
    ASSERT(HSE_SRV_RSP_OK == srvResponse);

    if( (HSE_DEBUG_AUTH_MODE_PW == gGetAttrVal.debugAuthMode_OTP) && (TRUE == setCrMode) )
    {
        gSetAttrVal.debugAuthMode_OTP = HSE_DEBUG_AUTH_MODE_CR;

        srvResponse = HseMid_Admin_SetAttr( HSE_DEBUG_AUTH_MODE_ATTR_ID, sizeof(hseAttrDebugAuthMode_t), (void *)&gSetAttrVal, NULL );
        ASSERT(HSE_SRV_RSP_OK == srvResponse);
    }

#if ADVANCE_LC_TO_OEMPROD
    /********** Advance LC (OTP and Valid after Reset) **********/
    srvResponse = HseMid_Admin_GetAttr( HSE_SECURE_LIFECYCLE_ATTR_ID, sizeof(hseAttrSecureLifecycle_t), (void *)&gGetAttrVal, NULL );
    ASSERT(HSE_SRV_RSP_OK == srvResponse);

    if( HSE_LC_CUST_DEL == gGetAttrVal.lifecycle_OTP_ADVANCE )
    {
        gSetAttrVal.lifecycle_OTP_ADVANCE = HSE_LC_OEM_PROD;

        srvResponse = HseMid_Admin_SetAttr( HSE_SECURE_LIFECYCLE_ATTR_ID, sizeof(hseAttrSecureLifecycle_t), (void *)&gSetAttrVal, NULL );
        ASSERT(HSE_SRV_RSP_OK == srvResponse);
    }

    PRINTF("\r\n The HSE configuration in CUST_DEL LC has been completed, please advance to OEM_PROD LC. \r\n");

    /* The LC advancement takes effect after a functional reset */
    Power_Ip_MC_ME_SocTriggerResetEvent(POWER_IP_FUNC_RESET_MODE);
#endif
}

/***************************************************************************************************
 * Function:    HseUseCase_SecureDebug_OemProd_Task
 * Description: The work which needs to be completed in OEM_PROD LC(some of the HSE configurations)
 **************************************************************************************************/
void HseUseCase_SecureDebug_OemProd_Task(void)
{
    hseSrvResponse_t srvResponse = HSE_SRV_RSP_GENERAL_ERROR;

    while( 0 == (HSE_STATUS_INIT_OK & HSE_GetStatus(MU_INSTANCE_0)) ) {}

    HseUseCase_SecureDebug_GetHseFwInfo();
    ASSERT(HSE_SRV_RSP_OK == srvResponse);

#if ADVANCE_LC_TO_INFIELD
    /********** Advance LC (OTP and Valid after Reset) **********/
    srvResponse = HseMid_Admin_GetAttr( HSE_SECURE_LIFECYCLE_ATTR_ID, sizeof(hseAttrSecureLifecycle_t), (void *)&gGetAttrVal, NULL );
    ASSERT(HSE_SRV_RSP_OK == srvResponse);

    if( (HSE_LC_OEM_PROD == gGetAttrVal.lifecycle_OTP_ADVANCE) )
    {
        gSetAttrVal.lifecycle_OTP_ADVANCE = HSE_LC_IN_FIELD;

        srvResponse = HseMid_Admin_SetAttr( HSE_SECURE_LIFECYCLE_ATTR_ID, sizeof(hseAttrSecureLifecycle_t), (void *)&gSetAttrVal, NULL );
        ASSERT(HSE_SRV_RSP_OK == srvResponse);
    }

    PRINTF("\r\n The HSE configuration in OEM_PROD LC has been completed, please advance to IN_FIELD LC. \r\n");

    /* The LC advancement takes effect after a functional reset */
    Power_Ip_MC_ME_SocTriggerResetEvent(POWER_IP_FUNC_RESET_MODE);
#endif
}

/***************************************************************************************************
 * Function:    HseUseCase_SecureDebug_InField_Task
 * Description: The work which needs to be completed in IN_FIELD LC(none of the HSE configurations)
 **************************************************************************************************/
void HseUseCase_SecureDebug_InField_Task(void)
{
    hseSrvResponse_t srvResponse = HSE_SRV_RSP_GENERAL_ERROR;

    while( 0 == (HSE_STATUS_INIT_OK & HSE_GetStatus(MU_INSTANCE_0)) ) {}

    HseUseCase_SecureDebug_GetHseFwInfo();
    ASSERT(HSE_SRV_RSP_OK == srvResponse);

    PRINTF("\r\n The HSE configuration in CUST_DEL&OEM_PROD LC has been completed, currently is in IN_FIELD LC. \r\n");
}

/***************************************************************************************************
 * Function:    HseUseCase_SecureDebug_GetHseFwInfo
 * Description: Acquire and print the HSE related information(FW Version, Life Cycle, Secure Boot)
 **************************************************************************************************/
void HseUseCase_SecureDebug_GetHseFwInfo(void)
{
    uint8_t          i;
    uint8_t        * printMsgBuf[13];
    hseStatus_t      hseStatus;
    hseSrvResponse_t srvResponse = HSE_SRV_RSP_GENERAL_ERROR;

    /* HSE fW version */
    srvResponse = HseMid_Admin_GetAttr( HSE_FW_VERSION_ATTR_ID, sizeof(hseAttrFwVersion_t), (void *)&gGetAttrVal, NULL );
    ASSERT(HSE_SRV_RSP_OK == srvResponse);

    PRINTF("\r\n Running Secure Debug %s program \r\n \r\n hse_Fw_Version: %d.%d.%d.%d.%d.%d, %s\r\n",
            program_info,
            gGetAttrVal.fwVersion_RO.reserved, gGetAttrVal.fwVersion_RO.socTypeId, gGetAttrVal.fwVersion_RO.fwTypeId,
            gGetAttrVal.fwVersion_RO.majorVersion, gGetAttrVal.fwVersion_RO.minorVersion, gGetAttrVal.fwVersion_RO.patchVersion,
            (0 == gGetAttrVal.fwVersion_RO.reserved)? "FULL_MEM":"AB_SWAP");

    /* HSE life cycle */
    srvResponse = HseMid_Admin_GetAttr( HSE_SECURE_LIFECYCLE_ATTR_ID, sizeof(hseAttrSecureLifecycle_t), (void *)&gGetAttrVal, NULL );
    ASSERT(HSE_SRV_RSP_OK == srvResponse);

    switch(gGetAttrVal.lifecycle_OTP_ADVANCE)
    {
        case HSE_LC_CUST_DEL:           { printMsgBuf[0] = (uint8_t *) "CUST_DEL          "; break; }
        case HSE_LC_OEM_PROD:           { printMsgBuf[0] = (uint8_t *) "OEM_PROD          "; break; }
        case HSE_LC_IN_FIELD:           { printMsgBuf[0] = (uint8_t *) "IN_FIELD          "; break; }
        case HSE_LC_PRE_FA:             { printMsgBuf[0] = (uint8_t *) "PRE_FA            "; break; }
        case HSE_LC_SIMULATED_OEM_PROD: { printMsgBuf[0] = (uint8_t *) "SIMULATED_OEM_PROD"; break; }
        case HSE_LC_SIMULATED_IN_FIELD: { printMsgBuf[0] = (uint8_t *) "SIMULATED_IN_FIELD"; break; }
        default:                        { printMsgBuf[0] = (uint8_t *) "NONE              ";        }
    }

    PRINTF("\r\n hse_Secure_Lifecycle: %s\r\n", printMsgBuf[0]);

    /* HSE debug mode */
    srvResponse = HseMid_Admin_GetAttr( HSE_DEBUG_AUTH_MODE_ATTR_ID, sizeof(hseAttrDebugAuthMode_t), (void *)&gGetAttrVal, NULL );
    ASSERT(HSE_SRV_RSP_OK == srvResponse);

    if( HSE_DEBUG_AUTH_MODE_PW == gGetAttrVal.debugAuthMode_OTP )
    {
        srvResponse = HseMid_Admin_GetAttr( HSE_EXTEND_CUST_SECURITY_POLICY_ATTR_ID, sizeof(hseAttrExtendCustSecurityPolicy_t), (void *)&gGetAttrVal, NULL );
        ASSERT(HSE_SRV_RSP_OK == srvResponse);

        if( FALSE == gGetAttrVal.extendCustSecurityPolicy_OTP_NVM_RW.enableADKm )
        {
            PRINTF("\r\n hse_Debug_Authentication_Mode: STATIC_WITHOUT_UID_DIVERSIFIED \r\n");
        }
        else
        {
            PRINTF("\r\n hse_Debug_Authentication_Mode: STATIC_WITH_UID_DIVERSIFIED \r\n");
        }
    }
    else
    {
        srvResponse = HseMid_Admin_GetAttr( HSE_EXTEND_CUST_SECURITY_POLICY_ATTR_ID, sizeof(hseAttrExtendCustSecurityPolicy_t), (void *)&gGetAttrVal, NULL );
        ASSERT(HSE_SRV_RSP_OK == srvResponse);

        if( FALSE == gGetAttrVal.extendCustSecurityPolicy_OTP_NVM_RW.enableADKm )
        {
            PRINTF("\r\n hse_Debug_Authentication_Mode: DYNAMIC_WITHOUT_UID_DIVERSIFIED \r\n");
        }
        else
        {
            PRINTF("\r\n hse_Debug_Authentication_Mode: DYNAMIC_WITH_UID_DIVERSIFIED \r\n");
        }
    }

    /* HSE all status */
    hseStatus = HSE_GetStatus(MU_INSTANCE_0);

    PRINTF("\r\n hse_Status: %016b \r\n\r\n", hseStatus);

    for( i = HSE_STATUS_NUMBER; i > 0; i-- )
    {
        PRINTF("%sbit_%-2d: %d %s",
                ("     "),
                ( i-1+HSE_STATUS_NUMBER ),
                ( HSE_CheckStatus(1<<(i-1)) ? 1 : 0 ),
                ( hseStatus_info[i-1] )
               );
    }
}

/* HSE LIB use case requirements */
#endif


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
