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

#ifndef SIUL2_PORT_IP_CFG_H
#define SIUL2_PORT_IP_CFG_H

/**
*   @file      Siul2_Port_Ip_Cfg.h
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
#include "S32K314_SIUL2.h"
#include "Siul2_Port_Ip_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SIUL2_PORT_IP_VENDOR_ID_CFG_H                       43
#define SIUL2_PORT_IP_AR_RELEASE_MAJOR_VERSION_CFG_H        4
#define SIUL2_PORT_IP_AR_RELEASE_MINOR_VERSION_CFG_H        7
#define SIUL2_PORT_IP_AR_RELEASE_REVISION_VERSION_CFG_H     0
#define SIUL2_PORT_IP_SW_MAJOR_VERSION_CFG_H                4
#define SIUL2_PORT_IP_SW_MINOR_VERSION_CFG_H                0
#define SIUL2_PORT_IP_SW_PATCH_VERSION_CFG_H                0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if the files Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h are of the same version */
#if (SIUL2_PORT_IP_VENDOR_ID_CFG_H != SIUL2_PORT_IP_TYPES_VENDOR_ID_H)
    #error "Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h have different vendor ids"
#endif
/* Check if Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h are of the same Autosar version */
#if ((SIUL2_PORT_IP_AR_RELEASE_MAJOR_VERSION_CFG_H    != SIUL2_PORT_IP_TYPES_AR_RELEASE_MAJOR_VERSION_H) || \
     (SIUL2_PORT_IP_AR_RELEASE_MINOR_VERSION_CFG_H    != SIUL2_PORT_IP_TYPES_AR_RELEASE_MINOR_VERSION_H) || \
     (SIUL2_PORT_IP_AR_RELEASE_REVISION_VERSION_CFG_H != SIUL2_PORT_IP_TYPES_AR_RELEASE_REVISION_VERSION_H) \
    )
    #error "AutoSar Version Numbers of Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h are different"
#endif
/* Check if Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h are of the same Software version */
#if ((SIUL2_PORT_IP_SW_MAJOR_VERSION_CFG_H != SIUL2_PORT_IP_TYPES_SW_MAJOR_VERSION_H) || \
     (SIUL2_PORT_IP_SW_MINOR_VERSION_CFG_H != SIUL2_PORT_IP_TYPES_SW_MINOR_VERSION_H) || \
     (SIUL2_PORT_IP_SW_PATCH_VERSION_CFG_H != SIUL2_PORT_IP_TYPES_SW_PATCH_VERSION_H)    \
    )
    #error "Software Version Numbers of Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h are different"
#endif
/*==================================================================================================
                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                      DEFINES AND MACROS
==================================================================================================*/
#define SIUL2_MSCR_SSS_MASK                      (0xFU)
#define SIUL2_MSCR_SSS_SHIFT                     (0U)
#define SIUL2_MSCR_SSS_WIDTH                     (4U)
#define SIUL2_MSCR_SSS(x)                        (((uint32)(((uint32)(x)) << SIUL2_MSCR_SSS_SHIFT)) & SIUL2_MSCR_SSS_MASK)

#define SIUL2_MSCR_SRE_MASK                      (0x4000U)
#define SIUL2_MSCR_SRE_SHIFT                     (14U)
#define SIUL2_MSCR_SRE_WIDTH                     (1U)
#define SIUL2_MSCR_SRE(x)                        (((uint32)(((uint32)(x)) << SIUL2_MSCR_SRE_SHIFT)) & SIUL2_MSCR_SRE_MASK)


/*! @brief Definitions for PortContainer_0_BOARD_InitPeripherals Functional Group */

/*! @brief User number of configured pins */
#define NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals 86

#define PORT_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Port_MemMap.h"

/*! @brief User configuration structure */
extern const Siul2_Port_Ip_PinSettingsConfig g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals[NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals];

#define PORT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Port_MemMap.h"

/*! @brief Defines for user pin and port configurations */
#define HL1310_USB_BOOT_PIN     4u
#define HL1310_USB_BOOT_PORT    PTA_H_HALF
#define AP_SLEEP_BB_PIN         5u
#define AP_SLEEP_BB_PORT        PTA_H_HALF
#define TT_RESET_PIN            0u
#define TT_RESET_PORT           PTD_L_HALF
#define AP_WAKEUP_BB_PIN        10u
#define AP_WAKEUP_BB_PORT       PTE_L_HALF
#define VIN_ADC_EN_PIN          5u
#define VIN_ADC_EN_PORT         PTE_L_HALF
#define MP_WKUP_MCU_PIN         14u
#define MP_WKUP_MCU_PORT        PTA_H_HALF
#define V1V8_EN_PIN             4u
#define V1V8_EN_PORT            PTB_H_HALF
#define CAN_EN_1043_PIN         8u
#define CAN_EN_1043_PORT        PTE_L_HALF
#define BT_RST_PIN              10u
#define BT_RST_PORT             PTD_L_HALF
#define UART_TX_DBG_PIN         11u
#define UART_TX_DBG_PORT        PTB_H_HALF
#define UART_RX_DBG_PIN         12u
#define UART_RX_DBG_PORT        PTB_H_HALF
#define ON_PIN                  8u
#define ON_PORT                 PTC_H_HALF
#define RESET_GPS_PIN           9u
#define RESET_GPS_PORT          PTC_H_HALF
#define HM1310_UART_EN_PIN      11u
#define HM1310_UART_EN_PORT     PTC_H_HALF
#define FLASH_RST_PIN           1u
#define FLASH_RST_PORT          PTA_H_HALF
#define FLASH_WP_PIN            1u
#define FLASH_WP_PORT           PTB_H_HALF
#define FLASH_CS_PIN            4u
#define FLASH_CS_PORT           PTD_H_HALF
#define FLASH_MOSI_PIN          0u
#define FLASH_MOSI_PORT         PTB_H_HALF
#define FLASH_MISO_PIN          15u
#define FLASH_MISO_PORT         PTB_L_HALF
#define FLASH_CLK_PIN           14u
#define FLASH_CLK_PORT          PTB_L_HALF
#define TXD_GPS_PIN             3u
#define TXD_GPS_PORT            PTD_L_HALF
#define RXD_GPS_PIN             2u
#define RXD_GPS_PORT            PTD_L_HALF
#define GPS_ANT_PWR_EN_PIN      9u
#define GPS_ANT_PWR_EN_PORT     PTB_L_HALF
#define BB_SLEEP_AP_PIN         11u
#define BB_SLEEP_AP_PORT        PTD_H_HALF
#define ADC_GPS_PIN             7u
#define ADC_GPS_PORT            PTC_L_HALF
#define VCC_ADC_PIN             6u
#define VCC_ADC_PORT            PTE_L_HALF
#define WDI_EN_PIN              14u
#define WDI_EN_PORT             PTA_L_HALF
#define VIN_ADC_PIN             13u
#define VIN_ADC_PORT            PTA_L_HALF
#define WDI_PIN                 7u
#define WDI_PORT                PTE_H_HALF
#define ADC_TEMP_PIN            12u
#define ADC_TEMP_PORT           PTA_L_HALF
#define V3V3_ADC_PIN            11u
#define V3V3_ADC_PORT           PTA_L_HALF
#define BAT_ADC_PIN             1u
#define BAT_ADC_PORT            PTE_L_HALF
#define V4V_ADC_PIN             0u
#define V4V_ADC_PORT            PTE_L_HALF
#define V4V_EN_PIN              10u
#define V4V_EN_PORT             PTE_H_HALF
#define BAT_K_PIN               9u
#define BAT_K_PORT              PTA_L_HALF
#define CHARGE_EN_PIN           8u
#define CHARGE_EN_PORT          PTA_L_HALF
#define TX_UART0_MCU_PIN        1u
#define TX_UART0_MCU_PORT       PTB_L_HALF
#define RX_UART0_MCU_PIN        0u
#define RX_UART0_MCU_PORT       PTB_L_HALF
#define CTS_UART0_MCU_PIN       8u
#define CTS_UART0_MCU_PORT      PTC_L_HALF
#define RTS_UART0_MCU_PIN       9u
#define RTS_UART0_MCU_PORT      PTC_L_HALF
#define I2C_SCL_PCF85_PIN       14u
#define I2C_SCL_PCF85_PORT      PTD_L_HALF
#define I2C_SDA_PCF85_PIN       13u
#define I2C_SDA_PCF85_PORT      PTD_L_HALF
#define BT_UART_RTS_PIN         15u
#define BT_UART_RTS_PORT        PTE_L_HALF
#define BT_UART_CTS_PIN         0u
#define BT_UART_CTS_PORT        PTE_H_HALF
#define BT_UART_TX_PIN          3u
#define BT_UART_TX_PORT         PTA_H_HALF
#define BT_UART_RX_PIN          2u
#define BT_UART_RX_PORT         PTA_H_HALF
#define TT_ANT_ADC_PIN          6u
#define TT_ANT_ADC_PORT         PTC_L_HALF
#define TT_PWR_KEY_PIN          4u
#define TT_PWR_KEY_PORT         PTE_L_HALF
#define CAN_STB_1042_PIN        5u
#define CAN_STB_1042_PORT       PTD_L_HALF
#define GPS_PWR_EN_PIN          10u
#define GPS_PWR_EN_PORT         PTB_L_HALF
#define TT_ANT_PWR_EN_PIN       10u
#define TT_ANT_PWR_EN_PORT      PTD_H_HALF
#define PWR_EN_PHY_PIN          7u
#define PWR_EN_PHY_PORT         PTB_H_HALF
#define WAKEUP_PHY_PIN          9u
#define WAKEUP_PHY_PORT         PTB_H_HALF
#define PHY_RST_PIN             15u
#define PHY_RST_PORT            PTC_L_HALF
#define V3V3_EN_PIN             13u
#define V3V3_EN_PORT            PTD_H_HALF
#define VBAT_ON_PIN             11u
#define VBAT_ON_PORT            PTE_L_HALF
#define CAN_WAKE_1043_PIN       1u
#define CAN_WAKE_1043_PORT      PTD_H_HALF
#define BT_PWR_EN_PIN           15u
#define BT_PWR_EN_PORT          PTD_L_HALF
#define MCU_hold_PIN            2u
#define MCU_hold_PORT           PTB_H_HALF
#define BT_PCM_TTL_EN_PIN       4u
#define BT_PCM_TTL_EN_PORT      PTB_L_HALF
#define BAT_ADC_EN_PIN          8u
#define BAT_ADC_EN_PORT         PTE_H_HALF
#define HW_ADD0_PIN             3u
#define HW_ADD0_PORT            PTC_H_HALF
#define HW_ADD1_PIN             4u
#define HW_ADD1_PORT            PTC_H_HALF
#define HW_ADD2_PIN             5u
#define HW_ADD2_PORT            PTC_H_HALF

/*==================================================================================================
                                           ENUMS
==================================================================================================*/

/*==================================================================================================
                               STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
                               GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
                               FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* SIUL2_PORT_IP_CFG_H */

