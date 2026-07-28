#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

enum { HEAP_CAPACITY = 64 };
typedef struct { int data[HEAP_CAPACITY]; size_t size; } MinHeap;

static void swap(int *a, int *b)
{
    int t = *a; *a = *b; *b = t;
}

bool heap_push(MinHeap *heap, int value)
{
    if (heap->size == HEAP_CAPACITY) return false;
    size_t child = heap->size++;
    heap->data[child] = value;
    /* 上浮：新元素只可能破坏它与祖先之间的堆序。 */
    while (child > 0) {
        size_t parent = (child - 1) / 2;
        if (heap->data[parent] <= heap->data[child]) break;
        swap(&heap->data[parent], &heap->data[child]);
        child = parent;
    }
    return true;
}

bool heap_pop(MinHeap *heap, int *answer)
{
    if (heap->size == 0) return false;
    if (answer != NULL) *answer = heap->data[0];
    heap->data[0] = heap->data[--heap->size];
    size_t parent = 0;
    while (true) {
        size_t left = parent * 2 + 1;
        if (left >= heap->size) break;
        size_t right = left + 1;
        size_t smaller = right < heap->size
                      && heap->data[right] < heap->data[left] ? right : left;
        if (heap->data[parent] <= heap->data[smaller]) break;
        swap(&heap->data[parent], &heap->data[smaller]);
        parent = smaller;
    }
    return true;
}

int main(void)
{
    MinHeap heap = {{0}, 0};
    int values[] = {5, 2, 8, 1, 6};
    for (size_t i = 0; i < 5; ++i) heap_push(&heap, values[i]);
    int value;
    while (heap_pop(&heap, &value)) printf("%d ", value);
    putchar('\n');
    return 0;
}
