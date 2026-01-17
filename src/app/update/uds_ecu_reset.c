/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_ecu_reset.c
 * Date       : 2022-04-22 05:39:49 
 * Author     : 
 * Description: 
*************************************************************************/
#include "uds_server.h"
#include <stdio.h>
#include "uds_eflash.h"
#include "uds_file.h"
#include "global.h"
#include "../midware/pm/power.h"
#include "../midware/can/can.h"
#include "../midware/flash/flash.h"

#define HARDRESET      0x01
#define SOFTWARERESET  0x03
//extern uint32_t SecrityAccessFailCounter;

extern uint32_t SecrityAccessFailCounter1;
bool   EcuResetFlag = false;
extern uint8_t HseInitFlag;
extern void log_close();
extern int uds_7D0_timeout,uds_750_cnt, uds_7D0_cnt;

void EcuRestResponse(uint8_t subfun)
{
	uint8_t data[8] = {0};
	uint8_t temp_data = 0;

	data[0] = 0x02;
	data[1] = 0x51;
	data[2] = subfun;

    data[3] = 0xCC;
    data[4] = 0xCC;
    data[5] = 0xCC;
    data[6] = 0xCC;
    data[7] = 0xCC;

    CAN_dbc_data_t can_buf = {0};
    can_buf.id      = UDS_CAN_ID_RES;
    can_buf.len        = 8;
    can_buf.type       = 0;
    can_buf.format     = 0;
    can_buf.isCANFDFrame      = 1;
    can_buf.time = 0;
	memcpy(can_buf.data, data, 8);
    can_send(can_buf);
}

/*************************************************************************
 * function:    UDS_SRV_EcuReset
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
int UDS_SRV_EcuReset(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
	// if(!HseInitFlag)
	// {
	// 	Debug_Printf(PRINT_LEVEL_LOG,"Hse is nok!!!\r\n");
	// 	return -1;
	// }

    if (PamBuffer.BootValid == 0x02 || PamBuffer.BackUpValid == 0x01)//boot¿½±´ÖÐ
    {
        Debug_Printf(PRINT_LEVEL_LOG,"copying is nok!!!\r\n");
        m_log("copying is nok!!!\r\n");
        return uds_negative_response(res, res_len, pdu_data[0], NRC_RequestCorrectlyReceivedResponsePending);
    }
    

	int m = 0;

//    if (uds_ecu_get_VehicleSpeed() > 5.0)
//	{
//		Debug_Printf(PRINT_LEVEL_LOG,"VehicleSpeed is > 5.0 km/h");
//		return uds_negative_response(res, res_len, pdu_data[0], NRC_ConditionsNotCorrect);
//	}

    if (pdu_dlc != 2)
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }
    else
    {
        switch (pdu_data[1] & suppressPosRspMsgIndicationBitMask)
        {
            case HARDRESET:
                res[m++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
                res[m++] =  pdu_data[1] ;

                if (pdu_data[1] & suppressPosRspMsgIndicationBit)
                {
                    g_u8suppressPosRspMsgIndicationFlag = 1;
                }
                else
                {
                	EcuRestResponse(pdu_data[1]);
                	m_log("ecu reset 11 01.\r\n");
                	log_close();
                	vTaskDelay(100UL);
                }

//                EcuResetFlag = true;
                Debug_Printf(PRINT_LEVEL_LOG,"uds_7D0_timeout %d, uds_750_cnt %d, uds_7D0_cnt %d, PamBuffer.bat_param_mon %d.\r\n", uds_7D0_timeout,uds_750_cnt, uds_7D0_cnt, PamBuffer.bat_param_mon);
                m_log("uds_7D0_timeout %d, uds_750_cnt %d, uds_7D0_cnt %d, PamBuffer.bat_param_mon %d.\r\n", uds_7D0_timeout,uds_750_cnt, uds_7D0_cnt, PamBuffer.bat_param_mon);
                sys_reset();

                break;

            case SOFTWARERESET:
                res[m++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
                res[m++] =  pdu_data[1] ;

                if (pdu_data[1] & suppressPosRspMsgIndicationBit)
                {
                    g_u8suppressPosRspMsgIndicationFlag = 1;
                }
                else
                {
                	EcuRestResponse(pdu_data[1]);
                	m_log("ecu reset 11 03.\r\n");
                	log_close();
                	vTaskDelay(100UL);
                }

//                EcuResetFlag = true;
                Debug_Printf(PRINT_LEVEL_LOG,"uds_7D0_timeout %d, uds_750_cnt %d, uds_7D0_cnt %d, PamBuffer.bat_param_mon %d.\r\n", uds_7D0_timeout,uds_750_cnt, uds_7D0_cnt, PamBuffer.bat_param_mon);
                m_log("uds_7D0_timeout %d, uds_750_cnt %d, uds_7D0_cnt %d, PamBuffer.bat_param_mon %d.\r\n", uds_7D0_timeout,uds_750_cnt, uds_7D0_cnt, PamBuffer.bat_param_mon);
                sys_reset();

                break;

            default:
                return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFuncationNotSupported);
        }

		if(g_u8suppressPosRspMsgIndicationFlag)
		{
			g_u8suppressPosRspMsgIndicationFlag = 0;
			return -1;
		}
		else
		{
			return m;
		}
    }
}



