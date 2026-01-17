#include "global.h"
#include "candbc_set.h"
#include "can_mgr.h"
#include "../app/update/uds_diag.h"
//#include "CANFD_V1.2.1_20240831.h"
#include "BJEV_B60VS_TCANFD_SBOX_CANFD_V3.5_20250123.h"
#include "semphr.h"
#include "../midware/adc/adc.h"
#include "../midware/flash/flash.h"
#include "../midware/can/can.h"
#include "../midware/cfg/cfg_api.h"
#include "../midware/cfg/cfg_para.h"
#include "../include/at.h"

extern xQueueHandle can_que_to_bus;
extern AT_INFO_T at_info;

int32_t Set_SBox_CANID_0x5AB(void)
{
//	set_can_signal(SIGID_SBOX_GNSS_ANT_State, 0, GetSboxStatus(SBOX_ST_GPSANT));
//	set_can_signal(SIGID_SBOX_SIM_State, 0, GetSboxStatus(SBOX_ST_SIM));
//	set_can_signal(SIGID_SBOX_BT_State, 0, GetSboxStatus(SBOX_ST_BTMODULE));
//	set_can_signal(SIGID_SBOX_TT_State, 0, GetSboxStatus(SBOX_ST_TTMODULE));
//	set_can_signal(SIGID_SBOX_TT_ANT_State, 0, GetSboxStatus(SBOX_ST_TTANT));
//	set_can_signal(SIGID_SBOX_Batter_State, 0, GetSboxStatus(SBOX_ST_BAT));
//	set_can_signal(SIGID_SBOX_Power_state, 0, GetSboxStatus(SBOX_ST_VIN));
//	set_can_signal(SIGID_SBOX_sim_activation, 0, PamBuffer.SinReg );
//	set_can_signal(SIGID_SBOX_tsp_activation, 0,  PamBuffer.TspReg);
//	set_can_signal(SIGID_SBOX_SatelliteStatus, 0, GetSboxStatus(SBOX_ST_TTNETWORK));
//	set_can_signal(SIGID_SBOX_bt_con_state, 0, GetSboxStatus(SBOX_ST_BTCONNECT));
//	set_can_signal(SIGID_SBOX_sellfcheck, 0, GetSboxStatus(SBOX_ST_WORK));
//	set_can_signal(SIGID_SBOX_SatelliteSignalValue, 0, GetSboxStatus(SBOX_ST_TTSIGNAL));
//	set_can_signal(SIGID_SBOX_bat_temp, 0, GetSboxStatus(SBOX_ST_BATTEMP));
//	set_can_signal(SIGID_SBOX_time_spent_online, 0, GetSboxStatus(SBOX_ST_TTREGTIME));
//	set_can_signal(SIGID_SBOX_run_time, 0, GetSboxStatus(SBOX_ST_RUNTIME));

    return 0;
}

int32_t Set_SBox_CANID_0x5C3(ECALL_STATE_t ecallState)
{
    set_can_signal(SIGID_SBOX_MSDRES_EcallStatus, 0, ecallState);
}

int32_t Set_SBox_CANID_Test(void)
{
//	extern void ConverStrToHex(const char *src, unsigned char *dest);
//
//    unsigned int length = 20;
//    uint8_t tmp_mac[20] = {0x00};
//    uint8_t real_mac[11] = {0x00};
//
//
//    cfg_get_para(CFG_ITEM_MAC, tmp_mac, &length);
//
//    ConverStrToHex(tmp_mac, real_mac);
//
//    set_can_signal(0, SIGNAME_SBOX_ICC_MACReq,1);
//    set_can_signal(0, SIGNAME_SBOX_MAC_Req0,real_mac[0]);
//    set_can_signal(0, SIGNAME_SBOX_MAC_Req1,real_mac[1]);
//    set_can_signal(0, SIGNAME_SBOX_MAC_Req2,real_mac[2]);
//    set_can_signal(0, SIGNAME_SBOX_MAC_Req3,real_mac[3]);
//    set_can_signal(0, SIGNAME_SBOX_MAC_Req4,real_mac[4]);
//    set_can_signal(0, SIGNAME_SBOX_MAC_Req5,real_mac[5]);
}

int32_t Set_SBox_CANID_0x548(void)
{
//	uint8_t i = 0;
//		uint8_t cnt = 0;
//
//		set_can_signal(SIGID_SBOX_TotalFaultNum, 0, uds_diag_get_cfm_dtc_num()/*uds_diag_get_uncfm_dtc_num()*/);
//		set_can_signal(SIGID_SBOX_FrameIndex, 0, 1);
//		set_can_signal(SIGID_SBOX_SupplierNum, 0, 0);
//
//	    for (i = 0; i < DIAG_ITEM_NUM; i++)
//	    {
//	//    	uint8_t tmp = uds_diag_is_cfm_dtc_valid(i);
//	//    	Debug_Printf(PRINT_LEVEL_LOG,"tmp[%d] = %d\r\n", i, tmp);
//	    	set_can_signal(SIGID_SBOX_FaultNum1 + i, 0, 0x00);
//
//	        if (uds_diag_is_cfm_dtc_valid(i)/*uds_diag_is_uncfm_dtc_valid(i)*/)
//	        {
//	        	switch(i)
//	        	{
//	        	case 0:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x01);
//	        		break;
//	        	case 1:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x02);
//	        		break;
//	        	case 2:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x03);
//	        		break;
//	        	case 3:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x04);
//	        		break;
//	        	case 4:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x05);
//	        		break;
//	        	case 5:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x06);
//	        		break;
//	        	case 6:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x07);
//	        		break;
//	        	case 7:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x08);
//	        		break;
//	        	case 8:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x09);
//	        		break;
//	        	case 9:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x0A);
//	        		break;
//	        	case 10:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x0B);
//	        		break;
//	        	case 11:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x0C);
//	        		break;
//	        	case 12:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x0D);
//	        		break;
//	        	case 13:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x0F);
//	        		break;
//	        	case 14:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x10);
//	        		break;
//	        	case 15:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x11);
//	        		break;
//	        	case 16:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x12);
//	        		break;
//	        	case 17:
//	        		set_can_signal(SIGID_SBOX_FaultNum1 + cnt, 0, 0x13);
//	        		break;
//
//	        	default:break;
//	        	}
//
//	        	cnt++;
//	        }
//	    }

	    return 0;
}

int32_t Set_SBox_CANID_TEST(void)
{
//	set_can_signal(0, SIGID_SBOX_Vin16, 0xff);

    return 0;
}

int32_t Send_SBox_CANID_0x547(void)
{
//	set_can_signal(SIGID_SBOX_SetMsgTotal, 0, PamBuffer.msg_state.MsgTotal);
//	set_can_signal(SIGID_SBOX_SetMSDTotal, 0, PamBuffer.msg_state.MSDTotal);
//	set_can_signal(SIGID_SBOX_SetCallTimeThreshold, 0, PamBuffer.msg_state.CallTimeThreshold);
//	set_can_signal(SIGID_SBOX_SetTodayCallTimeThreshold, 0, PamBuffer.msg_state.TodayCallTimeThreshold);
//	set_can_signal(SIGID_SBOX_SetCurretnCallTime, 0, PamBuffer.msg_state.CurretnCallTime);
//	set_can_signal(SIGID_SBOX_SetCurretnMsgThreshold, 0, PamBuffer.msg_state.CurretnMsgThreshold);
//	set_can_signal(SIGID_SBOX_SetMsgTotalThreshold, 0, PamBuffer.msg_state.MsgTotalThreshold);
//	set_can_signal(SIGID_SBOX_SetMsdThreshold, 0, PamBuffer.msg_state.MsdThreshold);
//	set_can_signal(SIGID_SBOX_SetCurrenMsdCnt, 0, PamBuffer.msg_state.CurrenMsdCnt);
//	set_can_signal(SIGID_SBOX_SetCustomMsgThreshold, 0, PamBuffer.msg_state.CustomMsgThreshold);
//	set_can_signal(SIGID_SBOX_SetCurrentCustomMsgCnt, 0, PamBuffer.msg_state.CurrentCustomMsgCnt);
//
//	uint8_t data[64] = {0};
//	uint8_t dlc = 32;
//	if(pack_message(0x547, data, &dlc) < 0)
//	{
//		Debug_Printf(PRINT_LEVEL_LOG, "pack can message failed, can id is 0x547\r\n");
//	}
//	else
//	{
//	  CAN_dbc_data_t cansenddata = {0};
//	  cansenddata.len = dlc;
//	  cansenddata.isCANFDFrame = 1;
//	  cansenddata.id = 0x547;
//	  memcpy(cansenddata.data, data, dlc);
////	  cansenddata.data[0] = 0x01;
//	  xQueueSend(can_que_to_bus, &cansenddata, 1);
//	}
}

void Send_SBox_CANID_0x54E_MAC(uint8_t mode)
{
//	if(mode == 1)
//	{
//	    unsigned int length = 20;
//		uint8_t tmp_mac[20] = {0x00};
//		uint8_t real_mac[11] = {0x00};
//
//		cfg_get_para(CFG_ITEM_MAC, tmp_mac, &length);
//
//		extern void ConverStrToHex(const char *src, unsigned char *dest);
//		ConverStrToHex(tmp_mac, real_mac);
//
//		set_can_signal(SIGID_SBOX_Mac_Res0, 0, real_mac[0]);
//		set_can_signal(SIGID_SBOX_Mac_Res1, 0, 0x3A);
//		set_can_signal(SIGID_SBOX_Mac_Res2, 0, real_mac[1]);
//		set_can_signal(SIGID_SBOX_Mac_Res3, 0, 0x3A);
//		set_can_signal(SIGID_SBOX_Mac_Res4, 0, real_mac[2]);
//		set_can_signal(SIGID_SBOX_Mac_Res5, 0, 0x3A);
//		set_can_signal(SIGID_SBOX_Mac_Res6, 0, real_mac[3]);
//		set_can_signal(SIGID_SBOX_Mac_Res7, 0, 0x3A);
//		set_can_signal(SIGID_SBOX_Mac_Res8, 0, real_mac[4]);
//		set_can_signal(SIGID_SBOX_Mac_Res9, 0, 0x3A);
//		set_can_signal(SIGID_SBOX_Mac_Res10, 0, real_mac[5]);
//	}
//	else if(mode == 0)
//	{
//		set_can_signal(SIGID_SBOX_Mac_Res0, 0, 0);
//		set_can_signal(SIGID_SBOX_Mac_Res1, 0, 0);
//		set_can_signal(SIGID_SBOX_Mac_Res2, 0, 0);
//		set_can_signal(SIGID_SBOX_Mac_Res3, 0, 0);
//		set_can_signal(SIGID_SBOX_Mac_Res4, 0, 0);
//		set_can_signal(SIGID_SBOX_Mac_Res5, 0, 0);
//		set_can_signal(SIGID_SBOX_Mac_Res6, 0, 0);
//		set_can_signal(SIGID_SBOX_Mac_Res7, 0, 0);
//		set_can_signal(SIGID_SBOX_Mac_Res8, 0, 0);
//		set_can_signal(SIGID_SBOX_Mac_Res9, 0, 0);
//		set_can_signal(SIGID_SBOX_Mac_Res10, 0, 0);
//	}
}

void Send_SBox_CANID_0x54E_VIN(uint8_t mode)
{
//	if(mode == 1)
//	{
//	    unsigned int tmp_len = 17;
//	    uint8_t tmp_vin[18] = {0};
//	    cfg_get_para(CFG_ITEM_VIN, tmp_vin, &tmp_len);
//
//	    unsigned int length = 25;
//	    uint8_t tmp_iccid[25] = {0};
//	    cfg_get_para(CFG_ITEM_ICCID, tmp_iccid, &length);
//
//		set_can_signal(SIGID_SBOX_ICCId_Res0, 0, tmp_iccid[0] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res1, 0, tmp_iccid[1] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res2, 0, tmp_iccid[2] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res3, 0, tmp_iccid[3] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res4, 0, tmp_iccid[4] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res5, 0, tmp_iccid[5] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res6, 0, tmp_iccid[6] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res7, 0, tmp_iccid[7] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res8, 0, tmp_iccid[8] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res9, 0, tmp_iccid[9] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res10, 0, tmp_iccid[10] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res11, 0, tmp_iccid[11] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res12, 0, tmp_iccid[12] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res13, 0, tmp_iccid[13] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res14, 0, tmp_iccid[14] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res15, 0, tmp_iccid[15] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res16, 0, tmp_iccid[16] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res17, 0, tmp_iccid[17] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res18, 0, tmp_iccid[18] - 0x30);
//		set_can_signal(SIGID_SBOX_ICCId_Res19, 0, tmp_iccid[19] - 0x30);
//
//		set_can_signal(SIGID_SBOX_Vin0, 0, tmp_vin[0]);
//		set_can_signal(SIGID_SBOX_Vin1, 0, tmp_vin[1]);
//		set_can_signal(SIGID_SBOX_Vin2, 0, tmp_vin[2]);
//		set_can_signal(SIGID_SBOX_Vin3, 0, tmp_vin[3]);
//		set_can_signal(SIGID_SBOX_Vin4, 0, tmp_vin[4]);
//		set_can_signal(SIGID_SBOX_Vin5, 0, tmp_vin[5]);
//		set_can_signal(SIGID_SBOX_Vin6, 0, tmp_vin[6]);
//		set_can_signal(SIGID_SBOX_Vin7, 0, tmp_vin[7]);
//		set_can_signal(SIGID_SBOX_Vin8, 0, tmp_vin[8]);
//		set_can_signal(SIGID_SBOX_Vin9, 0, tmp_vin[9]);
//		set_can_signal(SIGID_SBOX_Vin10, 0, tmp_vin[10]);
//		set_can_signal(SIGID_SBOX_Vin11, 0, tmp_vin[11]);
//		set_can_signal(SIGID_SBOX_Vin12, 0, tmp_vin[12]);
//		set_can_signal(SIGID_SBOX_Vin13, 0, tmp_vin[13]);
//		set_can_signal(SIGID_SBOX_Vin14, 0, tmp_vin[14]);
//		set_can_signal(SIGID_SBOX_Vin15, 0, tmp_vin[15]);
//		set_can_signal(SIGID_SBOX_Vin16, 0, tmp_vin[16]);
//	}
//	else if(mode == 0)
//	{
//		set_can_signal(SIGID_SBOX_ICCId_Res0, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res1, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res2, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res3, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res4, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res5, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res6, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res7, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res8, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res9, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res10, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res11, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res12, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res13, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res14, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res15, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res16, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res17, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res18, 0, 0);
//		set_can_signal(SIGID_SBOX_ICCId_Res19, 0, 0);
//
//		set_can_signal(SIGID_SBOX_Vin0, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin1, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin2, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin3, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin4, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin5, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin6, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin7, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin8, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin9, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin10, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin11, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin12, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin13, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin14, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin15, 0, 0);
//		set_can_signal(SIGID_SBOX_Vin16, 0, 0);
//	}
//
//	uint8_t data[64] = {0};
//	uint8_t dlc = 64;
//	if(pack_message(0x54E, data, &dlc) < 0)
//	{
//		Debug_Printf(PRINT_LEVEL_LOG, "pack can message failed, can id is 0x547\r\n");
//	}
//	else
//	{
//	  CAN_dbc_data_t cansenddata = {0};
//	  cansenddata.len = dlc;
//	  cansenddata.isCANFDFrame = 1;
//	  cansenddata.id = 0x54E;
//	  memcpy(cansenddata.data, data, dlc);
////	  cansenddata.data[0] = 0x01;
//	  xQueueSend(can_que_to_bus, &cansenddata, 1);
//	}
}

/*****************************************************************************
 *Function   :update_current_dbcdata
 *Description:根据canid，将对应的信号值解析成所需要的数据
 *Notes      :
 * @param[in]           rawcan_t 类型的参
                        uint32_t msid;
                        uint32_t size;
                        uint32_t time;
                        uint8_t  data[64];
 * @return              none
 *****************************************************************************/
extern DBC_DATA dbcdata;
int update_current_dbcdata(rawcan_t arg1)  
{       
    rawcan_t tmp;
    tmp = arg1;
    int mix = 0, max = 0; 
    static can_signal_struct data;
    
    switch(tmp.msid)
    {
    case 0x311:
    {
    	mix = 1;
    	max = 1;
    	break;
    }
    case 0x433:
    {
    	mix = 2;
    	max = 19;
    	break;
    }
    case 0x628:
    {
    	mix = 20;
    	max = 20;
    	break;
    }
    case 0x445:
    {
    	mix = 21;
    	max = 27;
    	break;
    }
    case 0x62f:
    {
    	mix = 28;
    	max = 33;
    	break;
    }
    case 0x061:
	{
		mix = 34;
		max = 43;
    	break;
	}
    case 0x5c5:
    {
    	mix = 44;
    	max = 50;
    	break;
    }
    default:
      {
    	  return 0;
      }
    }
    
    for ( ; mix <= max; mix++)
    {
        memset(&data, 0, sizeof(can_signal_struct));
        get_can_signal(mix, NULL, &data);  
        
        switch(data.sigid)
        {
        case SIGID_WCBS_ESP5_N_VehicleSpeed:dbcdata.WcbsEsp.WCBS_ESP5_N_VehicleSpeed = (uint16_t)data.value;break;
        case SIGID_CgwTNmSrcNodeId:dbcdata.CgwNm.CgwTNmSrcNodeId = (uint8_t)data.value;break;
        case SIGID_CgwTNmRepMesReq:dbcdata.CgwNm.CgwTNmRepMesReq = (uint8_t)data.value;break;
        case SIGID_CgwTNmCoorSleepRdy:dbcdata.CgwNm.CgwTNmCoorSleepRdy = (uint8_t)data.value;break;
        case SIGID_CgwTNmActWake:dbcdata.CgwNm.CgwTNmActWake = (uint8_t)data.value;break;
        case SIGID_CgwTNmPartNetInfo:dbcdata.CgwNm.CgwTNmPartNetInfo = (uint8_t)data.value;break;
        case SIGID_CGWT_NM_SubnetSleep:dbcdata.CgwNm.CGWT_NM_SubnetSleep = (uint8_t)data.value;break;
        case SIGID_CGWT_SubnetWakeUpDmd_HCANFD:dbcdata.CgwNm.CGWT_SubnetWakeUpDmd_HCANFD = (uint8_t)data.value;break;
        case SIGID_CGWT_SubnetWakeUpDmd_BCAN:dbcdata.CgwNm.CGWT_SubnetWakeUpDmd_BCAN = (uint8_t)data.value;break;
        case SIGID_CGWT_SubnetWakeUpDmd_ICAN:dbcdata.CgwNm.CGWT_SubnetWakeUpDmd_ICAN = (uint8_t)data.value;break;
        case SIGID_CGWT_SubnetWakeUpDmd_ACANFD:dbcdata.CgwNm.CGWT_SubnetWakeUpDmd_ACANFD = (uint8_t)data.value;break;
        case SIGID_CGWT_SubnetWakeUpDmd_TCANFD:dbcdata.CgwNm.CGWT_SubnetWakeUpDmd_TCANFD = (uint8_t)data.value;break;
        case SIGID_CGWT_SubnetWakeUpDmd_IDOMCANFD:dbcdata.CgwNm.CGWT_SubnetWakeUpDmd_IDOMCANFD = (uint8_t)data.value;break;
        case SIGID_CGWT_SubnetWakeUpDmd_PCANFD:dbcdata.CgwNm.CGWT_SubnetWakeUpDmd_PCANFD = (uint8_t)data.value;break;
        case SIGID_CGWT_SubnetWakeUpDmdVld:dbcdata.CgwNm.CGWT_SubnetWakeUpDmdVld = (uint8_t)data.value;break;
        case SIGID_CGWT_ACchargingFlg:dbcdata.CgwNm.CGWT_ACchargingFlg = (uint8_t)data.value;break;
        case SIGID_CGWT_SentryModFlg:dbcdata.CgwNm.CGWT_SentryModFlg = (uint8_t)data.value;break;
        case SIGID_CgwTNmWUS:dbcdata.CgwNm.CgwTNmWUS = (uint8_t)data.value;break;
        case SIGID_CgwTNmSts:dbcdata.CgwNm.CgwTNmSts = (uint8_t)data.value;break;
        case SIGID_TBOX3_Cmd_EHCMute:dbcdata.Tbox3.TBOX3_Cmd_EHCMute = (uint8_t)data.value;break;
        case SIGID_TboxNmSrcNodeId:dbcdata.TboxNm.TboxNmSrcNodeId = (uint8_t)data.value;break;
        case SIGID_TboxNmRepMesReq:dbcdata.TboxNm.TboxNmRepMesReq = (uint8_t)data.value;break;
        case SIGID_TboxNmCoorSleepRdy:dbcdata.TboxNm.TboxNmCoorSleepRdy = (uint8_t)data.value;break;
        case SIGID_TboxNmActWake:dbcdata.TboxNm.TboxNmActWake = (uint8_t)data.value;break;
        case SIGID_TboxNmPartNetInfo:dbcdata.TboxNm.TboxNmPartNetInfo = (uint8_t)data.value;break;
        case SIGID_TboxNmWUS:dbcdata.TboxNm.TboxNmWUS = (uint8_t)data.value;break;
        case SIGID_TboxNmSts:dbcdata.TboxNm.TboxNmSts = (uint8_t)data.value;break;
        case SIGID_TBOX_CrtTi_Day:dbcdata.TboxTime.TBOX_CrtTi_Day = (uint8_t)data.value;break;
        case SIGID_TBOX_CrtTi_Hr:dbcdata.TboxTime.TBOX_CrtTi_Hr = (uint8_t)data.value;break;
        case SIGID_TBOX_CrtTi_Mins:dbcdata.TboxTime.TBOX_CrtTi_Mins = (uint8_t)data.value;break;
        case SIGID_TBOX_CrtTi_Yr:dbcdata.TboxTime.TBOX_CrtTi_Yr = (uint16_t)data.value;break;
        case SIGID_TBOX_CrtTi_Mth:dbcdata.TboxTime.TBOX_CrtTi_Mth = (uint8_t)data.value;break;
        case SIGID_TBOX_CrtTi_Sec:dbcdata.TboxTime.TBOX_CrtTi_Sec = (uint8_t)data.value;break;
        case SIGID_TBOX_MSD_EcallType:dbcdata.TboxEcall.TBOX_MSD_EcallType = (uint8_t)data.value;break;
        case SIGID_TBOX_MSD_AirbagStatus:dbcdata.TboxEcall.TBOX_MSD_AirbagStatus = (uint8_t)data.value;break;
        case SIGID_TBOX_MSD_GpsValidFlag:dbcdata.TboxEcall.TBOX_MSD_GpsValidFlag = (uint8_t)data.value;break;
        case SIGID_TBOX_MSD_Battery:dbcdata.TboxEcall.TBOX_MSD_Battery = (uint8_t)data.value;break;
        case SIGID_TBOX_MSD_AccidentTriggerTime:dbcdata.TboxEcall.TBOX_MSD_AccidentTriggerTime = (uint64_t)data.value;break;
        case SIGID_TBOX_MSD_AccidentLongitude:dbcdata.TboxEcall.TBOX_MSD_AccidentLongitude = (uint32_t)data.value;break;
        case SIGID_TBOX_MSD_GpsTime:dbcdata.TboxEcall.TBOX_MSD_GpsTime = (uint64_t)data.value;break;
        case SIGID_TBOX_MSD_AccidentLatitude:dbcdata.TboxEcall.TBOX_MSD_AccidentLatitude = (uint32_t)data.value;break;
        case SIGID_TBOX_MSD_VehicleSpeed:dbcdata.TboxEcall.TBOX_MSD_VehicleSpeed = (uint16_t)data.value;break;
        case SIGID_TBOX_MSD_AccidentAltitude:dbcdata.TboxEcall.TBOX_MSD_AccidentAltitude = (uint16_t)data.value;break;
        case SIGID_TBOX_GPS_Latitude:dbcdata.TboxGps.TBOX_GPS_Latitude = (uint32_t)data.value;break;
        case SIGID_TBOX_GPS_Altitude:dbcdata.TboxGps.TBOX_GPS_Altitude = (uint16_t)data.raw_value;break;
        case SIGID_TBOX_GPS_Longitude:dbcdata.TboxGps.TBOX_GPS_Longitude = (uint32_t)data.value;break;
        case SIGID_TBOX_GPS_Battery:dbcdata.TboxGps.TBOX_GPS_Battery = (uint8_t)data.value;break;
        case SIGID_TBOX_GPS_AirbagStatus:dbcdata.TboxGps.TBOX_GPS_AirbagStatus = (uint8_t)data.value;break;
        case SIGID_TBOX_GPS_Valid_Flag:dbcdata.TboxGps.TBOX_GPS_Valid_Flag = (uint8_t)data.value;break;
        case SIGID_TBOX_GPS_CallStatus:dbcdata.TboxGps.TBOX_GPS_CallStatus = (uint8_t)data.value;break;
        case SIGID_SBOX_MSDRES_EcallStatus:break;
        case SIGID_SboxNmSrcNodeId:break;
        case SIGID_SboxNmRepMesReq:break;
        case SIGID_SboxNmCoorSleepRdy:break;
        case SIGID_SboxNmActWake:break;
        case SIGID_SboxNmPartNetInfo:break;
        case SIGID_SboxNmWUS:break;
        case SIGID_SboxNmSts:break;
        default: return DBCC_SIG_STAT_ERROR_E;
        }
    }

    return 0;
}

extern xSemaphoreHandle SboxStatusMutex;
__attribute__ ((section(".my_data1"))) short sbox_status[SBOX_ST_MAX] = {0};
void UpdateSboxStatus(SBOX_ST st, short val)
{
	xSemaphoreTakeRecursive(SboxStatusMutex, portMAX_DELAY);
	switch(st)
	{
		case SBOX_ST_GPSANT:
			sbox_status[SBOX_ST_GPSANT] = val;
			break;
		case SBOX_ST_SIM:
			sbox_status[SBOX_ST_SIM] = val;
			break;
		case SBOX_ST_BTMODULE:
			sbox_status[SBOX_ST_BTMODULE] = val;
			break;
		case SBOX_ST_TTMODULE:
			sbox_status[SBOX_ST_TTMODULE] = val;
			break;
		case SBOX_ST_GPSMODULE:
			sbox_status[SBOX_ST_GPSMODULE] = val;
			break;
		case SBOX_ST_TTANT:
			sbox_status[SBOX_ST_TTANT] = val;
			break;
		case SBOX_ST_BAT:
			sbox_status[SBOX_ST_BAT] = val;
			break;
		case SBOX_ST_VIN:
			sbox_status[SBOX_ST_VIN] = val;
			break;
		case SBOX_ST_SIMACTION:
			sbox_status[SBOX_ST_SIMACTION] = val;
			break;
		case SBOX_ST_TSPACTION:
			sbox_status[SBOX_ST_TSPACTION] = val;
			break;
		case SBOX_ST_TTNETWORK:
			sbox_status[SBOX_ST_TTNETWORK] = val;
			break;
		case SBOX_ST_TTSIGNAL:
			sbox_status[SBOX_ST_TTSIGNAL] = val;
			break;
		case SBOX_ST_BATTEMP:
			sbox_status[SBOX_ST_BATTEMP] = val;
			break;
		case SBOX_ST_BTCONNECT:
			sbox_status[SBOX_ST_BTCONNECT] = val;
			break;
		case SBOX_ST_TTREGTIME:
			sbox_status[SBOX_ST_TTREGTIME] = val;
			break;
		case SBOX_ST_RUNTIME:
			sbox_status[SBOX_ST_RUNTIME] = val;
			break;
		case SBOX_ST_WORK:
			sbox_status[SBOX_ST_WORK] = val;
			break;

		default:
			break;
	}
	xSemaphoreGiveRecursive(SboxStatusMutex);
}

short GetSboxStatus(SBOX_ST st)
{
	xSemaphoreTakeRecursive(SboxStatusMutex, portMAX_DELAY);

	short val = 0;
	switch(st)
	{
		case SBOX_ST_GPSANT:
			val = sbox_status[SBOX_ST_GPSANT];
			break;
		case SBOX_ST_SIM:
			val = sbox_status[SBOX_ST_SIM];
			break;
		case SBOX_ST_BTMODULE:
			val = sbox_status[SBOX_ST_BTMODULE];
			break;
		case SBOX_ST_TTMODULE:
			val = sbox_status[SBOX_ST_TTMODULE];
			break;
		case SBOX_ST_GPSMODULE:
			val = sbox_status[SBOX_ST_GPSMODULE];
			break;
		case SBOX_ST_TTANT:
			val = sbox_status[SBOX_ST_TTANT];
			break;
		case SBOX_ST_BAT:
			val = sbox_status[SBOX_ST_BAT];
			break;
		case SBOX_ST_VIN:
			val = sbox_status[SBOX_ST_VIN];
			break;
		case SBOX_ST_SIMACTION:
			val = sbox_status[SBOX_ST_SIMACTION];
			break;
		case SBOX_ST_TSPACTION:
			val = sbox_status[SBOX_ST_TSPACTION];
			break;
		case SBOX_ST_TTNETWORK:
			val = sbox_status[SBOX_ST_TTNETWORK];
			break;
		case SBOX_ST_TTSIGNAL:
			val = sbox_status[SBOX_ST_TTSIGNAL];
			break;
		case SBOX_ST_BATTEMP:
			val = sbox_status[SBOX_ST_BATTEMP];
			break;
		case SBOX_ST_BTCONNECT:
			val = sbox_status[SBOX_ST_BTCONNECT];
			break;
		case SBOX_ST_TTREGTIME:
			val = sbox_status[SBOX_ST_TTREGTIME];
			break;
		case SBOX_ST_RUNTIME:
			val = sbox_status[SBOX_ST_RUNTIME];
			break;
		case SBOX_ST_WORK:
			val = sbox_status[SBOX_ST_WORK];
			break;

		default:
			break;
	}

	xSemaphoreGiveRecursive(SboxStatusMutex);

	return val;
}
