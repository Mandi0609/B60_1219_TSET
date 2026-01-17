/*
 * eth_protocol.h
 *
 *  Created on: 2025Äê3ÔÂ5ÈÕ
 *      Author: Administrator
 */

#ifndef APP_ETHERNET_ETH_PROTOCOL_H_
#define APP_ETHERNET_ETH_PROTOCOL_H_

#include <stdio.h>
#include <stdint.h>
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include "global.h"
#include "../stcm/mux.h"
#include "ringbuffer_ex.h"
#include "../midware/flash/flash.h"
#include "semphr.h"
#include "../midware/fatfs/ff.h"
#include "../stcm/mux.h"
#include "../stcm/mux_public.h"
#include "../midware/exflash/exflash.h"
#include "../../midware/cfg/cfg_api.h"
#include "../../midware/cfg/cfg_para.h"
#include "../log/log.h"

void ETH_status_handle(uint8_t * data, int len,int tcp_handle);
void ETH2_status_handle(uint8_t * data, int len,int tcp_handle);
extern char defalut_sms_phone_number[20];
extern char defalut_call_phone_number[20];
extern int SCM_START_FLAGE;
extern int lwip_connect_icc ;
extern int lwip_connect_ios ;
extern int lwip_connect_tcp1;
extern int lwip_connect_tcp2;
extern int eth_print_flage;
extern TT_MOUDLE_STATE_t ttMoudleState;
extern uint8_t APP_cmgs_flag;

extern uint8_t rcv_cmgs;
extern void rcv_cmgs_reset();
extern uint8_t scm_ota_start;
#endif /* APP_ETHERNET_ETH_PROTOCOL_H_ */
