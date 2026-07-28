#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/*
 * 题 1：盛最多水。
 * 前提：h 中的高度均非负。
 * 返回：任意两条竖线可形成的最大面积。
 * 复杂度：O(n) 时间，O(1) 额外空间。
 */
long long maximum_container(const int h[], size_t n)
{
    if (n < 2) return 0;
    size_t left = 0, right = n - 1; long long best = 0;
    while (left < right) {
        int lower = h[left] < h[right] ? h[left] : h[right];
        long long area = (long long)lower * (long long)(right - left);
        if (area > best) best = area;
        if (h[left] <= h[right]) ++left; else --right;
    }
    return best;
}

/*
 * 题 2：正整数数组中，和至少为 target 的最短连续子数组。
 * “全部为正”是窗口可以单调收缩的必要前提。
 */
size_t minimum_subarray_length(const int a[], size_t n, long long target)
{
    size_t left = 0, best = n + 1; long long sum = 0;
    for (size_t right = 0; right < n; ++right) {
        sum += a[right];
        while (sum >= target) {
            size_t length = right - left + 1;
            if (length < best) best = length;
            sum -= a[left++]; /* 继续收缩，寻找更短的可行窗口。 */
        }
    }
    return best == n + 1 ? 0 : best;
}

static bool is_lowercase_text(const char *text)
{
    for (; *text != '\0'; ++text) {
        if (*text < 'a' || *text > 'z') {
            return false;
        }
    }
    return true;
}

/*
 * 题 3：text 是否含有 pattern 的某个排列。
 * 前提：两个字符串只包含 ASCII 小写字母；违反前提时返回 false。
 */
bool contains_permutation(const char *pattern, const char *text)
{
    if (pattern == NULL || text == NULL
        || !is_lowercase_text(pattern) || !is_lowercase_text(text)) {
        return false;
    }

    int difference[26] = {0};
    size_t m = 0;
    while (pattern[m] != '\0') {
        ++difference[(size_t)(pattern[m] - 'a')];
        ++m;
    }
    if (m == 0) {
        return true;
    }

    size_t n = 0;
    while (text[n] != '\0') {
        ++n;
    }
    if (m > n) {
        return false;
    }

    for (size_t i = 0; i < n; ++i) {
        --difference[(size_t)(text[i] - 'a')];
        if (i >= m) {
            ++difference[(size_t)(text[i - m] - 'a')];
        }
        if (i + 1 >= m) {
            bool equal = true;
            for (size_t c = 0; c < 26; ++c) {
                if (difference[c] != 0) {
                    equal = false;
                    break;
                }
            }
            if (equal) {
                return true;
            }
        }
    }
    return false;
}

int main(void)
{
    int h[] = {1,8,6,2,5,4,8,3,7}, a[] = {2,3,1,2,4,3};
    printf("最大容积：%lld\n", maximum_container(h, 9));
    printf("最短长度：%zu\n", minimum_subarray_length(a, 6, 7));
    printf("包含排列：%s\n", contains_permutation("ab", "eidbaooo") ? "是":"否");
    return 0;
}
