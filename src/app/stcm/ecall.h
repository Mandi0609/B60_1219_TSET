





#ifndef ECALL_MW_H_
#define ECALL_MW_H_

#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include "global.h"
void sms_enqueue(char* data,int len);
int sms_dequeue(uint8_t date[SMS_BUFFER_LEN]);
void ecall_init();
void ecall_run();
void  sms_handle_fun();
void save_old_msd_handle();
void  register_net();
void creat_short_msg(uint8_t* msd_string,uint32_t msd_len ,uint8_t* shortmsg,uint8_t type);

extern uint8_t sbox_cmgs_state;

#endif 







