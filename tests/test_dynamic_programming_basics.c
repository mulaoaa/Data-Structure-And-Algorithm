#include <assert.h>
#include <stdint.h>

#define main dynamic_programming_demo_main
#include "../code/20_dynamic_programming.c"
#undef main

int main(void)
{
    uint64_t answer = 0;
    assert(fibonacci(0, &answer) && answer == 0);
    assert(fibonacci(1, &answer) && answer == 1);
    assert(fibonacci(10, &answer) && answer == 55);
    assert(fibonacci(93, &answer));
    assert(!fibonacci(94, &answer)); /* Does not fit in uint64_t. */
    assert(!fibonacci(10, NULL));

    assert(grid_paths(1, 1, &answer) && answer == 1);
    assert(grid_paths(3, 4, &answer) && answer == 10);
    assert(!grid_paths(0, 4, &answer));
    assert(!grid_paths(4, 65, &answer));
    return 0;
}
