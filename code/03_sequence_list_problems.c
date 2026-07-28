#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/*
 * 数组函数通常必须同时接收首地址和有效长度；如果可能写入更多
 * 元素，还要接收目标容量。本文件训练双指针、原地修改和归并。
 */

/* 题 1：原地反转数组。时间 O(n)，额外空间 O(1)。 */
void reverse_array(int values[], size_t length)
{
    /*
     * right 使用“末尾后一位”表示法，避免空数组计算 length - 1
     * 导致 size_t 下溢。
     */
    size_t left = 0;
    size_t right = length;
    while (left < right) {
        --right;
        if (left >= right) {
            break;
        }
        int temporary = values[left];
        values[left] = values[right];
        values[right] = temporary;
        ++left;
    }
}

/*
 * 题 2：原地删除递增数组中的重复项并返回新逻辑长度。
 * 不会缩小物理数组；调用者只能把 [0, 返回值) 视为有效区间。
 */
size_t remove_sorted_duplicates(int values[], size_t length)
{
    if (length == 0) {
        return 0;
    }

    /*
     * write 是下一个不重复元素的写入位置。
     * 循环开始时，[0, write) 始终是不重复的有序结果。
     */
    size_t write = 1;
    for (size_t read = 1; read < length; ++read) {
        /* 输入有序，当前值只需和最后一个保留值比较。 */
        if (values[read] != values[write - 1]) {
            values[write++] = values[read];
        }
    }
    return write;
}

/*
 * 题 3：合并两个递增数组。
 * 返回 false 表示输出容量不足；此时尚未写入任何元素。
 */
bool merge_sorted_arrays(const int first[], size_t first_length,
                         const int second[], size_t second_length,
                         int output[], size_t output_capacity)
{
    /* 此写法同时验证容量并避免 first_length + second_length 溢出。 */
    if (first_length > output_capacity
        || second_length > output_capacity - first_length) {
        return false;
    }

    size_t first_index = 0;
    size_t second_index = 0;
    size_t output_index = 0;

    /*
     * 每次选两个当前元素中较小者。
     * output 的已写入前缀始终保持有序，这是循环不变量。
     */
    while (first_index < first_length && second_index < second_length) {
        if (first[first_index] <= second[second_index]) {
            output[output_index++] = first[first_index++];
        } else {
            output[output_index++] = second[second_index++];
        }
    }

    /* 至少一个输入已耗尽，只有一个循环会真正复制剩余元素。 */
    while (first_index < first_length) {
        output[output_index++] = first[first_index++];
    }
    while (second_index < second_length) {
        output[output_index++] = second[second_index++];
    }
    return true;
}

static void print_array(const int values[], size_t length)
{
    putchar('[');
    for (size_t i = 0; i < length; ++i) {
        printf("%d%s", values[i], i + 1 == length ? "" : ", ");
    }
    puts("]");
}

int main(void)
{
    int reversed[] = {1, 2, 3, 4, 5};
    reverse_array(reversed, sizeof reversed / sizeof reversed[0]);
    print_array(reversed, sizeof reversed / sizeof reversed[0]);
    assert(reversed[0] == 5 && reversed[4] == 1);

    int duplicates[] = {1, 1, 2, 2, 2, 4, 4, 7};
    size_t unique_length =
        remove_sorted_duplicates(duplicates,
                                 sizeof duplicates / sizeof duplicates[0]);
    print_array(duplicates, unique_length);
    assert(unique_length == 4);

    int first[] = {1, 3, 5, 8};
    int second[] = {2, 4, 6};
    int merged[sizeof first / sizeof first[0]
               + sizeof second / sizeof second[0]];
    bool ok = merge_sorted_arrays(first, sizeof first / sizeof first[0],
                                  second, sizeof second / sizeof second[0],
                                  merged, sizeof merged / sizeof merged[0]);
    assert(ok);
    print_array(merged, sizeof merged / sizeof merged[0]);
    return 0;
}
