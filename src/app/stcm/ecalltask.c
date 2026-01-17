#include <FreeRTOS.h>
#include <task.h>
#include "global.h"
#include "timers.h"
#include "ecall.h"
#include "../midware/hse/HseTest.h"
#include "../include/candbc_set.h"
#include "../midware/can/can.h"
#include "../midware/cfg/cfg_api.h"

//extern ECALL_INFO_T ecall_info;
extern char defalut_sms_phone_number[20];
extern char defalut_call_phone_number[20];

extern void MyDLCUihFrameCreate(unsigned char *pBuffer, unsigned short usBufferLen, uint8_t dlc, uint8_t uart_id);
void req_ivi_eth_connect()
{
	static int i = 0;
	i++;
	if(((i % 30) == 0 || (i % 30) == 1 || (i % 30) == 2) && i != 0)   //100ms 30
	{
		uint8_t request[6] = {0x49, 0x01, 0x00, 0x00, 0x00, 0x00};
		MyDLCUihFrameCreate(request, 6, 10, TO_ETH);
	}
}

extern AUTO_ECALL_STATE_t ecallState;
extern MSD_STATE_t msdState;
extern ECALL_STATE_t ecallStateWork;  //ecall通话状态
int hangupCnt = 0;
void ecallSendCan()
{
	if(ecallStateWork == ECALL_ST_LINE)
	{
		Set_SBox_CANID_0x5C3(ECALL_ST_LINE);
	}
	else if(ecallStateWork == ECALL_ST_DIALING)
	{
		Set_SBox_CANID_0x5C3(ECALL_ST_DIALING);
	}
	else if(ecallStateWork == ECALL_ST_RING)
	{
		Set_SBox_CANID_0x5C3(ECALL_ST_RING);
	}
	else if(ecallStateWork == ECALL_ST_HANGUP)
	{
		Set_SBox_CANID_0x5C3(ECALL_ST_HANGUP);
		hangupCnt ++;
		if(hangupCnt < 30)
		{
			ecallStateWork = ECALL_ST_INTI0;
			hangupCnt = 0;
		}
	}
}

/*****************************************************************************
 *Function   :       ECALL_Task
 *Description:       ecall任务调度函数
    
 *****************************************************************************/
extern void rtc_init(void);
bool ProgramReset;
extern void sys_reset(void);
TimerHandle_t req_eth_connect;
extern xQueueHandle can_log_que;
extern uint8_t gReturnEcallToApp;
CAN_dbc_data_t canrecvdata_log = {0x00};
extern uint8_t clearDtcFlag;
extern void uds_diag_dtc_clear(void);
extern uint8_t vin_change;
void ECALL_Task(void* pvParameters)
{
  Debug_Printf(PRINT_LEVEL_LOG,"ECALL_Task running. task name:%s\r\n",pcTaskGetName(NULL));
  TimerHandle_t MSD_OLD_DATE_HANLDE;
  MSD_OLD_DATE_HANLDE = xTimerCreate("MSD_OLD_DATE_HANLDE", pdMS_TO_TICKS(5000), pdTRUE, NULL, save_old_msd_handle);
  xTimerStart(MSD_OLD_DATE_HANLDE, 0);
  TimerHandle_t SMS_DATE;
  SMS_DATE = xTimerCreate("SMS_DATE HANDLE", pdMS_TO_TICKS(2500), pdTRUE, NULL, sms_handle_fun);

//   req_eth_connect = xTimerCreate("bt connect", pdMS_TO_TICKS(100), pdTRUE, NULL, req_ivi_eth_connect);   //100ms 3帧，每3s循环一次
//   xTimerStart(req_eth_connect, 0);

//  rtc_init();
  vTaskDelay(5000UL);
  ecall_init();
  while (1) 
  {   
	if(gReturnEcallToApp == 0)
	{
		unsigned long Count1 = uxQueueMessagesWaiting(can_log_que);
		for(int i = 0 ;i < Count1; i++)
		{
//		   CAN_dbc_data_t canrecvdata = {0x00};

		   if(xQueueReceive(can_log_que, &canrecvdata_log, 1))
		   {
			   m_log("uds data[%d](%x) %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x\r\n",
					   canrecvdata_log.time, canrecvdata_log.id, canrecvdata_log.data[0], canrecvdata_log.data[1], canrecvdata_log.data[2],
					   canrecvdata_log.data[3], canrecvdata_log.data[4], canrecvdata_log.data[5], canrecvdata_log.data[6], canrecvdata_log.data[7],
					   canrecvdata_log.data[8], canrecvdata_log.data[9], canrecvdata_log.data[10], canrecvdata_log.data[11], canrecvdata_log.data[12],
					   canrecvdata_log.data[13], canrecvdata_log.data[14], canrecvdata_log.data[15], canrecvdata_log.data[16], canrecvdata_log.data[17],
					   canrecvdata_log.data[18], canrecvdata_log.data[19], canrecvdata_log.data[20], canrecvdata_log.data[21], canrecvdata_log.data[22],
					   canrecvdata_log.data[23], canrecvdata_log.data[24], canrecvdata_log.data[25], canrecvdata_log.data[26], canrecvdata_log.data[27],
					   canrecvdata_log.data[28], canrecvdata_log.data[29], canrecvdata_log.data[30], canrecvdata_log.data[31]);
		   }
		}
	}

	if(clearDtcFlag == 1)
	{
		clearDtcFlag = 0;

		uds_diag_dtc_clear();
	}

	if(vin_change == 1)
	{
		vin_change = 0;

		unsigned int tmp_len = 17;
		uint8_t tmp_vin[17] = {0};
		cfg_get_para(CFG_ITEM_VIN, tmp_vin, &tmp_len);
		m_log("new vin(uds):%s\r\n", tmp_vin);
	}

    ecall_run();

    if(ProgramReset == true)
    {
    	extern void log_close();
    	ProgramReset = false;
    	log_close();
    	sys_reset();
    }

//    ecallSendCan();

    vTaskDelay(100UL);                   
  }
}