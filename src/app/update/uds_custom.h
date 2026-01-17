#ifndef __UDS_CUSTOM_H__
#define __UDS_CUSTOM_H__

#include "uds_diag.h"
#include "uds_diag_item_def.h"


uint32_t GetKey_Level1(uint32_t Seed);
uint32_t GetKey_Level3(uint32_t Seed);
uint32_t GetKey_Level11(uint32_t seed);

#define UDS_CAN_PORT                                 (0)
#define UDS_CAN_ID_PHY                               (0x750)//(0x735)
#define UDS_CAN_ID_FUN                               (0x7DF)
#define UDS_CAN_ID_RES                               (0x7D0)//(0x7B5)
// #define UDS_CAN_ID_PHY                               (0x72B)//用于EOL工具测试
// #define UDS_CAN_ID_FUN                               (0x7DF)
// #define UDS_CAN_ID_RES                               (0x7AB)//用于EOL工具测试
//#define UDS_CAN_ID_PHY                               (0x7f1)
//#define UDS_CAN_ID_FUN                               (0x7d9)
//#define UDS_CAN_ID_RES                               (0x7f9)

// #define UDS_P2_SERVER_T                              (50)
// #define UDS_P2E_SERVER_T                             (200)//(2000)
// #define UDS_S3_SERVER_T                              (5000)
// #define UDS_FC_STMIN                                 (10)
// #define UDS_FC_BS                                    (0)
// #define UDS_FILL_VALUE                               (0xff)
// #define UDS_N_BS                                     (75)
// #define UDS_N_CR                                     (150)

#endif