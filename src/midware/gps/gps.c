#include "./gps.h"
#include "../interface/uart/uart_interface.h"


__attribute__ ((section(".my_data1")))static uint8_t recvPipe[150];
static uint8_t recvPtr = 0;
extern xQueueHandle GPSCmdQueue;
__attribute__ ((section(".my_data1"))) uint8_t gps_uart_user_buffer[GPS_UART_LEN];
//uint8_t gps_uart_user_buffer[100];



/* Asynchronously receive callback function. */
void gps_uart_rx_callback(uint8_t rx_data)
{
    uint8_t tempchar;
    static uint8_t lastchar;

        tempchar = rx_data;

        if(recvPtr>=150) {recvPtr = 0;}
        recvPipe[recvPtr++] = tempchar;
        //Debug_Printf(PRINT_LEVEL_LOG,"%s",tempchar);
        if(lastchar == '\r' && tempchar == '\n')
        {
            recvPipe[recvPtr++] = 0;
            recvPtr = 0;
            xQueueSendFromISR(GPSCmdQueue, recvPipe, 0);
        }
        lastchar = tempchar;

        return;

    
    return;
}

void GPS_UART_SEND(const char *buf, int len)
{
	while (uart_txfifo_empty_interface(GPS_UART) != true) {};
	uart_transmit_interface(GPS_UART, buf, len, 1000000);
}

void gps_uart_init(void)
{
	uart_init_interface(GPS_UART);
}
