#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;       /* 指向连续存储空间。 */
    size_t length;   /* 当前有效元素数量。 */
    size_t capacity; /* 已申请空间最多能容纳的元素数量。 */
} SequenceList;

static bool sequence_list_reserve(SequenceList *list, size_t new_capacity)
{
    /* 已有容量足够时不需要重新分配。 */
    if (new_capacity <= list->capacity) {
        return true;
    }
    /* 先做除法判断，避免下面的字节数乘法发生溢出。 */
    if (new_capacity > SIZE_MAX / sizeof *list->data) {
        return false;
    }

    /*
     * 使用临时指针接收 realloc 结果。失败时原 list->data 仍然有效，
     * 从而不会丢失原数据，也不会造成内存泄漏。
     */
    int *new_data = realloc(list->data, new_capacity * sizeof *list->data);
    if (new_data == NULL) {
        return false;
    }

    list->data = new_data;
    list->capacity = new_capacity;
    return true;
}

bool sequence_list_init(SequenceList *list, size_t initial_capacity)
{
    list->data = NULL;
    list->length = 0;
    list->capacity = 0;

    if (initial_capacity == 0) {
        initial_capacity = 4;
    }
    return sequence_list_reserve(list, initial_capacity);
}

void sequence_list_destroy(SequenceList *list)
{
    free(list->data);
    list->data = NULL;
    list->length = 0;
    list->capacity = 0;
}

bool sequence_list_insert(SequenceList *list, size_t index, int value)
{
    /* 插入允许 index == length（尾部追加），但不能更大。 */
    if (index > list->length) {
        return false;
    }

    if (list->length == list->capacity) {
        if (list->capacity > SIZE_MAX / 2) {
            return false;
        }
        /* 容量翻倍可使连续尾插的均摊时间保持 O(1)。 */
        size_t new_capacity = list->capacity == 0 ? 4 : list->capacity * 2;
        if (!sequence_list_reserve(list, new_capacity)) {
            return false;
        }
    }

    /*
     * 从后向前移动，为 index 腾出位置。
     * 若从前向后移动，尚未复制的元素会被覆盖。
     */
    for (size_t i = list->length; i > index; --i) {
        list->data[i] = list->data[i - 1];
    }
    list->data[index] = value;
    ++list->length;
    return true;
}

bool sequence_list_push_back(SequenceList *list, int value)
{
    return sequence_list_insert(list, list->length, value);
}

bool sequence_list_remove(SequenceList *list, size_t index, int *removed_value)
{
    /* 访问/删除要求 index < length，与插入的边界不同。 */
    if (index >= list->length) {
        return false;
    }

    if (removed_value != NULL) {
        *removed_value = list->data[index];
    }
    /* 后继元素依次左移，填补删除位置。 */
    for (size_t i = index; i + 1 < list->length; ++i) {
        list->data[i] = list->data[i + 1];
    }
    --list->length;
    return true;
}

bool sequence_list_get(const SequenceList *list, size_t index, int *out_value)
{
    if (index >= list->length || out_value == NULL) {
        return false;
    }
    *out_value = list->data[index];
    return true;
}

ptrdiff_t sequence_list_find(const SequenceList *list, int value)
{
    for (size_t i = 0; i < list->length; ++i) {
        if (list->data[i] == value) {
            return (ptrdiff_t)i;
        }
    }
    return -1;
}

void sequence_list_print(const SequenceList *list)
{
    putchar('[');
    for (size_t i = 0; i < list->length; ++i) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", list->data[i]);
    }
    puts("]");
}

int main(void)
{
    SequenceList list;
    if (!sequence_list_init(&list, 2)) {
        fputs("初始化失败\n", stderr);
        return EXIT_FAILURE;
    }

    bool ok = sequence_list_push_back(&list, 4)
           && sequence_list_push_back(&list, 7)
           && sequence_list_push_back(&list, 2)
           && sequence_list_insert(&list, 1, 9);
    if (!ok) {
        fputs("插入失败\n", stderr);
        sequence_list_destroy(&list);
        return EXIT_FAILURE;
    }

    sequence_list_print(&list);
    printf("7 的下标：%td\n", sequence_list_find(&list, 7));

    int removed = 0;
    if (sequence_list_remove(&list, 1, &removed)) {
        printf("删除：%d\n", removed);
    }
    sequence_list_print(&list);

    sequence_list_destroy(&list);
    return EXIT_SUCCESS;
}
