#ifndef UART_INTERFACE_H_
#define UART_INTERFACE_H_
#include "Lpuart_Uart_Ip.h"
#define DBG_UART_LEN  (2048U)
#define TT_UART_LEN   (1024U)
#define BT_UART_LEN   (600U)
#define GPS_UART_LEN  (150U)

extern uint32_t rx_err[10];
extern uint8_t ble_uart_user_buffer[BT_UART_LEN];
extern uint32_t count_rx_tcp;

extern bool uart_txfifo_empty_interface(uint32_t uart_id);
extern Lpuart_Uart_Ip_StatusType uart_transmit_interface(uint8_t uart_id, uint8_t *data, uint32_t size, uint32_t Timeout);
extern void uart_receive_interface(uint8_t uart_id, uint8_t *data, uint32_t size);
extern void uart_init_interface(uint8_t uart_id);
extern void uart_set_baudrate_interface(uint8_t uart_id,uint32_t baud);
void uart_set_baudrate_interface(uint8_t uart_id,uint32_t baud);
void uart_abortrcv_interface(uint8_t uart_id);
void uart_error_event();
#endif /* UART_INTERFACE_H_ */
