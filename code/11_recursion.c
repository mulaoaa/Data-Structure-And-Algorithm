#include <stddef.h>
#include <stdio.h>

unsigned long long factorial(unsigned n)
{
    /* 基例终止递归；若缺失，调用栈会不断增长。 */
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int recursive_sum(const int values[], size_t length)
{
    if (length == 0) {
        return 0;
    }
    return values[length - 1] + recursive_sum(values, length - 1);
}

unsigned long long fast_power(unsigned base, unsigned exponent)
{
    if (exponent == 0) {
        return 1;
    }
    /* 分治：只递归计算一次一半指数，再复用结果。 */
    unsigned long long half = fast_power(base, exponent / 2);
    unsigned long long result = half * half;
    return exponent % 2 == 0 ? result : result * base;
}

int main(void)
{
    int values[] = {1, 2, 3, 4};
    printf("5! = %llu\n", factorial(5));
    printf("数组和 = %d\n", recursive_sum(values, 4));
    printf("3^10 = %llu\n", fast_power(3, 10));
    return 0;
}
