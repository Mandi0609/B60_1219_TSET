#ifndef EXFLASH_H_
#define EXFLASH_H_

int SpiFlash_Init(void);
int read_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
int write_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
int clear_uds_workflash(unsigned int addr);
int SpiFlash_bankcheck(unsigned int SectorAddr);

int WriteIntWorkFlash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
int ReadIntWorkFlash(uint8_t* buf, unsigned int addr, unsigned int ReadNum);

int fat_write_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
extern int read_uds_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
extern int write_uds_workflash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
#endif
