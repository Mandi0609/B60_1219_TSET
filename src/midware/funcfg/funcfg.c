/*
 * funcfg.c
 *
 *  Created on: 2025Äê12ÔÂ18ÈÕ
 *      Author: kongc
 */
#include "funcfg.h"
#include "../cfg/cfg_api.h"
#include "../cfg/cfg_para.h"
#include "semphr.h"

static FUN_CONFIG_INFO_MSG  Function_Configuration = {0};

static xSemaphoreHandle funconfig_mtx;

void pthread_mutex_lock_1(xSemaphoreHandle mutex)
{
    xSemaphoreTakeRecursive(mutex, portMAX_DELAY);
}

void pthread_mutex_unlock_1(xSemaphoreHandle mutex)
{
    xSemaphoreGiveRecursive(mutex);
}

#define FUN_CONFIG_LOCK() pthread_mutex_lock_1(funconfig_mtx)
#define FUN_CONFIG_UNLOCK() pthread_mutex_unlock_1(funconfig_mtx)

FUN_CONFIG_INFO_MSG *Function_Configuration_ptr(void)
{
    return &Function_Configuration;
}

const FUNCONFIG_VEHTYPE_FUNC_T funconfig_Vehtype_table[] =
{
    {
        .index = FUNC_VEHTYPE_B60VS,
		.mcu_major_ver = "B60VS V0.00",
		.mcu_minor_ver = "V20251218_9",
		.ecu_soft_ver = " S100.002",
		.ecu_hard_ver = "     H001",
		.ecu_part_sn = "B00046928",
    },
    {
        .index = FUNC_VEHTYPE_B41VS,
		.mcu_major_ver = "B41VS V0.00",
		.mcu_minor_ver = "V20251218_3",
		.ecu_soft_ver = " S100.003",
		.ecu_hard_ver = "     H001",
		.ecu_part_sn = "B00051336",
    },
};

#define isDigit(c)             (((c) <= '9' && (c) >= '0') ? (1) : (0))

static uint8_t hex2dec(char hex)
{
    if (isDigit(hex)) {
        return (hex - '0');
    }
    if (hex >= 'a' && hex <= 'f') {
        return (hex - 'a' + 10);
    }
    if (hex >= 'A' && hex <= 'F') {
        return (hex - 'A' + 10);
    }

    return 0;
}

static int str2hex(char *input, int input_len, unsigned char *output, int max_len)
{
    int             i = 0;
    uint8_t         ch0, ch1;

    if ((input_len % 2) != 0) {
        return -1;
    }
    while (i < input_len / 2 && i < max_len) {
        ch0 = hex2dec((char)input[2 * i]);
        ch1 = hex2dec((char)input[2 * i + 1]);
        output[i] = (ch0 << 4 | ch1);
        i++;
    }
    return i;
}

int funconfig_data_set(uint8_t type, uint8_t *funconfig, uint8_t len)
{
    if(!funconfig || type > STR_TYPE)
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "funconfig is null or type is not correct\r\n");
        return -1;
    }
    if(len < 24)
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "len(%u) is error, 1\r\n",len);
        return -1;
    }

    if((type == HEX_TYPE && len > FUNCTION_CONFIG_HEX_LEN24)
    ||(type == STR_TYPE && len > FUNCTION_CONFIG_STR_LEN48))
    {
        Debug_Printf(PRINT_LEVEL_LOG, "len(%u) is error, 2\r\n",len);
        return -1;
    }
    FUN_CONFIG_LOCK();
    if(type == HEX_TYPE)
    {
        memcpy(Function_Configuration_ptr()->MsgData_Hex,funconfig,len);
        if(len < FUNCTION_CONFIG_HEX_LEN24)
        {
            memset(&Function_Configuration_ptr()->MsgData_Hex[len],0,(FUNCTION_CONFIG_HEX_LEN24 - len));
        }
    }
    else if(type == STR_TYPE)
    {
        memcpy(Function_Configuration_ptr()->MsgData_Str,funconfig,len);
    }
    FUN_CONFIG_UNLOCK();
    return 0;
}

int funconfig_set_configByte(char *fun_configbyte)
{
    if((strlen(fun_configbyte) != 24))
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "config_len is error ,len = %d.\r\n", strlen(fun_configbyte));
    	Debug_Printf(PRINT_LEVEL_LOG, "len error, use default cfg --> B60VS.\r\n");
    	Function_Configuration.veh_info_index = FUNC_VEHTYPE_B60VS;
        return -1;
    }

    funconfig_data_set(HEX_TYPE,fun_configbyte, strlen(fun_configbyte));  //ÉèÖÃÅäÖÃ×Ö
    funconfig_data_set(STR_TYPE, (uint8_t*)fun_configbyte, strlen(fun_configbyte));  //ÉèÖÃÅäÖÃ×Ö×Ö·û´®¸ñÊ½

    if(0 == memcmp(fun_configbyte, "B60VS0000000000000000000", 24))
    {
    	Function_Configuration.veh_info_index = FUNC_VEHTYPE_B60VS;
    }
    else if(0 == memcmp(fun_configbyte, "B41VS0000000000000000000", 24))
    {
    	Function_Configuration.veh_info_index = FUNC_VEHTYPE_B41VS;
    }
    else
	{
    	Debug_Printf(PRINT_LEVEL_LOG, "init use default cfg --> B60VS.\r\n");
    	Function_Configuration.veh_info_index = FUNC_VEHTYPE_B60VS;
	}

    return 0;
}

uint8_t set_funconfig_value(FunConfig_VehType_enum value)
{
    uint8_t ret = 0;
    FUN_CONFIG_LOCK();

    Function_Configuration.veh_info_index = value;

    FUN_CONFIG_UNLOCK();
    return 1;
}

uint8_t get_funconfig_value()
{
    uint8_t value = 0;

    FUN_CONFIG_LOCK();

    value = Function_Configuration.veh_info_index;

    FUN_CONFIG_UNLOCK();
    return value;
}

int funconfig_find_index(unsigned vehicle_type)
{
    for(int i = 0; i < (sizeof(funconfig_Vehtype_table) / sizeof(FUNCONFIG_VEHTYPE_FUNC_T));i++)
    {
        if(funconfig_Vehtype_table[i].index == vehicle_type)
        {
            return i;
        }
    }

    return -1;
}

int ConfigCode_Init()
{
	memset(Function_Configuration_ptr(), 0, sizeof(FUN_CONFIG_INFO_MSG));
	funconfig_mtx = xSemaphoreCreateMutex();

	int tmp_len = 24;
	char configcode[30] = {0};
	cfg_get_para(CFG_ITEM_VEHI_CONFIG, configcode, &tmp_len);

    funconfig_set_configByte(configcode);   //ÉèÖÃÅäÖÃ×Ö
    unsigned  value = get_funconfig_value();
    int index_ = funconfig_find_index(value);
    if(index_ < 0) Function_Configuration_ptr()->veh_info_index = 0;
    else Function_Configuration_ptr()->veh_info_index = index_;
    //FUN_CONFIG_UNLOCK();
    Debug_Printf(PRINT_LEVEL_LOG, "config_byte:%s, index_: %u\r\n", configcode,Function_Configuration_ptr()->veh_info_index);

    return 0;
}
