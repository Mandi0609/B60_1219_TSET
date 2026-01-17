#ifndef SPI_INTERFACE_H_
#define SPI_INTERFACE_H_


#define SPI_MASTER_DEVICE     (1U)

typedef enum
{
	SPI_SEND_SUCCESS = 0,
	SPI_ERROR = 1,
}SPI_STATUS;
extern void SPI_init_interface();
extern SPI_STATUS SPI_sync_transmit_interface(uint8_t spi_id, uint8_t* tx_buf, uint8_t* rx_buf, uint32_t len, uint32_t timeout);


#endif
