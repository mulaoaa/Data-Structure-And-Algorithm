#include <assert.h>

#define main sliding_window_problems_demo_main
#include "../code/18_two_pointers_window_problems.c"
#undef main

int main(void)
{
    int heights[] = {1, 1};
    assert(maximum_container(heights, 2) == 1);

    int values[] = {2, 3, 1, 2, 4, 3};
    assert(minimum_subarray_length(values, 6, 7) == 2);
    assert(minimum_subarray_length(values, 6, 100) == 0);

    assert(contains_permutation("ab", "eidbaooo"));
    assert(!contains_permutation("ab", "eidboaoo"));
    assert(!contains_permutation("A", "a"));
    assert(!contains_permutation(NULL, "a"));
    return 0;
}
