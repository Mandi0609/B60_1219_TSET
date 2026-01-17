/****************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   printf_cfg.h
* Origin Date           :   Apr 7, 2023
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
*  Apr 7, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : printf_cfg.h 
 * 
 *  This is the header file for the definition : 
 */
#ifndef PRINTF_INC_PRINTF_CFG_H_
#define PRINTF_INC_PRINTF_CFG_H_

#ifdef __cplusplus
extern "C"{
#endif
#define PRINTF_SUPPORT    (0)


#if ( 1 == PRINTF_SUPPORT )
#ifndef MCAL_USED
#include "Lpuart_Uart_Ip.h"
#else
#include "CDD_Uart.h"
#endif

#ifndef MCAL_USED
#define PRINTF_UART_INST  (6u)
#else
#define PRINTF_UART_CHN  (0u)
#endif

#define EXTRA_CR    (0)

#define PRINTF_BUF_SIZE (256u)

#endif



#ifdef __cplusplus
}
#endif

#endif /* PRINTF_INC_PRINTF_CFG_H_ */
/** @} */
