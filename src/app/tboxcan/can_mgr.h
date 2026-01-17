#ifndef CAN_MGR_H_
#define CAN_MGR_H_


#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include "global.h"
#include <stdio.h>
#include <string.h>
#include "timers.h"



typedef struct {
    uint32_t msid;
    uint32_t size;
    uint32_t time;
    uint8_t  data[64];
} rawcan_t;


extern void can_send_scan_handler(TimerHandle_t pxTimer);
extern int recv_from_rawcan();
extern void CAN_test();
extern void dbc_test();
extern void CAN_SEND();
extern void voltage_manage(VIN_POWER_STATUS ret);
extern void get_voltag_period_1s();
extern void warningmanage();


#endif
