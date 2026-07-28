#include <assert.h>
#include <stddef.h>
#include <stdio.h>

/* 题 1：寻找第一个大于等于 target 的位置（lower_bound）。 */
size_t lower_bound(const int values[], size_t length, int target)
{
    size_t left = 0;
    size_t right = length;
    while (left < right) {
        size_t middle = left + (right - left) / 2;
        /*
         * values[middle] 已满足条件时，答案可能是 middle 或更靠左；
         * 否则答案一定在 middle 右侧。
         */
        if (values[middle] >= target) {
            right = middle;
        } else {
            left = middle + 1;
        }
    }
    return left; /* 无满足元素时自然返回 length。 */
}

/* 题 2：在旋转递增数组中查找目标，元素互不相同。 */
ptrdiff_t search_rotated(const int values[], size_t length, int target)
{
    size_t left = 0;
    size_t right = length;
    while (left < right) {
        size_t middle = left + (right - left) / 2;
        if (values[middle] == target) {
            return (ptrdiff_t)middle;
        }

        /* 每轮至少有一半区间仍然有序，据此判断目标在哪一侧。 */
        if (values[left] <= values[middle]) {
            if (values[left] <= target && target < values[middle]) {
                right = middle;
            } else {
                left = middle + 1;
            }
        } else {
            if (values[middle] < target && target <= values[right - 1]) {
                left = middle + 1;
            } else {
                right = middle;
            }
        }
    }
    return -1;
}

/* 题 3：求整数平方根的向下取整，不使用浮点数。 */
unsigned integer_square_root(unsigned value)
{
    unsigned left = 0;
    unsigned right = value;
    unsigned answer = 0;
    while (left <= right) {
        unsigned middle = left + (right - left) / 2;
        /*
         * 用 middle <= value / middle 代替 middle * middle <= value，
         * 防止乘法溢出；middle == 0 必须单独处理除零问题。
         */
        if (middle == 0 || middle <= value / middle) {
            answer = middle;
            left = middle + 1;
        } else {
            right = middle - 1;
        }
    }
    return answer;
}

int main(void)
{
    int sorted[] = {1, 2, 2, 2, 5, 8};
    assert(lower_bound(sorted, 6, 2) == 1);
    printf("第一个 >= 3 的位置：%zu\n", lower_bound(sorted, 6, 3));

    int rotated[] = {4, 5, 6, 7, 0, 1, 2};
    printf("旋转数组中 0 的位置：%td\n", search_rotated(rotated, 7, 0));
    printf("sqrt(27) 向下取整：%u\n", integer_square_root(27));
    return 0;
}
