#ifndef SCM_MW_H_
#define SCM_MW_H_

#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include "global.h"

extern void scm_uart_init(void);
uint8_t SCM_UART_SEND(const char *buf, int len);
void scm_uart_init_921600(void);

#endif /* SCM_MW_H_ */
