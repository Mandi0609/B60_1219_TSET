#include <FreeRTOS.h>
#include <task.h>
#include "global.h"
#include "../midware/can/can.h"
#include "timers.h"
#include "semphr.h"
#include "../midware/pm/power.h"
#include "../event/event.h"
#include "can_nm_autosar.h"
#include "can_busoff.h"

TimerHandle_t timer1, timer2, timer3;  //周期发送定时器
extern xQueueHandle can_que_to_dbc, can_que_to_bus, can_que_to_uds;
extern xSemaphoreHandle can_sem_que_max_t;
extern void PowerCtrlX(MCU_DEVICE device,POWER_STATE state);
extern int cantx_status(unsigned port);
extern char can_busoff_flag[1];
extern void can_send_scan_once();
extern char get_can_busoff_flag(int port);
portTickType xLastWakeTime1;
extern void can_busoff();
extern void get_voltage_state();
extern void can_send_once_handler(TimerHandle_t pxTimer);
extern void set_cnt_busoff();
void can_sendd_scan_reset()
{
    Debug_Printf(PRINT_LEVEL_LOG,"************can_sendd_scan_reset*****************\r\n");
    TimerHandle_t timer_temp;
    timer_temp = xTimerCreate("appcanFirt", pdMS_TO_TICKS(10), pdFALSE, 0, can_send_once_handler);
    xTimerStart(timer_temp, 0);
//    xTimerReset(timer1,1);
    return;
}
void can_sendd_scan_stop()
{
    xTimerStop(timer1,1);
    return;
}

#ifdef CAN_BUSOFF_TEST
uint8_t first_busoff_tier = 0;
#endif
void busoff()
{
#ifdef CAN_BUSOFF_TEST
	if(first_busoff_tier == 0)
	{
		Debug_Printf(PRINT_LEVEL_LOG, "in busoff timer time %d\r\n", xTaskGetTickCount());
		first_busoff_tier = 1;
	}
#endif
	static unsigned int time[CFG_CANIO_MAX_PORT] = {0};
	uint8_t i = 0;

	for(; i < CFG_CANIO_MAX_PORT; i++)
	{
		if (timervalue[i] != 0)
		{
			if (time[i] == 0)
				time[i] = time_msec() + timervalue[i];
			if (time_leftms(time[i]) == 0)
			{
				if (!(cantx_status(0) & STAT_SILENT))
				{
					if (0 == i)
					{
						can_recover_jl0(0);
						time[i] = time_msec() + timervalue[i];

						extern void Can_ReInit(void);
						Can_ReInit();

					    CAN_dbc_data_t can_buf = {0};
		                can_buf.id      = 0x5AB;
		                can_buf.len        = 32;
		                can_buf.type       = 0;
		                can_buf.format     = 0;
		                can_buf.isCANFDFrame      = 1;
		                can_buf.time = 0;
//		                memcpy(can_buf.data, 0x00, 32);
				        can_send(can_buf);

				        set_cnt_busoff();

#ifdef CAN_BUSOFF_TEST
				        Debug_Printf(PRINT_LEVEL_LOG, "send can frame %d\r\n", xTaskGetTickCount());
#endif
						if (cantx_status(0) & STAT_BUSOFF)
						{

						}
						else
						{
							time[i] = 0;
							can_busoff_manage_jl(0, 1<<7);
//							xTimerStop(timer2, 0);
						}
					}
				}
			}
		}
	}
}

extern bool once_app_send_flag;
extern int busoff_time;
void CAN_dbc_Task(void* pvParameters)
{
    timer1 = xTimerCreate("CandbcTimer", pdMS_TO_TICKS(500), pdTRUE, 1, can_send_scan_handler);    // 创建定时器句柄
    if (timer1 != NULL)
    {
        xTimerStart(timer1, 0);    // 启动定时器
    }

//    timer2 = xTimerCreate("BusoffTimer", pdMS_TO_TICKS(10), pdTRUE, 1, busoff);    // 创建定时器句柄

    timer3 = xTimerCreate("VolTimer", pdMS_TO_TICKS(500), pdTRUE, 1,  get_voltage_state);    // 创建定时器句柄
    if (timer3 != NULL)
    {
        xTimerStart(timer3, 0);    // 启动定时器
    }
    
//    PowerCtrlX(CAN_STB, 1);
//    PowerCtrlX(CAN_EN, 1);

    while (1)
    {
    	recv_from_rawcan();

#if 0
    	if((cantx_status(0) & STAT_BUSOFF) > 0)
    	{
    		can_busoff_manage_jl(0, 0x02);

	       if( xTimerIsTimerActive( timer2 ) == pdFALSE ) // or more simply and equivalently "if( xTimerIsTimerActive( xTimer ) )"
	       {
	    	   Debug_Printf(PRINT_LEVEL_LOG, "busoff_time %d\r\n", busoff_time);
	    	   Debug_Printf(PRINT_LEVEL_LOG, "open busoff timer start %d\r\n", xTaskGetTickCount());
	    	   xTimerStart(timer2, 0);
	    	   Debug_Printf(PRINT_LEVEL_LOG, "open busoff timer end %d\r\n", xTaskGetTickCount());
	       }
    	 }
    	else
    	{
// 	       if( xTimerIsTimerActive( timer2 ) != pdFALSE ) // or more simply and equivalently "if( xTimerIsTimerActive( xTimer ) )"
// 	       {
// 	    	  xTimerStop(timer2, 0);
// 	       }
    	}
#endif
        
        vTaskDelay(5UL);
    }
    
}
void CAN_HANLE_Task(void* pvParameters)
{

    while (1)
    {
    	event_wraning_info_Req_handile();
        
        vTaskDelay(50UL);
    }
}
//void CAN_BusOff_Task(void* pvParameters)
//{
//    can_busoff();
//}

extern bool NOT_NET_REQ;
static int nm_delay = (0x411 & 0x0FF) * 5;
void CANFD_Task(void* pvParameters)
{
    Debug_Printf(PRINT_LEVEL_LOG,"CANFD_Task running. task name:%s\r\n",pcTaskGetName(NULL));

    can_que_to_dbc = xQueueCreate(20, sizeof(CAN_dbc_data_t));
    can_que_to_bus = xQueueCreate(20, sizeof(CAN_dbc_data_t));
    can_sem_que_max_t = xSemaphoreCreateBinary();
    can_init();
    xTaskCreate(CAN_dbc_Task, "CANDBCTask", configMINIMAL_STACK_SIZE*4 , NULL, (tskIDLE_PRIORITY + 2), NULL);
    //    xTaskCreate(CAN_HANLE_Task, "CAN_HANLE_Task", configMINIMAL_STACK_SIZE*2, NULL, (tskIDLE_PRIORITY + 2), NULL);
   // xTaskCreate(CAN_BusOff_Task, "CAN_BusOff_Task", configMINIMAL_STACK_SIZE, NULL, (tskIDLE_PRIORITY + 2), NULL);

//    static bool send_once = false;
//    static bool on_once_send = false;
    //can_D_stop(0);
    cantx_silent(0, STAT_SILENT);

    while (1) 
    {     
        if (get_can_busoff_flag(0))
        {

        }
        else
        {
        	CAN_SEND();
        }

        xLastWakeTime1 = xTaskGetTickCount();
        vTaskDelayUntil(&xLastWakeTime1, (1000/portTICK_RATE_MS)/1000); //1ms
    }
}
