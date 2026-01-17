#include "./ble.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>


#include "../interface/uart/uart_interface.h"
#include "../interface/gpio/gpio_interface.h"

extern int BT_status;
__attribute__ ((section(".my_data1")))static uint8_t recvPipe[BT_BUFFER_LEN];
static uint16_t recvPtr = 0;
extern xQueueHandle BT_UPQUE,BleCmdQueue,test_que;
extern void BT_UART_SEND(const char *buf, int len);
int ble_print_flage=0;
uint8_t ble_uart_recv = 0;
uint8_t update_flag = 0;

extern int  at_log;
__attribute__ (( section (".non_cacheable_data"), aligned(8) ))uint8_t ble_uart_user_buffer[BT_UART_LEN];

void ble_clean_recvPtr()
{
    recvPtr = 0;
}
/*****************************************************************************
 *Function   :       ble_uart_rx_callback
 *Description:       蓝牙串口接收函数    
 *****************************************************************************/

//uint32_t error_cnt_ble=0;
void ble_uart_rx_callback(uint8_t rx_data)
{
  uint8_t tempchar;
//  static uint16_t num = 0;
  static uint8_t lastchar;
//  static uint32_t cnt = 0;

    tempchar = rx_data;
    
    //error_cnt_ble++;
    if(recvPtr>=BT_BUFFER_LEN) {recvPtr = 0;}
    recvPipe[recvPtr++] = tempchar;

    if(update_flag == 1)
    {
    	if(recvPtr >= 66)
    	{
    		recvPipe[recvPtr++] = 0;
    		recvPtr = 0;
    		xQueueSendFromISR(BT_UPQUE, recvPipe, 0);
    	}
    }
    else
    {
		if(lastchar == '\r' && tempchar == '\n' )//&& (recvPtr - 9) == len)
		{
			if(recvPipe[0] == 0x53 && recvPipe[1] == 0x50)  //s p
			{
				uint32_t len;  //规避一条数据中包含多个 0d 0a，按包头的长度算
				char str[3] = {0};
				str[0] = recvPipe[2];
				str[1] = recvPipe[3];
				str[2] = recvPipe[4];   //蓝牙sp包的len字段
				char *endptr = NULL;
				len = strtol(str,&endptr,16);
				rx_cmd[1] += len;
				if(recvPtr - 8 == len)//判断蓝牙包头尾数据长度正确
				{
					rx_cmd[2] += len;
					recvPipe[recvPtr++] = 0;
					recvPtr = 0;
					BaseType_t xHigherPriorityTaskWoken = pdFALSE;

				    // T2: 入队前的时间
				    TickType_t t2 = xTaskGetTickCountFromISR();
				    rx_cmd[8] = t2;

					BaseType_t result = xQueueSendFromISR(BleCmdQueue, recvPipe, 0);//BleCmdQueue  test_que

				    // T3: 入队后的时间
				    TickType_t t3 = xTaskGetTickCountFromISR();
				    rx_cmd[9] = t3;

			        if(result == pdPASS) {
			        	rx_cmd[4] += 1;//发送成功
			        } else {
			        	rx_cmd[4] = 0;//发送失败
			        }
				}
			}
			else
			{
				recvPipe[recvPtr++] = 0;
				recvPtr = 0;
				xQueueSendFromISR(BleCmdQueue, recvPipe, 0);
			}
		}
    }

    lastchar = tempchar;


  return;
}


uint32_t ble_spp_cnt = 0;

void spp_mux_test()
{
#if 0
  uint8_t data[BT_BUFFER_LEN] = {0};
  static uint8_t recvPipe_tmp[BT_BUFFER_LEN];
  uint8_t tempchar;
  static uint8_t lastchar;
  static int recvPtr_tmp = 0;
  
  if(xQueueReceive(test_que,data, 1))
  {  //ble_spp_cnt++;
      
    for(int i = 0; i < BT_BUFFER_LEN; i++)
    {
    
    tempchar = data[i];    

    if(recvPtr_tmp>=BT_BUFFER_LEN) {recvPtr_tmp = 0;}
    recvPipe_tmp[recvPtr_tmp++] = tempchar;
   
    
    if(update_flag == 1)
    {
        if(recvPtr_tmp >= 66)
        {
            recvPipe_tmp[recvPtr_tmp++] = 0;
            recvPtr_tmp = 0;
            xQueueSend(BT_UPQUE, recvPipe_tmp, 0);
        }
    }

    else if(ble_uart_recv == 1)
    {
        if(lastchar == '\r' && tempchar == '\n' && recvPtr_tmp >= 147)
        {
            ble_uart_recv = 0;
            recvPipe_tmp[recvPtr_tmp++] = 0;
            recvPtr_tmp = 0;
            xQueueSend(BleCmdQueue, recvPipe_tmp, 1);
           
        }
    }
    else
    {
        
            if(lastchar == '\r' && tempchar == '\n' )//&& (recvPtr - 9) == len)
	    {
                if(recvPipe_tmp[0] == 0x53 && recvPipe_tmp[1] == 0x50)
                {
                    uint8_t len;  //规避一条数据中包含多个 0d 0a，按包头的长度算
                    char str[3] = {0};
                    str[0] = recvPipe_tmp[2];
                    str[1] = recvPipe_tmp[3];
                    str[2] = recvPipe_tmp[4];
                    char *endptr = NULL;
                    len = strtol(str,&endptr,16);
                    //Debug_Printf(PRINT_LEVEL_LOG,"\nrecvPtr_tmp = %d, len =%d\r\n", recvPtr_tmp, len);
                    if(recvPtr_tmp - 8 == len)
                    {
                        recvPipe_tmp[recvPtr_tmp++] = 0;
                        recvPtr_tmp = 0;
                        xQueueSend(BleCmdQueue, recvPipe_tmp, 1);
                       
                    }
                }
                else
                {
                    recvPipe_tmp[recvPtr_tmp++] = 0;
                    recvPtr_tmp = 0;
                    xQueueSend(BleCmdQueue, recvPipe_tmp, 1);
                    
                }
	    }
        

    }
    
    if(lastchar == '\r' && tempchar == '\n' )
    {
        lastchar = tempchar;
        break;
    }
    else
    {
        lastchar = tempchar;
    }
        
        
    }
    
  }

  return;
#endif
}
/*****************************************************************************
 *Function   :       BT_UART_SEND
 *Description:       蓝牙串口发送函数    
 **************************************************************************/
extern uint32_t Downlink_data3;
extern uint32_t send_while_cunt;
extern uint8_t is_spp_con;
extern uint32_t send_to_app_cunt;
extern uint8_t bt_reset_flag;
void BT_UART_SEND(const char *buf, int len)
{
	if(bt_reset_flag == 1)
	{
		return;
	}

	uint32_t cunt=0;
    //if(ble_print_flage==1)
    {
      //Debug_Printf(PRINT_LEVEL_LOG,"\n------>BT_SEND:%s\r\n", buf);
    }
    Downlink_data3+=len;

    if(is_spp_con == 1)
    {
    	send_to_app_cunt+=len;
    }
    else
    {
    	send_to_app_cunt=0;
    }
    Lpuart_Uart_Ip_StatusType ret = LPUART_UART_IP_STATUS_ERROR;
    while (uart_txfifo_empty_interface(BLUETOOTH_UART) != true) {send_while_cunt++;vTaskDelay(1);};
    uint8_t cnt = 0;
    while(ret != LPUART_UART_IP_STATUS_SUCCESS)
	{
    	ret = uart_transmit_interface(BLUETOOTH_UART, buf, len, 100000);

		if(cnt >= 5)
		{
			m_printf("send BT failed\r\n");
			break;
		}
		if(ret != LPUART_UART_IP_STATUS_SUCCESS)
		{
			toggle_gpio_output(WDI_PORT,WDI_PIN);
			cnt++;
			vTaskDelay(10);
		}
	}
}

/*****************************************************************************
 *Function   :       ble_uart_init
 *Description:       蓝牙串口初始化函数    
 **************************************************************************/
void ble_uart_init(void)
{
	uart_init_interface(BLUETOOTH_UART);
	//uart_set_baudrate_interface(BLUETOOTH_UART,500000);

}


