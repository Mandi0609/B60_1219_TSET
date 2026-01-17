/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_diag.c
 * Date       : 2024-07-02 16:59:00  
 * Author     : 
 * Description: 
*************************************************************************/
#include <string.h>
#include "uds_diag.h"
#include "uds_diag_def.h"
#include "uds_define.h"
#include "uds_did.h"
#include <stdio.h>
#include "global.h"
#include "../midware/flash/flash.h"
#include "../midware/exflash/exflash.h"
#include "../include/candbc_set.h"
#include "../app/tboxcan/can_busoff.h"
#include "../midware/adc/adc.h"
#include "../midware/eth/eth.h"

static __attribute__ ((section(".my_data1")))unsigned char uds_diag_item_buf[DIAG_ITEM_BUF_LEN];

extern __attribute__ ((section(".my_data")))Param_Info PamBuffer;
extern int uds_ecu_flt_get(int id);
extern int SCM_START_FLAGE;
//extern int sys_start_time;

/* 0:ok  1:nok */

/****************************************************************
function:     uds_diag_dev_ttmoudle
description:  diag ttmoudle
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_ttmoudle(void)
{
	if(GetSboxStatus(SBOX_ST_TTMODULE) != 0)
	{
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_btmoudle
description:  diag btmoudle
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_btmoudle(void)
{
	if(GetSboxStatus(SBOX_ST_BTMODULE) != 0)
	{
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_flash
description:  diag flash
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
extern uint8_t flash_check();
extern uint8_t gFlashFaild;
uint8_t uds_fatreinit = 0;
int uds_flash_error_time = 0;
int uds_diag_dev_flash(void)
{
    //if((PamBuffer.reflash != 0x12345678) && (PamBuffer.endflash != 0x87654321))
//	if(!flash_check())
//    {
//    	return 1;
//    }
//
//    return 0;
	static uint8_t flash_error_cnt = 0;

	if(flash_check() > 0)
	{
		++flash_error_cnt;
	}
//	else
//	{
//		flash_error_cnt = 0;
//	}

	gFlashFaild = 0;

	if(flash_error_cnt > 5)
	{
		if(uds_fatreinit == 0)
		{
			uds_fatreinit = 1;
			uds_flash_error_time = xTaskGetTickCount();
		}
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_gpsant
description:  diag gps module
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_gpsant(void)
{
//	extern GNSS_ANT_STATUS check_gps_ant();
//	if(check_gps_ant() != 0)
	if(GetSboxStatus(SBOX_ST_GPSANT) != 0)
	{
		return 1;
	}

	return 0;
}

/****************************************************************
function:     uds_diag_dev_gpsmoudle
description:  diag gpsmoudle
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_gpsmoudle(void)
{
	if(GetSboxStatus(SBOX_ST_GPSMODULE) != 0)
	{
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_ttant
description:  diag ttant
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_ttant(void)
{
//    extern TT_ANT_STATUS check_TT_ant();
//	if(check_TT_ant() != 2)
    if(GetSboxStatus(SBOX_ST_TTANT) != 0)
	{
		return 1;
	}

	return 0;
}

/****************************************************************
function:     uds_diag_dev_sim
description:  diag sim
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_sim(void)
{
//    if(((xTaskGetTickCount() - sys_start_time) > 60*1000) && !SCM_START_FLAGE)   //sim卡检测必须是天通返回下来的
//	if(!SCM_START_FLAGE)
	if(GetSboxStatus(SBOX_ST_SIM) != 0)
    {
        return 1;
    }

    return 0;
}

/****************************************************************
function:     uds_diag_dev_netreg
description:  diag netreg
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_netreg(void)
{
	if(GetSboxStatus(SBOX_ST_TTNETWORK) == 3)
	{
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_btconnect
description:  diag btconnect
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
extern uint8_t g_BT_rebootcount;
int uds_diag_dev_btconnect(void)
{
//	if(g_BT_rebootcount >= 5)/* 通话时才会出现蓝牙断连问题 */
	if((GetSboxStatus(SBOX_ST_BTMODULE) != 0) && (g_BT_rebootcount > 3))
	{
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_msdsend
description:  diag msdsend
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
extern uint8_t gMsdSendFaild;
int uds_diag_dev_msdsend(void)
{
	if(gMsdSendFaild)/* 短信发送异常 */
	{
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_powhigh
description:  diag powhigh
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_powhigh(void)
{
//	if(Get_VIN_VOL() >= 16000)
	if(GetSboxStatus(SBOX_ST_VIN) == 1)
	{
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_powlow
description:  diag powlow
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_powlow(void)
{
//	if(Get_VIN_VOL() <= 9000)
	if(GetSboxStatus(SBOX_ST_VIN) == 2)
	{
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_bat
description:  diag bat
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_bat(void)
{
//    extern BAT_STATUS Get_BAT_status();
//	if(Get_BAT_status() != 0)
	if(GetSboxStatus(SBOX_ST_BAT) != 0)
	{
		return 1;
	}

	return 0;
}

/****************************************************************
function:     uds_diag_dev_eth_port
description:  diag oneboxnode
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_eth_port(void)
{
	if(eth_link_check() == ETH_LINK_DOWM)
	{
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_cgw
description:  diag oneboxnode
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_cgw(void)
{
	if(uds_ecu_flt_get(ECU_NODE_ID_CGW1) == 1)
	{
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_iccnode
description:  diag iccnode
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
extern int RecvAppHeartBeat;
int uds_diag_dev_iccnode(void)
{
	 if((xTaskGetTickCount() > 60000) && ((xTaskGetTickCount() - RecvAppHeartBeat) > 5000))
	 {
	 	return 1;
	 }

    return 0;
}

/****************************************************************
function:     uds_diag_dev_tboxnode
description:  diag tboxnode
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_tboxnode(void)
{
	if(uds_ecu_flt_get(ECU_NODE_ID_TBOX1) == 1)
	{
		return 1;
	}

    return 0;
}

/****************************************************************
function:     uds_diag_dev_busoff
description:  diag gps module
input:        none
output:       none
return:       0 indicates no fault;
              1 indicates fault
****************************************************************/
int uds_diag_dev_busoff(void)
{
	if(get_can_busoff_flag(0) == 1)
	{
		return 1;
	}

    return 0;
}

void uds_update_diag_data()
{
    if(DTC_flash_write(uds_diag_item_buf, sizeof(uds_diag_item_buf)) == 0)
    {
        Debug_Printf(PRINT_LEVEL_LOG,"uds_update_diag_data DTC faild!!!\r\n");
//        m_log("uds_update_diag_data DTC faild!!!\r\n");
    }
}


int uds_get_diag_data()
{
	if(DTC_flash_read(uds_diag_item_buf, sizeof(uds_diag_item_buf)) == 0)
    {
        //Debug_Printf(PRINT_LEVEL_LOG,"uds_update_diag_data DTC faild!!!\r\n");
        return -1;
    }
    return 0;
}

/**************************************************************************
function:     uds_diag_init
description:  init uds diag module,must used behind INIT_PHASE_RESTORE !!!
input:        DIAG_DATA_TYPE type
              unsigned int len
output:       none
return:       0 indicates success;
              others indicates failed
**************************************************************************/
int uds_diag_init(void)
{
    int ret = 0;
    int i, j, k;
    int offset = 0, size = 0;
    //char ver[32];
    //unsigned int len = 0;

    Debug_Printf(PRINT_LEVEL_LOG,"[uds_diag_init] uds_diag_init start!\r\n");

    memset(uds_diag_item_buf, 0, sizeof(uds_diag_item_buf));

    for (i = 0; i < sizeof(diag_table) / sizeof(DIAG_ITEM_INFO); i++)
    {
        for (j = 0; j < DIAG_MAX_DID_CNT; j++)
        {
            if (DID_INVALID != diag_table[i].freeze[j])
            {
                for (k = 0; k < sizeof(diag_did_table) / sizeof(DIAG_ITEM_DID); k++)
                {
                    if (diag_did_table[k].id == diag_table[i].freeze[j])
                    {
                        size = size + diag_did_table[k].len;
                        break;
                    }
                }

                if (k >= sizeof(diag_did_table) / sizeof(DIAG_ITEM_DID))
                {
                    Debug_Printf(PRINT_LEVEL_LOG,"invalid did, did:%u\n", diag_table[i].freeze[j]);
//                    m_log("invalid did, did:%u\n", diag_table[i].freeze[j]);
                    return UDS_INVALID_PARA;
                }

            }
            else
            {
                break;
            }
        }

        /* compute each para length and offset */
        diag_table[i].offset    = offset;
        diag_table[i].confirmed = (unsigned int *)(uds_diag_item_buf + offset);
        diag_table[i].len       = size + sizeof(unsigned int);  /* include confirmed flag */
        offset = offset + diag_table[i].len;
        size = 0;
    }

    if ((diag_table[i - 1].offset +  diag_table[i - 1].len) > DIAG_ITEM_BUF_LEN)
    {
        Debug_Printf(PRINT_LEVEL_LOG,"diag para buf overflow, total len:%u\r\n",
              diag_table[i - 1].offset +  diag_table[i - 1].len);

//        m_log("diag para buf overflow, total len:%u\r\n",
//              diag_table[i - 1].offset +  diag_table[i - 1].len);
        return UDS_PARA_OVERFLOW;
    }

    /* get history fault information */
    ret = uds_get_diag_data();
    
    if (0 != ret)
    {
        Debug_Printf(PRINT_LEVEL_LOG,"get uds fault diag info failed\r\n");
//        m_log("get uds fault diag info failed\r\n");
        return ret;
    }

    //uds_diag_vehicle_type_init();

    return 0;
}

/**************************************************************************
function:     uds_diag_gen_freeze
description:  diag devices and generate freeze
input:        DIAG_DEF_ITEM_ID id
output:       none
return:       none
**************************************************************************/
void uds_diag_gen_freeze(DIAG_DEF_ITEM_ID id)
{
    int i, j, offset;
    /* geely */
    offset = diag_table[id].offset + sizeof(unsigned int);

    for (i = 0; i < DIAG_MAX_DID_CNT; i++)
    {
        if (DID_INVALID == diag_table[id].freeze[i])
        {
            break;
        }
        else
        {
            for (j = 0; j < sizeof(diag_did_table) / sizeof(DIAG_ITEM_DID); j++)
            {
                if (diag_did_table[j].id == diag_table[id].freeze[i])
                {
                    //offset = diag_table[id].offset + sizeof(unsigned int);
                    diag_did_table[j].get(uds_diag_item_buf + offset, diag_did_table[j].len);
                    offset += diag_did_table[j].len;
                    break;
                }
            }
        }
    }
}

/**************************************************************************
function:     uds_diag_one_device
description:  diag a devices be appointed
input:        DIAG_DEF_ITEM_ID id
output:       none
return:       none
**************************************************************************/
void uds_diag_one_device(DIAG_DEF_ITEM_ID id)
{
    unsigned char diag_ret;

    if ((DIAG_ITEM_NUM <= id) || (NULL == diag_table[id].fun))
    {
        Debug_Printf(PRINT_LEVEL_LOG,"can not diag this devices,id: %d\n", id);
//    	m_log("can not diag this devices,id: %d\n", id);
        return;
    }

    diag_ret = diag_table[id].fun();

    /* no fault */
    if (!diag_ret)
    {
        diag_table[id].counter = 0;
    }
    else
    {
        if (diag_table[id].counter < diag_table[id].thsd)
        {
            diag_table[id].counter++;
        }
        else
        {
            /* if freeze frame is not exist,generate it */
            if (!(*(diag_table[id].confirmed)))
            {
                *(diag_table[id].confirmed) = 1;
                uds_diag_gen_freeze(id);
            }
        }
    }
}



/**************************************************************************
function:     uds_diag_all_devices
description:  diag all the devices about tbox
input:        DIAG_DEF_ITEM_ID id
output:       none
return:       none
**************************************************************************/
uint8_t uds_diag_log_flag = 0;
void uds_diag_all_devices(void)
{
    int i;
    unsigned int  pre_confirmed;
    unsigned char is_gen_freeze = 0;

    if(0)//( lcctrl_get_appTask_work_flag(FOTA_TASK) )
    {
        return;
    }
    
    if (0 == UDS_GetDTCSetting())
    {
        return;
    }

    for (i = 0; i < DIAG_ITEM_NUM; i++)
    {
        pre_confirmed = *(diag_table[i].confirmed);
        uds_diag_one_device(i);

        /* new confirmed fault generated */
        if ((0 == pre_confirmed) && (1 == *(diag_table[i].confirmed)))
        {
            is_gen_freeze = 1;
            Debug_Printf(PRINT_LEVEL_DEBUG,"is_gen_freeze:[%d] %d", i, is_gen_freeze);
        }
    }

    if (is_gen_freeze)
    {
    	uds_diag_log_flag = 1;
        /* save freeze frame and confirmed flag */
        uds_update_diag_data();
    }
}

/**************************************************************************
function:     uds_diag_vin
description:  diag vin the devices about sbox
input:        DIAG_DEF_ITEM_ID id
output:       none
return:       none
**************************************************************************/
void uds_diag_vin(void)
{
    int i;
    unsigned int  pre_confirmed;
    unsigned char is_gen_freeze = 0;

    if(0)//( lcctrl_get_appTask_work_flag(FOTA_TASK) )
    {
        return;
    }

    if (0 == UDS_GetDTCSetting())
    {
        return;
    }

    for (i = 7; i < 9; i++)
    {
        pre_confirmed = *(diag_table[i].confirmed);
        uds_diag_one_device(i);

        /* new confirmed fault generated */
        if ((0 == pre_confirmed) && (1 == *(diag_table[i].confirmed)))
        {
            is_gen_freeze = 1;
            Debug_Printf(PRINT_LEVEL_DEBUG,"is_gen_freeze:[%d] %d", i, is_gen_freeze);
        }
    }

    if (is_gen_freeze)
    {
        /* save freeze frame and confirmed flag */
        uds_update_diag_data();
    }
}

/**************************************************************************
function:     uds_diag_get_dtc_num
description:  get confirm and unconfirm dtc number
input:        none
output:       none
return:       counter
**************************************************************************/
unsigned int uds_diag_get_dtc_num(void)
{
    int i, counter = 0;

    for (i = 0; i < DIAG_ITEM_NUM; i++)
    {
        if (*(diag_table[i].confirmed) || diag_table[i].counter > 0)
        {
            counter++;
        }
    }

    return counter;
}

/**************************************************************************
function:     uds_diag_get_dtc_num
description:  get confirm dtc number
input:        none
output:       none
return:       counter
**************************************************************************/
unsigned int uds_diag_get_cfm_dtc_num(void)
{
    int i, counter = 0;

    for (i = 0; i < DIAG_ITEM_NUM; i++)
    {
        if (*(diag_table[i].confirmed))
        {
            counter++;
        }
    }

    return counter;
}

/**************************************************************************
function:     uds_diag_get_uncfm_dtc_num
description:  get unconfirm dtc num
input:        none
output:       none
return:       0 indicates success;
              others indicates failed
**************************************************************************/
unsigned int uds_diag_get_uncfm_dtc_num(void)
{
    int i, counter = 0;

    for (i = 0; i < DIAG_ITEM_NUM; i++)
    {
        if (diag_table[i].counter > 0)
        {
            counter++;
        }
    }

    return counter;
}

/**************************************************************************
function:     uds_diag_is_cfm_dtc_valid
description:  verify id whether is confirm dtc
input:        none
output:       none
return:       0 indicates success;
              others indicates failed
**************************************************************************/
unsigned int uds_diag_is_cfm_dtc_valid(DIAG_DEF_ITEM_ID id)
{
    return *(diag_table[id].confirmed);
}

/**************************************************************************
function:     uds_diag_is_uncfm_dtc_valid
description:  verify id whether is unconfirm dtc
input:        DIAG_DEF_ITEM_ID id
output:       none
return:       0 indicates success;
              others indicates failed
**************************************************************************/
unsigned int uds_diag_is_uncfm_dtc_valid(DIAG_DEF_ITEM_ID id)
{
    if (diag_table[id].counter > 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

/**************************************************************************
function:     uds_diag_get_dtc
description:  get the dtc information by appointed
input:        DIAG_DEF_ITEM_ID id
output:       none
return:       0 indicates success;
              others indicates failed
**************************************************************************/
unsigned char *uds_diag_get_dtc(DIAG_DEF_ITEM_ID id)
{
    return (unsigned char *)diag_table[id].dtc;
}

/**************************************************************************
function:     uds_diag_get_dtc_name
description:  get the dtc information by appointed
input:        DIAG_DEF_ITEM_ID id
output:       none
return:       0 indicates success;
              others indicates failed
**************************************************************************/
unsigned char *uds_diag_get_dtc_name(DIAG_DEF_ITEM_ID id)
{
    return (unsigned char *)diag_table[id].name;
}

/**************************************************************************
function:     uds_diag_get_did_value
description:  set did value
input:        unsigned short did
output:       unsigned char* value,
              unsigned int *len
return:       0 indicates success;
              others indicates failed
**************************************************************************/
int uds_diag_get_did_value(unsigned short did, unsigned char *value, unsigned int *len)
{
    int i, ret;
    unsigned short uint16_value;
    unsigned int   uint32_value;

    for (i = 0; i < sizeof(diag_did_table) / sizeof(DIAG_ITEM_DID); i++)
    {
        if (diag_did_table[i].id == did)
        {
            break;
        }
    }

    if(diag_did_table[i].get == NULL)
    {
        return UDS_INVALID_PARA;
    }

    if (i >= sizeof(diag_did_table) / sizeof(DIAG_ITEM_DID))
    {
        Debug_Printf(PRINT_LEVEL_LOG,"invalid did, did:%u, len:%u\n", did, *len);
//        m_log("invalid did, did:%u, len:%u\n", did, *len);
        return UDS_INVALID_PARA;
    }

    if (*len < diag_did_table[i].len)
    {
        Debug_Printf(PRINT_LEVEL_LOG,"buffer overlflow, did:%u, len:%u\n", did, *len);
//        m_log("buffer overlflow, did:%u, len:%u\n", did, *len);
        return UDS_INVALID_PARA;
    }

    ret = diag_did_table[i].get(value, *len);

	 

    if (ret != 0)
    {
        Debug_Printf(PRINT_LEVEL_LOG,"get did failed, did:%u, ret:0x%08x\r\n", did, ret);
//        m_log("get did failed, did:%u, ret:0x%08x\r\n", did, ret);
        return ret;
    }

    if (DIAG_DATA_USHORT == diag_did_table[i].type)
    {
        uint16_value = (value[0] >> 8) +  value[1];
        memcpy(value, &uint16_value, sizeof(uint16_value));
    }

    if (DIAG_DATA_UINT == diag_did_table[i].type)
    {
        uint32_value = (value[0] >> 24) + (value[1] >> 16) + (value[2] >> 8) + value[3];
        memcpy(value, &uint32_value, sizeof(uint32_value));
    }

    *len = diag_did_table[i].len;


    return 0;
}

/**************************************************************************
function:     uds_diag_set_did_value
description:  set did value
input:        unsigned short did,
              unsigned char* value,
              unsigned int len
output:       none
return:       0 indicates success;
              others indicates failed
**************************************************************************/
int uds_diag_set_did_value(unsigned short did, unsigned char *value, unsigned int len)
{
    int i, ret;
    unsigned short temp1;
    unsigned int   temp2;

    for (i = 0; i < sizeof(diag_did_table) / sizeof(DIAG_ITEM_DID); i++)
    {
        if (diag_did_table[i].id == did)
        {
            break;
        }
    }
    
    if(diag_did_table[i].set == NULL)
    {
        return NRC_RequestOutOfRange;
    }

    if (i >= sizeof(diag_did_table) / sizeof(DIAG_ITEM_DID))
    {
        Debug_Printf(PRINT_LEVEL_LOG,"invalid did, did:%u, len:%u\n", did, len);
//        m_log("invalid did, did:%u, len:%u\n", did, len);
        return NRC_RequestOutOfRange;
    }

    if (len != diag_did_table[i].len)
    {
        Debug_Printf(PRINT_LEVEL_LOG,"invalid did length, did:%u, len:%u\n", did, len);
//        m_log("invalid did length, did:%u, len:%u\n", did, len);
        return NRC_IncorrectMessageLengthOrInvailFormat;
    }

    if (DIAG_DATA_USHORT == diag_did_table[i].type)
    {
        temp1 = (value[0] >> 8) +  value[1];
        memcpy(value, &temp1, sizeof(temp1));
    }

    if (DIAG_DATA_UINT == diag_did_table[i].type)
    {
        temp2 = (value[0] >> 24) + (value[1] >> 16) + (value[2] >> 8) + value[3];
        memcpy(value, &temp2, sizeof(temp2));
    }

    ret = diag_did_table[i].set(value, len);

    if (ret < 0)
    {
        return NRC_IncorrectMessageLengthOrInvailFormat;
    }
    else if (ret > 0)
    {
        return ret;
    }

    return 0;
}

/**************************************************************************
function:     uds_diag_get_freeze
description:  get the freeze information锟斤拷len锟斤拷and num
input:        DIAG_DEF_ITEM_ID id,
output:       unsigned char *freeze,
              unsigned int *len,
              unsigned int *did_num
return:       0 indicates success;
              others indicates failed
**************************************************************************/
int uds_diag_get_freeze(DIAG_DEF_ITEM_ID id, unsigned char *freeze,
                        unsigned int *len, unsigned int *did_num)
{
    int i, j,  offset = 0, did_cnt = 0;
    int current_index = 0;
    *did_num = 0;

    if (DID_INVALID == diag_table[id].freeze[0])
    {
        *len = 0;
        *did_num = 0;
        return 0;
    }

    for (i = 0; i < DIAG_MAX_DID_CNT; i++)
    {
        if (DID_INVALID != diag_table[id].freeze[i])
        {
            did_cnt++;
            freeze[offset++] = (unsigned char)(diag_table[id].freeze[i] >> 8);
            freeze[offset++] = (unsigned char)(diag_table[id].freeze[i]);

            for (j = 0; j < sizeof(diag_did_table) / sizeof(DIAG_ITEM_DID); j++)
            {
                if (diag_did_table[j].id == diag_table[id].freeze[i])
                {
                    if (diag_did_table[j].len + offset > *len)
                    {
                        Debug_Printf(PRINT_LEVEL_LOG,"buffer overflow ,did_cnt = %d , len = %d,\r\n", did_cnt , *len);
//                        m_log("buffer overflow ,did_cnt = %d , len = %d,\r\n", did_cnt , *len);
                        return NRC_RequestOutOfRange;
                    }

                    memcpy(freeze + offset, uds_diag_item_buf + diag_table[id].offset + sizeof(
                               unsigned int) + current_index,
                           diag_did_table[j].len);

                    offset += diag_did_table[j].len;
                    current_index += diag_did_table[j].len;
                    break;
                }
            }

            //log_buf_dump(LOG_UDS, "get_freeze", uds_diag_item_buf, sizeof(uds_diag_item_buf));

            if (j >= sizeof(diag_did_table) / sizeof(DIAG_ITEM_DID))
            {
                Debug_Printf(PRINT_LEVEL_LOG,"invalid id ,id = %d , freeze id = %d,\r\n", id , diag_table[id].freeze[i]);
//                m_log("invalid id ,id = %d , freeze id = %d,\r\n", id , diag_table[id].freeze[i]);
                return NRC_RequestOutOfRange;
            }
        }
        else
        {
            break;
        }
    }

    *len = diag_table[id].len - sizeof(unsigned int) + did_cnt * sizeof(unsigned short);
    *did_num  = did_cnt;

    Debug_Printf(PRINT_LEVEL_DEBUG,"did_cnt = %d , len = %d ", did_cnt , *len);

    return 0;
}

/**************************************************************************
function:     uds_diag_dtc_clear
description:  clear all the dtc information
input:        none
output:       none
return:       none
**************************************************************************/
void uds_diag_dtc_clear(void)
{
    int i;

    memset(uds_diag_item_buf, 0, sizeof(uds_diag_item_buf));

    for (i = 0; i < sizeof(diag_table) / sizeof(DIAG_ITEM_INFO); i++)
    {
        diag_table[i].counter = 0;
    }

    Debug_Printf(PRINT_LEVEL_LOG,"clear uds fault ok\r\n"); 
    uds_update_diag_data();
}

/****************************************************************
function:     uds_dtc_hex2dec
description:  convert dtc from character to long
input:        none
output:       none
return:       0 indicates success;
              others indicates failed
****************************************************************/
static uint32_t uds_dtc_hex2dec(uint8_t *dtcchar)
{
    uint8_t tempbuf[20];
    uint32_t result;

    memset(tempbuf, 0x00, sizeof(tempbuf));
    strcat((char *)tempbuf, "0x");
    strcat((char *)tempbuf, (const char *)dtcchar);
    //result = strtoul((const char *)tempbuf, 0, 16);

    return result;

}

/****************************************************************
function:     uds_shell_dump_uds
description:  dump uds information
input:        none
output:       none
return:       0 indicates success;
              others indicates failed
****************************************************************/
int uds_shell_dump_uds()
{
    int i, j, ret;
    unsigned char pre_char[4] = { 'P', 'C', 'B', 'U' };
    unsigned int  did_num, len, dtc = 0;
    unsigned char dtc_high;
    unsigned char dtc_type;
    unsigned char freeze[256];

//    #if 1
    for (i = 0; i < DIAG_ITEM_NUM; i++)
    {
        dtc      = uds_dtc_hex2dec(uds_diag_get_dtc(i)) & 0x3FFFFF;
        dtc_high = (uds_dtc_hex2dec(uds_diag_get_dtc(i)) & 0xC00000) >> 22;

        if (dtc_high >= 4)
        {
            dtc_type = '?';
        }
        else
        {
            dtc_type =  pre_char[dtc_high];
        }

        if (uds_diag_is_cfm_dtc_valid(i))
        {
            Debug_Printf(PRINT_LEVEL_LOG," DTC %s(confirm): %c%06X\r\n", uds_diag_get_dtc_name(i), dtc_type, dtc);
        }

        if (uds_diag_is_uncfm_dtc_valid(i))
        {
            Debug_Printf(PRINT_LEVEL_LOG," DTC %s(current): %c%06X\r\n", uds_diag_get_dtc_name(i), dtc_type, dtc);
        }
    }

//    #else

    for (i = 0; i < DIAG_ITEM_NUM; i++)
    {
        did_num = 0;
        len = sizeof(freeze);
        memset(freeze, 0, sizeof(freeze));
        ret = uds_diag_get_freeze(i, freeze, &len, &did_num);

        if ((ret == 0) && (len != 0) && (did_num != 0))
        {
            Debug_Printf(PRINT_LEVEL_LOG,"DTC: %s, comfirm:%d, counter:%d, did_num:%d\r\n", uds_diag_get_dtc_name(i),
                        uds_diag_is_cfm_dtc_valid(i), uds_diag_is_uncfm_dtc_valid(i), did_num);

            for (j = 0; j < len; j++)
            {
                Debug_Printf(PRINT_LEVEL_LOG,"%02x ", freeze[j]);
            }

            Debug_Printf(PRINT_LEVEL_LOG,"\r\n");
        }
    }
//    #endif

    Debug_Printf(PRINT_LEVEL_LOG,"dump uds ok\r\n");
    return 0;
}

#include "at.h"
void update_uds_info(void)
{
	if(Get_BAT_status() == BAK_OPEN)
		UpdateSboxStatus(SBOX_ST_BAT, 2);
	else if(Get_BAT_status() == BAK_NORMAL)
		UpdateSboxStatus(SBOX_ST_BAT, 0);
	else if(Get_BAT_status() == BAK_SHORT)
		UpdateSboxStatus(SBOX_ST_BAT, 1);

	if(check_gps_ant() == GNSS_ANT_STATUS_OPEN)
		UpdateSboxStatus(SBOX_ST_GPSANT, 2);
	else if(check_gps_ant() == GNSS_ANT_STATUS_OK)
		UpdateSboxStatus(SBOX_ST_GPSANT, 0);
	else if(check_gps_ant() == GNSS_ANT_STATUS_SHORT)
		UpdateSboxStatus(SBOX_ST_GPSANT, 1);

	if(check_TT_ant() == TT_ANT_STATUS_OPEN)
		UpdateSboxStatus(SBOX_ST_TTANT, 2);
	else if(check_TT_ant() == TT_ANT_STATUS_OK)
		UpdateSboxStatus(SBOX_ST_TTANT, 0);
	else if(check_TT_ant() == TT_ANT_STATUS_SHORT)
		UpdateSboxStatus(SBOX_ST_TTANT, 1);

    extern AT_INFO_T at_info;
	if(at_info.op_mode == 1)
	{
		UpdateSboxStatus(SBOX_ST_TTNETWORK, 4);
	}

	if(at_info.cfun == 0)
	{
		UpdateSboxStatus(SBOX_ST_TTNETWORK, 1);
	}
}