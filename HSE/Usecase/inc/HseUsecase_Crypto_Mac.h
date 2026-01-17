/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   HseUsecase_Crypto_Mac.h
* Origin Date           :   Mar 8, 2023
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
*  Mar 8, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseUsecase_Crypto_Mac.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef USECASE_INC_HSEUSECASE_CRYPTO_MAC_H_
#define USECASE_INC_HSEUSECASE_CRYPTO_MAC_H_

#ifdef __cplusplus
extern "C"{
#endif


hseSrvResponse_t HseUsecase_Crypto_Mac(void);

hseSrvResponse_t HseUsecase_Crypto_FastCmac(void);

#if 0
hseSrvResponse_t HseUsecase_Crypto_FastCmacwithCounter(void);
#endif

#ifdef __cplusplus
}
#endif

#endif /* USECASE_INC_HSEUSECASE_CRYPTO_MAC_H_ */
/** @} */
