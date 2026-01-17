#ifndef GPS_MW_H_
#define GPS_MW_H_

#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include "global.h"

extern void gps_uart_init(void);
extern void GPS_UART_SEND(const char *buf, int len);

#endif /* GPS_MW_H_ */
