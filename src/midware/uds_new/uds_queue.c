#include <stdio.h>
#include <stdlib.h>
#include "uds_queue.h"
#include "global.h"

//UdsQueue udsdataqueuq;

void uds_initQueue(UdsQueue* queue) {
    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
}

int uds_isFull(UdsQueue* queue) {
    return queue->count == MAX_SIZE; // 判断队列是否已满
}

int uds_isEmpty(UdsQueue* queue) {
    return queue->count == 0; // 判断队列是否为空
}

void uds_enqueue(UdsQueue* queue, int item) {
    if (uds_isFull(queue)) {
        Debug_Printf(PRINT_LEVEL_LOG,"queue is full\r\n",pcTaskGetName(NULL));
        return;
    }

    queue->data[queue->rear] = item;
    queue->rear = (queue->rear + 1) % MAX_SIZE; // 将尾指针后移一位，实现循环使用队列
    queue->count++;
}

int uds_dequeue(UdsQueue* queue) {
    if (uds_isEmpty(queue)) {
        Debug_Printf(PRINT_LEVEL_LOG,"queue is empty\r\n",pcTaskGetName(NULL));
        return -1;
    }

    int item = queue->data[queue->front];
    queue->front = (queue->front + 1) % MAX_SIZE; // 将头指针后移一位，实现循环使用队列
    queue->count--;
    return item;
}

int uds_main() {
    UdsQueue queue;
    uds_initQueue(&queue);

    // 模拟接收数据
    for (int i = 1; i <= 10; i++) {
        uds_enqueue(&queue, i); // 入队
    }

    // 处理数据
    while (!uds_isEmpty(&queue)) {
        int item = uds_dequeue(&queue); // 出队
        //printf("处理数据：%d\n", item);
    }

    return 0;
}
