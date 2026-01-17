#ifndef _UDS_QUEUE_H_
#define _UDS_QUEUE_H_

#define MAX_SIZE (1024 + 128)// 定义队列的最大大小

typedef struct {
    uint8_t data[MAX_SIZE];
    int front; // 队列头指针
    int rear;  // 队列尾指针
    int count; // 队列中元素数量
} UdsQueue;

extern void uds_enqueue(UdsQueue* queue, int item);
extern int uds_dequeue(UdsQueue* queue);
extern void uds_initQueue(UdsQueue* queue);

#endif