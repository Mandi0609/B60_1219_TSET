/*
 * Copyright (c) INTEST. All rights reserved
 * You should have received a copy of the License along with this program.
 * If not, see <http://www.intest.cn>.
 */
#include "./flash.h"
#include "sbox_driver.h"
/*定义PamBuffer存储用户信息*/
__attribute__ ((section(".my_data")))Param_Info PamBuffer;

extern xSemaphoreHandle FLASH_WRITE_MUTEX;
/*读写exflash函数*/
extern int write_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
extern int read_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);

extern int WriteIntWorkFlash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
extern int ReadIntWorkFlash(uint8_t* buf, unsigned int addr, unsigned int ReadNum);
/*****************************************************************************
 *Function   :deafult_param_info
 *Description:初始化PamBuffer信息
 *****************************************************************************/
extern    int write_updateflash(uint8_t *pBuffer, unsigned int addr, unsigned int size);
extern int read_updateflash(uint8_t* pBuffer, unsigned int addr, unsigned int size);
void deafult_param_info(){
    PamBuffer.config_param.num_message=500;
    PamBuffer.config_param.val_message= PamBuffer.config_param.num_message;
    memcpy(PamBuffer.config_param.vin,"ABCDEFGH123456789",17);
}
// CRC-16多项式
#define POLY 0x8005

// 反转字节函数
uint8_t reverse8(uint8_t data) {
uint8_t i, temp = 0;
for (i = 0; i < 8; i++) {
temp |= ((data >> i) & 0x01) << (7 - i);
}
return temp;
}

// CRC-16校验函数
uint16_t crc16(uint8_t *addr, int num) {
uint8_t data;
uint16_t crc = 0x0000; // 初始值
int i;

for (; num > 0; num--) {
data = *addr++;
data = reverse8(data); // 字节反转
crc ^= (data << 8); // 与crc初始值高8位异或

for (i = 0; i < 8; i++) {
if (crc & 0x8000) {
crc = (crc << 1) ^ POLY; // 左移后与多项式异或
} else {
crc <<= 1; // 直接左移
}
}
}

crc = reverse8(crc >> 8) | (reverse8(crc & 0xFF) << 8); // 反转
return crc;
}

uint16_t checksum_cal(uint8_t *buf, uint32_t len)
{
	if(len < sizeof(uint32_t))
	{
		return 0;
	}
    return crc16(buf,len-sizeof(uint32_t));
}
void StayInBoot_read(STAY_IN_BOOT0_Info *data)
{
	ReadIntWorkFlash(data,STAY_IN_BOOT0_BASE,sizeof(STAY_IN_BOOT0_Info));
	uint32_t crc = checksum_cal(data,sizeof(STAY_IN_BOOT0_Info));
	if(data->CRC != crc)
	{
		data->info = 0;
	}
}
void StayInBoot_write(STAY_IN_BOOT0_Info *data)
{
//	write_workflash(data,STAY_IN_BOOT0_BASE,len);
	data->CRC = checksum_cal(data,sizeof(STAY_IN_BOOT0_Info));
	for(int i = 0; i < 100; i++)
	{
	Flash_SE(0x10000000);
	Flash_WriteBufferDirect(data, 0x10000000, sizeof(STAY_IN_BOOT0_Info));
		STAY_IN_BOOT0_Info temp = {0};
		StayInBoot_read(&temp);
		if(0 == memcmp(data,&temp,sizeof(STAY_IN_BOOT0_Info)))
		{
			return;
		}
	}
}
void Download_read(DOWNLOAD_Info *data)
{
	ReadIntWorkFlash(data,DOWNLOAD_BASE,sizeof(DOWNLOAD_Info));
	uint32_t crc = checksum_cal(data,sizeof(DOWNLOAD_Info));
		if(data->CRC != crc)
		{
			data->info = 0;
		}
}
void Download_write(DOWNLOAD_Info *data)
{
//	write_workflash(data,DOWNLOAD_BASE,len);
	data->CRC = checksum_cal(data,sizeof(DOWNLOAD_Info));
	for(int i = 0; i < 100; i++)
	{
	Flash_SE(0x10002000);
	Flash_WriteBufferDirect(data, 0x10002000, sizeof(DOWNLOAD_Info));
		DOWNLOAD_Info temp = {0};
		Download_read(&temp);
		if(0 == memcmp(data,&temp,sizeof(DOWNLOAD_Info)))
		{
			return;
		}
	}
}
void AutoPart_read(AUTO_PART_Info *data)
{
	ReadIntWorkFlash(data,AUTO_PART_BASE,sizeof(AUTO_PART_Info));
	uint32_t crc = checksum_cal(data,sizeof(AUTO_PART_Info));
		if(data->CRC != crc)
		{
			data->info = 0;
		}
}
void AutoPart_write(AUTO_PART_Info *data)
{
//	write_workflash(data,AUTO_PART_BASE,len);
	data->CRC = checksum_cal(data,sizeof(AUTO_PART_Info));
	for(int i = 0; i < 100; i++)
	{
	Flash_SE(0x10006000);
	Flash_WriteBufferDirect(data, 0x10006000, sizeof(AUTO_PART_Info));
		AUTO_PART_Info temp = {0};
		AutoPart_read(&temp);
		if(0 == memcmp(data,&temp,sizeof(AUTO_PART_Info)))
		{
			return;
		}
	}
}
void BackUp_read(BackUp_Info *data)
{
	ReadIntWorkFlash(data,BackUp_BASE,sizeof(BackUp_Info));
	uint32_t crc = checksum_cal(data,sizeof(BackUp_Info));
		if(data->CRC != crc)
		{
			data->info = 0;
		}
}
void BackUp_write(BackUp_Info *data)
{
//	write_workflash(data,EXIT_BOOT_BASE,len);
	data->CRC = checksum_cal(data,sizeof(BackUp_Info));
	for(int i = 0; i < 100; i++)
	{
	Flash_SE(0x10008000);
	Flash_WriteBufferDirect(data, 0x10008000, sizeof(BackUp_Info));
		BackUp_Info temp = {0};
		BackUp_read(&temp);
		if(0 == memcmp(data,&temp,sizeof(BackUp_Info)))
		{
			return;
		}
	}
}
void FIRST_read(FIRST_Info *data)
{
	ReadIntWorkFlash(data,FIRST_BASE,sizeof(FIRST_Info));
	uint32_t crc = checksum_cal(data,sizeof(FIRST_Info));
		if(data->CRC != crc)
		{
			data->info = 0;
		}
}
void FIRST_write(FIRST_Info *data)
{
//	write_workflash(data,EXIT_BOOT_BASE,len);
	data->CRC = checksum_cal(data,sizeof(FIRST_Info));
	for(int i = 0; i < 100; i++)
	{
	Flash_SE(0x10004000);
	Flash_WriteBufferDirect(data, 0x10004000, sizeof(FIRST_Info));
		FIRST_Info temp = {0};
		FIRST_read(&temp);
		if(0 == memcmp(data,&temp,sizeof(FIRST_Info)))
		{
			return;
		}
	}
}
int DTC_flash_read(uint8_t *data, uint32_t len)
{
	UDS_DTC_Info dtc;
//	ReadIntWorkFlash((uint8_t*)&dtc, UDS_DTC_FLASH_BASE, sizeof(UDS_DTC_Info));
	read_workflash((uint8_t*)&dtc, UDS_DTC_FLASH_BASE, sizeof(UDS_DTC_Info));
	uint32_t crc = checksum_cal((uint8_t*)&dtc,sizeof(UDS_DTC_Info));
	if(dtc.CRC != crc)
	{
		read_workflash((uint8_t*)&dtc, UDS_DTC_FLASH_BACKUP_BASE, sizeof(UDS_DTC_Info));
	}
	memcpy(data,dtc.buf,len);
	return 1;
}
int DTC_flash_write(uint8_t *data, uint32_t len)
{
	UDS_DTC_Info dtc;
	memcpy(dtc.buf,data,len);
	int ret = 0;
	dtc.CRC = checksum_cal((uint8_t*)&dtc,sizeof(UDS_DTC_Info));
	ret = write_workflash((uint8_t*)&dtc,UDS_DTC_FLASH_BASE,sizeof(UDS_DTC_Info));
//	Flash_SE(0x10012000);
//	Flash_WriteBufferDirect((uint8_t*)&dtc, 0x10012000, sizeof(UDS_DTC_Info));
	write_workflash((uint8_t*)&dtc,UDS_DTC_FLASH_BACKUP_BASE,sizeof(UDS_DTC_Info));

	if(-1 == ret)
	{
		return 0;
	}
	else
	{
		return 1;
	}
}
int CFG_flash_read(uint8_t *data, uint32_t len)
{
	CFG_PARA_Info temp;
	int ret = ReadIntWorkFlash(&temp,UDS_CFG_FLASH_BASE,sizeof(CFG_PARA_Info));
	uint32_t crc = checksum_cal((uint8_t*)&temp,sizeof(CFG_PARA_Info));
	if(temp.CRC != crc)
	{
		ret = ReadIntWorkFlash(&temp,UDS_CFG_FLASH_BACKUP_BASE,sizeof(CFG_PARA_Info));
	}
	memcpy(data,&temp,sizeof(CFG_PARA_Info));
	return ret;//0是ok，其余为错误
//	read_workflash(data, UDS_CFG_FLASH_BASE, len);
	//FLASH_READ(0x10012000, len, data);
}
int CFG_flash_write(CFG_PARA_Info *data, uint32_t len)
{
	int ret = 0;
	uint32_t crc = checksum_cal(data,sizeof(CFG_PARA_Info));
	data->CRC = crc;
//	ret = write_workflash(data,UDS_CFG_FLASH_BASE,len);
	Flash_SE(UDS_CFG_FLASH_BASE);
	Flash_WriteBufferDirect(data, UDS_CFG_FLASH_BASE, sizeof(CFG_PARA_Info));
	Flash_SE(UDS_CFG_FLASH_BACKUP_BASE);
	Flash_WriteBufferDirect(data, UDS_CFG_FLASH_BACKUP_BASE, sizeof(CFG_PARA_Info));

	if(-1 == ret)
	{
		return 0;
	}
	else
	{
		return 1;
	}
}
/*****************************************************************************
 *Function   :       write_updateflash
 *Description:       写入升级包
 *Notes      :
 * @param[in] pBuffer    写入数据buffer
 * @param[in] addr       写入地址
 * @param[in] size       写入大小
 * @return      
 *****************************************************************************/
extern int write_uds_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
int write_updateflash(uint8_t *pBuffer, unsigned int addr, unsigned int size)
{
    return !write_uds_workflash((uint8_t*)pBuffer,addr,size);
}
/*****************************************************************************
 *Function   :       read_updateflash
 *Description:       读取升级包
 *Notes      :
 * @param[out] pBuffer   读取数据buffer
 * @param[in] addr       读取地址
 * @param[in] size       读取大小
 * @return      
 *****************************************************************************/
extern int read_uds_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
int read_updateflash(uint8_t* pBuffer, unsigned int addr, unsigned int size)
{
    return read_uds_workflash((uint8_t*)pBuffer,addr, size);
    // return 1;
}
/*****************************************************************************
 *Function   :       isFlashBlockStartAddr
 *Description:       判断是否是块的首地址
 *Notes      :
 * @param[in] SectorAddr       flash地址
 * @return      
 *****************************************************************************/
int isFlashBlockStartAddr(unsigned int SectorAddr)//0x2000 挂的flash为8K一块
{
    if((SectorAddr)%(8*1024))
    {
      return 0;
    }
    else 
    {
      return 1;
    }
}

#define FLS_MASTER_ID                (0U)
#define FLS_W_MAX_LEN 	(128U)
#define FLS_R_MAX_LEN 	(256U)
extern C40_Ip_StatusType C40_Ip_Status ;
extern C40_Ip_VirtualSectorsType vSector ;
static unsigned char flash_buf_write[128 + 32];
int Flash_WriteBufferDirect(unsigned char *pBuffer, unsigned int WriteAddr, unsigned int WriteNum)
{
//    memcpy((void*)flash_buf_write,(void*)pBuffer,WriteNum);
//
//
//    C40_Ip_Status = C40_Ip_MainInterfaceWrite(WriteAddr,WriteNum,(const uint8 *)flash_buf_write,FLS_MASTER_ID);
//    	while(C40_IP_STATUS_SUCCESS != C40_Ip_Status);
//    	do
//    	{
//    		//TestDelay(50000);
//    		C40_Ip_Status = C40_Ip_MainInterfaceWriteStatus();
//    	}
//    	while (C40_IP_STATUS_BUSY == C40_Ip_Status);
//
//    return 1;

    unsigned int num;
    uint8_t ret;
    for(int i = 0;i*FLS_W_MAX_LEN < WriteNum;i++)
    {
    	num = (WriteNum-i*FLS_W_MAX_LEN) > FLS_W_MAX_LEN ? FLS_W_MAX_LEN : (WriteNum-i*FLS_W_MAX_LEN);
    	memset(flash_buf_write, 0, FLS_W_MAX_LEN);
    	memcpy((void*)flash_buf_write,(void*)pBuffer + (i * FLS_W_MAX_LEN), num);

    	ret = Flash_Write((const uint8 *)flash_buf_write, WriteAddr+i*128, FLS_W_MAX_LEN);
    	if(0 == ret)
    	{
    		return 0;
    	}
    }

    return 1;
}
int Flash_Write_OS(unsigned char *pBuffer, unsigned int WriteAddr, unsigned int WriteNum)
{
	BaseType_t ret = xSemaphoreTakeRecursive(FLASH_WRITE_MUTEX, portMAX_DELAY);
	if(ret == pdTRUE)
	{
		if(WriteNum > FLS_W_MAX_LEN)
		{
			m_printf("Flash_Write too long\r\n");
			xSemaphoreGiveRecursive(FLASH_WRITE_MUTEX);
			return 0;
		}
		//获取扇区地址
		vSector = C40_Ip_GetSectorNumberFromAddress(WriteAddr);
		/* Unlock sector */
		if (C40_IP_STATUS_SECTOR_PROTECTED == C40_Ip_GetLock(vSector))
		{
			C40_Ip_Status = C40_Ip_ClearLock(vSector, FLS_MASTER_ID);
			if(C40_IP_STATUS_SUCCESS != C40_Ip_Status)
			{
				m_printf("Flash_Write unlock failed\r\n");
				xSemaphoreGiveRecursive(FLASH_WRITE_MUTEX);
				return 0;
			}
		}
			portDISABLE_INTERRUPTS();
			C40_Ip_Status = C40_Ip_MainInterfaceWrite(WriteAddr,WriteNum,(const uint8 *)pBuffer,FLS_MASTER_ID);
			portENABLE_INTERRUPTS();
		//	while(C40_IP_STATUS_SUCCESS != C40_Ip_Status);

			do
			{
				C40_Ip_Status = C40_Ip_MainInterfaceWriteStatus();
				if(C40_Ip_Status != C40_IP_STATUS_SUCCESS)
				{
					vTaskDelay(1);
				}
			}
			while (C40_IP_STATUS_BUSY == C40_Ip_Status);
			xSemaphoreGiveRecursive(FLASH_WRITE_MUTEX);
				if(C40_IP_STATUS_SUCCESS == C40_Ip_Status)
				{
			return 1;
				}
				else
				{
					m_printf("w failed %d\r\n",C40_Ip_Status);
					return 0;
				}

	}
	else
	{
		m_printf("Flash_Write timeout\r\n");
			xSemaphoreGiveRecursive(FLASH_WRITE_MUTEX);
		return 0;
	}

}
int Flash_Write(unsigned char *pBuffer, unsigned int WriteAddr, unsigned int WriteNum)
{
//	for(int i = 0; i < 5; i++)
	{
		if(1 == Flash_Write_OS(pBuffer, WriteAddr, WriteNum))
		{
			return 1;
		}
	}
	return 0;
}
int FLASH_READ_OS(unsigned int addr, unsigned int len, unsigned char* rx_buf)
{
	BaseType_t ret = xSemaphoreTakeRecursive(FLASH_WRITE_MUTEX, portMAX_DELAY);
	if(ret == pdTRUE)
	{
		//获取扇区地址
		vSector = C40_Ip_GetSectorNumberFromAddress(addr);
		/* Unlock sector */
		if (C40_IP_STATUS_SECTOR_PROTECTED == C40_Ip_GetLock(vSector))
		{
			C40_Ip_Status = C40_Ip_ClearLock(vSector, FLS_MASTER_ID);
			if(C40_IP_STATUS_SUCCESS != C40_Ip_Status)
			{
				m_printf("Flash_read unlock failed\r\n");
				xSemaphoreGiveRecursive(FLASH_WRITE_MUTEX);
				return 0;
			}
		}
//读数据
		uint8_t buf[FLS_R_MAX_LEN];
		int num = 0;
		for(int i = 0; i*FLS_R_MAX_LEN < len; i++)
		{
			memset(buf, 0, FLS_R_MAX_LEN);
			C40_Ip_Status = C40_Ip_Read(addr+i*FLS_R_MAX_LEN, FLS_R_MAX_LEN, buf);
			if(C40_Ip_Status != C40_IP_STATUS_SUCCESS)
			{
				m_printf("Flash_read failed %d\r\n",C40_Ip_Status);
					xSemaphoreGiveRecursive(FLASH_WRITE_MUTEX);
					return 0;
			}
			num = (len-i*FLS_R_MAX_LEN) > FLS_R_MAX_LEN ? FLS_R_MAX_LEN : len-i*FLS_R_MAX_LEN;
			memcpy(rx_buf+i*FLS_R_MAX_LEN, buf, num);
		}
//	while(C40_IP_STATUS_SUCCESS != C40_Ip_Status);
		xSemaphoreGiveRecursive(FLASH_WRITE_MUTEX);
			return 1;
	}
	else
	{
		m_printf("Flash_read timeout\r\n");
			xSemaphoreGiveRecursive(FLASH_WRITE_MUTEX);
			return 0;
		}
}
int FLASH_READ(unsigned int addr, unsigned int len, unsigned char* rx_buf)
{
	for(int i = 0; i < 5; i++)
	{
		if(1 == FLASH_READ_OS(addr, len, rx_buf))
		{
		return 0;
		}
	}
	return 1;
}
int Flash_SE_OS(unsigned int SectorAddr)
{
	BaseType_t ret = xSemaphoreTakeRecursive(FLASH_WRITE_MUTEX, portMAX_DELAY);

	if(ret == pdTRUE)
	{
		//获取扇区地址
		vSector = C40_Ip_GetSectorNumberFromAddress(SectorAddr);
		/* Unlock sector */
		if (C40_IP_STATUS_SECTOR_PROTECTED == C40_Ip_GetLock(vSector))
		{
			C40_Ip_Status = C40_Ip_ClearLock(vSector, FLS_MASTER_ID);
			if(C40_IP_STATUS_SUCCESS != C40_Ip_Status)
			{
				m_printf("Flash_SE unlock failed\r\n");
				xSemaphoreGiveRecursive(FLASH_WRITE_MUTEX);
				return 0;
			}
		}
		portDISABLE_INTERRUPTS();
		C40_Ip_Status = C40_Ip_MainInterfaceSectorErase(vSector, FLS_MASTER_ID);
		portENABLE_INTERRUPTS();

		do
		{

			C40_Ip_Status = C40_Ip_MainInterfaceSectorEraseStatus();
			if(C40_Ip_Status != C40_IP_STATUS_SUCCESS)
			{
				vTaskDelay(1);
			}
		}
		while(C40_IP_STATUS_BUSY == C40_Ip_Status);



		if(C40_IP_STATUS_SUCCESS == C40_Ip_Status)
		{
		xSemaphoreGiveRecursive(FLASH_WRITE_MUTEX);
		return 1;
		}
		else
		{
		xSemaphoreGiveRecursive(FLASH_WRITE_MUTEX);
			return 0;
			}
	}
	else
	{
		m_printf("Flash_SE timeout\r\n");
		}
}
int Flash_SE(unsigned int SectorAddr)
{
	for(int i = 0; i < 5; i++)
	{
		if(1 == Flash_SE_OS(SectorAddr))
		{
			return 1;
		}
	}
	return 0;
}

int WriteIntWorkFlash(uint8_t* buf, unsigned int addr, unsigned int WriteNum)
{
	if(isFlashBlockStartAddr(addr))
	{
		if(Flash_SE(addr))
		{
			vTaskDelay(10UL);
		}
		else
		{
			return 0;
		}
	}

	return Flash_WriteBufferDirect(buf, addr, WriteNum);  //1 is ok
}

int ReadIntWorkFlash(uint8_t* buf, unsigned int addr, unsigned int ReadNum)
{
	return FLASH_READ(addr, ReadNum, buf);  //0 is ok
}


void boardreset_norflash_deinit(void){
}

void board_norflash_deinit(void){
    return;
}
void write_param()
{
	if(PamBuffer.reflash !=0x12345678)
	{
		Debug_Printf(PRINT_LEVEL_LOG,"PamBuffer not init return\r\n");
		return;
	}
	int crc = 0;
	crc = checksum_cal(&PamBuffer, sizeof(Param_Info));
	PamBuffer.CRC = crc;
	WriteIntWorkFlash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
	WriteIntWorkFlash((uint8_t*)&PamBuffer,PARAM_FLASH_BACKUP_BASE,sizeof(Param_Info));
	write_workflash((uint8_t*)&PamBuffer,PARAM_FLASH_BACKUP_EX_BASE,sizeof(Param_Info));
}
void read_param()
{
	ReadIntWorkFlash((uint8_t*)&PamBuffer,PARAM_FLASH_BACKUP_BASE,sizeof(Param_Info));
	int crc = 0;
	crc = checksum_cal(&PamBuffer, sizeof(Param_Info));
	if(PamBuffer.CRC != crc)
	{
		ReadIntWorkFlash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
		int crc = 0;
		crc = checksum_cal(&PamBuffer, sizeof(Param_Info));
		if(PamBuffer.CRC != crc)
		{
			read_workflash((uint8_t*)&PamBuffer,PARAM_FLASH_BACKUP_EX_BASE,sizeof(Param_Info));
		}
	}
}
/*****************************************************************************
 *Function   :       clearworkflash
 *Description:       清除workflash，初始化其参数   
 *****************************************************************************/
void clearworkflash(void)
{
    memset((void*)&PamBuffer,0,sizeof(Param_Info));
    PamBuffer.reflash = 0x12345678;
    PamBuffer.AppFileSize = 0xAF000;  //1024 * 700
    PamBuffer.BackUpValid = 0x00;
    PamBuffer.sys_param.bootparam = 0xAA55AA00;
    memset(PamBuffer.BootLastHash256, 0xAA, 32);
    memset(PamBuffer.BootHash256, 0xBB, 32);
    memset(PamBuffer.AppLastHash256, 0xCC, 32);
    memset(PamBuffer.AppHash256, 0xDD, 32);
	memset(PamBuffer.BtLastHash256, 0xEE, 32);
    memset(PamBuffer.BtHash256, 0xFF, 32);
	PamBuffer.BtFileSize = 0;
	PamBuffer.ScmFileSize = 0;
	PamBuffer.Btvalid = 0;
	PamBuffer.ScmValid = 0;
    PamBuffer.endflash = 0x87654321;
    PamBuffer.SinReg = 0;
    PamBuffer.Blacklist[0][0] = 5;//OTA bin size比较标杆，默认500KB
    Debug_Printf(PRINT_LEVEL_LOG," clearworkflash OK!\r\n");
    write_param();
}
/*****************************************************************************
 *Function   :       InitParamBuf
 *Description:       加载PamBuffer参数
 *****************************************************************************/
void InitParamBuf(void)
{ 
	read_param();
    if((PamBuffer.reflash !=0x12345678)&&(PamBuffer.endflash !=0x87654321))
    {
        Debug_Printf(PRINT_LEVEL_LOG,"clearworkflash(0x%x/0x%x)\n\r",PamBuffer.reflash,PamBuffer.endflash);
        clearworkflash();
        read_param();
    } 
    Debug_Printf(PRINT_LEVEL_LOG,"rebootcount=%u, param size = %d\r\n",PamBuffer.sys_param.rebootcount, sizeof(Param_Info));
    PamBuffer.sys_param.rebootcount ++;
    write_param();
}
