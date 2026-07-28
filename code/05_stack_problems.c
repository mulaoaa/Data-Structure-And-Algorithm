#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* 题 1：括号匹配。 */
bool brackets_are_valid(const char *text)
{
    /* 栈中只保存“尚未找到匹配对象”的左括号。 */
    char stack[256];
    size_t size = 0;
    for (; *text != '\0'; ++text) {
        if (*text == '(' || *text == '[' || *text == '{') {
            if (size == sizeof stack) {
                return false;
            }
            stack[size++] = *text;
        } else if (*text == ')' || *text == ']' || *text == '}') {
            /* 右括号出现时，必须有一个最近的左括号与它配对。 */
            if (size == 0) {
                return false;
            }
            char left = stack[--size];
            if ((*text == ')' && left != '(') || (*text == ']' && left != '[')
                || (*text == '}' && left != '{')) {
                return false;
            }
        }
    }
    return size == 0;
}

/* 题 2：计算以空格分隔的一位数后缀表达式。 */
bool evaluate_postfix(const char *expression, int *result)
{
    /* 栈中保存已经算出、但尚未被后续运算符使用的中间结果。 */
    int stack[128];
    size_t size = 0;
    for (const char *p = expression; *p != '\0'; ++p) {
        if (isspace((unsigned char)*p)) {
            continue;
        }
        if (isdigit((unsigned char)*p)) {
            if (size == sizeof stack / sizeof stack[0]) {
                return false;
            }
            stack[size++] = *p - '0';
        } else {
            if (size < 2) {
                return false;
            }
            /*
             * 后压栈的是右操作数，所以先弹出 right。
             * 对减法、除法而言，颠倒顺序会得到错误答案。
             */
            int right = stack[--size];
            int left = stack[--size];
            switch (*p) {
                case '+': stack[size++] = left + right; break;
                case '-': stack[size++] = left - right; break;
                case '*': stack[size++] = left * right; break;
                case '/':
                    if (right == 0) {
                        return false;
                    }
                    stack[size++] = left / right;
                    break;
                default: return false;
            }
        }
    }
    if (size != 1 || result == NULL) {
        return false;
    }
    *result = stack[0];
    return true;
}

/* 题 3：单调栈求每个温度等待几天才会更高。 */
void daily_temperatures(const int temperatures[], size_t length, int answer[])
{
    /*
     * indices 保存“答案尚未确定”的日期下标。
     * 从栈底到栈顶，对应温度保持单调不增。
     */
    size_t *indices = malloc(length * sizeof *indices);
    if (indices == NULL && length > 0) {
        return;
    }
    size_t size = 0;
    for (size_t i = 0; i < length; ++i) {
        /* 默认右侧没有更高温度；找到时再覆盖。 */
        answer[i] = 0;
        while (size > 0 && temperatures[i] > temperatures[indices[size - 1]]) {
            /* 当前温度是 previous 右侧遇到的第一个更高温度。 */
            size_t previous = indices[--size];
            size_t distance = i - previous;
            answer[previous] = distance > (size_t)INT_MAX ? INT_MAX : (int)distance;
        }
        /* 当前日期等待未来更高温度，因此压入候选栈。 */
        indices[size++] = i;
    }
    free(indices);
}

int main(void)
{
    printf("括号：%s\n", brackets_are_valid("{[()]}") ? "合法" : "不合法");

    int result;
    if (evaluate_postfix("2 3 + 4 *", &result)) {
        printf("后缀表达式：%d\n", result);
    }

    int temperatures[] = {73, 74, 75, 71, 69, 72, 76, 73};
    int answer[sizeof temperatures / sizeof temperatures[0]];
    daily_temperatures(temperatures, sizeof temperatures / sizeof temperatures[0], answer);
    for (size_t i = 0; i < sizeof answer / sizeof answer[0]; ++i) {
        printf("%d%c", answer[i], i + 1 == sizeof answer / sizeof answer[0] ? '\n' : ' ');
    }
    return EXIT_SUCCESS;
}
