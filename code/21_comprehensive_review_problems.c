#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* 题 1：前缀和统计区间和，预处理 O(n)，每次查询 O(1)。 */
void build_prefix(const int a[], size_t n, long long prefix[])
{
    prefix[0] = 0;
    for (size_t i = 0; i < n; ++i) {
        prefix[i + 1] = prefix[i] + a[i];
    }
}

long long range_sum(const long long prefix[], size_t left, size_t right)
{
    return prefix[right] - prefix[left]; /* 查询 [left,right)。 */
}

/* 题 2：Kadane，dp 状态压缩为 ending（以当前位置结尾的最大和）。 */
long long maximum_subarray(const int a[], size_t n)
{
    if (a == NULL || n == 0) {
        return 0;
    }
    long long ending = a[0];
    long long best = a[0];
    for (size_t i = 1; i < n; ++i) {
        long long extend = ending + a[i];
        ending = extend > a[i] ? extend : a[i];
        if (ending > best) {
            best = ending;
        }
    }
    return best;
}

/* 题 3：回溯生成排列；used 表示当前路径已选择的输入位置。 */
static void permute(const int a[], size_t n, bool used[], int path[], size_t depth,
                    size_t *count)
{
    if (depth == n) {
        ++*count;
        return;
    }
    for (size_t i = 0; i < n; ++i) {
        if (!used[i]) {
            used[i] = true;
            path[depth] = a[i];
            permute(a, n, used, path, depth + 1, count);
            used[i] = false; /* 撤销，供同层其他选择使用。 */
        }
    }
}

size_t permutation_count(const int a[], size_t n)
{
    if (a == NULL && n > 0) {
        return 0;
    }
    bool *used = calloc(n, sizeof *used);
    int *path = malloc(n * sizeof *path);
    if ((used == NULL || path == NULL) && n > 0) {
        free(used);
        free(path);
        return 0;
    }
    size_t count = 0;
    permute(a, n, used, path, 0, &count);
    free(used);
    free(path);
    return count;
}

int main(void)
{
    int values[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    long long prefix[10];
    build_prefix(values, 9, prefix);
    printf("区间和：%lld\n", range_sum(prefix, 3, 7));
    printf("最大子数组：%lld\n", maximum_subarray(values, 9));

    int permutation[] = {1, 2, 3};
    printf("排列数：%zu\n", permutation_count(permutation, 3));
    return 0;
}
