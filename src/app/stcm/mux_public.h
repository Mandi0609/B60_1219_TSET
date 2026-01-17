#ifndef MUX_PUBLIC_H_
#define MUX_PUBLIC_H_
#include "sbox_driver.h"

#define SCM_MAX_SIZE  1024 //4096//16384//8192//16384//1024 * 16// 定义队列的最大大小
typedef struct {
    uint8_t data[SCM_MAX_SIZE];
    volatile int front; // 队列头指针
    volatile int rear;  // 队列尾指针
    volatile int count; // 队列中元素数量
} ScmQueue;

void MuxMemCopy(char *pDest, char *pSour, unsigned long ulen);
void MuxMemSet(char *pDest, char val, unsigned long ulen);
void *MuxMalloc(unsigned long ulen);
void MuxFree(char *pStr);
int MuxStrStr(unsigned char *pStr1);
unsigned char ReceiverCheckFcs(unsigned char ucFcs, unsigned char len, unsigned char *p);
unsigned char SenderCreateFcs(unsigned char len, unsigned char *p);
char MuxStrncmp(char *pStr1, char *pStr2, unsigned short usLen);
char *MuxHex2Char(char *pString, unsigned short len);

void scm_initQueue(ScmQueue* queue);
void scm_enqueue(ScmQueue* queue, int item);  //入队
int scm_dequeue(ScmQueue* queue);  //出队

#endif /* MUX_PUBLIC_H_ */
