#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* 题 1：归并过程中统计逆序对。 */
static size_t count_range(int values[], int buffer[], size_t left, size_t right)
{
    if (right - left <= 1) {
        return 0;
    }
    size_t middle = left + (right - left) / 2;
    size_t count = count_range(values, buffer, left, middle)
                 + count_range(values, buffer, middle, right);
    size_t i = left;
    size_t j = middle;
    size_t k = left;
    while (i < middle && j < right) {
        if (values[i] <= values[j]) {
            buffer[k++] = values[i++];
        } else {
            /*
             * 左半段已有序，values[i..middle) 全都大于 values[j]，
             * 因而一次增加 middle - i 个逆序对。
             */
            count += middle - i;
            buffer[k++] = values[j++];
        }
    }
    while (i < middle) buffer[k++] = values[i++];
    while (j < right) buffer[k++] = values[j++];
    for (k = left; k < right; ++k) values[k] = buffer[k];
    return count;
}

size_t count_inversions(int values[], size_t length)
{
    int *buffer = malloc(length * sizeof *buffer);
    if (buffer == NULL && length > 0) {
        return 0;
    }
    size_t result = count_range(values, buffer, 0, length);
    free(buffer);
    return result;
}

static void swap(int *a, int *b)
{
    int temporary = *a;
    *a = *b;
    *b = temporary;
}

/* 题 2：快速选择第 k 小元素，k 从 0 开始。 */
int quick_select(int values[], size_t length, size_t k)
{
    assert(k < length);
    size_t left = 0;
    size_t right = length - 1;
    while (left < right) {
        int pivot = values[right];
        size_t boundary = left;
        for (size_t i = left; i < right; ++i) {
            if (values[i] <= pivot) {
                swap(&values[i], &values[boundary++]);
            }
        }
        swap(&values[boundary], &values[right]);
        if (boundary == k) return values[boundary];
        if (boundary < k) left = boundary + 1;
        else right = boundary - 1;
    }
    return values[left];
}

/* 题 3：按区间起点排序后合并重叠区间。 */
typedef struct {
    int start;
    int end;
} Interval;

static int compare_intervals(const void *left, const void *right)
{
    const Interval *a = left;
    const Interval *b = right;
    return (a->start > b->start) - (a->start < b->start);
}

size_t merge_intervals(Interval intervals[], size_t length)
{
    if (length == 0) return 0;
    qsort(intervals, length, sizeof intervals[0], compare_intervals);
    size_t write = 1;
    for (size_t read = 1; read < length; ++read) {
        Interval *last = &intervals[write - 1];
        if (intervals[read].start <= last->end) {
            if (intervals[read].end > last->end) last->end = intervals[read].end;
        } else {
            intervals[write++] = intervals[read];
        }
    }
    return write;
}

int main(void)
{
    int inversions[] = {2, 4, 1, 3, 5};
    printf("逆序对：%zu\n", count_inversions(inversions, 5));
    int selection[] = {7, 10, 4, 3, 20, 15};
    printf("第 3 小：%d\n", quick_select(selection, 6, 2));
    Interval intervals[] = {{1, 3}, {2, 6}, {8, 10}, {9, 12}};
    size_t length = merge_intervals(intervals, 4);
    for (size_t i = 0; i < length; ++i) {
        printf("[%d, %d]%c", intervals[i].start, intervals[i].end,
               i + 1 == length ? '\n' : ' ');
    }
    return 0;
}
