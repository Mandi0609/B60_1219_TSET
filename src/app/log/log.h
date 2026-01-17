#ifndef LOG_MW_H_
#define LOG_MW_H_
#include "global.h"
#include "../midware/fatfs/ff.h"
void log_init(void);
void log_close(void);
void m_log(void *fmt, ...);
uint8_t fatfs_reinit();
void fatfs_init();
FRESULT fatfs_scan_filelist(uint8_t print_flag);
uint8_t get_filenum(void);
bool log_get_init_status();

typedef enum
{
	FAT_CHECK_OK,
	FAT_CHECK_ERROR,
}FAT_CHECK_STATUS;
#endif /* LOG_MW_H_ */
