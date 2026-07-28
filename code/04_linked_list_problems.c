#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

/* 题 1：原地反转单链表。 */
Node *reverse_list(Node *head)
{
    /* previous 是已经反转完成的前半段链表头。 */
    Node *previous = NULL;
    while (head != NULL) {
        /*
         * 先保存后继节点，再改变 head->next。
         * 若顺序相反，未处理的后半段地址会丢失。
         */
        Node *next = head->next;
        head->next = previous;
        previous = head;
        head = next;
    }
    /* 原尾节点变成新头节点，保存在 previous 中。 */
    return previous;
}

/* 题 2：快慢指针判断链表是否有环。 */
bool has_cycle(const Node *head)
{
    const Node *slow = head;
    const Node *fast = head;
    while (fast != NULL && fast->next != NULL) {
        /* 慢指针走 1 步，快指针走 2 步。 */
        slow = slow->next;
        fast = fast->next->next;
        /* 有环时，快指针一定会从后方追上慢指针。 */
        if (slow == fast) {
            return true;
        }
    }
    return false;
}

/* 题 3：合并两个递增链表，复用原节点。 */
Node *merge_sorted_lists(Node *a, Node *b)
{
    /*
     * dummy 是哑节点：它不属于最终数据，只用于消除
     * “第一次连接节点”这个特殊情况。
     */
    Node dummy = {0, NULL};
    Node *tail = &dummy;
    while (a != NULL && b != NULL) {
        /* smaller 指向 a 或 b 变量本身，便于统一推进被选链表。 */
        Node **smaller = a->value <= b->value ? &a : &b;
        tail->next = *smaller;
        *smaller = (*smaller)->next;
        tail = tail->next;
    }
    /* 另一条链表已耗尽，剩余部分本来有序，可整体接到末尾。 */
    tail->next = a != NULL ? a : b;
    return dummy.next;
}

static Node *make_list(const int values[], size_t length)
{
    Node dummy = {0, NULL};
    Node *tail = &dummy;
    for (size_t i = 0; i < length; ++i) {
        tail->next = malloc(sizeof *tail->next);
        if (tail->next == NULL) {
            while (dummy.next != NULL) {
                Node *next = dummy.next->next;
                free(dummy.next);
                dummy.next = next;
            }
            return NULL;
        }
        tail = tail->next;
        tail->value = values[i];
        tail->next = NULL;
    }
    return dummy.next;
}

static void destroy_list(Node *head)
{
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

static void print_list(const Node *head)
{
    for (; head != NULL; head = head->next) {
        printf("%d%s", head->value, head->next == NULL ? "\n" : " -> ");
    }
}

int main(void)
{
    int first_values[] = {1, 3, 5};
    int second_values[] = {2, 4, 6};
    Node *first = make_list(first_values, 3);
    Node *second = make_list(second_values, 3);
    if (first == NULL || second == NULL) {
        destroy_list(first);
        destroy_list(second);
        return EXIT_FAILURE;
    }

    first = reverse_list(first);
    print_list(first);
    first = reverse_list(first);
    assert(!has_cycle(first));

    Node *merged = merge_sorted_lists(first, second);
    print_list(merged);
    destroy_list(merged);
    return EXIT_SUCCESS;
}
