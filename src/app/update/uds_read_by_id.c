/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_read_by_id.c
 * Date       : 2024-07-02 16:59:00  
 * Author     : 
 * Description: 
*************************************************************************/
#include  <stdio.h>
#include  <stdlib.h>
#include  <string.h>
#include "uds_server.h"
#include "uds_diag.h"


/*************************************************************************
 * function:    UDS_SRV_ReadDataByID
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
int UDS_SRV_ReadDataByID(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint32_t i = 0, did = 0, m = 0, len;
    int ret;

    if ((pdu_dlc != 3) | ((pdu_dlc % 2) == 0))
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }

    res[m++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;

    for (i = 1; i < pdu_dlc; i += 2)
    {
        did = (pdu_data[i] << 8) + pdu_data[i + 1];

        res[m++] = (uint8_t)(did >> 8);
        res[m++] = (uint8_t)did;

        len = res_len - m;
        ret = uds_diag_get_did_value(did, res + m, &len);

        if (ret != 0)
        {
        	return uds_negative_response(res, res_len, pdu_data[0], NRC_RequestOutOfRange);
        }

        m += len;
    }

    return m;
}

