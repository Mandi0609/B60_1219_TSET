/*****************************************************************************
*   Include Files
*****************************************************************************/
#include "uds_diag.h"
#include "uds_server.h"

#include "uds_eflash.h"
#include "uds_file.h"
#include "../../midware/uds_new/uds_s.h"
#include "global.h"
#include "uds_define.h"
#include "../../midware/flash/flash.h"
#include "../../midware/exflash/exflash.h"

extern void UDS_SetDTCOn(void);
extern void UDS_RecoverCANTxRxDefaultStatus(void);
void udsSet_Seesion_Default(void)
{
    Set_Seesion_Default();
    Clear_SecurityAccess();
    UDS_SetDTCOn();
    UDS_RecoverCANTxRxDefaultStatus();

    uds_eflash_init();
    return;
}

/*****************************************************************************
*   Function   :    UDS_SRV_DiagSessionCtrl
*   Description:	Based on New UDS protocl stack,the response of SID=0x10 service
					is handled in the New UDS protocl of MCU code. Only change 
					sesision mode here.
*   Inputs     :    None
*   Outputs    :    NULL
*   Notes      :
*****************************************************************************/
int UDS_SRV_DiagSessionCtrl(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint8_t  m = 0;
    unsigned temp_data;

	if (pdu_dlc != 2)
    {
		return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
		//return -1;
	}

     res[m++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
     res[m++] =  pdu_data[1];
     
    temp_data = UDS_P2_SERVER_ECU_T;    	/* unit ms */
    res[m++] = (uint8_t)(temp_data >> 8);
    res[m++] = (uint8_t)(temp_data);
    temp_data = UDS_P2E_SERVER_ECU_T/10;	/* unit 10ms */
    res[m++] = (uint8_t)(temp_data >> 8);
    res[m++] = (uint8_t)(temp_data);

    if (pdu_data[1] & suppressPosRspMsgIndicationBit)
    {
        g_u8suppressPosRspMsgIndicationFlag = 1;
    }

	/* Positive Reseponse, MPU need reuqest MCU control CAN Communication */
//	if(uds_data_request(MSG_ID_UDS_REQ, pdu_data, pdu_dlc))
//	{
//		Debug_Printf(PRINT_LEVEL_LOG,"***uds data request is not ok %d\r\n", pdu_dlc);	
//	}
    //Debug_Printf(PRINT_LEVEL_LOG,"pdu_data[0] : %x, pdu_data[1] : %x\r\n", pdu_data[0], pdu_data[1]);
    //Debug_Printf(PRINT_LEVEL_LOG,"last g_u8CurrentSessionType:%dn",g_u8CurrentSessionType);
    switch (pdu_data[1] & suppressPosRspMsgIndicationBitMask)
    {
        case SESSION_TYPE_DEFAULT :
        	if(Get_Session_Current() != SESSION_TYPE_PROGRAM)
			{
				Set_Seesion_Default();
				Clear_SecurityAccess();
				UDS_SetDTCOn();
				UDS_RecoverCANTxRxDefaultStatus();

				uds_eflash_init();
			}
		   else
		   {
			   return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFunctionNotSupportedInActiveSession);
		   }
            break;

        case SESSION_TYPE_PROGRAM :
        
            if (PamBuffer.BootValid == 0x02 || PamBuffer.BackUpValid == 0x01)//boot拷贝中
            {
                Debug_Printf(PRINT_LEVEL_LOG,"copying is nok!!!\r\n");
                m_log("copying is nok!!!\r\n");
                return uds_negative_response(res, res_len, pdu_data[0], NRC_RequestCorrectlyReceivedResponsePending);
            }
            
           if(/*(1 == uds_eflash_get_opt_st(EFLASH_C_CHECKPRO))
               && */(Get_Session_Current() != SESSION_TYPE_DEFAULT))
           {
        	   Set_Seesion_Program();
       		   Clear_SecurityAccess();

       			/* 10 02 后进入到boot保持 */
                STAY_IN_BOOT0_Info CutBootInfo = {0};
                StayInBoot_read(&CutBootInfo);
                CutBootInfo.info = 0xA5;//维持boot
                
                StayInBoot_write(&CutBootInfo);

                AUTO_PART_Info AutoPart = {0};
                AutoPart.info = 0x5AA5;
        		AutoPart_write(&AutoPart);

        		m_log("10 02 app jump to boot.\r\n");

               extern bool   EcuResetFlag;
               EcuResetFlag = true;
               //return m;
               return uds_negative_response(res, res_len, pdu_data[0], NRC_RequestCorrectlyReceivedResponsePending);//回正响应
           }
           else
           {
               return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFunctionNotSupportedInActiveSession);
           }
            break;

        case SESSION_TYPE_EXTENDED :
	        Set_Seesion_Extend();
            Clear_SecurityAccess();

            uds_eflash_init();
            break;

        default:
            g_u8suppressPosRspMsgIndicationFlag = 0;
            return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFuncationNotSupported);
			//return -1;
    }

	//Debug_Printf(PRINT_LEVEL_LOG,"g_u8CurrentSessionType:%dn",g_u8CurrentSessionType);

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


