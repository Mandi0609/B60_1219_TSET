/*
 * Copyright (c) INTEST. All rights reserved
 * You should have received a copy of the License along with this program.
 * If not, see <http://www.intest.cn>.
 */
#include <FreeRTOS.h>
#include <task.h>

#include "global.h"

#include "queue.h"
#include "semphr.h"
#include "global.h"
#include "timers.h"
#include "../midware/can/can.h"
#include "canfd_interface.h"

#include "FlexCAN_Ip.h"
#include "IntCtrl_Ip.h"
#include "sbox_driver.h"

extern  xQueueHandle  can_que_to_bus;
extern void CAN4_ORED_0_31_MB_IRQHandler(void);
extern void CAN4_ORED_IRQHandler(void);
extern Flexcan_Ip_MsgBuffType rxData;

Flexcan_Ip_DataInfoType rx_info =
{
	.msg_id_type = FLEXCAN_MSG_ID_STD,
	.data_length = 64u,
	.is_polling = false,
	.is_remote = false,
	.enable_brs = true,
	.fd_enable = true,
	.fd_padding = false
};

/*****************************************************************************
 *Function   :flexcan_send_interface
 *Description:can~{7"KM:/J}~}
 *Notes      :
 * @param[in]           can_frame ~{4}7"KM~}can~{J}>]~}
 * @return              none
 *****************************************************************************/
int g_can_send_buzy_cnt = 0;
int can_send_buzy_id[10] = {0};
extern uint8_t g_sleep_flag;
void flexcan_send_interface(CAN_dbc_data_t can_frame)
{
	if(1 == g_sleep_flag)
	{
		return;
	}
	Flexcan_Ip_DataInfoType trx_info = {0};

	if(can_frame.isCANFDFrame > 1)
	{
		trx_info.fd_enable = 0;
		trx_info.enable_brs = 0;
	}
	else
	{
		trx_info.fd_enable = can_frame.isCANFDFrame;
		trx_info.enable_brs = can_frame.isCANFDFrame;
	}

	if(can_frame.len < 64)
	{
		trx_info.data_length = can_frame.len;
	}
	else
	{
		trx_info.data_length = 64;
	}

	if(can_frame.format > 1)
	{
		trx_info.msg_id_type = 0;
	}
	else
	{
		trx_info.msg_id_type = can_frame.format;
	}

	if(can_frame.type > 1)
	{
		trx_info.is_remote = 0;
	}
	else
	{
		trx_info.is_remote = can_frame.type;
	}

	trx_info.fd_padding = 0;

	//if(FlexCAN_Ip_GetTransferStatus(INST_FLEXCAN_1, TX_MB_IDX)==FLEXCAN_STATUS_SUCCESS)
    //ÖÐ¶Ï·¢ËÍ
	Flexcan_Ip_StatusType ret = FLEXCAN_STATUS_ERROR;
	ret = FlexCAN_Ip_GetTransferStatus(INST_FLEXCAN_4,TX_MB_IDX);
	if(ret == FLEXCAN_STATUS_SUCCESS)
	{
		ret = FlexCAN_Ip_Send(INST_FLEXCAN_4, TX_MB_IDX, &trx_info, can_frame.id, can_frame.data);
		if(ret != FLEXCAN_STATUS_SUCCESS)
		{

		}
		FlexCAN_Ip_MainFunctionWrite(INST_FLEXCAN_4, TX_MB_IDX);
	}
	else
	{
		ret = FlexCAN_Ip_GetTransferStatus(INST_FLEXCAN_4,2);
		if(ret == FLEXCAN_STATUS_SUCCESS)
		{
			ret = FlexCAN_Ip_Send(INST_FLEXCAN_4, 2, &trx_info, can_frame.id, can_frame.data);
			if(ret != FLEXCAN_STATUS_SUCCESS)
			{

			}
			FlexCAN_Ip_MainFunctionWrite(INST_FLEXCAN_4, 2);
		}
		else
		{
			xQueueSendToFront(can_que_to_bus,&can_frame,1);
			if(g_can_send_buzy_cnt < 10)
			{
				can_send_buzy_id[g_can_send_buzy_cnt] = can_frame.id;
			}
			g_can_send_buzy_cnt++;
//			m_printf("can busy,send failed\r\n");
//			m_printf("id :%x\r\n",can_frame.id);
		}
	}
}

void can_set_mode_interface(bool mode)
{
    Flexcan_Ip_StatusType freeze_status;
    freeze_status = FlexCAN_Ip_EnterFreezeMode_Privileged(INST_FLEXCAN_4);
    if(freeze_status == FLEXCAN_STATUS_SUCCESS)
    {
         FlexCAN_Ip_SetListenOnlyMode(INST_FLEXCAN_4, mode);
    }
    FlexCAN_Ip_ExitFreezeMode_Privileged(INST_FLEXCAN_4);
}


/*****************************************************************************
 *Function   :can_init_interface
 *Description:can~{3uJ<;/~}
 *Notes      :
 * @param[in]           callback ~{WT6(Re~}can~{VP6O;X5w:/J}~}
 * @return              none
 *****************************************************************************/
void can_init_interface()
{
	Flexcan_Ip_StatusType freeze_status;

	//~{3uJ<;/~}flexcan
	FlexCAN_Ip_Init(INST_FLEXCAN_4, &FlexCAN_State0, &FlexCAN_Config0);
	//~{J9D\VP6O~}

	IntCtrl_Ip_EnableIrq(FlexCAN4_0_IRQn);
		IntCtrl_Ip_InstallHandler(FlexCAN4_0_IRQn, CAN4_ORED_IRQHandler, NULL_PTR);
		IntCtrl_Ip_SetPriority(FlexCAN4_0_IRQn, 3);
	IntCtrl_Ip_EnableIrq(FlexCAN4_1_IRQn);
	IntCtrl_Ip_InstallHandler(FlexCAN4_1_IRQn, CAN4_ORED_0_31_MB_IRQHandler, NULL_PTR);
	IntCtrl_Ip_SetPriority(FlexCAN4_1_IRQn, 3);

	//MB[9]~{?I=SJ\~}ID~{N*~}0x555,0x554~{5DJ}>]~}
	freeze_status = FlexCAN_Ip_EnterFreezeMode_Privileged(INST_FLEXCAN_4);
	if(freeze_status == FLEXCAN_STATUS_SUCCESS)
	{
		//~{IhVC~}filter~{@`PMN*6@A"~}filter
		FlexCAN_Ip_SetRxMaskType_Privileged(INST_FLEXCAN_4,FLEXCAN_RX_MASK_INDIVIDUAL);
		//~{N*5%8v~}MB~{IhVC~}filter
//		FlexCAN_Ip_SetRxIndividualMask_Privileged(INST_FLEXCAN_4,2,(0x7ff << 18));
		FlexCAN_Ip_SetRxIndividualMask_Privileged(INST_FLEXCAN_4,6,(0x48f << 18));
		FlexCAN_Ip_SetRxIndividualMask_Privileged(INST_FLEXCAN_4,5,(0x700 << 18));
		FlexCAN_Ip_SetRxIndividualMask_Privileged(INST_FLEXCAN_4,4,(0x7ff << 18));
		FlexCAN_Ip_SetRxIndividualMask_Privileged(INST_FLEXCAN_4,3,(0x7f8 << 18));
		FlexCAN_Ip_SetRxIndividualMask_Privileged(INST_FLEXCAN_4,1,(0x770 << 18));
//		FlexCAN_Ip_SetRxIndividualMask_Privileged(INST_FLEXCAN_4,RX_MB_IDX,(0x7fe << 18));

		FlexCAN_Ip_SetErrorInt_Privileged(INST_FLEXCAN_4,FLEXCAN_IP_INT_BUSOFF, true);
	}
	FlexCAN_Ip_ExitFreezeMode_Privileged(INST_FLEXCAN_4);

	//~{IhVC=SJU~}MB
//	FlexCAN_Ip_ConfigRxMb(INST_FLEXCAN_4, 2, &rx_info, RX_MSG_ID1);
	FlexCAN_Ip_ConfigRxMb(INST_FLEXCAN_4, 6, &rx_info, RX_MSG_ID2);
	FlexCAN_Ip_ConfigRxMb(INST_FLEXCAN_4, 5, &rx_info, RX_MSG_ID3);
	FlexCAN_Ip_ConfigRxMb(INST_FLEXCAN_4, 4, &rx_info, RX_MSG_ID4);
	FlexCAN_Ip_ConfigRxMb(INST_FLEXCAN_4, 3, &rx_info, RX_MSG_ID5);
	FlexCAN_Ip_ConfigRxMb(INST_FLEXCAN_4, 1, &rx_info, RX_MSG_ID6);

	FlexCAN_Ip_SetStartMode(INST_FLEXCAN_4);

	uint8_t tx_data[8] = {0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37};
//	FlexCAN_Ip_Send(INST_FLEXCAN_4, TX_MB_IDX, &rx_info, TX_MSG_ID, (uint8 *)&tx_data);

	//~{VP6O=SJU~}
//	FlexCAN_Ip_Receive(INST_FLEXCAN_4, 2, &rxData, FALSE);
	FlexCAN_Ip_Receive(INST_FLEXCAN_4, 6, &rxData, FALSE);
	FlexCAN_Ip_Receive(INST_FLEXCAN_4, 5, &rxData, FALSE);
	FlexCAN_Ip_Receive(INST_FLEXCAN_4, 4, &rxData, FALSE);
	FlexCAN_Ip_Receive(INST_FLEXCAN_4, 3, &rxData, FALSE);
	FlexCAN_Ip_Receive(INST_FLEXCAN_4, 1, &rxData, FALSE);

//	FlexCAN_Ip_Send(INST_FLEXCAN_4, TX_MB_IDX, &rx_info, TX_MSG_ID, (uint8 *)&tx_data);

	can_set_mode(CAN_NORMAL_MODE);
}
void can_deinit_interface()
{
	FlexCAN_Ip_Deinit(INST_FLEXCAN_4);
}
