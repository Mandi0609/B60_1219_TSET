/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_server.c
 * Date       : 2024-07-02 16:59:00  
 * Author     : 
 * Description: 
*************************************************************************/
#include "uds_define.h"
#include "uds_server.h"
#include <string.h>
#include <stdio.h>

uint8_t   g_u8CurrentSessionType = SESSION_TYPE_DEFAULT ;
uint8_t   g_u8SecurityAccess = SecurityAccess_LEVEL0 ;

uint8_t   g_u8suppressPosRspMsgIndicationFlag = 0;
uint8_t   g_u8reqmode = 0;


extern int uds_msg_ucom_chn_send(unsigned char msgtype, const unsigned char *msg, unsigned int len);

/*************************************************************************************************/
int uds_service_not_support(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_diagnostic_session_control(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_ecu_reset(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_clear_diagnostic_information(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_read_dtc_information(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_read_data_by_identifier(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_security_access(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_communication_control(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_write_data_by_identifier(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_IOcontrol_by_indentifier(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_rountine_control(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_test_present(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_control_dtc_setting(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_request_download(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_transfer_data(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int uds_request_transfer_exit(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);

/***********************************************************************************************/

const uint8_t uds_index_mask[MAX_INDEX_MASK] =
{
    /*x0 x1   x2  x3  x4  x5  x6  x7  x8  x9  xA  xB  xC  xD  xE   xF           */
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   0,     /* 0x */
    1,  2,  0,  0,  3,  0,  0,  0,  0,  4,  0,  0,  0,  0,  0,   0,     /* 1x */
    0,  0,  5,  0,  0,  0,  0,  6,  7,  0,  0,  0,  0,  0,  8,   9,     /* 2x */
    0,  10, 0,  0,  13, 0,  14, 15, 0,  0,  0,  0,  0,  0,  11,  0,     /* 3x */
    0,  0,  0,  0,  0,  12, 0,  0,  0,  0,  0,  0,  0,  0,  0,   0      /* 8x */
};

const uint8_t server_supper_table[MAX_INDEX_MASK] =
{
    /* x0    x1    x2    x3    x4    x5    x6    x7    x8    x9    xA    xB    xC    xD    xE    xF           */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,   /* 0x */
    0xFF, 0xFF, 0x00, 0x00, 0xEF, 0x00, 0x00, 0x00, 0x00, 0xED, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,   /* 1x */
    0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0x00, 0xF9, 0xFB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x79, 0x00,   /* 2x */
    0x00, 0xF9/*0xF9*/, 0x00, 0x00, 0x31, 0x00, 0x31, 0x31, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00,   /* 3x */
    0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,   /* 8x */
};

const  uds_server_func  uds_appl_table[MAX_INDEX_MASK] =
{
    &uds_service_not_support,                         /*   xx -> 0  */
    &uds_diagnostic_session_control,                    /*   10 -> 1  */
    &uds_ecu_reset,                                    /*   11 -> 2  */
    &uds_clear_diagnostic_information,                  /*   14 -> 3  */
    &uds_read_dtc_information,                          /*   19 -> 4  */
    &uds_read_data_by_identifier,                        /*   22 -> 5  */
    &uds_security_access,                              /*   27 -> 6  */
    &uds_communication_control,                        /*   28 -> 7  */
    &uds_write_data_by_identifier,                       /*   2E -> 8  */
    &uds_IOcontrol_by_indentifier,                      /*   2F -> 9  */
    &uds_rountine_control,                             /*   31 -> 10 */
    &uds_test_present,                                 /*   3E -> 11 */
    &uds_control_dtc_setting,                           /*   85 -> 12 */
    &uds_request_download,                             /*   34 -> 13 */
    &uds_transfer_data,                                /*   36 -> 14 */
    &uds_request_transfer_exit,                         /*   37 -> 15 */
};

/*****************************************************************************
*	Function:	  uds_negative_response
*	Description:  uds app layer negative response data
*	Inputs: 	  srv_id: service ID
				  nrc   : negative response code 
*	Outputs:	  *res  : point reponse data
				  rlen  : response data length
*	return:		  return negative number, inform UDS protocl stack not response
				  return positive number, inform UDS protocl stack output response
*****************************************************************************/
int uds_negative_response(uint8_t *res, int rlen, uint8_t srv_id, uint8_t nrc)
{
	if (rlen < 3)
	{
		return -1;
	}
	
        res[0] = SID_NegativeResponse ;
        res[1] = srv_id ;
        res[2] = nrc ;

    //return 3;

	/* cdd过检：当请求报文使用功能寻址时，具有 NRC0x11、NRC0x7F、NRC0x12、NRC0x7E、NRC0x31 否定码的否定响
			应报文，除非已先传输 NRC0x78，否则应不发送。 */
	if((g_u8reqmode != 0) && ((res[2] == NRC_ServiceNotSupported) ||
							   (res[2] == NRC_SubFuncationNotSupported) ||
							   (res[2] == NRC_RequestOutOfRange) ||
							   (res[2] == NRC_SubFunctionNotSupportedInActiveSession) ||
							   (res[2] == NRC_ServiceNotSupportedInActiveSession)))
	{
           return -1;
	}
	else
	{
           return 3;
	}
}

/*******************************************************************************************
function:     uds_data_request
description:  request data, Because UDS app layer is in MPU code, and UDS protocl stack is
              in MCU code锟斤拷some UDS control need MPU request MCU,for example CAN Tx/Rx enable/disable
input:     	  UDS_TL_ID id,
              uint8_t* pdu_data,
              uint16_t pdu_dlc
output:       none
return:       0 indicates success;
              others indicates failed
********************************************************************************************/
//int uds_data_request(UDS_TL_ID msg_id, uint8_t *pdu_data, uint16_t pdu_dlc)
//{
//    uint32_t pos = 0;
// 	unsigned char data[10];
//
//    data[pos++] = msg_id;
//
//    if ((NULL != pdu_data) && (0 != pdu_dlc))
//    {
//        memcpy(&data[pos], pdu_data, pdu_dlc);
//        pos += pdu_dlc;
//    }
//    else
//    {
//        return -1;
//    }
//    uds_msg_ucom_chn_send(msg_id, pdu_data, pdu_dlc);
//    DDUMP("<<<<<<<<<<<<<<<<<<uds data request<<<<<<<<<<<<<<<<<<<", (const char *)data, pos);
//    //return scom_tl_send_frame(SCOM_TL_CMD_UDS_MSG, SCOM_TL_SINGLE_FRAME, 0, data, pos);
//    return 0;
//}

/*****************************************************************************
*   Function:     uds_get_table_index
*   Description:
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
uint8_t uds_get_table_index(uint8_t      sid)
{
    uint8_t index = 79;
    uint8_t h4bit = sid & 0xF0;

    if ((h4bit == 0x00) || (h4bit == 0x10) || (h4bit == 0x20) || (h4bit == 0x30))
    {
        index = h4bit + (sid & 0x0F);
    }
    else if (h4bit == 0x80)
    {
        index = 0x40 + (sid & 0x0F);
    }

    return index;
}

/*****************************************************************************
*   Function:     uds_service_not_support
*   Description:  UDS negtive type
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_service_not_support(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
	return uds_negative_response(res, res_len, pdu_data[0], NRC_ServiceNotSupported);
}

/*****************************************************************************
*   Function:     uds_diagnostic_session_control
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_diagnostic_session_control(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_DiagSessionCtrl(pdu_data, pdu_dlc, res, res_len);
}

/*****************************************************************************
*   Function:     UDS_ECUReset__
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_ecu_reset(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_EcuReset(pdu_data, pdu_dlc, res, res_len);
}

/*****************************************************************************
*   Function:     uds_clear_diagnostic_information
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_clear_diagnostic_information(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_ClearDTC(pdu_data, pdu_dlc, res, res_len);
}

/*****************************************************************************
*   Function:     uds_read_dtc_information
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_read_dtc_information(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_ReadDTC(pdu_data, pdu_dlc, res, res_len);
}

/*****************************************************************************
*   Function:     uds_read_data_by_identifier
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_read_data_by_identifier(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_ReadDataByID(pdu_data, pdu_dlc, res, res_len);
}

/*****************************************************************************
*   Function:     uds_security_access
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_security_access(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_SecrityAcess(pdu_data, pdu_dlc, res, res_len);
//	return -1;
}

/*****************************************************************************
*   Function:     uds_communication_control
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_communication_control(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_CommunicationControl(pdu_data, pdu_dlc, res, res_len);
}

/*****************************************************************************
*   Function:     uds_write_data_by_identifier
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_write_data_by_identifier(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_WriteDataByID(pdu_data, pdu_dlc, res, res_len);    
}

/*****************************************************************************
*   Function:     UDS_IOControlByIndentifier__
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_IOcontrol_by_indentifier(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return -1;
}

/*****************************************************************************
*   Function:     UDS_RountineControl__
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_rountine_control(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_RoutineControl(pdu_data, pdu_dlc, res, res_len);
}

/*****************************************************************************
*   Function:     uds_test_present
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:		  Based on new UDS protocl stack,the SID=0x3E serverice is
				  handled in MCU code
*****************************************************************************/
int uds_test_present(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_TesterPresent(pdu_data, pdu_dlc, res, res_len);
    //return -1;
}

/*****************************************************************************
*   Function:     uds_control_dtc_setting
*   Description:  UDS service
*   Inputs:       None
*   Outputs:      None
*   Notes:
*****************************************************************************/
int uds_control_dtc_setting(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_ControlDTCSetting(pdu_data, pdu_dlc, res, res_len);
}


int uds_request_download(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_RequestDownload(pdu_data, pdu_dlc, res, res_len);
}

int uds_transfer_data(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    return UDS_SRV_TransferData(pdu_data, pdu_dlc, res, res_len);
}

int uds_request_transfer_exit(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
	return UDS_SRV_RequestTransferExit(pdu_data, pdu_dlc, res, res_len);
}

/****************************************************************
function:     uds_server_proc
description:  the server message handle
input:        UDS_T *uds,
              unsigned int can_id,
              unsigned char* pdu_data,
              unsigned short lenth
output:       none
return:       NULL
****************************************************************/
int uds_server_proc(uint8_t req_mode, uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)	
{
	uint8_t   sid_index = 0;
	uint8_t   table_index  = 0;
	uint8_t   support_mask = 0;

	g_u8reqmode = req_mode;
	
	table_index = uds_get_table_index(pdu_data[0]);
	sid_index = uds_index_mask[table_index];
	
	if (sid_index == 0)
	{
		return uds_negative_response(res, res_len, pdu_data[0], NRC_ServiceNotSupported);
	}
	
	if (req_mode == 0)
	{
		support_mask = server_supper_table[table_index] & PhysicsAdd_Mask;
	}
	else
	{
		support_mask = server_supper_table[table_index] & FunctionAdd_Mask;
	}
	
	if (support_mask > 0)
	{
		switch (g_u8CurrentSessionType)
		{
			case SESSION_TYPE_DEFAULT :
				support_mask = server_supper_table[table_index] & DSC_STD_Mask ;
				break;
	
			case SESSION_TYPE_PROGRAM :
				support_mask = server_supper_table[table_index] & DSC_PRO_Mask	;
				break;
	
			case SESSION_TYPE_EXTENDED :
				support_mask = server_supper_table[table_index] & DSC_EXT_Mask ;
				break;
		}
	}
	else
	{
		return uds_negative_response(res, res_len, pdu_data[0], NRC_ServiceNotSupported);
	}
	
	if (support_mask > 0)
	{
		switch (g_u8SecurityAccess)
		{
			case SecurityAccess_LEVEL0 :
				support_mask = server_supper_table[table_index] & SAL0_Mask ;
				break;
	
			case SecurityAccess_LEVEL1 :
				support_mask = server_supper_table[table_index] & SAL1_Mask ;
				break;
	
			case SecurityAccess_LEVEL2 :
				support_mask = server_supper_table[table_index] & SAL2_Mask ;
				break;
		}
	}
	else
	{
		return uds_negative_response(res, res_len, pdu_data[0], NRC_ServiceNotSupportedInActiveSession);
	}
	
	if (support_mask > 0)
	{
		if (sid_index < DIAGNOSE_MAX_SERVICE)
		{
			return (*uds_appl_table[sid_index])(pdu_data, pdu_dlc, res, res_len);
		}
		else
		{
			return uds_negative_response(res, res_len, pdu_data[0], NRC_ServiceNotSupported);
		}
	}
	else
	{
		return uds_negative_response(res, res_len, pdu_data[0], NRC_SecurityAccessDenied);
	}
}
