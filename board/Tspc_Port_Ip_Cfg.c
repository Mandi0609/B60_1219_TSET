/*==================================================================================================
*   Project              : RTD AUTOSAR 4.7 
*   Platform             : CORTEXM
*   Peripheral           : SIUL2
*   Dependencies         : none
*
*   Autosar Version      : 4.7.0
*   Autosar Revision     : ASR_REL_4_7_REV_0000
*   Autosar Conf.Variant :
*   SW Version           : 4.0.0
*   Build Version        : S32K3_S32M27x_AUTOSAR_R21-11_RTD_4_0_0_HF02_D2407_ASR_REL_4_7_REV_0000_20240725
*
*   Copyright 2020 - 2024 NXP
*
*   NXP Confidential. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/

/**
*   @file      Tspc_Port_Ip_Cfg.h
*
*   @addtogroup Port_CFG
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif


/*==================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Tspc_Port_Ip_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define TSPC_PORT_IP_VENDOR_ID_CFG_C                       43
#define TSPC_PORT_IP_AR_RELEASE_MAJOR_VERSION_CFG_C        4
#define TSPC_PORT_IP_AR_RELEASE_MINOR_VERSION_CFG_C        7
#define TSPC_PORT_IP_AR_RELEASE_REVISION_VERSION_CFG_C     0
#define TSPC_PORT_IP_SW_MAJOR_VERSION_CFG_C                4
#define TSPC_PORT_IP_SW_MINOR_VERSION_CFG_C                0
#define TSPC_PORT_IP_SW_PATCH_VERSION_CFG_C                0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if Tspc_Port_Ip_Cfg.c and Tspc_Port_Ip_Cfg.h are of the same vendor */
#if (TSPC_PORT_IP_VENDOR_ID_CFG_C != TSPC_PORT_IP_VENDOR_ID_CFG_H)
    #error "Tspc_Port_Ip_Cfg.c and Tspc_Port_Ip_Cfg.h have different vendor ids"
#endif
/* Check if Tspc_Port_Ip_Cfg.c and Tspc_Port_Ip_Cfg.h are of the same Autosar version */
#if ((TSPC_PORT_IP_AR_RELEASE_MAJOR_VERSION_CFG_C    != TSPC_PORT_IP_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
    (TSPC_PORT_IP_AR_RELEASE_MINOR_VERSION_CFG_C    != TSPC_PORT_IP_AR_RELEASE_MINOR_VERSION_CFG_H) || \
    (TSPC_PORT_IP_AR_RELEASE_REVISION_VERSION_CFG_C != TSPC_PORT_IP_AR_RELEASE_REVISION_VERSION_CFG_H) \
    )
    #error "AutoSar Version Numbers of Tspc_Port_Ip_Cfg.c and Tspc_Port_Ip_Cfg.h are different"
#endif
/* Check if Tspc_Port_Ip_Cfg.c and Tspc_Port_Ip_Cfg.h are of the same Software version */
#if ((TSPC_PORT_IP_SW_MAJOR_VERSION_CFG_C != TSPC_PORT_IP_SW_MAJOR_VERSION_CFG_H) || \
    (TSPC_PORT_IP_SW_MINOR_VERSION_CFG_C != TSPC_PORT_IP_SW_MINOR_VERSION_CFG_H) || \
    (TSPC_PORT_IP_SW_PATCH_VERSION_CFG_C != TSPC_PORT_IP_SW_PATCH_VERSION_CFG_H)    \
    )
    #error "Software Version Numbers of Tspc_Port_Ip_Cfg.c and Tspc_Port_Ip_Cfg.h are different"
#endif

/*==================================================================================================
                             LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
                                             LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
                                            LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                           LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
                                           GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                           GLOBAL VARIABLES
==================================================================================================*/

/* clang-format off */

/*
 * TEXT BELOW IS USED AS SETTING FOR TOOLS *************************************
PortContainer_0_BOARD_InitPeripherals:
- options: {callFromInitBoot: 'true', coreID: M7_0}
- pin_list:
  - {pin_num: E4, peripheral: SIUL2, signal: 'gpio, 20', pin_signal: PTA20, direction: OUTPUT}
  - {pin_num: D1, peripheral: SIUL2, signal: 'gpio, 21', pin_signal: PTA21, direction: OUTPUT, InitValue: state_1}
  - {pin_num: F3, peripheral: SIUL2, signal: 'gpio, 96', pin_signal: PTD0, direction: OUTPUT, InitValue: state_1}
  - {pin_num: E2, peripheral: SIUL2, signal: 'gpio, 138', pin_signal: PTE10, direction: OUTPUT, InitValue: state_1}
  - {pin_num: F2, peripheral: SIUL2, signal: 'gpio, 133', pin_signal: PTE5, direction: OUTPUT}
  - {pin_num: L3, peripheral: CAN4, signal: can4_rx, pin_signal: PTE14}
  - {pin_num: N1, peripheral: CAN4, signal: can4_tx, pin_signal: PTE3}
  - {pin_num: P3, peripheral: WKPU, signal: 'wkpu, 37', pin_signal: PTA30}
  - {pin_num: R2, peripheral: WKPU, signal: 'wkpu, 38', pin_signal: PTB19}
  - {pin_num: T1, peripheral: SIUL2, signal: 'gpio, 52', pin_signal: PTB20, direction: OUTPUT}
  - {pin_num: U1, peripheral: WKPU, signal: 'wkpu, 39', pin_signal: PTB21}
  - {pin_num: R4, peripheral: SIUL2, signal: 'gpio, 136', pin_signal: PTE8, direction: OUTPUT}
  - {pin_num: T6, peripheral: SIUL2, signal: 'gpio, 106', pin_signal: PTD10, direction: OUTPUT}
  - {pin_num: P9, peripheral: LPUART5, signal: lpuart5_tx, pin_signal: PTB27, direction: OUTPUT}
  - {pin_num: P10, peripheral: LPUART5, signal: lpuart5_rx, pin_signal: PTB28}
  - {pin_num: R15, peripheral: WKPU, signal: 'wkpu, 46', pin_signal: PTC24}
  - {pin_num: R14, peripheral: SIUL2, signal: 'gpio, 89', pin_signal: PTC25, direction: OUTPUT}
  - {pin_num: R16, peripheral: SIUL2, signal: 'gpio, 91', pin_signal: PTC27, direction: OUTPUT, InitValue: state_1}
  - {pin_num: L17, peripheral: SIUL2, signal: 'gpio, 17', pin_signal: PTA17, direction: OUTPUT, InitValue: state_1}
  - {pin_num: K16, peripheral: SIUL2, signal: 'gpio, 49', pin_signal: PTB17, direction: OUTPUT}
  - {pin_num: K15, peripheral: LPSPI1, signal: lpspi1_pcs2, pin_signal: PTD20, direction: OUTPUT}
  - {pin_num: K17, peripheral: LPSPI1, signal: lpspi1_sout, pin_signal: PTB16, direction: OUTPUT}
  - {pin_num: J16, peripheral: LPSPI1, signal: lpspi1_sin, pin_signal: PTB15, direction: INPUT}
  - {pin_num: J17, peripheral: LPSPI1, signal: lpspi1_sck, pin_signal: PTB14, direction: OUTPUT}
  - {pin_num: F17, peripheral: LPUART3, signal: lpuart3_rx, pin_signal: PTD3}
  - {pin_num: F16, peripheral: LPUART3, signal: lpuart3_tx, pin_signal: PTD2, direction: OUTPUT}
  - {pin_num: C17, peripheral: WKPU, signal: 'wkpu, 16', pin_signal: PTB11}
  - {pin_num: C15, peripheral: SIUL2, signal: 'gpio, 41', pin_signal: PTB9, direction: OUTPUT}
  - {pin_num: A15, peripheral: SIUL2, signal: 'gpio, 123', pin_signal: PTD27, direction: INPUT}
  - {pin_num: B12, peripheral: ADC1, signal: adc1_s16, pin_signal: PTC7}
  - {pin_num: B11, peripheral: ADC1, signal: adc1_p6, pin_signal: PTE6, identifier: VCC_ADC}
  - {pin_num: A10, peripheral: SIUL2, signal: 'gpio, 14', pin_signal: PTA14, direction: OUTPUT}
  - {pin_num: A9, peripheral: ADC1, signal: adc1_p1, pin_signal: PTA13, identifier: VIN_ADC}
  - {pin_num: D8, peripheral: SIUL2, signal: 'gpio, 151', pin_signal: PTE23, direction: OUTPUT}
  - {pin_num: A7, peripheral: ADC1, signal: adc1_p0, pin_signal: PTA12}
  - {pin_num: B7, peripheral: ADC1, signal: adc1_s10, pin_signal: PTA11, identifier: V3V3_ADC}
  - {pin_num: A5, peripheral: ADC1, signal: adc1_p3, pin_signal: PTE1}
  - {pin_num: B5, peripheral: ADC1, signal: adc1_p2, pin_signal: PTE0}
  - {pin_num: D5, peripheral: SIUL2, signal: 'gpio, 154', pin_signal: PTE26, direction: OUTPUT}
  - {pin_num: B3, peripheral: SIUL2, signal: 'gpio, 9', pin_signal: PTA9, direction: OUTPUT}
  - {pin_num: A2, peripheral: SIUL2, signal: 'gpio, 8', pin_signal: PTA8, direction: OUTPUT}
  - {pin_num: R17, peripheral: LPUART0, signal: lpuart0_tx, pin_signal: PTB1, direction: OUTPUT}
  - {pin_num: P16, peripheral: LPUART0, signal: lpuart0_rx, pin_signal: PTB0}
  - {pin_num: N15, peripheral: LPUART0, signal: lpuart0_cts, pin_signal: PTC8}
  - {pin_num: N14, peripheral: LPUART0, signal: lpuart0_rts, pin_signal: PTC9}
  - {pin_num: M4, peripheral: LPI2C0, signal: lpi2c0_scl, pin_signal: PTD14, direction: INPUT/OUTPUT}
  - {pin_num: P5, peripheral: LPI2C0, signal: lpi2c0_sda, pin_signal: PTD13, direction: INPUT/OUTPUT}
  - {pin_num: T11, peripheral: WKPU, signal: 'wkpu, 8', pin_signal: PTB2}
  - {pin_num: D2, peripheral: LPUART1, signal: lpuart1_cts, pin_signal: PTE15}
  - {pin_num: C2, peripheral: LPUART1, signal: lpuart1_rts, pin_signal: PTE16}
  - {pin_num: C1, peripheral: LPUART1, signal: lpuart1_rx, pin_signal: PTA19}
  - {pin_num: B1, peripheral: LPUART1, signal: lpuart1_tx, pin_signal: PTA18, direction: OUTPUT}
  - {pin_num: R5, peripheral: SIUL2, signal: 'gpio, 108', pin_signal: PTD12, direction: INPUT}
  - {pin_num: C12, peripheral: ADC1, signal: adc1_s18, pin_signal: PTC6}
  - {pin_num: G6, peripheral: SIUL2, signal: 'gpio, 132', pin_signal: PTE4, direction: OUTPUT}
  - {pin_num: R3, peripheral: EMAC, signal: emac_mii_rmii_tx_en, pin_signal: PTE9}
  - {pin_num: U5, peripheral: SIUL2, signal: 'gpio, 101', pin_signal: PTD5, direction: OUTPUT}
  - {pin_num: D15, peripheral: SIUL2, signal: 'gpio, 42', pin_signal: PTB10, direction: OUTPUT}
  - {pin_num: A16, peripheral: SIUL2, signal: 'gpio, 122', pin_signal: PTD26, direction: OUTPUT}
  - {pin_num: P2, peripheral: EMAC, signal: emac_mii_rmii_mdio, pin_signal: PTD16, direction: INPUT/OUTPUT}
  - {pin_num: U2, peripheral: EMAC, signal: emac_mii_rmii_mdc, pin_signal: PTB5}
  - {pin_num: T4, peripheral: EMAC, signal: 'emac_mii_rmii_txd, 0', pin_signal: PTC2}
  - {pin_num: U4, peripheral: EMAC, signal: 'emac_mii_rmii_txd, 1', pin_signal: PTD7}
  - {pin_num: U6, peripheral: EMAC, signal: emac_mii_rmii_tx_clk, pin_signal: PTD11}
  - {pin_num: T8, peripheral: EMAC, signal: 'emac_mii_rmii_rxd, 0', pin_signal: PTC1}
  - {pin_num: U7, peripheral: EMAC, signal: 'emac_mii_rmii_rxd, 1', pin_signal: PTC0}
  - {pin_num: M7, peripheral: SIUL2, signal: 'gpio, 55', pin_signal: PTB23, direction: OUTPUT, InitValue: state_1}
  - {pin_num: R9, peripheral: WKPU, signal: 'wkpu, 41', pin_signal: PTB26}
  - {pin_num: P8, peripheral: SIUL2, signal: 'gpio, 57', pin_signal: PTB25, direction: OUTPUT}
  - {pin_num: U9, peripheral: SIUL2, signal: 'gpio, 79', pin_signal: PTC15, direction: OUTPUT}
  - {pin_num: C14, peripheral: SIUL2, signal: 'gpio, 125', pin_signal: PTD29, direction: OUTPUT}
  - {pin_num: E1, peripheral: SIUL2, signal: 'gpio, 139', pin_signal: PTE11, direction: OUTPUT}
  - {pin_num: N3, peripheral: SIUL2, signal: 'gpio, 113', pin_signal: PTD17, direction: OUTPUT}
  - {pin_num: L4, peripheral: SIUL2, signal: 'gpio, 111', pin_signal: PTD15, direction: OUTPUT}
  - {pin_num: R1, peripheral: SIUL2, signal: 'gpio, 50', pin_signal: PTB18, direction: OUTPUT}
  - {pin_num: U3, peripheral: SIUL2, signal: 'gpio, 36', pin_signal: PTB4, direction: OUTPUT}
  - {pin_num: U14, peripheral: WKPU, signal: 'wkpu, 44', pin_signal: PTC23}
  - {pin_num: A8, peripheral: SIUL2, signal: 'gpio, 152', pin_signal: PTE24, direction: OUTPUT}
  - {pin_num: R6, peripheral: EMAC, signal: emac_mii_rmii_rx_dv, pin_signal: PTC17}
 * BE CAREFUL MODIFYING THIS COMMENT - IT IS YAML SETTINGS FOR TOOLS ***********
 */
/* clang-format on */

/* No registers that support TSPC were configured*/

/*==================================================================================================
                                      LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                           LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
                                           GLOBAL FUNCTIONS
==================================================================================================*/


#ifdef __cplusplus
}
#endif

/** @} */
