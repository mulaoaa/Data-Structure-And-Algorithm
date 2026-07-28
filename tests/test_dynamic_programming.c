#include <assert.h>

#define main dynamic_programming_problems_demo_main
#include "../code/20_dynamic_programming_problems.c"
#undef main

int main(void)
{
    assert(house_robber(NULL, 0) == 0);
    int one[] = {7};
    assert(house_robber(one, 1) == 7);

    int increasing[] = {1, 2, 3, 4};
    int decreasing[] = {4, 3, 2, 1};
    assert(longest_increasing_subsequence(increasing, 4) == 4);
    assert(longest_increasing_subsequence(decreasing, 4) == 1);
    assert(longest_increasing_subsequence(NULL, 0) == 0);

    int coins[] = {2};
    assert(minimum_coins(coins, 1, 3) == -1);
    assert(minimum_coins(coins, 1, 4) == 2);
    assert(minimum_coins(coins, 1, 0) == 0);
    return 0;
}
