#ifndef EVENT_H_
#define EVENT_H_

#include "global.h"
#include "queue.h"
#include "semphr.h"

extern bool warning_flag; 
extern uint8_t wraning_info_Req;    
extern uint8_t old_wraning_info_Req;   
extern int can_handle_flage;
extern xQueueHandle que_dbc_to_ecall, que_to_ECALL;

extern uint16_t get_tmpid2_val();
extern uint16_t set_tmpid2_val(int data);

void  event_wraning_info_Req_handile();


#endif /* EVENT_H_ */
