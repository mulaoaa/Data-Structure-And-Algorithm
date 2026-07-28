#include <assert.h>
#include <stddef.h>

#define main sequence_list_demo_main
#include "../code/03_sequence_list.c"
#undef main

int main(void)
{
    SequenceList list;
    assert(sequence_list_init(&list, 1));
    assert(list.length == 0);
    assert(!sequence_list_remove(&list, 0, NULL));

    for (int value = 0; value < 100; ++value) {
        assert(sequence_list_push_back(&list, value));
    }
    assert(list.length == 100);
    assert(list.capacity >= list.length);

    assert(sequence_list_insert(&list, 0, -1));
    assert(sequence_list_insert(&list, list.length, 100));
    int value = 0;
    assert(sequence_list_get(&list, 0, &value) && value == -1);
    assert(sequence_list_find(&list, 50) == 51);
    assert(!sequence_list_get(&list, list.length, &value));

    assert(sequence_list_remove(&list, 0, &value) && value == -1);
    assert(sequence_list_remove(&list, list.length - 1, &value) && value == 100);
    sequence_list_destroy(&list);
    assert(list.data == NULL && list.length == 0 && list.capacity == 0);
    return 0;
}
