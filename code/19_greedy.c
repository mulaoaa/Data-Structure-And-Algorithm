#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/* 找零示例：对特定币制有效，但不能据此推断所有币制都可贪心。 */
size_t greedy_change(int amount, const int coins[], size_t n, int used[])
{
    size_t count = 0;
    for (size_t i = 0; i < n; ++i) {
        used[i] = amount / coins[i];
        count += (size_t)used[i];
        amount %= coins[i];
    }
    return amount == 0 ? count : 0;
}

int main(void)
{
    int coins[] = {25,10,5,1}, used[4];
    printf("41 最少使用（该币制）：%zu\n", greedy_change(41, coins, 4, used));
    return 0;
}
