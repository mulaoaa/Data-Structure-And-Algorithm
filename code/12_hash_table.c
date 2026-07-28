#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

enum { TABLE_CAPACITY = 17 };

typedef enum { EMPTY, OCCUPIED, DELETED } SlotState;

typedef struct {
    int key;
    int value;
    SlotState state;
} HashSlot;

typedef struct {
    HashSlot slots[TABLE_CAPACITY];
    size_t size;
} HashTable;

static size_t hash_key(int key)
{
    /* 转成无符号数后进行乘法混合，再映射到固定容量。 */
    uint32_t mixed = (uint32_t)key * UINT32_C(2654435761);
    return mixed % TABLE_CAPACITY;
}

void hash_table_init(HashTable *table)
{
    table->size = 0;
    for (size_t i = 0; i < TABLE_CAPACITY; ++i) {
        table->slots[i].state = EMPTY;
    }
}

bool hash_table_put(HashTable *table, int key, int value)
{
    size_t start = hash_key(key);
    size_t first_deleted = TABLE_CAPACITY;
    for (size_t step = 0; step < TABLE_CAPACITY; ++step) {
        size_t index = (start + step) % TABLE_CAPACITY; /* 线性探测。 */
        HashSlot *slot = &table->slots[index];
        if (slot->state == OCCUPIED && slot->key == key) {
            slot->value = value; /* 相同键更新旧值。 */
            return true;
        }
        if (slot->state == DELETED && first_deleted == TABLE_CAPACITY) {
            first_deleted = index;
        }
        if (slot->state == EMPTY) {
            index = first_deleted == TABLE_CAPACITY ? index : first_deleted;
            table->slots[index] = (HashSlot){key, value, OCCUPIED};
            ++table->size;
            return true;
        }
    }
    if (first_deleted != TABLE_CAPACITY) {
        table->slots[first_deleted] = (HashSlot){key, value, OCCUPIED};
        ++table->size;
        return true;
    }
    return false;
}

bool hash_table_get(const HashTable *table, int key, int *out)
{
    size_t start = hash_key(key);
    for (size_t step = 0; step < TABLE_CAPACITY; ++step) {
        const HashSlot *slot = &table->slots[(start + step) % TABLE_CAPACITY];
        if (slot->state == EMPTY) return false; /* 探测链到此结束。 */
        if (slot->state == OCCUPIED && slot->key == key) {
            if (out != NULL) *out = slot->value;
            return true;
        }
        /* DELETED 不能提前停止，因为目标可能位于探测链后方。 */
    }
    return false;
}

bool hash_table_remove(HashTable *table, int key)
{
    size_t start = hash_key(key);
    for (size_t step = 0; step < TABLE_CAPACITY; ++step) {
        HashSlot *slot = &table->slots[(start + step) % TABLE_CAPACITY];
        if (slot->state == EMPTY) return false;
        if (slot->state == OCCUPIED && slot->key == key) {
            slot->state = DELETED; /* 使用墓碑，不能直接改为 EMPTY。 */
            --table->size;
            return true;
        }
    }
    return false;
}

int main(void)
{
    HashTable table;
    hash_table_init(&table);
    hash_table_put(&table, 42, 100);
    hash_table_put(&table, 59, 200); /* 可能与 42 冲突，由探测处理。 */
    hash_table_put(&table, 42, 300);
    int value;
    if (hash_table_get(&table, 42, &value)) {
        printf("42 -> %d\n", value);
    }
    hash_table_remove(&table, 42);
    printf("删除后存在：%s\n", hash_table_get(&table, 42, NULL) ? "是" : "否");
    return 0;
}
