#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum { QUEUE_CAPACITY = 5 };

typedef struct {
    int data[QUEUE_CAPACITY];
    size_t front; /* 当前队首元素下标。 */
    size_t size;  /* 当前元素数，也用于区分空队列和满队列。 */
} CircularQueue;

void queue_init(CircularQueue *queue)
{
    queue->front = 0;
    queue->size = 0;
}

bool queue_enqueue(CircularQueue *queue, int value)
{
    if (queue->size == QUEUE_CAPACITY) {
        return false;
    }
    /*
     * front + size 是逻辑队尾的下一个空位；
     * 取模让下标到达数组末尾后回到 0。
     */
    size_t rear = (queue->front + queue->size) % QUEUE_CAPACITY;
    queue->data[rear] = value;
    ++queue->size;
    return true;
}

bool queue_dequeue(CircularQueue *queue, int *out)
{
    if (queue->size == 0) {
        return false;
    }
    if (out != NULL) {
        *out = queue->data[queue->front];
    }
    /* 不搬移其余元素，只把队首下标循环前进一格。 */
    queue->front = (queue->front + 1) % QUEUE_CAPACITY;
    --queue->size;
    return true;
}

bool queue_peek(const CircularQueue *queue, int *out)
{
    if (queue->size == 0 || out == NULL) {
        return false;
    }
    *out = queue->data[queue->front];
    return true;
}

int main(void)
{
    CircularQueue queue;
    queue_init(&queue);
    queue_enqueue(&queue, 10);
    queue_enqueue(&queue, 20);
    queue_enqueue(&queue, 30);

    int value;
    while (queue_dequeue(&queue, &value)) {
        printf("%d\n", value);
    }
    return EXIT_SUCCESS;
}
