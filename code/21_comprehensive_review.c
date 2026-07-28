#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef enum {
    USE_ARRAY,
    USE_HASH,
    USE_STACK,
    USE_QUEUE,
    USE_HEAP,
    USE_TREE,
    USE_GRAPH
} Structure;

/* 把“最频繁的操作”作为结构选择的第一线索。 */
const char *structure_name(Structure choice)
{
    static const char *names[] = {
        "数组", "哈希表", "栈", "队列", "堆", "树", "图"
    };
    if (choice < USE_ARRAY || choice > USE_GRAPH) {
        return "未知";
    }
    return names[choice];
}

/* 示例：先写 O(n²) 暴力，再识别前缀最小值优化为 O(n)。 */
int maximum_profit(const int prices[], size_t n)
{
    if (prices == NULL || n < 2) {
        return 0;
    }
    int minimum = prices[0];
    int best = 0;
    for (size_t i = 1; i < n; ++i) {
        int profit = prices[i] - minimum;
        if (profit > best) {
            best = profit;
        }
        if (prices[i] < minimum) {
            minimum = prices[i];
        }
    }
    return best;
}

int main(void)
{
    int prices[] = {7, 1, 5, 3, 6, 4};
    printf("频繁判重：%s\n", structure_name(USE_HASH));
    printf("最大收益：%d\n", maximum_profit(prices, 6));
    return 0;
}
