#include <stddef.h>
#include <stdio.h>

static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

static void min_sift_down(int heap[], size_t size, size_t parent)
{
    while (parent * 2 + 1 < size) {
        size_t child = parent * 2 + 1;
        if (child + 1 < size && heap[child + 1] < heap[child]) ++child;
        if (heap[parent] <= heap[child]) break;
        swap(&heap[parent], &heap[child]);
        parent = child;
    }
}

static void min_sift_up(int heap[], size_t child)
{
    while (child > 0) {
        size_t parent = (child - 1) / 2;
        if (heap[parent] <= heap[child]) break;
        swap(&heap[parent], &heap[child]);
        child = parent;
    }
}

/* 题 1：用大小为 k 的最小堆维护目前最大的 k 个数。 */
int kth_largest(const int values[], size_t length, size_t k)
{
    if (k == 0 || k > length || k > 128) return 0;
    int heap[128];
    size_t size = 0;
    for (size_t i = 0; i < length; ++i) {
        if (size < k) {
            heap[size] = values[i];
            min_sift_up(heap, size++);
        } else if (values[i] > heap[0]) {
            heap[0] = values[i];
            min_sift_down(heap, size, 0);
        }
    }
    return heap[0];
}

typedef struct { const int *values; size_t length; size_t index; } Stream;
typedef struct { int value; size_t stream; } Item;

static void item_sift_down(Item heap[], size_t size, size_t parent)
{
    while (parent * 2 + 1 < size) {
        size_t child = parent * 2 + 1;
        if (child + 1 < size && heap[child + 1].value < heap[child].value) ++child;
        if (heap[parent].value <= heap[child].value) break;
        Item t = heap[parent]; heap[parent] = heap[child]; heap[child] = t;
        parent = child;
    }
}

/* 题 2：最小堆合并多个有序序列。 */
size_t merge_sorted_streams(Stream streams[], size_t count, int output[])
{
    Item heap[32];
    size_t size = 0, written = 0;
    if (count > 32) return 0;
    for (size_t i = 0; i < count; ++i) {
        if (streams[i].length > 0)
            heap[size++] = (Item){streams[i].values[0], i};
    }
    /* 自底向上建堆。 */
    for (size_t i = size / 2; i > 0; --i) item_sift_down(heap, size, i - 1);
    while (size > 0) {
        Item minimum = heap[0];
        output[written++] = minimum.value;
        Stream *stream = &streams[minimum.stream];
        ++stream->index;
        if (stream->index < stream->length)
            heap[0].value = stream->values[stream->index];
        else heap[0] = heap[--size];
        item_sift_down(heap, size, 0);
    }
    return written;
}

/* 题 3：最大堆原地堆排序。 */
static void max_sift_down(int values[], size_t size, size_t parent)
{
    while (parent * 2 + 1 < size) {
        size_t child = parent * 2 + 1;
        if (child + 1 < size && values[child + 1] > values[child]) ++child;
        if (values[parent] >= values[child]) break;
        swap(&values[parent], &values[child]);
        parent = child;
    }
}

void heap_sort(int values[], size_t length)
{
    for (size_t i = length / 2; i > 0; --i) max_sift_down(values, length, i - 1);
    for (size_t end = length; end > 1; --end) {
        swap(&values[0], &values[end - 1]);
        max_sift_down(values, end - 1, 0);
    }
}

int main(void)
{
    int a[] = {3, 2, 1, 5, 6, 4};
    printf("第 2 大：%d\n", kth_largest(a, 6, 2));
    int x[] = {1, 4, 7}, y[] = {2, 5}, z[] = {3, 6, 8};
    Stream streams[] = {{x, 3, 0}, {y, 2, 0}, {z, 3, 0}};
    int merged[8];
    size_t n = merge_sorted_streams(streams, 3, merged);
    heap_sort(a, 6);
    printf("合并数量：%zu；排序末项：%d\n", n, a[5]);
    return 0;
}
