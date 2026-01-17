/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   ToolChain_Utils.h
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
 *  @brief This module : ToolChain_Utils.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef TOOLCHAIN_INC_TOOLCHAIN_UTILS_H_
#define TOOLCHAIN_INC_TOOLCHAIN_UTILS_H_

#ifdef __cplusplus
extern "C"{
#endif
#include "ToolChain_StdType.h"

#define _MEM_LIB_USE_TOOL_CHAIN_DEFAULT_    (0)


#if ( 0 == _MEM_LIB_USE_TOOL_CHAIN_DEFAULT_ )

void ToolChain_Utils_MemCpy(void *pavDest2, const void *pcoavSource2, uint32_t u32Length2);

void ToolChain_Utils_MemSet(void *pavDest3, uint8_t u8Fill3, uint32_t u32Length3);

int32_t ToolChain_Utils_MemCmp(const void *src,const void *cmp , uint32_t i );

uint32_t ToolChain_Utils_Strlen(const char pcozsStr8[]);

#ifdef MEMCPY
#undef MEMCPY
#endif
#ifndef MEMCPY
#define MEMCPY  ( ToolChain_Utils_MemCpy )
#endif

#ifdef MEMSET
#undef MEMSET
#endif
#ifndef MEMSET
#define MEMSET  ( ToolChain_Utils_MemSet )
#endif

#ifdef MEMCMP
#undef MEMCMP
#endif
#ifndef MEMCMP
#define MEMCMP  ( ToolChain_Utils_MemCmp )
#endif

#ifdef STRLEN
#undef STRLEN
#endif
#ifndef STRLEN
#define STRLEN  ( ToolChain_Utils_Strlen )
#endif

#else

#include "string.h"

#define MEMCPY  ( memcpy )
#define MEMSET  ( memset )
#define MEMCMP  ( memcmp )

#define STRLEN  ( strlen )

#endif




#ifdef __cplusplus
}
#endif

#endif /* TOOLCHAIN_INC_TOOLCHAIN_UTILS_H_ */
/** @} */
