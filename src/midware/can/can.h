#ifndef CAN_MW_H_
#define CAN_MW_H_

#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include "global.h"
#include <stdio.h>
#include <string.h>
#include "timers.h"

typedef struct CAN_dbc_data
{
    uint32_t id;
    uint32_t len;
    uint32_t type ;//Ô¶³ÌÖ¡
    uint32_t format;//±ê×¼Ö¡
    uint32_t isCANFDFrame;
    uint32_t time;
    uint8_t data[64];
}CAN_dbc_data_t;

typedef enum
{
    CAN_NORMAL_MODE,
    CAN_LISTEN_ONLY_MODE,
} CanSendRecvMode;

extern void can_init(void);
extern  void can_send(CAN_dbc_data_t can_rec_da);
extern void test_can_que_printf(CAN_dbc_data_t da, uint8_t handle, uint8_t direction);
extern void can_set_mode(CanSendRecvMode mode);


#endif /* CAN_MW_H_ */
