/*
 * SEMIDRIVE Copyright Statement
 * Copyright (c) SEMIDRIVE. All rights reserved
 *
 * This software and all rights therein are owned by SEMIDRIVE, and are
 * protected by copyright law and other relevant laws, regulations and
 * protection. Without SEMIDRIVE's prior written consent and/or related rights,
 * please do not use this software or any potion thereof in any form or by any
 * means. You may not reproduce, modify or distribute this software except in
 * compliance with the License. Unless required by applicable law or agreed to
 * in writing, software distributed under the License is distributed on
 * an "AS IS" basis, WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 *
 * You should have received a copy of the License along with this program.
 * If not, see <http://www.semidrive.com/licenses/>.
 */
#ifdef __cplusplus
extern "C" {
#endif

#include "sbox_driver.h"
#include "global.h"
#include "../midware/flash/flash.h"
#include "../interface/spi/spi_interface.h"
#include "exparam.h"

#include "semphr.h"

  
#define SLAVE_TEST_LEN 1024



__attribute__ ((section(".my_data")))static uint8_t m_rx_buf_u8[4096+32] __attribute__((__aligned__(32)));
__attribute__ ((section(".my_data")))static uint8_t m_tx_buf_u8[256+32] __attribute__((__aligned__(32)));


extern void sys_sleep_ms(uint32_t ms);

extern xSemaphoreHandle LOG_MUTEX;

int SpiFlash_WEN(void)
{
    m_tx_buf_u8[0] = 0x06;
    if(SPI_sync_transmit_interface(SPI_MASTER_DEVICE, m_tx_buf_u8, m_rx_buf_u8,1, 0xffff))
    {
        Debug_Printf(PRINT_LEVEL_LOG, "SpiFlash_WEN Failed.\r\n");
        return -1;
    }    

    return 0;
}

int SpiFlash_WDIS(void)
{
    m_tx_buf_u8[0] = 0x04;
    if(SPI_sync_transmit_interface(SPI_MASTER_DEVICE, m_tx_buf_u8, m_rx_buf_u8,1, 0xffff))
    {
        Debug_Printf(PRINT_LEVEL_LOG, "SpiFlash_WDIS Failed.\r\n");
        return -1;
    }    
    return 0;
}
extern uint8_t gFlashFaild;
int SpiFlash_WIP(void)
{
    uint8_t tx_buf_u8[2] = {0x05,0x00};
    uint8_t rx_buf_u8[2] = {0x00,0x01};
//    do{
//        sdrv_spi_sync_transmit(&g_master, tx_buf_u8, rx_buf_u8,2, 0xffff);
//    }while((rx_buf_u8[1]&0x1) == 1);
uint32_t cnt = 0;
    while((rx_buf_u8[1]&0x1)==1)
    {
    	SPI_sync_transmit_interface(SPI_MASTER_DEVICE, tx_buf_u8, rx_buf_u8,2, 0xffff);
    	if((rx_buf_u8[1]&0x1)==1)
    	{
    		vTaskDelay(1);
    		cnt++;
    	}
    	if(cnt > 2000)
    	{
    		Debug_Printf(PRINT_LEVEL_LOG, "SpiFlash_WIP Failed.\r\n");
    		gFlashFaild++;
    		return 0;
    	}
    }
    return 1;
}

//判断是否是块的首地址
int SpiFlash_bankcheck(unsigned int SectorAddr)//0x1000 flash为4K一块
{
    if((SectorAddr)%(4*1024))
    {
        return 0;
    }
    else 
    {
        return 1;
    }
}

int SpiFlash_erase(unsigned int SectorAddr)
{
    m_tx_buf_u8[0] = 0x21;//块擦除 4k一块
    m_tx_buf_u8[1] = (SectorAddr>>24)&0xff;//最高位
    m_tx_buf_u8[2] = (SectorAddr>>16)&0xff;
    m_tx_buf_u8[3] = (SectorAddr>>8)&0xff;
    m_tx_buf_u8[4] = (SectorAddr>>0)&0xff;
    
    if(SPI_sync_transmit_interface(SPI_MASTER_DEVICE, m_tx_buf_u8, m_rx_buf_u8,5, 0xffff))
    {
        Debug_Printf(PRINT_LEVEL_LOG, "SpiFlash_erase Failed.\r\n");
        return -1;
    } 
    return 0;
}

int SpiFlash_write(unsigned char *buffer, unsigned int Addr, unsigned int Num)
{
    m_tx_buf_u8[0] = 0x12;//  一次写256 Bytes
    m_tx_buf_u8[1] = (Addr>>24)&0xff;//最高位
    m_tx_buf_u8[2] = (Addr>>16)&0xff;
    m_tx_buf_u8[3] = (Addr>>8)&0xff;
    m_tx_buf_u8[4] = (Addr>>0)&0xff;
    
    memcpy((void*)(m_tx_buf_u8+5),(void*)buffer,Num);
    if(SPI_sync_transmit_interface(SPI_MASTER_DEVICE, m_tx_buf_u8, m_rx_buf_u8,5+Num, 0xffff))
    {
        m_printf("SpiFlash_write Failed.\r\n");   
        return -1;
    }   
    return 0;
}

int SpiFlash_read(unsigned char *buffer, unsigned int Addr, unsigned int Num)
{
    m_tx_buf_u8[0] = 0x13;
    m_tx_buf_u8[1] = (Addr>>24)&0xff;//最高位
    m_tx_buf_u8[2] = (Addr>>16)&0xff;
    m_tx_buf_u8[3] = (Addr>>8)&0xff;
    m_tx_buf_u8[4] = (Addr>>0)&0xff;
    
    if(SPI_sync_transmit_interface(SPI_MASTER_DEVICE, m_tx_buf_u8, m_rx_buf_u8,5+Num, 0xffff))
    {
        m_printf("SpiFlash_read Failed.\r\n");
        return -1;
    }    
    memcpy((void*)buffer,(void*)(m_rx_buf_u8+5),Num);
    
    return 0;
}

int spiflash_disk_read(unsigned char*buff, uint32_t sector, unsigned int count)
{
    xSemaphoreTakeRecursive(LOG_MUTEX, portMAX_DELAY);
    int ret = 1;
    unsigned int Addr = sector*4096;
    unsigned int Num = count*4096;

    for(int i=0;i<count;i++)
    {
        ret = SpiFlash_read(buff+4096*i, Addr+4096*i , Num);
    }
    xSemaphoreGiveRecursive(LOG_MUTEX);
    return ret;
}
int spiflash_disk_write(const unsigned char*buff, uint32_t sector, unsigned int count)
{
    xSemaphoreTakeRecursive(LOG_MUTEX, portMAX_DELAY);
    int ret = 1;
    unsigned int Addr = sector*4096;
    unsigned int Num = count*4096;

    for(int i=0;i<count;i++)
    {
        SpiFlash_WEN();
        ret = SpiFlash_erase(Addr+4096*i);
        SpiFlash_WIP();    
    }

    for(int i=0;i<Num/256;i++)
    {
        SpiFlash_WEN();
        ret = SpiFlash_write((unsigned char*)buff+256*i,Addr+256*i,256);
        SpiFlash_WIP();  
    }
    
    //sys_sleep_ms(100);
    xSemaphoreGiveRecursive(LOG_MUTEX);
    return ret;
}


void testspiflash()
{
    uint8_t readbuf[256];
    uint8_t writebuf[256];
    writebuf[0] = 0x11;
    writebuf[255] = 0x33;
    uint32_t Addr = 0x108000;
    
    SpiFlash_read(readbuf,Addr,256);

    SpiFlash_WEN();
    SpiFlash_erase(Addr);
    SpiFlash_WIP();
    
    //sys_sleep_ms(3000);
    SpiFlash_WEN();
    SpiFlash_write(writebuf,Addr,256);
    SpiFlash_WIP();
    
    SpiFlash_read(readbuf,Addr,256);
    
    Debug_Printf(PRINT_LEVEL_LOG, "readbuf[0]=%x,readbuf[255]=%x.\r\n",readbuf[0],readbuf[255]);        
    
//    res = spiflash_disk_read(g_dataWrite, 0x108, 1);
//    memset(g_dataWrite,0x55,4096);
//    res = spiflash_disk_write(g_dataWrite, 0x108, 1);
//    memset(g_dataWrite,0x00,4096);
//    res = spiflash_disk_read(g_dataWrite, 0x108, 1);
}


int SpiFlash_Init(void)
{

	SPI_init_interface();

	m_tx_buf_u8[0] = 0xB7;;
		if(SPI_sync_transmit_interface(SPI_MASTER_DEVICE, m_tx_buf_u8, m_rx_buf_u8, 1, 0xffff))
    {
        Debug_Printf(PRINT_LEVEL_LOG, "Spi cpu Async transmit Failed!.\r\n");
        return -1;
    }
    //testspiflash();
    //test_fatfs();
    return 0;
}

//执行写操作 sector: 2049  (Addr = Addr = sector*4096)   1-2048 sector建立了文件系统
__attribute__ ((section(".my_data")))static unsigned char param_buf[2048]__attribute__((aligned(32)));
int write_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum)
{
    xSemaphoreTakeRecursive(LOG_MUTEX, portMAX_DELAY);
    int ret = 1;
    unsigned int Addr = addr;
    unsigned int Num = ROUNDUP(WriteNum, 256);
    if(Num >2048)
        {
        	m_printf("write_workflash over,failed\r\n");
        	return -1;
        }
    memcpy((void*)param_buf,(void*)buf,Num);

    SpiFlash_WEN();
    ret = SpiFlash_erase(Addr);
    SpiFlash_WIP();    

    for(int i=0;i<Num/256;i++)
    {
        SpiFlash_WEN();
        ret = SpiFlash_write((unsigned char*)param_buf+256*i,Addr+256*i,256);
        SpiFlash_WIP();  
    }
    xSemaphoreGiveRecursive(LOG_MUTEX);
    return ret;
}

int read_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum)
{
    xSemaphoreTakeRecursive(LOG_MUTEX, portMAX_DELAY);
    int ret = 1;
    unsigned int Addr = addr;
    unsigned int Num = ROUNDUP(WriteNum, 256);

    if(Num >2048)
    {
    	m_printf("read_workflash over,failed\r\n");
    	return -1;
    }
    ret = SpiFlash_read(param_buf, Addr, Num);
    memcpy((void*)buf,(void*)param_buf,WriteNum);
    xSemaphoreGiveRecursive(LOG_MUTEX);
    return ret;
}
int fat_write_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum)
{
    xSemaphoreTakeRecursive(LOG_MUTEX, portMAX_DELAY);
    int ret = 1;
    unsigned int Addr = addr;
    unsigned int Num = ROUNDUP(WriteNum, 256);
//    memcpy((void*)param_buf,(void*)buf,Num);

    if(SpiFlash_bankcheck(Addr) == 1)
    {
		SpiFlash_WEN();
		ret = SpiFlash_erase(Addr);
		SpiFlash_WIP();
    }

    for(int i=0;i<Num/256;i++)
    {
        SpiFlash_WEN();
        ret = SpiFlash_write((unsigned char*)buf+256*i,Addr+256*i,256);
        SpiFlash_WIP();
    }
    xSemaphoreGiveRecursive(LOG_MUTEX);
    return ret;
}
//uds update use
__attribute__ ((section(".my_data")))static unsigned char param_uds_buf[1024]__attribute__((aligned(32)));
int write_uds_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum)
{
    xSemaphoreTakeRecursive(LOG_MUTEX, portMAX_DELAY);
    int ret = 0;
    int spi_ret = 0;
    unsigned int Addr = addr;
    unsigned int Num = ROUNDUP(WriteNum, 256);
    memcpy((void*)param_uds_buf,(void*)buf,Num);

    for(int i=0;i<Num/256;i++)
    {
        SpiFlash_WEN();
        spi_ret = SpiFlash_write((unsigned char*)param_uds_buf+256*i,Addr+256*i,256);
        if(-1 == ret)
        {
        	ret = -1;
        }
        SpiFlash_WIP();  
    }
    xSemaphoreGiveRecursive(LOG_MUTEX);
    return ret;
}

int read_uds_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum)
{
    xSemaphoreTakeRecursive(LOG_MUTEX, portMAX_DELAY);
    int ret = 1;
    unsigned int Addr = addr;
    unsigned int Num = ROUNDUP(WriteNum, 256);

    ret = SpiFlash_read(param_uds_buf, Addr, Num);
    memcpy((void*)buf,(void*)param_uds_buf,WriteNum);
    xSemaphoreGiveRecursive(LOG_MUTEX);
    return ret;
}

int clear_uds_workflash(unsigned int addr)
{
    xSemaphoreTakeRecursive(LOG_MUTEX, portMAX_DELAY);
    int ret = 1;
    SpiFlash_WEN();
    ret = SpiFlash_erase(addr);
    SpiFlash_WIP();
    xSemaphoreGiveRecursive(LOG_MUTEX);
    return ret;
}

int write_btflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum)
{
      xSemaphoreTakeRecursive(LOG_MUTEX, portMAX_DELAY);
      int ret = 1;
      
      SpiFlash_WEN();
      ret = SpiFlash_write((unsigned char*)buf,addr,WriteNum);
      SpiFlash_WIP();  
      xSemaphoreGiveRecursive(LOG_MUTEX);
    return ret;
}
