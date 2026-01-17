/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_control_dtc_setting.c
 * Date       : 2024-07-02 16:59:00  
 * Author     : 
 * Description: 
*************************************************************************/
#include "uds_server.h"

/***DTCSettingType***/
#define ON               0x01
#define OFF             0x02


static uint8_t DTCSwitch = 1; //default on


/*************************************************************************
 * function:    UDS_SRV_ControlDTCSetting
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
int UDS_SRV_ControlDTCSetting(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
	int m = 0;

    if (pdu_dlc != 2)
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }

    switch (pdu_data[1] & suppressPosRspMsgIndicationBitMask)
    {
        case ON:
            DTCSwitch = 1;
            break;

        case OFF:
            DTCSwitch = 0;
            break;

        default:
            return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFuncationNotSupported);
    }

    res[m++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
    res[m++] =  pdu_data[1] ;

    if (pdu_data[1] & suppressPosRspMsgIndicationBit)
    {
        //g_u8suppressPosRspMsgIndicationFlag = 1;
		return -1;
    }
	return m;
}



/*************************************************************************
 * function:    UDS_GetDTCSetting
 * description:  
 * param:       (void) 
 * return:      (unsigned int)
*************************************************************************/
unsigned int UDS_GetDTCSetting(void)
{
    return DTCSwitch;
}

/*************************************************************************
 * function:    UDS_SetDTCOff
 * description:  
 * param:       (void) 
 * return:      (void)
*************************************************************************/
void UDS_SetDTCOff(void)
{
    DTCSwitch = 0;
}

/*************************************************************************
 * function:    UDS_SetDTCOn
 * description:  
 * param:       (void) 
 * return:      (void)
*************************************************************************/
void UDS_SetDTCOn(void)
{
    DTCSwitch = 1;
}


