/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseMid_Admin_Attr.h
* Origin Date           :   Aug 08, 2023
* Version               :
* Compiler              :
* Target                :
* Notes                 :
* Author                :   nxf65432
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
*  Sep 01, 2023        1.0      nxf65432
*
*****************************************************************************/
/** @file
 *  @brief This module : HseMid_Admin_Attr.h
 *
 *  This is the header file for the definition :
 */
#ifndef MIDWARE_INC_HSEMID_ADMIN_ATTR_H_
#define MIDWARE_INC_HSEMID_ADMIN_ATTR_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "HseFrm_Common.h"
#include <HseFrm_Admin_Attr.h>



/*********************************************************** Attribute Types **********************************************************
 *  RO-ATTR           Read-Only attribute                                                                                             *
 *  OTP-ATTR          One Time Programmable; can be written only once (set UTEST area) and can be read at any time                    *
 *  OTP-ADVANCE-ATTR  One Time Programmable; can only be advanced     (e.g. LifeCycle) and can be read at any time                    *
 *  NVM-RW-ATTR       System NVM attributes; can be read or written                                                                   *
 *  SET-ONCE-ATTR     Once the attribute is set, it can not be changed until next reset (e.g. can be set once at initialisation time) *
 *  RAM-RW            RAM attribute which can be set/reset as many times as possible by the customer in each reset                    *
 *********************************************************** Attribute Types **********************************************************/
typedef union
{
	/****************************** RO-ATTR ******************************/
    /* HSE FW version attribute                                          */
	hseAttrFwVersion_t                 fwVersion_RO;

    /* HSE capabilities bits definition                                  */
	hseAttrCapabilities_t              capabilities_RO;

    /* The SMR and Core Boot status                                      */
	hseAttrSmrCoreStatus_t             smrCoreStatus_RO;

	/****************************** OTP-ATTR *****************************/
    /* Debug Authorisation Mode bit                                      */
	hseAttrDebugAuthMode_t             debugAuthMode_OTP;

    /* Application Debug Key/Password definition                         */
	hseAttrApplDebugKey_t              adkp_OTP;

    /* Application Debug Key/Password definition (Secure)                */
	hseAttrSecureApplDebugKey_t        adkpSecure_OTP;

    /* IVT Boot Authentication bit                                       */
	hseAttrConfigBootAuth_t            ivtAuthConfig_OTP;

    /* Secure Recovery bit                                               */
	hseAttrConfigSecureRecovery_t      secureRecoveryConfig_OTP;

	/************************** OTP-ADVANCE-ATTR *************************/
    /* HSE secure life cycle definition                                  */
	hseAttrSecureLifecycle_t           lifecycle_OTP_ADVANCE;

	/**************************** NVM-RW-ATTR ****************************/
    /* MU Configurations and XRDC configuration definition               */
	hseAttrMUConfig_t                  muConfig_NVM_RW;

    /* HSE extend OEM  security policies attribute definition            */
	hseAttrExtendOemSecurityPolicy_t   extendOemSecurityPolicy_NVM_RW;

    /* Minimal tag bit length for Fast CMAC service                      */
	hseAttrFastCmacMinTagBitLen_t      fastCmacMinTagBitLen_NVM_RW;

    /* The Core Reset release from reset method                          */
	hseAttrCoreResetRelease_t          coreResetRelease_NVM_RW;

    /* HSE key management policy regarding RAM public keys import        */
	hseAttrRamPubKeyImportPolicy_t     ramPubKeyImportPolicy_NVM_RW;

	/*********************** OTP-ATTR & NVM-RW-ATTR **********************/
    /* HSE extend CUST security policies attribute definition            */
	hseAttrExtendCustSecurityPolicy_t  extendCustSecurityPolicy_OTP_NVM_RW;

	/*************************** SET-ONCE-ATTR ***************************/
    /* Physical Tamper Configurations                                    */
	hseAttrPhysicalTamper_t            physicalTamper_SET_ONCE;

    /* HSE Memory regions protection attribute for all HSE MUs           */
	hseAttrAllMuMemRegions_t           allMuMemRegions_SET_ONCE;

	/**************************** RAM-RW-ATTR ****************************/
    /* FIRC Divider Configuration by HSE Firmware from HSE GPR           */
	hseFircDivConfig_t                 fircDivConfig_RAM_RW;

	/* The feature of HSE_SPT_PUBLISH_NVM_KEYSTORE_RAM_TO_FLASH was aborted in VKMS. */
	#if defined(HSE_SPT_PUBLISH_NVM_KEYSTORE_RAM_TO_FLASH)
	/* HSE Publish NVM Key store RAM to Flash                            */
	hsePublishNvmKeystoreRamtToFlash_t publishNvmKeystoreRamToFlash_RAM_RW;
	#endif
} hseMid_Attr_t;

hseSrvResponse_t HseMid_Admin_SetAttr(hseAttrId_t attrId, uint32_t attrLen, void *pAttr, void *pReqParam);
hseSrvResponse_t HseMid_Admin_GetAttr(hseAttrId_t attrId, uint32_t attrLen, void *pAttr, void *pReqParam);



#ifdef __cplusplus
}
#endif

#endif /* MIDWARE_INC_HSEMID_ADMIN_ATTR_H_ */
/** @} */
