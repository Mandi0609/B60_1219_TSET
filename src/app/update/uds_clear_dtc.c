/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_clear_dtc.c
 * Date       : 2022-04-22 05:39:49 
 * Author     : 
 * Description: 
*************************************************************************/
/*****************************************************************************
*   Include Files
*****************************************************************************/
#include "uds_server.h"
#include "uds_diag.h"
#include "global.h"
#include "../../midware/flash/flash.h"

#define ALLGROUPOFDTC                     0xFFFFFF

uint8_t clearDtcFlag = 0;

/*****************************************************************************
*   Function   :    UDS_SRV_ClearDTC
*   Description:
*   Inputs     :    None
*   Outputs    :    NULL
*   Notes      :
*****************************************************************************/
int UDS_SRV_ClearDTC(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint32_t u32GroupOfDTC;
    int m = 0;

//    if (uds_ecu_get_VehicleSpeed() > 3.0)
//    {
//        Debug_Printf(PRINT_LEVEL_LOG,"VehicleSpeed is > 3.0 km/h");
//        return uds_negative_response(res, res_len, pdu_data[0], NRC_ConditionsNotCorrect);
//    }

    if (pdu_dlc == 4)
    {
        u32GroupOfDTC = (uint32_t)pdu_data[1] | (((uint32_t)pdu_data[2]) << 8) | (((
                            uint32_t)pdu_data[3]) << 16);

        if (ALLGROUPOFDTC == u32GroupOfDTC)
        {
            if (PamBuffer.BootValid == 0x02 || PamBuffer.BackUpValid == 0x01)//boot¿½±´ÖÐ
            {
                Debug_Printf(PRINT_LEVEL_LOG,"copying is nok!!!\r\n");
                m_log("copying is nok!!!\r\n");
                return uds_negative_response(res, res_len, pdu_data[0], NRC_RequestCorrectlyReceivedResponsePending);
            }

//            uds_diag_dtc_clear();
        	clearDtcFlag = 1;
            res[m++] = pdu_data[0] + POS_RESPOND_SID_MASK;
            return m;
        }
        else
        {
            return uds_negative_response(res, res_len, pdu_data[0], NRC_RequestOutOfRange);
        }
    }
    else
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }
}



