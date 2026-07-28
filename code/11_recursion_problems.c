#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/* 题 1：生成所有二进制字符串，选择形成递归树的两个分支。 */
static void generate_binary(char output[], size_t length, size_t position)
{
    if (position == length) {
        output[length] = '\0';
        puts(output);
        return;
    }
    output[position] = '0';
    generate_binary(output, length, position + 1);
    output[position] = '1';
    generate_binary(output, length, position + 1);
}

/* 题 2：回溯求数组中是否存在和为 target 的子集。 */
bool subset_sum(const int values[], size_t length, size_t index, int target)
{
    if (target == 0) return true;
    if (index == length) return false;
    /* 每个元素有“不选”和“选择”两种决策。 */
    return subset_sum(values, length, index + 1, target)
        || subset_sum(values, length, index + 1, target - values[index]);
}

/* 题 3：N 皇后，只统计解的数量。 */
static size_t place_queens(size_t row, size_t n, bool columns[],
                           bool diagonal_down[], bool diagonal_up[])
{
    if (row == n) return 1;
    size_t solutions = 0;
    for (size_t column = 0; column < n; ++column) {
        size_t down = row + column;
        size_t up = row + (n - 1 - column);
        if (columns[column] || diagonal_down[down] || diagonal_up[up]) continue;

        /* 做选择。 */
        columns[column] = diagonal_down[down] = diagonal_up[up] = true;
        solutions += place_queens(row + 1, n, columns, diagonal_down, diagonal_up);
        /* 撤销选择，恢复进入本层递归前的状态。 */
        columns[column] = diagonal_down[down] = diagonal_up[up] = false;
    }
    return solutions;
}

size_t n_queens(size_t n)
{
    if (n == 0 || n > 12) return 0;
    bool columns[12] = {false};
    bool diagonal_down[23] = {false};
    bool diagonal_up[23] = {false};
    return place_queens(0, n, columns, diagonal_down, diagonal_up);
}

int main(void)
{
    char binary[4];
    puts("长度 3 的二进制字符串：");
    generate_binary(binary, 3, 0);
    int values[] = {3, 34, 4, 12, 5, 2};
    printf("是否存在和为 9 的子集：%s\n",
           subset_sum(values, 6, 0, 9) ? "是" : "否");
    printf("4 皇后解数：%zu\n", n_queens(4));
    return 0;
}
