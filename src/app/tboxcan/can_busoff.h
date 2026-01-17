#ifndef __CAN_BUSOFF__
#define __CAN_BUSOFF__
//#include <sys/_stdint.h>
#include <stdio.h>
#include <FreeRTOS.h>

#define L1TOL2              5       // cnt
#define L1RECOVER           50 + 5  //unit : ms
#define L2RECOVER           200     //unit : ms

#define CFG_CANIO_MAX_PORT 1

typedef struct
{
    uint8_t         cL1ToL2;
    uint32_t        tBusOffRecoveryL1;
    uint32_t        tBusOffRecoveryL2;
} CAN_RECOVER_STRATEGY;

extern volatile uint32_t timervalue[CFG_CANIO_MAX_PORT];
void can_recover_init(void);
void can_busoff_manage_jl(uint8_t port, uint8_t state);
char get_can_busoff_flag(int port);
void can_recover_jl0(int handle);


#endif
