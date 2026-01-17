#include <stdio.h>
#include "global.h"
#include "queue.h"
#include "semphr.h"
#include "../midware/can/can.h"

xQueueHandle send_sms_que,SCM_SMSQueue, que_to_SCM, que_to_BT, que_dbc_to_ecall, que_ecall_to_dbc,que_to_ECALL, can_que_to_uds,messageQueue,uds_que_data,can_log_que;
//xQueueHandle BleCmdQueue, que_to_SCM, que_to_BT, que_mail_ptr_to_BT, que_mail_ptr_to_SCM;
int InitQueue(void)
{
    que_to_SCM = xQueueCreate( 3, sizeof(msg_heard) );
    que_to_BT = xQueueCreate( 3, sizeof(msg_heard));
    que_dbc_to_ecall = xQueueCreate( 3, sizeof(msg_heard) );
    //que_ecall_to_dbc = xQueueCreate( 3, sizeof(msg_heard) );
    que_to_ECALL=xQueueCreate( 3, sizeof(msg_heard) );
    SCM_SMSQueue=xQueueCreate( 1, sizeof(SMS_HEARD));
    send_sms_que=xQueueCreate( 1, sizeof(BT_MAIL));
    can_que_to_uds = xQueueCreate(10, sizeof(CAN_dbc_data_t));
    messageQueue = xQueueCreate(3, SMS_BUFFER_LEN);
    can_log_que = xQueueCreate(10, sizeof(CAN_dbc_data_t));

    uds_que_data = xQueueCreate(15, sizeof(uds_pack_t));
    Debug_Printf(PRINT_LEVEL_LOG,"uds_que_data[%x]\r\n",uds_que_data);
    return 0;
}

xSemaphoreHandle LOG_MUTEX, NOT_VIN_SLEEP_SEM, LOG_WRITE_MUTEX, FLASH_WRITE_MUTEX;
xSemaphoreHandle SboxStatusMutex;

extern void cfg_InitSemaphore();
void InitSemaphore()
{
    NOT_VIN_SLEEP_SEM = xSemaphoreCreateBinary();
    LOG_MUTEX = xSemaphoreCreateMutex();
    LOG_WRITE_MUTEX = xSemaphoreCreateMutex();
    FLASH_WRITE_MUTEX = xSemaphoreCreateMutex();
    xSemaphoreGive(NOT_VIN_SLEEP_SEM);

    SboxStatusMutex = xSemaphoreCreateMutex();

    cfg_InitSemaphore();
}

