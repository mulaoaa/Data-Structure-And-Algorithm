#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static void merge(int values[], int buffer[], size_t left, size_t middle,
                  size_t right)
{
    size_t i = left;
    size_t j = middle;
    size_t output = left;
    while (i < middle && j < right) {
        buffer[output++] = values[i] <= values[j] ? values[i++] : values[j++];
    }
    while (i < middle) {
        buffer[output++] = values[i++];
    }
    while (j < right) {
        buffer[output++] = values[j++];
    }
    for (size_t k = left; k < right; ++k) {
        values[k] = buffer[k];
    }
}

static void merge_sort_range(int values[], int buffer[], size_t left,
                             size_t right)
{
    if (right - left <= 1) {
        return;
    }
    size_t middle = left + (right - left) / 2;
    merge_sort_range(values, buffer, left, middle);
    merge_sort_range(values, buffer, middle, right);
    merge(values, buffer, left, middle, right);
}

bool merge_sort(int values[], size_t length)
{
    int *buffer = malloc(length * sizeof *buffer);
    if (buffer == NULL && length > 0) {
        return false;
    }
    merge_sort_range(values, buffer, 0, length);
    free(buffer);
    return true;
}

static void swap(int *a, int *b)
{
    int temporary = *a;
    *a = *b;
    *b = temporary;
}

static void quick_sort_range(int values[], ptrdiff_t left, ptrdiff_t right)
{
    if (left >= right) {
        return;
    }
    int pivot = values[left + (right - left) / 2];
    ptrdiff_t i = left;
    ptrdiff_t j = right;
    while (i <= j) {
        while (values[i] < pivot) {
            ++i;
        }
        while (values[j] > pivot) {
            --j;
        }
        if (i <= j) {
            swap(&values[i++], &values[j--]);
        }
    }
    quick_sort_range(values, left, j);
    quick_sort_range(values, i, right);
}

void quick_sort(int values[], size_t length)
{
    if (length > 0) {
        quick_sort_range(values, 0, (ptrdiff_t)length - 1);
    }
}

int main(void)
{
    int a[] = {8, 3, 5, 4, 7, 6, 1, 2};
    int b[] = {10, 7, 8, 9, 1, 5};
    if (!merge_sort(a, 8)) {
        return EXIT_FAILURE;
    }
    quick_sort(b, 6);
    for (size_t i = 0; i < 8; ++i) {
        printf("%d%c", a[i], i == 7 ? '\n' : ' ');
    }
    for (size_t i = 0; i < 6; ++i) {
        printf("%d%c", b[i], i == 5 ? '\n' : ' ');
    }
    return EXIT_SUCCESS;
}
