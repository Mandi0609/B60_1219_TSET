/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseUsecase_SecureBoot.h
* Origin Date           :   Apr 24, 2023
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
*  Apr 24, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_SecureBoot.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef USECASE_INC_HSEUSECASE_SECUREBOOT_H_
#define USECASE_INC_HSEUSECASE_SECUREBOOT_H_

#ifdef __cplusplus
extern "C"{
#endif


hseSrvResponse_t HseUsecase_SecureBoot_AdvancedSecureBoot(const hseMid_SecureBootTable_t* pSecureBootTable);

/* Write a random value to the SMR area in DFLASH to create a SMR verify fail scenario,
 * and update the SMR auth tag to make the next SMR verify pass.
 * Note that core reset sanction cannot be set to disable all keys,
 * otherwise the auth tag that needs to be updated cannot be calculated.
 */
hseSrvResponse_t HseUsecase_SecureBoot_UpdateSmrAuthTag(const hseMid_SecureBootTable_t* pSecureBootTable);

void HseUsecase_SecureBoot_WriteRandomToFlash(uint32_t addr , uint32_t size, uint32_t rngSize );

void HseUsecase_SecureBoot_BackupOnPassivePartition(const hseMid_SecureBootTable_t* pSecureBootTable);

hseSrvResponse_t HseUsecase_SecureBoot_AdvancedSecureBootBothPartion(const hseMid_SecureBootTable_t* pSecureBootTable);

#ifdef __cplusplus
}
#endif

#endif /* USECASE_INC_HSEUSECASE_SECUREBOOT_H_ */
/** @} */
