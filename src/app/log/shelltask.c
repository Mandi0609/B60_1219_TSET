#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include "global.h"
#include "ringbuffer_ex.h"
#include "../midware/dbg/dbg.h"
//#include "../midware/cfg/cfg_para.h"
#include "../midware/adc/adc.h"
#include "../midware/cfg/cfg_para.h"


extern void InitParamBuf(void);
extern int SpiFlash_Init(void);
extern void log_init();
extern void fatfs_init();

static TaskHandle_t FLASHTask_Handle = NULL;

void FLASH_Task(void* pvParameters)
{
    while (check_vin_status() != VIN_STATUS_OK)
    {
        vTaskDelay(100UL);
    }
    fatfs_init();
    log_init();
    vTaskDelete(FLASHTask_Handle);
}
extern void uart_dbg_rec_init();
void Shell_Task(void *pvParameters)
{
    Debug_Printf(PRINT_LEVEL_LOG,"Shell_Task running. task name:%s\r\n",pcTaskGetName(NULL));
    ShellInit();
    RingbufferInit();
    
//    xTaskCreate(FLASH_Task, "flashTask", configMINIMAL_STACK_SIZE*4, NULL, (tskIDLE_PRIORITY + 1), &FLASHTask_Handle);

   // cfg_init_para();
    uart_dbg_rec_init();
    while (1) {
        checkcmd();

        vTaskDelay(10UL);
        //WDOG_Refresh();
    }
}
