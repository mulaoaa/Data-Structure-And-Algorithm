#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

size_t string_length(const char *text)
{
    /* end 前进到字符串结束标志，而不是依赖数组容量。 */
    const char *end = text;
    while (*end != '\0') {
        ++end;
    }
    return (size_t)(end - text);
}

bool string_copy(char destination[], size_t capacity, const char *source)
{
    size_t i = 0;
    while (source[i] != '\0') {
        /* 除当前字符外，还必须给结尾的 '\0' 留一个位置。 */
        if (i + 1 >= capacity) {
            return false;
        }
        destination[i] = source[i];
        ++i;
    }
    if (capacity == 0) {
        return false;
    }
    destination[i] = '\0';
    return true;
}

int string_compare(const char *a, const char *b)
{
    /* 跳过完全相同的前缀，停在第一处差异或某个字符串末尾。 */
    while (*a != '\0' && *a == *b) {
        ++a;
        ++b;
    }
    unsigned char left = (unsigned char)*a;
    unsigned char right = (unsigned char)*b;
    /* 规范化为 -1、0、1，避免直接相减可能产生的类型问题。 */
    return (left > right) - (left < right);
}

int main(void)
{
    char copy[16];
    if (!string_copy(copy, sizeof copy, "algorithm")) {
        return EXIT_FAILURE;
    }
    printf("%s 长度为 %zu\n", copy, string_length(copy));
    printf("abc 与 abd 比较：%d\n", string_compare("abc", "abd"));
    return EXIT_SUCCESS;
}
