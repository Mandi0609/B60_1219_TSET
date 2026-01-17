#include "global.h"
#include "mux.h"
#include "mux_public.h"
#include "stdlib.h"

extern int  at_log;
int buffererror  = 0;

/* FCS使用 */
static const unsigned char  crctable[256] = {    //reversed, 8-bit, poly=0x07
    0x00, 0x91, 0xE3, 0x72, 0x07, 0x96, 0xE4, 0x75,  0x0E, 0x9F, 0xED, 0x7C, 0x09, 0x98, 0xEA, 0x7B,
    0x1C, 0x8D, 0xFF, 0x6E, 0x1B, 0x8A, 0xF8, 0x69,  0x12, 0x83, 0xF1, 0x60, 0x15, 0x84, 0xF6, 0x67,
    0x38, 0xA9, 0xDB, 0x4A, 0x3F, 0xAE, 0xDC, 0x4D,  0x36, 0xA7, 0xD5, 0x44, 0x31, 0xA0, 0xD2, 0x43,
    0x24, 0xB5, 0xC7, 0x56, 0x23, 0xB2, 0xC0, 0x51,  0x2A, 0xBB, 0xC9, 0x58, 0x2D, 0xBC, 0xCE, 0x5F,

    0x70, 0xE1, 0x93, 0x02, 0x77, 0xE6, 0x94, 0x05,  0x7E, 0xEF, 0x9D, 0x0C, 0x79, 0xE8, 0x9A, 0x0B,
    0x6C, 0xFD, 0x8F, 0x1E, 0x6B, 0xFA, 0x88, 0x19,  0x62, 0xF3, 0x81, 0x10, 0x65, 0xF4, 0x86, 0x17,
    0x48, 0xD9, 0xAB, 0x3A, 0x4F, 0xDE, 0xAC, 0x3D,  0x46, 0xD7, 0xA5, 0x34, 0x41, 0xD0, 0xA2, 0x33,
    0x54, 0xC5, 0xB7, 0x26, 0x53, 0xC2, 0xB0, 0x21,  0x5A, 0xCB, 0xB9, 0x28, 0x5D, 0xCC, 0xBE, 0x2F,

    0xE0, 0x71, 0x03, 0x92, 0xE7, 0x76, 0x04, 0x95,  0xEE, 0x7F, 0x0D, 0x9C, 0xE9, 0x78, 0x0A, 0x9B,
    0xFC, 0x6D, 0x1F, 0x8E, 0xFB, 0x6A, 0x18, 0x89,  0xF2, 0x63, 0x11, 0x80, 0xF5, 0x64, 0x16, 0x87,
    0xD8, 0x49, 0x3B, 0xAA, 0xDF, 0x4E, 0x3C, 0xAD,  0xD6, 0x47, 0x35, 0xA4, 0xD1, 0x40, 0x32, 0xA3,
    0xC4, 0x55, 0x27, 0xB6, 0xC3, 0x52, 0x20, 0xB1,  0xCA, 0x5B, 0x29, 0xB8, 0xCD, 0x5C, 0x2E, 0xBF,

    0x90, 0x01, 0x73, 0xE2, 0x97, 0x06, 0x74, 0xE5,  0x9E, 0x0F, 0x7D, 0xEC, 0x99, 0x08, 0x7A, 0xEB,
    0x8C, 0x1D, 0x6F, 0xFE, 0x8B, 0x1A, 0x68, 0xF9,  0x82, 0x13, 0x61, 0xF0, 0x85, 0x14, 0x66, 0xF7,
    0xA8, 0x39, 0x4B, 0xDA, 0xAF, 0x3E, 0x4C, 0xDD,  0xA6, 0x37, 0x45, 0xD4, 0xA1, 0x30, 0x42, 0xD3,
    0xB4, 0x25, 0x57, 0xC6, 0xB3, 0x22, 0x50, 0xC1,  0xBA, 0x2B, 0x59, 0xC8, 0xBD, 0x2C, 0x5E, 0xCF
};

/*******************************************
* 函数功能：内存拷贝
*******************************************/
void MuxMemCopy(char *pDest, char *pSour, unsigned long ulen)
{
    memcpy(pDest, pSour, ulen);
}

/*******************************************
* 函数功能；使用相同内容进行指定内存的设置
*******************************************/
void MuxMemSet(char *pDest, char val, unsigned long ulen)
{
    if(NULL == pDest)
    {
    	// 输出调试信息
        Debug_Printf(PRINT_LEVEL_LOG, "Memory Set Error\r\n");
    }

    memset(pDest, val, ulen);
}

//#define MALLOC_SWITCH
/*******************************************
* 函数功能：依据参数给定值进行内存分配
* 函数参数：ulen-输入参数，指定需要分配的内存空间
* 返回值：  指向分配内存空间的指针
*******************************************/
void *MuxMalloc(unsigned long ulen)
{
    void *pTmp;

#ifdef MALLOC_SWITCH
    pTmp = malloc(ulen);
#else
    pTmp = pvPortMalloc(ulen);
#endif
    if(NULL == pTmp)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "Memory malloc Error\r\n");
    }

    memset(pTmp, 0, ulen);

    return pTmp;
}


/*******************************************
* 函数功能：释放Mux分配的内存空间
* 函数参数：指向内存空间
* 返回值：
*******************************************/
void MuxFree(char *pStr)
{
    if(NULL != pStr)
    {
#ifdef MALLOC_SWITCH
        free(pStr);
#else
        vPortFree(pStr);
#endif
    }
}

/*******************************************
* 函数功能：搜索字符串pStr2在字符串pStr1中第一次出现的位置
*******************************************/
int MuxStrStr(unsigned char *pStr1)
{
    if(NULL == pStr1)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "String search Error\r\n");
    }

	// 跳过字符串首的0xF9
    for(;;)
    {
        if(0xF9 == *pStr1)
        {
            pStr1++;
        }
        else
        {
            break;
        }
    }
    
    for(int i = 0; i < 256; i++)
    {
        if(0xF9 == *pStr1)    
          return i + 1;
        else pStr1++;
    }
    return 0;
}

/*******************************************
* 函数功能：检验校验位
* 函数参数：ucFcs，校验和值；
*	    len，需进行校验的字节长度；
*	    p，执行数据
* 返回值：  MUX_TRUE，校验正确
* 	    MUX_FALSE，校验错误
*******************************************/
unsigned char ReceiverCheckFcs(unsigned char ucFcs, unsigned char len, unsigned char *p)
{
#ifndef _MUX_FCS_CHECK_OFF
    /* Init */
    unsigned char ucCalFcs=0xFF;

    Debug_Printf(PRINT_LEVEL_LOG, "Function ReceiverCheckFcs\r\n");

    /* len is the number of bytes in the message, p points to message */
    while (len--)
    {
        ucCalFcs = crctable[ucCalFcs^*p++];
    }

    /* Ones complement */
    ucCalFcs = crctable[ucCalFcs^ucFcs];

    /* 0xCF is the reversed order of 11110011. */
    if (ucCalFcs == 0xCF)
    {
        return (MUX_TRUE); /* FCS is OK */
    }
    else
    {
        return (MUX_FALSE);/* FCS is not OK */
    }
#else
    return (MUX_TRUE); /* FCS is OK */
#endif
}


/*******************************************
* 函数功能：创建信息验证信息，校验？
*******************************************/
unsigned char SenderCreateFcs(unsigned char len, unsigned char *p)
{
    /* Init */
    unsigned char ucCalFcs=0xFF;

    Debug_Printf(PRINT_LEVEL_DEBUG, "Function SenderCreateFcs\r\n");

    /* len is the number of bytes in the message, p points to message */
    while (len--)
    {
        ucCalFcs = crctable[ucCalFcs^*p++];
    }
    /* Ones complement */
    ucCalFcs = 0xFF - ucCalFcs;

    return (ucCalFcs);
}

/*******************************************
* 函数功能：比较两字符串前usLen个字符的内容
* 函数参数：pStr1,pStr2-分别指向进行比较的两个字符串
* 返回值：若两字符串的前usLen个字符相同，返回值为0；否则，如果出现pStr1[n]
*         与pStr2[n]不等，则返回（pStr1[n]-pStr2[n]）
*******************************************/
char MuxStrncmp(char *pStr1, char *pStr2, unsigned short usLen)
{
    if((NULL == pStr1) || (NULL == pStr2))
    {
        Debug_Printf(PRINT_LEVEL_LOG, "String Strncmp Error\r\n");
    }
    return strncmp(pStr1, pStr2, usLen);
}

/*******************************************
* 函数功能：将pString中存放的16进制数组数据转化成为字符串
* 函数参数：pString-16进制数据；
*           len-数组长度；
* 返回值：      指向转换结果的字符串。
*******************************************/
char *MuxHex2Char(char *pString, unsigned short len)
{
    char *pTmpData = NULL;
    unsigned short i = 0;
    char cHex = 0;

	// 如果是空串，直接返回
    if (NULL == pString)
    {
        return NULL;
    }
	// 分配内存空间
    pTmpData = (char *)MuxMalloc(len * 2 + 1);
    for (i = 0; i < len * 2; i++)
    {
        if (i % 2 == 0)
        {
        	// 提取高位部分
            cHex = (pString[i / 2] & 0xF0) >> 4;
            cHex = cHex & 0x0F;
        }
        else
        {
        	// 提取低位部分
            cHex = pString[i / 2] & 0x0F;
        }

		// 将0-9转化为字符‘0’-‘9’
        if (cHex <= 0x09)
        {
            cHex = cHex + 0x30;
        }
		// 将A-F转化为字符‘A’-‘F’
        else if ((cHex <= 0x0F) && (cHex >= 0x0A))
        {
            cHex = cHex + 0x37;
        }

        pTmpData[i] = cHex;
    	
    }

    return pTmpData;
}


//建循环数组
__attribute__ ((section(".my_data")))ScmQueue scmdataqueuq;
void scm_initQueue(ScmQueue* queue) {
    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
}

int scm_isFull(ScmQueue* queue) {
    return queue->count == SCM_MAX_SIZE; // 判断队列是否已满
}

int scm_isEmpty(ScmQueue* queue) {
    return queue->count == 0; // 判断队列是否为空
}

extern uint32_t scm_enqueue_cunt;
extern uint32_t scm_enqueue_cunt2;
//入队
void scm_enqueue(ScmQueue* queue, int item) {
    if (scm_isFull(queue)) {
    	if(at_log==1){
        //Debug_Printf(PRINT_LEVEL_LOG,"scm queue is full\r\n",pcTaskGetName(NULL));
    	}
    	scm_enqueue_cunt2++;
        return;
    }

    queue->data[queue->rear] = item;
    queue->rear = (queue->rear + 1) % SCM_MAX_SIZE; // 将尾指针后移一位，实现循环使用队列
    queue->count++;
    scm_enqueue_cunt++;
}

//出队
int scm_dequeue(ScmQueue* queue) {
    if (scm_isEmpty(queue)) {
    	if(at_log==1){
//        Debug_Printf(PRINT_LEVEL_LOG,"scm queue is empty\r\n",pcTaskGetName(NULL));
    	}
    	if(queue->front != queue->rear)
		{
        	buffererror++;
			queue->front = queue->rear;
		}
        return 0;
    }

    int item = queue->data[queue->front];
    queue->front = (queue->front + 1) % SCM_MAX_SIZE; // 将头指针后移一位，实现循环使用队列
    queue->count--;
    return item;
}
