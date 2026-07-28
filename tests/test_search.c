#include <assert.h>
#include <stddef.h>

#define main search_demo_main
#include "../code/08_search.c"
#undef main

int main(void)
{
    int values[] = {1, 3, 3, 7, 9};
    assert(linear_search(values, 5, 7) == 3);
    assert(linear_search(values, 5, 2) == -1);
    assert(binary_search(values, 5, 1) == 0);
    assert(binary_search(values, 5, 9) == 4);
    assert(binary_search(values, 5, 8) == -1);
    assert(binary_search(NULL, 0, 8) == -1);
    return 0;
}
