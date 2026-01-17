/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_did.c
 * Date       : 2024-07-02 16:59:00  
 * Author     : 
 * Description: 
*************************************************************************/
#include <string.h>
#include "uds_did.h"
#include "uds_diag.h"
#include "../../midware/cfg/cfg_api.h"
#include "../../midware/cfg/cfg_para.h"
#include "../../app/update/uds_eflash.h"
#include "global.h"
#include "../../midware/adc/adc.h"
#include "../../midware/pm/power.h"
#include "../midware/flash/flash.h"
#include "../midware/exflash/exflash.h"
#include "../midware/rtc/rtc.h"
#include <ctype.h>
#include "../../midware/funcfg/funcfg.h"
//#include "rtc_cfg.h"
//#include "sdrv_rtc.h"

// char part_sn[11] = "703002735AA";

extern int sys_start_time;

void ConverStrToHex(const char *src, unsigned char *dest)
{
    size_t len = strlen(src);

    for (size_t i = 0; i < len; i += 2)
    {
        unsigned char highNibble = src[i] - '0';
        unsigned char lowNibble = src[i + 1] - '0';
        if (src[i] >= 'a')
		{
        	highNibble = src[i] - 'a' + 10;
		}
        if (src[i + 1] >= 'a')
		{
        	lowNibble = src[i + 1] - 'a' + 10;
		}
        dest[i / 2] = (highNibble << 4) | lowNibble;
    }
}

/*************************************************************************
 * function:    intToCharArray
 * description:
 * param:       (int) num
 * param:       (char*) arr
 * return:      (void)
*************************************************************************/
void intToCharArray(int num, char arr[4])
{
    arr[0] = (num >> 24) & 0xFF; // 取最高有效字节
    arr[1] = (num >> 16) & 0xFF; // 取次高有效字节
    arr[2] = (num >> 8) & 0xFF;  // 取次低有效字节
    arr[3] = num & 0xFF;         // 取最低有效字节
}

/* char BIN to char BCD */
//unsigned char charBin2BCD(unsigned bin)
//{
//    unsigned char bcd = 0;
//
//    bin = bin % 100;
//    bcd = bin % 10;
//    bcd += (bin / 10) * 0x10;
//
//    return bcd;
//}


/*================================================================
              UDS SYSTEM DID START
================================================================*/

/*************************************************************************
 * function:    uds_did_get_btl_soft
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_btl_soft(unsigned char *did, unsigned int len)
{
	unsigned int length = 10;
    if (10 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "set btl soft len error, len:%d\r\n", len);
//        m_log("set btl soft len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

     did[0] = 'S';/*S*/
     did[1] = 'B';/*B*/
     did[2] = 'X';/*X*/
     did[3] = 0x20;
     did[4] = 0x25;
     did[5] = 0x01;
     did[6] = 0x23;
     did[7]= '0';
     did[8]= '0';
     did[9]= '1';

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_app_soft_finger
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_app_soft_finger(unsigned char *did, unsigned int len)
{
    unsigned int tmp_len = 9;
    if (9 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get app soft finger len error, len:%d\r\n", len);
//        m_log("get app soft finger len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
    cfg_get_para(CFG_ITEM_FINGERPRINTF, did, &tmp_len);    
    
    return 0;
}

/*************************************************************************
 * function:    uds_did_set_app_soft_finger
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_set_app_soft_finger(unsigned char *did, unsigned int len)
{
    if (9 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "set app soft finger len error, len:%d\r\n", len);
//        m_log("set app soft finger len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
    uds_eflash_set_opt_st(EFLASH_C_FINGERPRINT, 1);
    cfg_set_para(CFG_ITEM_FINGERPRINTF, did, 9);

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_vehicle_sn
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_part_sn(unsigned char *did, unsigned int len)
{
    unsigned int length = 9;

    if (9 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get vehicle sn len error, len:%d\r\n", len);
//        m_log("get vehicle sn len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
    char tmp_sn[10] = "B00046928";

    memcpy(tmp_sn, funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_part_sn, 10);

//    if(funconfig_Vehtype_table)

    memcpy(did, tmp_sn, strlen(tmp_sn));
    
    for(uint8_t i = strlen(tmp_sn); i < length; i++)
    {
        did[i] = 0x20;
    }

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_ecu_soft_ver
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_ecu_soft_ver(unsigned char *did, unsigned int len)
{
    unsigned int length = 9;

    if (9 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get ecu soft ver len error, len:%d\r\n", len);
//        m_log("get ecu soft ver len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
    FIRST_Info FirstResetFlag = {0};
	FIRST_read(&FirstResetFlag);

	Debug_Printf(PRINT_LEVEL_LOG, "FirstResetFlag[0] = %02x\r\n", FirstResetFlag.info);

	if(FirstResetFlag.info == 0xA4)
	{

	    FIRST_Info data = {0};
	    FIRST_write(&data);

	    //cfg_get_para(CFG_ITEM_BACKSOFT, did, &length);

	    for(uint8_t i = strlen(did); i < length; i++)
	    {
	        did[i] = 0x20;
	    }

	    Debug_Printf(PRINT_LEVEL_LOG, "return last ecu soft version.\r\n");

	    return 0;
	}

//    memcpy(did, ECU_SVER, strlen(ECU_SVER));
    memcpy(did, funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_soft_ver,
    		strlen(funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_soft_ver));
    
    for(uint8_t i = strlen(funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_soft_ver); i < length; i++)
    {
        did[i] = 0x20;
    }

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_ecu_hard_ver
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_ecu_hard_ver(unsigned char *did, unsigned int len)
{
    unsigned int length = 9;

    if (9 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get ecu hard ver len error, len:%d\r\n", len);
//        m_log("get ecu hard ver len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
//    memcpy(did, ECU_HVER, strlen(ECU_HVER));
    memcpy(did, funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_hard_ver,
    		strlen(funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_hard_ver));
    
    for(uint8_t i = strlen(funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_hard_ver); i < length; i++)
    {
        did[i] = 0x20;
    }

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_vehicle_soft_sn
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_soft_part_sn(unsigned char *did, unsigned int len)
{
    unsigned int length = 16;

    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get vehicle soft sn len error, len:%d\r\n", len);
//        m_log("get vehicle soft sn len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
    char tmp_sn[16] = "703002735AA0";
    memcpy(did, tmp_sn, strlen(tmp_sn));
    
    for(uint8_t i = strlen(tmp_sn); i < length; i++)
    {
        did[i] = 0x20;
    }

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_back_soft_ver
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_back_soft_ver(unsigned char *did, unsigned int len)
{
    unsigned int length = 9;

    if (9 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get back soft ver len error, len:%d\r\n", len);
//        m_log("get back soft ver len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    cfg_get_para(CFG_ITEM_BACKSOFT, did, &length);
    
    for(uint8_t i = strlen(did); i < length; i++)
    {
        did[i] = 0x20;
    }

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_supplier_code
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_supplier_code(unsigned char *did, unsigned int len)
{
    unsigned int length = 10;

    if (10 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get supplier code len error, len:%d\r\n", len);
//        m_log("get supplier code len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
    char tmp_code[10] = "A010E01111";
    memcpy(did, tmp_code, strlen(tmp_code));
    
    for(uint8_t i = strlen(tmp_code); i < length; i++)
    {
        did[i] = 0x20;
    }

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_ecu_sn
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_ecu_sn(unsigned char *did, unsigned int len)
{
    char buf[20] = {0};
    unsigned serial_number = 0;

    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get supplier code len error, len:%d\r\n", len);
//        m_log("get supplier code len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    uint8_t snlen = 8;
    uint8_t sndata[10] = {0};
    cfg_get_para(CFG_ITEM_SN, sndata, &snlen);

    if(FUNC_VEHTYPE_B60VS == Function_Configuration_ptr()->veh_info_index)
    {
    	snprintf(buf, 17," JWB60VS%s", sndata);
    }
    else if(FUNC_VEHTYPE_B41VS == Function_Configuration_ptr()->veh_info_index)
    {
    	snprintf(buf, 17," JWB41VS%s", sndata);
    }

    memcpy(did, buf, 16);

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_vin
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_vin(unsigned char *did, unsigned int len)
{
    unsigned int tmp_len = 17;
//    if (17 != len)
//    {
//        Debug_Printf(PRINT_LEVEL_LOG, "get vin len error, len:%d", len);
//        return UDS_INVALID_PARA;
//    }
    
    cfg_get_para(CFG_ITEM_VIN, did, &tmp_len);
    
    return 0;
}

/*************************************************************************
 * function:    uds_did_set_vin
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
extern void BT_UART_SEND(const char *buf, int len);
uint8_t vin_change = 0;
int uds_did_set_vin(unsigned char *did, unsigned int len)
{
    if (17 != len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "set vin len error, len:%d\r\n", len);
//        m_log("set vin len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
    uint8_t temp[50] = "";
    uint8_t tmp_vin[10] = "";
    memcpy(tmp_vin, &did[9], 8);
    if(FUNC_VEHTYPE_B60VS == Function_Configuration_ptr()->veh_info_index)
    {
    	sprintf(temp,"AT#MMBJ60-%s\r\n", tmp_vin);//取后8字符
    }
    else if(FUNC_VEHTYPE_B41VS == Function_Configuration_ptr()->veh_info_index)
    {
    	sprintf(temp,"AT#MMBJ41-%s\r\n", tmp_vin);//取后8字符
    }
//    sprintf(temp,"AT#MMBJ60-%s\r\n", tmp_vin);//取后8字符
    BT_UART_SEND(temp, strlen(temp));

    cfg_set_para(CFG_ITEM_VIN, did, 17);
    vin_change = 1;
    
    return 0;
}

/*************************************************************************
 * function:    uds_did_ecu_name
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_ecu_name(unsigned char *did, unsigned int len)
{
	unsigned int length = 9;
    if (9 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get ecu  name len error, len:%d\r\n", len);
//        m_log("get ecu  name len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    char data[9] = "     SBOX";

    strncpy(did, data, 9);

    return 0;
}


/*************************************************************************
 * function:    HexToStr
 * description:  
 * param:       (unsigned char*) pbDest 
 * param:       (const unsigned char*) pbSrc 
 * param:       (int) nLen 
 * return:      (void)
*************************************************************************/
void HexToStr(unsigned char *pbDest,const unsigned char *pbSrc, int nLen)
{
    char ddl, ddh;
    int i;

    for (i = 0; i < nLen; i++)
    {
        ddh = 48 + pbSrc[i] / 16;
        ddl = 48 + pbSrc[i] % 16;

        if (ddh > 57)
        {
            ddh = ddh + 7;
        }

        if (ddl > 57)
        {
            ddl = ddl + 7;
        }

        pbDest[i * 2] = ddh;
        pbDest[i * 2 + 1] = ddl;
    }

    pbDest[nLen * 2] = '\0';
}

/*************************************************************************
 * function:    uds_did_get_VehicleConfiguration
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_VehicleConfiguration(unsigned char *did, unsigned int len)
{
	unsigned int length = 24;
    char c_buf[28] = {0};
    char h_buf[28] = {0};
    if (24 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get VehiConfig len error, len:%d\r\n", len);
//        m_log("get VehiConfig len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    cfg_get_para(CFG_ITEM_VEHI_CONFIG, c_buf, &length);
    // StrToHex(h_buf, c_buf, 24);
    memcpy(did, c_buf, 24);

    return 0;
}

/*************************************************************************
 * function:    uds_did_set_VehicleConfiguration
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_set_VehicleConfiguration(unsigned char *did, unsigned int len)
{
	unsigned int length = 24;
    char buf[28] = {0};
    if (24 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "set VehiConfig len error, len:%d\n", len);
//        m_log("get VehiConfig len error, len:%d\n", len);
        return UDS_INVALID_PARA;
    }

    //HexToStr(buf, did, 24);
    cfg_set_para(CFG_ITEM_VEHI_CONFIG, did, 24);

    if(0 == memcmp(did, "B60VS0000000000000000000", 24))
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "uds set config code --> B60VS.\r\n");
    	set_funconfig_value(FUNC_VEHTYPE_B60VS);
    }
    else if(0 == memcmp(did, "B41VS0000000000000000000", 24))
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "uds set config code --> B41VS.\r\n");
    	set_funconfig_value(FUNC_VEHTYPE_B41VS);
    }
    else
	{
    	Debug_Printf(PRINT_LEVEL_LOG, "uds use default cfg --> B60VS.\r\n");
    	set_funconfig_value(FUNC_VEHTYPE_B60VS);
	}

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_current_part
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_current_part(unsigned char *did, unsigned int len)
{
    unsigned int length = 1;
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get ecu name len error, len:%d\r\n", len);
//        m_log("get ecu name len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    cfg_get_para(CFG_ITEM_CURRENT_PART, did, &length);

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_update_tried_cnt
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_update_tried_cnt(unsigned char *did, unsigned int len)
{
    unsigned int length = 4;
    if (4 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get update tried cnt len error, len:%d\r\n", len);
//        m_log("get update tried cnt len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    int cnt = 0;
    cfg_get_para(CFG_ITEM_UPDATE_TRIED, &cnt, &length);

    intToCharArray(cnt, did);

    return 0;
}

// /*************************************************************************
//  * function:    uds_did_get_dependecy_check_cnt
//  * description:  
//  * param:       (unsigned char*) did 
//  * param:       (unsigned int) len 
//  * return:      (int)
// *************************************************************************/
// int uds_did_get_dependecy_check_cnt(unsigned char *did, unsigned int len)
// {
//     unsigned int length = 4;
//     if (4 > len)
//     {
//         Debug_Printf(PRINT_LEVEL_LOG, "get dependecy check cnt len error, len:%d", len);
//         return UDS_INVALID_PARA;
//     }

//     int cnt = 0;
//     cfg_get_para(CFG_ITEM_DEPENDECY_CHECK, &cnt, &length);

//     intToCharArray(cnt, did);

//     return 0;
// }

/*************************************************************************
 * function:    uds_did_get_publid_key_status
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_publid_key_status(unsigned char *did, unsigned int len)
{
    unsigned int length = 1;
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get publid key status len error, len:%d\r\n", len);
//        m_log("get publid key status len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
    did[0] = 0x01;
    //0x00:无签名公钥
    //0x01:奇瑞正式签名公钥
    //0x02:非奇瑞正式签名公钥
    //0x03:奇瑞正式签名公钥和非奇瑞正式签名公钥

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_app_hash256
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_app_hash256(unsigned char *did, unsigned int len)
{
    unsigned int length = 1;
    if (32 != len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get app hash256 len error, len:%d\r\n", len);
//        m_log("get app hash256 len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    memcpy(did, PamBuffer.AppHash256, 32);

    return 0;
}

/*================================================================
              UDS SYSTEM DID END
================================================================*/


/*================================================================
              UDS ECU DID START
================================================================*/

/*************************************************************************
 * function:    uds_did_get_pow_voltage
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_pow_voltage(unsigned char *did, unsigned int len)
{
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get pow voltage len error, len:%d\r\n", len);
//        m_log("get pow voltage len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    did[0] = (uint8_t *)(Get_VIN_VOL() / 1000);
    return 0;
}

/*************************************************************************
 * function:    uds_did_get_bat_voltage
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_bat_voltage(unsigned char *did, unsigned int len)
{
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get bat voltage len error, len:%d\r\n", len);
//        m_log("get bat voltage len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    did[0] = (uint8_t *)(Get_BAT_VOL() / 1000);
    return 0;
}

/*************************************************************************
 * function:    uds_did_get_sbox_clock
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_sbox_clock(unsigned char *did, unsigned int len)
{
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get sbox clock len error, len:%d\r\n", len);
//        m_log("get sbox clock len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    CTime tmr = {1,1,1,1,1,1};
	PCF85163_getTime(&tmr);
//    Debug_Printf(PRINT_LEVEL_LOG,"sbox clock(20%02d/%02d/%02d %02d:%02d:%02d)\r\n", tmr.nYear,tmr.nMonth,tmr.nDay,tmr.nHour,tmr.nMin,tmr.nSec );
	did[0] = tmr.nYear;//+2000为实际年份
	did[1] = tmr.nMonth;
	did[2] = tmr.nDay;
	did[3] = tmr.nHour;
	did[4] = tmr.nMin;
	did[5] = tmr.nSec;

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_gps_ant
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
extern short GetSboxStatus(SBOX_ST st);
int uds_did_get_gps_ant(unsigned char *did, unsigned int len)       
{
	did[0] = (uint8_t *)GetSboxStatus(SBOX_ST_GPSANT);
  
	return 0;
}

/*************************************************************************
 * function:    uds_did_get_tt_ant
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_tt_ant(unsigned char *did, unsigned int len)      
{
	did[0] = (uint8_t *)GetSboxStatus(SBOX_ST_TTANT);

	return 0;
}

/*************************************************************************
 * function:    uds_did_get_gnss_st
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_gnss_st(unsigned char *did, unsigned int len)      
{
	did[0] = (uint8_t *)GetSboxStatus(SBOX_ST_GPSMODULE);

	return 0;
}

/*************************************************************************
 * function:    uds_did_get_bt_module_status
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_bt_module_status(unsigned char *did, unsigned int len)
{
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get bt module status len error, len:%d\r\n", len);
//        m_log("get bt module status len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    did[0] = (uint8_t *)GetSboxStatus(SBOX_ST_BTMODULE);
    
    return 0;
}

/*************************************************************************
 * function:    uds_did_get_tt_module_status
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_tt_module_status(unsigned char *did, unsigned int len)
{
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get tt module status len error, len:%d\r\n", len);
//        m_log("get tt module status len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    did[0] = (uint8_t *)GetSboxStatus(SBOX_ST_TTMODULE);
    
    return 0;
}

/*************************************************************************
 * function:    uds_did_get_message_cnt
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_message_cnt(unsigned char *did, unsigned int len)
{
    if (2 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get message cnt len error, len:%d\r\n", len);
//        m_log("get message cnt len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
    int tmp_cnt = PamBuffer.MessageCnt;
    did[0] = (tmp_cnt >> 8) & 0xFF;
    did[1] = tmp_cnt & 0xFF;

    return 0;
}

/*************************************************************************
 * function:    uds_did_set_message_cnt
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_set_message_cnt(unsigned char *did, unsigned int len)
{
    if (2 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "set message cnt len error, len:%d\r\n", len);
//        m_log("set message cnt len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

	int cnt = 0;
	cnt |= did[0] << 8;
	cnt |= did[1];

	PamBuffer.MessageCnt = cnt;
	write_param();

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_msd_cnt
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_msd_cnt(unsigned char *did, unsigned int len)
{
    if (2 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get msd cnt len error, len:%d\r\n", len);
//        m_log("get msd cnt len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    int tmp_cnt = PamBuffer.MsdCnt;
    did[0] = (tmp_cnt >> 8) & 0xFF;
    did[1] = tmp_cnt & 0xFF;

    return 0;
}

/*************************************************************************
 * function:    uds_did_set_msd_cnt
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_set_msd_cnt(unsigned char *did, unsigned int len)
{
    if (2 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "set msd cnt len error, len:%d\r\n", len);
//        m_log("set msd cnt len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

	int cnt = 0;
	cnt |= did[0] << 8;
	cnt |= did[1];

	PamBuffer.MsdCnt = cnt;
	write_param();

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_tsp_status
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_tsp_status(unsigned char *did, unsigned int len)
{
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get tsp status len error, len:%d\r\n", len);
//        m_log("get tsp status len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    did[0] = (uint8_t *)GetSboxStatus(SBOX_ST_TSPACTION);

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_sim_status
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_sim_status(unsigned char *did, unsigned int len)
{
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get sim status len error, len:%d\r\n", len);
//        m_log("get sim status len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    did[0] = (uint8_t *)GetSboxStatus(SBOX_ST_SIMACTION);

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_icc_connect_status
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_icc_connect_status(unsigned char *did, unsigned int len)
{
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get icc connect status len error, len:%d\r\n", len);
//        m_log("get icc connect status len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    did[0] = uds_diag_dev_iccnode();

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_call_center
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_call_center(unsigned char *did, unsigned int len)
{
    unsigned int tmp_len = 16;
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get call center len error, len:%d\r\n", len);
//        m_log("get call center len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    cfg_get_para(CFG_ITEM_CALL_CENTER_NUM, did, &tmp_len);

    return 0;
}

/*************************************************************************
 * function:    uds_did_set_call_center
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_set_call_center(unsigned char *did, unsigned int len)
{
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get call center len error, len:%d\r\n", len);
//        m_log("get call center len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    cfg_set_para(CFG_ITEM_CALL_CENTER_NUM, did, 16);

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_SMS_forward_platform
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_SMS_forward_platform(unsigned char *did, unsigned int len)
{
    unsigned int tmp_len = 16;
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get SMS forward platform len error, len:%d\r\n", len);
//        m_log("get SMS forward platform len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    cfg_get_para(CFG_ITEM_SMS_FORWARD_NUM, did, &tmp_len);

    return 0;
}

/*************************************************************************
 * function:    uds_did_set_SMS_forward_platform
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_set_SMS_forward_platform(unsigned char *did, unsigned int len)
{
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get SMS forward platform len error, len:%d\r\n", len);
//        m_log("get SMS forward platform len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    cfg_set_para(CFG_ITEM_SMS_FORWARD_NUM, did, 16);

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_SMS_BT_connect_status
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_SMS_BT_connect_status(unsigned char *did, unsigned int len)
{
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get SBOX BT connect status len error, len:%d\r\n", len);
//        m_log("get SBOX BT connect status len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    did[0] = !GetSboxStatus(SBOX_ST_BTCONNECT);

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_SMS_EMMC_Status
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_SMS_EMMC_Status(unsigned char *did, unsigned int len)
{
    if (1 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get EMMC status len error, len:%d\r\n", len);
//        m_log("get EMMC status len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    did[0] = uds_diag_dev_flash();

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_bt_mac
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_bt_mac(unsigned char *did, unsigned int len)
{
    unsigned int length = 20;
    uint8_t tmp_mac[20] = {0x00};
    uint8_t real_mac[11] = {0x00};
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get bt mac len error, len:%d\r\n", len);
//        m_log("get bt mac len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    cfg_get_para(CFG_ITEM_MAC, tmp_mac, &length);

    ConverStrToHex(tmp_mac, real_mac);

    did[0]  = 0x20;
    did[1]  = 0x20;
    did[2]  = 0x20;
    did[3]  = 0x20;
    did[4]  = 0x20;
    did[5]  = real_mac[0];
    did[6]  = 0x3A;
    did[7]  = real_mac[1];
    did[8]  = 0x3A;
    did[9]  = real_mac[2];
    did[10] = 0x3A;
    did[11] = real_mac[3];
    did[12] = 0x3A;
    did[13] = real_mac[4];
    did[14] = 0x3A;
    did[15] = real_mac[5];

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_tt_sw
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_tt_sw(unsigned char *did, unsigned int len)
{
    unsigned int length = 30;
    uint8_t tmp_version[30] = {0x00};
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get tt sw len error, len:%d\r\n", len);
//        m_log("get tt sw len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    cfg_get_para(CFG_ITEM_TT_SW_VERSION, tmp_version, &length);

    memcpy(did, &tmp_version[10], 16);
    for(uint8_t i = strlen(did); i < 16; i++)
    {
        did[i] = 0x20;
    }

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_tt_sw
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_tt_hw(unsigned char *did, unsigned int len)
{
    unsigned int length = 30;
    uint8_t tmp_version[30] = {0x00};
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get tt hw len error, len:%d\r\n", len);
//        m_log("get tt hw len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    cfg_get_para(CFG_ITEM_TT_HW_VERSION, tmp_version, &length);

    memcpy(did, tmp_version, 16);
    for(uint8_t i = strlen(did); i < 16; i++)
    {
        did[i] = 0x20;
    }

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_tt_sw
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_bt_sw(unsigned char *did, unsigned int len)
{
    unsigned int length = 20;
    uint8_t tmp_version[20] = {0x00};
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get bt sw len error, len:%d\r\n", len);
//        m_log("get bt sw len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    cfg_get_para(CFG_ITEM_BT_VERSION, tmp_version, &length);

    memcpy(did, &tmp_version[7], 16);
    for(uint8_t i = strlen(did); i < 16; i++)
    {
        did[i] = 0x20;
    }

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_imsi
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_imsi(unsigned char *did, unsigned int len)
{
    unsigned int length = 16;
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get imsi len error, len:%d\r\n", len);
//        m_log("get imsi len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
    cfg_get_para(CFG_ITEM_IMSI, did, &length);
    
    did[15] = 0x20;

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_imei
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_imei(unsigned char *did, unsigned int len)
{
    unsigned int length = 16;
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get imei len error, len:%d\r\n", len);
//        m_log("get imei len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

    //cfg_get_para(CFG_ITEM_IMSI, did, &length);
    memset(did, 0x20, 16);

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_iccid
 * description:  
 * param:       (unsigned char*) did 
 * param:       (unsigned int) len 
 * return:      (int)
*************************************************************************/
int uds_did_get_iccid(unsigned char *did, unsigned int len)
{
    unsigned int length = 25;
    if (20 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get ccid len error, len:%d\r\n", len);
//        m_log("get ccid len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }
    
    cfg_get_para(CFG_ITEM_ICCID, did, &length);
    
    return 0;
}

/*************************************************************************
 * function:    uds_did_get_sboxhw
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_sboxhw(unsigned char *did, unsigned int len)
{
    unsigned int length = 16;
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get sboxhw len error, len:%d\r\n", len);
//        m_log("get sboxhw len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

//    cfg_get_para(CFG_ITEM_MCU_HW_VERSION, did, &length);
    memcpy(did, H_VER, 11);

    for(uint8_t i = 11; i < 16; i++)
    {
        did[i] = 0x20;
    }

    return 0;
}

/*************************************************************************
 * function:    uds_did_get_sboxsw
 * description:
 * param:       (unsigned char*) did
 * param:       (unsigned int) len
 * return:      (int)
*************************************************************************/
int uds_did_get_sboxsw(unsigned char *did, unsigned int len)
{
    unsigned int length = 16;
    if (16 > len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get sboxsw len error, len:%d\r\n", len);
//        m_log("get sboxsw len error, len:%d\r\n", len);
        return UDS_INVALID_PARA;
    }

//    cfg_get_para(CFG_ITEM_MCU_SW_VERSION, did, &length);

    memcpy(did, funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].mcu_minor_ver, 11);

    for(uint8_t i = 11; i < 16; i++)
    {
        did[i] = 0x20;
    }

    return 0;
}

/*================================================================
              UDS ECU DID END
================================================================*/

/*test*/
int uds_did_get_gps_mode(unsigned char *did, unsigned int len)
{
    did[0] = 2;
    return 0;
}

int uds_did_get_wakup_src(unsigned char *did, unsigned int len)
{
    did[0] = 1;
    return 0;
}

