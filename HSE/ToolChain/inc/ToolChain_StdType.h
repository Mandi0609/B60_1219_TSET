/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   ToolChain_StdType.h
* Origin Date           :   May 31, 2023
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
*  May 31, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : ToolChain_StdType.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef TOOLCHAIN_INC_TOOLCHAIN_STDTYPE_H_
#define TOOLCHAIN_INC_TOOLCHAIN_STDTYPE_H_

#ifdef __cplusplus
extern "C"{
#endif

#define _STD_TYPE_USE_TOOL_CHAIN_DEFAULT_    (0)

#if ( 0 == _STD_TYPE_USE_TOOL_CHAIN_DEFAULT_ )

#ifndef bool
    #define bool    _Bool

#ifdef __cplusplus
}
#endif

#endif /* BOOL */

#ifndef false
    #define false 0U
#endif /* FALSE */

#ifndef true
    #define true 1U
#endif /* TRUE */

#ifndef FALSE
    #define FALSE 0U
#endif /* FALSE */

#ifndef TRUE
    #define TRUE 1U
#endif /* TRUE */

#ifndef NULL_PTR
#define NULL_PTR ((void *)0)
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef unsigned char       uint8_t;
typedef unsigned short int  uint16_t;
typedef unsigned long int   uint32_t;

typedef signed char         int8_t;
typedef short int           int16_t;
typedef long int            int32_t;

#else

#include <stdint.h>
#include <stdbool.h>

#endif

#endif /* TOOLCHAIN_INC_TOOLCHAIN_STDTYPE_H_ */
/** @} */
