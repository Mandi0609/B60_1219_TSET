/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_read_dtc.c
 * Date       : 2024-07-02 16:59:00  
 * Author     : 
 * Description: 
*************************************************************************/
/*****************************************************************************
*   Include Files
*****************************************************************************/
#include  <stdlib.h>
#include  <string.h>
#include  "uds_diag.h"
#include  "uds_server.h"
#include "global.h"

#define  reportNumberOfDTCByStatusMask              (0x01)
#define  reportDTCByStatusMask                      (0x02)
#define  reportDTCSnapshotIdentification            (0x03)
#define  reportDTCSnapshotRecordByDTCNumber         (0x04)
#define  readSupportedDTCs                          (0x0A)
#define  reportMirrorMemoryDTCByStatusMask          (0x0F)

#define  statusOfDTC_testfail                                   (1<<0)
#define  statusOfDTC_testFailedThisOperationCycle               (1<<1)
#define  statusOfDTC_pendingDTC                                 (1<<2)
#define  statusOfDTC_ConfirmedDTC                               (1<<3)
#define  statusOfDTC_testNotCompletedSinceLastClear             (1<<4)
#define  statusOfDTC_testFailedSinceLastClear                   (1<<5)
#define  statusOfDTC_testNotCompletedThisOperationCycle         (1<<6)
#define  statusOfDTC_warningIndicatorRequested                  (1<<7)

//static unsigned int DTC_index[DIAG_ITEM_NUM] = { 0xFF, 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF, 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF} ;

static unsigned int DTC_index[DIAG_ITEM_NUM] = {0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x00,0x00,0x0B,0x00,0x00};

static unsigned int DTC_index1[DIAG_ITEM_NUM] = {0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x00,0x00,0x0B,0x00,0x00};

/*************************************************************************
 * function:    ChangeDTCtoInt
 * description:  
 * param:       (uint8_t*) dtcchar 
 * return:      (uint32_t)
*************************************************************************/
static uint32_t ChangeDTCtoInt(uint8_t *dtcchar)
{
    uint8_t tempbuf[20];
    uint32_t result;

    memset(tempbuf, 0x00, sizeof(tempbuf));
    strcat((char *)tempbuf, "0x");
    strcat((char *)tempbuf, (const char *)dtcchar);
    result = strtoul((const char *)tempbuf, 0, 16);

    return result;

}

/*************************************************************************
 * function:    ReportNumberOfDTCByStatusMask
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
static int ReportNumberOfDTCByStatusMask(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint16_t DTCCounter = 0;
	int m = 0;
	
    if (pdu_dlc != 3)
    {
        g_u8suppressPosRspMsgIndicationFlag = 0;
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }

    if ((pdu_data[2] & (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC)) ==
        (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC))
    {
        DTCCounter =  uds_diag_get_dtc_num();
    }
    else if (pdu_data[2] & statusOfDTC_testfail)
    {
        DTCCounter =  uds_diag_get_uncfm_dtc_num();
    }
    else if (pdu_data[2] & statusOfDTC_ConfirmedDTC)
    {
        DTCCounter =  uds_diag_get_cfm_dtc_num();
    }

    res[m++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
    res[m++] =  pdu_data[1] ;
    res[m++] = (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC);
    res[m++] =  0x00; //ISO15031-6DTCFormat
    res[m++] = (uint8_t)(DTCCounter >> 8);  //DTCCountHighByte
    res[m++] = (uint8_t)DTCCounter;  //DTCCountLowByte

	return m;
}

/*************************************************************************
 * function:    ReportDTC_testfail_Or_Confirmed
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
static int ReportDTC_testfail_Or_Confirmed(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint32_t DTC, StatusOfDTC;
    uint32_t i = 0, j;

    res[i++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
    res[i++] =  pdu_data[1] ;
    res[i++] = (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC);

    for (j = 0; j < DIAG_ITEM_NUM; j++)
    {
        if (uds_diag_is_cfm_dtc_valid(j) || uds_diag_is_uncfm_dtc_valid(j))
        {
            DTC = ChangeDTCtoInt(uds_diag_get_dtc(j));
            res[i++] = (uint8_t)(DTC >> 16);
            res[i++] = (uint8_t)(DTC >> 8);
            res[i++] = (uint8_t)DTC;

            StatusOfDTC = 0;

            if (uds_diag_is_cfm_dtc_valid(j))
            {
                StatusOfDTC |= statusOfDTC_ConfirmedDTC;
            }

            if (uds_diag_is_uncfm_dtc_valid(j))
            {
                StatusOfDTC |= statusOfDTC_testfail;
            }

            res[i++] = StatusOfDTC;
        }
    }

	/* check len */
	if(i < res_len)
	{
		return i;
	}
	else
	{
		return -1;
	}
}

/*************************************************************************
 * function:    ReportDTC_testfail
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
static int ReportDTC_testfail(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint32_t DTC, StatusOfDTC;
    uint32_t i = 0, j;

    res[i++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
    res[i++] =  pdu_data[1] ;
    res[i++] = (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC);

    for (j = 0; j < DIAG_ITEM_NUM; j++)
    {
        if (uds_diag_is_uncfm_dtc_valid(j))
        {
            DTC = ChangeDTCtoInt(uds_diag_get_dtc(j));
            res[i++] = (uint8_t)(DTC >> 16);
            res[i++] = (uint8_t)(DTC >> 8);
            res[i++] = (uint8_t)DTC;

            StatusOfDTC = 0;
            StatusOfDTC |= statusOfDTC_testfail;

            if (uds_diag_is_cfm_dtc_valid(j))
            {
                StatusOfDTC |= statusOfDTC_ConfirmedDTC;
            }

            res[i++] = StatusOfDTC;
        }
    }

	/* check len */
	if(i < res_len)
	{
		return i;
	}
	else
	{
		return -1;
	}
}

/*************************************************************************
 * function:    ReportDTC__Confirmed
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
static int ReportDTC__Confirmed(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint32_t DTC, StatusOfDTC;
    uint32_t i = 0, j;

    res[i++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
    res[i++] =  pdu_data[1] ;
    res[i++] = (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC);


    for (j = 0; j < DIAG_ITEM_NUM; j++)
    {
        if (uds_diag_is_cfm_dtc_valid(j))
        {
            DTC = ChangeDTCtoInt(uds_diag_get_dtc(j));
            res[i++] = (uint8_t)(DTC >> 16);
            res[i++] = (uint8_t)(DTC >> 8);
            res[i++] = (uint8_t)DTC;

            StatusOfDTC = 0;
            StatusOfDTC |= statusOfDTC_ConfirmedDTC;

            if (uds_diag_is_uncfm_dtc_valid(j))
            {
                StatusOfDTC |= statusOfDTC_testfail;
            }

            res[i++] = StatusOfDTC;
        }
    }

   /* check len */
	if(i < res_len)
	{
		return i;
	}
	else
	{
		return -1;
	}
}

/*************************************************************************
 * function:    ReportDTCByStatusMask
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
static int ReportDTCByStatusMask(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
	int m = 0;

    if (pdu_dlc != 3)
    {
        g_u8suppressPosRspMsgIndicationFlag = 0;
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }

    if (!(pdu_data[2] & (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC)))
    {
        res[m++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
        res[m++]  =  pdu_data[1] ;
        res[m++]  = (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC);
        return m;
    }

    if ((pdu_data[2] & (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC)) ==
        (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC))
    {
        return ReportDTC_testfail_Or_Confirmed(pdu_data, pdu_dlc, res, res_len);
    }
    else if (pdu_data[2] & statusOfDTC_testfail)
    {
        return ReportDTC_testfail(pdu_data, pdu_dlc, res, res_len);
    }
    else if (pdu_data[2] & statusOfDTC_ConfirmedDTC)
    {
        return ReportDTC__Confirmed(pdu_data, pdu_dlc, res, res_len);
    }

	return -1;
}


/*************************************************************************
 * function:    GetDTCSnapshotRecordNumber
 * description:  
 * param:       (void) 
 * return:      (void)
*************************************************************************/
static void GetDTCSnapshotRecordNumber(void)
{
    uint32_t i, start_index = 1;

    //memset(DTC_index, 0x0, sizeof(DTC_index));

    for (i = 0; i < DIAG_ITEM_NUM; i++)
    {
        if (uds_diag_is_cfm_dtc_valid(i) && DTC_index1[i])
        {
            DTC_index[i] = start_index;
            start_index++;
        }
    }
}

/*************************************************************************
 * function:    ReportDTCSnapshotIdentification
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
static int ReportDTCSnapshotIdentification(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint32_t DTC;
    uint32_t i = 0, j;

    if (pdu_dlc != 2)
    {
        g_u8suppressPosRspMsgIndicationFlag = 0;
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }

    res[i++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
    res[i++] =  pdu_data[1] ;

    GetDTCSnapshotRecordNumber();

    for (j = 0; j < DIAG_ITEM_NUM; j++)
    {
        if ((uds_diag_is_cfm_dtc_valid(j)) && (DTC_index1[j]))
        {
            DTC = ChangeDTCtoInt(uds_diag_get_dtc(j));
            res[i++] = (uint8_t)(DTC >> 16);
            res[i++] = (uint8_t)(DTC >> 8);
            res[i++] = (uint8_t)DTC;
            res[i++] = DTC_index1[j];
        }
    }

    /* check len */
	if(i < res_len)
	{
		return i;
	}
	else
	{
		return -1;
	}
}

/*************************************************************************
 * function:    
 * description:  
 * param:       (uint32_t*) number 
 * param:       (uint32_t) DTCRecord 
 * param:       (uint8_t*) DIDptr 
 * param:       (uint32_t*) len 
 * param:       (uint32_t*) DIDnumber 
 * return:      (signed int)
*************************************************************************/
static signed int DTCSnapshotRecordNumberAndDTCRecordIsValid
(uint32_t *number, uint32_t DTCRecord, uint8_t *DIDptr,
 uint32_t *len, uint32_t *DIDnumber)
{
    uint32_t DTC, j;
    //signed int result = -1;

    for (j = 0; j < DIAG_ITEM_NUM; j++)
    {
        DTC = ChangeDTCtoInt(uds_diag_get_dtc(j));
        //Debug_Printf(PRINT_LEVEL_LOG,"DTC(0x%x)\n",DTC);

        if (DTC == DTCRecord)//Ñ°ÕÒDTC
        {
            if (uds_diag_is_cfm_dtc_valid(j))
            {
                if (((DTC_index1[j] == *number) || (*number == 0xFF)))
                {
                    if (*number == 0xFF)
                    {
                        GetDTCSnapshotRecordNumber();
                        *number = DTC_index1[j];
                    }

                    uds_diag_get_freeze(j, DIDptr, len, DIDnumber);
                    return 1;
                }
            }
            else//¹ÊÕÏÎ´·¢Éú
            {
                if (((DTC_index1[j] == *number) || (*number == 0xFF)))//ÑÚÂëÆ¥Åä
                {
                    uint32_t StatusOfDTC = 0,offset = 0;
                    if (uds_diag_is_cfm_dtc_valid(j))
                    {
                        StatusOfDTC |= statusOfDTC_ConfirmedDTC;
                    }

                    if (uds_diag_is_uncfm_dtc_valid(j))
                    {
                        StatusOfDTC |= statusOfDTC_testfail;
                    }

                    DIDptr[offset++] = StatusOfDTC;
                    *len = offset;
                    return 0;
                }
            }
        }
    }

    return -1;
}

/*************************************************************************
 * function:    ReportDTCSnapshotRecordByDTCNumber
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
static int ReportDTCSnapshotRecordByDTCNumber(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint8_t  DIDBuf[200];
    uint32_t DTC, DTCSnapshotRecordNumber;
    uint32_t DIDnumber = 0;
    uint32_t i = 0, len = 0, ret = 0;

    if (pdu_dlc != 6)
    {
        g_u8suppressPosRspMsgIndicationFlag = 0;
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }

    DTC = ((uint32_t)pdu_data[2] << 16) + ((uint32_t)pdu_data[3] << 8) + pdu_data[4];
    DTCSnapshotRecordNumber = pdu_data[5];
    len = sizeof(DIDBuf);

    ret = DTCSnapshotRecordNumberAndDTCRecordIsValid(&DTCSnapshotRecordNumber, DTC, DIDBuf, &len, &DIDnumber);
    if (ret == -1)
    {
        g_u8suppressPosRspMsgIndicationFlag = 0;
        return uds_negative_response(res,res_len,pdu_data[0], NRC_RequestOutOfRange);
    }
    else if (ret == 0)
    {
        res[i++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
        res[i++] =  pdu_data[1] ;
        res[i++] =  pdu_data[2] ;
        res[i++] =  pdu_data[3] ;
        res[i++] =  pdu_data[4] ;
        memcpy(&res[i], DIDBuf, len);
        i += len;
    }
    else
    {
        res[i++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
        res[i++] =  pdu_data[1] ;
        res[i++] =  pdu_data[2] ;
        res[i++] =  pdu_data[3] ;
        res[i++] =  pdu_data[4] ;
        res[i++] = (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC);
        res[i++] =  DTCSnapshotRecordNumber ;
        res[i++] =  DIDnumber ;
        memcpy(&res[i], DIDBuf, len);
        i += len;
    }

	/* check len */
	if(i < res_len)
	{
		return i;
	}
	else
	{
		return -1;
	}
}

/*************************************************************************
 * function:    ReadSupportedDTCs
 * description:  
 * param:       (uint8_t*) pdu_data 
 * param:       (int) pdu_dlc 
 * param:       (uint8_t*) res 
 * param:       (int) res_len 
 * return:      (int)
*************************************************************************/
static int ReadSupportedDTCs(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint32_t DTC, StatusOfDTC;
    uint32_t i = 0, j;

    if (pdu_dlc != 2)
    {
        g_u8suppressPosRspMsgIndicationFlag = 0;
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }

    res[i++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
    res[i++] =  pdu_data[1] ;
    res[i++] = (statusOfDTC_testfail | statusOfDTC_ConfirmedDTC);

    for (j = 0; j < DIAG_ITEM_NUM; j++)
    {
        DTC = ChangeDTCtoInt(uds_diag_get_dtc(j));
        res[i++] = (uint8_t)(DTC >> 16);
        res[i++] = (uint8_t)(DTC >> 8);
        res[i++] = (uint8_t)DTC;

        StatusOfDTC = 0;

        if (uds_diag_is_cfm_dtc_valid(j))
        {
            StatusOfDTC |= statusOfDTC_ConfirmedDTC;
        }

        if (uds_diag_is_uncfm_dtc_valid(j))
        {
            StatusOfDTC |= statusOfDTC_testfail;
        }

        res[i++] = StatusOfDTC;
    }

	/* check len */
	if(i < res_len)
	{
		return i;
	}
	else
	{
		return -1;
	}
}


/*****************************************************************************
*   Function   :    UDS_SRV_ClearDTC
*   Description:
*   Inputs     :    None
*   Outputs    :    NULL
*   Notes      :
*****************************************************************************/
int UDS_SRV_ReadDTC(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    int m = 0;

	if (pdu_dlc < 2)
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }

    if (pdu_data[1] & suppressPosRspMsgIndicationBit)
    {
        g_u8suppressPosRspMsgIndicationFlag = 1;
    }

    // switch (pdu_data[1])
    switch (pdu_data[1] & suppressPosRspMsgIndicationBitMask)
    {
        case reportNumberOfDTCByStatusMask:
			m = ReportNumberOfDTCByStatusMask(pdu_data, pdu_dlc, res, res_len);
            break;

        case reportDTCByStatusMask:
            m = ReportDTCByStatusMask(pdu_data, pdu_dlc, res, res_len);
            break;

       case reportDTCSnapshotIdentification:
            m = ReportDTCSnapshotIdentification(pdu_data, pdu_dlc, res, res_len);
            break;

       case reportDTCSnapshotRecordByDTCNumber:
            m = ReportDTCSnapshotRecordByDTCNumber(pdu_data, pdu_dlc, res, res_len);
            break;

        case readSupportedDTCs:
            m = ReadSupportedDTCs(pdu_data, pdu_dlc, res, res_len);
            break;

        default :
            g_u8suppressPosRspMsgIndicationFlag = 0;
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


