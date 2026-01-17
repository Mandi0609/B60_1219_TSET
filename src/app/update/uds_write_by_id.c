/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_write_by_id.c
 * Date       : 2024-07-02 16:59:00  
 * Author     : 
 * Description: 
*************************************************************************/
#include <string.h>
#include <stdlib.h>
#include "uds_diag.h"
#include "uds_server.h"
#include "uds_define.h"
#include <FreeRTOS.h>
#include <task.h>
#include "global.h"
#include "../../midware/flash/flash.h"


/*************************************************************************
 * function:    UDS_SRV_WriteDataByID
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
int UDS_SRV_WriteDataByID(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    //uint8_t  Ar_u8RePDU_DATA[3];
    uint32_t value = 0;
    int ret;
    int m = 0;

    if (pdu_dlc < 3)
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }
    // nrc22
	// if (uds_ecu_get_VehicleSpeed() > 3.0)
	// {
	// 	Debug_Printf(PRINT_LEVEL_LOG,"VehicleSpeed is > 3.0 km/h");
	// 	return uds_negative_response(res, res_len, pdu_data[0], NRC_ConditionsNotCorrect);
	// }

    value = (pdu_data[1] << 8) + pdu_data[2];

    //uds_negative_response(tUDS, p_u8PDU_Data[0], NRC_RequestCorrectlyReceivedResponsePending);
    if(Get_Session_Current() == SESSION_TYPE_EXTENDED && pdu_data[1]==0xf1 && pdu_data[2]==0x84)
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_SecurityAccessDenied);
    }

    if (PamBuffer.BootValid == 0x02 || PamBuffer.BackUpValid == 0x01)//boot¿½±´ÖÐ
    {
        Debug_Printf(PRINT_LEVEL_LOG,"copying is nok!!!\r\n");
        m_log("copying is nok!!!\r\n");
        return uds_negative_response(res, res_len, pdu_data[0], NRC_RequestCorrectlyReceivedResponsePending);
    }

    ret = uds_diag_set_did_value(value, &pdu_data[3], pdu_dlc - 3);

//    Debug_Printf(PRINT_LEVEL_LOG,"pdu_dlc :%u, ret:%u", pdu_dlc, ret);

    if (ret != 0)
    {
        return uds_negative_response(res, res_len, pdu_data[0], ret);
    }

    res[m++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
    res[m++] =  pdu_data[1];
    res[m++] =  pdu_data[2];

    return m;
}



