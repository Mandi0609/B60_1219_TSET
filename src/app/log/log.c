#include "log.h"
#include "global.h"

#include "../midware/flash/flash.h"
#include "../midware/exflash/exflash.h"
#include "../midware/rtc/rtc.h"
#include "stdarg.h"
#include "semphr.h"
#include "../interface/gpio/gpio_interface.h"
extern void log_set_init_status(bool status);
extern bool log_get_init_status();
extern void close_fp();
extern xSemaphoreHandle LOG_WRITE_MUTEX;

#define DRIVE0 "0:"
__attribute__ ((section(".my_data")))char filename[] = "0:/testfat.txt";
//UINT write_len = 0;
//char  writefile[256] = "1234567890abcdefghijklmnopqrstuvwxyz\r\n";
//char  read_buf[256];

#define FILENUMMAX 200  //fat12最多512文件
#define FILENAMEMAX 20
#define FILE_SIG_MAX_SIZE (36864)  // 单文件最大字节
uint32_t file_remainder_size = FILE_SIG_MAX_SIZE;  //当前文件剩余字节
//char filenamelist[FILENUMMAX][FILENAMEMAX];
__attribute__ ((section(".my_data")))char filenamelist[205][18] = {0};
bool log_w_flag = true;
volatile bool log_init_flag = false;
__attribute__ ((section(".my_data")))FIL         fp;
__attribute__ ((section(".my_data")))UINT        bw;
__attribute__ ((section(".my_data")))UINT        br;
__attribute__ ((section(".my_data")))FATFS fs;
__attribute__ ((section(".my_data")))FRESULT res;
//MKFS_PARM PA = {FM_FAT,1,0,0,4096*4};
static uint8_t g_dataWrite[1024*4]={0};//Work area
//DWORD partitionList[] = {100, 0, 0, 0};
extern Param_Info PamBuffer;
#define FAT_FATSYSTEM_BASE (64*4096)
extern uint8_t gFlashFaild;
int log_print_flage = 0;
 /*****************************************************************************
 *Function   :       add_filelist
 *Description:       添加文件到列表，打印文件信息
 *****************************************************************************/
void add_filelist(char* filelist,unsigned int num,uint8_t print_flag ,uint8_t *err_check)
{
    FILINFO info;

    if(print_flag)
    {
    if(num > FILENUMMAX-1)
    {
        
        m_printf("filelist over flow number is %d,FILENUMMAX is %d\r\n",num,FILENUMMAX);
        return;
        }
    }
    strcpy(filenamelist[num],filelist);
    
    f_stat(filelist, &info);
    
    if((info.fsize > FILE_SIG_MAX_SIZE) || (info.fsize < 0))
    {
    	*err_check = 1;
    	m_printf("filenamelist size error %d:%8s size:%d \r\n",num, filelist,info.fsize);
    }
    uint32_t year,month,day;
    uint8_t hour,min,sec;
    year = ((info.fdate&0b1111111000000000) >> 9) + 1980;
    month = (info.fdate&0b111100000) >> 5;
    day = info.fdate&0b11111;
    
    hour = (info.ftime&0b1111100000000000) >> 11;
    min = (info.ftime&0b11111100000) >> 5;
    sec = (info.ftime&0b11111) << 1;
    
//    FILINFO temp_info;
//    if(f_stat(filenamelist, &temp_info) != FR_OK)
//    {
//        strcpy(filenamelist,filelist);
//    }
//    else 
//    {
//        if(info.fdate <= temp_info.fdate)
//        {
//            if(info.ftime <= temp_info.ftime)
//            {
//                strcpy(filenamelist,filelist);
//            }
//        }
//    }
    if(print_flag)
    {
    m_printf("filenamelist %d:%8s size:%d %d-%d-%d %d:%d:%d\r\n",num, filelist,info.fsize,year,month,day,hour,min,sec);
    }
}
static uint8_t filenum = 0;
uint8_t get_filenum(void)
{
	return filenum;
}
/*****************************************************************************
 *Function   :       scan_files
 *Description:       遍历目录
 *Notes      :
 * @return      
 *****************************************************************************/

/* Recursive scan of all items in the directory */
FRESULT scan_files (
    char* path,        /* Start node to be scanned (***also used as work area***) */
        uint8_t print_flag
)
{
    FRESULT res;
    DIR dir;
    UINT i;
    static FILINFO fno;
    char filepath[FILENAMEMAX];
    uint16_t scanfilenum = 0;

    uint8_t err_check = 0;
    res = f_opendir(&dir, path);                       /* Open the directory */
    if (res == FR_OK) {
        for (;;) {
            res = f_readdir(&dir, &fno);                   /* Read a directory item */
            if (res != FR_OK || fno.fname[0] == 0) break;  /* Break on error or end of dir */
            if (fno.fattrib & AM_DIR) {                    /* It is a directory */
                i = strlen(path);
                sprintf(&path[i], "/%s", fno.fname);
                res = scan_files(path,print_flag);                    /* Enter the directory */
                if (res != FR_OK) break;
                path[i] = 0;
            } else {                                       /* It is a file. */
                scanfilenum ++;
				memset(filepath,0,sizeof(filepath));
                sprintf(filepath,"%s%s",path, fno.fname);
                //Debug_Printf(PRINT_LEVEL_LOG,filepath);                
                add_filelist(filepath,scanfilenum,print_flag,&err_check);
                if(err_check == 1)
                {
                	break;
                }
            }
        }
        f_closedir(&dir);
    }

    if(strstr(filenamelist[1],"TXT") == NULL)
    {
        filenum = scanfilenum;
    }
    else
    {
    	err_check = 1;
    	m_printf("old log sys reinit\r\n");
    }

    if(err_check)
    {

    	return FR_INT_ERR;
    }
    else
    {

    	return res;
    }
}

/*****************************************************************************
 *Function   :       scan_filelist
 *Description:       遍历文件目录
 *Notes      :
 * @param[in] print_flag   1：打印目录内文件信息    0：不打印信息
 * @return      
 *****************************************************************************/

FRESULT fatfs_scan_filelist(uint8_t print_flag)
{
	xSemaphoreTakeRecursive(LOG_WRITE_MUTEX, portMAX_DELAY);
    FRESULT res;
    char buff[256];
    strcpy(buff, "0:/");
   // memset(filenamelist, 0, sizeof(filenamelist));
    res = scan_files(buff, print_flag);

    xSemaphoreGiveRecursive(LOG_WRITE_MUTEX);
    return res;
}


static const uint8_t fat_flash_error[32] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
FAT_CHECK_STATUS fat_check_region(uint32_t addr)//检查扇区最后32个字节是否被擦除且没有写入新数据
{
	uint8_t backup_buf[256];
	read_workflash(backup_buf,addr+3840,256);
	if(memcmp(&backup_buf[224],fat_flash_error,32) == 0)
	{
		return FAT_CHECK_ERROR;
	}

	read_workflash(backup_buf,addr+4096+3840,256);
	if(memcmp(&backup_buf[224],fat_flash_error,32) == 0)
	{
		return FAT_CHECK_ERROR;
	}

	read_workflash(backup_buf,addr+8192+3840,256);
	if(memcmp(&backup_buf[224],fat_flash_error,32) == 0)
	{
		return FAT_CHECK_ERROR;
	}
	return FAT_CHECK_OK;
}
void fat_sync_flash(uint32_t source, uint32_t destination)
{
	uint8_t *buf = NULL;
	for(int i = 0; i < 60; i++)
	{
	buf = pvPortMalloc(sizeof(uint8_t) * 4096);
		if(buf == NULL)
		{
			Debug_Printf(PRINT_LEVEL_LOG, "fat_sync_flash malloc failed\r\n");
			vTaskDelay(1000);
		}
		else
		{
			break;
		}
	}
	for(int i = 0; i < 3; i++)
	{
		for(int j = 0; j < 4; j++)
		{
			read_workflash(buf+1024*j,source+4096*i+1024*j,1024);
		}
		fat_write_workflash(buf,destination+4096*i,4096);
	}

	vPortFree(buf);
}
void fat_check_error()
{
	if(fat_check_region(FAT_BACKUP_BASE) == FAT_CHECK_ERROR)
	{
		if(fat_check_region(FAT_FATSYSTEM_BASE) == FAT_CHECK_ERROR)
		{
			Debug_Printf(PRINT_LEVEL_LOG,"log check error,reinit\r\n");
			fatfs_reinit();
			return ;
		}
		else
		{
			fat_sync_flash(FAT_FATSYSTEM_BASE, FAT_BACKUP_BASE);
			Debug_Printf(PRINT_LEVEL_LOG,"log system sync\r\n");
			return ;
		}
	}

	uint8_t backup_buf[256], fat_buf[256];
	uint8_t ret = 0;
	for(int i = 0; i < 48; i++)
	{
		read_workflash(backup_buf,FAT_BACKUP_BASE+256*i,256);
		read_workflash(fat_buf,FAT_FATSYSTEM_BASE+256*i,256);
		if(memcmp(backup_buf,fat_buf,256) != 0)
		{
			ret = 1;
			break;
		}
	}
	if(ret == 1)
	{
		Debug_Printf(PRINT_LEVEL_LOG,"log system check error, restore\r\n");
		if(fat_check_region(FAT_FATSYSTEM_BASE) == FAT_CHECK_OK)
		{
			fat_sync_flash(FAT_FATSYSTEM_BASE, FAT_BACKUP_BASE);
			Debug_Printf(PRINT_LEVEL_LOG,"log restore from system\r\n");
		}
		else
		{
			fat_sync_flash(FAT_BACKUP_BASE, FAT_FATSYSTEM_BASE);
			Debug_Printf(PRINT_LEVEL_LOG,"log restore from backup\r\n");
		}


	}
}
 /*****************************************************************************
 *Function   :       fatfs_init
 *Description:       文件系统初始化
 *****************************************************************************/
void fatfs_init()
{
	xSemaphoreTakeRecursive(LOG_WRITE_MUTEX, portMAX_DELAY);
    //res = f_fdisk(0, partitionList, g_dataWrite);
    //res = f_mkfs("0:", 0,  g_dataWrite, sizeof(g_dataWrite));
    res = f_mount(&fs, "0:", 1);
    Debug_Printf(PRINT_LEVEL_LOG,"f_mount res = %d \r\n", res);
    if(res != FR_OK)
    {
    	gFlashFaild++;
    }
    if(res == FR_NO_FILESYSTEM)
    {
        // 文件系统格式化
        res = f_mkfs("0:", 0,  g_dataWrite, sizeof(g_dataWrite));
        if(res != FR_OK)
        {
            Debug_Printf(PRINT_LEVEL_LOG,"f_mkfs res = %d \r\n", res);
            gFlashFaild++;
        }
        res = f_mount(&fs, "0:", 1);
        Debug_Printf(PRINT_LEVEL_LOG,"f_mount res = %d \r\n", res);
        if(res != FR_OK)
        {
        	gFlashFaild++;
        }
        fat_sync_flash(FAT_FATSYSTEM_BASE, FAT_BACKUP_BASE);
    }
    xSemaphoreGiveRecursive(LOG_WRITE_MUTEX);
//    res = f_open(&fp, filename, FA_READ|FA_WRITE|FA_CREATE_ALWAYS);
//    Debug_Printf(PRINT_LEVEL_LOG,"f_open     res = %d\r\n", res);
//    
//
////    Debug_Printf(PRINT_LEVEL_LOG,"inbuffer = %s", writefile);
//    
////    char outbuffer[256];
////    int len = ROUNDUP(strlen(writefile), 16);//加密必须为输入16字节，输出一个16字节。不足需补齐。
////    aes_128_exflash_encrypt_256Bytes((uint8_t*)writefile,(uint8_t*)outbuffer,len);
////    res = f_write(&fp, outbuffer, len, &bw);
//    
//    res = f_write(&fp, writefile, strlen(writefile), &bw);
//    //Debug_Printf(PRINT_LEVEL_LOG,"f_write    res = %d\r\n", res);
//    write_len += bw; 
//    res = f_write(&fp, writefile, strlen(writefile), &bw);
//    //Debug_Printf(PRINT_LEVEL_LOG,"f_write    res = %d\r\n", res);
//    write_len += bw; 
//    res = f_write(&fp, writefile, strlen(writefile), &bw);
//    //Debug_Printf(PRINT_LEVEL_LOG,"f_write    res = %d\r\n", res);
//    write_len += bw;
//    res = f_write(&fp, writefile, strlen(writefile), &bw);
//    //Debug_Printf(PRINT_LEVEL_LOG,"f_write    res = %d\r\n", res);
//    write_len += bw;
//    res = f_close(&fp);
//    
//    
//    TCHAR path[255];
//    
//    (void)sprintf(path, "%s%s", DRIVE0, "/test1.txt");
//    res = f_open(&fp, path, FA_READ|FA_WRITE|FA_CREATE_ALWAYS);
//    res = f_write(&fp, writefile, strlen(writefile), &bw);
//    res = f_close(&fp);
//
//    (void)sprintf(path, "%s%s", DRIVE0, "/test2.txt");
//    res = f_open(&fp, path, FA_READ|FA_WRITE|FA_CREATE_ALWAYS);
//    res = f_write(&fp, writefile, strlen(writefile), &bw);
//    res = f_close(&fp);
//    
//    res = f_open(&fp, filename, FA_READ|FA_OPEN_EXISTING);
//    Debug_Printf(PRINT_LEVEL_LOG,"f_open     res = %d\r\n", res);
//    
//    res = f_read(&fp, read_buf, write_len, &br);
//    Debug_Printf(PRINT_LEVEL_LOG,"f_read res = %d,br = %d,sizeof read_buf = %d\r\n", res, br, write_len);
//    Debug_Printf(PRINT_LEVEL_LOG,"read_buf = %s\r\n", read_buf);
////    aes_128_exflash_decrypt_256Bytes((uint8_t*)read_buf,(uint8_t*)outbuffer,write_len);
////    Debug_Printf(PRINT_LEVEL_LOG,"outbuffer = %s\r\n", outbuffer);
//    
//    res = f_close(&fp);    

    
    
//    res = f_open(&fp, filename, FA_READ|FA_WRITE|FA_CREATE_ALWAYS);
//    Debug_Printf(PRINT_LEVEL_LOG,"f_open     res = %d\r\n", res);
//    
//    char  writefile[100];    
//    sprintf(writefile,"%s%s",write_buf,"\r\n");
//    
//    res = f_write(&fp, writefile, strlen(writefile), &bw);
//    Debug_Printf(PRINT_LEVEL_LOG,"f_write    res = %d\r\n", res);
//    write_len += bw;
//    res = f_write(&fp, writefile, strlen(writefile), &bw);
//    Debug_Printf(PRINT_LEVEL_LOG,"f_write    res = %d\r\n", res);
//    write_len += bw;
//    res = f_write(&fp, writefile, strlen(writefile), &bw);
//    Debug_Printf(PRINT_LEVEL_LOG,"f_write    res = %d\r\n", res);
//    write_len += bw;
//
//    res = f_close(&fp);
//    Debug_Printf(PRINT_LEVEL_LOG,"f_close    res = %d\r\n", res);
//    
//    TCHAR path[255];
//    TCHAR canfilename[]={"/test1.txt"};
//    (void)sprintf(path, "%s%s", DRIVE0, canfilename);
//    
//    res = f_open(&fp, path, FA_READ|FA_WRITE|FA_CREATE_ALWAYS);
//    res = f_write(&fp, writefile, strlen(writefile), &bw);
//    res = f_close(&fp);
//
//    (void)sprintf(path, "%s%s", DRIVE0, "/test2.txt");
//    res = f_open(&fp, path, FA_READ|FA_WRITE|FA_CREATE_ALWAYS);
//    res = f_write(&fp, writefile, strlen(writefile), &bw);
//    res = f_close(&fp);
    
//    res = f_open(&fp, filename, FA_READ|FA_OPEN_EXISTING);
//    Debug_Printf(PRINT_LEVEL_LOG,"f_open     res = %d\r\n", res);
    
//    res = f_read(&fp, read_buf, sizeof(write_buf), &br);
//    Debug_Printf(PRINT_LEVEL_LOG,"f_read res = %d,br = %d,sizeof read_buf = %d\r\n", res, br, sizeof(write_buf));
//    Debug_Printf(PRINT_LEVEL_LOG,"read_buf = %s\r\n", read_buf);
}

 /*****************************************************************************
 *Function   :       log_del
 *Description:       日志删除
 *****************************************************************************/
uint16_t log_num=0;
void log_del()
{
    char temp[20];
    uint8_t num = 1;
    int reboot_num,count_num,temp_reboot,temp_num;
    strcpy(temp,filenamelist[1]);
    sscanf(filenamelist[1], "0:/%u.%u", &temp_reboot, &temp_num );
    for(int i = 1; i <= filenum; i++)
    {
        sscanf(filenamelist[i], "0:/%u.%u", &reboot_num, &count_num );
        if(reboot_num == temp_reboot)
        {
            if(count_num < temp_num)
            {
                strcpy(temp,filenamelist[i]);
                sscanf(temp, "0:/%u.%u", &temp_reboot, &temp_num );
                num = i;
            }
        }
        else if(reboot_num < temp_reboot)
        {
            strcpy(temp,filenamelist[i]);
            sscanf(temp, "0:/%u.%u", &temp_reboot, &temp_num );
            num = i;
        }
    }

    res = f_unlink(temp);
    m_printf("del file = %s  res = %d\r\n",temp,res);
    if(res == FR_OK)
    {
    	strcpy(filenamelist[num],filenamelist[filenum]);
    	memset(filenamelist[filenum],0,sizeof(filenamelist[filenum]));
        filenum--;
    }
    else
    {
    	char buff[256];
		strcpy(buff, "0:/");
		scan_files(buff, 0);
		gFlashFaild++;
    }


}
 /*****************************************************************************
 *Function   :       log_newfile
 *Description:       新建log文件
 *****************************************************************************/
void log_time_write()
{
    struct app_rtc_time tm;
	rtc_time_get(&tm);
	char log_time[21] = {0};
	sprintf(log_time, "%04d-%02d-%02d %02d:%02d:%02d",tm.tm_year, tm.tm_mon, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);
	res = f_write(&fp, log_time, sizeof(log_time), &bw);
	if(res != FR_OK)
	{
		gFlashFaild++;
	}
	file_remainder_size = FILE_SIG_MAX_SIZE - sizeof(log_time);
}
void log_newfile()
{
    if(filenum < FILENUMMAX - 1)
    {
        sprintf(filename,"%s/%08u.%03u", DRIVE0, (PamBuffer.sys_param.rebootcount - 1)%100000000, (log_num++)%1000);
        res = f_open(&fp, filename, FA_READ|FA_WRITE|FA_CREATE_ALWAYS);
        if(res == FR_OK)
        {
            filenum++;
            strcpy(filenamelist[filenum],filename);
            log_time_write();
        }
        else
        {
            gFlashFaild++;
        }

        m_printf("new file = %s, res = %d filenum = %d task = %s\r\n",filename,res,filenum,pcTaskGetName(NULL));
        //m_printf("fopen %d\r\n",fp.clust);
        //m_printf("new file %x %u %u %u %u %u %u %u %u %u %u %u %x\r\n",fp.obj.fs,fp.obj.id,fp.obj.attr,fp.obj.stat,fp.obj.sclust,fp.obj.objsize,fp.flag,fp.err,fp.fptr,fp.clust,fp.sect,fp.dir_sect,fp.dir_ptr);
    }
    else
    {
        log_del();
        //scan_filelist(0);
        log_newfile();
    }
}
/*****************************************************************************
 *Function   :       log_write
 *Description:       日志写入
 *Notes      :
 * @param[in] data   待写入的数据
 * @param[in] len    待写入数据长度
 * @return      
 *****************************************************************************/
void log_write(uint8_t* data, uint32_t len)
{
    uint32_t bw;
    struct app_rtc_time tm;
        char log_time[9] = {0};
        rtc_time_get(&tm);
        sprintf(log_time, "%02d:%02d:%02d",tm.tm_hour, tm.tm_min, tm.tm_sec);
    if((len + sizeof(log_time)) > FILE_SIG_MAX_SIZE)
    {
        //Debug_Printf(PRINT_LEVEL_LOG,"FAT12 size too long\r\n");
        return ;
    }
    if(file_remainder_size >= (len + sizeof(log_time)))
    {
    	res = f_write(&fp, log_time, sizeof(log_time), &bw);
        if(res != FR_OK)
        {
        	gFlashFaild++;
        }
        res = f_write(&fp, data, len, &bw);
        if(res != FR_OK)
        {
        	gFlashFaild++;
        }
        
        file_remainder_size = file_remainder_size - len - sizeof(log_time);
    }
    else
    {
        f_close(&fp);
        log_newfile();

        log_write(data,len);
    }


}

 /*****************************************************************************
 *Function   :       log_set_init_status
 *Description:       设置日志初始化状态
 *****************************************************************************/
void log_set_init_status(bool status)
{
    log_init_flag = status;
}
 /*****************************************************************************
 *Function   :       log_get_init_status
 *Description:       获取日志初始化 状态
 *****************************************************************************/
bool log_get_init_status()
{
    return log_init_flag;
}

/*****************************************************************************
 *Function   :       m_log
 *Description:       将字符串写入日志中
 *Notes      :      需要文件管理初始化完成后才能写入
 * @param[in]           格式化字符串输入，不超过350字节
 * @return      
 *****************************************************************************/
//extern uint8_t uart_out_data[350];

void m_log(void *fmt, ...)
{
    if(log_get_init_status() == false)
    {
      return;
    }
	if(memcmp(pcTaskGetName(NULL), "Tmr Svc",6) == 0)
	{
		m_printf("timer not allow log\r\n");
		return;
	}
    toggle_gpio_output(WDI_PORT,WDI_PIN);
    xSemaphoreTakeRecursive(LOG_WRITE_MUTEX, portMAX_DELAY);

    va_list arg;
	uint8_t *uart_out_data = NULL;
    uart_out_data = pvPortMalloc(sizeof(uint8_t) * 350);
    if(uart_out_data == NULL)
    {
    	const uint8_t cmd[] = "malloc failed\n";
    	log_write(cmd,strlen(cmd));
    	xSemaphoreGiveRecursive(LOG_WRITE_MUTEX);
//    	va_end(arg);
    	return;
    }
    memset((void*)uart_out_data,0,350);
    va_start(arg, fmt);
    vsprintf((char*)&uart_out_data[0], (char*)fmt, arg);
    
    log_write((uint8_t*)uart_out_data,strlen((char *)uart_out_data));
    if(log_print_flage)
    {
    	Debug_Printf(PRINT_LEVEL_LOG,"log:%s",(uint8_t*)uart_out_data);
    	Debug_Printf(PRINT_LEVEL_LOG,"logend\r\n");
    }
    vPortFree(uart_out_data);
    xSemaphoreGiveRecursive(LOG_WRITE_MUTEX);
    va_end(arg);

}

/*****************************************************************************
 *Function   :       log_init
 *Description:       日志管理初始化
 *****************************************************************************/
void log_init()
{
	fat_check_error();
	FRESULT res;
	res = fatfs_scan_filelist(0);
	if(res == FR_INT_ERR)
	{
		fatfs_reinit();
    fatfs_scan_filelist(0);
	}
    log_newfile();
    log_set_init_status(true);
}

 /*****************************************************************************
 *Function   :       log_close
 *Description:       日志管理关闭
 *****************************************************************************/
void log_close()
{
    f_close(&fp);
    log_set_init_status(false);
    vTaskDelay(100);
    fat_sync_flash(FAT_FATSYSTEM_BASE, FAT_BACKUP_BASE);
}

/*
 * 1 : ok
 * 0 : error
 */

//__attribute__ ((section(".my_heap")))FATFS fs_m;
uint8_t flash_check()
{
//	if(gFlashFaild == 1)
//	{
//		return 0;
//	}
//	else if(gFlashFaild == 255)
//	{
//		return 1;
//	}
//
//	if(log_get_init_status())
//	{
//		return 1;
//	}
	return gFlashFaild;

//	if(xSemaphoreTakeRecursive(LOG_WRITE_MUTEX, 100) == pdTRUE)
//	{
//	uint8_t ret = f_mount(&fs_m, "0:", 1);
//		xSemaphoreGiveRecursive(LOG_WRITE_MUTEX);
//	return ((ret != FR_NO_FILESYSTEM) ? 1 : 0);
//	}
//	else
//	{
//		return 0;
//	}
}

 /*****************************************************************************
 *Function   :       fatfs_reinit
 *Description:       日志系统重置
 *****************************************************************************/
uint8_t fatfs_reinit()
{
  log_init_flag = false;
	xSemaphoreTakeRecursive(LOG_WRITE_MUTEX, portMAX_DELAY);
    res = f_mkfs("0:", 0,  g_dataWrite, sizeof(g_dataWrite));
    if(res != FR_OK)
    {
    	gFlashFaild++;
    }
    res = f_mount(&fs, "0:", 1);
    Debug_Printf(PRINT_LEVEL_LOG,"f_mount res = %d \r\n", res);
    if(res != FR_OK)
    {
    	gFlashFaild++;
    }
    if(res == FR_NO_FILESYSTEM)
    {
        // 文件系统格式化
        res = f_mkfs("0:", 0,  g_dataWrite, sizeof(g_dataWrite));
        if(res != FR_OK)
        {
            Debug_Printf(PRINT_LEVEL_LOG,"f_mkfs res = %d \r\n", res);
            gFlashFaild++;
        }
        res = f_mount(&fs, "0:", 1);
        Debug_Printf(PRINT_LEVEL_LOG,"f_mount res = %d \r\n", res);
        if(res != FR_OK)
        {
        	gFlashFaild++;
        }
    }
    fat_sync_flash(FAT_FATSYSTEM_BASE, FAT_BACKUP_BASE);
    xSemaphoreGiveRecursive(LOG_WRITE_MUTEX);
    return res;
}
