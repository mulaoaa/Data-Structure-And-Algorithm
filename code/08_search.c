#include <stddef.h>
#include <stdio.h>

/* 无序数据通常使用顺序查找。找到时返回下标，否则返回 -1。 */
ptrdiff_t linear_search(const int values[], size_t length, int target)
{
    for (size_t i = 0; i < length; ++i) {
        if (values[i] == target) {
            return (ptrdiff_t)i;
        }
    }
    return -1;
}

/* 二分查找要求数组递增，搜索区间采用左闭右开 [left, right)。 */
ptrdiff_t binary_search(const int values[], size_t length, int target)
{
    size_t left = 0;
    size_t right = length;
    while (left < right) {
        /* 这种写法避免 left + right 发生无符号整数溢出。 */
        size_t middle = left + (right - left) / 2;
        if (values[middle] == target) {
            return (ptrdiff_t)middle;
        }
        if (values[middle] < target) {
            left = middle + 1; /* middle 已排除，新区间仍为左闭右开。 */
        } else {
            right = middle;
        }
    }
    return -1;
}

int main(void)
{
    int values[] = {2, 5, 8, 12, 16, 23, 38};
    size_t length = sizeof values / sizeof values[0];
    printf("顺序查找 12：%td\n", linear_search(values, length, 12));
    printf("二分查找 23：%td\n", binary_search(values, length, 23));
    return 0;
}
