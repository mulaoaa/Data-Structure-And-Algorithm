#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/* 相向双指针：有序数组中寻找和为 target 的一对数。 */
bool sorted_two_sum(const int a[], size_t n, int target, size_t *x, size_t *y)
{
    if (n < 2) return false;
    size_t left = 0, right = n - 1;
    while (left < right) {
        long long sum = (long long)a[left] + a[right];
        if (sum == target) { *x = left; *y = right; return true; }
        if (sum < target) ++left; else --right;
    }
    return false;
}

/* 固定窗口：长度为 window 的连续子数组最大和。 */
long long maximum_window_sum(const int a[], size_t n, size_t window)
{
    if (window == 0 || window > n) return 0;
    long long sum = 0;
    for (size_t i = 0; i < window; ++i) sum += a[i];
    long long best = sum;
    for (size_t right = window; right < n; ++right) {
        sum += a[right] - a[right - window]; /* 加入右端，移除过期左端。 */
        if (sum > best) best = sum;
    }
    return best;
}

int main(void)
{
    int a[] = {1, 2, 4, 7, 11}; size_t x, y;
    printf("两数之和：%s\n", sorted_two_sum(a, 5, 9, &x, &y) ? "找到" : "未找到");
    printf("窗口最大和：%lld\n", maximum_window_sum(a, 5, 3));
    return 0;
}
