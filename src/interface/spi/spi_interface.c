#include "sbox_driver.h"
#include "spi_interface.h"

#define SPI1_DEVICE    (Lpspi_Ip_DeviceAttributes_SpiExternalDevice_0_Instance_1)

void SPI_init_interface()
{
	Lpspi_Ip_Init(&Lpspi_Ip_PhyUnitConfig_SpiPhyUnit_0_Instance_1);
	/* 定义SPI帧大小为8Bytes */
//	Lpspi_Ip_UpdateFrameSize(&SPI1_DEVICE, 8U);
	/* 定义SPI为MSB模式 */
//	Lpspi_Ip_UpdateLsb(&SPI1_DEVICE, FALSE);
}
extern uint8_t g_sleep_flag;
SPI_STATUS SPI_sync_transmit_interface(uint8_t spi_id, uint8_t* tx_buf, uint8_t* rx_buf, uint32_t len, uint32_t timeout)
{
	Lpspi_Ip_StatusType ret;
	if(1 == g_sleep_flag)
	{
		return SPI_ERROR;
	}
	if(spi_id == SPI_MASTER_DEVICE)
	{
		ret = Lpspi_Ip_SyncTransmit(&SPI1_DEVICE, tx_buf, rx_buf, len, timeout);
		if(ret == LPSPI_IP_STATUS_SUCCESS)
		{
			return SPI_SEND_SUCCESS;
		}
		else
		{
			return SPI_ERROR;
		}
	}


	return SPI_ERROR;
}



