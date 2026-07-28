#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

static void swap(int *a, int *b)
{
    int temporary = *a;
    *a = *b;
    *b = temporary;
}

void bubble_sort(int values[], size_t length)
{
    for (size_t end = length; end > 1; --end) {
        bool swapped = false;
        /* 一轮结束后，当前最大元素被“冒泡”到 end - 1。 */
        for (size_t i = 1; i < end; ++i) {
            if (values[i - 1] > values[i]) {
                swap(&values[i - 1], &values[i]);
                swapped = true;
            }
        }
        if (!swapped) { /* 本轮无交换说明数组已有序。 */
            break;
        }
    }
}

void selection_sort(int values[], size_t length)
{
    for (size_t i = 0; i < length; ++i) {
        size_t minimum = i;
        for (size_t j = i + 1; j < length; ++j) {
            if (values[j] < values[minimum]) {
                minimum = j;
            }
        }
        swap(&values[i], &values[minimum]);
    }
}

void insertion_sort(int values[], size_t length)
{
    for (size_t i = 1; i < length; ++i) {
        int current = values[i];
        size_t position = i;
        /* [0, i) 已有序，把 current 向左插入合适位置。 */
        while (position > 0 && values[position - 1] > current) {
            values[position] = values[position - 1];
            --position;
        }
        values[position] = current;
    }
}

static void print_array(const int values[], size_t length)
{
    for (size_t i = 0; i < length; ++i) {
        printf("%d%c", values[i], i + 1 == length ? '\n' : ' ');
    }
}

int main(void)
{
    int a[] = {5, 1, 4, 2, 8};
    int b[] = {64, 25, 12, 22, 11};
    int c[] = {9, 5, 1, 4, 3};
    bubble_sort(a, 5);
    selection_sort(b, 5);
    insertion_sort(c, 5);
    print_array(a, 5);
    print_array(b, 5);
    print_array(c, 5);
    return 0;
}
