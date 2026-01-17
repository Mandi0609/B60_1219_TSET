#include "sreg.h"
#include "../midware/cfg/cfg_api.h"
#include "../app/stcm/mux.h"
#include "../app/stcm/mux_public.h"
#include "timers.h"
#include "../../include/at.h"
#include "../midware/flash/flash.h"

extern MSD_STATE_t gSmsSendState;
extern AT_INFO_T at_info;
extern Param_Info PamBuffer;
extern AUTO_ECALL_STATE_t ecallState;

uint8_t sreg_send = 0;//发送状态
TimerHandle_t  sreg_timer = NULL;
void sreg_overtime()
{
	m_printf("\n*sreg_overtime,sreg end!*\r\n");
//	m_log("*sreg_overtime,end*\r\n");
	sbox_cmgs_state = 0;//超时算本次结束
	sreg_send = 2;
}
void sreg_reset()
{
	xTimerReset(sreg_timer, 0);
}



void reg_send(uint8_t *data,int len);
extern uint8_t ecall_regsms_flag;
extern uint8_t callstate;
int tt_sreg()
{
	SCM_SREG reg = {
			.strdata.xmla = "<a1>",
			.strdata.xml_b1 = "<b1>",
			.strdata.xml_b2 = "<b2>",
			.strdata.xml_b3 = "<b3>",
			.strdata.xml_b4 = "<b4>",
			.strdata.xml_b5 = "<b5>",
			.strdata.xml_a = "</a1>",
			.version = 3,
			.cmd_type = 3,
			.padding = '0',
	};

	reg.len = sizeof(reg.strdata);

//	reg.strdata.xmla = "<a1>";
//	reg.strdata.xml_b1 = "<b1>";
	memcpy(reg.strdata.device, "INTEST-SBOX0", 12);
//	reg.strdata.device = "IT-SBOX123456789";

	int len = 20;
	uint8_t temp[30] = {0};
	cfg_get_para(CFG_ITEM_IMEI_TT,temp,&len);
	if(memcmp(temp, "86994008", 8) == 0)
	{
		memcpy(reg.strdata.imei1,temp,15);
	}
	else
	{
		m_printf("IMEI error,sreg cancel!\r\n");
		return 0;
	}
	sreg_send = 1;//执行了发送
	sreg_reset();
	m_printf("\r\ndo sreg send!\r\n");
	m_log("\r\ndo sreg send!\r\n");
//	reg.strdata.xml_b2 = "<b2>";
//	memcpy(reg.strdata.imei1,temp,15);
//	reg.strdata.imei1 = ;

//	reg.strdata.xml_b3 = "<b3>";
	memcpy(reg.strdata.imei2, "000000000000000", 15);
//	reg.strdata.imei2 ="000000000000000";

	cfg_get_para(CFG_ITEM_IMSI,temp,&len);
//	reg.strdata.xml_b2 = "<b2>";
	memcpy(reg.strdata.imsi,temp,15);

//	cfg_get_para(CFG_ITEM_TT_SW_VERSION,temp,&len);

	memcpy(reg.strdata.version,"ver.0001",8);

	m_printf("sizeof(reg): [%d]",sizeof(reg));
	reg_send(&reg,sizeof(reg));
	return 1;
}

void sms_reg_Task(void* pvParameters)//等注网后发一次
{
	sreg_timer = xTimerCreate("sreg_timer", pdMS_TO_TICKS(1*60*1000), pdFAIL, NULL, sreg_overtime);
	while (1)
	{
		if((PamBuffer.SinReg != 1)//未激活
				&&(at_info.op_mode == 1) /*已注网*/
				&& (ecallState == ECALL_ST_INIT)  /*未ECALL*/
				&& (callstate == 0)  /*未通话*/
				&& (ecall_regsms_flag == 0) /*未触发ECALL*/
				)
		{
				if(sreg_send == 0)//未发送
				{
					m_printf("do tt_sreg\r\n");
					tt_sreg();

				}
				else if(sreg_send == 1)//每次上电只发一次
				{
					if(gSmsSendState == MSD_ST_OK)//收到回执,认为激活成功
					{
						xTimerStop(  sreg_timer , 0);
						m_printf("\r\nsreg sucess!sreg end;\r\n");
						m_log("sreg sucess!\r\n");
						PamBuffer.SinReg = 1;
						write_param();
//						UpdateSboxStatus(SBOX_ST_SIMACTION, PamBuffer.SinReg);
						sbox_cmgs_state = 0;
						sreg_send = 2;//发送结果
					}
				}
		}

		vTaskDelay(2000UL);
	}
}
