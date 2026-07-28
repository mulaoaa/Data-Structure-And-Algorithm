#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next; /* 指向后继节点；尾节点的 next 为 NULL。 */
} Node;

/* 头插可能改变头指针，所以参数是 Node ** 而不是 Node *。 */
bool list_push_front(Node **head, int value)
{
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        return false;
    }
    node->value = value;
    node->next = *head; /* 新节点先接住原来的整条链表。 */
    *head = node;       /* 再让调用者的头指针指向新节点。 */
    return true;
}

bool list_push_back(Node **head, int value)
{
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        return false;
    }
    node->value = value;
    node->next = NULL;

    /*
     * link 始终指向“保存当前节点地址的那个指针”。
     * 空表时它就是 head；非空时最终会指向尾节点的 next。
     * 这样空表和非空表无需写两套插入逻辑。
     */
    Node **link = head;
    while (*link != NULL) {
        link = &(*link)->next;
    }
    *link = node;
    return true;
}

bool list_remove_first(Node **head, int value)
{
    /* 同样使用二级指针，以便统一删除头节点和中间节点。 */
    Node **link = head;
    while (*link != NULL && (*link)->value != value) {
        link = &(*link)->next;
    }
    if (*link == NULL) {
        return false;
    }

    Node *removed = *link;
    *link = removed->next; /* 前驱链接绕过待删节点。 */
    free(removed);
    return true;
}

void list_print(const Node *head)
{
    for (const Node *current = head; current != NULL; current = current->next) {
        printf("%d%s", current->value, current->next == NULL ? "\n" : " -> ");
    }
}

void list_destroy(Node **head)
{
    while (*head != NULL) {
        /* 必须在 free 前保存 next；释放后不能再读取 (*head)->next。 */
        Node *next = (*head)->next;
        free(*head);
        *head = next;
    }
}

int main(void)
{
    Node *head = NULL;
    if (!list_push_back(&head, 10) || !list_push_back(&head, 20)
        || !list_push_front(&head, 5)) {
        list_destroy(&head);
        return EXIT_FAILURE;
    }

    list_print(head);
    list_remove_first(&head, 10);
    list_print(head);
    list_destroy(&head);
    return EXIT_SUCCESS;
}
