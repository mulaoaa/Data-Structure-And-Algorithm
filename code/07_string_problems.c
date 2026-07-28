#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 题 1：忽略非字母数字和大小写，判断回文。 */
bool is_normalized_palindrome(const char *text)
{
    /* right 使用“末尾后一位”表示法，有效右端字符是 right - 1。 */
    size_t left = 0;
    size_t right = strlen(text);
    while (left < right) {
        while (left < right && !isalnum((unsigned char)text[left])) {
            ++left;
        }
        while (left < right && !isalnum((unsigned char)text[right - 1])) {
            --right;
        }
        if (left < right
            && tolower((unsigned char)text[left])
               != tolower((unsigned char)text[right - 1])) {
            return false;
        }
        ++left;
        --right;
    }
    return true;
}

/* 题 2：寻找第一个不重复的 ASCII 字符下标。 */
ptrdiff_t first_unique_character(const char *text)
{
    /* 用 unsigned char 作下标，可安全覆盖 0～255 的全部字节值。 */
    size_t count[256] = {0};
    for (const unsigned char *p = (const unsigned char *)text; *p != '\0'; ++p) {
        ++count[*p];
    }
    /* 第二遍必须按原字符串顺序扫描，才能保证找到“第一个”。 */
    for (size_t i = 0; text[i] != '\0'; ++i) {
        if (count[(unsigned char)text[i]] == 1) {
            return (ptrdiff_t)i;
        }
    }
    return -1;
}

/* 题 3：滑动窗口求不含重复字节的最长子串长度。 */
size_t longest_unique_substring(const char *text)
{
    /*
     * 保存上次下标 + 1，使 0 可以表示“从未出现”，
     * 同时该值正好是重复字符之后的新左边界。
     */
    size_t last_seen[256] = {0};
    size_t left = 0;
    size_t best = 0;
    for (size_t right = 0; text[right] != '\0'; ++right) {
        unsigned char character = (unsigned char)text[right];
        if (last_seen[character] > left) {
            /* left 只能右移，不能退回到当前窗口左侧。 */
            left = last_seen[character];
        }
        last_seen[character] = right + 1;
        size_t length = right - left + 1;
        if (length > best) {
            best = length;
        }
    }
    return best;
}

int main(void)
{
    printf("回文：%s\n",
           is_normalized_palindrome("A man, a plan, a canal: Panama")
               ? "是" : "否");
    printf("首个唯一字符：%td\n", first_unique_character("leetcode"));
    printf("最长无重复子串：%zu\n", longest_unique_substring("abcabcbb"));
    return EXIT_SUCCESS;
}
