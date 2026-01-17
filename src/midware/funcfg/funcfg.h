/*
 * funcfg.h
 *
 *  Created on: 2025Äê12ÔÂ18ÈÕ
 *      Author: kongc
 */

#ifndef MIDWARE_FUNCFG_FUNCFG_H_
#define MIDWARE_FUNCFG_FUNCFG_H_

#define FUNCTION_CONFIG_HEX_LEN24 (24)
#define FUNCTION_CONFIG_STR_LEN48 (48)

#include "global.h"

enum
{
  HEX_TYPE  = 0,
  STR_TYPE,
};

typedef enum
{
    FUNC_VEHTYPE_B60VS = 0x00,
    FUNC_VEHTYPE_B41VS = 0x01,
    FUNC_VEHTYPE_MAX_ID,
}FunConfig_VehType_enum;

/* Type definition function message */
typedef struct _FUNCONFIG_VEHTYPE_FUNC_T
{
	FunConfig_VehType_enum index;
    const char mcu_major_ver[16];
    const char mcu_minor_ver[16];
    const char ecu_soft_ver[16];
    const char ecu_hard_ver[16];
    const char ecu_part_sn[16];
}FUNCONFIG_VEHTYPE_FUNC_T;

/* Type definition function message */
typedef struct
{
	uint8_t MsgData_Hex[FUNCTION_CONFIG_HEX_LEN24];
	uint8_t MsgData_Str[FUNCTION_CONFIG_STR_LEN48 + 1];
    uint8_t veh_info_index;
} FUN_CONFIG_INFO_MSG;

int ConfigCode_Init();
uint8_t set_funconfig_value(FunConfig_VehType_enum value);
FUN_CONFIG_INFO_MSG *Function_Configuration_ptr(void);
extern const FUNCONFIG_VEHTYPE_FUNC_T funconfig_Vehtype_table[];

#endif /* MIDWARE_FUNCFG_FUNCFG_H_ */
