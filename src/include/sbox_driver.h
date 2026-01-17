#ifndef SBOX_DRIVER_H_
#define SBOX_DRIVER_H_

/* Including necessary configuration files. */

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include <queue.h>

#include "Clock_Ip.h"
#include "IntCtrl_Ip.h"
#include "Adc_Sar_Ip.h"
#include "Siul2_Port_Ip.h"
#include "Siul2_Dio_Ip.h"
#include "Lpuart_Uart_Ip.h"
#include "Rtc_Ip.h"
#include "Lpspi_Ip.h"
//#include "Wkpu_Ip.h"
#include "Power_Ip.h"
#include "Power_Ip_MC_ME.h"
//#include "Power_Ip_BOARD_InitPeripherals_PBcfg.h"
#include "C40_Ip.h"
#include "FlexCAN_Ip.h"
#include "Lpi2c_Ip.h"
#include "FlexCAN_Ip_HwAccess.h"

#include "CDD_Rm_Ipw_Cfg.h"
#include "CDD_Rm.h"
#include "Dma_Ip.h"


#include "OsIf.h"

#include "BasicTypes.h"


#include "S32K314.h"
//#include "Pit_Ip.h"
#include "IntCtrl_Ip.h"
#include "Mcal.h"
#include "Clock_Ip.h"
#include "Siul2_Port_Ip.h"

#include "OsIf.h"
#include "Gmac_Ip.h"
#include "Gmac_Ip_Irq.h"

#define RTOS_HEAP_SIZE_BLOCK1  (87040U)
#define RTOS_HEAP_SIZE_BLOCK2  (16384U)
#define RTOS_HEAP_SIZE_BLOCK3  (0U)
#define RTOS_TOTAL_HEAP (RTOS_HEAP_SIZE_BLOCK1+RTOS_HEAP_SIZE_BLOCK2+RTOS_HEAP_SIZE_BLOCK3)
#endif
