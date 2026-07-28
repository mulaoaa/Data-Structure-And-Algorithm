#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef struct {
    int score;
    size_t original_order;
} Student;

/* 题 1：稳定地按成绩升序排列学生。 */
void stable_sort_students(Student students[], size_t length)
{
    /* 插入排序只在严格大于时移动，因此相同成绩保持原相对次序。 */
    for (size_t i = 1; i < length; ++i) {
        Student current = students[i];
        size_t position = i;
        while (position > 0 && students[position - 1].score > current.score) {
            students[position] = students[position - 1];
            --position;
        }
        students[position] = current;
    }
}

/* 题 2：只含 0、1、2 的数组排序（荷兰国旗算法）。 */
void sort_three_colors(int values[], size_t length)
{
    size_t zero_end = 0;
    size_t current = 0;
    size_t two_begin = length;
    while (current < two_begin) {
        if (values[current] == 0) {
            int temporary = values[zero_end];
            values[zero_end++] = values[current];
            values[current++] = temporary;
        } else if (values[current] == 2) {
            /*
             * 从右侧换来的值尚未分类，所以 current 不能前进。
             * two_begin 指向“2 区间”的第一个位置。
             */
            --two_begin;
            int temporary = values[two_begin];
            values[two_begin] = values[current];
            values[current] = temporary;
        } else {
            ++current;
        }
    }
}

/* 题 3：判断数组能否通过至多一次交换变为递增。 */
bool can_sort_with_one_swap(int values[], size_t length)
{
    size_t first = length;
    size_t last = length;
    for (size_t i = 1; i < length; ++i) {
        if (values[i - 1] > values[i]) {
            if (first == length) {
                first = i - 1;
            }
            last = i;
        }
    }
    if (first == length) {
        return true; /* 原数组已经有序。 */
    }

    int temporary = values[first];
    values[first] = values[last];
    values[last] = temporary;
    for (size_t i = 1; i < length; ++i) {
        if (values[i - 1] > values[i]) {
            /* 恢复输入，避免判断函数留下失败的修改。 */
            temporary = values[first];
            values[first] = values[last];
            values[last] = temporary;
            return false;
        }
    }
    return true;
}

int main(void)
{
    Student students[] = {{80, 0}, {70, 1}, {80, 2}};
    stable_sort_students(students, 3);
    assert(students[1].original_order == 0 && students[2].original_order == 2);

    int colors[] = {2, 0, 2, 1, 1, 0};
    sort_three_colors(colors, 6);
    for (size_t i = 0; i < 6; ++i) {
        printf("%d%c", colors[i], i == 5 ? '\n' : ' ');
    }

    int values[] = {1, 5, 3, 4, 2, 6};
    printf("一次交换可排序：%s\n",
           can_sort_with_one_swap(values, 6) ? "是" : "否");
    return 0;
}
