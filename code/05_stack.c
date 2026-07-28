#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum { STACK_CAPACITY = 8 };

typedef struct {
    int data[STACK_CAPACITY];
    size_t size; /* 有效元素位于 [0, size)，栈顶下标为 size - 1。 */
} Stack;

void stack_init(Stack *stack)
{
    stack->size = 0;
}

bool stack_is_empty(const Stack *stack)
{
    return stack->size == 0;
}

bool stack_push(Stack *stack, int value)
{
    /* 固定容量栈不能扩容，写入前必须检查栈满。 */
    if (stack->size == STACK_CAPACITY) {
        return false;
    }
    stack->data[stack->size++] = value; /* 先用旧 size 写入，再加 1。 */
    return true;
}

bool stack_pop(Stack *stack, int *out)
{
    if (stack_is_empty(stack)) {
        return false;
    }
    /* 先将 size 减 1，新 size 正好是原栈顶下标。 */
    int value = stack->data[--stack->size];
    if (out != NULL) {
        *out = value;
    }
    return true;
}

bool stack_peek(const Stack *stack, int *out)
{
    if (stack_is_empty(stack) || out == NULL) {
        return false;
    }
    *out = stack->data[stack->size - 1];
    return true;
}

int main(void)
{
    Stack stack;
    stack_init(&stack);
    stack_push(&stack, 10);
    stack_push(&stack, 20);
    stack_push(&stack, 30);

    int value;
    while (stack_pop(&stack, &value)) {
        printf("%d\n", value);
    }
    return EXIT_SUCCESS;
}
