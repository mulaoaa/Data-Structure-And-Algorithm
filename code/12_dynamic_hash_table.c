#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum { SLOT_EMPTY, SLOT_OCCUPIED, SLOT_DELETED } SlotState;

typedef struct {
    int key;
    int value;
    SlotState state;
} HashEntry;

typedef struct {
    HashEntry *entries;
    size_t capacity;
    size_t size;
    size_t deleted;
} HashMap;

static size_t hash_index(int key, size_t capacity)
{
    uint32_t mixed = (uint32_t)key * UINT32_C(2654435761);
    return (size_t)mixed % capacity;
}

bool hash_map_init(HashMap *map)
{
    if (map == NULL) {
        return false;
    }
    map->capacity = 8;
    map->size = 0;
    map->deleted = 0;
    map->entries = calloc(map->capacity, sizeof *map->entries);
    return map->entries != NULL;
}

void hash_map_destroy(HashMap *map)
{
    if (map == NULL) {
        return;
    }
    free(map->entries);
    *map = (HashMap){NULL, 0, 0, 0};
}

/*
 * 不触发扩容的内部插入。调用者必须保证表中至少有一个可用槽位。
 * 遇到墓碑时先记住位置，但继续探测以防后面已有相同键。
 */
static bool insert_without_resize(HashMap *map, int key, int value)
{
    size_t start = hash_index(key, map->capacity);
    size_t first_deleted = map->capacity;

    for (size_t step = 0; step < map->capacity; ++step) {
        size_t index = (start + step) % map->capacity;
        HashEntry *entry = &map->entries[index];

        if (entry->state == SLOT_OCCUPIED && entry->key == key) {
            entry->value = value;
            return true;
        }
        if (entry->state == SLOT_DELETED && first_deleted == map->capacity) {
            first_deleted = index;
        }
        if (entry->state == SLOT_EMPTY) {
            if (first_deleted != map->capacity) {
                index = first_deleted;
                --map->deleted;
            }
            map->entries[index] = (HashEntry){key, value, SLOT_OCCUPIED};
            ++map->size;
            return true;
        }
    }

    if (first_deleted != map->capacity) {
        map->entries[first_deleted] =
            (HashEntry){key, value, SLOT_OCCUPIED};
        --map->deleted;
        ++map->size;
        return true;
    }
    return false;
}

static bool hash_map_rehash(HashMap *map, size_t new_capacity)
{
    if (new_capacity < 8
        || new_capacity > SIZE_MAX / sizeof *map->entries) {
        return false;
    }

    HashEntry *old_entries = map->entries;
    size_t old_capacity = map->capacity;
    HashEntry *new_entries = calloc(new_capacity, sizeof *new_entries);
    if (new_entries == NULL) {
        return false;
    }

    map->entries = new_entries;
    map->capacity = new_capacity;
    map->size = 0;
    map->deleted = 0;
    for (size_t i = 0; i < old_capacity; ++i) {
        if (old_entries[i].state == SLOT_OCCUPIED) {
            insert_without_resize(map, old_entries[i].key,
                                  old_entries[i].value);
        }
    }
    free(old_entries);
    return true;
}

bool hash_map_put(HashMap *map, int key, int value)
{
    if (map == NULL || map->entries == NULL) {
        return false;
    }

    /*
     * 把有效元素和墓碑一起计入装载量。超过约 70% 时扩容，
     * 同时重新散列会清除墓碑，缩短未来探测链。
     */
    if ((map->size + map->deleted + 1) * 10 >= map->capacity * 7) {
        if (map->capacity > SIZE_MAX / 2
            || !hash_map_rehash(map, map->capacity * 2)) {
            return false;
        }
    }
    return insert_without_resize(map, key, value);
}

bool hash_map_get(const HashMap *map, int key, int *out_value)
{
    if (map == NULL || map->entries == NULL) {
        return false;
    }
    size_t start = hash_index(key, map->capacity);
    for (size_t step = 0; step < map->capacity; ++step) {
        const HashEntry *entry =
            &map->entries[(start + step) % map->capacity];
        if (entry->state == SLOT_EMPTY) {
            return false;
        }
        if (entry->state == SLOT_OCCUPIED && entry->key == key) {
            if (out_value != NULL) {
                *out_value = entry->value;
            }
            return true;
        }
    }
    return false;
}

bool hash_map_remove(HashMap *map, int key)
{
    if (map == NULL || map->entries == NULL) {
        return false;
    }
    size_t start = hash_index(key, map->capacity);
    for (size_t step = 0; step < map->capacity; ++step) {
        HashEntry *entry = &map->entries[(start + step) % map->capacity];
        if (entry->state == SLOT_EMPTY) {
            return false;
        }
        if (entry->state == SLOT_OCCUPIED && entry->key == key) {
            entry->state = SLOT_DELETED;
            --map->size;
            ++map->deleted;
            return true;
        }
    }
    return false;
}

int main(void)
{
    HashMap map;
    if (!hash_map_init(&map)) {
        return EXIT_FAILURE;
    }
    for (int key = 0; key < 100; ++key) {
        if (!hash_map_put(&map, key, key * key)) {
            hash_map_destroy(&map);
            return EXIT_FAILURE;
        }
    }
    int value = 0;
    printf("容量：%zu，42 -> ", map.capacity);
    if (hash_map_get(&map, 42, &value)) {
        printf("%d\n", value);
    }
    hash_map_destroy(&map);
    return EXIT_SUCCESS;
}
