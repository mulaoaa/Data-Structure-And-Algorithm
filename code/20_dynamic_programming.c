#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

/* Fibonacci 展示“状态、转移、初值、顺序、空间优化”五要素。 */
bool fibonacci(unsigned n, uint64_t *answer)
{
    if (answer == NULL) {
        return false;
    }
    if (n < 2) {
        *answer = n;
        return true;
    }

    uint64_t previous = 0;
    uint64_t current = 1;
    for (unsigned i = 2; i <= n; ++i) {
        if (UINT64_MAX - current < previous) {
            return false; /* 结果超出 uint64_t 能表示的范围。 */
        }
        uint64_t next = previous + current;
        previous = current;
        current = next;
    }
    *answer = current;
    return true;
}

/* 网格路径：dp[c] 表示处理到当前行时到达本列的路径数。 */
bool grid_paths(size_t rows, size_t columns, uint64_t *answer)
{
    if (answer == NULL || rows == 0 || columns == 0 || columns > 64) {
        return false;
    }

    uint64_t dp[64];
    for (size_t c = 0; c < columns; ++c) {
        dp[c] = 1;
    }
    for (size_t r = 1; r < rows; ++r) {
        for (size_t c = 1; c < columns; ++c) {
            if (UINT64_MAX - dp[c] < dp[c - 1]) {
                return false;
            }
            dp[c] += dp[c - 1]; /* 上方旧 dp[c] + 左侧新 dp[c-1]。 */
        }
    }
    *answer = dp[columns - 1];
    return true;
}

int main(void)
{
    uint64_t answer;
    if (fibonacci(10, &answer)) {
        printf("F(10)=%llu\n", (unsigned long long)answer);
    }
    if (grid_paths(3, 4, &answer)) {
        printf("3x4 路径=%llu\n", (unsigned long long)answer);
    }
    return 0;
}
