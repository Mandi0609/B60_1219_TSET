/*-----------------------------------------------------------------------*/
/* Low level disk I/O module SKELETON for FatFs     (C)ChaN, 2019        */
/*-----------------------------------------------------------------------*/
/* If a working storage control module is available, it should be        */
/* attached to the FatFs via a glue function rather than modifying it.   */
/* This is an example of glue functions to attach various exsisting      */
/* storage control modules to the FatFs module with a defined API.       */
/*-----------------------------------------------------------------------*/

#include "ff.h"			/* Obtains integer types */
#include "diskio.h"		/* Declarations of disk functions */
#include "global.h"
#include "../rtc/rtc.h"

/* Definitions of physical drive number for each drive */
#define DEV_SPIFLASH		0

/*-----------------------------------------------------------------------*/
/* Get Drive Status                                                      */
/*-----------------------------------------------------------------------*/

DSTATUS disk_status (
	BYTE pdrv		/* Physical drive nmuber to identify the drive */
)
{
	DSTATUS stat;
	switch (pdrv) {
	case DEV_SPIFLASH :
		stat = 0;
		return stat;
	}
	return STA_NOINIT;
}



/*-----------------------------------------------------------------------*/
/* Inidialize a Drive                                                    */
/*-----------------------------------------------------------------------*/

DSTATUS disk_initialize (
	BYTE pdrv				/* Physical drive nmuber to identify the drive */
)
{
	DSTATUS stat;
	switch (pdrv) {
	case DEV_SPIFLASH :
		stat = 0;
		return stat;
	}
	return STA_NOINIT;
}



/*-----------------------------------------------------------------------*/
/* Read Sector(s)                                                        */
/*-----------------------------------------------------------------------*/

DRESULT disk_read (
	BYTE pdrv,		/* Physical drive nmuber to identify the drive */
	BYTE *buff,		/* Data buffer to store read data */
	LBA_t sector,	/* Start sector in LBA */
	UINT count		/* Number of sectors to read */
)
{
	DRESULT res;
	switch (pdrv) {
	case DEV_SPIFLASH :
		res = spiflash_disk_read(buff, sector, count);
		return res;
	}
	return RES_PARERR;
}



/*-----------------------------------------------------------------------*/
/* Write Sector(s)                                                       */
/*-----------------------------------------------------------------------*/

#if FF_FS_READONLY == 0

DRESULT disk_write (
	BYTE pdrv,			/* Physical drive nmuber to identify the drive */
	const BYTE *buff,	/* Data to be written */
	LBA_t sector,		/* Start sector in LBA */
	UINT count			/* Number of sectors to write */
)
{
	DRESULT res;
	switch (pdrv) {
	case DEV_SPIFLASH :
            res = spiflash_disk_write(buff, sector, count);
            return res;
	}
	return RES_PARERR;
}

#endif


/*-----------------------------------------------------------------------*/
/* Miscellaneous Functions                                               */
/*-----------------------------------------------------------------------*/

DRESULT disk_ioctl (
	BYTE pdrv,		/* Physical drive nmuber (0..) */
	BYTE cmd,		/* Control code */
	void *buff		/* Buffer to send/receive control data */
)
{
	DRESULT res;
	switch (pdrv) {
	case DEV_SPIFLASH :
            switch(cmd)
            {
                case GET_SECTOR_COUNT:      // 多少个扇区
                    
                    *(DWORD*)buff = 8192/4;   // SPI_FLASH有32M字节，每个扇区有4096个字节，即有8192个扇区
                    break; 
                 
                case GET_SECTOR_SIZE:       // 每个扇区大小
                    *(WORD*)buff = 4096;    // 每个扇区有4096个字节
                    break;
                 
                case GET_BLOCK_SIZE:        // 块大小
                    *(DWORD*)buff = 1;      // 设置为1，表示每次擦除1个扇区
                    break;
            }
            res = RES_OK;
            return res;
	}

	return RES_PARERR;
}

DWORD get_fattime(void)
{

    struct app_rtc_time tm;
    rtc_time_get(&tm);
  return (DWORD)(tm.tm_year-60)<<25| //年

          (tm.tm_mon)<<21| //月

          tm.tm_mday<<16| //日

          tm.tm_hour<<11| //时

          tm.tm_min<<5| //分

          (tm.tm_sec/2); //秒
	return 0;

}
