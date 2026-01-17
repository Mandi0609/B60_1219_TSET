/****************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseCfg.h
* Origin Date           :   Dec 28, 2023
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
*  Dec 28, 2023			1.0		nxf55009 
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseCfg.h
 * 
 *  This is the header file for the definition :
 */
#ifndef CONFIG_INC_HSECFG_H_
#define CONFIG_INC_HSECFG_H_

#ifdef __cplusplus
extern "C"{
#endif

/* defined HSE Lib config file usage in :
 * project properties -> C/C++ build -> Settings -> Standard S32DS C compiler - > Preprocessor
 * */

#if     defined (HSE_LIB_CFG_TEMPLATE)

#include <HseCfg_KeyList_Template.h>

#include <HseCfg_KeyVal_Template.h>

#include <HseCfg_SecureBoot_Template.h>

#include <HseCfg_Porting_Template.h>

#elif   defined (HSE_LIB_CFG_MBEDTLS)




#elif   defined (HSE_LIB_CFG_CUSTOM)



#else

//#include <HseCfg_KeyList_Template.h>
//
//#include <HseCfg_KeyVal_Template.h>
//
//#include <HseCfg_SecureBoot_Template.h>
//
//#include <HseCfg_Porting_Template.h>

#endif

#ifdef __cplusplus
}
#endif

#endif /* CONFIG_INC_HSECFG_H_ */
/** @} */
