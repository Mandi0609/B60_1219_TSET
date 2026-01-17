/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_communication_control.c
 * Date       : 2022-04-22 05:39:49 
 * Author     : 
 * Description: 
*************************************************************************/
/*****************************************************************************
*   Include Files
*****************************************************************************/
#include "uds_server.h"
#include <stdio.h>
#include "global.h"
#include "uds_server.h"
//ControlType
#define enableRxAndTx                       0x00
#define enableRxAnddisableTx                0x01
#define disableRxAndenableTx                0x02
#define disableRxAndTx                      0x03

//CommunicationType
#define normalCommuMesg                     0x01
#define netManaCommuMesg                    0x02 //don't support
#define normalCommuMesgAndnetManaCommuMesg  0x03 //don't support

static uint8_t g_TxFlag = 1, g_RxFlag = 1; // default enable

/*************************************************************************
 * function:    UDS_GetCANTxStatus
 * description:  
 * param:       (void) 
 * return:      (uint32_t)
*************************************************************************/
uint32_t UDS_GetCANTxStatus(void)
{
    return g_TxFlag;
}

/*************************************************************************
 * function:    UDS_DisableCANTx
 * description:  
 * param:       (void) 
 * return:      (void)
*************************************************************************/
void UDS_DisableCANTx(void)
{
    g_TxFlag = 0;
}

/*************************************************************************
 * function:    UDS_EnableCANTx
 * description:  
 * param:       (void) 
 * return:      (void)
*************************************************************************/
void UDS_EnableCANTx(void)
{
    g_TxFlag = 1;
}

/*************************************************************************
 * function:    UDS_RecoverCANTxRxDefaultStatus
 * description:  
 * param:       (void) 
 * return:      (void)
*************************************************************************/
void UDS_RecoverCANTxRxDefaultStatus(void)
{
    g_TxFlag = 1;
    g_RxFlag = 1;	
}

/*************************************************************************
 * function:    getUDS_RecoverCANTxRxDefaultStatus
 * description:  
 * param:       (void) 
 * return:      (unsigned char)
*************************************************************************/
unsigned char  getUDS_RecoverCANTxRxDefaultStatus(void)
{
    return ((g_TxFlag<<1)|g_RxFlag);
}

/*************************************************************************
 * function:    UDS_DisableCANTxRx
 * description:  
 * param:       (void) 
 * return:      (void)
*************************************************************************/
void UDS_DisableCANTxRx(void)
{
    g_TxFlag = 0;
    g_RxFlag = 0;
}

/*************************************************************************
 * function:    UDS_GetCANRxStatus
 * description:  
 * param:       (void) 
 * return:      (uint32_t)
*************************************************************************/
uint32_t UDS_GetCANRxStatus(void)
{
    return g_RxFlag;
}

/*************************************************************************
 * function:    UDS_SRV_CommunicationControl
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
int UDS_SRV_CommunicationControl(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint8_t  m = 0;

    if (pdu_dlc != 3)
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }

    switch (pdu_data[1] & suppressPosRspMsgIndicationBitMask)
    {
        case enableRxAndTx:
            if ((pdu_data[2] == normalCommuMesg) || (pdu_data[2] == netManaCommuMesg)
                || (pdu_data[2] == normalCommuMesgAndnetManaCommuMesg))
            {
            	g_TxFlag = 1;
                g_RxFlag = 1;
            }
            break;

//        case enableRxAnddisableTx:
//            if ((pdu_data[2] == normalCommuMesg) || (pdu_data[2] == netManaCommuMesg)
//                || (pdu_data[2] == normalCommuMesgAndnetManaCommuMesg))
//            {
//                g_RxFlag = 1;
//                g_TxFlag = 0;
//            }
//            break;

//        case disableRxAndenableTx:
//            if ((pdu_data[2] == normalCommuMesg) || (pdu_data[2] == netManaCommuMesg)
//                || (pdu_data[2] == normalCommuMesgAndnetManaCommuMesg))
//            {
//                g_RxFlag = 0;
//                g_TxFlag = 1;
//            }
//            break;

        case disableRxAndTx:
            if ((pdu_data[2] == normalCommuMesg) || (pdu_data[2] == netManaCommuMesg)
                 || (pdu_data[2] == normalCommuMesgAndnetManaCommuMesg))
             {
                    g_RxFlag = 0;
                    g_TxFlag = 0;
             }
            break;

        default:
            return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFuncationNotSupported);
    }

//    Debug_Printf(PRINT_LEVEL_LOG,"p_u8PDU_Data %d %d %d", pdu_data[0], pdu_data[1], pdu_data[2]);

    if ((pdu_data[2] == normalCommuMesg) || (pdu_data[2] == netManaCommuMesg)
        || (pdu_data[2] == normalCommuMesgAndnetManaCommuMesg))
        // if (p_u8PDU_Data[2] == normalCommuMesg)
    
    {
        res[m++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
        res[m++] =  pdu_data[1] ;

        /* Positive Reseponse, MPU need reuqest MCU control CAN Communication */
//        if(uds_data_request(MSG_ID_UDS_REQ, pdu_data, pdu_dlc))
//        {
//            Debug_Printf(PRINT_LEVEL_LOG,"***uds data request is not ok %d\r\n", pdu_dlc);	
//        }

        if (pdu_data[1] & suppressPosRspMsgIndicationBit)
        {
            //g_u8suppressPosRspMsgIndicationFlag = 1;
            return -1;
        }

        return m;
    }
    else
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_RequestOutOfRange);
    }
}



