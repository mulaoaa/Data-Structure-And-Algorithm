#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

enum { CAPACITY = 257 };

typedef struct {
    int key;
    ptrdiff_t value;
    bool used;
} Entry;

static size_t hash_int(int key)
{
    return ((uint32_t)key * UINT32_C(2654435761)) % CAPACITY;
}

static bool map_get(const Entry table[], int key, ptrdiff_t *value)
{
    size_t start = hash_int(key);
    for (size_t step = 0; step < CAPACITY; ++step) {
        const Entry *entry = &table[(start + step) % CAPACITY];
        if (!entry->used) return false;
        if (entry->key == key) {
            if (value != NULL) *value = entry->value;
            return true;
        }
    }
    return false;
}

static bool map_put(Entry table[], int key, ptrdiff_t value)
{
    size_t start = hash_int(key);
    for (size_t step = 0; step < CAPACITY; ++step) {
        Entry *entry = &table[(start + step) % CAPACITY];
        if (!entry->used || entry->key == key) {
            *entry = (Entry){key, value, true};
            return true;
        }
    }
    return false;
}

/* 题 1：两数之和，返回是否找到，并通过参数输出两个下标。 */
bool two_sum(const int values[], size_t length, int target,
             size_t *first, size_t *second)
{
    Entry table[CAPACITY] = {{0}};
    for (size_t i = 0; i < length; ++i) {
        ptrdiff_t previous;
        /* 使用更宽类型计算补数，避免 int 减法溢出。 */
        int64_t complement = (int64_t)target - values[i];
        if (complement >= INT32_MIN && complement <= INT32_MAX
            && map_get(table, (int)complement, &previous)) {
            *first = (size_t)previous;
            *second = i;
            return true;
        }
        /* 先查再存，保证同一个元素不会被使用两次。 */
        if (!map_put(table, values[i], (ptrdiff_t)i)) return false;
    }
    return false;
}

/* 题 2：判断距离至多 k 的位置是否存在相同值。 */
bool contains_nearby_duplicate(const int values[], size_t length, size_t k)
{
    Entry table[CAPACITY] = {{0}};
    for (size_t i = 0; i < length; ++i) {
        ptrdiff_t previous;
        if (map_get(table, values[i], &previous)
            && i - (size_t)previous <= k) {
            return true;
        }
        if (!map_put(table, values[i], (ptrdiff_t)i)) return false;
    }
    return false;
}

/* 题 3：最长连续整数序列，不要求输入有序。 */
size_t longest_consecutive(const int values[], size_t length)
{
    Entry table[CAPACITY] = {{0}};
    for (size_t i = 0; i < length; ++i) {
        if (!map_put(table, values[i], 1)) return 0;
    }

    size_t best = 0;
    for (size_t i = 0; i < length; ++i) {
        ptrdiff_t marker;
        map_get(table, values[i], &marker);
        if (marker == 2) {
            continue; /* 重复输入值已经作为起点处理过。 */
        }
        /*
         * 只从没有前驱 value - 1 的数开始向右扩展，
         * 因而每段连续序列不会从中间反复计算。
         */
        if (values[i] != INT32_MIN && map_get(table, values[i] - 1, NULL)) {
            continue;
        }
        map_put(table, values[i], 2); /* 标记该起点，避免重复值再次扩展。 */
        size_t current = 1;
        int value = values[i];
        while (value != INT32_MAX && map_get(table, value + 1, NULL)) {
            ++value;
            ++current;
        }
        if (current > best) best = current;
    }
    return best;
}

int main(void)
{
    int values[] = {2, 7, 11, 15};
    size_t first;
    size_t second;
    if (two_sum(values, 4, 9, &first, &second)) {
        printf("两数之和下标：%zu, %zu\n", first, second);
    }
    int duplicate[] = {1, 2, 3, 1};
    printf("附近重复：%s\n",
           contains_nearby_duplicate(duplicate, 4, 3) ? "是" : "否");
    int sequence[] = {100, 4, 200, 1, 3, 2};
    printf("最长连续序列：%zu\n", longest_consecutive(sequence, 6));
    return 0;
}
