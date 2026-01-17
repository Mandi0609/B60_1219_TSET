#include <FreeRTOS.h>
#include <task.h>
#include "global.h"

#include "uds_define.h"
#include "timers.h"
#include "../midware/uds_new/uds_s.h"
#include "../midware/uds_new/uds_a.h"
#include "../midware/uds_new/can_api.h"
#include "queue.h"
#include "../midware/can/can.h"
#include "../midware/uds_new/uds_l.h"
#include "uds_diag.h"
#include "uds_server.h"
#include "uds_define.h"
#include "../midware/flash/flash.h"
#include "../midware/pm/power.h"

extern xQueueHandle can_que_to_uds;
extern int uds_l_bus_icom(int ch, CAN_MSG *msg);
static int (*ucom_proc[4])(unsigned char *msg, int len);

typedef int (*ucom_handlefun)(unsigned char *msg, int len);
    
extern uds_s_t uds_ses;
extern uint8_t recv_uds_data[4096];
// extern int recv_uds_len;
extern Boot_Info BootBuffer;
TimerHandle_t uds_diag_timer;
extern xQueueHandle uds_que_data;


int flag = 0;
extern uint8_t wakeup_source_mask_cycle;
extern uint32_t Get_VIN_VOL();
void uds_server_timer_t(TimerHandle_t pxTimer)
{
    update_uds_info();

    uint8_t onwakeSource = ((wakeup_source_mask_cycle & ON_WAKEUP_EVENT) ? 1 : 0);
    if(1 == onwakeSource)
    {
		if (PamBuffer.BootValid == 0x02 || PamBuffer.BackUpValid == 0x01)//boot拷贝中
		{
			// Debug_Printf(PRINT_LEVEL_LOG,"copying is nok!!!\r\n");
			return;
		}

		flag++;
		if(flag > 5)
		{
        	if((Get_VIN_VOL() > 9000) && (Get_VIN_VOL() < 16000))
        	{
        		uds_diag_all_devices();
        	}
        	else
        	{
        		uds_diag_vin();
        	}
			flag = 6;
		}
    }
    else
    {
    	flag = 0;
    }
}

int ucom_reg_proc_fun(unsigned char chn, ucom_handlefun fun)
{
    if(fun == NULL)
    {
        return -1;
    }
    if(chn >= 4)
    {
        Debug_Printf(PRINT_LEVEL_LOG,"channel is valid, chn:%u\r\n", chn);
        return -1;
    }

    ucom_proc[chn] = fun;

    return 0;
}

__attribute__ ((section(".my_data1")))static  uint8_t res[UDSAPPBUFSIZ];
bool DiagFlag = false;
int uds_750_cnt = 0;
void UDS_Task(void* pvParameters)
{
//	vTaskDelay(1000UL);
    uds_init(); 
    uds_diag_init();
    
    uds_diag_timer = xTimerCreate("uds_diag", pdMS_TO_TICKS(1000), pdTRUE, 0, uds_server_timer_t);    // ~{44=(6(J1Fw>d1z~}
    if (uds_diag_timer != NULL) 
    {   
        xTimerStart(uds_diag_timer, 0);    // ~{Ft6/6(J1Fw~} 
    }
    Debug_Printf(PRINT_LEVEL_LOG,"UDS_Task running. task name:%s\r\n",pcTaskGetName(NULL));

    static TickType_t RecvUdsTime;
    while (1) 
    {  
        CAN_dbc_data_t canrecvdata = {0x00};
        CAN_MSG can_buf;
        unsigned long Count1 = uxQueueMessagesWaiting(can_que_to_uds);

        for(int i = 0 ;i < Count1; i++)
        {
        	DiagFlag = true;
            if(xQueueReceive(can_que_to_uds, &canrecvdata, 1))
            {
                can_buf.MsgID      = canrecvdata.id;
                can_buf.dlc        = canrecvdata.len;
                can_buf.type       = canrecvdata.type;
                can_buf.format     = canrecvdata.format;
                can_buf.canFD      = canrecvdata.isCANFDFrame;
                can_buf.miscUptime = canrecvdata.time;
                memcpy(can_buf.Data, canrecvdata.data, 64);

                uds_l_bus_icom(0, &can_buf);   //UDS接收数据
            }
            RecvUdsTime = xTaskGetTickCount();
        }

        if((xTaskGetTickCount() - RecvUdsTime) > 5000)
        {
        	DiagFlag = false;  //nm~{W(SC~}
        }

        uds_poll();

        unsigned long Count2 = uxQueueMessagesWaiting(uds_que_data);
        if(Count2 > 100)
        {
            Count2 = 20;
            Debug_Printf(PRINT_LEVEL_LOG,"error Queue\r\n");
            m_log("error Queue\r\n");
        }

            for(int i = 0 ;i < Count2; i++)
            {
                uds_pack_t *received_pack = NULL;
            	if (xQueueReceive(uds_que_data, &received_pack, 1) == pdTRUE) {
                    if (received_pack) {
                    	uds_750_cnt++;
                        int rdl = 0;
//                        m_printf("can_buf.MsgID = %x,count[%lu]\r\n", received_pack->docan_msgId,Count2);
//                        m_printf("data[%d]:\r\n", received_pack->uds_recv_len);
//                        for(uint8_t i =  0; i < received_pack->uds_recv_len && i < 8; i++)
//                        {
//                            m_printf("%02x ", received_pack->docan_data[i]);
//                        }
//                        m_printf("\r\n");

                        if(received_pack->docan_msgId == UDS_CAN_ID_PHY){
                            // m_printf("id--phy recv_uds_len = %d\r\n",received_pack->uds_recv_len);
                            rdl = uds_server_proc(0, received_pack->docan_data/*uds_ses.buff*/, received_pack->uds_recv_len, res, UDSAPPBUFSIZ);
                        }else if(received_pack->docan_msgId == UDS_CAN_ID_FUN){                        
                            rdl = uds_server_proc(1, received_pack->docan_data/*uds_ses.buff*/, received_pack->uds_recv_len, res, UDSAPPBUFSIZ);
                        }
                        

                        ucom_proc[0](res, rdl);

                        vPortFree(received_pack->docan_data);
                        vPortFree(received_pack);
                        received_pack = NULL;
                    }
                    else
                    {
                        Debug_Printf(PRINT_LEVEL_LOG,"mem is nok\r\n");
                        m_log("mem is nok\r\n");
                    }
            	}
//            	else
//            	{
//            		Debug_Printf(PRINT_LEVEL_LOG,"queue is empty\r\n");
//            	}
            }

        vTaskDelay(10UL);
    }
}
