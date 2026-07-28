#include <assert.h>

#define main dynamic_hash_table_demo_main
#include "../code/12_dynamic_hash_table.c"
#undef main

int main(void)
{
    HashMap map;
    assert(hash_map_init(&map));
    size_t initial_capacity = map.capacity;

    for (int key = -100; key <= 100; ++key) {
        assert(hash_map_put(&map, key, key * 3));
    }
    assert(map.capacity > initial_capacity);

    for (int key = -100; key <= 100; ++key) {
        int value = 0;
        assert(hash_map_get(&map, key, &value));
        assert(value == key * 3);
    }
    for (int key = -100; key <= 0; ++key) {
        assert(hash_map_remove(&map, key));
    }
    for (int key = 1; key <= 100; ++key) {
        int value = 0;
        assert(hash_map_get(&map, key, &value));
    }

    hash_map_destroy(&map);
    assert(map.entries == NULL && map.capacity == 0);
    return 0;
}
