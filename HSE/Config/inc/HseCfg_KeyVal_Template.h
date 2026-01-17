/****************************************************************************
* Project               :   HseLib_HseFwInstall_Rtd300
* Filename              :   HseCfg_KeyVal_Template.h
* Origin Date           :   Jan 3, 2024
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
*  Jan 3, 2024			1.0		nxf55009 
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseCfg_KeyVal_Template.h
 * 
 *  This is the header file for the definition :
 */
#ifndef CONFIG_INC_HSECFG_KEYVAL_TEMPLATE_H_
#define CONFIG_INC_HSECFG_KEYVAL_TEMPLATE_H_

#ifdef __cplusplus
extern "C"{
#endif


#include "hse_interface.h"

#if !defined(ARRAY_SIZE)
    #define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif

#if !defined(BYTES_TO_BITS)
    #define BYTES_TO_BITS(byteLen)    ((byteLen) << 3UL)
#endif

#if !defined(BITS_TO_BYTES)
    #define BITS_TO_BYTES(bitLen)     ((((bitLen) + 7UL) >> 3UL))
#endif

#if !defined(KEY_LEN_VAL)
    #define KEY_LEN_VAL( x ) ( x##_len )
#endif

extern const uint8_t gPlainText128_0[];
extern const uint16_t gPlainText128Len_0;

extern const uint8_t    gAes128Key_0[];
extern const uint16_t   gAes128KeyLen_0;

extern const uint8_t    gAes256Key_0[];
extern const uint16_t   gAes256KeyLen_0;

extern const uint8_t    gIv128_0[];
extern const uint16_t   gIv128Len_0;

extern const uint8_t    gIv96_0[];
extern const uint16_t   gIv96Len_0;

extern const uint8_t    gAad128_0[];
extern const uint16_t   gAad128Len_0;

extern const uint8_t    gHmac512Key_0[];
extern const uint16_t   gHmac512KeyLen_0;

extern const uint8_t    gRsa2048KeyMod_0[];
extern const uint16_t   gRsa2048KeyModLen_0;
extern const uint8_t    gRsa2048KeyPub_0[];
extern const uint16_t   gRsa2048KeyPubLen_0;
extern const uint8_t    gRsa2048KeyPriv_0[];
extern const uint16_t   gRsa2048KeyPrivLen_0;

extern const uint8_t gRsaLabel128_0[];
extern const uint16_t gRsaLabel128Len_0;

extern const uint8_t    gEccP256KeyPub[];
extern const uint16_t   gEccP256KeyPubLen_0;
extern const uint8_t    gEccP256KeyPriv[];
extern const uint16_t   gEccP256KeyPrivLen_0;


#ifdef __cplusplus
}
#endif

#endif /* CONFIG_INC_HSECFG_KEYVAL_TEMPLATE_H_ */
/** @} */
