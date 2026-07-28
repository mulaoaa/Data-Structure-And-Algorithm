#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* 题 1：打家劫舍。current 表示处理到当前房屋的最大收益。 */
long long house_robber(const int money[], size_t n)
{
    long long two_back = 0;
    long long one_back = 0;
    for (size_t i = 0; i < n; ++i) {
        long long take = two_back + money[i];
        long long current = take > one_back ? take : one_back;
        two_back = one_back;
        one_back = current;
    }
    return one_back;
}

/* 题 2：最长递增子序列，dp[i] 是以 i 结尾的 LIS 长度。 */
size_t longest_increasing_subsequence(const int a[], size_t n)
{
    if (n == 0) {
        return 0;
    }
    if (a == NULL || n > SIZE_MAX / sizeof(size_t)) {
        return 0;
    }

    size_t *dp = malloc(n * sizeof *dp);
    if (dp == NULL) {
        return 0;
    }

    size_t best = 1;
    for (size_t i = 0; i < n; ++i) {
        dp[i] = 1;
        for (size_t j = 0; j < i; ++j) {
            if (a[j] < a[i] && dp[j] + 1 > dp[i]) {
                dp[i] = dp[j] + 1;
            }
        }
        if (dp[i] > best) {
            best = dp[i];
        }
    }
    free(dp);
    return best;
}

/* 题 3：零钱兑换完全背包；dp[x] 为组成金额 x 的最少硬币数。 */
int minimum_coins(const int coins[], size_t count, int amount)
{
    if (amount < 0 || (coins == NULL && count > 0)) {
        return -1;
    }
    size_t states = (size_t)amount + 1;
    if (states > SIZE_MAX / sizeof(int)) {
        return -1;
    }

    int *dp = malloc(states * sizeof *dp);
    if (dp == NULL) {
        return -1;
    }
    dp[0] = 0;
    for (int value = 1; value <= amount; ++value) {
        dp[value] = INT_MAX / 4;
    }
    for (int value = 1; value <= amount; ++value) {
        for (size_t i = 0; i < count; ++i) {
            if (coins[i] > 0 && coins[i] <= value
                && dp[value - coins[i]] + 1 < dp[value]) {
                dp[value] = dp[value - coins[i]] + 1;
            }
        }
    }

    int answer = dp[amount] >= INT_MAX / 4 ? -1 : dp[amount];
    free(dp);
    return answer;
}

int main(void)
{
    int money[] = {2, 7, 9, 3, 1};
    printf("最高收益：%lld\n", house_robber(money, 5));

    int values[] = {10, 9, 2, 5, 3, 7, 101, 18};
    printf("LIS：%zu\n", longest_increasing_subsequence(values, 8));

    int coins[] = {1, 2, 5};
    printf("最少硬币：%d\n", minimum_coins(coins, 3, 11));
    return 0;
}
