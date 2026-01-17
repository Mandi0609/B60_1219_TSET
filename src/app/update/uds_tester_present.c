/*****************************************************************************
*   Include Files
*****************************************************************************/
#include "uds_server.h"

#define ZeroSubFunction             0x00

int UDS_SRV_TesterPresent(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
	int m = 0;

    if (pdu_dlc != 2)
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }

    switch (pdu_data[1] & suppressPosRspMsgIndicationBitMask)
    {
        case ZeroSubFunction:

            res[m++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
            res[m++] =  pdu_data[1] ;

            if (pdu_data[1] & suppressPosRspMsgIndicationBit)
            {
                //g_u8suppressPosRspMsgIndicationFlag = 1;
				return -1;
            }

            return m;

        default:
            return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFuncationNotSupported);
    }
}



