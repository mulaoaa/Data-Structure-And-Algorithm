#include <assert.h>

#define main hash_table_demo_main
#include "../code/12_hash_table.c"
#undef main

int main(void)
{
    HashTable table;
    hash_table_init(&table);
    int value = 0;
    assert(!hash_table_get(&table, 1, &value));
    assert(hash_table_put(&table, 1, 10));
    assert(hash_table_put(&table, 18, 20)); /* Deliberate collision modulo 17. */
    assert(hash_table_get(&table, 1, &value) && value == 10);
    assert(hash_table_get(&table, 18, &value) && value == 20);
    assert(hash_table_remove(&table, 1));
    assert(!hash_table_get(&table, 1, NULL));
    /* A tombstone must not hide a key later in the same probe chain. */
    assert(hash_table_get(&table, 18, &value) && value == 20);
    assert(!hash_table_remove(&table, 999));
    return 0;
}
